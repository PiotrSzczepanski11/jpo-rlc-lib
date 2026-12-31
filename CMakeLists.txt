cmake_minimum_required(VERSION 3.20)
project(rlc_lib LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ps_rlc INTERFACE)
target_include_directories(ps_rlc INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ps
)

add_executable(test_main examples/main.cpp)
target_link_libraries(test_main PRIVATE ps_rlc)
target_compile_options(test_main PRIVATE -Wall -Wextra -Wpedantic)
