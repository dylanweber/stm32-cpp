#include <cstddef>
#include <cstring>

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

namespace Startup {
/**
 * @brief Default interrupt handler for interrupt vector table
 *
 */
void Default_Handler();
/**
 * @brief Goes through all startup initialization, including:
 *  -- Copies initialization values from flash to RAM
 *  -- Zeros BSS area
 *  -- Calls all initializers and constructors
 *
 */
void Initialize();
}  // namespace Startup

/**
 * @brief Reset handler that exectures the initialization functions then calls main
 *
 */
extern "C" void Reset_Handler() {
	Startup::Initialize();
	boot_main();
	Startup::Default_Handler();
}

void Startup::Initialize() {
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

void Startup::Default_Handler() {
	while (true) {
		// Do nothing
	}
}

// NVIC interrupt table
extern "C" void (*const vectors[])(void)
	__attribute__((used, section(".vectors"))) = {(void (*)(void))(&__stack_top__),
												  Reset_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  nullptr,
												  nullptr,
												  nullptr,
												  nullptr,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  nullptr,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler};