/**
 * @file register.hpp
 * @author Dylan Weber
 * @brief Register helper header file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include <cstdint>

#pragma once
#pragma pack(push, 1)

/// @brief 32-bit register
using reg32_t = volatile uint32_t;
/// @brief 16-bit register
using reg16_t = volatile uint16_t;
/// @brief 8-bit register
using reg8_t = volatile uint8_t;

/**
 * @brief Type for referencing peripheral registers using
 * individual bitfield structures or whole words.
 * 
 * @tparam T Bitfield structure
 */
template <typename T> union reg32 {
    /// @brief 32-bit integer register access
    reg32_t reg;
    /// @brief Bitfield struct register access
    volatile T bits;

    /**
     * @brief Assignment operator for register
     * 
     * @param other Other register to copy value
     * @return reg32<T>& Resultant register
     */
    reg32<T> &operator=(const reg32<T> &other) {
        this->reg = other.reg;
        return *this;
    }

    static_assert(sizeof(T) == 4);
};

#pragma pack(pop)