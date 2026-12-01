/*
 * dt0-sequence (sequence_allocator.hpp) - Segmented Double-Ended Chunked Container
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

#ifndef DT0_SEQUENCE_ALLOCATOR_HPP
#define DT0_SEQUENCE_ALLOCATOR_HPP

#include <dt0_cpp.hpp>

#include <sequence_internal/sequence_error.hpp>

#if DT0_ON_SUPPORTED_OPERATING_SYSTEM
    #if DT0_ON_WINDOWS64
        #include <Windows.h>
    #else
        #include <sys/mman.h>
        #include <unistd.h>
    #endif
#endif

#include <new>
#include <cstdint>
#include <cstddef>

namespace dt0
{
    /* sequence allocator */
	template <typename Type>
	class sequence_allocator
	{
	public:
		/* Heap module data */
		class sequence_heap_module
		{
		public:
			using pointer = Type*;
			using module_pointer = sequence_heap_module*;

			sequence_heap_module() DT0_NOEXCEPT = default;

			sequence_heap_module(pointer const front, pointer const back,
				module_pointer const previous, module_pointer const next)
				DT0_NOEXCEPT : begin_(front), end_(back), antecessor_(previous), successor_(next)
			{}

			sequence_heap_module(const sequence_heap_module&) = delete;
			sequence_heap_module& operator=(const sequence_heap_module&) = delete;

			sequence_heap_module(sequence_heap_module&&) = delete;
			sequence_heap_module& operator=(sequence_heap_module&&) = delete;

			~sequence_heap_module() DT0_NOEXCEPT = default;

			pointer  begin_;
			pointer  end_;
			module_pointer antecessor_;
			module_pointer successor_;
		};

        using module_type               = sequence_heap_module;
        using module_pointer            = sequence_heap_module*;
        using const_module_pointer      = const sequence_heap_module*;
        using fixed_module_pointer      = sequence_heap_module* const;
        using immutable_module_pointer  = const sequence_heap_module* const;

        using generic_pointer           = void*;
        using byte_pointer              = std::uint8_t*;

		using value_type                = Type;
        using pointer                   = Type*;
        using reference                 = Type&;
		using const_reference           = const Type&;
		using universal_reference       = Type&&;
		using size_type                 = std::size_t;

		DT0_CONSTEXPR20 sequence_allocator() DT0_NOEXCEPT = default;

		sequence_allocator(const sequence_allocator&) = delete;
		sequence_allocator& operator=(const sequence_allocator&) = delete;

		sequence_allocator(sequence_allocator&&) = delete;
		sequence_allocator& operator=(sequence_allocator&&) = delete;

		DT0_CONSTEXPR20 ~sequence_allocator() DT0_NOEXCEPT = default;

	#if DT0_ON_WINDOWS64
		DT0_CONSTEXPR20 void set_heap()
		{
			heap_ = GetProcessHeap();

			if (heap_ == nullptr)
			{
				throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
					std::string(">->set_heap()->WINAPI:\nGetProcessHeap() failed to retrieve default heap of the calling process!"));
			}
		}

		DT0_CONSTEXPR20 void set_heap(const size_type init_size, const size_type max_size)
		{
			heap_ = HeapCreate(HEAP_CREATE_ENABLE_EXECUTE, init_size, max_size);

			if (heap_ == nullptr)
			{
				throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
					std::string(">->set_heap(const size_type, const size_type)->WINAPI:\nHeapCreate(DWORD, SIZE_T, SIZE_T) failed to create private heap!"));
			}

			auto result_ = HeapLock(heap_);

			if (result_ != TRUE)
			{
				throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
					std::string(">->set_heap(const size_type, const size_type)->WINAPI:\nHeapLock(HANDLE) failed to lock private heap!"));
			}
		}

		DT0_CONSTEXPR20 void free_heap()
		{
			if (heap_ == nullptr)
			{
				throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
					std::string(">->free_heap(): Heap pointer is null!"));
			}

			if (GetProcessHeap() == nullptr)
			{
				throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
					std::string(">->free_heap()->WINAPI:\nGetProcessHeap() failed to retrieve default heap of the calling process!"));
			}

			if (heap_ != GetProcessHeap())
			{
				auto result_ = HeapUnlock(heap_);

				if (result_ != TRUE)
				{
					throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
						std::string(">->free_heap()->WINAPI:\nHeapUnlock(HANDLE) failed to unlock private heap!"));
				}

				result_ = HeapDestroy(heap_);

				if (result_ != TRUE)
				{
					throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
						std::string(">->free_heap()->WINAPI:\nHeapDestroy(HANDLE) failed to destroy private heap!"));
				}

				heap_ = nullptr;
			}
		}
	#endif

		DT0_NODISCARD DT0_CONSTEXPR20 module_pointer new_module(const size_type array_size_bytes, module_pointer const previous, module_pointer const next)
		{
		#if DT0_ON_WINDOWS64
			if (heap_ != nullptr)
			{
				byte_pointer new_chunk_ = reinterpret_cast<byte_pointer>(HeapAlloc(heap_, 0, (sizeof(module_type) + (array_size_bytes * sizeof(value_type)))));

				if (new_chunk_ == nullptr)
				{
					throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
						std::string(">->\nnew_module(const size_type, module_pointer const, module_pointer const)->WINAPI:\nHeapAlloc(HANDLE, DWORD, SIZE_T) failed to allocate new chunk!"));
				}

				module_pointer output_ = reinterpret_cast<module_pointer>(new_chunk_);

				::new(output_) module_type(reinterpret_cast<pointer>((new_chunk_ + sizeof(module_type))),
					reinterpret_cast<pointer>((new_chunk_ + (sizeof(module_type) + (array_size_bytes * sizeof(value_type))))),
					previous, next);

				return output_;
			}

			else
			{
				throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
					std::string(">->\nnew_module(const size_type, module_pointer const, module_pointer const):\nHeap pointer is null!"));
			}

		#else
			try
			{
				byte_pointer new_chunk_ = reinterpret_cast<byte_pointer>(::operator new((sizeof(module_type) + (array_size_bytes * sizeof(value_type)))));
			}

			catch (std::exception error_)
			{
				throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
					std::string(">\nnew_module(const size_type, module_pointer const, module_pointer const)->\n::operator new(size_type): ") +
					std::string(error_.what()));
			}

			module_pointer output_ = reinterpret_cast<module_pointer>(new_chunk_);

			::new(output_) module_type(reinterpret_cast<pointer>((new_chunk_ + sizeof(module_type))),
				reinterpret_cast<pointer>((new_chunk_ + (sizeof(module_type) + (array_size_bytes * sizeof(value_type))))),
				previous, next);

			return output_;
		#endif
		}

		DT0_CONSTEXPR20 void free_module(module_pointer current)
		{
		#if DT0_ON_WINDOWS64
			if (heap_ != nullptr)
			{
				current->~module_type();

				auto result_ = HeapFree(heap_, 0, reinterpret_cast<generic_pointer>(current));

				if (result_ != TRUE)
				{
					throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
						std::string(">->free_module(module_pointer)->WINAPI:\nHeapFree(HANDLE, DWORD, LPVOID) failed to deallocate heap module!"));
				}
			}

			else
			{
				throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
					std::string(">->free_module(module_pointer):\nHeap pointer is null!"));
			}

		#else
			try
			{
				::operator delete(reinterpret_cast<generic_pointer>(current), ((static_cast<size_type>(current_->end_ - current_->begin_) * sizeof(value_type)) + sizeof(module_type)))
			}

			catch (std::exception error_)
			{
				throw sequence_error(std::string("sequence_allocator<") + std::string(typeid(value_type).name()) +
					std::string(">->free_module(module_pointer)->\n::operator delete(void*, size_type): ") + std::string(error_.what()));
			}
		#endif
		}

	#if DT0_ON_WINDOWS64
		DT0_NODISCARD bool heap_pointer_null() const
		{
			if (heap_ == nullptr)
				return true;

			return false;
		}
	#endif

    #if DT0_ON_WINDOWS64
	private:
		/* Core heap */
		generic_pointer heap_ = nullptr;
    #endif
	};
}

#endif /* DT0_SEQUENCE_ALLOCATOR_HPP */