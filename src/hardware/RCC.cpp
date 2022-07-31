#include "RCC.hpp"

#include "FLASH.hpp"
#include "GPIO.hpp"
#include "PWR.hpp"

RCC::RCC() {
	// Do nothing
}

void *RCC::operator new(std::size_t) {
	return reinterpret_cast<void *>(0x40023800);
}

void RCC::EnableExternalSystemClock() {
	// Enable HSE
	this->CR.bits.HSEON = 1;
	while (this->CR.bits.HSERDY == 0) {
		// Do nothing
	}

	// Enable power controller
	this->APB1ENR.bits.PWREN = 1;

	// Configure voltage regulator scaling
	PWR &power = *new PWR();
	power.SetRegulatorScale(PWR::Scale::DIV2);

	// Enable flash prefetch & caches
	FLASH &flash = *new FLASH();
	flash.EnablePrefetchCache();

	// Set PLL scalers
	constexpr auto pll_clocks = RCC::CalculatePLLClocks(HSE_CRYSTAL_FREQ_HZ, TARGET_SYSTEM_CLOCK);
	this->PLLCFGR.bits.PLLM = std::get<0>(pll_clocks);
	this->PLLCFGR.bits.PLLN = std::get<1>(pll_clocks);
	this->PLLCFGR.bits.PLLP = std::get<2>(pll_clocks);

	// Calculate actual system clock
	constexpr auto sys_clock =
		RCC::CalculateSysClock(HSE_CRYSTAL_FREQ_HZ, std::get<0>(pll_clocks),
							   std::get<1>(pll_clocks), std::get<2>(pll_clocks));

	// Set APB scalers
	constexpr auto lsapb2_prescaler = RCC::CalculateLSAPB2Prescaler(sys_clock);
	this->CFGR.bits.HPRE = 0b000;
	this->CFGR.bits.PPRE1 = lsapb2_prescaler;
	this->CFGR.bits.PPRE2 = 0b000;

	// Set PLL source
	this->PLLCFGR.bits.PLLSRC = 1;

	// Enable PLL
	this->CR.bits.PLLON = 1;
	while (this->CR.bits.PLLRDY == 0) {
		// Do nothing
	}

	// Set clock source
	this->CFGR.bits.SW = 0b01;
	while (this->CFGR.bits.SWS != 0b01) {
		// Do nothing
	}
}

void RCC::EnableGPIO(int selection) {
	switch (selection) {
		case GPIO::GPIOA:
			this->AHB1ENR.bits.GPIOAEN = 1;
			break;
		case GPIO::GPIOB:
			this->AHB1ENR.bits.GPIOBEN = 1;
			break;
		case GPIO::GPIOC:
			this->AHB1ENR.bits.GPIOCEN = 1;
			break;
		case GPIO::GPIOD:
			this->AHB1ENR.bits.GPIODEN = 1;
			break;
		case GPIO::GPIOE:
			this->AHB1ENR.bits.GPIOEEN = 1;
			break;
		case GPIO::GPIOH:
			this->AHB1ENR.bits.GPIOHEN = 1;
			break;
		default:
			break;	// Do nothing
	}
}