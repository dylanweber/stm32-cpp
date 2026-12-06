/**
 * @file FLASH.hpp
 * @author Dylan Weber
 * @brief FLASH peripheral header file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "RCC.hpp"
#include "register.hpp"

#include <cstdint>
#include <type_traits>

#pragma once
#pragma pack(push, 1)

/** @brief Target system voltage used for
 flash latency calculation */
#define TARGET_SYSTEM_VOLTAGE 3.3f

/**
 * @brief Flash registers class
 *
 */
class FLASH {
  private:
	union {
		reg32_t reg;
		struct {
			reg32_t LATENCY : 4;
			reg32_t : 4;
			reg32_t PRFTEN : 1;
			reg32_t ICEN : 1;
			reg32_t DCEN : 1;
			reg32_t ICRST : 1;
			reg32_t DCRST : 1;
			reg32_t : 19;
		} bits;
	} ACR ;
	reg32_t KEYR;
	reg32_t OPTKEYR;
	reg32_t SR;
	reg32_t CR;
	reg32_t OPTCR;

  public:
	FLASH();

	/**
	 * @brief Determines flash latency value by MCU voltage and operating frequency
	 * 
	 * @param operating_voltage Operating voltage
	 * @param frequency MCU frequency
	 * @return constexpr uint8_t Calculated flash latency value
	 */
	static constexpr uint8_t CalculateFlashLatency(float operating_voltage, int frequency) {
		int multiple = 0;

		// Determine wait state divisor
		if (operating_voltage < 3.6) {
			multiple = 30;
		}

		if (operating_voltage < 2.7) {
			multiple = 24;
		}

		if (operating_voltage < 2.4) {
			multiple = 18;
		}

		if (operating_voltage < 2.1) {
			multiple = 16;
		}

		return static_cast<uint8_t>(frequency / (multiple * 1000000));
	}

	/**
	 * @brief Enables flash prefetching cache
	 * 
	 */
	inline void EnablePrefetchCache() {
		this->ACR.bits.DCEN = 1;
		this->ACR.bits.ICEN = 1;
		this->ACR.bits.PRFTEN = 1;

		constexpr int sys_clock = RCC::GetSystemClock(RCC::HSE_CRYSTAL_FREQ_HZ);
		constexpr uint8_t latency = FLASH::CalculateFlashLatency(TARGET_SYSTEM_VOLTAGE, sys_clock);
		this->ACR.bits.LATENCY = latency;
	}
};

#pragma pack(pop)

static_assert(sizeof(FLASH) == 6 * sizeof(reg32_t), "FLASH contains padding bytes.");
static_assert(std::is_standard_layout<FLASH>::value, "FLASH isn't standard layout.");
