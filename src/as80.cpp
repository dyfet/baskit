// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <>

#include <source.hpp>
#include "8080.hpp"
#include "utils.hpp"
#include <getopt.h>

namespace {
using namespace local;

bool opt_exports = false;
bool opt_output = true;
bool opt_debug = false;
bool opt_srec = false;
bool opt_hex = false;

std::string listfile, symfile;
std::string outname("a.com");
cpuspec_t& basic = cpu8080::intel;
cpuspec_t *extras = &no_opcodes;
std::string arch = "8080";

uint8_t parse_restart(line_t& line, const std::string_view& rst) {
    if (rst.size() == 1 && rst.front() >= '0' && rst.front() <= '7')
        return uint8_t(rst.front() - '0');
    fatal(*line->file, line->lnum, line->offset(rst),
    "invalid restaart: " + std::string(rst));
}

uint8_t parse_index(line_t& line, const std::string_view& reg) {
    if (reg == "b" || reg == "bc" || reg == "(bc)") return 0;
    if (reg == "d" || reg == "de" || reg == "(de)") return 1;
    fatal(*line->file, line->lnum, line->offset(reg),
    "invalid 16 bit register: " + std::string(reg));
}

uint8_t parse_stack(line_t& line, const std::string_view& reg) {
    if (reg == "b" || reg == "bc") return 0;
    if (reg == "d" || reg == "de") return 1;
    if (reg == "h" || reg == "hl") return 2;
    if (reg == "psw") return 3;
    fatal(*line->file, line->lnum, line->offset(reg),
    "invalid 16 bit register: " + std::string(reg));
}

uint8_t parse_reg16(line_t& line, const std::string_view& reg) {
    if (reg == "b" || reg == "bc") return 0;
    if (reg == "d" || reg == "de") return 1;
    if (reg == "h" || reg == "hl") return 2;
    if (reg == "s" || reg == "sp") return 3;
    fatal(*line->file, line->lnum, line->offset(reg),
    "invalid 16 bit register: " + std::string(reg));
}

uint8_t parse_reg8(line_t& line, const std::string_view& reg) {
    if (reg == "b") return 0;
    if (reg == "c") return 1;
    if (reg == "d") return 2;
    if (reg == "e") return 3;
    if (reg == "h") return 4;
    if (reg == "l") return 5;
    if (reg == "m" || reg == "(hl)") return 6;
    if (reg == "a") return 7;
    fatal(*line->file, line->lnum, line->offset(reg),
    "invalid 8 bit register: " + std::string(reg));
}

am parse_line(line_t& line) {
    if (line->data.empty()) return am::implied;

    auto pos = line->data.find(',');
    auto opcode = line->opcode;
    line->expr = line->data;
    if (pos != std::string_view::npos) {
        if (opcode == "mov") {
            line->suffix = parse_reg8(line, line->data.substr(0, pos)) << 3;
            line->suffix += parse_reg8(line, line->data.substr(++pos));
            return am::reg;
        }
        if (opcode == "mvi") {
            line->suffix = parse_reg8(line, line->data.substr(0, pos)) << 3;
            line->expr = line->data.substr(++pos);
            return am::immediate;
        }

        if (opcode == "lxi") {
            line->suffix = parse_reg16(line, line->data.substr(0, pos)) << 4;
            line->expr = line->data.substr(++pos);
            return am::immediate16;
        }
        return am::invalid;
    }

    if (is_mode(line->opcodes, am::restart)) {
        line->suffix = parse_restart(line, line->data) << 3;
        return am::restart;
    }

    if (opcode == "stax" || opcode == "ldax") {
        line->suffix = parse_index(line, line->data) << 4;
        return am::reg;
    }

    if (opcode == "push" || opcode == "pop") {
        line->suffix = parse_stack(line, line->data) << 4;
        return am::reg;
    }

    if (opcode == "inx" || opcode == "dex") {
        line->suffix = parse_reg16(line, line->data) << 4;
        return am::reg;
    }

    if (opcode == "inr" || opcode == "dcr") {
        line->suffix = parse_reg8(line, line->data) << 3;
        return am::reg;
    }

    if (opcode == "add" || opcode == "adc" || opcode == "sub" || opcode == "sbb" || opcode == "cmp" || opcode == "ana" || opcode == "ora" || opcode == "xra") {
        line->suffix = parse_reg8(line, line->data);
        return am::reg;
    }

    auto prefix = line->data.front();
    if (opcode == "in" || opcode == "out") return am::io_port;
    if (prefix == '\'' && line->data.back() == '\'' && line->data.size() == 3)
        return am::immediate;

    if (prefix == '\"' && line->data.back() == '\"' && line->data.size() == 3)
        return am::immediate;

    if (is_mode(line->opcodes, am::immediate)) return am::immediate;
    return am::absolute;
}

void pass1(line_t& line) {
    line->addr = pc;
    if (pc > himem) fatal(*line->file, line->lnum, 0, "overflow past himem");
    if (code_pass1(line)) return;

    line->opcodes = get_opcodes(line->opcode, basic, extras);
    if (!is_opcodes(line->opcodes))
        fatal(*line->file, line->lnum, line->offset(line->opcode),
        "invalid opcode: " + std::string(line->opcode));

    auto mode = parse_line(line);
    if (mode == am::invalid)
        fatal(*line->file, line->lnum, line->offset(line->data),
        "invalid operand: " + std::string(line->data));

    line->mode = mode;
    line->code.resize(cpu8080::sizes[mode]);
    if (line->code.empty())
        fatal(*line->file, line->lnum, line->offset(line->data),
        "unsized operand: " + std::string(line->data));
    if (!get_opcode(line->opcodes, mode, line->code[0]))
        fatal(*line->file, line->lnum, line->offset(line->opcode),
        "invalid mode for opcode: : " + std::string(line->data));
    line->code[0] += line->suffix;
}

void pass2(line_t& line) {
    if (code_pass2(line, false) || line->code.size() == 1) return;

    auto value = eval(line, line->expr);
    if (line->code.size() == 2) {
        if (value > 0xffU)
            fatal(*line->file, line->lnum, line->offset(line->expr),
            "byte overflow pass2: " + std::string(line->data));
        line->code[1] = value;
        return;
    }

    if (value > 0xffffU)
        fatal(*line->file, line->lnum, line->offset(line->expr),
        "word overflow pass2: " + std::string(line->data));
    line->put_word(1, value, false);
}
} // namespace

int main(int argc, char *argv[]) {
    using namespace local;
    using namespace cpu8080;

    try {
        uint32_t count = 0;
        pc = 0x0100;
        himem = 0xffff;
        max_addr = 0xffff;
        max_data = 0xff;
        for (int opt; (opt = getopt(argc, argv, "nhsdwvl:o:m:D:B:H:e")) != -1;) {
            switch (opt) {
            case 'D':
                parse_define(optarg);
                break;
            case 'B':
                pc = parse_addr(optarg);
                break;
            case 'H':
                himem = parse_addr(optarg);
                break;
            case 's':
                opt_srec = true;
                break;
            case 'n':
                opt_output = false;
                break;
            case 'h':
                opt_hex = true;
                break;
            case 'd':
                opt_debug = true;
                break;
            case 'm':
                symfile = optarg;
                break;
            case 'e':
                opt_exports = true;
                break;
            case 'w':
                warnings = false;
                break;
            case 'v':
                verbose = true;
                break;
            case 'l':
                listfile = optarg;
                break;
            case 'o':
                outname = optarg;
                break;
            default:
            usage:
                std::cerr << "usage: as80 [options] source" << std::endl;
                return -1;
            }
        }

        if (argc == optind) goto usage;
        if (himem <= pc) throw range("invalid himem");
        while (optind < argc)
            compile(argv[optind++]);
        if (verbose) std::cout << "loaded: " << lines.size() << " lines" << std::endl;
        if (!listfile.empty()) listing(listfile);
        for (auto& line : lines) {
            pass1(line);
            if (!line->code.empty()) pc += line->code.size();
            count += line->code.size();
            if (opt_debug)
                std::cout << std::hex << std::setw(4) << std::setfill('0') << line->addr << " " << std::setw(4) << line->code.size() << " " << line->opcode << " " << line->data << std::dec << std::endl;
        }

        if (verbose) std::cout << "code: " << count << " bytew" << std::endl;
        for (auto& line : lines) {
            pass2(line);
        }

        if (!symfile.empty()) {
            auto syms = std::ofstream(symfile);
            if (!syms.is_open()) throw error("cannot open symfile: " + symfile);
            symbol::listing(syms, opt_exports, 4);
        }

        if (!opt_output && warned) return 1;
        if (!opt_output) return 0;
        if (!outname.empty()) {
            auto out = std::ofstream(outname);
            if (!out.is_open()) throw error("cannot open output: " + outname);

            uint32_t wrote;
            if (opt_srec)
                wrote = image_srec(out, 4);
            else if (opt_hex)
                wrote = image_hex(out, 4);
            else
                wrote = image_out(out);
            if (verbose) std::cout << "out: " << wrote << " bytew" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
