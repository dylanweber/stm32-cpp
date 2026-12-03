/**
 * @file hardware.hpp
 * @author Dylan Weber
 * @brief Peripheral hardware header file
 * @version 0.1
 * @date 2025-12-26
 *
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 *
 */
#include "FLASH.hpp"
#include "GPIO.hpp"
#include "PWR.hpp"
#include "RCC.hpp"
#include "SCB.hpp"
#include "SysTick.hpp"

#pragma once

extern GPIO *const g_GPIOA;
extern GPIO *const g_GPIOB;
extern GPIO *const g_GPIOC;
extern RCC *const g_RCC;
extern FLASH *const g_FLASH;
extern PWR *const g_PWR;
extern SysTick *const g_SysTick;
extern SCB *const g_SCB;