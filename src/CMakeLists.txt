# SPDX-License-Identifier: AGPL-3.0-or-later
# Copyright (C) 2025 David Sugar <tychosoft@gmail.com>

add_executable(as65 as65.cpp 6502.hpp)
add_executable(as68 as68.cpp 6800.hpp)
add_executable(as18 as18.cpp 1802.hpp)
add_executable(as80 as80.cpp 8080.hpp)

install(TARGETS as65 as68 as18 as80 DESTINATION ${CMAKE_INSTALL_BINDIR})

