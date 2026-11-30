#include "test_common.h"
#include <climits>
#include <string>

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

    // Padding zeri interni tra limb in base 10^9 (es. 10^9 + 3 = 1000000003)
    const BigInt padPos("1000000003");
    const BigInt padNeg("-1000000003");
    const BigInt padZeroLimb("42000000000000000007");
    T_CHECK_EQ(padPos.ToString(), std::string("1000000003"));
    T_CHECK_EQ(CapturePrint(padPos), std::string("+1000000003"));
    T_CHECK_EQ(padNeg.ToString(), std::string("-1000000003"));
    T_CHECK_EQ(CapturePrint(padNeg), std::string("-1000000003"));
    T_CHECK_EQ(padZeroLimb.ToString(), std::string("42000000000000000007"));
    T_CHECK_EQ(CapturePrint(padZeroLimb), std::string("+42000000000000000007"));

    // Output stream operator <<
    const BigInt out1("5");
    const BigInt out2("-5");
    const BigInt out3("-008");
    const BigInt out4("072564389012235");

    std::ostringstream oss1; oss1 << out1; T_CHECK_EQ(oss1.str(), std::string("5"));
    std::ostringstream oss2; oss2 << out2; T_CHECK_EQ(oss2.str(), std::string("-5"));
    std::ostringstream oss3; oss3 << out3; T_CHECK_EQ(oss3.str(), std::string("-8"));
    std::ostringstream oss4; oss4 << out4; T_CHECK_EQ(oss4.str(), std::string("72564389012235"));
    std::ostringstream oss5; oss5 << padZeroLimb; T_CHECK_EQ(oss5.str(), std::string("42000000000000000007"));

    std::cout << "Stampa tramite <<: " << out1 << ", " << out2 << ", " << out3 << ", " << out4 << '\n';

    // Input stream operator >> - valori validi (inclusi numeri multi-limb)
    {
        std::istringstream issValid("123 -456 +007 1000000003 -999999999999999999");
        BigInt inVal;

        T_CHECK(static_cast<bool>(issValid >> inVal));
        T_CHECK_EQ(inVal, BigInt("123"));

        T_CHECK(static_cast<bool>(issValid >> inVal));
        T_CHECK_EQ(inVal, BigInt("-456"));

        T_CHECK(static_cast<bool>(issValid >> inVal));
        T_CHECK_EQ(inVal, BigInt("7"));

        T_CHECK(static_cast<bool>(issValid >> inVal));
        T_CHECK_EQ(inVal, BigInt("1000000003"));

        T_CHECK(static_cast<bool>(issValid >> inVal));
        T_CHECK_EQ(inVal, BigInt("-999999999999999999"));
    }

    // Input stream operator >> - valore non valido
    {
        std::istringstream issInvalid("invalid_num");
        BigInt inVal("99");

        T_CHECK(!(issInvalid >> inVal));
        T_CHECK(issInvalid.fail());
        T_CHECK_EQ(inVal, BigInt("99"));
    }

    // Accesso alle cifre (posizione 0 = unita')
    {
        const BigInt d("42000000000000000007");
        T_CHECK_EQ(d.DigitCount(), std::size_t(20));
        T_CHECK_EQ(d.Digit(0), 7u);
        T_CHECK_EQ(d.Digit(9), 0u);
        T_CHECK_EQ(d.Digit(18), 2u);
        T_CHECK_EQ(d.Digit(19), 4u);
        T_CHECK_THROWS(d.Digit(20));

        T_CHECK_EQ(BigInt("0").DigitCount(), std::size_t(1));
        T_CHECK_EQ(BigInt("999999999").DigitCount(), std::size_t(9));
        T_CHECK_EQ(BigInt("1000000000").DigitCount(), std::size_t(10));
        T_CHECK_EQ(BigInt("-12345").Digit(4), 1u);

        const std::string text = BigInt("9081726354019283746501928374650192837465").ToString();
        for (std::size_t i = 0; i < text.size(); ++i)
        {
            T_CHECK_EQ(BigInt(text).Digit(i), static_cast<unsigned>(text[text.size() - 1 - i] - '0'));
        }
    }

    // Costruzione da long long (bordi inclusi)
    T_CHECK_EQ(BigInt(0LL).ToString(), std::string("0"));
    T_CHECK_EQ(BigInt(LLONG_MAX).ToString(), std::to_string(LLONG_MAX));
    T_CHECK_EQ(BigInt(LLONG_MIN).ToString(), std::to_string(LLONG_MIN));

    // Costruzione da stringa non valida
    T_CHECK_THROWS_AS(BigInt(""), std::invalid_argument);
    T_CHECK_THROWS_AS(BigInt("-"), std::invalid_argument);
    T_CHECK_THROWS_AS(BigInt("+"), std::invalid_argument);
    T_CHECK_THROWS_AS(BigInt("12a3"), std::invalid_argument);

    // La copia e' indipendente dall'originale
    {
        const BigInt original("42");
        BigInt copy = original;
        copy += BigInt("1");
        T_CHECK_EQ(original.ToString(), std::string("42"));
        T_CHECK_EQ(copy.ToString(), std::string("43"));
    }

    // Conversione esplicita a std::string
    T_CHECK_EQ(std::string(BigInt("-8")), std::string("-8"));
}