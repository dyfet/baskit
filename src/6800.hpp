// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <tychosoft@gmail.com>

#pragma once

#include "opcodes.hpp"

namespace cpu6800 {
using namespace local;

inline sizespec_t sizes{
    {am::implied,   1},
    {am::immediate, 2},
    {am::direct,    2},
    {am::relative,  2},
    {am::indexed,   2},
    {am::extended,  3}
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
        {am::indexed,  0xAD},
        {am::extended, 0xBD}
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
        {am::immediate, 0xCE},
        {am::direct,    0xDE},
        {am::indexed,   0xEE},
        {am::extended,  0xFE}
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

