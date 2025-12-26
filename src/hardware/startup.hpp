#include <cstddef>
#include <cstring>
#include <array>

/*
 * External definitions from linker for stack, BSS, data, and initialization/constructor
 * functions
 */

extern "C" int __stack_top__;
extern "C" char __bss_start__;
extern "C" char __bss_end__;
extern "C" char __data_start__;
extern "C" char __data_end__;
extern "C" char __data_flash__;
extern "C" void (*__preinit_array_start[])(void);
extern "C" void (*__preinit_array_end[])(void);
extern "C" void (*__init_array_start[])(void);
extern "C" void (*__init_array_end[])(void);

// Prototype definition of main function
int boot_main();

namespace Bootloader {
/**
 * @brief Default interrupt handler for interrupt vector table
 *
 */
[[noreturn]] void Default_Handler() noexcept;
void SysTick_Handler() noexcept __attribute__((weak));
/**
 * @brief Goes through all startup initialization, including:
 *  -- Copies initialization values from flash to RAM
 *  -- Zeros BSS area
 *  -- Calls all initializers and constructors
 *
 */
void Initialize();
}  // namespace Bootloader

extern "C" const std::array<void(*)(void), 101> vectors;