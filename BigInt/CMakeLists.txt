cmake_minimum_required(VERSION 3.20)
project(BigInt)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BIGINT_SOURCES
        src/BigInt.h
        src/BigInt.cpp
        src/BigInt_Helper.cpp
        src/BigInt_ComparisonOperations.cpp
        src/BigInt_ArithmeticOperations.cpp
        src/BigInt_BitwiseOperations.cpp
        src/BigInt_IO.cpp)

add_executable(BigInt
        src/main.cpp
        ${BIGINT_SOURCES})

add_executable(suite_tests
        src/tests/test_main.cpp
        src/tests/test_IO.cpp
        src/tests/test_comparison.cpp
        src/tests/test_arithmetic.cpp
        src/tests/test_bitwise.cpp
        src/tests/test_prof.cpp
        src/tests/tests_randomized.cpp
        ${BIGINT_SOURCES})

target_include_directories(suite_tests PRIVATE src tests)