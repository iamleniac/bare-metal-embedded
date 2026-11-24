cmake_minimum_required(VERSION 3.20)

set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/arm-none-eabi.cmake")
project(blink C ASM)

set(CPU_FLAGS -mcpu=cortex-m0plus -mthumb)

find_package(Python3 REQUIRED COMPONENTS Interpreter)
find_program(CARGO_EXECUTABLE cargo REQUIRED)

add_subdirectory(lib/startup)
add_subdirectory(src)