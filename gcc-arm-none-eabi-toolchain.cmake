# Set target operating system
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# Find compilers
find_program(CMAKE_C_COMPILER arm-none-eabi-gcc
	PATHS C:/msys64/ucrt64/bin
		  C:/msys64/mingw64/bin
	REQUIRED)
find_program(CMAKE_CXX_COMPILER arm-none-eabi-g++
	PATHS C:/msys64/ucrt64/bin
		  C:/msys64/mingw64/bin
	REQUIRED)
find_program(CMAKE_ASM_COMPILER arm-none-eabi-gcc
	PATHS C:/msys64/ucrt64/bin
		  C:/msys64/mingw64/bin
	REQUIRED)
find_program(CMAKE_SIZE arm-none-eabi-size
	PATHS C:/msys64/ucrt64/bin
		  C:/msys64/mingw64/bin
	REQUIRED)

# Always compile statically
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Do not generate install files
set(CMAKE_SKIP_INSTALL_RULES TRUE)

# Set compiler flags
add_compile_options(
	-mthumb
	-mcpu=cortex-m4
	-mfpu=fpv4-sp-d16
	-mfloat-abi=hard
)

# Set linker flags
add_link_options(
	-mthumb
	-mcpu=cortex-m4
	-mfpu=fpv4-sp-d16
	-mfloat-abi=hard
)
