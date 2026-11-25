// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <tychosoft@gmail.com>

#pragma once

#include "lines.hpp"
#include "symbols.hpp"

namespace local {

enum class op {
    BYTE,
    WORD,
    BYTES,
    WORDS,
    SPACE,
    HIMEM,
    OFFSET,
    EXPORT,
    ORIGIN,
    DEFINE,
    SRRING,
    ADDRESS,
    TEXT,
    STRING,
};

using ops_t = std::unordered_map<std::string, op, string_hash, std::equal_to<>>;

inline ops_t ops{
{"export", op::EXPORT},
{"origin", op::ORIGIN},
{"org", op::ORIGIN},
{"define", op::DEFINE},
{"def", op::DEFINE},
{"equ", op::DEFINE},
{"value", op::DEFINE},
{"address", op::ADDRESS},
{"addr", op::ADDRESS},
{"himem", op::HIMEM},
{"text", op::TEXT},
{"string", op::STRING},
};

inline bool is_byte(const line_t& line, std::string_view text) {
    if (text.empty()) return false;
    const auto prefix = text.substr(0, 2);
    if (prefix == "h:" || prefix == "l:" || prefix == "z:") return true;
    if (text[0] == '$' && text.size() <= 3) return true;
    if (text[0] == '$') return false;
    uint32_t value = symbol::undefined;
    if (isalpha(text[0]))
        value = symbol::get(text);
    else
        value = get_value(line, text);
    return value < 0x100;
}

inline bool code_pass1(line_t& line) {
    auto it = ops.find(line->opcode);
    bool result = false;
    uint32_t value = symbol::undefined;
    bool pub = false;
    if (it == ops.end()) goto end;
    result = true;
    switch (it->second) {
    case op::HIMEM:
        if (line->data.empty())
            fatal(*line->file, line->lnum, line->offset(line->opcode),
            "no high memory value");
        value = get_value(line, line->data);
        if (value > max_addr)
            fatal(*line->file, line->lnum, line->offset(line->opcode),
            "past end of memoryL " + std::string(line->data));
        ;
        himem = value;
        if (!line->label.empty() && !symbol::make_address(line->label, value, pub))
            warn(*line->file, line->lnum, 0,
            "cannot set label to himem: " + std::string(line->label));
        return true;
    case op::ORIGIN:
    case op::EXPORT:
        if (!line->data.empty()) {
            value = get_value(line, line->data);
            if (value > himem)
                fatal(*line->file, line->lnum, line->offset(line->data),
                "origin past himem: " + std::string(line->data));
            pc = value;
        }
        if (it->second == op::EXPORT) pub = true;
        break;
    case op::TEXT:
    case op::STRING: {
        if (line->data.empty())
            fatal(*line->file, line->lnum, line->offset(line->opcode) + line->opcode.size(),
            "text missing");
        const char *from = line->data.data();
        line->code.reserve(line->data.size());

        char *to = reinterpret_cast<char *>(line->code.data());
        const char *bp = to;
        const char quote = line->data.front();

        if ((quote != '\'' && quote != '\"') || quote != line->data.back() || line->data.size() < 2)
            fatal(*line->file, line->lnum, line->offset(line->data),
            "text malformed: " + std::string(line->data));

        size_t size = line->data.size() - 2;
        while (size--) {
            if (*from == '/') {
                switch (*(++from)) {
                case 't':
                    *(to++) = 8;
                    break;
                case 'r':
                    *(to++) = 13;
                    break;
                case 'n':
                    *(to++) = 10;
                    break;
                case '\'':
                case '\"':
                case '\\':
                    *(to++) = *from;
                    break;
                default:
                    fatal(*line->file, line->lnum, line->offset(from),
                    "text malformed: " + std::string(line->data));
                }
                ++from;
            } else {
                *(to++) = *(from++);
            }
        }

        if (it->second == op::STRING) *(to++) = 0;
        line->code.resize(to - bp);
        break;
    }
    default:
        fatal(*line->file, line->lnum, line->offset(line->opcode),
        "not implimented: " + std::string(it->first));
    }
end:
    if (!line->label.empty() && !symbol::make_address(line->label, pc, pub))
        warn(*line->file, line->lnum, 0,
        "cannot set label: " + std::string(line->label));
    return result;
}

inline bool code_pass2(line_t& line) {
    auto it = ops.find(line->opcode);
    if (it == ops.end()) return false;

    switch (it->second) {
    default:
        break;
    }

    return true;
}
} // namespace local
