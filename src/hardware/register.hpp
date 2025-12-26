#include <cstdint>

#pragma once
#pragma pack(1)

using reg32_t = volatile uint32_t;
using reg16_t = volatile uint16_t;
using reg8_t = volatile uint8_t;

template <typename T> union reg32 {
    reg32_t reg;
    volatile T bits;

    reg32<T> &operator=(const reg32<T> &other) {
        this->reg = other.reg;
        return *this;
    }

    static_assert(sizeof(T) == 4);
};