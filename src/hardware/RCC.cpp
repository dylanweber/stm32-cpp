#include "RCC.hpp"

#include "FLASH.hpp"
#include "GPIO.hpp"
#include "PWR.hpp"

RCC::RCC() {
	// Do nothing
}

/**
 * @brief Returns memory pointing to RCC
 *
 * @return void* RCC memory pointer
 */
void *RCC::operator new(std::size_t) {
	return reinterpret_cast<void *>(0x40023800);
}

/**
 * @brief Sets the system clock to the specified TARGET_SYSTEM_CLOCK through
 * the external oscillator.
 *
 */
void RCC::EnableExternalSystemClock() {
	size_t timeout = 0;

	// Enable flash prefetch & caches
	FLASH &flash = *new FLASH();
	flash.EnablePrefetchCache();

	// Configure voltage regulator scaling
	PWR &power = *new PWR();
	power.SetRegulatorScale(PWR::Scale::DIV2);

	// Enable HSE
	this->CR.bits.HSEON = 1;
	while (this->CR.bits.HSERDY != 0b1 || timeout < this->HSE_TIMEOUT) {
		timeout++;
	}

	// Enable power controller
	this->APB1ENR.bits.PWREN = 1;

	// Calculate actual system clock
	constexpr auto pll_clocks =
		RCC::CalculatePLLClocks(RCC::HSE_CRYSTAL_FREQ_HZ, RCC::TARGET_SYSTEM_CLOCK);
	constexpr auto sys_clock = RCC::CalculateSysClock(RCC::HSE_CRYSTAL_FREQ_HZ, pll_clocks.pll_m,
													  pll_clocks.pll_n, pll_clocks.pll_p);

	// Set APB scalers
	constexpr auto lsapb2_prescaler = RCC::CalculateLSAPB2Prescaler(sys_clock);
	this->CFGR.bits.HPRE = 0b000;
	this->CFGR.bits.PPRE1 = lsapb2_prescaler;
	this->CFGR.bits.PPRE2 = 0b000;

	// Enable system config click
	this->APB2ENR.bits.SYSCFGEN = 1;

	// Disable PLL
	this->CR.bits.PLLON = 0;
	while (this->CR.bits.PLLRDY != 0) {
		// Do nothing
	}

	// Set PLL scalers
	this->PLLCFGR.bits.PLLM = pll_clocks.pll_m;
	this->PLLCFGR.bits.PLLN = pll_clocks.pll_n;
	this->PLLCFGR.bits.PLLP = pll_clocks.pll_p;
	this->PLLCFGR.bits.PLLQ = 4;

	// Set PLL source
	this->PLLCFGR.bits.PLLSRC = 1;

	// Enable PLL
	this->CR.bits.PLLON = 1;
	while (this->CR.bits.PLLRDY == 0) {
		// Do nothing
	}

	// Set clock source
	this->CFGR.bits.SW = 0b10;
	while (this->CFGR.bits.SWS != 0b10) {
		// Do nothing
	}
}