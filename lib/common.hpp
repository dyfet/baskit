// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2025 David Sugar <tychosoft@gmail.com>

#pragma once

#include <type_traits>
#include <functional>
#include <utility>
#include <cstdint>
#include <cstddef>
#include <version>

#if __cplusplus < 202002L
#error C++20 Required
#endif

#ifdef __cpp_concepts
#include <concepts>
#endif

#if defined(__cpp_lib_expected) && __cpp_lib_expected >= 202202L
#include <expected>
#endif

#if defined(__EXCEPTIONS) || defined(_CPPUNWIND)
#ifndef __cpp_exceptions
#define __cpp_exceptions 1
#endif
#endif

#ifdef __cpp_exceptions
#include <stdexcept>
#endif

namespace local {
#ifdef __cpp_exceptions
using error = std::runtime_error;
using range = std::out_of_range;
using invalid = std::invalid_argument;
using overflow = std::overflow_error;
#endif

template <typename T = void>
constexpr auto offset_ptr(void *base, size_t offset) -> T * {
    return reinterpret_cast<T *>(static_cast<std::uint8_t *>(base) + offset);
}

template <typename T>
constexpr auto is_within_bounds(const T *ptr, const T *base, size_t count) {
    return ptr >= base && ptr < base + count;
}

template <typename T>
constexpr auto pow(T base, T exp) {
    static_assert(std::is_integral_v<T>, "pow requires integral types");
    T result = 1;
    while (exp) {
        if (exp & 1)
            result *= base;
        exp >>= 1;
        base *= base;
    }
    return result;
}

class init final {
public:
    using run_t = void (*)();

    explicit init(const run_t start, const run_t stop = {[] {}}) : exit_(stop) { start(); }
    init(const init&) = delete;
    ~init() { exit_(); }

    init& operator=(const init&) = delete;

private:
    const run_t exit_{[] {}};
};

template <typename T>
constexpr auto is(const T& object) {
    return static_cast<bool>(object);
}

template <typename T>
constexpr auto is_null(const T& ptr) {
    if constexpr (std::is_pointer_v<T>)
        return ptr == nullptr;
    else
        return !static_cast<bool>(ptr);
}
} // namespace local

using namespace local;
