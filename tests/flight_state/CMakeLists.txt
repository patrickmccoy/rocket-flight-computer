# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.28)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(test_flight_state LANGUAGES C)

target_sources(app PRIVATE src/main.c)
