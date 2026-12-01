/*
 * dt0-sequence (internal header: sequence.hpp) - Segmented Double-Ended Chunked Container
 * Copyright (C) 2026 Daniel Trifunoski
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program. If not, see <https://gnu.org>.
 */

#ifndef DT0_SEQUENCE_HPP
#define DT0_SEQUENCE_HPP

#include <dt0_cpp.hpp>

#include <sequence_internal/sequence_layout.hpp>
#include <sequence_internal/sequence_allocator.hpp>
#include <sequence_internal/sequence_iterator.hpp>
#include <sequence_internal/sequence_error.hpp>

#include <utility>
#include <type_traits>
#include <typeinfo>
#include <initializer_list>

namespace dt0
{
	/* Double-ended container that is a sequence of doubly-linked heap modules 
	which each have a reserved space for the user data and the heap module manager class */
	template <typename Type, typename Allocator = sequence_allocator<Type>>
	class sequence
	{
	public:
		using allocator_type 			= typename sequence_types<Type, Allocator>::allocator_type ;

		using value_type                = typename sequence_types<Type, Allocator>::value_type;
		using module_type               = typename sequence_types<Type, Allocator>::module_type;
        using pointer                   = typename sequence_types<Type, Allocator>::pointer;
        using const_pointer             = typename sequence_types<Type, Allocator>::const_pointer;
        using fixed_pointer             = typename sequence_types<Type, Allocator>::fixed_pointer;
        using immutable_pointer         = typename sequence_types<Type, Allocator>::immutable_pointer;
		using module_pointer            = typename sequence_types<Type, Allocator>::module_pointer;
        using const_module_pointer      = typename sequence_types<Type, Allocator>::const_module_pointer;
        using fixed_module_pointer      = typename sequence_types<Type, Allocator>::fixed_module_pointer;
        using immutable_module_pointer  = typename sequence_types<Type, Allocator>::immutable_module_pointer;
		using generic_pointer           = typename sequence_types<Type, Allocator>::generic_pointer;
		using byte_pointer              = typename sequence_types<Type, Allocator>::byte_pointer;
        using reference                 = typename sequence_types<Type, Allocator>::reference;
		using const_reference           = typename sequence_types<Type, Allocator>::const_reference;
		using universal_reference       = typename sequence_types<Type, Allocator>::universal_reference;
		using size_type                 = typename sequence_types<Type, Allocator>::size_type;
        using difference_type           = typename sequence_types<Type, Allocator>::difference_type;

		using iterator = sequence_iterator<value_type, module_type>;	// Bidirectional, ++ for forward, -- for reverse iteration

		static DT0_INLINE_CONSTEXPR17 size_type kilobyte = 1'024;
		static DT0_INLINE_CONSTEXPR17 size_type megabyte = 1'048'576;
		static DT0_INLINE_CONSTEXPR17 size_type gigabyte = 1'073'741'824;
								   
		static DT0_INLINE_CONSTEXPR17 size_type data_reserve_limit = (gigabyte - sizeof(module_type)); // Per heap module

	public:
		/* Default constructor */
		DT0_CONSTEXPR20 sequence() DT0_NOEXCEPT_(false)
		{
		#if DT0_ON_WINDOWS64
			try {
				core_.set_heap();
			} catch (sequence_error error_) {
				throw;
			}
		#endif
		}

		/* Create private heap with specified sizes in bytes, uses HeapCreate(DWORD, SIZE_T, SIZE_T) internally */
		DT0_CONSTEXPR20 sequence(const size_type init_size, const size_type max_size)
		{
		#if DT0_ON_WINDOWS64
			try {
				core_.set_heap(init_size, max_size);
			} catch (sequence_error error_) {
				throw;
			}
		#endif
		}

		/* Initializer list assignment constructor */
		DT0_CONSTEXPR20 sequence(std::initializer_list<value_type> initializer_array)
		{
		#if DT0_ON_WINDOWS64
			try {
				core_.set_heap();
			} catch (sequence_error error_) {
				throw;
			}
		#endif

			try {
				for (auto iterator_ = initializer_array.begin(); iterator_ != initializer_array.end(); ++iterator_) {
					this->write_to_back_(*iterator_);
				}
			} catch (sequence_error error_) {
				throw;
			}
		}

		/* Initializer list assignment */
		DT0_CONSTEXPR20 const sequence& operator=(std::initializer_list<value_type> initializer_array)
		{
			if (!this->empty())
			{
				try {
					this->free_sequence_();
				} catch (sequence_error error_) {
					throw;
				}
			}

		#if DT0_ON_WINDOWS64
			if (core_.heap_pointer_null())
			{
				try {
					core_.set_heap();
				} catch (sequence_error error_) {
					throw;
				}
			}
		#endif

			try {
				for (auto iterator_ = initializer_array.begin(); iterator_ != initializer_array.end(); ++iterator_) {
					this->write_to_back_(*iterator_);
				}
			} catch (sequence_error error_) {
				throw;
			}

			return *this;
		}

		/* Copy assignment */
		DT0_CONSTEXPR20 sequence(const sequence& other)
		{
			if (this == __builtin_addressof(other))
			{
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">: Self-assignment not allowed"));
			}

		#if DT0_ON_WINDOWS64
			try {
				core_.set_heap();
			} catch (sequence_error error_) {
				throw;
			}
		#endif

			try {
				for (iterator iterator_ = other.begin(); iterator_ != other.end(); ++iterator_) {
					this->write_to_back_<const_reference>(*iterator_);
				}
			} catch (sequence_error error_) {
				throw;
			}
		}

		/* Move constructor */
		DT0_CONSTEXPR20 sequence(sequence&& other) DT0_NOEXCEPT_(false)
		{
			if (this == __builtin_addressof(other))
			{
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">: Self-assignment not allowed"));
			}

		#if DT0_ON_WINDOWS64
			try {
				core_.set_heap();
			} catch (sequence_error error_) {
				throw;
			}
		#endif

			try
			{
				for (iterator iterator_ = other.begin(); iterator_ != other.end(); ++iterator_) {
					this->write_to_back_<universal_reference>(std::move(*iterator_));
				}
			} catch (sequence_error error_) {
				throw;
			}

			other.clear();
		}

		/* Range assignment constructor */
		template <typename Range_Type>
		DT0_CONSTEXPR20 sequence(Range_Type other)
		{
			if (reinterpret_cast<generic_pointer>(this) == reinterpret_cast<generic_pointer>(__builtin_addressof(other)))
			{
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">: Self-assignment not allowed"));
			}

		#if DT0_ON_WINDOWS64
			try {
				core_.set_heap();
			} catch (sequence_error error_) {
				throw;
			}
		#endif

			try
			{
				for (auto iterator_ = other.begin(); iterator_ != other.end(); ++iterator_) {
					this->write_to_back_<universal_reference>(std::move(*iterator_));
				}
			} catch (sequence_error error_) {
				throw;
			}
		}

		/* Assign cluster unit using cluster unit iterators (written specifcally for the cluster get function) */
		DT0_CONSTEXPR20 sequence(iterator beginning, iterator postend_)
		{
			if ((this->begin() == beginning) && (this->end() == postend_))
			{
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">: Self-assignment not allowed!"));
			}

		#if DT0_ON_WINDOWS64
			try {
				core_.set_heap();
			} catch (sequence_error error_) {
				throw;
			}
		#endif

			try
			{
				for (iterator iterator_ = beginning; iterator_ != postend_; ++iterator_) {
					this->write_to_back_<const_reference>(*iterator_);
				}
			} catch (sequence_error error_) {
				throw;
			}
		}

		/* Assign cluster unit using cluster unit iterators */
		template <typename otheriterator_>
		DT0_CONSTEXPR20 sequence(otheriterator_ beginning, otheriterator_ postend_)
		{
			if ((this->begin() == beginning) && (this->end() == postend_))
			{
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">: Self-assignment not allowed!"));
			}

		#if DT0_ON_WINDOWS64
			try {
				core_.set_heap();
			} catch (sequence_error error_) {
				throw;
			}
		#endif

			try
			{
				for (otheriterator_ iterator_ = beginning; iterator_ != postend_; ++iterator_) {
					this->write_to_back_<const_reference>(*iterator_);
				}
			} catch (sequence_error error_) {
				throw;
			}
		}

		/* Constructor which sets heap reserve space capacity */
		DT0_CONSTEXPR20 sequence(const size_type reserve_capacity)
		{
			heap_module_reserve_capacity_ = reserve_capacity;

		#if DT0_ON_WINDOWS64
			try {
				core_.set_heap();
			} catch (sequence_error error_) {
				throw;
			}
		#endif
		}

		/* Copy assignment */
		DT0_CONSTEXPR20 const sequence& operator= (const sequence& other)
		{
			if (this == __builtin_addressof(other))
				return *this;

			if (!this->empty())
			{
				try {
					this->free_sequence_();
				} catch (sequence_error error_) {
					throw;
				}
			}

		#if DT0_ON_WINDOWS64
			if (core_.heap_pointer_null())
			{
				try {
					core_.set_heap();
				} catch (sequence_error error_) {
					throw;
				}
			}
		#endif

			try {
				for (auto iterator_ = other.begin(); iterator_ != other.end(); ++iterator_) {
					this->write_to_back_<const_reference>(*iterator_);
				}
			} catch (sequence_error error_) {
				throw;
			}

			return *this;
		}

		/* Move assignment */
		DT0_CONSTEXPR20 const sequence& operator= (sequence&& other) DT0_NOEXCEPT_(false)
		{
			if (this == __builtin_addressof(other))
				return *this;

			if (!this->empty())
			{
				try {
					this->free_sequence_();
				} catch (sequence_error error_) {
					throw;
				}
			}

		#if DT0_ON_WINDOWS64
			if (core_.heap_pointer_null())
			{
				try {
					core_.set_heap();
				} catch (sequence_error error_) {
					throw;
				}
			}
		#endif

			try 
			{
				for (auto iterator_ = other.begin(); iterator_ != other.end(); ++iterator_) {
					this->write_to_back_<universal_reference>(std::move(*iterator_));
				}
			} catch (sequence_error error_) {
				throw;
			}

			other.clear();

			return *this;
		}

		/* Range assignment */
		template <typename Range_Type>
		DT0_CONSTEXPR20 const sequence& operator= (Range_Type other)
		{
			if (reinterpret_cast<generic_pointer>(this) == reinterpret_cast<generic_pointer>(__builtin_addressof(other)))
				return *this;

			if (!this->empty())
			{
				try {
					this->free_sequence_();
				} catch (sequence_error error_) {
					throw;
				}
			}

		#if DT0_ON_WINDOWS64
			if (core_.heap_pointer_null())
			{
				try {
					core_.set_heap();
				} catch (sequence_error error_) {
					throw;
				}
			}
		#endif

			try {
				for (auto iterator_ = other.begin(); iterator_ != other.end(); ++iterator_) {
					this->write_to_back_<universal_reference>(std::move(*iterator_));
				}
			} catch (sequence_error error_) {
				throw;
			}

			return *this;
		}

		/* Destructor */
		DT0_CONSTEXPR20 ~sequence() DT0_NOEXCEPT_(false)
		{
			try {
				this->free_sequence_();
			} catch (sequence_error error_) {
				throw;
			}
		}

	private:
		/* Internal: Write to front */
		template <typename R> 
		DT0_CONSTEXPR20 void write_to_front_(R _val)
		{
			if ((core_.front_ == nullptr) && (core_.back_ == nullptr))
			{
				try
				{
					core_.front_module_ = core_.new_module(heap_module_reserve_capacity_, nullptr, nullptr);
				}

				catch (sequence_error error_)
				{
					throw;
				}

				core_.front_ = (core_.front_module_->end_ - 1);

				core_.back_ = core_.front_;

				core_.back_module_ = core_.front_module_;

				if (typeid(R) == typeid(const_reference))
				{
					if (std::is_copy_constructible_v<value_type>)
						::new(core_.front_) value_type(_val);

					else if (std::is_copy_assignable_v<value_type>)
						*core_.front_ = _val;

					else
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->write_to_front_(R): Can not assign value!"));
					}
				}

				else
				{
					if (std::is_move_constructible_v<value_type>)
						::new(core_.front_) value_type(std::move(_val));

					else if (std::is_move_assignable_v<value_type>)
						*core_.front_ = std::move(_val);

					else
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->write_to_front_(R): Can not assign value!"));
					}
				}
			}

			else
			{
				if ((core_.front_ - 1) != (core_.front_module_->begin_ - 1))
				{
					--core_.front_;

					if (typeid(R) == typeid(const_reference))
					{
						if (std::is_copy_constructible_v<value_type>)
							::new(core_.front_) value_type(_val);

						else if (std::is_copy_assignable_v<value_type>)
							*core_.front_ = _val;

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->write_to_front_(R): Can not assign value!"));
						}
					}

					else
					{
						if (std::is_move_constructible_v<value_type>)
							::new(core_.front_) value_type(std::move(_val));

						else if (std::is_move_assignable_v<value_type>)
							*core_.front_ = std::move(_val);

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->write_to_front_(R): Can not assign value!"));
						}
					}
				}

				else
				{
					if (core_.front_module_->antecessor_ != nullptr)
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->write_to_front_(R): Antecessor is either occupied or unusable!"));
					}

					try
					{
						core_.front_module_->antecessor_ = core_.new_module(heap_module_reserve_capacity_, nullptr, core_.front_module_);
					}

					catch (sequence_error error_)
					{
						throw;
					}

					core_.front_module_ = core_.front_module_->antecessor_;

					core_.front_ = (core_.front_module_->end_ - 1);

					if (typeid(R) == typeid(const_reference))
					{
						if (std::is_copy_constructible_v<value_type>)
							::new(core_.front_) value_type(_val);

						else if (std::is_copy_assignable_v<value_type>)
							*core_.front_ = _val;

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->write_to_front_(R): Can not assign value!"));
						}
					}

					else
					{
						if (std::is_move_constructible_v<value_type>)
							::new(core_.front_) value_type(std::move(_val));

						else if (std::is_move_assignable_v<value_type>)
							*core_.front_ = std::move(_val);

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->write_to_front_(R): Can not assign value!"));
						}
					}
				}
			}
		}

		/* Internal: Writes to back */
		template <typename R> 
		DT0_CONSTEXPR20 void write_to_back_(R _val)
		{
			if ((core_.front_ == nullptr) && (core_.back_ == nullptr))
			{
				try
				{
					core_.back_module_ = core_.new_module(heap_module_reserve_capacity_, nullptr, nullptr);
				}

				catch (sequence_error error_)
				{
					throw;
				}

				core_.back_ = core_.back_module_->begin_;

				core_.front_ = core_.back_;

				core_.front_module_ = core_.back_module_;

				if (typeid(R) == typeid(const_reference))
				{
					if (std::is_copy_constructible_v<value_type>)
						::new(core_.back_) value_type(_val);

					else if (std::is_copy_assignable_v<value_type>)
						*core_.back_ = _val;

					else
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->write_to_back_(R): Can not assign value!"));
					}
				}

				else
				{
					if (std::is_move_constructible_v<value_type>)
						::new(core_.back_) value_type(std::move(_val));

					else if (std::is_move_assignable_v<value_type>)
						*core_.back_ = std::move(_val);

					else
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->write_to_back_(R): Can not assign value!"));
					}
				}
			}

			else
			{
				if ((core_.back_ + 1) != core_.back_module_->end_)
				{
					++core_.back_;

					if (typeid(R) == typeid(const_reference))
					{
						if (std::is_copy_constructible_v<value_type>)
							::new(core_.back_) value_type(_val);

						else if (std::is_copy_assignable_v<value_type>)
							*core_.back_ = _val;

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->write_to_back_(R): Can not assign value!"));
						}
					}

					else
					{
						if (std::is_move_constructible_v<value_type>)
							::new(core_.back_) value_type(std::move(_val));

						else if (std::is_move_assignable_v<value_type>)
							*core_.back_ = std::move(_val);

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->write_to_back_(R): Can not assign value!"));
						}
					}
				}

				else
				{
					if (core_.back_module_->successor_ != nullptr)
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->write_to_back_(R): Successor is either occupied or unusable!"));
					}

					try
					{
						core_.back_module_->successor_ = core_.new_module(heap_module_reserve_capacity_, core_.back_module_, nullptr);
					}

					catch (sequence_error error_)
					{
						throw;
					}

					core_.back_module_ = core_.back_module_->successor_;

					core_.back_ = core_.back_module_->begin_;

					if (typeid(R) == typeid(const_reference))
					{
						if (std::is_copy_constructible_v<value_type>)
							::new(core_.back_) value_type(_val);

						else if (std::is_copy_assignable_v<value_type>)
							*core_.back_ = _val;

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->write_to_back_(R): Can not assign value!"));
						}
					}

					else
					{
						if (std::is_move_constructible_v<value_type>)
							::new(core_.back_) value_type(std::move(_val));

						else if (std::is_move_assignable_v<value_type>)
							*core_.back_ = std::move(_val);

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->write_to_back_(R): Can not assign value!"));
						}
					}
				}
			}
		}

		/* Internal: Free from front */
		DT0_CONSTEXPR20 void free_from_front_()
		{
			if (core_.front_ == core_.back_)
			{
				if (std::is_constructible_v<value_type>)
					core_.front_->~value_type();

				core_.front_ = nullptr;
				core_.back_ = nullptr;

				try
				{
					core_.free_module(core_.front_module_);
				}

				catch (sequence_error error_)
				{
					throw;
				}

				core_.front_module_ = nullptr;
				core_.back_module_ = nullptr;
			}

			else if ((core_.front_ + 1) != core_.front_module_->end_)
			{
				if (std::is_constructible_v<value_type>)
					core_.front_->~value_type();

				++core_.front_;
			}

			else
			{
				if (core_.front_module_->successor_ != nullptr)
				{
					if (std::is_constructible_v<value_type>)
						core_.front_->~value_type();

					core_.front_module_ = core_.front_module_->successor_;

					core_.front_ = core_.front_module_->begin_;

					try
					{
						core_.free_module(core_.front_module_->antecessor_);
					}

					catch (sequence_error error_)
					{
						throw;
					}

					core_.front_module_->antecessor_ = nullptr;
				}
			}
		}

		/* Internal: Free from back */
		DT0_CONSTEXPR20 void free_from_back_()
		{
			if (core_.front_ == core_.back_)
			{
				if (std::is_constructible_v<value_type>)
					core_.back_->~value_type();

				core_.front_ = nullptr;
				core_.back_ = nullptr;

				try
				{
					core_.free_module(core_.back_module_);
				}

				catch (sequence_error error_)
				{
					throw;
				}

				core_.front_module_ = nullptr;
				core_.back_module_ = nullptr;
			}

			else if ((core_.back_ - 1) != (core_.back_module_->begin_ - 1))
			{
				if (std::is_constructible_v<value_type>)
					core_.back_->~value_type();

				--core_.back_;
			}

			else
			{
				if (core_.back_module_->antecessor_ != nullptr)
				{
					if (std::is_constructible_v<value_type>)
						core_.back_->~value_type();

					core_.back_module_ = core_.back_module_->antecessor_;

					core_.back_ = (core_.back_module_->end_ - 1);

					try
					{
						core_.free_module(core_.back_module_->successor_);
					}

					catch (sequence_error error_)
					{
						throw;
					}

					core_.back_module_->successor_ = nullptr;
				}
			}
		}

		/* Internal: Frees sequence */
		DT0_CONSTEXPR20 void free_sequence_()
		{
			if ((core_.front_ != nullptr) && (core_.back_ != nullptr))
			{
				while (core_.front_ != core_.back_)
				{
					try
					{
						this->free_from_back_();
					}

					catch (sequence_error error_)
					{
						throw;
					}
				}

				if (std::is_constructible_v<value_type>)
					core_.front_->~value_type();

				core_.front_ = nullptr;
				core_.back_ = nullptr;

				try
				{
					core_.free_module(core_.front_module_);
				}

				catch (sequence_error error_)
				{
					throw;
				}

				core_.front_module_ = nullptr;
				core_.back_module_ = nullptr;

			#if DT0_ON_WINDOWS64
				try
				{
					core_.free_heap();
				}

				catch (sequence_error error_)
				{
					throw;
				}
			#endif
			}
		}

		/* Internal: Inserts value at specified position */
		template <typename R> 
		DT0_CONSTEXPR20 iterator insert_(iterator&& left_, iterator&& right_, R _val) DT0_NOEXCEPT_(false)
		{
			if (left_.current_module() == right_.current_module())
			{
				size_type left_distance_ = static_cast<size_type>(left_.current_value() - left_.array_begin());
				size_type right_distance_ = static_cast<size_type>(right_.current_value() - right_.array_begin());

				module_pointer currend_module_ = left_.current_module();

				module_pointer previous_ = left_.previous_module();
				module_pointer next_ = left_.next_module();

				if ((previous_ != nullptr) && (next_ != nullptr))
				{
					size_type size_ = static_cast<size_type>(left_.array_end() - left_.array_begin());

					pointer temp_array_ = new value_type[size_];

					if (std::is_move_assignable_v<value_type>)
					{
						for (pointer iterator_ = left_.array_begin(); iterator_ != left_.array_end(); ++iterator_)
							*(temp_array_ + static_cast<size_type>(iterator_ - left_.array_begin())) = std::move(*iterator_);
					}

					else if (std::is_copy_assignable_v<value_type>)
					{
						for (pointer iterator_ = left_.array_begin(); iterator_ != left_.array_end(); ++iterator_)
							*(temp_array_ + static_cast<size_type>(iterator_ - left_.array_begin())) = *iterator_;
					}

					else
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
					}

					if (std::is_constructible_v<value_type>)
					{
						for (pointer iterator_ = currend_module_->begin_; iterator_ != currend_module_->end_; ++iterator_)
						{
							iterator_->~value_type();
						}
					}

					try
					{
						core_.free_module(currend_module_);
					}

					catch (sequence_error error_)
					{
						throw;
					}

					module_pointer new_module_ = nullptr;

					try
					{
						new_module_ = core_.new_module((size_ + 1), previous_, next_);
					}

					catch (sequence_error error_)
					{
						throw;
					}

					previous_->successor_ = new_module_;
					next_->antecessor_ = new_module_;

					if (typeid(R) == typeid(const_reference))
					{
						if (std::is_copy_constructible_v<value_type>)
							::new((new_module_->begin_ + right_distance_)) value_type(_val);

						else if (std::is_copy_assignable_v<value_type>)
							*(new_module_->begin_ + right_distance_) = _val;

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
						}
					}

					else
					{
						if (std::is_move_constructible_v<value_type>)
							::new((new_module_->begin_ + right_distance_)) value_type(std::move(_val));

						else if (std::is_move_assignable_v<value_type>)
							*(new_module_->begin_ + right_distance_) = std::move(_val);

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
						}
					}

					if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
					{
						if (std::is_move_constructible_v<value_type>)
						{
							for (size_type i = 0; i < right_distance_; ++i)
							{
								::new((new_module_->begin_ + i)) value_type(std::move(temp_array_[i]));
							}

							for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
							{
								::new((new_module_->begin_ + i)) value_type(std::move(temp_array_[(i - 1)]));
							}
						}

						else
						{
							for (size_type i = 0; i < right_distance_; ++i)
							{
								*(new_module_->begin_ + i) = std::move(temp_array_[i]);
							}

							for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
							{
								*(new_module_->begin_ + i) = std::move(temp_array_[(i - 1)]);
							}
						}
					}

					else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
					{
						if (std::is_copy_constructible_v<value_type>)
						{
							for (size_type i = 0; i < right_distance_; ++i)
							{
								::new((new_module_->begin_ + i)) value_type(temp_array_[i]);
							}

							for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
							{
								::new((new_module_->begin_ + i)) value_type(temp_array_[(i - 1)]);
							}
						}

						else
						{
							for (size_type i = 0; i < right_distance_; ++i)
							{
								*(new_module_->begin_ + i) = temp_array_[i];
							}

							for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
							{
								*(new_module_->begin_ + i) = temp_array_[(i - 1)];
							}
						}
					}

					else
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
					}

					delete[] temp_array_;

					return iterator(new_module_, (new_module_->begin_ + right_distance_));
				}

				else if ((previous_ == nullptr) && (next_ != nullptr))
				{
					if (core_.front_ != core_.front_module_->begin_)
					{
						--core_.front_;

						if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								::new(core_.front_) value_type(std::move(*(core_.front_ + 1)));
							}

							else
							{
								*core_.front_ = std::move(*(core_.front_ + 1));
							}
						}

						else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								::new(core_.front_) value_type(*(core_.front_ + 1));
							}

							else
							{
								*core_.front_ = *(core_.front_ + 1);
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}


						if (std::is_move_assignable_v<value_type>)
						{
							for (pointer iterator_ = (core_.front_ + 1); iterator_ != (core_.front_module_->begin_ + right_distance_); ++iterator_)
							{
								*iterator_ = std::move(*(iterator_ + 1));
							}
						}

						else if (std::is_copy_assignable_v<value_type>)
						{
							for (pointer iterator_ = (core_.front_ + 1); iterator_ != (core_.front_module_->begin_ + right_distance_); ++iterator_)
							{
								*iterator_ = *(iterator_ + 1);
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}

						if (typeid(R) == typeid(const_reference))
						{
							if (std::is_copy_constructible_v<value_type>)
								::new((core_.front_module_->begin_ + left_distance_)) value_type(_val);

							else if (std::is_copy_assignable_v<value_type>)
								*(core_.front_module_->begin_ + left_distance_) = _val;

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						else
						{
							if (std::is_move_constructible_v<value_type>)
								::new((core_.front_module_->begin_ + left_distance_)) value_type(std::move(_val));

							else if (std::is_move_assignable_v<value_type>)
								*(core_.front_module_->begin_ + left_distance_) = std::move(_val);

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						return iterator(core_.front_module_, (core_.front_module_->begin_ + left_distance_));
					}

					else
					{
						size_type size_ = static_cast<size_type>(left_.array_end() - left_.array_begin());

						pointer temp_array_ = new value_type[size_];

						if (std::is_move_assignable_v<value_type>)
						{
							for (pointer iterator_ = left_.array_begin(); iterator_ != left_.array_end(); ++iterator_)
								*(temp_array_ + static_cast<size_type>(iterator_ - left_.array_begin())) = std::move(*iterator_);
						}

						else if (std::is_copy_assignable_v<value_type>)
						{
							for (pointer iterator_ = left_.array_begin(); iterator_ != left_.array_end(); ++iterator_)
								*(temp_array_ + static_cast<size_type>(iterator_ - left_.array_begin())) = *iterator_;
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}

						if (std::is_constructible_v<value_type>)
						{
							for (pointer iterator_ = currend_module_->begin_; iterator_ != currend_module_->end_; ++iterator_)
							{
								iterator_->~value_type();
							}
						}

						try
						{
							core_.free_module(currend_module_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						module_pointer new_module_ = nullptr;

						try
						{
							new_module_ = core_.new_module((size_ + 1), previous_, next_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						next_->antecessor_ = new_module_;

						if (typeid(R) == typeid(const_reference))
						{
							if (std::is_copy_constructible_v<value_type>)
								::new((new_module_->begin_ + right_distance_)) value_type(_val);

							else if (std::is_copy_assignable_v<value_type>)
								*(new_module_->begin_ + right_distance_) = _val;

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						else
						{
							if (std::is_move_constructible_v<value_type>)
								::new((new_module_->begin_ + right_distance_)) value_type(std::move(_val));

							else if (std::is_move_assignable_v<value_type>)
								*(new_module_->begin_ + right_distance_) = std::move(_val);

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									::new((new_module_->begin_ + i)) value_type(std::move(temp_array_[i]));
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									::new((new_module_->begin_ + i)) value_type(std::move(temp_array_[(i - 1)]));
								}
							}

							else
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									*(new_module_->begin_ + i) = std::move(temp_array_[i]);
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									*(new_module_->begin_ + i) = std::move(temp_array_[(i - 1)]);
								}
							}
						}

						else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
						{
							if (std::is_copy_constructible_v<value_type>)
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									::new((new_module_->begin_ + i)) value_type(temp_array_[i]);
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									::new((new_module_->begin_ + i)) value_type(temp_array_[(i - 1)]);
								}
							}

							else
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									*(new_module_->begin_ + i) = temp_array_[i];
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									*(new_module_->begin_ + i) = temp_array_[(i - 1)];
								}
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}

						delete[] temp_array_;

						core_.front_module_ = new_module_;
						core_.front_ = core_.front_module_->begin_;

						return iterator(new_module_, (new_module_->begin_ + right_distance_));
					}
				}

				else if ((previous_ != nullptr) && (next_ == nullptr))
				{
					if (core_.back_ != (core_.back_module_->end_ - 1))
					{
						++core_.back_;

						if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								::new(core_.back_) value_type(std::move(*(core_.back_ - 1)));
							}

							else
							{
								*core_.back_ = std::move(*(core_.back_ - 1));
							}
						}

						else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								::new(core_.back_) value_type(*(core_.back_ - 1));
							}

							else
							{
								*core_.back_ = *(core_.back_ - 1);
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}


						if (std::is_move_assignable_v<value_type>)
						{
							for (pointer iterator_ = (core_.back_ - 1); iterator_ != (core_.back_module_->begin_ + right_distance_); --iterator_)
							{
								*iterator_ = std::move(*(iterator_ - 1));
							}
						}

						else if (std::is_copy_assignable_v<value_type>)
						{
							for (pointer iterator_ = (core_.back_ - 1); iterator_ != (core_.back_module_->begin_ + right_distance_); --iterator_)
							{
								*iterator_ = *(iterator_ - 1);
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}

						if (typeid(R) == typeid(const_reference))
						{
							if (std::is_copy_constructible_v<value_type>)
								::new((core_.back_module_->begin_ + right_distance_)) value_type(_val);

							else if (std::is_copy_assignable_v<value_type>)
								*(core_.back_module_->begin_ + right_distance_) = _val;

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						else
						{
							if (std::is_move_constructible_v<value_type>)
								::new((core_.back_module_->begin_ + right_distance_)) value_type(std::move(_val));

							else if (std::is_move_assignable_v<value_type>)
								*(core_.back_module_->begin_ + right_distance_) = std::move(_val);

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						return iterator(core_.back_module_, (core_.back_module_->begin_ + right_distance_));
					}

					else
					{
						size_type size_ = static_cast<size_type>(left_.array_end() - left_.array_begin());

						pointer temp_array_ = new value_type[size_];

						if (std::is_move_assignable_v<value_type>)
						{
							for (pointer iterator_ = left_.array_begin(); iterator_ != left_.array_end(); ++iterator_)
								*(temp_array_ + static_cast<size_type>(iterator_ - left_.array_begin())) = std::move(*iterator_);
						}

						else if (std::is_copy_assignable_v<value_type>)
						{
							for (pointer iterator_ = left_.array_begin(); iterator_ != left_.array_end(); ++iterator_)
								*(temp_array_ + static_cast<size_type>(iterator_ - left_.array_begin())) = *iterator_;
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}

						if (std::is_constructible_v<value_type>)
						{
							for (pointer iterator_ = currend_module_->begin_; iterator_ != currend_module_->end_; ++iterator_)
							{
								iterator_->~value_type();
							}
						}

						try
						{
							core_.free_module(currend_module_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						module_pointer new_module_ = nullptr;

						try
						{
							new_module_ = core_.new_module((size_ + 1), previous_, next_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						previous_->successor_ = new_module_;

						if (typeid(R) == typeid(const_reference))
						{
							if (std::is_copy_constructible_v<value_type>)
								::new((new_module_->begin_ + right_distance_)) value_type(_val);

							else if (std::is_copy_assignable_v<value_type>)
								*(new_module_->begin_ + right_distance_) = _val;

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						else
						{
							if (std::is_move_constructible_v<value_type>)
								::new((new_module_->begin_ + right_distance_)) value_type(std::move(_val));

							else if (std::is_move_assignable_v<value_type>)
								*(new_module_->begin_ + right_distance_) = std::move(_val);

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									::new((new_module_->begin_ + i)) value_type(std::move(temp_array_[i]));
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									::new((new_module_->begin_ + i)) value_type(std::move(temp_array_[(i - 1)]));
								}
							}

							else
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									*(new_module_->begin_ + i) = std::move(temp_array_[i]);
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									*(new_module_->begin_ + i) = std::move(temp_array_[(i - 1)]);
								}
							}
						}

						else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
						{
							if (std::is_copy_constructible_v<value_type>)
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									::new((new_module_->begin_ + i)) value_type(temp_array_[i]);
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									::new((new_module_->begin_ + i)) value_type(temp_array_[(i - 1)]);
								}
							}

							else
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									*(new_module_->begin_ + i) = temp_array_[i];
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									*(new_module_->begin_ + i) = temp_array_[(i - 1)];
								}
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}

						core_.back_module_ = new_module_;
						core_.back_ = (core_.back_module_->end_ - 1);

						return iterator(new_module_, (new_module_->begin_ + right_distance_));
					}
				}

				else
				{
					if (core_.front_ != core_.front_module_->begin_)
					{
						--core_.front_;

						if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								::new(core_.front_) value_type(std::move(*(core_.front_ + 1)));
							}

							else
							{
								*core_.front_ = std::move(*(core_.front_ + 1));
							}
						}

						else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								::new(core_.front_) value_type(*(core_.front_ + 1));
							}

							else
							{
								*core_.front_ = *(core_.front_ + 1);
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}


						if (std::is_move_assignable_v<value_type>)
						{
							for (pointer iterator_ = (core_.front_ + 1); iterator_ != (core_.front_module_->begin_ + right_distance_); ++iterator_)
							{
								*iterator_ = std::move(*(iterator_ + 1));
							}
						}

						else if (std::is_copy_assignable_v<value_type>)
						{
							for (pointer iterator_ = (core_.front_ + 1); iterator_ != (core_.front_module_->begin_ + right_distance_); ++iterator_)
							{
								*iterator_ = *(iterator_ + 1);
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}

						if (typeid(R) == typeid(const_reference))
						{
							if (std::is_copy_constructible_v<value_type>)
								::new((core_.front_module_->begin_ + left_distance_)) value_type(_val);

							else if (std::is_copy_assignable_v<value_type>)
								*(core_.front_module_->begin_ + left_distance_) = _val;

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						else
						{
							if (std::is_move_constructible_v<value_type>)
								::new((core_.front_module_->begin_ + left_distance_)) value_type(std::move(_val));

							else if (std::is_move_assignable_v<value_type>)
								*(core_.front_module_->begin_ + left_distance_) = std::move(_val);

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						return iterator(core_.front_module_, (core_.front_module_->begin_ + left_distance_));
					}

					else if (core_.back_ != (core_.back_module_->end_ - 1))
					{
						++core_.back_;

						if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								::new(core_.back_) value_type(std::move(*(core_.back_ - 1)));
							}

							else
							{
								*core_.back_ = std::move(*(core_.back_ - 1));
							}
						}

						else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								::new(core_.back_) value_type(*(core_.back_ - 1));
							}

							else
							{
								*core_.back_ = *(core_.back_ - 1);
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}


						if (std::is_move_assignable_v<value_type>)
						{
							for (pointer iterator_ = (core_.back_ - 1); iterator_ != (core_.back_module_->begin_ + right_distance_); --iterator_)
							{
								*iterator_ = std::move(*(iterator_ - 1));
							}
						}

						else if (std::is_copy_assignable_v<value_type>)
						{
							for (pointer iterator_ = (core_.back_ - 1); iterator_ != (core_.back_module_->begin_ + right_distance_); --iterator_)
							{
								*iterator_ = *(iterator_ - 1);
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}

						if (typeid(R) == typeid(const_reference))
						{
							if (std::is_copy_constructible_v<value_type>)
								::new((core_.back_module_->begin_ + right_distance_)) value_type(_val);

							else if (std::is_copy_assignable_v<value_type>)
								*(core_.back_module_->begin_ + right_distance_) = _val;

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						else
						{
							if (std::is_move_constructible_v<value_type>)
								::new((core_.back_module_->begin_ + right_distance_)) value_type(std::move(_val));

							else if (std::is_move_assignable_v<value_type>)
								*(core_.back_module_->begin_ + right_distance_) = std::move(_val);

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						return iterator(core_.back_module_, (core_.back_module_->begin_ + right_distance_));
					}

					else
					{
						size_type size_ = static_cast<size_type>(left_.array_end() - left_.array_begin());

						pointer temp_array_ = new value_type[size_];

						if (std::is_move_assignable_v<value_type>)
						{
							for (pointer iterator_ = left_.array_begin(); iterator_ != left_.array_end(); ++iterator_)
								*(temp_array_ + static_cast<size_type>(iterator_ - left_.array_begin())) = std::move(*iterator_);
						}

						else if (std::is_copy_assignable_v<value_type>)
						{
							for (pointer iterator_ = left_.array_begin(); iterator_ != left_.array_end(); ++iterator_)
								*(temp_array_ + static_cast<size_type>(iterator_ - left_.array_begin())) = *iterator_;
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}

						if (std::is_constructible_v<value_type>)
						{
							for (pointer iterator_ = currend_module_->begin_; iterator_ != currend_module_->end_; ++iterator_)
							{
								iterator_->~value_type();
							}
						}

						try
						{
							core_.free_module(currend_module_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						module_pointer new_module_ = nullptr;

						try
						{
							new_module_ = core_.new_module((size_ + 1), previous_, next_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						if (typeid(R) == typeid(const_reference))
						{
							if (std::is_copy_constructible_v<value_type>)
								::new((new_module_->begin_ + right_distance_)) value_type(_val);

							else if (std::is_copy_assignable_v<value_type>)
								*(new_module_->begin_ + right_distance_) = _val;

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						else
						{
							if (std::is_move_constructible_v<value_type>)
								::new((new_module_->begin_ + right_distance_)) value_type(std::move(_val));

							else if (std::is_move_assignable_v<value_type>)
								*(new_module_->begin_ + right_distance_) = std::move(_val);

							else
							{
								throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
									std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
							}
						}

						if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									::new((new_module_->begin_ + i)) value_type(std::move(temp_array_[i]));
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									::new((new_module_->begin_ + i)) value_type(std::move(temp_array_[(i - 1)]));
								}
							}

							else
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									*(new_module_->begin_ + i) = std::move(temp_array_[i]);
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									*(new_module_->begin_ + i) = std::move(temp_array_[(i - 1)]);
								}
							}
						}

						else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
						{
							if (std::is_copy_constructible_v<value_type>)
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									::new((new_module_->begin_ + i)) value_type(temp_array_[i]);
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									::new((new_module_->begin_ + i)) value_type(temp_array_[(i - 1)]);
								}
							}

							else
							{
								for (size_type i = 0; i < right_distance_; ++i)
								{
									*(new_module_->begin_ + i) = temp_array_[i];
								}

								for (size_type i = (right_distance_ + 1); i < (size_ + 1); ++i)
								{
									*(new_module_->begin_ + i) = temp_array_[(i - 1)];
								}
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->insert_(iterator&&, iterator&&, R): Inner array can neither be moved nor copied to!"));
						}

						core_.front_module_ = new_module_;
						core_.back_module_ = new_module_;

						core_.front_ = core_.front_module_->begin_;
						core_.back_ = (core_.back_module_->end_ - 1);

						delete[] temp_array_;

						return iterator(new_module_, (new_module_->begin_ + right_distance_));
					}
				}
			}

			else
			{
				module_pointer previous_ = left_.current_module();
				module_pointer next_ = right_.current_module();

				previous_->successor_ = nullptr;
				next_->antecessor_ = nullptr;

				module_pointer new_module_ = nullptr;

				try
				{
					new_module_ = core_.new_module(1, previous_, next_);
				}

				catch (sequence_error error_)
				{
					throw;
				}

				previous_->successor_ = new_module_;
				next_->antecessor_ = new_module_;

				if (typeid(R) == typeid(const_reference))
				{
					if (std::is_copy_constructible_v<value_type>)
						::new(new_module_->begin_) value_type(_val);

					else if (std::is_copy_assignable_v<value_type>)
						*new_module_->begin_ = _val;

					else
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
					}
				}

				else
				{
					if (std::is_move_constructible_v<value_type>)
						::new(new_module_->begin_) value_type(std::move(_val));

					else if (std::is_move_assignable_v<value_type>)
						*new_module_->begin_ = std::move(_val);

					else
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->insert_(iterator&&, iterator&&, R): Can not insert value!"));
					}
				}

				return iterator(new_module_, new_module_->begin_);
			}
		}

		DT0_CONSTEXPR20 void erase_(iterator&& position_)
		{
			if (position_.current_module() == core_.front_module_)
			{
				if (std::is_move_assignable_v<value_type>)
				{
					for (pointer iterator_ = position_.current_value(); iterator_ != core_.front_; --iterator_)
					{
						*iterator_ = std::move(*(iterator_ - 1));
					}

					core_.front_->~value_type();

					++core_.front_;
				}

				else if (std::is_copy_assignable_v<value_type>)
				{
					for (pointer iterator_ = position_.current_value(); iterator_ != core_.front_; --iterator_)
					{
						*iterator_ = *(iterator_ - 1);
					}

					core_.front_->~value_type();

					++core_.front_;
				}

				else
				{
					throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
						std::string(">->erase_(iterator&&): Inner array can neither be moved nor copied!"));
				}
			}

			else if (position_.current_module() == core_.back_module_)
			{
				if (std::is_move_assignable_v<value_type>)
				{
					for (pointer iterator_ = position_.current_value(); iterator_ != core_.back_; ++iterator_)
					{
						*iterator_ = std::move(*(iterator_ + 1));
					}

					core_.back_->~value_type();

					--core_.back_;
				}

				else if (std::is_copy_assignable_v<value_type>)
				{
					for (pointer iterator_ = position_.current_value(); iterator_ != core_.back_; ++iterator_)
					{
						*iterator_ = *(iterator_ + 1);
					}

					core_.back_->~value_type();

					--core_.back_;
				}

				else
				{
					throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
						std::string(">->erase_(iterator&&): Inner array can neither be moved nor copied!"));
				}
			}

			else
			{
				size_type size_ = static_cast<size_type>(position_.array_end() - position_.array_begin());

				module_pointer current_ = position_.current_module();

				module_pointer previous_ = nullptr;
				module_pointer next_ = nullptr;

				if ((current_->antecessor_ != nullptr) && (current_->successor_ != nullptr))
				{
					previous_ = position_.previous_module();
					next_ = position_.next_module();
				}

				module_pointer new_module_ = nullptr;

				try
				{
					new_module_ = core_.new_module((size_ - 1), previous_, next_);
				}

				catch (sequence_error error_)
				{
					throw;
				}

				if ((current_->antecessor_ != nullptr) && (current_->successor_ != nullptr))
				{
					previous_->successor_ = new_module_;
					next_->antecessor_ = new_module_;

					current_->antecessor_ = nullptr;
					current_->successor_ = nullptr;
				}

				else
				{
					core_.front_module_ = new_module_;
					core_.back_module_ = new_module_;

					core_.front_ = new_module_->begin_;
					core_.back_ = (new_module_->end_ - 1);
				}

				if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
				{
					pointer new_iterator_ = new_module_->begin_;

					if (std::is_move_constructible_v<value_type>)
					{
						for (pointer iterator_ = current_->begin_; iterator_ != current_->end_; ++iterator_)
						{
							if (iterator_ != position_.current_value())
							{
								::new(new_iterator_) value_type(std::move(*iterator_));

								iterator_->~value_type();

								++new_iterator_;
							}
						}

						position_->~value_type();
					}

					else
					{
						for (pointer iterator_ = current_->begin_; iterator_ != current_->end_; ++iterator_)
						{
							if (iterator_ != position_.current_value())
							{
								*new_iterator_ = std::move(*iterator_);

								++new_iterator_;
							}
						}
					}
				}

				else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
				{
					pointer new_iterator_ = new_module_->begin_;

					if (std::is_copy_constructible_v<value_type>)
					{
						for (pointer iterator_ = current_->begin_; iterator_ != current_->end_; ++iterator_)
						{
							if (iterator_ != position_.current_value())
							{
								::new(new_iterator_) value_type(*iterator_);

								iterator_->~value_type();

								++new_iterator_;
							}
						}

						position_->~value_type();
					}

					else
					{
						for (pointer iterator_ = current_->begin_; iterator_ != current_->end_; ++iterator_)
						{
							if (iterator_ != position_.current_value())
							{
								*new_iterator_ = *iterator_;

								++new_iterator_;
							}
						}
					}
				}

				else
				{
					throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
						std::string(">->erase_(iterator&&): Inner array can neither be moved nor copied!"));
				}

				try
				{
					core_.free_module(current_);
				}

				catch (sequence_error error_)
				{
					throw;
				}
			}
		}

		DT0_CONSTEXPR20 void compress_()
		{
			if ((core_.front_ != core_.front_module_->begin_) || (core_.back_ != (core_.back_module_->end_ - 1)))
			{
				if (core_.front_module_ == core_.back_module_)
				{
					size_type size_ = static_cast<size_type>((core_.back_ + 1) - core_.front_);

					module_pointer new_module_ = nullptr;

					try
					{
						new_module_ = core_.new_module(size_, nullptr, nullptr);
					}

					catch (sequence_error error_)
					{
						throw;
					}

					if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
					{
						if (std::is_move_constructible_v<value_type>)
						{
							pointer new_front_iterator_ = new_module_->begin_;

							for (pointer iterator_ = core_.front_; iterator_ != (core_.back_ + 1); ++iterator_)
							{
								::new(new_front_iterator_) value_type(std::move(*iterator_));

								iterator_->~value_type();

								++new_front_iterator_;
							}
						}

						else
						{
							pointer new_front_iterator_ = new_module_->begin_;

							for (pointer iterator_ = core_.front_; iterator_ != (core_.back_ + 1); ++iterator_)
							{
								*new_front_iterator_ = std::move(*iterator_);

								++new_front_iterator_;
							}
						}
					}

					else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
					{
						if (std::is_copy_constructible_v<value_type>)
						{
							pointer new_front_iterator_ = new_module_->begin_;

							for (pointer iterator_ = core_.front_; iterator_ != (core_.back_ + 1); ++iterator_)
							{
								::new(new_front_iterator_) value_type(*iterator_);

								iterator_->~value_type();

								++new_front_iterator_;
							}
						}

						else
						{
							pointer new_front_iterator_ = new_module_->begin_;

							for (pointer iterator_ = core_.front_; iterator_ != (core_.back_ + 1); ++iterator_)
							{
								*new_front_iterator_ = *iterator_;

								++new_front_iterator_;
							}
						}
					}

					else
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->compress_(): Inner array can neither be moved nor copied!"));
					}

					module_pointer old_module_ = core_.front_module_;

					core_.front_module_ = new_module_;
					core_.back_module_ = new_module_;

					core_.front_ = core_.front_module_->begin_;
					core_.back_ = (core_.back_module_->end_ - 1);

					try
					{
						core_.free_module(old_module_);
					}

					catch (sequence_error error_)
					{
						throw;
					}
				}

				else if ((core_.front_module_->successor_ == core_.back_module_) && (core_.back_module_->antecessor_ == core_.front_module_))
				{
					if (core_.back_ != (core_.back_module_->end_ - 1))
					{
						module_pointer _newback_ = nullptr;

						try
						{
							_newback_ = core_.new_module(static_cast<size_type>((core_.back_ + 1) - core_.back_module_->begin_), core_.front_module_, nullptr);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						core_.front_module_->successor_ = _newback_;

						if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								pointer new_back_iterator_ = _newback_->begin_;

								for (pointer iterator_ = core_.back_module_->begin_; iterator_ != (core_.back_ + 1); ++iterator_)
								{
									::new(new_back_iterator_) value_type(std::move(*iterator_));

									iterator_->~value_type();

									++new_back_iterator_;
								}
							}

							else
							{
								pointer new_back_iterator_ = _newback_->begin_;

								for (pointer iterator_ = core_.back_module_->begin_; iterator_ != (core_.back_ + 1); ++iterator_)
								{
									*new_back_iterator_ = std::move(*iterator_);

									++new_back_iterator_;
								}
							}
						}

						else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
						{
							if (std::is_copy_constructible_v<value_type>)
							{
								pointer new_back_iterator_ = _newback_->begin_;

								for (pointer iterator_ = core_.back_module_->begin_; iterator_ != (core_.back_ + 1); ++iterator_)
								{
									::new(new_back_iterator_) value_type(*iterator_);

									iterator_->~value_type();

									++new_back_iterator_;
								}
							}

							else
							{
								pointer new_back_iterator_ = _newback_->begin_;

								for (pointer iterator_ = core_.back_module_->begin_; iterator_ != (core_.back_ + 1); ++iterator_)
								{
									*new_back_iterator_ = *iterator_;

									++new_back_iterator_;
								}
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->compress_(): Inner array can neither be moved nor copied!"));
						}

						try
						{
							core_.free_module(core_.back_module_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						core_.back_module_ = _newback_;
						core_.back_ = (core_.back_module_->end_ - 1);
					}

					if (core_.front_ != core_.front_module_->begin_)
					{
						module_pointer new_front_ = nullptr;

						try
						{
							new_front_ = core_.new_module(static_cast<size_type>(core_.front_module_->end_ - core_.front_), nullptr, core_.back_module_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						core_.back_module_->antecessor_ = new_front_;

						if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								pointer new_front_iterator_ = new_front_->begin_;

								for (pointer iterator_ = core_.front_; iterator_ != core_.front_module_->end_; ++iterator_)
								{
									::new(new_front_iterator_) value_type(std::move(*iterator_));

									iterator_->~value_type();

									++new_front_iterator_;
								}
							}

							else
							{
								pointer new_front_iterator_ = new_front_->begin_;

								for (pointer iterator_ = core_.front_; iterator_ != core_.front_module_->end_; ++iterator_)
								{
									*new_front_iterator_ = std::move(*iterator_);

									++new_front_iterator_;
								}
							}
						}

						else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
						{
							if (std::is_copy_constructible_v<value_type>)
							{
								pointer new_front_iterator_ = new_front_->begin_;

								for (pointer iterator_ = core_.front_; iterator_ != core_.front_module_->end_; ++iterator_)
								{
									::new(new_front_iterator_) value_type(*iterator_);

									iterator_->~value_type();

									++new_front_iterator_;
								}
							}

							else
							{
								pointer new_front_iterator_ = new_front_->begin_;

								for (pointer iterator_ = core_.front_; iterator_ != core_.front_module_->end_; ++iterator_)
								{
									*new_front_iterator_ = *iterator_;

									++new_front_iterator_;
								}
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->compress_(): Inner array can neither be moved nor copied!"));
						}

						try
						{
							core_.free_module(core_.front_module_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						core_.front_module_ = new_front_;
						core_.front_ = core_.front_module_->begin_;
					}
				}

				else
				{
					if (core_.front_ != core_.front_module_->begin_)
					{
						module_pointer front_successor_ = core_.front_module_->successor_;
						module_pointer new_front_ = nullptr;

						size_type frontsize__ = static_cast<size_type>(core_.front_module_->end_ - core_.front_);

						try
						{
							new_front_ = core_.new_module(frontsize__, nullptr, front_successor_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						front_successor_->antecessor_ = new_front_;

						if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								pointer new_front_iterator_ = new_front_->begin_;

								for (pointer iterator_ = core_.front_; iterator_ != core_.front_module_->end_; ++iterator_)
								{
									::new(new_front_iterator_) value_type(std::move(*iterator_));

									iterator_->~value_type();

									++new_front_iterator_;
								}
							}

							else
							{
								pointer new_front_iterator_ = new_front_->begin_;

								for (pointer iterator_ = core_.front_; iterator_ != core_.front_module_->end_; ++iterator_)
								{
									*new_front_iterator_ = std::move(*iterator_);

									++new_front_iterator_;
								}
							}
						}

						else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
						{
							if (std::is_copy_constructible_v<value_type>)
							{
								pointer new_front_iterator_ = new_front_->begin_;

								for (pointer iterator_ = core_.front_; iterator_ != core_.front_module_->end_; ++iterator_)
								{
									::new(new_front_iterator_) value_type(*iterator_);

									iterator_->~value_type();

									++new_front_iterator_;
								}
							}

							else
							{
								pointer new_front_iterator_ = new_front_->begin_;

								for (pointer iterator_ = core_.front_; iterator_ != core_.front_module_->end_; ++iterator_)
								{
									*new_front_iterator_ = *iterator_;

									++new_front_iterator_;
								}
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->compress_(): Inner array can neither be moved nor copied!"));
						}

						try
						{
							core_.free_module(core_.front_module_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						core_.front_module_ = new_front_;
						core_.front_ = core_.front_module_->begin_;
					}

					if (core_.back_ != (core_.back_module_->end_ - 1))
					{
						module_pointer back_antecessor_ = core_.back_module_->antecessor_;
						module_pointer _newback_ = nullptr;

						size_type back_size_ = static_cast<size_type>((core_.back_ + 1) - core_.back_module_->begin_);

						try
						{
							_newback_ = core_.new_module(back_size_, back_antecessor_, nullptr);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						back_antecessor_->successor_ = _newback_;

						if (std::is_move_constructible_v<value_type> || std::is_move_assignable_v<value_type>)
						{
							if (std::is_move_constructible_v<value_type>)
							{
								pointer new_back_iterator_ = _newback_->begin_;

								for (pointer iterator_ = core_.back_module_->begin_; iterator_ != (core_.back_ + 1); ++iterator_)
								{
									::new(new_back_iterator_) value_type(std::move(*iterator_));

									iterator_->~value_type();

									++new_back_iterator_;
								}
							}

							else
							{
								pointer new_back_iterator_ = _newback_->begin_;

								for (pointer iterator_ = core_.back_module_->begin_; iterator_ != (core_.back_ + 1); ++iterator_)
								{
									*new_back_iterator_ = std::move(*iterator_);

									++new_back_iterator_;
								}
							}
						}

						else if (std::is_copy_constructible_v<value_type> || std::is_copy_assignable_v<value_type>)
						{
							if (std::is_copy_constructible_v<value_type>)
							{
								pointer new_back_iterator_ = _newback_->begin_;

								for (pointer iterator_ = core_.back_module_->begin_; iterator_ != (core_.back_ + 1); ++iterator_)
								{
									::new(new_back_iterator_) value_type(*iterator_);

									iterator_->~value_type();

									++new_back_iterator_;
								}
							}

							else
							{
								pointer new_back_iterator_ = _newback_->begin_;

								for (pointer iterator_ = core_.back_module_->begin_; iterator_ != (core_.back_ + 1); ++iterator_)
								{
									*new_back_iterator_ = *iterator_;

									++new_back_iterator_;
								}
							}
						}

						else
						{
							throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
								std::string(">->compress_(): Inner array can neither be moved nor copied!"));
						}

						try
						{
							core_.free_module(core_.back_module_);
						}

						catch (sequence_error error_)
						{
							throw;
						}

						core_.back_module_ = _newback_;
						core_.back_ = (core_.back_module_->end_ - 1);
					}
				}
			}
		}

	public:
		DT0_CONSTEXPR20 void set_reserve_capacity(const size_type new_capacity)
		{
			if ((new_capacity == 0) || (new_capacity > data_reserve_limit)) {
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">->set_reserve_capacity(const size_type): Invalid heap module data reserve capacity!"));
			}

			heap_module_reserve_capacity_ = new_capacity;
		}

		DT0_CONSTEXPR20 void push_front(const_reference val)
		{
			try {
				this->write_to_front_<const_reference>(val);
			} catch (sequence_error error_) {
				throw;
			}
		}

		DT0_CONSTEXPR20 void push_front(universal_reference val)
		{
			try {
				this->write_to_front_<universal_reference>(std::move(val));
			} catch (sequence_error error_) {
				throw;
			}
		}

		DT0_CONSTEXPR20 void push_back(const_reference val)
		{
			try {
				this->write_to_back_<const_reference>(val);
			} catch (sequence_error error_) {
				throw;
			}
		}

		DT0_CONSTEXPR20 void push_back(universal_reference val)
		{
			try {
				this->write_to_back_<universal_reference>(std::move(val));
			} catch (sequence_error error_) {
				throw;
			}
		}

		DT0_CONSTEXPR20 iterator insert(iterator left, iterator right, const_reference val)
		{
			iterator find_left_ = this->find(*left);
			iterator find_right_ = this->find(*right);

			if ((find_left_ == this->end()) || (find_right_ == this->end())) {
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">->insert(iterator, iterator, const_reference): Invalid iterators provided, no such values exist!"));
			}

			if ((left + 1) != right) {
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">->insert(iterator, iterator, const_reference): Invalid iterators provided!"));
			}

			try 
			{
				iterator output_ = nullptr;

				if (((left == this->rend()) || (left == this->begin())) && ((right == this->begin()) || (right == this->rend())))
				{
					this->write_to_front_<const_reference>(val);

					output_ = std::move(this->begin());
				}

				else if (((left == this->rbegin()) || (left == this->end())) && ((right == this->end()) || (right == this->rbegin())))
				{
					this->write_to_back_<const_reference>(val);

					output_ = std::move(this->rbegin());
				}

				else output_ = std::move(this->insert_<const_reference>(std::move(left), std::move(right), val));

				return output_;
			} catch (sequence_error error_) {
				throw;
			}
		}

		DT0_CONSTEXPR20 iterator insert(iterator left, iterator right, universal_reference val)
		{
			iterator find_left_ = this->find(*left);
			iterator find_right_ = this->find(*right);

			if((find_left_ == this->end()) || (find_right_ == this->end())) {
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">->insert(iterator, iterator, universal_reference): Invalid iterators provided, no such values exist!"));
			}

			if ((left + 1) != right) {
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">->insert(iterator, iterator, universal_reference): Invalid iterators provided!"));
			}

			try
			{
				iterator output_ = nullptr;

				if (((left == this->rend()) || (left == this->begin())) && ((right == this->begin()) || (right == this->rend())))
				{
					this->write_to_front_<universal_reference>(std::move(val));

					output_ = std::move(this->begin());
				}

				else if (((left == this->rbegin()) || (left == this->end())) && ((right == this->end()) || (right == this->rbegin())))
				{
					this->write_to_back_<universal_reference>(std::move(val));

					output_ = std::move(this->rbegin());
				}

				else output_ = std::move(this->insert_<universal_reference>(std::move(left), std::move(right), std::move(val)));

				return output_;
			} catch (sequence_error error_) {
				throw;
			}
		}

		template <typename... Args>
		DT0_CONSTEXPR20 void emplace_front(Args&&... constructor_args)
		{
			try {
				this->write_to_front_<universal_reference>(std::move(value_type(std::forward<Args>(constructor_args)...)));
			} catch (sequence_error error_) {
				throw;
			}
		}

		template <typename... Args>
		DT0_CONSTEXPR20 void emplace_back(Args&&... constructor_args)
		{
			try {
				this->write_to_back_<universal_reference>(std::move(value_type(std::forward<Args>(constructor_args)...)));
			} catch (sequence_error error_) {
				throw;
			}
		}

		template <typename... Args>
		DT0_CONSTEXPR20 iterator emplace(iterator left, iterator right, Args&&... constructor_args)
		{
			iterator find_left_ = this->find(*left);
			iterator find_right_ = this->find(*right);

			if ((find_left_ == this->end()) || (find_right_ == this->end())) {
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">->emplace(iterator, iterator, Args&&...): Invalid iterators provided, no such values exist!"));
			}

			if ((left + 1) != right) {
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">->emplace(iterator, iterator, Args&&...): Invalid iterators provided!"));
			}

			try
			{
				iterator output_ = nullptr;

				if (((left == this->rend()) || (left == this->begin())) && ((right == this->begin()) || (right == this->rend())))
				{
					this->write_to_front_<universal_reference>(std::move(value_type(std::forward<Args>(constructor_args)...)));

					output_ = std::move(this->begin());
				}

				else if (((left == this->rbegin()) || (left == this->end())) && ((right == this->end()) || (right == this->rbegin())))
				{
					this->write_to_back_<universal_reference>(std::move(value_type(std::forward<Args>(constructor_args)...)));

					output_ = std::move(this->rbegin());
				}

				else output_ = std::move(this->insert_<universal_reference>(std::move(left), std::move(right), std::move(value_type(std::forward<Args>(constructor_args)...))));

				return output_;
			} catch (sequence_error error_) {
				throw;
			}
		}

		DT0_CONSTEXPR20 void prepend_range(std::initializer_list<value_type>&& range)
		{
			try {
				for (auto iterator_ = (range.end() - 1); iterator_ != (range.begin() - 1); --iterator_) {
					this->write_to_front_<const_reference>(*iterator_);
				}
			} catch (sequence_error error_) {
				throw;
			}
		}

		template <typename Range_Type>
		DT0_CONSTEXPR20 void prepend_range(Range_Type range)
		{
			if (std::is_reference_v<Range_Type>)
			{
				try
				{
					if (typeid(Range_Type) != typeid(sequence<value_type>))
					{
						for (auto iterator_ = range.rbegin(); iterator_ != range.rend(); ++iterator_) {
							this->write_to_front_<const_reference>(*iterator_);
						}
					}

					else
					{
						for (auto iterator_ = range.rbegin(); iterator_ != range.rend(); --iterator_) {
							this->write_to_front_<const_reference>(*iterator_);
						}
					}
				} catch (sequence_error error_) {
					throw;
				}
			}

			else
			{
				try
				{
					if (typeid(Range_Type) != typeid(sequence<value_type>))
					{
						for (auto iterator_ = range.rbegin(); iterator_ != range.rend(); ++iterator_) {
							this->write_to_front_<universal_reference>(std::move(*iterator_));
						}
					}

					else
					{
						for (auto iterator_ = range.rbegin(); iterator_ != range.rend(); --iterator_) {
							this->write_to_front_<universal_reference>(std::move(*iterator_));
						}
					}
				} catch (sequence_error error_) {
					throw;
				}
			}
		}

		DT0_CONSTEXPR20 void append_range(std::initializer_list<value_type>&& range)
		{
			try {
				for (auto iterator_ = range.begin(); iterator_ != range.end(); ++iterator_) {
					this->write_to_back_<const_reference>(*iterator_);
				}
			} catch (sequence_error error_) {
				throw;
			}
		}

		template <typename Range_Type>
		DT0_CONSTEXPR20 void append_range(Range_Type range)
		{
			if (std::is_reference_v<Range_Type>)
			{
				try {
					for (auto iterator_ = range.begin(); iterator_ != range.end(); ++iterator_) {
						this->write_to_back_<const_reference>(*iterator_);
					}
				} catch (sequence_error error_) {
					throw;
				}
			}

			else
			{
				try {
					for (auto iterator_ = range.begin(); iterator_ != range.end(); ++iterator_) {
						this->write_to_back_<universal_reference>(std::move(*iterator_));
					}
				} catch (sequence_error error_) {
					throw;
				}
			}
		}

		DT0_CONSTEXPR20 void pop_front()
		{
			try {
				this->free_from_front_();
			} catch (sequence_error error_) {
				throw;
			}
		}

		DT0_CONSTEXPR20 void pop_back()
		{
			try {
				this->free_from_back_();
			} catch (sequence_error error_) {
				throw;
			}
		}

		DT0_CONSTEXPR20 void erase(iterator pos)
		{
			iterator _find_out = this->find(*pos);

			if (_find_out == this->end())
			{
				throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
					std::string(">->erase(iterator)->find(const value_type): No such value exists!"));
			}

			try
			{
				if (pos == this->begin())
					this->free_from_front_();

				else if (pos == this->rbegin())
					this->free_from_back_();

				else this->erase_(std::move(pos));
			} catch (sequence_error error_) {
				throw;
			}
		}

		DT0_CONSTEXPR20 void clear()
		{
			if (!this->empty())
			{
				try
				{
					this->free_sequence_();
				}

				catch (sequence_error error_)
				{
					throw;
				}
			}
		}

		DT0_NODISCARD DT0_CONSTEXPR20 iterator find(const value_type val) const DT0_NOEXCEPT
		{
			iterator output_ = this->begin();

			while (output_ != this->end())
			{
				if (*output_ == val) break;

				++output_;
			}

			return output_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 iterator begin() const DT0_NOEXCEPT
		{
			return iterator(core_.front_module_, core_.front_);
		}

		DT0_NODISCARD DT0_CONSTEXPR20 iterator end() const DT0_NOEXCEPT
		{
			return iterator(core_.back_module_, (core_.back_ + 1));
		}

		DT0_NODISCARD DT0_CONSTEXPR20 iterator rbegin() const DT0_NOEXCEPT
		{
			return iterator(core_.back_module_, core_.back_);
		}

		DT0_NODISCARD DT0_CONSTEXPR20 iterator rend() const DT0_NOEXCEPT
		{
			return iterator(core_.front_module_, (core_.front_ - 1));
		}

		DT0_NODISCARD DT0_CONSTEXPR20 const size_type size() const
		{
			size_type _counter = 0;

			if (core_.front_module_ == core_.back_module_)
			{
				_counter = static_cast<size_type>((core_.back_ + 1) - core_.front_);
			}

			else if ((core_.front_module_->successor_ == core_.back_module_) && (core_.back_module_->antecessor_ == core_.front_module_))
			{
				_counter = (static_cast<size_type>(core_.front_module_->end_ - core_.front_) + static_cast<size_type>((core_.back_ + 1) - core_.back_module_->begin_));
			}

			else
			{
				_counter = (static_cast<size_type>(core_.front_module_->end_ - core_.front_) + static_cast<size_type>((core_.back_ + 1) - core_.back_module_->begin_));

				module_pointer iterator_ = nullptr;

				if (core_.front_module_->successor_ != nullptr)
					iterator_ = core_.front_module_->successor_;

				else
				{
					throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
						std::string(">->capacity(): Successor pointer was null, could not fully calculate size!"));
				}

				while (iterator_ != core_.back_module_)
				{
					_counter += static_cast<size_type>(iterator_->end_ - iterator_->begin_);

					if (iterator_->successor_ != nullptr)
						iterator_ = iterator_->successor_;

					else
					{
						throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
							std::string(">->capacity(): Successor pointer was null, could not fully calculate size!"));
					}
				}
			}

			const size_type size_ = _counter;

			return size_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 const size_type capacity() const
		{
			size_type _counter = 0;

			module_pointer iterator_ = core_.front_module_;

			while (iterator_ != core_.back_module_)
			{
				_counter += static_cast<size_type>(iterator_->end_ - iterator_->begin_);

				if (iterator_->successor_ != nullptr)
					iterator_ = iterator_->successor_;

				else
				{
					throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
						std::string(">->capacity(): Successor pointer was null, could not fully calculate capacity!"));
				}
			}

			_counter += static_cast<size_type>(iterator_->end_ - iterator_->begin_);

			const size_type _capacity = _counter;

			return _capacity;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 const size_type module_count() const
		{
			size_type _counter = 0;

			module_pointer iterator_ = core_.front_module_;

			while (iterator_ != core_.back_module_)
			{
				++_counter;

				if (iterator_->successor_ != nullptr)
					iterator_ = iterator_->successor_;

				else
				{
					throw sequence_error(std::string("dt0::sequence<") + std::string(typeid(value_type).name()) +
						std::string(">->module_count(): Successor pointer was null, could not fully calculate capacity!"));
				}
			}

			_counter += 1;

			const size_type _module_count = _counter;

			return _module_count;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 const size_type modulesize_() const DT0_NOEXCEPT
		{
			return (sizeof(module_type) + (heap_module_reserve_capacity_ * sizeof(value_type)));
		}

		DT0_NODISCARD DT0_CONSTEXPR20 const_reference front() const DT0_NOEXCEPT
		{
			return *core_.front_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 const_reference back() const DT0_NOEXCEPT
		{
			return *core_.back_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 reference front() DT0_NOEXCEPT
		{
			return *core_.front_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 reference back() DT0_NOEXCEPT
		{
			return *core_.back_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 bool empty() const DT0_NOEXCEPT
		{
			if ((core_.front_ == nullptr) && (core_.back_ == nullptr))
				return true;

			return false;
		}

		DT0_CONSTEXPR20 void shrink_to_fit()
		{
			try
			{
				this->compress_();
			}

			catch (sequence_error error_)
			{
				throw;
			}
		}

		DT0_CONSTEXPR20 void resize(const size_type newsize_)
		{
			try {
				while (this->size() != newsize_) {
					this->free_from_back_();
				}
			} catch (sequence_error error_) {
				throw;
			}
		}

		DT0_NODISCARD DT0_CONSTEXPR20 allocator_type get_allocator() const DT0_NOEXCEPT
		{
			return allocator_type();
		}

		DT0_NODISCARD DT0_CONSTEXPR20 size_type reserve_capacity() const DT0_NOEXCEPT
		{
			return heap_module_reserve_capacity_;
		}

	private:
		/* Cluster unit core */
		sequence_layout<value_type, allocator_type> core_;

		/* The capacity of the reserved data space of each heap module 
		(excludes modules that are created or reallocated on insertion) */
		size_type heap_module_reserve_capacity_ = 4;
	};
}

#endif /* DT0_SEQUENCE_HPP */
