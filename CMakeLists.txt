cmake_minimum_required(VERSION 3.16)

project(Lab04)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)

add_executable(main_app src/main.cpp)
target_include_directories(main_app PRIVATE include)

add_executable(shape_tests tests/tests.cpp)
target_include_directories(shape_tests PRIVATE include)
target_link_libraries(shape_tests GTest::gtest_main)

gtest_discover_tests(shape_tests)

