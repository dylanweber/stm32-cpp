#include "GPIO.hpp"

GPIO::GPIO() {
	this->SetMode(13, GPIO::OUTPUT);
	this->SetType(13, GPIO::PUSH_PULL);
	this->SetResistor(13, GPIO::PULL_UP);
}

void *GPIO::operator new(std::size_t) {
	return reinterpret_cast<void *>(0x40020000);
}

void *GPIO::operator new(std::size_t, enum gpio_selection n) {
	auto address = 0x40020000 + n * 0x400;
	return reinterpret_cast<void *>(address);
}

void GPIO::SetMode(uint8_t pin_num, enum gpio_mode mode) {
	this->MODER &= ~(0b11 << (2 * pin_num));
	switch (mode) {
		case OUTPUT:
			this->MODER |= (0b01 << (2 * pin_num));
			break;
		case ALTERNATE:
			this->MODER |= (0b10 << (2 * pin_num));
			break;
		case ANALOG:
			this->MODER |= (0b11 << (2 * pin_num));
			break;
		default:
			// Do nothing
			break;
	}
}

void GPIO::SetType(uint8_t pin_num, enum gpio_type type) {
	this->OTYPER &= ~(1 << pin_num);
	this->OTYPER |= ((type == OPEN_DRAIN) << pin_num);
}

void GPIO::SetResistor(uint8_t pin_num, enum gpio_pupd pupd_type) {
	this->PUPDR &= ~(0b11 << (2 * pin_num));
	switch (pupd_type) {
		case PULL_UP:
			this->PUPDR |= (0b10 << (2 * pin_num));
			break;
		case PULL_DOWN:
			this->PUPDR |= (0b01 << (2 * pin_num));
			break;
		default:
			// Do nothing
			break;
	}
}

void GPIO::EnableOutput(uint8_t pin_num) {
	this->BSRR = (1 << pin_num);
}

void GPIO::DisableOutput(uint8_t pin_num) {
	this->BSRR = (1 << (pin_num + 16));
}