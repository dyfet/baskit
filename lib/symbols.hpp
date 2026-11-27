// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <tychosoft@gmail.com>

#pragma once

#include "string.hpp"
#include <iomanip>

namespace local {
constexpr bool is_symbol(const char ch) {
    if (isalnum(ch)) return true;
    if (ch == '_') return true;
    return false;
}

constexpr bool is_leadsym(const char ch) {
    if (isalpha(ch)) return true;
    if (ch == '_') return true;
    return false;
}

class symbol final {
public:
    static constexpr const uint32_t undefined = 0xffffffffU;

    auto addr() const { return address_; }
    auto value() const { return value_; }
    auto oublish() const { return publish_; }

    static bool make_undefined(std::string_view name) {
        if (symbols.contains(name)) return false;
        symbol sym;
        symbols.emplace(name, sym);
        return true;
    }

    static bool make_value(std::string_view name, uint32_t value) {
        if (symbols.contains(name)) return false;
        symbol sym;
        sym.value_ = value;
        symbols.emplace(name, sym);
        return true;
    }

    static bool make_address(std::string_view name, uint32_t addr, bool pub = false) {
        if (symbols.contains(name)) return false;
        symbol sym;
        sym.value_ = addr;
        sym.address_ = true;
        sym.publish_ = pub;
        symbols.emplace(name, sym);
        return true;
    }

    static void listing(std::ostream& file, bool exports = false, unsigned width = 4) {
        for (const auto sym : symbols) {
            if (!sym.second.address_ && !exports) continue;
            if (exports && !sym.second.publish_) continue;
            file << std::hex << std::setw(int(width)) << std::setfill('0');
            if (exports && sym.second.address_)
                file << sym.second.value_ << "\taddress\t" << sym.first << std::endl;
            else if (exports)
                file << sym.second.value_ << "\tdefome\t" << sym.first << std::endl;
            else
                file << sym.second.value_ << "\t" << sym.first << std::endl;
        }
    }

    static bool get(std::string_view name, uint32_t& out) {
        if (name.size() > 1 && name[1] == ':') name.remove_prefix(2);
        out = undefined;
        size_t pos = 0;
        while (pos < name.size() && is_symbol(name[pos]))
            ++pos;
        if (pos < name.size()) name.remove_suffix(name.size() - pos);
        auto it = symbols.find(name);
        if (it == symbols.end()) return false;
        out = it->second.value_;
        return true;
    }

private:
    uint32_t value_{undefined};
    bool address_{true};
    bool publish_{false};

    inline static std::unordered_map<std::string_view, symbol> symbols;

    symbol() = default;
};
} // namespace local
