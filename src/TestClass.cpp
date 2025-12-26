/**
 * @file TestClass.cpp
 * @author Dylan Weber
 * @brief Test class source file
 * @version 0.1
 * @date 2025-12-26
 * 
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 * 
 */
#include "TestClass.hpp"

TestObj::TestObj(uint32_t value) : val(1 << value) {
}

uint32_t TestObj::GetVal() {
	return this->val;
}