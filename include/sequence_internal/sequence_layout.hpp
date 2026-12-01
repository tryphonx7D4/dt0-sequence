/*
 * dt0-sequence (sequence_layout.hpp) - Segmented Double-Ended Chunked Container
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

#ifndef DT0_SEQUENCE_LAYOUT_HPP
#define DT0_SEQUENCE_LAYOUT_HPP

#include <sequence_internal/sequence_types.hpp>

namespace dt0
{
    template <typename Type, typename Allocator>
    class sequence_layout : public Allocator
	{
	public:
        using pointer           = typename sequence_types<Type, Allocator>::pointer;
        using module_pointer    = typename sequence_types<Type, Allocator>::module_pointer;

		DT0_CONSTEXPR20 sequence_layout() DT0_NOEXCEPT : front_(nullptr), back_(nullptr), front_module_(nullptr), back_module_(nullptr) {}

        sequence_layout(const sequence_layout&) = delete;
        sequence_layout& operator=(const sequence_layout&) = delete;

        sequence_layout(sequence_layout&&) = delete;
        sequence_layout& operator=(sequence_layout&&) = delete;

		DT0_CONSTEXPR20 ~sequence_layout() DT0_NOEXCEPT = default;

        /* sequence core variables, they are responsible for insertion and deletion of elements,
		and also keep track of the bounds of the container */
		pointer         front_;
		pointer         back_;
		module_pointer  front_module_;
		module_pointer  back_module_;
	};
}

#endif /* DT0_SEQUENCE_LAYOUT_HPP */