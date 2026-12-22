// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <>

#include <source.hpp>
#include "6502.hpp"
#include "utils.hpp"
#include <getopt.h>

namespace {
using namespace local;

bool opt_exports = false;
bool opt_output = true;
;
bool opt_debug = false;
bool opt_srec = false;
bool opt_hex = false;
std::string listfile, symfile;
std::string outname("a.bin");
cpuspec_t& basic = cpu6502::generic;
cpuspec_t *extras = &no_opcodes;
std::string arch = "6502";

am parse_line(line_t& line) {
    if (line->data.empty()) return am::implied;
    if (line->data == "a") return am::accumulator;
    auto prefix = line->data.front();
    line->expr = line->data;
    if (prefix == '#') {
        line->expr.remove_prefix(1);
        if (!is_byte(line, line->expr)) return am::invalid;
        return am::immediate;
    }

    if (prefix == '\'' && line->data.back() == '\'' && line->data.size() == 3)
        return am::immediate;

    if (prefix == '\"' && line->data.back() == '\"' && line->data.size() == 3)
        return am::immediate;

    if (prefix == '(' && line->data.ends_with(",x)")) {
        line->expr.remove_prefix(1);
        line->expr.remove_suffix(3);
        if (!is_byte(line, line->expr)) return am::indirect_abs_x;
        return am::indirect_x;
    }

    if (prefix == '(' && line->data.ends_with("),y")) {
        line->expr.remove_prefix(1);
        line->expr.remove_suffix(3);
        return am::indirect_y;
    }

    if (prefix == '(' && line->data.ends_with(")")) {
        line->expr.remove_prefix(1);
        line->expr.remove_suffix(1);
        if (!is_byte(line, line->expr)) return am::indirect_abs;
        return am::indirect;
    }

    if (!isalnum(prefix) && prefix != '$') return am::invalid;
    if (line->data.ends_with(",x")) {
        line->expr.remove_suffix(2);
        if (is_byte(line, line->expr) && is_mode(line->opcodes, am::zeropage_x))
            return am::zeropage_x;
        return am::indexed_x;
    }
    if (line->data.ends_with(",y")) {
        line->expr.remove_suffix(2);
        if (is_byte(line, line->expr) && is_mode(line->opcodes, am::zeropage_y))
            return am::zeropage_y;
        return am::indexed_y;
    }
    if (is_mode(line->opcodes, am::relative)) return am::relative;
    if (is_mode(line->opcodes, am::zeropage) && is_byte(line, line->data)) return am::zeropage;
    return am::direct;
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
    line->code.resize(cpu6502::sizes[mode]);
    if (line->code.empty())
        fatal(*line->file, line->lnum, line->offset(line->data),
        "unsized operand: " + std::string(line->data));

    if (!get_opcode(line->opcodes, mode, line->code[0]))
        fatal(*line->file, line->lnum, line->offset(line->opcode),
        "invalid mode for opcode: " + std::string(line->data));
}

void pass2(line_t& line) {
    if (code_pass2(line, false) || line->code.size() < 2) return;

    auto value = eval(line, line->expr);
    if (line->code.size() == 2 && line->mode != am::relative && value > 0xffU)
        fatal(*line->file, line->lnum, line->offset(line->expr),
        "byte overflow for expression: " + std::string(line->data));

    if (line->mode == am::relative) {
        long branch = long(value) - line->addr - 2;
        if (branch < -128 || branch > 127)
            fatal(*line->file, line->lnum, line->offset(line->expr),
            "branch out of range: " + std::string(line->data));
        value = uint8_t(uint32_t(branch) & 0xffU);
    }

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
    using namespace cpu6502;

    try {
        uint32_t count = 0;
        pc = 0x0200;
        himem = 0xffff;
        max_addr = 0xffff;
        max_data = 0xff;
        for (int opt; (opt = getopt(argc, argv, "nhdswvl:o:a:m:D:B:H:e")) != -1;) {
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
            case 'a':
                arch = optarg;
                if (!variants.contains(arch)) {
                    std::cerr << "fatal: unknown arch: " << arch << std::endl;
                    return -1;
                }
                extras = variants[arch];
                break;
            case 'w':
                warnings = false;
                break;
            case 'n':
                opt_output = false;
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
                std::cerr << "usage: as65 [options] source" << std::endl;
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
