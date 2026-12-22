// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <tychosoft@gmail.com>

#pragma once

#include "common.hpp"
#include <iostream>

namespace local {

inline bool warnings = true;
inline unsigned warned = 0;

[[noreturn]] inline void fatal(const std::string& from, unsigned line, unsigned pos, const std::string& text) {
    throw error(from + ":" + std::to_string(line) + ":" + std::to_string(pos) + ": fatal error:" + text);
}

inline void warn(const std::string& from, unsigned line, unsigned pos, const std::string& text) {
    std::string err = from + ":" + std::to_string(line) + ":" + std::to_string(pos) + ": warning:" + text;
    if (!warnings) throw error(err);
    ++warned;
    std::cerr << err << std::endl;
}
} // namespace local
