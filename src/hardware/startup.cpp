/**
 * @file startup.cpp
 * @author Dylan Weber
 * @brief Startup source file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "startup.hpp"

/**
 * @brief Reset handler that exectures the initialization functions then calls main
 *
 */
extern "C" void Reset_Handler() {
	Bootloader::Initialize();
	boot_main();
	Bootloader::Default_Handler();
}

void Bootloader::Initialize() {
	size_t count;

	// Copy static values from flash .data to RAM .data
	count = &__data_end__ - &__data_start__;
	std::memcpy(&__data_start__, &__data_flash__, count);

	// Set BSS area to zero
	count = &__bss_end__ - &__bss_start__;
	std::memset(&__bss_start__, 0, count);

	// Call all initializers & constructors
	size_t i;

	count = __preinit_array_end - __preinit_array_start;
	for (i = 0; i < count; i++)
		__preinit_array_start[i]();

	count = __init_array_end - __init_array_start;
	for (i = 0; i < count; i++)
		__init_array_start[i]();
}

[[noreturn]] void Bootloader::Default_Handler() noexcept {
	while (true) {
		// Do nothing
	}
}

// NVIC interrupt table
extern "C" const std::array<void(*)(void), 101> vectors
	__attribute__((used, section(".vectors"))) = {(void (*)(void))(&__stack_top__),
												  Reset_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  nullptr,
												  nullptr,
												  nullptr,
												  nullptr,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  nullptr,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler,
												  Bootloader::Default_Handler};