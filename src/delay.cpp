/**
 * @file delay.cpp
 * @author Dylan Weber
 * @brief Delay helper source file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "delay.hpp"

/**
 * @brief Construct a new Delay Helper object
 * 
 * @param counter Reference to the SysTick counter variable
 */
DelayHelper::DelayHelper(std::atomic<std::uint32_t> &counter) : m_counter(counter) {
}

/**
 * @brief Delays until a specified milliseconds has passed
 * 
 * @param delay Delay duration
 */
void DelayHelper::DelayMilliseconds(std::uint32_t delay) {
    auto current_time = this->m_counter.load();
    while (this->m_counter < current_time + delay) {
        // Do nothing
    }
}
