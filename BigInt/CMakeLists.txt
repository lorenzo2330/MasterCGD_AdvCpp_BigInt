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

add_executable(run_tests
        src/tests.cpp
        ${BIGINT_SOURCES})