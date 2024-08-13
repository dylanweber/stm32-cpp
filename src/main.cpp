#include "TestClass.hpp"
#include "hardware/GPIO.hpp"
#include "hardware/RCC.hpp"

#include <cstdint>
#include <cstring>

int boot_main() {
	RCC &rcc = *new RCC();

	rcc.EnableExternalSystemClock();

	for (std::size_t i = 0; i < 2000000; i++) {
		// Do nothing
	}

	GPIO &gpioc = *new (GPIO::GPIOC) GPIO();
	gpioc.SetMode(GPIO::PIN13, GPIO::Mode::OUTPUT);
	gpioc.SetType(GPIO::PIN13, GPIO::Type::PUSH_PULL);
	gpioc.SetResistor(GPIO::PIN13, GPIO::PUPD::PULL_UP);

	while (true) {
		gpioc.EnableOutput(GPIO::PIN13);
		for (std::size_t i = 0; i < 20000000; i++) {
			//  Do nothing
		}
		gpioc.DisableOutput(GPIO::PIN13);
		for (std::size_t i = 0; i < 20000000; i++) {
			// Do nothing
		}
	}
}