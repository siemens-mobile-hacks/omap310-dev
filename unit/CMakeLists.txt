cmake_minimum_required(VERSION 3.15)

set(CMAKE_TOOLCHAIN_FILE ../lib/toolchain.cmake)

project(unit LANGUAGES C ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

include(test.cmake)

add_peripheral_test(clock clock/test.c)
add_peripheral_test(dma dma/test.c)
add_peripheral_test(gpio gpio/test.c)
add_peripheral_test(i2c i2c/test.c)
add_peripheral_test(lcdc lcdc/test.c)
add_peripheral_test(mcbsp mcbsp/test.c)
add_peripheral_test(mmc mmc/test.c)
add_peripheral_test(mpuio mpuio/test.c)
add_peripheral_test(timer timer/test.c)
add_peripheral_test(uart uart/test.c)
