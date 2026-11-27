#include "test_common.h"

void RunArithmeticTests()
{
    // Somma (+)
    T_CHECK_EQ(BigInt("758") + BigInt("467"), BigInt("1225"));
    T_CHECK_EQ(BigInt("999") + BigInt("1"), BigInt("1000"));
    T_CHECK_EQ(BigInt("-24") + BigInt("-9"), BigInt("-33"));
    T_CHECK_EQ(BigInt("24") + BigInt("-9"), BigInt("15"));
    T_CHECK_EQ(BigInt("9") + BigInt("-24"), BigInt("-15"));
    T_CHECK_EQ(BigInt("24") + BigInt("-24"), BigInt("0"));
    T_CHECK_EQ(BigInt("10000") + BigInt("-9999"), BigInt("1"));
    T_CHECK_EQ(BigInt("1000") + BigInt("-1"), BigInt("999"));

    // Somma al confine di BASE = 10^9 e propagazione riporto su più limb
    T_CHECK_EQ(BigInt("999999999") + BigInt("1"), BigInt("1000000000"));
    T_CHECK_EQ(BigInt("999999999999999999") + BigInt("1"), BigInt("1000000000000000000"));
    T_CHECK_EQ(BigInt("-999999999") + BigInt("-1"), BigInt("-1000000000"));

    // Sottrazione (-) e negazione unaria (-)
    T_CHECK_EQ(BigInt("5") - BigInt("3"), BigInt("2"));
    T_CHECK_EQ(BigInt("3") - BigInt("5"), BigInt("-2"));
    T_CHECK_EQ(BigInt("-5") - BigInt("3"), BigInt("-8"));
    T_CHECK_EQ(BigInt("-5") - BigInt("-3"), BigInt("-2"));
    T_CHECK_EQ(BigInt("0") - BigInt("7"), BigInt("-7"));
    T_CHECK_EQ(BigInt("7") - BigInt("7"), BigInt("0"));

    // Sottrazione con prestito attraverso più limb
    T_CHECK_EQ(BigInt("1000000000") - BigInt("1"), BigInt("999999999"));
    T_CHECK_EQ(BigInt("1000000000000000000") - BigInt("1"), BigInt("999999999999999999"));
    T_CHECK_EQ(BigInt("1000000000000000000") - BigInt("999999999999999999"), BigInt("1"));
    T_CHECK_EQ(BigInt("999999999999999999") - BigInt("1000000000000000000"), BigInt("-1"));

    T_CHECK_EQ(-BigInt("5"), BigInt("-5"));
    T_CHECK_EQ(-BigInt("-5"), BigInt("5"));
    T_CHECK_EQ(-BigInt("-0"), BigInt("0"));

    BigInt b26("10");
    BigInt copyB26 = b26;
    BigInt b27("6");
    BigInt copyB27 = b27;
    BigInt b28 = b26 - b27;
    T_CHECK_EQ(b28, BigInt("4"));
    T_CHECK_EQ(b26, copyB26);
    T_CHECK_EQ(b27, copyB27);

    // Moltiplicazione (*)
    T_CHECK_EQ(BigInt("12") * BigInt("34"), BigInt("408"));
    T_CHECK_EQ(BigInt("99") * BigInt("99"), BigInt("9801"));
    T_CHECK_EQ(BigInt("123") * BigInt("1000"), BigInt("123000"));
    T_CHECK_EQ(BigInt("-12") * BigInt("34"), BigInt("-408"));
    T_CHECK_EQ(BigInt("12") * BigInt("-34"), BigInt("-408"));
    T_CHECK_EQ(BigInt("-12") * BigInt("-34"), BigInt("408"));
    T_CHECK_EQ(BigInt("0") * BigInt("999"), BigInt("0"));
    T_CHECK_EQ(BigInt("-0") * BigInt("-999"), BigInt("0"));
    T_CHECK_EQ(BigInt("123456789") * BigInt("987654321"), BigInt("121932631112635269"));
    T_CHECK_EQ(BigInt("999999999") * BigInt("999999999"), BigInt("999999998000000001"));
    T_CHECK_EQ(BigInt("1000000000") * BigInt("1000000000"), BigInt("1000000000000000000"));

    // Divisione (/)
    T_CHECK_EQ(BigInt("21") / BigInt("3"), BigInt("7"));
    T_CHECK_EQ(BigInt("12345") / BigInt("12"), BigInt("1028"));
    T_CHECK_EQ(BigInt("999") / BigInt("10"), BigInt("99"));
    T_CHECK_EQ(BigInt("1") / BigInt("2"), BigInt("0"));
    T_CHECK_EQ(BigInt("1") / BigInt("-2"), BigInt("0"));
    T_CHECK_EQ(BigInt("0") / BigInt("7"), BigInt("0"));
    T_CHECK_EQ(BigInt("-7") / BigInt("3"), BigInt("-2"));
    T_CHECK_EQ(BigInt("7") / BigInt("-3"), BigInt("-2"));
    T_CHECK_EQ(BigInt("-7") / BigInt("-3"), BigInt("2"));
    T_CHECK_EQ(BigInt("123456789") / BigInt("1"), BigInt("123456789"));
    T_CHECK_EQ(BigInt("100") / BigInt("3"), BigInt("33"));
    T_CHECK_EQ(BigInt("1005") / BigInt("10"), BigInt("100"));
    T_CHECK_EQ(BigInt("1000") / BigInt("999"), BigInt("1"));
    T_CHECK_EQ(BigInt("10000") / BigInt("100"), BigInt("100"));
    T_CHECK_EQ(BigInt("8") / BigInt("3"), BigInt("2"));
    T_CHECK_EQ(BigInt("-8") / BigInt("3"), BigInt("-2"));
    T_CHECK_EQ(BigInt("-1") / BigInt("2"), BigInt("0"));
    T_CHECK_EQ(BigInt("-1") / BigInt("-2"), BigInt("0"));
    T_CHECK_EQ(BigInt("-19") / BigInt("-19"), BigInt("1"));
    T_CHECK_EQ(BigInt("22") / BigInt("22"), BigInt("1"));
    T_CHECK_EQ(BigInt("999999998000000001") / BigInt("999999999"), BigInt("999999999"));
    T_CHECK_EQ(BigInt("1000000000000000005") / BigInt("1000000000"), BigInt("1000000000"));
    T_CHECK_THROWS(BigInt divZero = BigInt("22") / BigInt("0"); (void)divZero;);

    // Modulo (%)
    T_CHECK_EQ(BigInt("7") % BigInt("3"), BigInt("1"));
    T_CHECK_EQ(BigInt("8") % BigInt("3"), BigInt("2"));
    T_CHECK_EQ(BigInt("21") % BigInt("3"), BigInt("0"));
    T_CHECK_EQ(BigInt("1") % BigInt("2"), BigInt("1"));
    T_CHECK_EQ(BigInt("0") % BigInt("7"), BigInt("0"));
    T_CHECK_EQ(BigInt("-7") % BigInt("3"), BigInt("-1"));
    T_CHECK_EQ(BigInt("7") % BigInt("-3"), BigInt("1"));
    T_CHECK_EQ(BigInt("-7") % BigInt("-3"), BigInt("-1"));
    T_CHECK_EQ(BigInt("12345") % BigInt("12"), BigInt("9"));
    T_CHECK_EQ(BigInt("1000000000000000005") % BigInt("1000000000"), BigInt("5"));
    T_CHECK_EQ(BigInt("-1000000000000000005") % BigInt("1000000000"), BigInt("-5"));
    T_CHECK_THROWS(BigInt modZero = BigInt("7") % BigInt("0"); (void)modZero;);

    // Operatori composti (+=, -=, *=, /=, %=) e auto-assegnamento
    BigInt c1("5"); c1 += c1; T_CHECK_EQ(c1, BigInt("10"));
    BigInt cSelfSub("42"); cSelfSub -= cSelfSub; T_CHECK_EQ(cSelfSub, BigInt("0"));
    BigInt c2("5"); c2 += BigInt("3"); T_CHECK_EQ(c2, BigInt("8"));
    BigInt c3("5"); c3 -= BigInt("8"); T_CHECK_EQ(c3, BigInt("-3"));
    BigInt c4("-4"); c4 *= BigInt("6"); T_CHECK_EQ(c4, BigInt("-24"));
    BigInt c5("20"); c5 /= BigInt("3"); T_CHECK_EQ(c5, BigInt("6"));
    BigInt c6("20"); c6 %= BigInt("3"); T_CHECK_EQ(c6, BigInt("2"));
    T_CHECK_THROWS(BigInt z1("20"); z1 /= BigInt("0"););
    T_CHECK_THROWS(BigInt z2("20"); z2 %= BigInt("0"););

    // Incremento e decremento (pre e post), inclusi bordi di BASE = 10^9
    BigInt inc1("5");
    T_CHECK_EQ(inc1++, BigInt("5"));
    T_CHECK_EQ(inc1, BigInt("6"));
    T_CHECK_EQ(++inc1, BigInt("7"));
    T_CHECK_EQ(inc1, BigInt("7"));

    BigInt dec1("5");
    T_CHECK_EQ(dec1--, BigInt("5"));
    T_CHECK_EQ(dec1, BigInt("4"));
    T_CHECK_EQ(--dec1, BigInt("3"));
    T_CHECK_EQ(dec1, BigInt("3"));

    BigInt incNeg("-1");
    T_CHECK_EQ(++incNeg, BigInt("0"));

    BigInt decZero("0");
    T_CHECK_EQ(--decZero, BigInt("-1"));

    BigInt incBoundary("999999999");
    T_CHECK_EQ(++incBoundary, BigInt("1000000000"));
    T_CHECK_EQ(--incBoundary, BigInt("999999999"));

    BigInt incMultiBoundary("999999999999999999");
    T_CHECK_EQ(++incMultiBoundary, BigInt("1000000000000000000"));
    T_CHECK_EQ(--incMultiBoundary, BigInt("999999999999999999"));
}
