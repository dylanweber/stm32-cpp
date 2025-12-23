#include "TestClass.hpp"
#include "hardware/hardware.hpp"

#include <cstdint>
#include <cstring>

int boot_main() {
	g_RCC->EnableExternalSystemClock();

	for (std::size_t i = 0; i < 2000000; i++) {
		// Do nothing
	}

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