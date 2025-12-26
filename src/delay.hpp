#include <cstdint>
#include <atomic>

#pragma once
#pragma pack(1)

class DelayHelper {
  private:
    std::atomic<std::uint32_t> &m_counter;

  public:
    DelayHelper(std::atomic<std::uint32_t> &counter);

    void DelayMilliseconds(std::uint32_t delay);
};