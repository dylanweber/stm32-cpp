#include <cstdint>
#include <type_traits>

#pragma once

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
			reg32_t : 16;
			reg32_t VOS : 2;
			reg32_t ADCDC1 : 1;
			reg32_t : 1;
			reg32_t MRLVDS : 1;
			reg32_t LPLVDS : 1;
			reg32_t FPDS : 1;
			reg32_t DBP : 1;
			reg32_t PLS : 3;
			reg32_t PVDE : 1;
			reg32_t CSBF : 1;
			reg32_t CWUF : 1;
			reg32_t PDDS : 1;
			reg32_t LPDS : 1;
		} bits;
	} CR;
	union {
        reg32_t reg;
        struct {
            reg32_t : 17;
            reg32_t VOSRDY : 1;
            reg32_t : 4;
            reg32_t BRE : 1;
            reg32_t EWUP : 1;
            reg32_t : 4;
            reg32_t BRR : 1;
            reg32_t PVDO : 1;
            reg32_t SBF : 1;
            reg32_t WUF : 1;
        } bits;
    } CSR;

  public:
	enum class Scale { DIV3, DIV2 };
	PWR();

	void *operator new(std::size_t);

	/**
	 * @brief Set the voltage regulator scale
	 *  
	 * @param value Scale value
	 */
	inline void SetRegulatorScale(Scale value) {
		this->CR.bits.VOS = (value == PWR::Scale::DIV2) ? 0b10 : 0b01;
		// while (this->CSR.bits.VOSRDY == 0) {
		// 	// Do nothing
		// }
	}
};

static_assert(sizeof(PWR) == 2 * sizeof(reg32_t), "PWR contains padding bytes.");
static_assert(std::is_standard_layout<PWR>::value, "PWR isn't standard layout.");
