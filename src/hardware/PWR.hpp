/**
 * @file PWR.hpp
 * @author Dylan Weber
 * @brief PWR peripheral header file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include <cstdint>
#include <type_traits>

#pragma once
#pragma pack(push, 1)

using reg32_t = volatile uint32_t;

/**
 * @brief Power registers class
 *
 */
class PWR {
  private:
	union {
		reg32_t reg;
		struct {
			reg32_t LPDS : 1;
			reg32_t PDDS : 1;
			reg32_t CWUF : 1;
			reg32_t CSBF : 1;
			reg32_t PVDE : 1;
			reg32_t PLS : 3;
			reg32_t DBP : 1;
			reg32_t FPDS : 1;
			reg32_t LPLVDS : 1;
			reg32_t MRLVDS : 1;
			reg32_t : 1;
			reg32_t ADCDC1 : 1;
			reg32_t VOS : 2;
			reg32_t : 16;
		} bits;
	} CR;
	union {
		reg32_t reg;
		struct {
			reg32_t WUF : 1;
			reg32_t SBF : 1;
			reg32_t PVDO : 1;
			reg32_t BRR : 1;
			reg32_t : 4;
			reg32_t EWUP : 1;
			reg32_t BRE : 1;
			reg32_t : 4;
			reg32_t VOSRDY : 1;
			reg32_t : 17;
		} bits;
	} CSR;

  public:
	/**
	 * @brief Power scale divisor enum
	 * 
	 */
	enum class Scale { DIV3, DIV2 };

	PWR();

	/**
	 * @brief Set the voltage regulator scale
	 *
	 * @param value Scale value
	 */
	inline void SetRegulatorScale(Scale value) {
		this->CR.bits.VOS = (value == PWR::Scale::DIV2) ? 0b10 : 0b01;
	}
};

#pragma pack(pop)

static_assert(sizeof(PWR) == 2 * sizeof(reg32_t), "PWR contains padding bytes.");
static_assert(std::is_standard_layout<PWR>::value, "PWR isn't standard layout.");
