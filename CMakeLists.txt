cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME HEATER)

# Include toolchain file
include("cmake/gcc-arm-none-eabi.cmake")

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME}
        Core/Src/periph/rcc.c
        Core/Src/periph/timers.c
        Core/Src/periph/usart.c
        Core/Src/periph/battery.c
        Core/Src/periph/crc.c
        Core/Src/periph/i2c.c
        Core/Src/periph/lcd.c
        Core/Src/periph/fsm.c
)

# Add STM32CubeMX generated sources
add_subdirectory(cmake)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx
)

# Встановлюємо тип збірки за замовчуванням, якщо не вибрано
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Флаги для різних режимів
set(CMAKE_C_FLAGS_DEBUG "-mcpu=cortex-m3 -mthumb -Og -g3 -ffunction-sections -fdata-sections -Wall -Wextra")
set(CMAKE_C_FLAGS_RELEASE "-mcpu=cortex-m3 -mthumb -Os -g0 -ffunction-sections -fdata-sections -fno-common -Wall -Wextra")
set(CMAKE_C_FLAGS_RELWITHDEBINFO "-mcpu=cortex-m3 -mthumb -O2 -g2 -ffunction-sections -fdata-sections -Wall -Wextra")
