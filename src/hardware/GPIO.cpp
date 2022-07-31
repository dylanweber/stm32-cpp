#include "GPIO.hpp"

#include "RCC.hpp"

GPIO::GPIO() {
	RCC &rcc = *new RCC();

	enum gpio_selection selection =
		static_cast<enum gpio_selection>((reinterpret_cast<int>(this) & 0xFFFF) / 0x400);
	rcc.EnableGPIO(selection);
}

void *GPIO::operator new(std::size_t) {
	return reinterpret_cast<void *>(0x40020000);
}

void *GPIO::operator new(std::size_t, enum gpio_selection n) {
	auto address = 0x40020000 + n * 0x400;
	return reinterpret_cast<void *>(address);
}

void GPIO::SetMode(enum gpio_pin pin_num, GPIO::Mode mode) {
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

void GPIO::SetType(enum gpio_pin pin_num, GPIO::Type type) {
	uint32_t set_otyper = this->OTYPER.reg;
	set_otyper &= ~(1 << pin_num);
	set_otyper |= ((type == GPIO::Type::OPEN_DRAIN) << pin_num);
	this->OTYPER.reg = set_otyper;
}

void GPIO::SetResistor(enum gpio_pin pin_num, GPIO::PUPD pupd_type) {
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

void GPIO::EnableOutput(enum gpio_pin pin_num) {
	this->BSRR.split.BS = (1 << pin_num);
}

void GPIO::DisableOutput(enum gpio_pin pin_num) {
	this->BSRR.split.BR = (1 << pin_num);
}

bool GPIO::GetOutput(enum gpio_pin pin_num) {
	return (this->ODR.reg & (1 << pin_num)) != 0;
}