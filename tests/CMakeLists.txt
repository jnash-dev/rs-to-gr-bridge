cmake_minimum_required(VERSION 3.16)
project(rs_to_gr_bridge_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_executable(test_basic test_basic.cpp)
add_test(NAME test_basic COMMAND test_basic)
