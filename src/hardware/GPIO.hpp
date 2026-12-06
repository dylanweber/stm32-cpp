/**
 * @file GPIO.hpp
 * @author Dylan Weber
 * @brief GPIO peripheral header file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "register.hpp"

#include <cstddef>
#include <cstdint>
#include <type_traits>

#pragma once
#pragma pack(push, 1)

/**
 * @brief General purpose input/output registers class
 *
 */
class GPIO {
  private:
	union {
		reg32_t reg;
		struct {
			reg32_t MODER0 : 2;
			reg32_t MODER1 : 2;
			reg32_t MODER2 : 2;
			reg32_t MODER3 : 2;
			reg32_t MODER4 : 2;
			reg32_t MODER5 : 2;
			reg32_t MODER6 : 2;
			reg32_t MODER7 : 2;
			reg32_t MODER8 : 2;
			reg32_t MODER9 : 2;
			reg32_t MODER10 : 2;
			reg32_t MODER11 : 2;
			reg32_t MODER12 : 2;
			reg32_t MODER13 : 2;
			reg32_t MODER14 : 2;
			reg32_t MODER15 : 2;
		} bits;
	} MODER;
	union {
		reg32_t reg;
		struct {
			reg32_t OT0 : 1;
			reg32_t OT1 : 1;
			reg32_t OT2 : 1;
			reg32_t OT3 : 1;
			reg32_t OT4 : 1;
			reg32_t OT5 : 1;
			reg32_t OT6 : 1;
			reg32_t OT7 : 1;
			reg32_t OT8 : 1;
			reg32_t OT9 : 1;
			reg32_t OT10 : 1;
			reg32_t OT11 : 1;
			reg32_t OT12 : 1;
			reg32_t OT13 : 1;
			reg32_t OT14 : 1;
			reg32_t OT15 : 1;
			reg32_t : 16;
		} bits;
	} OTYPER;
	union {
		reg32_t reg;
		struct {
			reg32_t OSPEEDR0 : 2;
			reg32_t OSPEEDR1 : 2;
			reg32_t OSPEEDR2 : 2;
			reg32_t OSPEEDR3 : 2;
			reg32_t OSPEEDR4 : 2;
			reg32_t OSPEEDR5 : 2;
			reg32_t OSPEEDR6 : 2;
			reg32_t OSPEEDR7 : 2;
			reg32_t OSPEEDR8 : 2;
			reg32_t OSPEEDR9 : 2;
			reg32_t OSPEEDR10 : 2;
			reg32_t OSPEEDR11 : 2;
			reg32_t OSPEEDR12 : 2;
			reg32_t OSPEEDR13 : 2;
			reg32_t OSPEEDR14 : 2;
			reg32_t OSPEEDR15 : 2;
		} bits;
	} OSPEEDR;
	union {
		reg32_t reg;
		struct {
			reg32_t PUPDR0 : 2;
			reg32_t PUPDR1 : 2;
			reg32_t PUPDR2 : 2;
			reg32_t PUPDR3 : 2;
			reg32_t PUPDR4 : 2;
			reg32_t PUPDR5 : 2;
			reg32_t PUPDR6 : 2;
			reg32_t PUPDR7 : 2;
			reg32_t PUPDR8 : 2;
			reg32_t PUPDR9 : 2;
			reg32_t PUPDR10 : 2;
			reg32_t PUPDR11 : 2;
			reg32_t PUPDR12 : 2;
			reg32_t PUPDR13 : 2;
			reg32_t PUPDR14 : 2;
			reg32_t PUPDR15 : 2;
		} bits;
	} PUPDR;
	union {
		reg32_t reg;
		struct {
			reg32_t IDR0 : 1;
			reg32_t IDR1 : 1;
			reg32_t IDR2 : 1;
			reg32_t IDR3 : 1;
			reg32_t IDR4 : 1;
			reg32_t IDR5 : 1;
			reg32_t IDR6 : 1;
			reg32_t IDR7 : 1;
			reg32_t IDR8 : 1;
			reg32_t IDR9 : 1;
			reg32_t IDR10 : 1;
			reg32_t IDR11 : 1;
			reg32_t IDR12 : 1;
			reg32_t IDR13 : 1;
			reg32_t IDR14 : 1;
			reg32_t IDR15 : 1;
			reg32_t : 16;
		} bits;
	} IDR;
	union {
		reg32_t reg;
		struct {
			reg32_t ODR0 : 1;
			reg32_t ODR1 : 1;
			reg32_t ODR2 : 1;
			reg32_t ODR3 : 1;
			reg32_t ODR4 : 1;
			reg32_t ODR5 : 1;
			reg32_t ODR6 : 1;
			reg32_t ODR7 : 1;
			reg32_t ODR8 : 1;
			reg32_t ODR9 : 1;
			reg32_t ODR10 : 1;
			reg32_t ODR11 : 1;
			reg32_t ODR12 : 1;
			reg32_t ODR13 : 1;
			reg32_t ODR14 : 1;
			reg32_t ODR15 : 1;
			reg32_t : 16;
		} bits;
	} ODR;
	union {
		reg32_t reg;
		struct {
			reg32_t BS0 : 1;
			reg32_t BS1 : 1;
			reg32_t BS2 : 1;
			reg32_t BS3 : 1;
			reg32_t BS4 : 1;
			reg32_t BS5 : 1;
			reg32_t BS6 : 1;
			reg32_t BS7 : 1;
			reg32_t BS8 : 1;
			reg32_t BS9 : 1;
			reg32_t BS10 : 1;
			reg32_t BS11 : 1;
			reg32_t BS12 : 1;
			reg32_t BS13 : 1;
			reg32_t BS14 : 1;
			reg32_t BS15 : 1;
			reg32_t BR0 : 1;
			reg32_t BR1 : 1;
			reg32_t BR2 : 1;
			reg32_t BR3 : 1;
			reg32_t BR4 : 1;
			reg32_t BR5 : 1;
			reg32_t BR6 : 1;
			reg32_t BR7 : 1;
			reg32_t BR8 : 1;
			reg32_t BR9 : 1;
			reg32_t BR10 : 1;
			reg32_t BR11 : 1;
			reg32_t BR12 : 1;
			reg32_t BR13 : 1;
			reg32_t BR14 : 1;
			reg32_t BR15 : 1;
		} bits;
		struct {
			reg16_t BS;
			reg16_t BR;
		} split;
	} BSRR;
	union {
		reg32_t reg;
		struct {
			reg32_t LCK0 : 1;
			reg32_t LCK1 : 1;
			reg32_t LCK2 : 1;
			reg32_t LCK3 : 1;
			reg32_t LCK4 : 1;
			reg32_t LCK5 : 1;
			reg32_t LCK6 : 1;
			reg32_t LCK7 : 1;
			reg32_t LCK8 : 1;
			reg32_t LCK9 : 1;
			reg32_t LCK10 : 1;
			reg32_t LCK11 : 1;
			reg32_t LCK12 : 1;
			reg32_t LCK13 : 1;
			reg32_t LCK14 : 1;
			reg32_t LCK15 : 1;
			reg32_t LCKK : 1;
			reg32_t : 15;
		} bits;
	} LCKR;
	union {
		reg32_t reg;
		struct {
			reg32_t AFRL0 : 4;
			reg32_t AFRL1 : 4;
			reg32_t AFRL2 : 4;
			reg32_t AFRL3 : 4;
			reg32_t AFRL4 : 4;
			reg32_t AFRL5 : 4;
			reg32_t AFRL6 : 4;
			reg32_t AFRL7 : 4;
		} bits;
	} AFRL;
	union {
		reg32_t reg;
		struct {
			reg32_t AFRH8 : 4;
			reg32_t AFRH9 : 4;
			reg32_t AFRH10 : 4;
			reg32_t AFRH11 : 4;
			reg32_t AFRH12 : 4;
			reg32_t AFRH13 : 4;
			reg32_t AFRH14 : 4;
			reg32_t AFRH15 : 4;
		} bits;
	} AFRH;

  public:
	/// @brief GPIO peripheral selection
	enum Selection { GPIOA = 0, GPIOB = 1, GPIOC = 2, GPIOD = 3, GPIOE = 4, GPIOH = 7 };
	/// @brief GPIO pin selection
	enum Pin {
		PIN0,
		PIN1,
		PIN2,
		PIN3,
		PIN4,
		PIN5,
		PIN6,
		PIN7,
		PIN8,
		PIN9,
		PIN10,
		PIN11,
		PIN12,
		PIN13,
		PIN14,
		PIN15
	};
	/// @brief GPIO mode selection
	enum class Mode { INPUT, OUTPUT, ALTERNATE, ANALOG };
	/// @brief GPIO pin output type
	enum class Type { PUSH_PULL, OPEN_DRAIN };
	/// @brief GPIO push-pull output type
	enum class PUPD { NONE, PULL_UP, PULL_DOWN };

	GPIO();

	void SetMode(GPIO::Pin pin_num, GPIO::Mode mode);
	GPIO::Mode GetMode(GPIO::Pin pin_num);
	void SetType(GPIO::Pin pin_num, GPIO::Type type);
	void SetResistor(GPIO::Pin pin_num, GPIO::PUPD pupd_type);
	void EnableOutput(GPIO::Pin pin_num);
	void DisableOutput(GPIO::Pin pin_num);
	bool GetOutput(GPIO::Pin pin_num);

	/**
	 * @brief Calculates GPIO peripheral enum based on object memory address
	 *
	 * @return enum gpio_selection GPIO peripheral
	 */
	enum Selection GetGPIO() {
		return static_cast<GPIO::Selection>((reinterpret_cast<int>(this) & 0xFFFF) / 0x400);
	}
};

#pragma pack(pop)

static_assert(sizeof(GPIO) == 10 * sizeof(reg32_t), "GPIO contains padding bytes.");
static_assert(std::is_standard_layout<GPIO>::value, "GPIO isn't standard layout.");
