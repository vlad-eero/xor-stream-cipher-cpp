cmake_minimum_required(VERSION 3.10)
project(xor-stream-cipher)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(xor-stream-cipher main.cpp)

# Google Test
find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(test test.cpp)
target_link_libraries(test GTest::gtest GTest::gtest_main)

enable_testing()
gtest_discover_tests(test)