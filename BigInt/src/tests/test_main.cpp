#include "test_common.h"
#include <iostream>

void RunIoTests();
void RunComparisonTests();
void RunArithmeticTests();
void RunBitwiseTests();
void RunProfTests();
void RunRandomizedTests();

int main()
{
    RunIoTests();
    RunComparisonTests();
    RunArithmeticTests();
    RunBitwiseTests();
    RunProfTests();
    RunRandomizedTests();

    const int passed = TestTotalCount() - TestFailedCount();
    std::cout << "\nSummary: " << passed << "/" << TestTotalCount() << " checks passed";
    if (TestFailedCount() > 0)
    {
        std::cout << " (" << TestFailedCount() << " failed)";
    }
    std::cout << "\n";

    return TestFailedCount() == 0 ? 0 : 1;
}