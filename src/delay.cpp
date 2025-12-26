#include "delay.hpp"

DelayHelper::DelayHelper(std::atomic<std::uint32_t> &counter) : m_counter(counter) {
}

void DelayHelper::DelayMilliseconds(std::uint32_t delay) {
    auto current_time = this->m_counter.load();
    while (this->m_counter < current_time + delay) {
        // Do nothing
    }
}
