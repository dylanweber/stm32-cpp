#include "hardware.hpp"

GPIO *g_GPIOA = reinterpret_cast<GPIO *>(0x40020000);
GPIO *g_GPIOB = reinterpret_cast<GPIO *>(0x40020400);
GPIO *g_GPIOC = reinterpret_cast<GPIO *>(0x40020800);
RCC *g_RCC = reinterpret_cast<RCC *>(0x40023800);
FLASH *g_FLASH = reinterpret_cast<FLASH *>(0x40023C00);
PWR *g_PWR = reinterpret_cast<PWR *>(0x40007000);
SysTick *g_SysTick = reinterpret_cast<SysTick *>(0xE000E010);
SCB *g_SCB = reinterpret_cast<SCB *>(0xE000E008);