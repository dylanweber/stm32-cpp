#include <cstdint>

class TestObj {
  private:
	uint32_t val;

  public:
	TestObj(uint32_t value);

	uint32_t GetVal();
};