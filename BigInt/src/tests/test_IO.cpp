#include "test_common.h"

void RunIoTests()
{
    // Input / rappresentazione / Print / PrintMagnitude
    BigInt b1("-145");
    T_CHECK_EQ(b1.ToString(), std::string("-145"));
    T_CHECK_EQ(CapturePrint(b1), std::string("-145"));
    std::cout << "b1 (-145) -> ";
    b1.PrintMagnitude(false);
    std::cout << " -> ";
    b1.Print();
    std::cout << '\n';

    BigInt b2("+10000");
    T_CHECK_EQ(b2.ToString(), std::string("10000"));
    T_CHECK_EQ(CapturePrint(b2), std::string("+10000"));
    std::cout << "b2 (+10000) -> ";
    b2.PrintMagnitude(false);
    std::cout << " -> ";
    b2.Print();
    std::cout << '\n';

    BigInt b3("-0000");
    T_CHECK_EQ(b3.ToString(), std::string("0"));
    T_CHECK_EQ(CapturePrint(b3), std::string("+0"));
    std::cout << "b3 (-0000) -> ";
    b3.PrintMagnitude(false);
    std::cout << " -> ";
    b3.Print();
    std::cout << '\n';

    BigInt b4("3");
    T_CHECK_EQ(b4.ToString(), std::string("3"));
    T_CHECK_EQ(CapturePrint(b4), std::string("+3"));
    std::cout << "b4 (3) -> ";
    b4.PrintMagnitude(false);
    std::cout << " -> ";
    b4.Print();
    std::cout << '\n';

    // Output stream operator <<
    const BigInt out1("5");
    const BigInt out2("-5");
    const BigInt out3("-008");
    const BigInt out4("072564389012235");

    std::ostringstream oss1; oss1 << out1; T_CHECK_EQ(oss1.str(), std::string("5"));
    std::ostringstream oss2; oss2 << out2; T_CHECK_EQ(oss2.str(), std::string("-5"));
    std::ostringstream oss3; oss3 << out3; T_CHECK_EQ(oss3.str(), std::string("-8"));
    std::ostringstream oss4; oss4 << out4; T_CHECK_EQ(oss4.str(), std::string("72564389012235"));

    std::cout << "Stampa tramite <<: " << out1 << ", " << out2 << ", " << out3 << ", " << out4 << '\n';

    // Input stream operator >> - valori validi
    {
        std::istringstream issValid("123 -456 +007");
        BigInt inVal;

        T_CHECK(static_cast<bool>(issValid >> inVal));
        T_CHECK_EQ(inVal, BigInt("123"));

        T_CHECK(static_cast<bool>(issValid >> inVal));
        T_CHECK_EQ(inVal, BigInt("-456"));

        T_CHECK(static_cast<bool>(issValid >> inVal));
        T_CHECK_EQ(inVal, BigInt("7"));
    }

    // Input stream operator >> - valore non valido
    {
        std::istringstream issInvalid("invalid_num");
        BigInt inVal("99");

        T_CHECK(!(issInvalid >> inVal));
        T_CHECK(issInvalid.fail());
        T_CHECK_EQ(inVal, BigInt("99"));
    }
}