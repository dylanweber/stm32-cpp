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
#include "SysTick.hpp"
#include "SCB.hpp"

#pragma once

// GPIO gpioa __attribute__((section(".gpioa_reg")));
// GPIO gpiob __attribute__((section(".gpiob_reg")));
// GPIO gpioc __attribute__((section(".gpioc_reg")));

extern GPIO *g_GPIOA;
extern GPIO *g_GPIOB;
extern GPIO *g_GPIOC;
extern RCC *g_RCC;
extern FLASH *g_FLASH;
extern PWR *g_PWR;
extern SysTick *g_SysTick;
extern SCB *g_SCB;