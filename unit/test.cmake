option(TEST_COLOR "Use ANSI colors in test output" OFF)

add_library(test_support OBJECT "${CMAKE_CURRENT_LIST_DIR}/test.c")
target_compile_options(test_support PUBLIC -Os -Wall -Wextra -Werror)
target_include_directories(test_support PUBLIC "${CMAKE_CURRENT_LIST_DIR}")
target_bsp_setup(test_support BOARD "${BOARD}" BOOT sdram)
target_link_libraries(test_support PRIVATE omap)
if(TEST_COLOR)
	target_compile_definitions(test_support PUBLIC TEST_COLOR=1)
endif()

# The size of the board flash: its CFI dump in hwdb gives the device size as a power of 2 in word 0x27.
function(_get_flash_size board result)
	string(REPLACE "-" "_" header "${board}")
	file(STRINGS "${OMAP_INCLUDE_PATH}/gen/board_${header}.h" ids REGEX "BOARD_FLASH0_PROPS_(VID|PID)")
	foreach(line IN LISTS ids)
		string(REGEX MATCH "BOARD_FLASH0_PROPS_(VID|PID)[ \t]+([0-9]+)" _ "${line}")
		set(name ${CMAKE_MATCH_1})
		math(EXPR id "${CMAKE_MATCH_2}" OUTPUT_FORMAT HEXADECIMAL)
		string(REGEX REPLACE "^0x" "000" id "${id}")
		string(REGEX MATCH "....$" id "${id}")
		string(TOUPPER "${id}" ${name})
	endforeach()

	file(STRINGS "${HWDB_PATH}/chip/flash/cfi/${VID}-${PID}.hex" rows REGEX "^[0-9A-F]")
	string(REPLACE ";" " " words "${rows}")
	separate_arguments(words UNIX_COMMAND "${words}")
	math(EXPR device_size_word "0x27")
	list(GET words ${device_size_word} size_log2)
	math(EXPR size "1 << 0x${size_log2}")
	set(${result} ${size} PARENT_SCOPE)
endfunction()

# The BSL of the board in erased flash: the tests give it to the emulator as the fullflash.
_get_flash_size("${BOARD}" FLASH_SIZE)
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
