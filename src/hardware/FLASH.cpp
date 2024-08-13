#include "FLASH.hpp"

FLASH::FLASH() {
	// Do nothing
}

void *FLASH::operator new(std::size_t) {
	return reinterpret_cast<void *>(0x40023C00);
}