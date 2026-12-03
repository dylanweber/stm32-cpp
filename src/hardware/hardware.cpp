/**
 * @file hardware.cpp
 * @author Dylan Weber
 * @brief Peripheral hardware source file
 * @version 0.1
 * @date 2025-12-26
 *
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 *
 * @details Declares the individual memory addresses where the
 * peripherals lie in memory and assigns them to a global class
 * pointer
 *
 */
#include "hardware.hpp"

GPIO *const g_GPIOA = reinterpret_cast<GPIO *>(0x40020000);
GPIO *const g_GPIOB = reinterpret_cast<GPIO *>(0x40020400);
GPIO *const g_GPIOC = reinterpret_cast<GPIO *>(0x40020800);
RCC *const g_RCC = reinterpret_cast<RCC *>(0x40023800);
FLASH *const g_FLASH = reinterpret_cast<FLASH *>(0x40023C00);
PWR *const g_PWR = reinterpret_cast<PWR *>(0x40007000);
SysTick *const g_SysTick = reinterpret_cast<SysTick *>(0xE000E010);
SCB *const g_SCB = reinterpret_cast<SCB *>(0xE000E008);