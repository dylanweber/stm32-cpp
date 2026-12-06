/**
 * @file lib_glue.cpp
 * @author Dylan Weber
 * @brief libc/libstdc++ glue source file
 * @version 0.1
 * @date 2025-12-26
 *
 * @copyright Apache License Version 2.0, (c) Dylan Weber 2025
 *
 */
#include "hardware/startup.hpp"

#include <array>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <cstddef>

/**
 * Override new and delete
 * 
 */

/**
 * @brief Stubbed new operator
 */
void* operator new(std::size_t) {
    Bootloader::Default_Handler();
}
/**
 * @brief Stubbed new operator
 */
void* operator new[](std::size_t) {
    Bootloader::Default_Handler();
}
/**
 * @brief Stubbed delete operator
 */
void operator delete(void*) noexcept {
    Bootloader::Default_Handler();
}
/**
 * @brief Stubbed delete operator
 */
void operator delete[](void*) noexcept {
    Bootloader::Default_Handler();
}
/**
 * @brief Stubbed delete operator
 */
void operator delete(void*, std::size_t) noexcept {
    Bootloader::Default_Handler();
}
/**
 * @brief Stubbed delete operator
 */
void operator delete[](void*, std::size_t) noexcept {
    Bootloader::Default_Handler();
}

/**
 * Required C/C++ stdlib handling code
 */

namespace __cxxabiv1 {

/**
 * @brief Terminate handler pointer
 * 
 */
std::terminate_handler __terminate_handler = Bootloader::Default_Handler;

}  // namespace __cxxabiv1

namespace __gnu_cxx {

/**
 * @brief Stubbed verbose terminate handler
 * 
 */
void __verbose_terminate_handler() {
	Bootloader::Default_Handler();
}

}  // namespace __gnu_cxx

extern "C" {

/**
 * @brief Temporary storage in static RAM for exception allocation
 *
 */
alignas(8) std::array<std::uint8_t, 256> exception_storage{};
/**
 * @brief Temporary storage in static RAM for malloc allocation
 *
 */
alignas(8) std::array<std::uint8_t, 256> sbrk_storage{};

/**
 * @brief Exception handling allocation routine
 *
 * @param p_size Size of exception object (ignored)
 * @return void* Pointer to exception object
 */
void *__cxa_allocate_exception([[maybe_unused]] unsigned int p_size) noexcept {
	static constexpr size_t offset = 128;
	return exception_storage.data() + offset;
}

/**
 * @brief Exception handling free routine
 *
 * @param ptr Pointer to exception object (ignored)
 */
void __cxa_free_exception([[maybe_unused]] void *ptr) noexcept {
	// Do nothing
}

// Function declarations
[[gnu::used]] void _exit([[maybe_unused]] int code) noexcept;
[[gnu::used]] int _getpid_r() noexcept;
[[gnu::used]] int _kill_r() noexcept;
[[gnu::used]] void *_sbrk(int incr) noexcept;

// Function definitions

/**
 * @brief C abort function
 * 
 */
[[noreturn]] void abort() noexcept {
    Bootloader::Default_Handler();
}

/**
 * @brief Exit libc function
 *
 * @details Causes infinite loop
 *
 * @param code Exit code
 */
void _exit([[maybe_unused]] int code) noexcept {
	Bootloader::Default_Handler();
}

/**
 * @brief GetPID libc function
 *
 * @return int Blank PID number
 */
int _getpid_r() noexcept {
	return 0;
}

/**
 * @brief Kill libc function
 *
 * @details Causes infinite loop
 *
 * @return int Error code if returned
 */
int _kill_r() noexcept {
	Bootloader::Default_Handler();
	return -1;
}

/**
 * @brief System break libc function
 *
 * @param incr Amount of additional memory to allocate
 * @return void* Allocated memory pointer
 */
void *_sbrk(int incr) noexcept {
	static std::uint8_t *storage_ptr = sbrk_storage.begin();

	storage_ptr += incr;

	return storage_ptr;
}

}  // extern "C"