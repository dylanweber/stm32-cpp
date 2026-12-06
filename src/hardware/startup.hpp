/**
 * @file startup.hpp
 * @author Dylan Weber
 * @brief Startup header file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#pragma once

#include <cstddef>
#include <cstring>
#include <array>

/*
 * External definitions from linker for stack, BSS, data, and initialization/constructor
 * functions
 */

/// @brief Reference of beginning of stack in RAM
extern "C" int __stack_top__;
/// @brief Reference of beginning of zeroed RAM
extern "C" char __bss_start__;
/// @brief Reference of end of zeroed RAM
extern "C" char __bss_end__;
/// @brief Reference of beginning of initialized RAM
extern "C" char __data_start__;
/// @brief Reference of end of initialized RAM
extern "C" char __data_end__;
/// @brief Reference of beginning of initialized RAM values in flash
extern "C" char __data_flash__;
/// @brief Reference of beginning of preinitialization function pointer array
extern "C" void (*__preinit_array_start[])(void);
/// @brief Reference of end of preinitialization function pointer array
extern "C" void (*__preinit_array_end[])(void);
/// @brief Reference of beginning of initialization function pointer array
extern "C" void (*__init_array_start[])(void);
/// @brief Reference of end of preinitialization function pointer array
extern "C" void (*__init_array_end[])(void);

/**
 * @brief Beginning of bootloader execution
 * 
 * @return int Return code
 */
int boot_main();

namespace Bootloader {
/**
 * @brief Default interrupt handler for interrupt vector table
 *
 */
[[noreturn]] void Default_Handler() noexcept;
/**
 * @brief Goes through all startup initialization, including:
 *  -- Copies initialization values from flash to RAM
 *  -- Zeros BSS area
 *  -- Calls all initializers and constructors
 *
 */
void Initialize();
}  // namespace Bootloader

/**
 * @brief Default interrupt table in flash, used on boot.
 * 
 */
extern const std::array<void(*)(void), 101> vectors;