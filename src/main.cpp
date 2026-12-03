/**
 * @file main.cpp
 * @author Dylan Weber
 * @brief Main bootloader entry source file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "TestClass.hpp"
#include "interrupts.hpp"
#include "delay.hpp"
#include "hardware/hardware.hpp"

#include <cstdint>
#include <cstring>
#include <atomic>
#include <exception>

/**
 * @brief Basic SysTick counter
 * 
 */
static std::atomic<std::uint32_t> counter = 0;

/**
 * @brief Basic SysTick interrupt
 * 
 */
void SysTick_Interrupt() {
	counter++;
}

int boot_main() {
	// Set MCU clock speed
	auto sys_clock = g_RCC->EnableExternalSystemClock();

	// Create vector table in static RAM
	static InterruptVectorTable vector_table{};

	// Set SysTick interrupt function
	vector_table.SetInterrupt(InterruptVectorTable::Type::SYS_TICK, SysTick_Interrupt);

	// Apply new vector table
	vector_table.Apply();

	// Configure SysTick timer & interrupts
	g_SysTick->Configure(sys_clock, 1000);

	// Create delay class
	DelayHelper dh{counter};
	dh.DelayMilliseconds(2000); // Delay 2 sec

	g_RCC->EnableGPIO(GPIO::GPIOC);
	g_GPIOC->SetMode(GPIO::PIN13, GPIO::Mode::OUTPUT);
	g_GPIOC->SetType(GPIO::PIN13, GPIO::Type::PUSH_PULL);
	g_GPIOC->SetResistor(GPIO::PIN13, GPIO::PUPD::PULL_UP);

	try {
		throw std::exception{};
	} catch (...) {
		g_GPIOC->EnableOutput(GPIO::PIN13);
		dh.DelayMilliseconds(150);
		g_GPIOC->DisableOutput(GPIO::PIN13);
		dh.DelayMilliseconds(150);
	}

	// Blinking LED loop
	while (true) {
		g_GPIOC->EnableOutput(GPIO::PIN13);
		dh.DelayMilliseconds(500);
		g_GPIOC->DisableOutput(GPIO::PIN13);
		dh.DelayMilliseconds(500);
	}
}