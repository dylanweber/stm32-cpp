#include "GPIO.hpp"
#include "TestClass.hpp"

#include <cstdint>
#include <cstring>

TestObj test{2};

int main() {
	// static std::size_t j = 0x30;
	// Register defintions
	volatile uint32_t *RCC_AHB1ENR = (volatile uint32_t *)(0x40023830);

	// Enable GPIOC
	*RCC_AHB1ENR |= test.GetVal();

	for (std::size_t i = 0; i < 2000000; i++) {
		// Do nothing
	}

	GPIO &gpioc = *new (GPIO::GPIOC) GPIO();
	gpioc.SetMode(2 * 6, GPIO::INPUT);

	gpioc.EnableOutput(13);

	for (std::size_t i = 0; i < 2000000; i++) {
		// Do nothing
	}

	gpioc.DisableOutput(13);

	for (std::size_t i = 0; i < 2000000; i++) {
		// Do nothing
	}

	gpioc.EnableOutput(13);

	for (std::size_t i = 0; i < 2000000; i++) {
		// Do nothing
	}

	while (true) {
		gpioc.EnableOutput(13);
		for (std::size_t i = 0; i < 45000; i++) {
			// j -= 2;
			//  Do nothing
		}
		gpioc.DisableOutput(13);
		for (std::size_t i = 0; i < 45000; i++) {
			// Do nothing
		}
	}
}