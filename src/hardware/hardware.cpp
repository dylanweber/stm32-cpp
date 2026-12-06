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

/**
 * @brief GPIO A peripheral
 * 
 */
GPIO *const g_GPIOA = reinterpret_cast<GPIO *>(0x40020000);
/**
 * @brief GPIO B peripheral
 * 
 */
GPIO *const g_GPIOB = reinterpret_cast<GPIO *>(0x40020400);
/**
 * @brief GPIO C peripheral
 * 
 */
GPIO *const g_GPIOC = reinterpret_cast<GPIO *>(0x40020800);
/**
 * @brief Reset and clock control peripheral
 * 
 */
RCC *const g_RCC = reinterpret_cast<RCC *>(0x40023800);
/**
 * @brief Flash peripheral
 * 
 */
FLASH *const g_FLASH = reinterpret_cast<FLASH *>(0x40023C00);
/**
 * @brief Power peripheral
 * 
 */
PWR *const g_PWR = reinterpret_cast<PWR *>(0x40007000);
/**
 * @brief SysTick peripheral
 * 
 */
SysTick *const g_SysTick = reinterpret_cast<SysTick *>(0xE000E010);
/**
 * @brief System control block peripheral
 * 
 */
SCB *const g_SCB = reinterpret_cast<SCB *>(0xE000E008);