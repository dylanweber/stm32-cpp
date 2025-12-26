/**
 * @file TestClass.hpp
 * @author Dylan Weber
 * @brief Test class header file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include <cstdint>

#pragma once

class TestObj {
  private:
	uint32_t val;

  public:
	TestObj(uint32_t value);

	uint32_t GetVal();
};