// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <tychosoft@gmail.com>

#pragma once

#include "opcodes.hpp"

namespace cpu6800 {
using namespace local;

inline sizespec_t sizes{
    {am::implied,       1},
    {am::immediate,     2},
    {am::immediate16,   3},
    {am::direct,        2},
    {am::relative,      2},
    {am::indexed,       2},
    {am::extended,      3}
};

inline cpuspec_t generic{
    {"aba",  {{am::implied, 0x1B}}},
    {"cba",  {{am::implied, 0x11}}},
    {"daa",  {{am::implied, 0x19}}},
    {"des",  {{am::implied, 0x34}}},
    {"dex",  {{am::implied, 0x09}}},
    {"ins",  {{am::implied, 0x31}}},
    {"inx",  {{am::implied, 0x08}}},
    {"nop",  {{am::implied, 0x01}}},
    {"rti",  {{am::implied, 0x3B}}},
    {"rts",  {{am::implied, 0x39}}},
    {"sba",  {{am::implied, 0x10}}},
    {"swi",  {{am::implied, 0x3F}}},
    {"tab",  {{am::implied, 0x16}}},
    {"tap",  {{am::implied, 0x06}}},
    {"tba",  {{am::implied, 0x17}}},
    {"tpa",  {{am::implied, 0x07}}},
    {"tsx",  {{am::implied, 0x30}}},
    {"txs",  {{am::implied, 0x35}}},
    {"wai",  {{am::implied, 0x3E}}},
    {"clc",  {{am::implied, 0x0c}}},
    {"sec",  {{am::implied, 0x0d}}},
    {"cli",  {{am::implied, 0x0e}}},
    {"sei",  {{am::implied, 0x0f}}},
    {"clv",  {{am::implied, 0x0a}}},
    {"sev",  {{am::implied, 0x0b}}},
    {"asl",  {{am::implied, 0x48}}},
    {"asr",  {{am::implied, 0x47}}},
    {"lsr",  {{am::implied, 0x44}}},
    {"rol",  {{am::implied, 0x49}}},
    {"ror",  {{am::implied, 0x46}}},

    {"coma",  {{am::implied, 0x43}}},
    {"comb",  {{am::implied, 0x53}}},
    {"nega",  {{am::implied, 0x40}}},
    {"negb",  {{am::implied, 0x50}}},
    {"psha",  {{am::implied, 0x36}}},
    {"pshb",  {{am::implied, 0x37}}},
    {"pula",  {{am::implied, 0x32}}},
    {"pulb",  {{am::implied, 0x33}}},

    {"inca",  {{am::implied, 0x4c}}},
    {"deca",  {{am::implied, 0x4a}}},
    {"incb",  {{am::implied, 0x5c}}},
    {"decb",  {{am::implied, 0x5a}}},

    {"inc", {
        {am::indexed,   0x6c},
        {am::extended,  0x7c}
    }},

    {"dec", {
        {am::indexed,   0x6a},
        {am::extended,  0x7a}
    }},

    {"neg", {
        {am::indexed,   0x60},
        {am::extended,  0x70}
    }},

    {"com", {
        {am::indexed,   0x63},
        {am::extended,  0x73}
    }},

    {"bsr",  {{am::relative, 0x20}}},
    {"bra",  {{am::relative, 0x20}}},
    {"bcc",  {{am::relative, 0x24}}},
    {"bcs",  {{am::relative, 0x25}}},
    {"beq",  {{am::relative, 0x27}}},
    {"bge",  {{am::relative, 0x2C}}},
    {"bgt",  {{am::relative, 0x2E}}},
    {"bhi",  {{am::relative, 0x22}}},
    {"ble",  {{am::relative, 0x2F}}},
    {"bls",  {{am::relative, 0x23}}},
    {"blt",  {{am::relative, 0x2D}}},
    {"bmi",  {{am::relative, 0x2B}}},
    {"bne",  {{am::relative, 0x26}}},
    {"bpl",  {{am::relative, 0x2A}}},
    {"bvc",  {{am::relative, 0x28}}},
    {"bvs",  {{am::relative, 0x29}}},

    {"jmp", {
        {am::indexed,  0x6E},
        {am::extended, 0x7E}
    }},

    {"jsr", {
        {am::direct,   0x9D},
        {am::indexed,  0xAD},
        {am::extended, 0xBD}
    }},

    {"anda", {
        {am::immediate, 0x84},
        {am::direct,    0x94},
        {am::indexed,   0xa4},
        {am::extended,  0xb4}
    }},

    {"andb", {
        {am::immediate, 0xc4},
        {am::direct,    0xd4},
        {am::indexed,   0xe4},
        {am::extended,  0xf4}
    }},

    {"oraa", {
        {am::immediate, 0x8a},
        {am::direct,    0x9a},
        {am::indexed,   0xaa},
        {am::extended,  0xba}
    }},

    {"orab", {
        {am::immediate, 0xca},
        {am::direct,    0xda},
        {am::indexed,   0xea},
        {am::extended,  0xfa}
    }},

    {"eora", {
        {am::immediate, 0x88},
        {am::direct,    0x98},
        {am::indexed,   0xa8},
        {am::extended,  0xb8}
    }},

    {"eorb", {
        {am::immediate, 0xc8},
        {am::direct,    0xd8},
        {am::indexed,   0xe8},
        {am::extended,  0xf8}
    }},

    {"bita", {
        {am::immediate, 0x85},
        {am::direct,    0x95},
        {am::indexed,   0xa5},
        {am::extended,  0xb5}
    }},

    {"bitb", {
        {am::immediate, 0xc5},
        {am::direct,    0xd5},
        {am::indexed,   0xe5},
        {am::extended,  0xf5}
    }},

    {"adda", {
        {am::immediate, 0x8b},
        {am::direct,    0x9b},
        {am::indexed,   0xab},
        {am::extended,  0xbb}
    }},

    {"addb", {
        {am::immediate, 0xcb},
        {am::direct,    0xdb},
        {am::indexed,   0xeb},
        {am::extended,  0xfb}
    }},

    {"adca", {
        {am::immediate, 0x89},
        {am::direct,    0x99},
        {am::indexed,   0xa9},
        {am::extended,  0xb9}
    }},

    {"adcb", {
        {am::immediate, 0xc9},
        {am::direct,    0xd9},
        {am::indexed,   0xe9},
        {am::extended,  0xf9}
    }},

    {"suba", {
        {am::immediate, 0x80},
        {am::direct,    0x90},
        {am::indexed,   0xa0},
        {am::extended,  0xb0}
    }},

    {"subb", {
        {am::immediate, 0xc0},
        {am::direct,    0xd0},
        {am::indexed,   0xe0},
        {am::extended,  0xf0}
    }},

    {"sbca", {
        {am::immediate, 0x82},
        {am::direct,    0x92},
        {am::indexed,   0xa2},
        {am::extended,  0xb2}
    }},

    {"sbcb", {
        {am::immediate, 0xc2},
        {am::direct,    0xd2},
        {am::indexed,   0xe2},
        {am::extended,  0xf2}
    }},

    {"cmpa", {
        {am::immediate, 0x81},
        {am::direct,    0x91},
        {am::indexed,   0xa1},
        {am::extended,  0xb1}
    }},

    {"cmpb", {
        {am::immediate, 0xc1},
        {am::direct,    0xd1},
        {am::indexed,   0xe1},
        {am::extended,  0xf1}
    }},

    {"cpx", {
        {am::immediate16, 0x8c},
        {am::direct,    0x9c},
        {am::indexed,   0xac},
        {am::extended,  0xbc}
    }},

    {"ldaa", {
        {am::immediate, 0x86},
        {am::direct,    0x96},
        {am::indexed,   0xA6},
        {am::extended,  0xB6}
    }},

    {"ldab", {
        {am::immediate, 0xC6},
        {am::direct,    0xD6},
        {am::indexed,   0xE6},
        {am::extended,  0xF6}
    }},

    {"staa", {
        {am::direct,    0x97},
        {am::indexed,   0xA7},
        {am::extended,  0xB7}
    }},

    {"stab", {
        {am::direct,    0xD7},
        {am::indexed,   0xE7},
        {am::extended,  0xF7}
    }},

    {"ldx", {
        {am::immediate16, 0xCE},
        {am::direct,    0xDE},
        {am::indexed,   0xEE},
        {am::extended,  0xFE}
    }},

    {"lds", {
        {am::immediate16,   0x8E},
        {am::direct,        0x9E},
        {am::indexed,       0xaE},
        {am::extended,      0xbE}
    }},

    {"stx", {
        {am::direct,    0xDF},
        {am::indexed,   0xEF},
        {am::extended,  0xFF}
    }}
};

inline cpuspec_t ext6801{
    {"abx", {{am::implied, 0x3A}}},
    {"mul", {{am::implied, 0x3D}}},
    {"pshx", {{am::implied, 0x3C}}},
    {"pulx", {{am::implied, 0x38}}}
};

inline variant_t variants{
    {"6800", &no_opcodes},
    {"6801", &ext6801},
    {"6803", &ext6801},
};
}

