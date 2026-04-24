
cmake_minimum_required(VERSION 3.16)
project(ModernPrintf)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(code main.cpp)

# Set compiler flags
target_compile_options(code PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -O2
)

# Include current directory for headers
target_include_directories(code PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
