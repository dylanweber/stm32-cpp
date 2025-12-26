/**
 * @file SysTick.cpp
 * @author Dylan Weber
 * @brief SysTick source file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "SysTick.hpp"

/**
 * @brief Construct a new SysTick object
 * 
 */
SysTick::SysTick() {
    // Do nothing
}

/**
 * @brief Configures the SysTick timer
 * 
 * @param sys_clock Current core clock
 * @param freq Desired interrupt frequency
 */
void SysTick::Configure(const int sys_clock, const int freq) {
    // Set count value
    const std::uint32_t count_value = sys_clock / freq;
    this->RVR.bits.RELOAD = count_value & 0xFFFFFF;

    // Enable timer and interrupt
    this->CSR.bits.CLKSOURCE = true;
    this->CSR.bits.ENABLE = true;
    this->CSR.bits.TICKINT = true;
}
