get_filename_component(OMAP_LIB_PATH ${CMAKE_CURRENT_LIST_DIR} ABSOLUTE)
get_filename_component(OMAP_INCLUDE_PATH ${CMAKE_CURRENT_LIST_DIR}/../include ABSOLUTE)
get_filename_component(THIRD_PARTY_PATH ${CMAKE_CURRENT_LIST_DIR}/../third_party ABSOLUTE)
get_filename_component(HWDB_PATH ${CMAKE_CURRENT_LIST_DIR}/../hwdb ABSOLUTE)

set(CMAKE_C_COMPILER_WORKS true)
set(CMAKE_EXPORT_COMPILE_COMMANDS true)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_LIBRARY_ARCHITECTURE arm-none-eabi)

find_program(ARM_C_COMPILER arm-none-eabi-gcc${CMAKE_EXECUTABLE_SUFFIX} NO_CACHE REQUIRED)
find_program(ARM_OBJCOPY arm-none-eabi-objcopy${CMAKE_EXECUTABLE_SUFFIX} NO_CACHE REQUIRED)

set(CMAKE_C_COMPILER ${ARM_C_COMPILER} CACHE INTERNAL "CMAKE_C_COMPILER")

# SPRU671 section 2 and Table 5: the TI925T core implements ARMv4T.
add_compile_options(-march=armv4t -mtune=arm9tdmi -marm -msoft-float -mlittle-endian -ffreestanding -ffunction-sections -fdata-sections)
include_directories(${OMAP_INCLUDE_PATH} ${OMAP_INCLUDE_PATH}/gen/peripheral ${OMAP_LIB_PATH})
add_link_options(-Wl,-z,max-page-size=1 -ffreestanding -nostartfiles -Wl,--gc-sections --specs=nano.specs --specs=nosys.specs)
include("${OMAP_LIB_PATH}/omap.cmake")

function(target_output_bin target)
	set_property(TARGET ${target} PROPERTY SUFFIX ".elf")
	add_custom_command(TARGET ${target} POST_BUILD
		COMMAND ${ARM_OBJCOPY} -O binary "${CMAKE_CURRENT_BINARY_DIR}/${target}.elf" "${CMAKE_CURRENT_BINARY_DIR}/${target}.bin"
		COMMENT "Generating binary file: ${target}.bin"
	)
endfunction()
