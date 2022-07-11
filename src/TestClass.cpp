#include "TestClass.hpp"

TestObj::TestObj(uint32_t value) : val(1 << value) {
}

uint32_t TestObj::GetVal() {
	return this->val;
}