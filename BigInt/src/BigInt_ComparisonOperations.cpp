#include "BigInt.h"

bool operator==(const BigInt& lhs, const BigInt& rhs)
{
    return lhs.sign == rhs.sign && lhs.magnitude == rhs.magnitude;
}

bool operator<(const BigInt& lhs, const BigInt& rhs)
{
    if (lhs.sign != rhs.sign) { return lhs.sign; }

    return lhs.sign ? BigInt::CompareMagnitudeLT(rhs.magnitude, lhs.magnitude)
                    : BigInt::CompareMagnitudeLT(lhs.magnitude, rhs.magnitude);
}

bool operator!=(const BigInt& lhs, const BigInt& rhs) { return !(lhs == rhs); }
bool operator<=(const BigInt& lhs, const BigInt& rhs) { return !(rhs < lhs); }
bool operator>(const BigInt& lhs, const BigInt& rhs)  { return rhs < lhs; }
bool operator>=(const BigInt& lhs, const BigInt& rhs) { return !(lhs < rhs); }