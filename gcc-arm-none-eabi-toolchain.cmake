# Set target operating system
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# Find compilers
find_program(CMAKE_C_COMPILER arm-none-eabi-gcc
	PATHS C:/msys64/mingw64/bin
	REQUIRED
	NO_DEFAULT_PATH)
find_program(CMAKE_CXX_COMPILER arm-none-eabi-g++
	PATHS C:/msys64/mingw64/bin
	REQUIRED
	NO_DEFAULT_PATH)
find_program(CMAKE_ASM_COMPILER arm-none-eabi-gcc
	PATHS C:/msys64/mingw64/bin
	REQUIRED
	NO_DEFAULT_PATH)

# Always compile statically
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Set compiler flags
add_compile_options(
	-mthumb
	-mcpu=cortex-m4
	-mfpu=fpv4-sp-d16
	-mfloat-abi=hard

	-fno-exceptions
	-fno-unwind-tables
)

# Set linker flags
add_link_options(
	-mthumb
	-mcpu=cortex-m4
	-mfpu=fpv4-sp-d16
	-mfloat-abi=hard

	-fno-exceptions
	-fno-unwind-tables

	-nostartfiles
)
