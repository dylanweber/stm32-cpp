#include <cstdint>

using reg32_t = volatile std::uint32_t;

template <typename T> union reg32 {
    reg32_t reg;
    volatile T bits;

    reg32<T> &operator=(const reg32<T> &other) {
        this->reg = other.reg;
        return *this;
    }

    static_assert(sizeof(T) == 4);
};