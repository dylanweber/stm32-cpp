#include "TestClass.hpp"
#include "interrupts.hpp"
#include "hardware/hardware.hpp"

#include <cstdint>
#include <cstring>
#include <atomic>

static std::atomic<std::uint32_t> counter = 0;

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

	while (counter < 2000);

	g_RCC->EnableGPIO(GPIO::GPIOC);
	g_GPIOC->SetMode(GPIO::PIN13, GPIO::Mode::OUTPUT);
	g_GPIOC->SetType(GPIO::PIN13, GPIO::Type::PUSH_PULL);
	g_GPIOC->SetResistor(GPIO::PIN13, GPIO::PUPD::PULL_UP);

	while (true) {
		g_GPIOC->EnableOutput(GPIO::PIN13);
		for (std::size_t i = 0; i < 20000000; i++) {
			//  Do nothing
		}
		g_GPIOC->DisableOutput(GPIO::PIN13);
		for (std::size_t i = 0; i < 20000000; i++) {
			// Do nothing
		}
	}
}