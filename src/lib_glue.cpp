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
#include <exception>
#include <cstdint>

/**
 * Required C/C++ stdlib handling code
 */
namespace __cxxabiv1 {

std::terminate_handler __terminate_handler = Bootloader::Default_Handler;

}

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
void _exit([[maybe_unused]] int code) noexcept __attribute__((used));
int _getpid_r() noexcept __attribute__((used));
int _kill_r() noexcept __attribute__((used));
void *_sbrk(int incr) noexcept __attribute__((used));

// Function definitions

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