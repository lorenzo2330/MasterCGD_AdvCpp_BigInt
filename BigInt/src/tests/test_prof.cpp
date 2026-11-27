#include "test_common.h"
#include <sstream>

void RunProfTests()
{
    BigInt x = 569; // ctor with an integer
    T_CHECK_EQ(x.ToString(), std::string("569"));

    BigInt y; // default ctor
    T_CHECK_EQ(y.ToString(), std::string("0"));

    y = x.Pow(10);
    T_CHECK_EQ(y.ToString(), std::string("3557317787532197520747154801"));

    BigInt z = x; // copy ctor
    T_CHECK(z == x);

    z = x; // operator=
    T_CHECK(z == x);

    // operator+, operator+=, -, -=, *, *=
    z += y;
    T_CHECK(z == x + y);
    z -= y;
    T_CHECK(z == x);
    z *= 2;
    T_CHECK(z == x * 2);

    // operator%, operator/, operator%=
    z = y + 17;
    T_CHECK((z / y) == 1);
    T_CHECK((z % y) == 17);
    z %= y;
    T_CHECK(z == 17);

    // same operators of above with int (implicit conversion from long long)
    z %= 5;
    T_CHECK(z == 2);

    BigInt w("348734834853836786386736"); // ctor that takes a string
    T_CHECK_EQ(w.ToString(), std::string("348734834853836786386736"));

    // postincrement, preincrement
    BigInt w_before = w;
    T_CHECK(w++ == w_before);
    T_CHECK(++w == w_before + 2);

    // comparison: <, <=, >, >=, ==, !=
    if (w <= y)
    {
        T_CHECK(w < y || w == y);
        T_CHECK(y >= w && y > w);
        T_CHECK(w != y);
    }

    // bitwise and, or, xor...
    z &= x;
    T_CHECK((z | x) == x);
    T_CHECK((x ^ x) == 0);

    // obviously streams operators...
    std::ostringstream oss;
    oss << y;
    T_CHECK_EQ(oss.str(), std::string("3557317787532197520747154801"));
    std::cout << y << '\n';

    // signed/unsigned, unary operator -
    x = -y;
    T_CHECK_EQ(x.ToString(), std::string("-3557317787532197520747154801"));

    // shift operators
    BigInt before_shift = x;
    x <<= 5;
    T_CHECK(x == before_shift * 32);

    // w = pow(w, y); // ok, this will crack your ram.
}
