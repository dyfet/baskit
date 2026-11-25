// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <>

#include <source.hpp>
#include "6502.hpp"
#include "utils.hpp"
#include <getopt.h>

namespace {
using namespace local;

bool verbose = false;
std::string listfile;
std::string outname("a.bin");
cpuspec_t& basic = cpu6502::generic;
cpuspec_t& extras = no_opcodes;

am parse_line(line_t& line) {
    if (line->data.empty()) return am::implied;
    if (line->data == "a") return am::accumulator;
    auto prefix = line->data.front();
    line->expr = line->data;
    if (prefix == '#') {
        line->expr.remove_prefix(1);
        return am::immediate;
    }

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
    if (line->data.ends_with(",y"))
        line->expr.remove_suffix(2);
    {
        if (is_byte(line, line->expr) && is_mode(line->opcodes, am::zeropage_y))
            return am::zeropage_y;
        return am::indexed_y;
    }
    if (is_mode(line->opcodes, am::relative)) return am::relative;
    if (is_mode(line->opcodes, am::zeropage) && is_byte(line, line->data)) return am::zeropage;
    return am::direct;
}

void pass1(line_t& line) {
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
    line->code.resize(cpu6502::sizes[mode]);
    //    if (!get_opcode(line->opcodes, mode, line->code[0]))
    //        fatal(*line->file, line->lnum, line->offset(line->opcode),
    //        "invalid mode for opcode: " + std::string(line->data));
}

void pass2(line_t& line) {
}

} // namespace

int main(int argc, char *argv[]) {
    using namespace local;

    uint32_t count = 0;
    pc = 0x0200;
    himem = 0xffff;
    max_addr = 0xffff;
    max_data = 0xff;
    for (int opt; (opt = getopt(argc, argv, "wvl:o:")) != -1;) {
        switch (opt) {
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
            std::cerr << "usage: as65 [options] source" << std::endl;
            return -1;
        }
    }

    if (argc == optind) goto usage;
    try {
        while (optind < argc) {
            source::compile(argv[optind++]);
        }
        if (verbose) std::cout << "loaded: " << lines.size() << " lines" << std::endl;
        if (!listfile.empty()) listing(listfile);
        for (auto& line : lines) {
            pass1(line);
            if (!line->code.empty()) pc += line->code.size();
            count += line->code.size();
        }
        if (verbose) std::cout << "code: " << count << " bytew" << std::endl;
        for (auto& line : lines) {
            pass2(line);
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
