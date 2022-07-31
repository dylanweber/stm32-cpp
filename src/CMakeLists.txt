cmake_minimum_required(VERSION 3.23)

project(stm32-cpp-test LANGUAGES ASM C CXX)

set(elf_file ${CMAKE_PROJECT_NAME}.elf)
set(map_file ${CMAKE_PROJECT_NAME}.map)
set(hex_file ${CMAKE_PROJECT_NAME}.hex)
set(bin_file ${CMAKE_PROJECT_NAME}.bin)
set(lst_file ${CMAKE_PROJECT_NAME}.lst)

find_file(linker_script STM32F401CCU6.ld
	PATHS ${CMAKE_SOURCE_DIR}
	REQUIRED
)

# ELF executable
set(SRC main.cpp
	TestClass.cpp
	hardware/startup.cpp
	hardware/GPIO.cpp
	hardware/RCC.cpp
	hardware/PWR.cpp
	hardware/FLASH.cpp)

add_executable(${elf_file} ${SRC})

# Set standard target to C++17
target_compile_features(${elf_file} PRIVATE cxx_std_17)

# Project compile options
target_compile_options(${elf_file} PRIVATE
	-Wall
	-Wextra
	-Wold-style-cast
	-Wunused
	-Wshadow
	-Wconversion
	-Wformat=2
	-Wnull-dereference
	-Wlogical-op
	-pedantic

	-fanalyzer

	-fno-exceptions
	-fno-unwind-tables

	-flto
)

# Project link options
target_link_options(${elf_file} PRIVATE
	LINKER:-Map=${map_file}
	LINKER:--cref
	-T ${linker_script}

	-fanalyzer

	-fno-exceptions
	-fno-unwind-tables

	-nostartfiles
	-flto
)

# Set linker script as target dependency
set_target_properties(${elf_file} PROPERTIES LINK_DEPENDS ${linker_script})

# Associate .map file with build output
set_property(
	TARGET ${elf_file}
	APPEND
	PROPERTY ADDITIONAL_CLEAN_FILES ${map_file}
)

# Generate binary, hex, and list file
add_custom_command(
	TARGET ${elf_file} POST_BUILD
	BYPRODUCTS ${hex_file} ${bin_file} ${lst_file}
	MAIN_DEPENDENCY ${elf_file}
	COMMAND ${CMAKE_OBJCOPY} --output-target=ihex ${elf_file} ${hex_file}
	COMMAND ${CMAKE_OBJCOPY} --output-target=binary ${elf_file} ${bin_file}
	COMMAND ${CMAKE_OBJDUMP} --source --syms --disassemble --demangle ${elf_file} > ${lst_file}
)

# Test
# add_custom_target(
# create_file
# COMMAND echo "Hello"
# COMMENT "Generating file"
# )

# add_dependencies(${elf_file} create_file)

# Flash target
find_program(FLASH_PROG st-flash
	PATHS C:/msys64/mingw64/bin
)

if(EXISTS ${FLASH_PROG})
	add_custom_target(flash
		COMMAND ${FLASH_PROG} --connect-under-reset write ${bin_file} 0x8000000)
endif()