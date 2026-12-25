option(TEST_COLOR "Use ANSI colors in test output" OFF)

add_library(test_support OBJECT "${CMAKE_CURRENT_LIST_DIR}/test.c")
target_compile_options(test_support PUBLIC -Os -Wall -Wextra -Werror)
target_include_directories(test_support PUBLIC "${CMAKE_CURRENT_LIST_DIR}")
target_bsp_setup(test_support BOARD "${BOARD}" BOOT sdram)
target_link_libraries(test_support PRIVATE omap)
if(TEST_COLOR)
	target_compile_definitions(test_support PUBLIC TEST_COLOR=1)
endif()

# The BSL of the board in erased flash: the tests give it to the emulator as the fullflash.
# The SX1 flash, a 28F256L18, holds 32 MiB.
set(FLASH_SIZE 0x2000000)
set(BSL_IMAGE "${CMAKE_CURRENT_LIST_DIR}/../boot/bsl-${BOARD}.bin")
add_custom_command(
	OUTPUT "${CMAKE_BINARY_DIR}/fullflash.bin"
	COMMAND ${ARM_OBJCOPY} -I binary -O binary --gap-fill=0xFF --pad-to=${FLASH_SIZE} "${BSL_IMAGE}"
		"${CMAKE_BINARY_DIR}/fullflash.bin"
	DEPENDS "${BSL_IMAGE}"
	COMMENT "Generating fullflash.bin"
)
add_custom_target(fullflash DEPENDS "${CMAKE_BINARY_DIR}/fullflash.bin")

function(add_peripheral_test name)
	add_executable(${name} ${ARGN})
	add_dependencies(${name} fullflash)
	target_compile_options(${name} PUBLIC -Os -Wall -Wextra -Werror)
	target_link_libraries(${name} PUBLIC test_support)
	target_output_bin(${name})
endfunction()
