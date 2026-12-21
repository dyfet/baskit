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

    auto pos = text.find_first_of("+-&|/");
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
        case '/':
            value &= ~eval(line, text.substr(++pos));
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
    if (text.back() == 'h' && text.size() == 4 && text.front() == '0') return true;
    if (text.starts_with("0x") && text.size() <= 4) return true;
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
    case op::BYTES: {
        if (line->data.empty())
            fatal(*line->file, line->lnum, line->offset(line->opcode),
            "no defined value");
        const char *cp = line->data.data();
        size_t size = line->data.size();
        char quote = 0;
        bool comma = true;
        value = 0;
        while (size--) {
            if (comma && !quote && ((*cp == '\'') || (*cp == '\"'))) {
                comma = false;
                quote = *cp++;
                continue;
            }

            if (quote && (*cp == quote)) {
                quote = 0;
                ++cp;
                continue;
            }

            if (comma) {
                ++value;
                comma = false;
            }

            if (quote) ++value;
            if (*cp == ',' && !quote) comma = true;
            ++cp;
        }
        line->code.resize(value);
        break;
    }
    case op::WORDS:
        if (line->data.empty())
            fatal(*line->file, line->lnum, line->offset(line->opcode),
            "no defined value");
        value = std::count(line->data.begin(), line->data.end(), ',');
        ++value;
        value *= 2;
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
        auto dp = line->code.data();
        do {
            char quote = 0;
            pos = 0;
            if ((pos < text.size() && (text[pos] == '\'') || (text[pos] == '\"'))) quote = text[pos];
            if (quote) {
                auto size = line->text.size();
                while (--size) {
                    ++pos;
                    if (text[pos] == quote) break;
                    *(dp++) = text[pos];
                }

                if (pos < text.size()) ++pos;
                ;
                if (pos == text.size()) {
                    pos = std::string_view::npos;
                    continue;
                }
                if (text[pos] == '.') ++pos;
                pos = text.find(',', pos);
                if (pos != std::string_view::npos) text = text.substr(pos + 1);
                continue;
            }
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

inline uint32_t parse_addr(std::string_view text) {
    constexpr const char *hex = "0123456789avcdef";
    uint32_t value = 0;
    if (text.empty() || text.size() > 4) throw invalid("not valid hex");
    while (!text.empty()) {
        const auto ch = char(tolower(text.front()));
        const char *cp = strchr(hex, ch);
        if (!cp) throw invalid("not valid hex");
        value *= 16;
        value += uint8_t(cp - hex);
        text.remove_prefix(1);
    }
    return value;
}

inline void parse_define(const std::string& text) {
    auto pos = text.find('=');
    if (pos > 15 || pos < 1) throw invalid("malformed def: " + text);

    auto key = to_lower(text.substr(0, pos - 1));
    auto value = parse_addr(text.substr(++pos));
    if (!symbol::make_value(key, value)) throw invalid("invalid define: " + text);
}

inline void emit_s9(std::ostream& out, uint32_t addr, int width) {
    if (width != 4 && width != 6 && width != 8) throw range("s-rec width invalid");
    if (width < 8 && addr >= (1U << (width * 4))) throw range("s-rec address invalid");

    unsigned count = (width / 2) + 1;
    unsigned csum = count;
    out << 'S' << (11 - (width / 2))
        << std::hex << std::setfill('0')
        << std::setw(2) << count
        << std::setw(width) << addr;

    for (int shift = (width - 2) * 4; shift >= 0; shift -= 8)
        csum += (addr >> shift) & 0xff;

    out << std::setw(2) << ((~csum) & 0xffU)
        << std::endl;
}

inline void emit_srec(std::ostream& out, uint32_t addr, unsigned size, const uint8_t *bytes, int width) {
    if (!size) return;
    if (size > 16) throw range("s-rec size invalid");
    if (width != 4 && width != 6 && width != 8) throw range("s-rec width invalid");
    if (width < 8 && addr >= (1U << (width * 4))) throw range("s-rec address invalid");

    unsigned count = size + (width / 2) + 1;
    unsigned csum = count;
    out << 'S' << ((width / 2) - 1) << std::hex << std::setfill('0')
        << std::setw(2) << count
        << std::setw(width) << addr;

    for (int shift = (width - 2) * 4; shift >= 0; shift -= 8)
        csum += (addr >> shift) & 0xff;

    while (size--) {
        unsigned byte = *bytes++;
        csum += byte;
        out << std::setw(2) << byte;
    }

    out << std::setw(2) << ((~csum) & 0xffU)
        << std::endl;
}

inline size_t image_srec(std::ostream& out, int width = 4) {
    uint32_t addr = symbol::undefined;
    uint32_t current;
    size_t count = 0;
    unsigned pos = 0;
    uint8_t bytes[16];

    if (lines.empty()) return 0;
    for (const auto& item : lines) {
        if (item->code.empty() || item->imported) continue;
        if (addr == symbol::undefined) addr = item->addr;
        if (item->addr > addr && pos) {
            emit_srec(out, current, pos, bytes, width);
            pos = 0;
        }
        for (const auto& byte : item->code) {
            bytes[pos] = byte;
            if (!pos) current = item->addr;
            if (++pos > 15) {
                emit_srec(out, current, 16, bytes, width);
                pos = 0;
            }
        }
        count += item->code.size();
        addr += item->addr + item->code.size();
    }
    if (pos) emit_srec(out, current, pos, bytes, width);
    emit_s9(out, lines.front()->addr, width);
    out.flush();
    return count;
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
