// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 David Sugar <>

#pragma once

#include "lines.hpp"
#include "errors.hpp"
#include <iostream>
#include <fstream>
#include <memory>
#include <stack>

namespace local {

inline std::list<std::string> filenames;

class source {
public:
    source() = delete;
    source(const source&) = delete;

    source(const std::string& filename, std::ifstream&& file, bool imported = false) : path_(std::make_shared<std::string>(filename)),
                                                                                       file_(std::move(file)),
                                                                                       imports_(imported) { filenames.emplace_back(filename); }

    auto path() const { return path_; }
    auto count() const { return count_; }
    auto is_open() const { return file_.is_open(); }

private:
    std::ifstream file_;
    text_t path_;
    bool imports_{false};
    unsigned count_{0};

    friend void compile(const std::string& path);
    friend void preproc(const line_t& line);
};

inline std::stack<source> files;
inline bool verbose = false;
inline bool importing = false;

enum class pp {
    INCLUDE,
    IMPORT,
    INSERT, // embed resource,
    NOTE,
    ASSERT,
};

using preops_t = std::unordered_map<std::string, pp, string_hash, std::equal_to<>>;

inline preops_t preops{
{".include", pp::INCLUDE},
{".inc", pp::INCLUDE},
{".import", pp::IMPORT},
{".note", pp::NOTE},
{".notice", pp::NOTE},
{".assert", pp::ASSERT},
};

inline void preproc(const line_t& line) {
    auto it = preops.find(line->opcode);
    if (it == preops.end()) {
        warn(*line->file, line->lnum, line->offset(line->opcode),
        "unknown directive: " + std::string(line->opcode));
        return;
    }
    switch (it->second) {
    case pp::NOTE:
        if (line->data.empty()) fatal(*line->file, line->lnum, line->offset(line->opcode), "note missing");
        if (!line->label.empty()) warn(*line->file, line->lnum, 0, "label ignored");
        if (!verbose) break;
        std::cout << "notice: " << line->data << std::endl;
        break;
    case pp::IMPORT:
    case pp::INCLUDE: {
        auto view = line->data;
        if (view.empty()) fatal(*line->file, line->lnum, line->offset(line->opcode), "include missing");
        if (!line->label.empty()) warn(*line->file, line->lnum, 0, "label ignored");
        if ((view.front() == view.back()) && (view.front() == '\'' || view.front() == '\"')) {
            view.remove_prefix(1);
            view.remove_suffix(1);
        }

        // import / include only once to avoid dups
        for (const auto& filename : filenames) {
            if (filename == view) return;
        }

        auto path = std::string(view);
        auto file = std::ifstream(path);
        if (!file.is_open())
            fatal(*line->file, line->lnum, line->offset(line->data),
            "include failed: " + path);
        files.emplace(path, std::move(file), it->second == pp::IMPORT);
        break;
    }
    case pp::ASSERT: {
        if (line->data.empty())
            fatal(*line->file, line->lnum, line->offset(line->data),
            "assertion missing");
        auto match = get_value(line, line->data);
        auto value = pc;
        if (!line->label.empty()) symbol::get(line->label, value);
        if (value != match)
            fatal(*line->file, line->lnum, line->offset(line->data),
            "assert faiked: " + std::to_string(value));
        break;
    }
    default:
        break;
    }
}

inline void compile(const std::string& path) {
    auto file = std::ifstream(path);
    if (!file.is_open()) throw error(path + ": failed");

    files.emplace(path, std::move(file));
    while (!files.empty()) {
        auto& top = files.top();
        std::string text;
        if (!std::getline(top.file_, text)) {
            files.pop();
            if (!files.empty()) importing = files.top().imports_;
            continue;
        }
        ++top.count_;
        char *cp = text.data();
        char quote = 0;
        while (*cp) {
            if (*cp == ';' && !quote) break;
            if (*cp == '\n' || *cp == '\r') break;
            if (isspace(*cp)) {
                ++cp;
                continue;
            }
            if (((*cp == '\'') || (*cp == '\"')) && !quote) {
                quote = *(cp++);
                continue;
            }
            if (*cp == quote) quote = 0;
            if (!quote) *cp = char(tolower(*cp));
            ++cp;
        }
        while (cp > text.c_str() && isspace(cp[-1]))
            --cp;
        if (cp == text.c_str()) continue;
        *cp = 0;
        text.resize(cp - text.c_str());

        auto lp = std::make_shared<line>();
        lp->file = top.path_;
        lp->lnum = top.count_;
        lp->imported = top.imports_;
        lp->parse(text);
        if (lp->opcode.empty()) {
            warn(*lp->file, lp->lnum, 0, "no opcode");
            continue;
        }
        if (lp->opcode[0] == '.')
            preproc(lp);
        else
            lines.push_back(lp);
    }
}

using source_t = std::shared_ptr<source>;
} // namespace local
