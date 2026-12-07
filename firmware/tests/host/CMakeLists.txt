# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Host tests for the pure-C parts of EkoOS (no ESP-IDF needed):
#   cmake -S firmware/tests/host -B firmware/tests/host/build
#   cmake --build firmware/tests/host/build
#   ctest --test-dir firmware/tests/host/build --output-on-failure

cmake_minimum_required(VERSION 3.16)
project(ekoos_host_tests C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    unity
    GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
    GIT_TAG v2.6.0
)
FetchContent_MakeAvailable(unity)

set(components "${CMAKE_CURRENT_LIST_DIR}/../../components")

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    set(warnings -Wall -Wextra -Werror)
endif()

enable_testing()

function(ekoos_host_test name)
    add_executable(${name} ${ARGN})
    target_link_libraries(${name} PRIVATE unity)
    target_compile_options(${name} PRIVATE ${warnings})
    target_include_directories(${name} PRIVATE
        "${components}/ismus_board/include"
        "${components}/app_registry/include"
        "${components}/svc_eko/include"
    )
    add_test(NAME ${name} COMMAND ${name})
endfunction()

ekoos_host_test(test_app_registry
    test_app_registry.c
    "${components}/app_registry/app_registry.c"
)

ekoos_host_test(test_eko_fsm
    test_eko_fsm.c
    "${components}/svc_eko/eko_fsm.c"
)
