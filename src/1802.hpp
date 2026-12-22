// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <tychosoft@gmail.com>

#pragma once

#include "opcodes.hpp"

namespace cpu1802 {
using namespace local;

inline sizespec_t sizes{
    {am::implied,       1},

    {am::reg,           1}, // Rx nibble injected into opcode

    {am::immediate,     2}, // ADI n, ANI n,
    {am::short_branch,  2}, // BR, BZ, BNZ, ...
    {am::long_branch,   3}, // LBR, LBZ, LBNZ, ...

    {am::io_port,       1}, // INP n, OUT n
};

inline cpuspec_t cdp1802{
    {"idl",  {{am::implied,      0x00}}},

    {"ldn",  {{am::reg,          0x00}}},
    {"inc",  {{am::reg,          0x10}}},
    {"dec",  {{am::reg,          0x20}}},

    {"br",   {{am::short_branch, 0x30}}},
    {"bq",   {{am::short_branch, 0x31}}},
    {"bz",   {{am::short_branch, 0x32}}},
    {"bdf",  {{am::short_branch, 0x33}}},
    {"b1",   {{am::short_branch, 0x34}}},
    {"b2",   {{am::short_branch, 0x35}}},
    {"b3",   {{am::short_branch, 0x36}}},
    {"b4",   {{am::short_branch, 0x37}}},
    {"skp",  {{am::implied,      0x38}}},
    {"bnq",  {{am::short_branch, 0x39}}},
    {"bnz",  {{am::short_branch, 0x3A}}},
    {"bnf",  {{am::short_branch, 0x3B}}},
    {"bn1",  {{am::short_branch, 0x3C}}},
    {"bn2",  {{am::short_branch, 0x3D}}},
    {"bn3",  {{am::short_branch, 0x3E}}},
    {"bn4",  {{am::short_branch, 0x3F}}},

    {"lda",  {{am::reg,          0x40}}},
    {"str",  {{am::reg,          0x50}}},

    {"irx",  {{am::implied,      0x60}}},
    {"out",  {{am::io_port,      0x60}}},
    {"inp",  {{am::io_port,      0x68}}},

    {"ret",  {{am::implied,      0x70}}},
    {"dis",  {{am::implied,      0x71}}},
    {"ldxa", {{am::implied,      0x72}}},
    {"stxd", {{am::implied,      0x73}}},
    {"adc",  {{am::implied,      0x74}}},
    {"sdb",  {{am::implied,      0x75}}},
    {"shrc", {{am::implied,      0x76}}},
    {"smb",  {{am::implied,      0x77}}},
    {"sav",  {{am::implied,      0x78}}},
    {"mark", {{am::implied,      0x79}}},
    {"req",  {{am::implied,      0x7A}}},
    {"seq",  {{am::implied,      0x7B}}},
    {"adci", {{am::immediate,    0x7C}}},
    {"sdbi", {{am::immediate,    0x7D}}},
    {"shlc", {{am::implied,      0x7E}}},
    {"smbi", {{am::immediate,    0x7F}}},

    {"glo",  {{am::reg,          0x80}}},
    {"ghi",  {{am::reg,          0x90}}},
    {"plo",  {{am::reg,          0xA0}}},
    {"phi",  {{am::reg,          0xB0}}},

    {"lbr",  {{am::long_branch,  0xC0}}},
    {"lbq",  {{am::long_branch,  0xC1}}},
    {"lbz",  {{am::long_branch,  0xC2}}},
    {"lbdf", {{am::long_branch,  0xC3}}},
    {"nop",  {{am::implied,      0xC4}}},
    {"lsnq", {{am::implied,      0xC5}}},
    {"lsnz", {{am::implied,      0xC6}}},
    {"lsnf", {{am::implied,      0xC7}}},
    {"lskp", {{am::implied,      0xC8}}},
    {"lbnq", {{am::long_branch,  0xC9}}},
    {"lbnz", {{am::long_branch,  0xCA}}},
    {"lbnf", {{am::long_branch,  0xCB}}},
    {"lsie", {{am::implied,      0xCC}}},
    {"lsq",  {{am::implied,      0xCD}}},
    {"lsz",  {{am::implied,      0xCE}}},
    {"lsdf", {{am::implied,      0xCF}}},

    {"sep",  {{am::reg,          0xD0}}},
    {"sex",  {{am::reg,          0xE0}}},

    {"ldx",  {{am::implied,      0xF0}}},
    {"or",   {{am::implied,      0xF1}}},
    {"and",  {{am::implied,      0xF2}}},
    {"xor",  {{am::implied,      0xF3}}},
    {"add",  {{am::implied,      0xF4}}},
    {"sd",   {{am::implied,      0xF5}}},
    {"shr",  {{am::implied,      0xF6}}},
    {"sm",   {{am::implied,      0xF7}}},
    {"ldi",  {{am::immediate,    0xF8}}},
    {"ori",  {{am::immediate,    0xF9}}},
    {"ani",  {{am::immediate,    0xFA}}},
    {"xri",  {{am::immediate,    0xFB}}},
    {"adi",  {{am::immediate,    0xFC}}},
    {"sdi",  {{am::immediate,    0xFD}}},
    {"shl",  {{am::implied,      0xFE}}},
    {"smi",  {{am::immediate,    0xFF}}}
};
}
