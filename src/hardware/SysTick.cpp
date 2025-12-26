#include "SysTick.hpp"

SysTick::SysTick() {
    // Do nothing
}

void SysTick::Configure(const int sys_clock, const int freq) {
    // Set count value
    const std::uint32_t count_value = sys_clock / freq;
    this->RVR.bits.RELOAD = count_value & 0xFFFFFF;

    // Enable timer and interrupt
    this->CSR.bits.CLKSOURCE = true;
    this->CSR.bits.ENABLE = true;
    this->CSR.bits.TICKINT = true;
}
