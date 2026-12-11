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
    ALIGN,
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
{"offset", op::OFFSET},
{"define", op::DEFINE},
{"def", op::DEFINE},
{"equ", op::DEFINE},
{"value", op::DEFINE},
{"address", op::ADDRESS},
{"addr", op::ADDRESS},
{"himem", op::HIMEM},
{"text", op::TEXT},
{"string", op::STRING},
{"ds", op::SPACE},
{"space", op::SPACE},
{"align", op::ALIGN},
{"db", op::BYTES},
{"dw", op::WORDS},
};

inline uint32_t eval(const line_t& line, std::string_view text) {
    if (text.empty() || (text[0] == '$' && text.size() == 1)) {
        fatal(*line->file, line->lnum, line->offset(line->opcode),
        "no eval value");
    }

    auto pos = text.find_first_of("+-&|");
    uint32_t value = symbol::undefined;
    if (pos == std::string_view::npos) pos = text.size();

    auto id = text.substr(0, pos);
    if (is_leadsym(id[0])) {
        if (!symbol::get(id, value)) {
            fatal(*line->file, line->lnum, line->offset(text),
            "undefined symbol: " + std::string(id));
        }
    } else {
        value = get_value(line, id);
    }

    if (pos < text.size())
        switch (text[pos]) {
        case '+':
            value += eval(line, text.substr(++pos));
            break;
        case '-':
            value -= eval(line, text.substr(++pos));
            break;
        case '&':
            value &= eval(line, text.substr(++pos));
            break;
        case '|':
            value &= eval(line, text.substr(++pos));
            break;
        default:
            fatal(*line->file, line->lnum, line->offset(text) + pos,
            "unknown operatopr");
            ;
        }
    if (text.starts_with("h:")) return value / 256;
    if (text.starts_with("l:") || text.starts_with("z:")) return value & 0xffU;
    return value;
}

inline bool is_byte(const line_t& line, std::string_view text) {
    if (text.empty()) return false;
    const auto prefix = text.substr(0, 2);
    if (prefix == "h:" || prefix == "l:" || prefix == "z:") return true;
    if (text[0] == '$' && text.size() <= 3) return true;
    if (text.back() == 'h' && text.size() <= 3) return true;
    if (text[0] == '$') return false;
    if (text.back() == 'h') return false;
    uint32_t value{symbol::undefined};
    if (is_leadsym(text[0]))
        symbol::get(text, value);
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
        himem = value;
        if (!line->label.empty() && !symbol::make_address(line->label, value, pub))
            warn(*line->file, line->lnum, 0,
            "cannot set label to himem: " + std::string(line->label));
        return true;
    case op::SPACE:
    case op::ALIGN:
        if (line->data.empty())
            fatal(*line->file, line->lnum, line->offset(line->opcode),
            "no space value");
        if (!line->label.empty() && !symbol::make_address(line->label, pc, pub))
            warn(*line->file, line->lnum, 0,
            "cannot set label to himem: " + std::string(line->label));
        value = eval(line, line->data);
        if (it->second == op::SPACE) {
            pc += value;
        } else {
            if (value) pc += (pc % value);
        }
        return true;
    case op::BYTES:
    case op::WORDS:
        if (line->data.empty())
            fatal(*line->file, line->lnum, line->offset(line->opcode),
            "no defined value");
        value = std::count(line->data.begin(), line->data.end(), ',');
        ++value;
        if (it->second == op::WORDS) value *= 2;
        line->code.resize(value);
        break;
    case op::OFFSET:
    case op::DEFINE:
        if (line->label.empty())
            warn(*line->file, line->lnum, 0,
            "no label: " + std::string(line->opcode));
        if (line->data.empty())
            fatal(*line->file, line->lnum, line->offset(line->opcode),
            "no defined value");
        value = eval(line, line->data);
        if (it->second == op::OFFSET) value = pc - value;
        if (!line->label.empty() && !symbol::make_value(line->label, value))
            warn(*line->file, line->lnum, 0,
            "cannot define value: " + std::string(line->label));
        return true;
    case op::ADDRESS:
        if (line->label.empty())
            warn(*line->file, line->lnum, 0,
            "no label: " + std::string(line->opcode));
        if (line->data.empty()) break;
        value = get_value(line, line->data);
        if (!line->label.empty() && !symbol::make_address(line->label, value))
            warn(*line->file, line->lnum, 0,
            "cannot define value: " + std::string(line->label));
        return true;
    case op::EXPORT:
    case op::ORIGIN:
        if (it->second == op::EXPORT && line->label.empty())
            warn(*line->file, line->lnum, 0,
            "no label: " + std::string(line->opcode));
        if (line->data.empty() && it->second == op::ORIGIN)
            fatal(*line->file, line->lnum, line->offset(line->opcode),
            "no defined origin");
        if (!line->data.empty()) {
            value = get_value(line, line->data);
            if (value > himem)
                fatal(*line->file, line->lnum, line->offset(line->data),
                "origin past himem: " + std::string(line->data));
            pc = value;
        }
        if (it->second == op::EXPORT) pub = true;
        line->addr = pc;
        break;
    case op::TEXT:
    case op::STRING: {
        if (line->data.empty())
            fatal(*line->file, line->lnum, line->offset(line->opcode) + line->opcode.size(),
            "text missing");
        const char *from = line->data.data() + 1;
        if (it->second == op::STRING)
            line->code.resize(line->data.size() - 1);
        else
            line->code.resize(line->data.size() - 2);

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

inline bool code_pass2(line_t& line, bool big_endian) {
    auto it = ops.find(line->opcode);
    if (it == ops.end()) return false;

    switch (it->second) {
    case op::BYTES: {
        auto text = line->data;
        auto pos = size_t(0);
        ;
        auto dp = line->code.data();
        do {
            pos = text.find(',');
            auto entry = text;
            if (pos != std::string_view::npos) {
                entry = text.substr(0, pos);
                text = text.substr(pos + 1);
            }
            auto value = eval(line, entry);
            if (value > 0xff)
                fatal(*line->file, line->lnum, line->offset(line->opcode),
                "byte overflow: " + std::string(entry));
            *(dp++) = uint8_t(value);
        } while (pos != std::string_view::npos);
        break;
    }
    case op::WORDS: {
        auto text = line->data;
        auto pos = size_t(0);
        auto dp = 0U;
        do {
            pos = text.find(',');
            auto entry = text;
            if (pos != std::string_view::npos) {
                entry = text.substr(0, pos);
                text = text.substr(pos + 1);
            }
            auto value = eval(line, entry);
            if (value > 0xffff)
                fatal(*line->file, line->lnum, line->offset(line->opcode),
                "word overflow: " + std::string(entry));
            line->put_word(dp, uint16_t(value), big_endian);
            dp += 2;
        } while (pos != std::string_view::npos);
        break;
    }

    default:
        break;
    }

    return true;
}

inline size_t image_hex(std::ostream& out, int width = 4) {
    uint32_t addr = symbol::undefined;
    size_t count = 0;
    unsigned pos = 0;

    out << std::hex << std::setfill('0');
    for (const auto& item : lines) {
        if (item->code.empty() || item->imported) continue;
        if (addr == symbol::undefined) addr = item->addr;
        if (item->addr > addr && pos) {
            out << std::endl;
            pos = 0;
        }
        for (const auto& byte : item->code) {
            if (!pos) out << std::setw(width) << item->addr;
            out << " " << std::setw(2) << (unsigned)byte;
            if (++pos > 15) {
                out << std::endl;
                pos = 0;
            }
        }
        count += item->code.size();
        addr += item->addr + item->code.size();
    }
    if (pos) out << std::endl;
    out.flush();
    return count;
}

inline size_t image_out(std::ostream& out) {
    uint32_t addr = symbol::undefined;
    const char empty{0};
    size_t count{0};
    for (const auto& item : lines) {
        if (item->code.empty() || item->imported) continue;
        if (addr == symbol::undefined) addr = item->addr;
        while (item->addr > addr) {
            out.write(&empty, 1);
            ++addr;
            ++count;
        }
        out.write(reinterpret_cast<const char *>(item->code.data()), std::streamsize(item->code.size()));
        addr += item->code.size();
        count += item->code.size();
    }
    out.flush();
    return count;
}
} // namespace local
