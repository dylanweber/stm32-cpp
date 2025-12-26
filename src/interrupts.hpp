/**
 * @file interrupts.hpp
 * @author Dylan Weber
 * @brief Interrupt table header file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "hardware/startup.hpp"
#include "hardware/hardware.hpp"

#include <cstdint>

#pragma once
#pragma pack(1)

/**
 * @brief Class for formatting an interrupt vector table
 * 
 */
class alignas(128) InterruptVectorTable {
  private:
	std::array<void (*)(void), 101> vectors;

  public:
    /// @brief Type of interrupts
    enum class Type {
        RESET = 1,
        NMI = 2,
        HARD_FAULT = 3,
        MEM_MANAGE = 4,
        BUS_FAULT = 5,
        USAGE_FAULT = 6,
        SYS_SERVICE = 11,
        DEBUG_MONITOR = 12,
        PEND_SYS_SERVICE = 14,
        SYS_TICK = 15 // TODO : add remaining interrupts
    };

	InterruptVectorTable();

    void SetInterrupt(Type type, void (*func)(void));
    void Apply();
};

// static_assert(sizeof(InterruptVectorTable) == (101 * sizeof(void (*)(void))),
// 			  "InterruptVectorTable contains padding bytes.");
static_assert(std::is_standard_layout<InterruptVectorTable>::value, "InterruptVectorTable isn't standard layout.");