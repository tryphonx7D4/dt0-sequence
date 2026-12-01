/*
 * dt0-sequence (sequence_error.hpp) - Segmented Double-Ended Chunked Container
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

#ifndef DT0_SEQUENCE_ERROR_HPP
#define DT0_SEQUENCE_ERROR_HPP

#include <dt0_cpp.hpp>

#include <stdexcept>
#include <string>
#include <utility>

namespace dt0
{
    /* sequence error */
	class sequence_error : public std::runtime_error
	{
	private:
		using base_class = std::runtime_error;

    public:
		explicit sequence_error(char const* const message) DT0_NOEXCEPT : base_class(message) {}

		sequence_error(const std::string& message) DT0_NOEXCEPT : base_class(message.c_str()) {}

		sequence_error(std::string&& message) DT0_NOEXCEPT : base_class(message.c_str()) {}

		sequence_error(const sequence_error& other) DT0_NOEXCEPT : base_class(other) {}

		sequence_error(sequence_error&& other) DT0_NOEXCEPT : base_class(std::move(other)) {}

		~sequence_error() DT0_NOEXCEPT = default;

		const sequence_error& operator=(const sequence_error& other) DT0_NOEXCEPT{
			base_class::operator=(other);
			return *this;
		}

		const sequence_error& operator=(sequence_error&& other) DT0_NOEXCEPT{
			base_class::operator=(std::move(other));
			return *this;
		}
	};
}

#endif /* DT0_SEQUENCE_ERROR_HPP */