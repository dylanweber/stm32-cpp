/**
 * @file SCB.cpp
 * @author Dylan Weber
 * @brief SCB peripheral header file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "SCB.hpp"

/**
 * @brief Construct a new SCB object
 * 
 */
SCB::SCB() {
    // Do nothing
}

/**
 * @brief Reassigns the vector interrupt table address
 * 
 * @param vectors New address of vector table
 */
void SCB::SetVTOR(void (*vectors[])(void)) {
    this->VTOR = reinterpret_cast<std::uintptr_t>(vectors);
}
