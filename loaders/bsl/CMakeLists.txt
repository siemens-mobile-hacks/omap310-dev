cmake_minimum_required(VERSION 3.15)

set(CMAKE_TOOLCHAIN_FILE ../../lib/toolchain.cmake)

project(bsl LANGUAGES C ASM)
set(CMAKE_C_STANDARD 11)

add_executable(bsl src/main.c)
target_compile_options(bsl PUBLIC -Os -Wall -Wextra -Werror)
target_bsp_setup(bsl BOARD ${BOARD} BOOT flash)
target_link_libraries(bsl PRIVATE omap)
