# File: src/CMakeLists.txt
# Author: Dylan Weber
# Brief: Main CMakeLists for bootloader
# Version: 0.1
# Date: 2025-12-26
# Copyright: Apache License Version 2.0, (c) Dylan Weber 2025
#
# This CMakeLists builds the bootloader as an elf, Intel hex, and raw bin file
# on a Cortex-M4 core targetting the STM32F401CC microcontroller.
#
cmake_minimum_required(VERSION 3.23)

project(stm32-cpp-test LANGUAGES ASM C CXX)

find_package(Doxygen)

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
	lib_glue.cpp
	interrupts.cpp
	delay.cpp
	hardware/startup.cpp
	hardware/hardware.cpp
	hardware/SysTick.cpp
	hardware/SCB.cpp
	hardware/GPIO.cpp
	hardware/RCC.cpp
	hardware/PWR.cpp
	hardware/FLASH.cpp)

add_executable(${elf_file} ${SRC})

# Set standard target to C++17
target_compile_features(${elf_file} PRIVATE cxx_std_23)

# CPU link & compile options
set(CPU_SETTINGS
	-mcpu=cortex-m4
	-mfpu=fpv4-sp-d16 
	-mfloat-abi=hard
	-mthumb
)

# Project compile options
target_compile_options(${elf_file} PRIVATE
	# Warnings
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

	# CPU settings
	${CPU_SETTINGS}

	# Enable exceptions
	-fexceptions

	# Disable some C++ features
	-fno-rtti

	# Link with no default libraries
	--specs=nosys.specs
	
	-fdata-sections
	-ffunction-sections

	# Link-time optimizations
	-flto
)

# Project link options
target_link_options(${elf_file} PRIVATE
	LINKER:-Map=${map_file}
	LINKER:--cref
	-T ${linker_script}

	# CPU settings
	${CPU_SETTINGS}

	# Enable exceptions
	-fexceptions

	# Disable some C++ features
	-fno-rtti

	# Link with no default libraries
	--specs=nosys.specs
	LINKER:--warn-unresolved-symbols
	LINKER:--gc-sections

	# Do not use compiler-built-in start files
	-nostartfiles
	# Link-time optimizations
	-flto
)

target_link_libraries(${elf_file} PRIVATE
	gcc
	c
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
	COMMAND ${CMAKE_OBJCOPY} --output-target=ihex ${elf_file} ${hex_file}
	COMMAND ${CMAKE_OBJCOPY} --output-target=binary ${elf_file} ${bin_file}
	COMMAND ${CMAKE_OBJDUMP} --source --syms --disassemble --demangle ${elf_file} > ${lst_file}
	COMMAND ${CMAKE_SIZE} --format=berkeley ${elf_file}
)

# Flash target
find_program(FLASH_PROG st-flash
	PATHS C:/msys64/ucrt64/bin
		  C:/msys64/mingw64/bin
)

if(EXISTS ${FLASH_PROG})
	add_custom_target(flash
		COMMAND ${FLASH_PROG} --connect-under-reset write ${bin_file} 0x8000000
		COMMENT "Flashing binary")
endif()

# Generate documentation if doing a release build
if(CMAKE_BUILD_TYPE MATCHES "Release" AND DOXYGEN_FOUND)
	set(DOXYGEN_GENERATE_HTML YES)
	set(DOXYGEN_GENERATE_LATEX YES)

	doxygen_add_docs(${elf_file}_docs 
		ALL
		COMMENT "Generating documentation")
endif()