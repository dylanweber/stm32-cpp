#include "PWR.hpp"

PWR::PWR() {
	// Do nothing
}

/**
 * @brief Returns memory pointing to PWR
 * 
 * @return void* PWR memory pointer
 */
void *PWR::operator new(std::size_t) {
	return reinterpret_cast<void *>(0x40007000);
}