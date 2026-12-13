# Tests that run on the PC. The firmware itself is built with arduino-cli.
cmake_minimum_required(VERSION 3.16)
project(tdv2usb_tests C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
enable_testing()
option(HOUSE_WERROR "Stop the build on any warning (set on GitHub)" OFF)

set(FIRMWARE ${CMAKE_CURRENT_SOURCE_DIR}/../TDV2USB)
add_executable(test_keymap test_keymap.c
    ${FIRMWARE}/tdv_control.c ${FIRMWARE}/tdv_decoder.c ${FIRMWARE}/tdv_keymap.c)
target_include_directories(test_keymap PRIVATE ${FIRMWARE})
target_compile_options(test_keymap PRIVATE
    -Wall -Wextra -Wformat=2 -Wimplicit-fallthrough
    -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition
    -Wshadow -Wpointer-arith -Wundef -Wvla -Wwrite-strings
    -Werror=implicit-function-declaration -Werror=incompatible-pointer-types
    -Werror=int-conversion -Werror=format-security)
if(HOUSE_WERROR)
    target_compile_options(test_keymap PRIVATE -Werror)
endif()
add_test(NAME keymap COMMAND test_keymap)
