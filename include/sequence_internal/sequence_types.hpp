/*
 * dt0-sequence (sequence_types.hpp) - Segmented Double-Ended Chunked Container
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

#ifndef DT0_SEQUENCE_TYPES_HPP
#define DT0_SEQUENCE_TYPES_HPP

#include <dt0_cpp.hpp>

#include <cstddef>
#include <type_traits>

namespace dt0
{
    template <typename Type, typename Allocator, bool valid_ = std::is_object<Type>::value>
    struct sequence_types
    {
        using allocator_type            = Allocator;

        using value_type                = Type;
		using module_type               = typename allocator_type::module_type;
        using pointer                   = Type*;
        using const_pointer             = const Type*;
        using fixed_pointer             = Type* const;
        using immutable_pointer         = const Type* const;
		using module_pointer            = typename allocator_type::module_pointer;
        using const_module_pointer      = typename allocator_type::const_module_pointer;
        using fixed_module_pointer      = typename allocator_type::fixed_module_pointer;
        using immutable_module_pointer  = typename allocator_type::immutable_module_pointer;
		using generic_pointer           = typename allocator_type::generic_pointer;
		using byte_pointer              = typename allocator_type::byte_pointer;
        using reference                 = Type&;
		using const_reference           = const Type&;
		using universal_reference       = Type&&;
		using size_type                 = std::size_t;
        using difference_type           = std::ptrdiff_t;
    };

    template <typename Type, typename Allocator>
	struct sequence_types<Type, Allocator, false>
    {
        static_assert(std::is_object<Type>::value, "dt0::sequence does not support reference of function types!");
    };
}

#endif /* DT0_SEQUENCE_TYPES_HPP */