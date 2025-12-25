#include "hardware/startup.hpp"

#include <array>
#include <exception>
#include <cstdint>

/**
 * Required C/C++ stdlib handling code
 */
namespace __cxxabiv1 {

std::terminate_handler __terminate_handler = Bootloader::Default_Handler;

}

extern "C" {

std::array<std::uint8_t, 256> exception_storage{};
std::array<std::uint8_t, 256> sbrk_storage{};

void *__cxa_allocate_exception([[maybe_unused]] unsigned int p_size) noexcept {
	static constexpr size_t offset = 128;
	return exception_storage.data() + offset;
}

void __cxa_free_exception([[maybe_unused]] void *ptr) noexcept {
	// Do nothing
}

// Function declarations
void _exit([[maybe_unused]] int code) noexcept __attribute__((used));
int _getpid_r() noexcept __attribute__((used));
int _kill_r() noexcept __attribute__((used));
void *_sbrk(int incr) noexcept __attribute__((used));

// Function definitions
void _exit([[maybe_unused]] int code) noexcept {
	Bootloader::Default_Handler();
}

int _getpid_r() noexcept {
	return 0;
}

int _kill_r() noexcept {
	Bootloader::Default_Handler();
	return -1;
}

void *_sbrk(int incr) noexcept {
	static std::uint8_t *storage_ptr = sbrk_storage.begin();

	storage_ptr += incr;

	return storage_ptr;
}

}  // extern "C"