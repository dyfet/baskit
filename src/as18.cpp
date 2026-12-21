// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <>

#include <source.hpp>
#include "1802.hpp"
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
std::string outname("a.bin");
cpuspec_t& basic = cpu1802::cdp1802;
cpuspec_t *extras = &no_opcodes;
std::string arch = "1802";

bool is_branch(const std::string_view& op) {
    return op == "br" ||
           op == "bz" ||
           op == "bnz" ||
           op == "bdf" ||
           op == "bnf" ||
           op == "b1" ||
           op == "bn1";
}

am parse_line(line_t& line) {
    if (line->data.empty()) return am::implied;
    if (line->data.front() == 'r') return am::reg;
    if (line->opcode == "out" || line->opcode == "inp") return am::io_port;
    if (is_branch(line->opcode)) {
        auto branch = line->addr + 2;
        auto value = eval(line, line->data);
        if (line->opcode.front() == 'l') return am::long_branch;
        if ((value & 0xff00U) == (branch & 0xff00U)) return am::short_branch;
        return am::invalid;
    }

    if (line->data.front() == '\'' && line->data.back() == '\'' && line->data.size() == 3) return am::immediate8;
    if (line->data.front() == '\"' && line->data.back() == '\"' && line->data.size() == 3) return am::immediate8;
    if (is_byte(line, line->data)) return am::immediate8;
    return am::invalid;
}

void pass1(line_t& line) {
    line->addr = pc;
    if (pc > himem) fatal(*line->file, line->lnum, 0, "overflow past himem");
    if (code_pass1(line)) return;

    line->opcodes = get_opcodes(line->opcode, basic, extras);
    if (!is_opcodes(line->opcodes))
        fatal(*line->file, line->lnum, line->offset(line->opcode),
        "invalid ocode: " + std::string(line->opcode));

    auto mode = parse_line(line);
    if (mode == am::invalid)
        fatal(*line->file, line->lnum, line->offset(line->data),
        "invalid operand: " + std::string(line->data));

    line->mode = mode;
    line->code.resize(cpu1802::sizes[mode]);
    if (line->code.empty())
        fatal(*line->file, line->lnum, line->offset(line->data),
        "unsized operand: " + std::string(line->data));
    if (!get_opcode(line->opcodes, mode, line->code[0]))
        fatal(*line->file, line->lnum, line->offset(line->opcode),
        "invalid mode for opcode: : " + std::string(line->data));
}

void pass2(line_t& line) {
    if (code_pass2(line, false)) return;
    if (line->mode == am::reg) {
        auto text = line->data;
        text.remove_prefix(1);
        auto value = get_value(line, text);
        if (value > 0x0f)
            fatal(*line->file, line->lnum, line->offset(line->opcode),
            "invalid register : " + std::string(line->data));
        line->code[0] = line->code[0] | value;
        return;
    }
    if (line->mode == am::io_port) {
        auto value = get_value(line, line->data);
        if (value < 1 || value > 7)
            fatal(*line->file, line->lnum, line->offset(line->opcode),
            "invalid port : " + std::string(line->data));
        return;
    }
    if (line->code.size() < 2) return;

    auto value = eval(line, line->data);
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
    using namespace cpu1802;

    try {
        uint32_t count = 0;
        pc = 0x0;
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
                std::cerr << "usage: as18 [options] source" << std::endl;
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
