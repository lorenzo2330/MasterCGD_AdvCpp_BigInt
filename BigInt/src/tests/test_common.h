#pragma once

#include "BigInt.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

inline int& TestTotalCount()
{
    static int count = 0;
    return count;
}

inline int& TestFailedCount()
{
    static int failed = 0;
    return failed;
}

inline void ExpectTrue(bool cond, const char* expr, const char* file, int line)
{
    ++TestTotalCount();
    if (!cond)
    {
        ++TestFailedCount();
        std::cerr << "[FAIL] " << file << ":" << line << " -> " << expr << "\n";
    }
}

template <typename A, typename B>
inline void ExpectEq(const A& actual, const B& expected, const char* exprA, const char* exprB, const char* file, int line)
{
    ++TestTotalCount();
    if (!(actual == expected))
    {
        ++TestFailedCount();
        std::cerr << "[FAIL] " << file << ":" << line << " -> " << exprA << " == " << exprB
                  << " (got: " << actual << ", expected: " << expected << ")\n";
    }
}

template <typename Fn>
inline void ExpectThrows(Fn&& fn, const char* expr, const char* file, int line)
{
    ++TestTotalCount();
    bool threw = false;
    try
    {
        fn();
    }
    catch (const std::exception&)
    {
        threw = true;
    }
    if (!threw)
    {
        ++TestFailedCount();
        std::cerr << "[FAIL] " << file << ":" << line << " -> expected exception from: " << expr << "\n";
    }
}

// Come ExpectThrows, ma richiede un tipo di eccezione preciso (le altre non contano)
template <typename Ex, typename Fn>
inline void ExpectThrowsAs(Fn&& fn, const char* expr, const char* exType, const char* file, int line)
{
    ++TestTotalCount();
    bool threwExpected = false;
    try
    {
        fn();
    }
    catch (const Ex&)
    {
        threwExpected = true;
    }
    catch (...)
    {
    }
    if (!threwExpected)
    {
        ++TestFailedCount();
        std::cerr << "[FAIL] " << file << ":" << line << " -> expected " << exType << " from: " << expr << "\n";
    }
}

#define T_CHECK(cond) ExpectTrue((cond), #cond, __FILE__, __LINE__)
#define T_CHECK_EQ(a, b) ExpectEq((a), (b), #a, #b, __FILE__, __LINE__)
#define T_CHECK_THROWS(stmt) ExpectThrows([&]() { stmt; }, #stmt, __FILE__, __LINE__)
#define T_CHECK_THROWS_AS(stmt, ExType) ExpectThrowsAs<ExType>([&]() { stmt; }, #stmt, #ExType, __FILE__, __LINE__)

inline std::string CapturePrint(const BigInt& b)
{
    std::ostringstream oss;
    std::streambuf* old = std::cout.rdbuf(oss.rdbuf());
    b.Print();
    std::cout.rdbuf(old);
    return oss.str();
}