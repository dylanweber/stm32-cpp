/**
 * @file delay.hpp
 * @author Dylan Weber
 * @brief Delay helper header file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include <cstdint>
#include <atomic>

#pragma once
#pragma pack(push, 1)

/**
 * @brief Delay loop helper object
 * 
 */
class DelayHelper {
  private:
    std::atomic<std::uint32_t> &m_counter;

  public:
    DelayHelper(std::atomic<std::uint32_t> &counter);

    void DelayMilliseconds(std::uint32_t delay);
};

#pragma pack(pop)