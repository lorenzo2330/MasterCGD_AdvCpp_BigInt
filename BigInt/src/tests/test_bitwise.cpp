#include "test_common.h"

void RunBitwiseTests()
{
    // Conversioni base 2 <-> base 10
    {
        BigInt b1("256");
        auto bits = BigInt::ToBase2(b1);
        T_CHECK_EQ(BigInt::ToBase10(bits), b1);
    }
    {
        BigInt b1("006");
        auto bits = BigInt::ToBase2(b1);
        T_CHECK_EQ(BigInt::ToBase10(bits), BigInt("6"));
    }
    {
        BigInt b1("0");
        auto bits = BigInt::ToBase2(b1);
        T_CHECK_EQ(BigInt::ToBase10(bits), BigInt("0"));
    }
    {
        BigInt big("123456789012345678901234567890");
        auto bits = BigInt::ToBase2(big);
        T_CHECK_EQ(BigInt::ToBase10(bits), big);
    }
    T_CHECK_THROWS(auto bits = BigInt::ToBase2(BigInt("-6")); (void)bits;);

    // Bitwise binari (&, |, ^)
    T_CHECK_EQ(BigInt("12") & BigInt("10"), BigInt("8"));
    T_CHECK_EQ(BigInt("12") | BigInt("10"), BigInt("14"));
    T_CHECK_EQ(BigInt("12") ^ BigInt("10"), BigInt("6"));

    T_CHECK_EQ(BigInt("0") & BigInt("0"), BigInt("0"));
    T_CHECK_EQ(BigInt("0") | BigInt("0"), BigInt("0"));
    T_CHECK_EQ(BigInt("0") ^ BigInt("0"), BigInt("0"));

    T_CHECK_EQ(BigInt("0") & BigInt("1"), BigInt("0"));
    T_CHECK_EQ(BigInt("0") | BigInt("1"), BigInt("1"));
    T_CHECK_EQ(BigInt("0") ^ BigInt("1"), BigInt("1"));

    T_CHECK_EQ(BigInt("0") & BigInt("255"), BigInt("0"));
    T_CHECK_EQ(BigInt("0") | BigInt("255"), BigInt("255"));
    T_CHECK_EQ(BigInt("0") ^ BigInt("255"), BigInt("255"));

    T_CHECK_EQ(BigInt("1") & BigInt("8"), BigInt("0"));
    T_CHECK_EQ(BigInt("1") | BigInt("8"), BigInt("9"));
    T_CHECK_EQ(BigInt("1") ^ BigInt("8"), BigInt("9"));

    T_CHECK_EQ(BigInt("42") ^ BigInt("42"), BigInt("0"));

    // Bitwise composti (&=, |=, ^=)
    BigInt ca("12"); ca &= BigInt("10"); T_CHECK_EQ(ca, BigInt("8"));
    BigInt co("12"); co |= BigInt("10"); T_CHECK_EQ(co, BigInt("14"));
    BigInt cx("12"); cx ^= BigInt("10"); T_CHECK_EQ(cx, BigInt("6"));

    BigInt self("12");
    self &= self; T_CHECK_EQ(self, BigInt("12"));
    self ^= self; T_CHECK_EQ(self, BigInt("0"));

    // Bitwise unario (~)
    T_CHECK_EQ(~BigInt("0"), BigInt("-1"));
    T_CHECK_EQ(~BigInt("1"), BigInt("-2"));
    T_CHECK_EQ(~BigInt("12"), BigInt("-13"));
    T_CHECK_EQ(~BigInt("-1"), BigInt("0"));
    T_CHECK_EQ(~BigInt("-12"), BigInt("11"));
    T_CHECK_EQ(~~BigInt("0"), BigInt("0"));
    T_CHECK_EQ(~~BigInt("12"), BigInt("12"));
    T_CHECK_EQ(~~BigInt("-12"), BigInt("-12"));

    // Left shift (<<)
    T_CHECK_EQ(BigInt("0") << 0, BigInt("0"));
    T_CHECK_EQ(BigInt("1") << 0, BigInt("1"));
    T_CHECK_EQ(BigInt("1") << 3, BigInt("8"));
    T_CHECK_EQ(BigInt("12") << 4, BigInt("192"));
    T_CHECK_EQ(BigInt("-3") << 2, BigInt("-12"));
    T_CHECK_EQ(BigInt("1") << 10, BigInt("1024"));
    T_CHECK_EQ(BigInt("1") << 40, BigInt("1099511627776"));

    BigInt s1("10");
    BigInt s2("-10");
    T_CHECK_EQ(((s1 << 3) << 5), (s1 << 8));
    T_CHECK_EQ(((s2 << 3) << 5), (s2 << 8));
    T_CHECK_EQ((s1 << 0), BigInt("10"));
    T_CHECK_EQ(s1, BigInt("10"));

    // Right shift (>>)
    T_CHECK_EQ(BigInt("0") >> 0, BigInt("0"));
    T_CHECK_EQ(BigInt("1") >> 0, BigInt("1"));
    T_CHECK_EQ(BigInt("12") >> 2, BigInt("3"));
    T_CHECK_EQ(BigInt("1") >> 1, BigInt("0"));
    T_CHECK_EQ(BigInt("3") >> 10, BigInt("0"));
    T_CHECK_EQ(BigInt("-12") >> 2, BigInt("-3"));
    T_CHECK_EQ(BigInt("-3") >> 1, BigInt("-2"));
    T_CHECK_EQ(BigInt("-5") >> 2, BigInt("-2"));
    T_CHECK_EQ(BigInt("-1") >> 1, BigInt("-1"));
    T_CHECK_EQ(BigInt("-3") >> 10, BigInt("-1"));

    T_CHECK_EQ(((s1 >> 3) >> 5), (s1 >> 8));
    T_CHECK_EQ(((s2 >> 3) >> 5), (s2 >> 8));

    // Shift multi-limb (> 30 bit)
    BigInt multi("12345678901234567890");
    T_CHECK_EQ(((multi << 64) >> 64), multi);
    T_CHECK_EQ(((-multi << 64) >> 64), -multi);

    // Shift a blocchi di 30 bit: confini 29/30/31/59/60/61/90 (2^s calcolato con Pow, indipendente da <<)
    for (const std::size_t s : {1u, 29u, 30u, 31u, 59u, 60u, 61u, 90u, 200u})
    {
        const BigInt p = BigInt(2).Pow(s);
        T_CHECK_EQ(BigInt(1) << s, p);
        T_CHECK_EQ(p >> s, BigInt(1));
        T_CHECK_EQ((p - 1) >> s, BigInt(0));
        T_CHECK_EQ((-p) >> s, BigInt(-1));
        T_CHECK_EQ((-p - 1) >> s, BigInt(-2));
        T_CHECK_EQ((-p + 1) >> s, BigInt(-1));
        T_CHECK_EQ(BigInt(-5) << s, BigInt(-5) * p);
        T_CHECK_EQ(BigInt("12345678901234567890") << s, BigInt("12345678901234567890") * p);
        T_CHECK_EQ((BigInt("12345678901234567890") * p) >> s, BigInt("12345678901234567890"));
    }

    // ToBase2: lunghezza esatta attorno ai confini dei blocchi da 30 bit, e round trip
    for (const std::size_t s : {1u, 29u, 30u, 31u, 59u, 60u, 61u, 90u})
    {
        const BigInt p = BigInt(2).Pow(s);
        const std::vector<bool> bitsPow = BigInt::ToBase2(p);
        T_CHECK_EQ(bitsPow.size(), s + 1);
        T_CHECK(bitsPow.back());
        T_CHECK_EQ(BigInt::ToBase10(bitsPow), p);

        const std::vector<bool> bitsMax = BigInt::ToBase2(p - 1);
        T_CHECK_EQ(bitsMax.size(), s);
        T_CHECK_EQ(BigInt::ToBase10(bitsMax), p - 1);
    }
    T_CHECK_EQ(BigInt::ToBase2(BigInt("0")).size(), std::size_t(1));
    T_CHECK_EQ(BigInt::ToBase10(std::vector<bool>()), BigInt("0"));
}