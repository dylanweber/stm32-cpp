#include "TestClass.hpp"

#include <cstdint>

TestObj test{1 << 2};

int main() {
	// Register defintions
	volatile uint32_t *RCC_AHB1ENR = (volatile uint32_t *)(0x40023830);
	volatile uint32_t *GPIOC_MODER = (volatile uint32_t *)(0x40020800);
	// volatile uint32_t *GPIOC_OTYPER = (volatile uint32_t *)(GPIOC_MODER + 0x04);
	// volatile uint32_t *GPIOC_PUPDR = (volatile uint32_t *)(GPIOC_MODER + 0x0C);
	volatile uint32_t *GPIOC_ODR = (volatile uint32_t *)(GPIOC_MODER + 0x14);

	// Enable GPIOC
	*RCC_AHB1ENR |= test.GetVal();
	// *RCC_AHB1ENR |= (1 << 2);

	// Set PC13 as output
	*GPIOC_MODER |= (1 << 27);

	// Set PC13 as open drain
	// *GPIOC_OTYPER |= (1 << 13);

	// Enable input
	*GPIOC_ODR |= (1 << 13);

	while (true) {
		// Do nothing
	}
}