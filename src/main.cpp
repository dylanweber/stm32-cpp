#include "TestClass.hpp"
#include "hardware/GPIO.hpp"
#include "hardware/RCC.hpp"

#include <atomic>
#include <cstdint>
#include <cstring>

TestObj test{2};

int boot_main() {
	// static std::size_t j = 0x30;
	std::atomic<int> j = 0x30;
	// Register defintions
	// volatile uint32_t *RCC_AHB1ENR = reinterpret_cast<volatile uint32_t *>(0x40023830);

	RCC &rcc = *new RCC();

	rcc.EnableExternalSystemClock();

	// Enable GPIOC
	// *RCC_AHB1ENR |= test.GetVal();

	for (std::size_t i = 0; i < 2000000; i++) {
		// Do nothing
	}

	GPIO &gpioc = *new (GPIO::GPIOC) GPIO();
	gpioc.SetMode(GPIO::PIN13, GPIO::Mode::OUTPUT);
	gpioc.SetType(GPIO::PIN13, GPIO::Type::PUSH_PULL);
	gpioc.SetResistor(GPIO::PIN13, GPIO::PUPD::PULL_UP);
	gpioc.SetMode(GPIO::gpio_pin(2 * 6), GPIO::Mode::INPUT);

	gpioc.EnableOutput(GPIO::PIN13);

	for (std::size_t i = 0; i < 2000000; i++) {
		// Do nothing
	}

	gpioc.DisableOutput(GPIO::PIN13);

	for (std::size_t i = 0; i < 2000000; i++) {
		// Do nothing
	}

	gpioc.EnableOutput(GPIO::PIN13);

	j += gpioc.GetOutput(GPIO::PIN13);

	if (j == 0x30) {
		return 0;
	}

	for (std::size_t i = 0; i < 2000000; i++) {
		// Do nothing
	}

	while (true) {
		gpioc.EnableOutput(GPIO::PIN13);
		for (std::size_t i = 0; i < 45000; i++) {
			// j -= 2;
			//  Do nothing
		}
		gpioc.DisableOutput(GPIO::PIN13);
		for (std::size_t i = 0; i < 45000; i++) {
			// Do nothing
		}
	}
}