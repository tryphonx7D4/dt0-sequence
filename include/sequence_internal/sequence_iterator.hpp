/*
 * dt0-sequence (sequence_iterator.hpp) - Segmented Double-Ended Chunked Container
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

#ifndef DT0_SEQUENCE_ITERATOR_HPP
#define DT0_SEQUENCE_ITERATOR_HPP

#include <dt0_cpp.hpp>

namespace dt0
{
    template <typename Type, typename Module_Type>
	class sequence_iterator
	{
	public:
		using value_type                = Type;
		using module_type               = Module_Type;
        using pointer                   = Type*;
		using module_pointer            = Module_Type*;
        using reference                 = Type&;
		using const_reference           = const Type&;
		using universal_reference       = Type&&;
		using size_type                 = std::size_t;

		DT0_CONSTEXPR20 sequence_iterator() DT0_NOEXCEPT = default;

		DT0_CONSTEXPR20 sequence_iterator(std::nullptr_t) DT0_NOEXCEPT
		{
			core_.modules_iterator_ = nullptr;
			core_.values_iterator_ = nullptr;
		}

		DT0_CONSTEXPR20 sequence_iterator(module_pointer const current_module, pointer const current_value) DT0_NOEXCEPT
		{
			core_.modules_iterator_ = current_module;
			core_.values_iterator_ = current_value;
		}

		DT0_CONSTEXPR20 sequence_iterator(const sequence_iterator& other) DT0_NOEXCEPT
		{
			core_.modules_iterator_ = other.current_module();
			core_.values_iterator_ = other.current_value();
		}

		DT0_CONSTEXPR20 sequence_iterator(sequence_iterator&& other) DT0_NOEXCEPT
		{
			core_.modules_iterator_ = other.current_module();
			core_.values_iterator_ = other.current_value();
		}

		DT0_CONSTEXPR20 ~sequence_iterator() DT0_NOEXCEPT = default;

		DT0_NODISCARD DT0_CONSTEXPR20 module_pointer const current_module() const DT0_NOEXCEPT
		{
			return core_.modules_iterator_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 pointer const current_value() const DT0_NOEXCEPT
		{
			return core_.values_iterator_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 module_pointer const previous_module() const DT0_NOEXCEPT
		{
			return core_.modules_iterator_->antecessor_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 module_pointer const next_module() const DT0_NOEXCEPT
		{
			return core_.modules_iterator_->successor_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 pointer const array_begin() const DT0_NOEXCEPT
		{
			return core_.modules_iterator_->begin_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 pointer const array_end() const DT0_NOEXCEPT
		{
			return core_.modules_iterator_->end_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 pointer const array_rbegin() const DT0_NOEXCEPT
		{
			return (core_.modules_iterator_->end_ - 1);
		}

		DT0_NODISCARD DT0_CONSTEXPR20 pointer const array_rend() const DT0_NOEXCEPT
		{
			return (core_.modules_iterator_->begin_ - 1);
		}

		DT0_CONSTEXPR20 const sequence_iterator& operator= (std::nullptr_t) DT0_NOEXCEPT
		{
			core_.modules_iterator_ = nullptr;
			core_.values_iterator_ = nullptr;

			return *this;
		}

		DT0_CONSTEXPR20 const sequence_iterator& operator= (const sequence_iterator& other) DT0_NOEXCEPT
		{
			core_.modules_iterator_ = other.current_module();
			core_.values_iterator_ = other.current_value();

			return *this;
		}

		DT0_CONSTEXPR20 const sequence_iterator& operator= (sequence_iterator&& other) DT0_NOEXCEPT
		{
			core_.modules_iterator_ = other.current_module();
			core_.values_iterator_ = other.current_value();

			return *this;
		}

		pointer const operator-> () const
		{
			return core_.values_iterator_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 const_reference operator* () const DT0_NOEXCEPT
		{
			return *core_.values_iterator_;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 reference operator* () DT0_NOEXCEPT
		{
			return *core_.values_iterator_;
		}

		DT0_CONSTEXPR20 const sequence_iterator& operator++ () DT0_NOEXCEPT
		{
			++core_.values_iterator_;

			if (core_.values_iterator_ == core_.modules_iterator_->end_)
			{
				if (core_.modules_iterator_->successor_ != nullptr)
				{
					core_.modules_iterator_ = core_.modules_iterator_->successor_;
					core_.values_iterator_ = core_.modules_iterator_->begin_;
				}
			}

			return *this;
		}

		DT0_CONSTEXPR20 const sequence_iterator& operator-- () DT0_NOEXCEPT
		{
			--core_.values_iterator_;

			if (core_.values_iterator_ == (core_.modules_iterator_->begin_ - 1))
			{
				if (core_.modules_iterator_->antecessor_ != nullptr)
				{
					core_.modules_iterator_ = core_.modules_iterator_->antecessor_;
					core_.values_iterator_ = (core_.modules_iterator_->end_ - 1);
				}
			}

			return *this;
		}

		DT0_CONSTEXPR20 sequence_iterator operator++ (int) DT0_NOEXCEPT
		{
			sequence_iterator _output = *this;

			++(*this);

			return _output;
		}

		DT0_CONSTEXPR20 sequence_iterator operator-- (int) DT0_NOEXCEPT
		{
			sequence_iterator _output = *this;

			--(*this);

			return _output;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 sequence_iterator operator+ (const size_type offset) const DT0_NOEXCEPT
		{
			sequence_iterator _output = *this;

			for (size_type i = 0; i < offset; ++i)
				++_output;

			return _output;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 sequence_iterator operator- (const size_type offset) const DT0_NOEXCEPT
		{
			sequence_iterator _output = *this;

			for (size_type i = 0; i < offset; ++i)
				--_output;

			return _output;
		}

		DT0_CONSTEXPR20 const sequence_iterator& operator+= (const size_type offset) DT0_NOEXCEPT
		{
			for (size_type i = 0; i < offset; ++i)
				++(*this);

			return *this;
		}

		DT0_CONSTEXPR20 const sequence_iterator& operator-= (const size_type offset) DT0_NOEXCEPT
		{
			for (size_type i = 0; i < offset; ++i)
				--(*this);

			return *this;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 bool operator!= (const sequence_iterator& other) const DT0_NOEXCEPT
		{
			if (core_.values_iterator_ != other.current_value())
				return true;

			return false;
		}

		DT0_NODISCARD DT0_CONSTEXPR20 bool operator== (const sequence_iterator& other) const DT0_NOEXCEPT
		{
			if (core_.values_iterator_ == other.current_value())
				return true;

			return false;
		}

	private:
		struct iterator_core
		{
			pointer values_iterator_{};
			module_pointer modules_iterator_{};
		};

		iterator_core core_{ nullptr, nullptr };
	};
}

#endif /* DT0_SEQUENCE_ITERATOR_HPP */