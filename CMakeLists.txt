# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.28)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(rocket_flight_computer LANGUAGES C)

target_include_directories(app PRIVATE app/include)
target_sources(app PRIVATE
  app/src/main.c
  app/src/channels.c
  app/src/sampling.c
  app/src/estimation.c
  app/src/logger.c
  app/src/status.c
)
target_sources_ifdef(CONFIG_RFC_SHELL app PRIVATE app/src/shell_cmds.c)
