/**
 * @file RCC.cpp
 * @author Dylan Weber
 * @brief RCC peripheral source file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "RCC.hpp"

#include "FLASH.hpp"
#include "GPIO.hpp"
#include "PWR.hpp"
#include "hardware.hpp"

RCC::RCC() {
	// Do nothing
}

/**
 * @brief Sets the system clock to the specified TARGET_SYSTEM_CLOCK through
 * the external oscillator.
 *
 */
int RCC::EnableExternalSystemClock() {
	// Enable HSE
	this->CR.bits.HSEON = 1;
	while (this->CR.bits.HSERDY != 0b1) {
		// Do nothing
	}

	// Enable power controller
	this->APB1ENR.bits.PWREN = 1;

	// Configure voltage regulator scaling
	g_PWR->SetRegulatorScale(PWR::Scale::DIV2);

	// Enable flash prefetch & caches
	g_FLASH->EnablePrefetchCache();

	// Calculate actual system clock
	constexpr auto pll_clocks =
		RCC::CalculatePLLClocks(RCC::HSE_CRYSTAL_FREQ_HZ, RCC::TARGET_SYSTEM_CLOCK);
	constexpr auto sys_clock = RCC::CalculateSysClock(RCC::HSE_CRYSTAL_FREQ_HZ, pll_clocks.pll_m,
													  pll_clocks.pll_n, pll_clocks.pll_p);

	// Set APB scalers
	constexpr auto lsapb1_prescaler = RCC::CalculateLSAPB1Prescaler(sys_clock);
	this->CFGR.bits.HPRE = 0b000;
	this->CFGR.bits.PPRE1 = lsapb1_prescaler;
	this->CFGR.bits.PPRE2 = 0b000;

	// Enable system config click
	this->APB2ENR.bits.SYSCFGEN = 1;

	// Disable PLL
	this->CR.bits.PLLON = 0;
	while (this->CR.bits.PLLRDY != 0) {
		// Do nothing
	}

	// Set PLL scalers and PLL source
	this->PLLCFGR = reg32<pllcfgr_t>{
		.bits = {
			.PLLM = pll_clocks.pll_m,
			.PLLN = pll_clocks.pll_n,
			.PLLP = pll_clocks.pll_p,
			.PLLSRC = 1,
			.PLLQ = 4
		}
	};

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

	return sys_clock;
}