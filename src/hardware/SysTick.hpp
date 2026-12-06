/**
 * @file SysTick.hpp
 * @author Dylan Weber
 * @brief SysTick header file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "register.hpp"

#include <type_traits>

#pragma once
#pragma pack(push, 1)

/**
 * @brief SysTick abstraction class
 * 
 */
class SysTick {
  private:
	struct csr_t {
		reg32_t ENABLE : 1;
		reg32_t TICKINT : 1;
		reg32_t CLKSOURCE : 1;
		reg32_t : 13;
		reg32_t COUNTFLAG : 1;
		reg32_t : 15;
	};
	struct rvr_t {
		reg32_t RELOAD : 24;
		reg32_t : 8;
	};
	struct cvr_t {
		reg32_t CURRENT : 24;
		reg32_t : 8;
	};
	struct calib_t {
		reg32_t TENMS : 24;
		reg32_t : 6;
		reg32_t SKEW : 1;
		reg32_t NOREF : 1;
	};

	reg32<csr_t> CSR;
	reg32<rvr_t> RVR;
	reg32<cvr_t> CVR;
	reg32<calib_t> CALIB;

  public:
	SysTick();
	void Configure(const int sys_clock, const int freq);
};

#pragma pack(pop)

static_assert(sizeof(SysTick) == 4 * sizeof(reg32_t), "SysTick contains padding bytes.");
static_assert(std::is_standard_layout<SysTick>::value, "SysTick isn't standard layout.");