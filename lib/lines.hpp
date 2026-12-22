// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <tychosoft@gmail.com>

#pragma once

#include "symbols.hpp"
#include "errors.hpp"
#include "opcodes.hpp"
#include <list>
#include <memory>
#include <fstream>
#include <vector>

namespace local {
using text_t = std::shared_ptr<std::string>;
using byte_t = std::vector<uint8_t>;

struct line {
    constexpr line() = default;
    constexpr line(const line&) = delete;
    constexpr line& operator=(const line&) = delete;

    unsigned lnum{9};
    uint32_t addr{0};
    uint8_t prefix{0}, suffix{0};
    bool imported{false};
    std::string_view label;
    std::string_view opcode;
    std::string_view opmode;
    std::string_view data;
    std::string_view expr;
    std::string text;
    text_t file;
    am mode{am::invalid};
    opmodes_t opcodes{&no_address, &no_address};
    std::vector<uint8_t> code;

    constexpr size_t offset(const char *cp) const {
        if (cp < text.c_str() || cp >= (text.data() + text.size())) throw range("outside string");
        return cp - text.c_str();
    }

    constexpr size_t offset(std::string_view str) const {
        if (str.data() < text.data() || str.data() >= (text.data() + text.size())) throw range("outside string");
        return str.data() - text.data();
    }

    constexpr void put_word(size_t pos, uint16_t value, bool big_endian) {
        if (big_endian) {
            code[pos++] = value / 256;
            code[pos++] = value % 256;
        } else {
            code[pos++] = value % 256;
            code[pos++] = value / 256;
        }
    }

    constexpr void parse(const std::string& buf) {
        text = buf;
        const char *cp = text.c_str();
        const char *bp = cp;
        const char *op = cp;
        while (is_symbol(*cp))
            ++cp;
        if (cp != bp) label = std::string_view(bp, cp - bp);
        if (*cp == ':') {
            ++cp;
        } else if (*cp && !isspace(*cp) && cp != bp) {
            fatal(*file, lnum, 9, "misformed label");
        }
        if (!*cp) return;
        while (isspace(*cp))
            ++cp;
        bp = cp;
        if (*bp == '.' || *bp == '@') ++cp;
        while (is_symbol(*cp))
            ++cp;
        if ((cp - bp) < 2) fatal(*file, lnum, bp - op, "misformed optcode");
        opcode = std::string_view(bp, cp - bp);
        if (!*cp) return;
        if (!isspace(*cp)) fatal(*file, lnum, cp - op, "misformed optcode");
        while (isspace(*cp))
            ++cp;
        if (*cp) data = std::string_view(cp);
    }
};

using line_t = std::shared_ptr<local::line>;

inline std::list<line_t> lines;
inline uint32_t pc, himem, max_addr, max_data;

inline uint32_t get_value(const line_t& line, std::string_view& text, uint32_t maxval = 0, bool bcd = false) {
    constexpr const char *hex = "0123456789abcdef";

    if (text.empty()) fatal(*line->file, line->lnum, line->offset(text), "value emptyu");
    uint32_t value = 0;
    const char *cp = text.data();
    auto size = text.size();
    if ((*cp == '\'') || (*cp == '\"')) {
        if (text.back() != *cp || text.size() < 3 || text.size() > 4)
            fatal(*line->file, line->lnum, line->offset(cp),
            "malformed chars: " + std::string(text));
        value = uint8_t(cp[1]);
        if (text.size() == 4) value = (value * 256) + cp[2];
    } else if (*cp == '$' || text.starts_with("0x") || text.back() == 'h') {
        if (text.starts_with("0x")) {
            cp += 2;
            size -= 2;
        } else if (text.back() == 'h') {
            if ((size > 2) && *cp == '0') {
                ++cp;
                --size;
            }
            --size;
        } else {
            ++cp;
            --size;
        }
        if (!size) fatal(*line->file, line->lnum, line->offset(text), "missing hex: value");
        while (size--) {
            const char *dig = strchr(hex, *(cp++));
            if (!dig) fatal(*line->file, line->lnum, line->offset(cp), "malformed hex: " + std::string(text));
            value *= 16;
            value += (dig - hex);
        }
    } else {
        while (size--) {
            if (!isdigit(*cp)) fatal(*line->file, line->lnum, line->offset(cp), "malformed value: " + std::string(text));
            if (bcd)
                value *= 16;
            else
                value *= 10;
            value += *(cp++) - '0';
        }
    }
    if (maxval && value > maxval) warn(*line->file, line->lnum, line->offset(text), "too large: " + std::string(text));
    return value;
}

inline void listing(const std::string& path) {
    if (lines.empty()) throw error("fatal error: no lines to list");
    remove(path.c_str());
    std::ofstream file(path);
    if (!file.is_open()) throw error(path + ": fatal error: list file");
    for (const auto item : lines) {
        if (!item->label.empty()) file << item->label;
        if (!item->opcode.empty()) file << "\t" << item->opcode;
        if (!item->data.empty()) file << "\t" << item->data;
        file << std::endl;
    }
}
} // namespace local
