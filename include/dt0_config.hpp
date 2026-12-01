/*
 * dt0-sequence (dt0_config.hpp) - Segmented Double-Ended Chunked Container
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

#ifndef DT0_CONFIG_HPP
#define DT0_CONFIG_HPP

#ifndef __cplusplus
#error "DT0: C++ expected!"
#endif

#ifndef DT0_ON_CLANG
    #ifdef __clang__
        #define DT0_ON_CLANG 1
    #else
        #define DT0_ON_CLANG 0
    #endif
#endif

#if DT0_ON_CLANG
#define DT0_CLANG __clang__
#endif

#ifndef DT0_ON_GNUG
    #ifdef __GNUG__
        #define DT0_ON_GNUG 1
    #else
        #define DT0_ON_GNUG 0
    #endif
#endif

#if DT0_ON_GNUG
#define DT0_GNUG __GNUG__
#endif

#ifndef DT0_ON_MSVC
    #ifdef _MSC_VER
        #define DT0_ON_MSVC 1
    #else
        #define DT0_ON_MSVC 0
    #endif
#endif

#if DT0_ON_MSVC
#define DT0_MSVC _MSC_VER
#endif

#ifndef DT0_ON_SUPPORTED_COMPILER
    #if defined(DT0_CLANG) || defined(DT0_GNUG) || defined(DT0_MSVC)
        #define DT0_ON_SUPPORTED_COMPILER 1
    #else   
        #define DT0_ON_SUPPORTED_COMPILER 0
    #endif
#endif

#if DT0_ON_SUPPORTED_COMPILER
    #if DT0_ON_CLANG
        #define DT0_COMPILER DT0_CLANG
    #elif DT0_ON_GNUG
        #define DT0_COMPILER DT0_GNUG
    #else
        #define DT0_COMPILER DT0_MSVC
    #endif
#endif

#ifndef DT0_COMPILER
#error "DT0: No supported compiler!"
#endif

#ifndef DT0_ON_AMD64
    #if defined(__amd64__) || defined(_M_AMD64)
        #define DT0_ON_AMD64 1
    #else
        #define DT0_ON_AMD64 0
    #endif
#endif

#if DT0_ON_AMD64  
    #if DT0_ON_SUPPORTED_COMPILER
        #if DT0_ON_CLANG || DT0_ON_GNUG
            #define DT0_AMD64 __amd64__
        #else
            #define DT0_AMD64 _M_AMD64
        #endif
    #endif
#endif

#ifndef DT0_ON_x86_64
    #if defined(__x86_64__) || defined(_M_X64)
        #define DT0_ON_x86_64 1
    #else
        #define DT0_ON_x86_64 0
    #endif
#endif

#if DT0_ON_x86_64  
    #if DT0_ON_SUPPORTED_COMPILER
        #if DT0_ON_CLANG || DT0_ON_GNUG
            #define DT0_x86_64 __x86_64__
        #else
            #define DT0_x86_64 _M_X64
        #endif
    #endif
#endif

#ifndef DT0_ON_SUPPORTED_ARCHITECTURE
    #if defined(DT0_AMD64) || defined(DT0_x86_64)
        #define DT0_ON_SUPPORTED_ARCHITECTURE 1
    #else
        #define DT0_ON_SUPPORTED_ARCHITECTURE 0
    #endif
#endif

#if DT0_ON_SUPPORTED_ARCHITECTURE
    #if DT0_ON_AMD64
        #define DT0_ARCHITECTURE DT0_AMD64
    #else
        #define DT0_ARCHITECTURE DT0_x86_64
    #endif
#endif

#ifndef DT0_ON_WINDOWS64
    #ifdef _WIN64
        #define DT0_ON_WINDOWS64 1
    #else
        #define DT0_ON_WINDOWS64 0
    #endif
#endif

#if DT0_ON_WINDOWS64
#define DT0_WINDOWS64 _WIN64
#endif

#ifndef DT0_ON_LINUX64
    #if defined(__linux__) && DT0_ON_SUPPORTED_ARCHITECTURE
        #define DT0_ON_LINUX64 1
    #else
        #define DT0_ON_LINUX64 0
    #endif
#endif

#if DT0_ON_LINUX64
#define DT0_LINUX64 __linux__
#endif

#ifndef DT0_ON_SUPPORTED_OPERATING_SYSTEM
    #if defined(DT0_WINDOWS64) || defined(DT0_LINUX64)
        #define DT0_ON_SUPPORTED_OPERATING_SYSTEM 1
    #else
        #define DT0_ON_SUPPORTED_OPERATING_SYSTEM 0
    #endif
#endif

#if DT0_ON_SUPPORTED_OPERATING_SYSTEM
    #if DT0_ON_WINDOWS64
        #define DT0_OPERATING_SYSTEM DT0_WINDOWS64
    #else
        #define DT0_OPERATING_SYSTEM DT0_LINUX64
    #endif
#endif

#ifndef DT0_OPERATING_SYSTEM
#error "DT0: No supported operating system found!"
#endif

#endif /* DT0_CONFIG_HPP */