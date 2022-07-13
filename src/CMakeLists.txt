cmake_minimum_required(VERSION 3.23)

project(stm32-cpp-test LANGUAGES ASM C CXX)

set(elf_file ${CMAKE_PROJECT_NAME}.elf)
set(map_file ${CMAKE_PROJECT_NAME}.map)
set(hex_file ${CMAKE_PROJECT_NAME}.hex)
set(bin_file ${CMAKE_PROJECT_NAME}.bin)
set(lst_file ${CMAKE_PROJECT_NAME}.lst)

set(linker_script ${CMAKE_SOURCE_DIR}/STM32F401CCU6.ld)

# ELF executable
set(SRC startup.cpp
	main.cpp
	TestClass.cpp
	GPIO.cpp)

add_executable(${elf_file} ${SRC})

# Project compile options
target_compile_options(${elf_file} PRIVATE
	-Wall
	-Wextra
)

# Project link options
target_link_options(${elf_file} PRIVATE
	LINKER:-Map=${map_file}
	LINKER:--cref
	-T ${linker_script}
)

# Set linker script as target dependency
set_target_properties(${elf_file} PROPERTIES LINK_DEPENDS ${linker_script})

# Associate .map file with build output
set_property(
	TARGET ${elf_file}
	APPEND
	PROPERTY ADDITIONAL_CLEAN_FILES ${map_file}
)

# Generate binary & hex file file
add_custom_command(
	TARGET ${elf_file} POST_BUILD
	BYPRODUCTS ${hex_file} ${bin_file} ${lst_file}
	MAIN_DEPENDENCY ${elf_file}
	COMMAND ${CMAKE_OBJCOPY} --output-target=ihex ${elf_file} ${hex_file}
	COMMAND ${CMAKE_OBJCOPY} --output-target=binary ${elf_file} ${bin_file}
	COMMAND ${CMAKE_OBJDUMP} --source --syms --disassemble --demangle ${elf_file} > ${lst_file}
)