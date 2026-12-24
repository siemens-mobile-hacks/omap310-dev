include_guard(GLOBAL)

set(OMAP_LIB_SOURCES
	"${OMAP_LIB_PATH}/init/header.S"
	"${OMAP_LIB_PATH}/init/start.S"
	"${OMAP_LIB_PATH}/init/reset_handler.c"
	"${OMAP_LIB_PATH}/clock.c"
	"${OMAP_LIB_PATH}/console.c"
	"${OMAP_LIB_PATH}/crc32.c"
	"${OMAP_LIB_PATH}/emif.c"
	"${OMAP_LIB_PATH}/printf.c"
	"${OMAP_LIB_PATH}/stopwatch.c"
	"${OMAP_LIB_PATH}/uart.c"
	"${OMAP_LIB_PATH}/wdt.c"
)

function(_bsp_add_printf)
	if (TARGET printf::printf)
		return()
	endif()

	set(BUILD_SHARED_LIBS OFF)
	set(PRINTF_BUILD_TESTS OFF)
	set(PRINTF_NO_INSTALL ON)
	set(SUPPORT_DECIMAL_SPECIFIERS OFF)
	set(SUPPORT_EXPONENTIAL_SPECIFIERS OFF)
	set(SUPPORT_MSVC_STYLE_INTEGER_SPECIFIERS OFF)
	set(SUPPORT_WRITEBACK_SPECIFIER OFF)
	set(SUPPORT_LONG_LONG OFF)
	set(USE_DOUBLE_INTERNALLY OFF)
	set(CHECK_FOR_NUL_IN_FORMAT_SPECIFIER OFF)
	set(ALIAS_STANDARD_FUNCTION_NAMES NONE CACHE STRING "" FORCE)
	add_subdirectory("${THIRD_PARTY_PATH}/printf" "${CMAKE_BINARY_DIR}/third_party/printf" EXCLUDE_FROM_ALL)
	target_compile_options(printf PRIVATE -Os)
endfunction()

function(_bsp_add_library)
	if (TARGET omap)
		return()
	endif()
	if (NOT CMAKE_ASM_COMPILER_LOADED)
		message(FATAL_ERROR "The BSP library needs ASM in the project LANGUAGES")
	endif()

	_bsp_add_printf()
	add_library(omap INTERFACE)
	target_sources(omap INTERFACE ${OMAP_LIB_SOURCES})
	target_link_libraries(omap INTERFACE printf::printf)
	target_link_options(omap INTERFACE
		"LINKER:--defsym=sprintf=sprintf_"
		"LINKER:--defsym=snprintf=snprintf_"
		"LINKER:--defsym=vsprintf=vsprintf_"
		"LINKER:--defsym=vsnprintf=vsnprintf_"
	)
endfunction()

# target_bsp_setup(<target> [BOARD <board>] [BOOT flash|sdram])
# Gives <target> its board and boot mode: flash runs from NOR at the reset vector, sdram is loaded by the BSL.
# Link the target with omap to add the BSP library, which is then built for this board and boot mode.
function(target_bsp_setup target)
	cmake_parse_arguments(ARG "" "BOARD;BOOT" "" ${ARGN})
	if (NOT ARG_BOARD)
		set(ARG_BOARD siemens-sx1)
	endif()
	if (NOT ARG_BOOT)
		set(ARG_BOOT sdram)
	endif()
	if (NOT ARG_BOOT MATCHES "^(flash|sdram)$")
		message(FATAL_ERROR "Invalid BOOT: ${ARG_BOOT}")
	endif()

	string(TOUPPER "${ARG_BOARD}" board_id)
	string(REPLACE "-" "_" board_id "${board_id}")
	string(TOUPPER "${ARG_BOOT}" boot_id)
	target_compile_definitions(${target} PUBLIC BOARD_${board_id} BOOT_${boot_id})
	target_link_options(${target} PUBLIC "SHELL:-L ${OMAP_LIB_PATH}/ld" "SHELL:-T ${OMAP_LIB_PATH}/ld/${ARG_BOOT}.ld")
	_bsp_add_library()
	set_source_files_properties(${OMAP_LIB_SOURCES} PROPERTIES COMPILE_OPTIONS "-Os;-Wall;-Wextra")

	get_target_property(type ${target} TYPE)
	if (type STREQUAL "EXECUTABLE")
		target_output_bin(${target})
	endif()
endfunction()
