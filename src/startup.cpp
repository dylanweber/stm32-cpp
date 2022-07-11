#include <cstddef>

// External definition for __stack_top__, __preinit list, and __init list
extern "C" int __stack_top__;
extern "C" void (*__preinit_array_start[])(void);
extern "C" void (*__preinit_array_end[])(void);
extern "C" void (*__init_array_start[])(void);
extern "C" void (*__init_array_end[])(void);

// Prototype definition of main function
int main();

namespace Startup {
// Prototype definition of default handler
void Default_Handler();
// Prototype definition of Initialize
void Initialize();
}  // namespace Startup

/**
 * @brief Reset handler that exectures the initialization functions then calls main
 *
 */
extern "C" void Reset_Handler() {
	Startup::Initialize();
	main();
	Startup::Default_Handler();
}

namespace Startup {

/**
 * @brief Goes through all initialization functions in __preinit_array_start -> __preinit_array_end
 * and __init_array_start -> __init_array_end and executes them
 *
 */
void Initialize() {
	// Call all initializers & constructors
	size_t count;
	size_t i;

	count = __preinit_array_end - __preinit_array_start;
	for (i = 0; i < count; i++)
		__preinit_array_start[i]();

	count = __init_array_end - __init_array_start;
	for (i = 0; i < count; i++)
		__init_array_start[i]();
}

void Default_Handler() {
	while (true) {
		// Do nothing
	}
}

}  // namespace Startup

// NVIC interrupt table
extern "C" void (*const vectors[])(void)
	__attribute__((used, section(".vectors"))) = {(void (*)(void))(&__stack_top__),
												  Reset_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  nullptr,
												  nullptr,
												  nullptr,
												  nullptr,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  nullptr,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler,
												  Startup::Default_Handler};