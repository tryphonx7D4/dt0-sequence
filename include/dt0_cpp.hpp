/*
 * dt0-sequence (dt0_cpp.hpp) - Segmented Double-Ended Chunked Container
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

#ifndef DT0_CPP_HPP
#define DT0_CPP_HPP

#include <dt0_config.hpp>

#if DT0_ON_SUPPORTED_COMPILER
    #if DT0_ON_MSVC
        #define DT0_CPP_STD _MSVC_LANG
    #else
        #define DT0_CPP_STD __cplusplus
    #endif
#endif

#define DT0_CPP97 199711L
#define DT0_CPP11 201103L
#define DT0_CPP14 201402L
#define DT0_CPP17 201703L
#define DT0_CPP20 202002L
#define DT0_CPP23 202302L
#define DT0_CPP12 202603L

#ifndef DT0_ON_CPP11
    #if DT0_CPP_STD > DT0_CPP97
        #define DT0_ON_CPP11 1
    #else
        #define DT0_ON_CPP11 0
    #endif
#endif

#ifndef DT0_ON_CPP14
    #if DT0_CPP_STD > DT0_CPP11
        #define DT0_ON_CPP14 1
    #else
        #define DT0_ON_CPP14 0
    #endif
#endif

#ifndef DT0_ON_CPP17
    #if DT0_CPP_STD > DT0_CPP14
        #define DT0_ON_CPP17 1
    #else
        #define DT0_ON_CPP17 0
    #endif
#endif

#ifndef DT0_ON_CPP20
    #if DT0_CPP_STD > DT0_CPP17
        #define DT0_ON_CPP20 1
    #else
        #define DT0_ON_CPP20 0
    #endif
#endif

#ifndef DT0_ON_CPP23
    #if DT0_CPP_STD > DT0_CPP20
        #define DT0_ON_CPP23 1
    #else
        #define DT0_ON_CPP23 0
    #endif
#endif

#ifndef DT0_ON_CPP26
    #if DT0_CPP_STD > DT0_CPP23
        #define DT0_ON_CPP26 1
    #else
        #define DT0_ON_CPP26 0
    #endif
#endif

#if DT0_ON_CPP11
    #define DT0_NORETURN                [[noreturn]]
#else
    #define DT0_NORETURN
#endif

#if DT0_ON_CPP14
    #define DT0_DEPRECATED              [[deprecated]]
    #define DT0_DEPRECATED_(exp_)       [[deprecated(exp_)]]
#else
    #define DT0_DEPRECATED
    #define DT0_DEPRECATED_(exp_)
#endif

#if DT0_ON_CPP17
    #define DT0_NODISCARD               [[nodiscard]]
    #define DT0_MAYBE_UNUSED            [[maybe_unused]]
    #define DT0_FALLTHROUGH             [[fallthrough]]
#else
    #define DT0_NODISCARD
    #define DT0_MAYBE_UNUSED
    #define DT0_FALLTHROUGH
#endif

#if DT0_ON_CPP20
    #define DT0_NODISCARD_(exp_)        [[nodiscard(exp_)]]
    #define DT0_LIKELY                  [[likely]]
    #define DT0_UNLIKELY                [[unlikely]]
    #define DT0_NO_UNIQUE_ADDRESS       [[no_unique_address]]
#else
    #define DT0_NODISCARD_(exp_)    
    #define DT0_LIKELY        
    #define DT0_UNLIKELY      
    #define DT0_NO_UNIQUE_ADDRESS  
#endif

#if DT0_ON_CPP23
    #define DT0_ASSUME_(exp_)           [[assume(exp_)]]
#else
    #define DT0_ASSUME_(exp_)
#endif

#if DT0_ON_CPP26
    #define DT0_INDETERMINATE           [[indeterminate]]
#else
    #define DT0_INDETERMINATE
#endif

#if DT0_ON_CPP11
    #define DT0_CONSTEXPR               constexpr
    #define DT0_NOEXCEPT                noexcept
    #define DT0_NOEXCEPT_(exp_)         noexcept(exp_)
    #define DT0_FINAL                   final
#else
    #define DT0_CONSTEXPR
    #define DT0_NOEXCEPT
    #define DT0_NOEXCEPT_(exp_)
    #define DT0_FINAL
#endif

#if DT0_ON_CPP17
    #define DT0_CONSTEXPR17             constexpr
    #define DT0_NOEXCEPT17              noexcept
    #define DT0_NOEXCEPT17_(exp_)       noexcept(exp_)
    #define DT0_INLINE_CONSTEXPR17      inline constexpr
#else
    #define DT0_CONSTEXPR17
    #define DT0_NOEXCEPT17
    #define DT0_NOEXCEPT17_(exp_)
    #define DT0_INLINE_CONSTEXPR17      DT0_CONSTEXPR
#endif
    
#if DT0_ON_CPP20
    #define DT0_CONSTEXPR20             constexpr
    #define DT0_CONSTEVAL               consteval
    #define DT0_CONSTINIT               constinit
#else
    #define DT0_CONSTEXPR20
    #define DT0_CONSTEVAL
    #define DT0_CONSTINIT
#endif

#endif /* DT0_CPP_HPP */