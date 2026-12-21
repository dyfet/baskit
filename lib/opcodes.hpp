// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <tychosoft@gmail.com>

#pragma once

#include <string.hpp>
#include <unordered_map>

namespace local {
enum class am {
    implied,
    address,
    procedure,

    reg, // R0-RF encoded in opcode
    immediate8,
    immediate16,

    short_branch,
    long_branch,

    io_port,

    immediate,
    direct,
    extended,
    relative,
    zeropage,
    zeropage_x,
    zeropage_y,
    indirect,
    indirect_x,
    indirect_y,
    indirect_abs,
    indirect_abs_x,
    indexed,
    indexed_x,
    indexed_y,
    accumulator,
    invalid
};

using sizespec_t = std::unordered_map<am, size_t>;
using addrmodes = std::unordered_map<am, uint16_t>;
using cpuspec_t = std::unordered_map<std::string, addrmodes, string_hash, std::equal_to<>>;
using modespec_t = std::unordered_map<std::string, uint16_t, string_hash, std::equal_to<>>;
using opmodes_t = std::pair<const addrmodes *, const addrmodes *>;
using variant_t = std::unordered_map<std::string, cpuspec_t *>;

struct address_t {
    std::string_view expr;
    am mode{am::invalid};
};

inline cpuspec_t no_opcodes;
inline addrmodes no_address;

inline opmodes_t get_opcodes(const std::string_view& opcode, const cpuspec_t& spec, const cpuspec_t *extra = &no_opcodes) {
    opmodes_t modes{&no_address, &no_address};
    if (auto it = spec.find(opcode); it != spec.end())
        modes.first = &it->second;
    if (auto it = extra->find(opcode); it != extra->end())
        modes.second = &it->second;
    return modes;
}

inline bool is_opcodes(const opmodes_t& modes) {
    return !modes.first->empty() || !modes.second->empty();
}

inline bool is_mode(const opmodes_t& modes, am mode) {
    return modes.first->contains(mode) || modes.second->contains(mode);
}

inline bool get_opcode(const opmodes_t& m, am mode, uint8_t& code) {
    auto it = m.first->find(mode);
    if (it != m.first->end()) {
        code = it->second;
        return true;
    }
    it = m.second->find(mode);
    if (it == m.second->end()) return false;
    code = it->second;
    return true;
}
} // namespace local
