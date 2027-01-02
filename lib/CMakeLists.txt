# SPDX-License-Identifier: MIT
zephyr_include_directories(../include)

add_subdirectory_ifdef(CONFIG_RFC_ESTIMATOR estimator)
add_subdirectory_ifdef(CONFIG_RFC_FLIGHT_STATE flight_state)
add_subdirectory_ifdef(CONFIG_RFC_LOG_FORMAT log_format)
