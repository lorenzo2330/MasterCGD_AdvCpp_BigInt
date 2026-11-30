#include "test_common.h"
#include <sstream>
#include <stdexcept>

void RunProfTests()
{
    BigInt x = 569;                                 // ctor with an integer
    T_CHECK_EQ(x.ToString(), std::string("569"));

    BigInt y;                                       // default ctor
    T_CHECK_EQ(y.ToString(), std::string("0"));

    y = pow(x, 10);                                 // 569 * 569 * ... * 569 ten times
    T_CHECK_EQ(y.ToString(), std::string("3557317787532197520747154801"));
    T_CHECK_EQ(y, x.Pow(10));

    BigInt z = x;                                   // copy ctor
    T_CHECK_EQ(z, x);

    z = x;                                          // operator=
    T_CHECK_EQ(z, x);

    z += y;                                         // operator+, operator+=, -, -=, *, *=
    T_CHECK_EQ(z, x + y);
    z -= y;
    T_CHECK_EQ(z, x);
    z *= 2;
    T_CHECK_EQ(z, x * 2);

    z = y + 17;                                     // operator%, operator/, operator%=
    T_CHECK_EQ(z / y, BigInt(1));
    T_CHECK_EQ(z % y, BigInt(17));
    z %= y;
    T_CHECK_EQ(z, BigInt(17));

    z %= 5;                                         // stessi operatori con un int (conversione implicita)
    T_CHECK_EQ(z, BigInt(2));

    BigInt w("348734834853836786386736");           // ctor that takes a string
    T_CHECK_EQ(w.ToString(), std::string("348734834853836786386736"));

    const BigInt wBefore = w;                       // postincrement, preincrement
    T_CHECK_EQ(w++, wBefore);
    T_CHECK_EQ(w, wBefore + 1);
    T_CHECK_EQ(++w, wBefore + 2);

    T_CHECK(w <= y);                                // comparison: <, <=, >, >=, ==, !=
    T_CHECK(w < y);
    T_CHECK(y >= w);
    T_CHECK(y > w);
    T_CHECK(w != y);
    T_CHECK(!(w == y));
    T_CHECK(!(w > y));
    T_CHECK(!(w >= y));

    z &= x;                                         // bitwise and, or, xor... (2 & 569 == 0: il bit 1 di 569 e' spento)
    T_CHECK_EQ(z, BigInt(0));
    T_CHECK_EQ(x & 8, BigInt(8));                   // 569 = 0b1000111001
    T_CHECK_EQ(x | 2, BigInt(571));
    T_CHECK_EQ(x ^ 1, BigInt(568));
    T_CHECK_EQ(x ^ x, BigInt(0));

    std::ostringstream oss;                         // obviously streams operators...
    oss << y;
    T_CHECK_EQ(oss.str(), std::string("3557317787532197520747154801"));

    x = -y;                                         // signed/unsigned, unary operator -
    T_CHECK_EQ(x.ToString(), std::string("-3557317787532197520747154801"));

    const BigInt beforeShift = x;                   // shift operators
    x <<= 5;
    T_CHECK_EQ(x, beforeShift * 32);

    // w = pow(w, y): "this will crack your ram" -> con la guardia fallisce subito
    T_CHECK_THROWS_AS(w = pow(w, y), std::length_error);
    T_CHECK_EQ(w, wBefore + 2);                     // e w non viene toccato
}