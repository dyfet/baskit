// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <tychosoft@gmail.com>

#pragma once

#include "opcodes.hpp"

namespace cpu8080 {
using namespace local;

inline sizespec_t sizes{
    {am::implied,       1},
    {am::reg,           1},
    {am::restart,       1},
    {am::io_port,       2},
    {am::immediate,     2},
    {am::immediate16,   3},
    {am::absolute,      3},
};

inline cpuspec_t intel{
    {"mov",  {{am::reg,         0x40}}},
    {"mvi",  {{am::immediate,   0x06}}},
    {"lxi",  {{am::immediate16, 0x01}}},
    {"rst",  {{am::restart,     0xc7}}},
    {"inx",  {{am::reg,         0x03}}},
    {"dex",  {{am::reg,         0x0b}}},
    {"inr",  {{am::reg,         0x04}}},
    {"dcr",  {{am::reg,         0x05}}},
    {"push", {{am::reg,         0xC5}}},
    {"pop",  {{am::reg,         0xC1}}},
    {"in",   {{am::io_port,     0xdb}}},
    {"out",  {{am::io_port,     0xd3}}},

    {"add",  {{am::reg,         0x80}}},
    {"adc",  {{am::reg,         0x08}}},
    {"sub",  {{am::reg,         0x90}}},
    {"sbb",  {{am::reg,         0x98}}},
    {"ana",  {{am::reg,         0xa0}}},
    {"xra",  {{am::reg,         0xa8}}},
    {"ora",  {{am::reg,         0xb0}}},
    {"cmp",  {{am::reg,         0xb8}}},

    {"adi",  {{am::immediate,   0xc6}}},
    {"aci",  {{am::immediate,   0xce}}},
    {"sui",  {{am::immediate,   0xd6}}},
    {"sbi",  {{am::immediate,   0xde}}},
    {"ani",  {{am::immediate,   0xe6}}},
    {"xri",  {{am::immediate,   0xee}}},
    {"ori",  {{am::immediate,   0xf6}}},
    {"cpi",  {{am::immediate,   0xfe}}},

    {"jmp",  {{am::absolute,    0xc3}}},
    {"jnz",  {{am::absolute,    0xc2}}},
    {"jz",   {{am::absolute,    0xca}}},
    {"jnc",  {{am::absolute,    0xd2}}},
    {"jc",   {{am::absolute,    0xda}}},
    {"jpo",  {{am::absolute,    0xe2}}},
    {"jpe",  {{am::absolute,    0xea}}},
    {"jp",   {{am::absolute,    0xf2}}},
    {"jm",   {{am::absolute,    0xfa}}},
    {"call", {{am::absolute,    0xcd}}},
    {"cnz",  {{am::absolute,    0xc4}}},
    {"cz",   {{am::absolute,    0xcc}}},
    {"cnc",  {{am::absolute,    0xd4}}},
    {"cc",   {{am::absolute,    0xdc}}},
    {"cpo",  {{am::absolute,    0xe4}}},
    {"cpe",  {{am::absolute,    0xec}}},
    {"cp",   {{am::absolute,    0xf4}}},
    {"cm",   {{am::absolute,    0xfc}}},
    {"hlt",  {{am::implied,     0x76}}},
    {"ret",  {{am::implied,     0xc9}}},
    {"rnz",  {{am::implied,     0xc0}}},
    {"rz",   {{am::implied,     0xc8}}},
    {"rnc",  {{am::implied,     0xd0}}},
    {"rc",   {{am::implied,     0xd8}}},
    {"rpo",  {{am::implied,     0xe0}}},
    {"rpe",  {{am::implied,     0xe8}}},
    {"rp",   {{am::implied,     0xf0}}},
    {"rm",   {{am::implied,     0xf8}}},

    {"stc",  {{am::implied,     0x37}}},
    {"cmc",  {{am::implied,     0x3f}}},
    {"daa",  {{am::implied,     0x27}}},
    {"cma",  {{am::implied,     0x2f}}},
    {"rlc",  {{am::implied,     0x07}}},
    {"rrc",  {{am::implied,     0x0f}}},
    {"ral",  {{am::implied,     0x17}}},
    {"rar",  {{am::implied,     0x16}}},

    {"shld", {{am::absolute,    0x22}}},
    {"sta",  {{am::absolute,    0x32}}},
    {"stax", {{am::reg,         0x02}}},
    {"ldax", {{am::reg,         0x0a}}},
};

inline cpuspec_t zilog{
};
} // end namesopace
