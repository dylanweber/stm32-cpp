#include <cstddef>
#include <cstdint>
#include <type_traits>

#pragma once

using reg32_t = volatile uint32_t;

class GPIO {
  private:
	reg32_t MODER;
	reg32_t OTYPER;
	reg32_t OSPEEDR;
	reg32_t PUPDR;
	reg32_t IDR;
	reg32_t ODR;
	reg32_t BSRR;
	reg32_t LCKR;
	reg32_t AFRL;
	reg32_t AFRH;

  public:
	enum gpio_selection { GPIOA = 0, GPIOB = 1, GPIOC = 2, GPIOD = 3, GPIOE = 4, GPIOH = 7 };
	enum gpio_mode { INPUT, OUTPUT, ALTERNATE, ANALOG };
	enum gpio_type { PUSH_PULL, OPEN_DRAIN };
	enum gpio_pupd { NONE, PULL_UP, PULL_DOWN };

	GPIO();

	void *operator new(std::size_t);
	void *operator new(std::size_t, enum gpio_selection n);

	void SetMode(uint8_t pin_num, enum gpio_mode mode);
	void SetType(uint8_t pin_num, enum gpio_type type);
	void SetResistor(uint8_t pin_num, enum gpio_pupd pupd_type);
	void EnableOutput(uint8_t pin_num);
	void DisableOutput(uint8_t pin_num);
};

static_assert(sizeof(GPIO) == 10 * sizeof(reg32_t), "GPIO contains padding bytes.");
static_assert(std::is_standard_layout<GPIO>::value, "GPIO isn't standard layout.");
