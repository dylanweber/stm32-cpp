/**
 * @file interrupts.cpp
 * @author Dylan Weber
 * @brief Interrupt table source file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "interrupts.hpp"

/**
 * @brief Construct a new Interrupt Vector Table object
 * 
 */
InterruptVectorTable::InterruptVectorTable() : vectors{::vectors} {
}

/**
 * @brief Sets an interrupt function pointer
 * 
 * @param type Which interrupt to set
 * @param func Function pointer to interrupt routine
 */
void InterruptVectorTable::SetInterrupt(Type type, void (*func)(void)) {
    this->vectors[static_cast<size_t>(type)] = func;
}

/**
 * @brief Set this interrupt table as current core's vector table
 * 
 */
void InterruptVectorTable::Apply() {
    g_SCB->SetVTOR(this->vectors.data());
}
