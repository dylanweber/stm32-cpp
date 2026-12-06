/**
 * @file GPIO.cpp
 * @author Dylan Weber
 * @brief GPIO peripheral source file
 * @version 0.1
 * @date 2025-12-26
 *
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 *
 */
#include "GPIO.hpp"

#include "RCC.hpp"

GPIO::GPIO() {
	// Do nothing
}

/**
 * @brief Sets pin mode for GPIO pin
 *
 * @param pin_num Pin number enum
 * @param mode Pin mode enum
 */
void GPIO::SetMode(GPIO::Pin pin_num, GPIO::Mode mode) {
	uint32_t set_moder = this->MODER.reg;
	set_moder &= ~(0b11 << (2 * pin_num));
	switch (mode) {
		case GPIO::Mode::OUTPUT:
			set_moder |= (0b01 << (2 * pin_num));
			break;
		case GPIO::Mode::ALTERNATE:
			set_moder |= (0b10 << (2 * pin_num));
			break;
		case GPIO::Mode::ANALOG:
			set_moder |= (0b11 << (2 * pin_num));
			break;
		default:
			// Do nothing
			break;
	}
	this->MODER.reg = set_moder;
}

/**
 * @brief Gets pin mode for GPIO pin
 * 
 * @param pin_num Pin number enum
 * @return GPIO::Mode Pin mode enum
 */
GPIO::Mode GPIO::GetMode(GPIO::Pin pin_num) {
	return GPIO::Mode();
}

/**
 * @brief Sets output type of GPIO pin between push/pull and
 * open drain.
 *
 * @param pin_num Pin number enum
 * @param type Pin type enum
 */
void GPIO::SetType(GPIO::Pin pin_num, GPIO::Type type) {
	uint32_t set_otyper = this->OTYPER.reg;
	set_otyper &= ~(1 << pin_num);
	set_otyper |= ((type == GPIO::Type::OPEN_DRAIN) << pin_num);
	this->OTYPER.reg = set_otyper;
}

/**
 * @brief Sets pull up or pull down state of GPIO pin
 *
 * @param pin_num Pin number enum
 * @param pupd_type Pin pull-up/pull-down type enum
 */
void GPIO::SetResistor(GPIO::Pin pin_num, GPIO::PUPD pupd_type) {
	uint32_t set_pupdr = this->PUPDR.reg;
	set_pupdr &= ~(0b11 << (2 * pin_num));
	switch (pupd_type) {
		case GPIO::PUPD::PULL_UP:
			set_pupdr |= (0b01 << (2 * pin_num));
			break;
		case GPIO::PUPD::PULL_DOWN:
			set_pupdr |= (0b10 << (2 * pin_num));
			break;
		default:
			// Do nothing
			break;
	}
	this->PUPDR.reg = set_pupdr;
}

/**
 * @brief Atomically enables pin output
 *
 * @param pin_num Pin number enum
 */
void GPIO::EnableOutput(GPIO::Pin pin_num) {
	this->BSRR.split.BS = (1 << pin_num);
}

/**
 * @brief Atomically disables pin output
 *
 * @param pin_num Pin number enum
 */
void GPIO::DisableOutput(GPIO::Pin pin_num) {
	this->BSRR.split.BR = (1 << pin_num);
}

/**
 * @brief Gets output state of GPIO pin
 *
 * @param pin_num Pin number enum
 * @return true Pin output is enabled
 * @return false Pin output is disabled
 */
bool GPIO::GetOutput(GPIO::Pin pin_num) {
	return (this->ODR.reg & (1 << pin_num)) != 0;
}