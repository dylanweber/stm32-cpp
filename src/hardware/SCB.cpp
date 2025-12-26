#include "SCB.hpp"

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
