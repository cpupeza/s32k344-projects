cmake_minimum_required(VERSION 3.22)

# Toolchain must be set before project()
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_SOURCE_DIR}/../../toolchain/cmake/arm-none-eabi.cmake"
    CACHE STRING "Toolchain file")

project(blinky-cpp LANGUAGES C CXX ASM)

set(CMAKE_C_STANDARD   11)
set(CMAKE_CXX_STANDARD 17)

include(${CMAKE_SOURCE_DIR}/../../toolchain/cmake/helpers.cmake)

set(LINKER_SCRIPT "${CMAKE_SOURCE_DIR}/../../common/linker/s32k344.ld")

add_embedded_executable(blinky
    ../../common/startup/startup_s32k344.cpp
    src/main.cpp
)

target_include_directories(blinky.elf PRIVATE src)

target_link_options(blinky.elf PRIVATE
    -T${LINKER_SCRIPT}
    -Wl,-Map=${CMAKE_BINARY_DIR}/blinky.map
)
