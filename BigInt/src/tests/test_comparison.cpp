#include "test_common.h"

void RunComparisonTests()
{
    BigInt b1("42");
    BigInt b2("000042");
    T_CHECK(b1 == b2);
    T_CHECK(!(b1 != b2));

    BigInt b3("999");
    BigInt b4("1000");
    T_CHECK(b3 < b4);
    T_CHECK(b3 <= b4);
    T_CHECK(!(b3 > b4));
    T_CHECK(!(b3 >= b4));

    BigInt b5("142");
    BigInt b6("157");
    T_CHECK(b5 < b6);

    BigInt b7("-2");
    BigInt b8("1");
    T_CHECK(b7 < b8);
    T_CHECK(b8 > b7);

    BigInt b9("-157");
    BigInt b0("-142");
    T_CHECK(b9 < b0);

    BigInt b11("0");
    BigInt b12("-0000");
    T_CHECK(b11 == b12);
    T_CHECK(b11 <= b12);
    T_CHECK(b11 >= b12);

    BigInt b13("-500");
    BigInt b14("-4");
    T_CHECK(b13 < b14);

    BigInt b15("-4");
    BigInt b16("-4");
    T_CHECK(!(b15 < b16));
    T_CHECK(b15 <= b16);
    T_CHECK(b15 >= b16);
    T_CHECK(b15 == b16);
    T_CHECK(!(b15 != b16));

    BigInt c1("-4");
    BigInt c2("3");
    T_CHECK(!(c1 == c2));
    T_CHECK(c1 != c2);
    T_CHECK(c1 < c2);
    T_CHECK(c1 <= c2);
    T_CHECK(!(c1 > c2));
    T_CHECK(!(c1 >= c2));

    BigInt c5("4");
    BigInt c6("-4");
    T_CHECK(!(c5 == c6));
    T_CHECK(c5 != c6);
    T_CHECK(!(c5 < c6));
    T_CHECK(!(c5 <= c6));
    T_CHECK(c5 > c6);
    T_CHECK(c5 >= c6);

    // Confronti attorno ai confini di BASE (10^9) e numeri multi-limb con limb alti uguali
    T_CHECK(BigInt("999999999") < BigInt("1000000000"));
    T_CHECK(BigInt("-1000000000") < BigInt("-999999999"));
    T_CHECK(BigInt("1000000000000000001") < BigInt("1000000000000000002"));
    T_CHECK(BigInt("-1000000000000000002") < BigInt("-1000000000000000001"));
    T_CHECK(BigInt("1000000000000000001") == BigInt("0001000000000000000001"));
}
