/**
 * @file SCB.hpp
 * @author Dylan Weber
 * @brief SCB peripheral header file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "register.hpp"

#include <cstddef>
#include <type_traits>

#pragma once
#pragma pack(push, 1)

/**
 * @brief System Control Block abstraction class
 * 
 */
class SCB {
  private:
	reg32_t ACTLR;
	reg32_t reserved[(0xE000ED00 - 0xE000E00C) / 4];
	reg32_t CPUID;
	reg32_t ICSR;
	reg32_t VTOR;
	reg32_t AIRCR;
	reg32_t SCR;
	reg32_t CCR;
	reg32_t SHPR[3];
	reg32_t SHCRS;
	reg32_t CFSR;
	reg32_t HFSR;
	reg32_t reserved2;
	reg32_t MMAR;
	reg32_t BFAR;
	reg32_t AFSR;

  public:
	SCB();
	void SetVTOR(void (*vectors[])(void));

	// static_assert(0xE000E008 + offsetof(SCB, ACTLR) == 0xE000E008, "ACTLR has incorrect offset.");
	// static_assert(0xE000E008 + offsetof(SCB, CPUID) == 0xE000ED00, "CPUID has incorrect offset.");
	// static_assert(0xE000E008 + offsetof(SCB, VTOR) == 0xE000ED08, "VTOR has incorrect offset.");
};

#pragma pack(pop)

static_assert(sizeof(SCB) == (846 * sizeof(reg32_t)), "SCB contains padding bytes.");
static_assert(std::is_standard_layout<SCB>::value, "SCB isn't standard layout.");