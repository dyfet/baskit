// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <tychosoft@gmail.com>

#pragma once

#include "opcodes.hpp"

namespace cpu6502 {
using namespace local;

inline sizespec_t sizes{
    {am::implied, 1},
    {am::immediate, 2},
    {am::direct, 3},
    {am::indexed_x, 3},
    {am::indexed_y, 3},
    {am::relative, 2},
    {am::zeropage, 2},
    {am::zeropage_x, 2},
    {am::zeropage_y, 2},
    {am::indirect, 2},
    {am::indirect_x, 2},
    {am::indirect_y, 2},
    {am::indirect_abs, 3},
    {am::indirect_abs_x, 3},
    {am::accumulator, 1},
};

inline cpuspec_t generic{
    {"adc", {
        {am::immediate,0x69},{am::zeropage,0x65},{am::zeropage_x,0x75},
        {am::direct,0x6D},{am::indexed_x,0x7D},{am::indexed_y,0x79},
        {am::indirect_x,0x61},{am::indirect_y,0x71}
    }},

    {"and", {
        {am::immediate,0x29},{am::zeropage,0x25},{am::zeropage_x,0x35},
        {am::direct,0x2D},{am::indexed_x,0x3D},{am::indexed_y,0x39},
        {am::indirect_x,0x21},{am::indirect_y,0x31}
    }},

    {"asl", {
        {am::accumulator,0x0A},
        {am::zeropage,0x06},
        {am::zeropage_x,0x16},
        {am::direct,0x0E},
        {am::indexed_x,0x1E}
    }},

    {"bcc", {{am::relative,0x90}}},
    {"bcs", {{am::relative,0xB0}}},
    {"beq", {{am::relative,0xF0}}},

    {"bit", {
        {am::zeropage,0x24},
        {am::direct,0x2C}
    }},

    {"bmi", {{am::relative,0x30}}},
    {"bne", {{am::relative,0xD0}}},
    {"bpl", {{am::relative,0x10}}},
    {"brk", {{am::implied,0x00}}},
    {"bvc", {{am::relative,0x50}}},
    {"bvs", {{am::relative,0x70}}},

    {"clc", {{am::implied,0x18}}},
    {"cld", {{am::implied,0xD8}}},
    {"cli", {{am::implied,0x58}}},
    {"clv", {{am::implied,0xB8}}},

    {"cmp", {
        {am::immediate,0xC9},{am::zeropage,0xC5},{am::zeropage_x,0xD5},
        {am::direct,0xCD},{am::indexed_x,0xDD},{am::indexed_y,0xD9},
        {am::indirect_x,0xC1},{am::indirect_y,0xD1}
    }},

    {"cpx", {
        {am::immediate,0xE0},
        {am::zeropage,0xE4},
        {am::direct,0xEC}
    }},

    {"cpy", {
        {am::immediate,0xC0},
        {am::zeropage,0xC4},
        {am::direct,0xCC}
    }},

    {"dec", {
        {am::zeropage,0xC6},
        {am::zeropage_x,0xD6},
        {am::direct,0xCE},
        {am::indexed_x,0xDE}
    }},

    {"dex", {{am::implied,0xCA}}},
    {"dey", {{am::implied,0x88}}},

    {"eor", {
        {am::immediate,0x49},{am::zeropage,0x45},{am::zeropage_x,0x55},
        {am::direct,0x4D},{am::indexed_x,0x5D},{am::indexed_y,0x59},
        {am::indirect_x,0x41},{am::indirect_y,0x51}
    }},

    {"inc", {
        {am::zeropage,0xE6},
        {am::zeropage_x,0xF6},
        {am::direct,0xEE},
        {am::indexed_x,0xFE}
    }},

    {"inx", {{am::implied,0xE8}}},
    {"iny", {{am::implied,0xC8}}},

    {"jmp", {
        {am::direct,0x4C},
        {am::indirect_abs,0x6C}
    }},

    {"jsr", {
        {am::direct,0x20}
    }},

    {"lda", {
        {am::immediate,0xA9},{am::zeropage,0xA5},{am::zeropage_x,0xB5},
        {am::direct,0xAD},{am::indexed_x,0xBD},{am::indexed_y,0xB9},
        {am::indirect_x,0xA1},{am::indirect_y,0xB1}
    }},

    {"ldx", {
        {am::immediate,0xA2},
        {am::zeropage,0xA6},
        {am::zeropage_y,0xB6},
        {am::direct,0xAE},
        {am::indexed_y,0xBE}
    }},

    {"ldy", {
        {am::immediate,0xA0},
        {am::zeropage,0xA4},
        {am::zeropage_x,0xB4},
        {am::direct,0xAC},
        {am::indexed_x,0xBC}
    }},

    {"lsr", {
        {am::accumulator,0x4A},
        {am::zeropage,0x46},
        {am::zeropage_x,0x56},
        {am::direct,0x4E},
        {am::indexed_x,0x5E}
    }},

    {"nop", {{am::implied,0xEA}}},

    {"ora", {
        {am::immediate,0x09},{am::zeropage,0x05},{am::zeropage_x,0x15},
        {am::direct,0x0D},{am::indexed_x,0x1D},{am::indexed_y,0x19},
        {am::indirect_x,0x01},{am::indirect_y,0x11}
    }},

    {"pha", {{am::implied,0x48}}},
    {"php", {{am::implied,0x08}}},
    {"pla", {{am::implied,0x68}}},
    {"plp", {{am::implied,0x28}}},

    {"rol", {
        {am::accumulator,0x2A},
        {am::zeropage,0x26},
        {am::zeropage_x,0x36},
        {am::direct,0x2E},
        {am::indexed_x,0x3E}
    }},

    {"ror", {
        {am::accumulator,0x6A},
        {am::zeropage,0x66},
        {am::zeropage_x,0x76},
        {am::direct,0x6E},
        {am::indexed_x,0x7E}
    }},

    {"rti", {{am::implied,0x40}}},
    {"rts", {{am::implied,0x60}}},

    {"sbc", {
        {am::immediate,0xE9},{am::zeropage,0xE5},{am::zeropage_x,0xF5},
        {am::direct,0xED},{am::indexed_x,0xFD},{am::indexed_y,0xF9},
        {am::indirect_x,0xE1},{am::indirect_y,0xF1}
    }},

    {"sec", {{am::implied,0x38}}},
    {"sed", {{am::implied,0xF8}}},
    {"sei", {{am::implied,0x78}}},

    {"sta", {
        {am::zeropage,0x85},{am::zeropage_x,0x95},
        {am::direct,0x8D},{am::indexed_x,0x9D},{am::indexed_y,0x99},
        {am::indirect_x,0x81},{am::indirect_y,0x91}
    }},

    {"stx", {
        {am::zeropage,0x86},
        {am::zeropage_y,0x96},
        {am::direct,0x8E}
    }},

    {"sty", {
        {am::zeropage,0x84},
        {am::zeropage_x,0x94},
        {am::direct,0x8C}
    }},

    {"tax", {{am::implied,0xAA}}},
    {"tay", {{am::implied,0xA8}}},
    {"tsx", {{am::implied,0xBA}}},
    {"txa", {{am::implied,0x8A}}},
    {"txs", {{am::implied,0x9A}}},
    {"tya", {{am::implied,0x98}}}
};

inline cpuspec_t undocumented{

    {"ahx", {
        {am::indexed_y,  0x9F},
        {am::indirect_y, 0x93}
    }},

    {"alr", {{am::immediate, 0x4B}}},
    {"anc", {{am::immediate, 0x0B}}},
    {"arr", {{am::immediate, 0x6B}}},
    {"axs", {{am::immediate, 0xCB}}},

    {"dcp", {
        {am::zeropage,   0xC7},
        {am::zeropage_x, 0xD7},
        {am::direct,     0xCF},
        {am::indexed_x,  0xDF},
        {am::indexed_y,  0xDB},
        {am::indirect_x, 0xC3},
        {am::indirect_y, 0xD3}
    }},

    {"isc", {
        {am::zeropage,   0xE7},
        {am::zeropage_x, 0xF7},
        {am::direct,     0xEF},
        {am::indexed_x,  0xFF},
        {am::indexed_y,  0xFB},
        {am::indirect_x, 0xE3},
        {am::indirect_y, 0xF3}
    }},

    {"jam", {{am::implied, 0x02}}},
    {"las", {{am::indexed_y, 0xBB}}},

    {"lax", {
        {am::immediate,  0xAB},
        {am::zeropage,   0xA7},
        {am::zeropage_y, 0xB7},
        {am::direct,     0xAF},
        {am::indexed_y,  0xBF},
        {am::indirect_x, 0xA3},
        {am::indirect_y, 0xB3}
    }},

    {"rla", {
        {am::zeropage,   0x27},
        {am::zeropage_x, 0x37},
        {am::direct,     0x2F},
        {am::indexed_x,  0x3F},
        {am::indexed_y,  0x3B},
        {am::indirect_x, 0x23},
        {am::indirect_y, 0x33}
    }},

    {"rra", {
        {am::zeropage,   0x67},
        {am::zeropage_x, 0x77},
        {am::direct,     0x6F},
        {am::indexed_x,  0x7F},
        {am::indexed_y,  0x7B},
        {am::indirect_x, 0x63},
        {am::indirect_y, 0x73}
    }},

    {"sax", {
        {am::zeropage,   0x87},
        {am::zeropage_y, 0x97},
        {am::direct,     0x8F},
        {am::indirect_x, 0x83}
    }},

    {"shx", {{am::indexed_y, 0x9E}}},
    {"shy", {{am::indexed_x, 0x9C}}},

    {"slo", {
        {am::zeropage,   0x07},
        {am::zeropage_x, 0x17},
        {am::direct,     0x0F},
        {am::indexed_x,  0x1F},
        {am::indexed_y,  0x1B},
        {am::indirect_x, 0x03},
        {am::indirect_y, 0x13}
    }},

    {"sre", {
        {am::zeropage,   0x47},
        {am::zeropage_x, 0x57},
        {am::direct,     0x4F},
        {am::indexed_x,  0x5F},
        {am::indexed_y,  0x5B},
        {am::indirect_x, 0x43},
        {am::indirect_y, 0x53}
    }},

    {"tas", {{am::indexed_y, 0x9B}}},
    {"xaa", {{am::immediate, 0x8B}}}
};

inline cpuspec_t cmos{
    {"bra", {{am::relative, 0x80}}},
    {"phx", {{am::implied, 0xDA}}},
    {"phy", {{am::implied, 0x5A}}},
    {"plx", {{am::implied, 0xFA}}},
    {"ply", {{am::implied, 0x7A}}},

    {"stz", {
        {am::zeropage,   0x64},
        {am::zeropage_x, 0x74},
        {am::direct,     0x9C},
        {am::indexed_x,  0x9E}
    }},

    {"trb", {
        {am::zeropage, 0x14},
        {am::direct,   0x1C}
    }},

    {"tsb", {
        {am::zeropage, 0x04},
        {am::direct,   0x0C}
    }},

    {"adc", {{am::indirect, 0x72}}},
    {"and", {{am::indirect, 0x32}}},

    {"bit", {
        {am::immediate,  0x89},
        {am::zeropage_x, 0x34},
        {am::indexed_x,  0x3C}
    }},

    {"cmp", {{am::indirect, 0xD2}}},
    {"eor", {{am::indirect, 0x52}}},
    {"lda", {{am::indirect, 0xB2}}},
    {"ora", {{am::indirect, 0x12}}},
    {"sbc", {{am::indirect, 0xF2}}},
    {"sta", {{am::indirect, 0x92}}},
    {"inc", {{am::accumulator, 0x1A}}},
    {"dec", {{am::accumulator, 0x3A}}},
    {"jmp", {{am::indirect_abs_x, 0x7C}}}
};

inline cpuspec_t wdc{
    {"bra", {{am::relative, 0x80}}},
    {"phx", {{am::implied, 0xDA}}},
    {"phy", {{am::implied, 0x5A}}},
    {"plx", {{am::implied, 0xFA}}},
    {"ply", {{am::implied, 0x7A}}},

    {"stz", {
        {am::zeropage,   0x64},
        {am::zeropage_x, 0x74},
        {am::direct,     0x9C},
        {am::indexed_x,  0x9E}
    }},

    {"trb", {
        {am::zeropage, 0x14},
        {am::direct,   0x1C}
    }},

    {"tsb", {
        {am::zeropage, 0x04},
        {am::direct,   0x0C}
    }},

    {"wai", {{am::implied, 0xCB}}},
    {"stp", {{am::implied, 0xDB}}},
    {"adc", {{am::indirect, 0x72}}},
    {"and", {{am::indirect, 0x32}}},

    {"bit", {
        {am::immediate,  0x89},
        {am::zeropage_x, 0x34},
        {am::indexed_x,  0x3C}
    }},

    {"cmp", {{am::indirect, 0xD2}}},
    {"eor", {{am::indirect, 0x52}}},
    {"lda", {{am::indirect, 0xB2}}},
    {"ora", {{am::indirect, 0x12}}},
    {"sbc", {{am::indirect, 0xF2}}},
    {"sta", {{am::indirect, 0x92}}},
    {"inc", {{am::accumulator, 0x1A}}},
    {"dec", {{am::accumulator, 0x3A}}},
    {"jmp", {{am::indirect_abs_x, 0x7C}}}
};

inline variant_t variants{
    {"6502", &no_opcodes},
    {"undocumented", &undocumented},
    {"65c02", &cmos},
    {"wfc6502", &wdc},
};
} // namespace cpu6502
