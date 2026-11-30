#include "test_common.h"
#include <limits>
#include <random>
#include <string>
#include <type_traits>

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

    // Divisione con divisore a un solo limb (percorso DivSmall) su dividendi multi-limb
    T_CHECK_EQ(BigInt("123456789012345678901234567890") / BigInt("1"), BigInt("123456789012345678901234567890"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") / BigInt("7"), BigInt("17636684144620811271604938270"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") / BigInt("999999999"), BigInt("123456789135802468037"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") % BigInt("999999999"), BigInt("37035927"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") / BigInt("1000000"), BigInt("123456789012345678901234"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") % BigInt("1000000"), BigInt("567890"));
    T_CHECK_EQ(BigInt("-123456789012345678901234567890") / BigInt("999999999"), BigInt("-123456789135802468037"));
    T_CHECK_EQ(BigInt("-123456789012345678901234567890") % BigInt("999999999"), BigInt("-37035927"));
    T_CHECK_EQ(BigInt("-123456789012345678901234567890") / BigInt("-1000000"), BigInt("123456789012345678901234"));
    T_CHECK_EQ(BigInt("-123456789012345678901234567890") % BigInt("-1000000"), BigInt("-567890"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") / BigInt("-999999999"), BigInt("-123456789135802468037"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") % BigInt("-999999999"), BigInt("37035927"));
    {
        std::mt19937_64 rng(2024);
        for (int i = 0; i < 200; ++i)
        {
            std::string digits(1 + rng() % 60, '0');
            for (char& c : digits) { c = static_cast<char>('0' + rng() % 10); }
            BigInt a(digits);
            if (rng() % 2) { a = -a; }
            BigInt d(static_cast<long long>(1 + rng() % 999999999));
            T_CHECK_EQ((a / d) * d + a % d, a);
            T_CHECK(BigInt(0) <= (a % d) * (a < BigInt(0) ? BigInt(-1) : BigInt(1)));
            T_CHECK((a % d) * (a < BigInt(0) ? BigInt(-1) : BigInt(1)) < d);
        }
    }

    // Prodotto di due numeri a 20 cifre
    T_CHECK_EQ(BigInt("12345678901234567890") * BigInt("98765432109876543210"),
               BigInt("1219326311370217952237463801111263526900"));

    // Operatori simmetrici: l'int puo' stare anche a sinistra ("do as ints do")
    {
        const BigInt six(6);
        T_CHECK_EQ(5 + six, BigInt(11));
        T_CHECK_EQ(5 - six, BigInt(-1));
        T_CHECK_EQ(5 * six, BigInt(30));
        T_CHECK_EQ(100 / six, BigInt(16));
        T_CHECK_EQ(100 % six, BigInt(4));
        T_CHECK_EQ(six + 5, BigInt(11));
        T_CHECK_EQ(six - 5, BigInt(1));
        T_CHECK_EQ(six * 5, BigInt(30));
        T_CHECK_EQ(six / 4, BigInt(1));
        T_CHECK_EQ(six % 4, BigInt(2));

        T_CHECK(6 == six);
        T_CHECK(5 != six);
        T_CHECK(5 < six);
        T_CHECK(6 <= six);
        T_CHECK(7 > six);
        T_CHECK(6 >= six);
        T_CHECK(!(0 == six));

        T_CHECK_EQ(12 & six, BigInt(4));
        T_CHECK_EQ(1 | six, BigInt(7));
        T_CHECK_EQ(3 ^ six, BigInt(5));

        T_CHECK_EQ(+BigInt(-5), BigInt(-5));
        T_CHECK_EQ(+BigInt(5), BigInt(5));
    }

    // Catene di operatori e temporanei (il primo operando e' preso per valore)
    T_CHECK_EQ(BigInt(1) + BigInt(2) + BigInt(3) + 4, BigInt(10));
    T_CHECK_EQ(BigInt(2) * BigInt(3) * BigInt(4) - 4, BigInt(20));
    BigInt operand(10);
    const BigInt sum = operand + operand;                 // lo stesso oggetto da entrambi i lati
    T_CHECK_EQ(sum, BigInt(20));
    T_CHECK_EQ(operand, BigInt(10));                      // il primo operando non viene modificato
    BigInt selfMul(12); selfMul *= selfMul; T_CHECK_EQ(selfMul, BigInt(144));

    // Conversione a bool: esplicita, vale nei contesti condizionali
    static_assert(!std::is_convertible<BigInt, bool>::value, "operator bool deve essere explicit");
    static_assert(std::is_constructible<bool, BigInt>::value, "static_cast<bool> deve compilare");
    T_CHECK(static_cast<bool>(BigInt(3)));
    T_CHECK(static_cast<bool>(BigInt(-3)));
    T_CHECK(!BigInt(0));
    T_CHECK(!BigInt("-0"));
    {
        int taken = 0;
        if (BigInt("1000000000000")) { ++taken; }
        if (BigInt(0)) { ++taken; }
        T_CHECK_EQ(taken, 1);
    }

    // Divisione con divisore a un solo limb (percorso DivSmall) su dividendi multi-limb
    T_CHECK_EQ(BigInt("123456789012345678901234567890") / BigInt("1"), BigInt("123456789012345678901234567890"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") / BigInt("7"), BigInt("17636684144620811271604938270"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") / BigInt("999999999"), BigInt("123456789135802468037"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") % BigInt("999999999"), BigInt("37035927"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") / BigInt("1000000"), BigInt("123456789012345678901234"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") % BigInt("1000000"), BigInt("567890"));
    T_CHECK_EQ(BigInt("-123456789012345678901234567890") / BigInt("999999999"), BigInt("-123456789135802468037"));
    T_CHECK_EQ(BigInt("-123456789012345678901234567890") % BigInt("999999999"), BigInt("-37035927"));
    T_CHECK_EQ(BigInt("-123456789012345678901234567890") / BigInt("-1000000"), BigInt("123456789012345678901234"));
    T_CHECK_EQ(BigInt("-123456789012345678901234567890") % BigInt("-1000000"), BigInt("-567890"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") / BigInt("-999999999"), BigInt("-123456789135802468037"));
    T_CHECK_EQ(BigInt("123456789012345678901234567890") % BigInt("-999999999"), BigInt("37035927"));
    {
        std::mt19937_64 rng(2024);
        for (int i = 0; i < 200; ++i)
        {
            std::string digits(1 + rng() % 60, '0');
            for (char& c : digits) { c = static_cast<char>('0' + rng() % 10); }
            BigInt a(digits);
            if (rng() % 2) { a = -a; }
            const BigInt d(static_cast<long long>(1 + rng() % 999999999));
            const BigInt remainder = a % d;
            const BigInt absRemainder = remainder < 0 ? -remainder : remainder;

            T_CHECK_EQ((a / d) * d + remainder, a);
            T_CHECK(absRemainder < d);
            T_CHECK(remainder == 0 || (remainder < 0) == (a < 0));   // segno del dividendo
        }
    }

    // pow libera e guardia su risultati troppo grandi
    T_CHECK_EQ(pow(BigInt("569"), BigInt("10")), BigInt("3557317787532197520747154801"));
    T_CHECK_EQ(pow(BigInt("2"), BigInt("100")), BigInt("1267650600228229401496703205376"));
    T_CHECK_EQ(pow(BigInt("569"), 10), BigInt("569").Pow(10));
    T_CHECK_EQ(pow(BigInt("7"), BigInt("0")), BigInt("1"));
    T_CHECK_EQ(pow(BigInt("0"), BigInt("0")), BigInt("1"));
    T_CHECK_EQ(pow(BigInt("-2"), BigInt("5")), BigInt("-32"));
    T_CHECK_THROWS_AS(pow(BigInt("2"), BigInt("-1")), std::domain_error);

    // Caso della consegna: w = pow(w, y) deve fallire subito, non bloccarsi
    T_CHECK_THROWS_AS(pow(BigInt("348734834853836786386736"), BigInt("3557317787532197520747154801")), std::length_error);
    T_CHECK_THROWS_AS(BigInt(10).Pow(BigInt::MaxPowDigits + 1), std::length_error);
    T_CHECK_THROWS_AS(BigInt(2).Pow(std::numeric_limits<std::size_t>::max()), std::length_error);
    T_CHECK_THROWS_AS(pow(BigInt("2"), BigInt("1000000000000000000")), std::length_error);   // esponente a 3 limb

    // Basi 0, 1, -1 non sono mai limitate, qualunque sia l'esponente
    const BigInt hugeOdd("3557317787532197520747154801");
    const BigInt hugeEven("3557317787532197520747154800");
    T_CHECK_EQ(pow(BigInt("1"), hugeOdd), BigInt("1"));
    T_CHECK_EQ(pow(BigInt("0"), hugeOdd), BigInt("0"));
    T_CHECK_EQ(pow(BigInt("-1"), hugeOdd), BigInt("-1"));
    T_CHECK_EQ(pow(BigInt("-1"), hugeEven), BigInt("1"));
}