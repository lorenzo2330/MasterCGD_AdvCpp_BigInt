#include "BigInt.h"

#include <algorithm>
#include <stdexcept>


BigInt BigInt::operator+(const BigInt& other) const
{
    BigInt result = *this;
    result += other;
    return result;
}

BigInt& BigInt::operator+=(const BigInt& other)
{
    if (this->sign == other.sign)
    {
        this->magnitude = AddOnlyMagnitude(this->magnitude, other.magnitude);
    }
    else
    {
        if (CompareMagnitudeLT(this->magnitude, other.magnitude))
        {
            this->sign = other.sign;
            this->magnitude = SubtractOnlyMagnitude(other.magnitude, this->magnitude);
        }
        else
        {
            this->magnitude = SubtractOnlyMagnitude(this->magnitude, other.magnitude);
        }
    }

    this->CheckZero();
    return *this;
}

BigInt& BigInt::operator++()
{
    if (magnitude.size() == 1 && magnitude[0] == 0)
    {
        sign = false;
        magnitude[0] = 1;
        return *this;
    }

    if (!sign)
    {
        AddOneToMagnitude(magnitude);
    }
    else
    {
        SubtractOneFromMagnitude(magnitude);
        CheckZero();
    }

    return *this;
}

BigInt BigInt::operator++(int)
{
    BigInt result(*this);
    ++*this;
    return result;
}

BigInt BigInt::operator-(const BigInt& other) const
{
    BigInt result = *this;
    result -= other;
    return result;
}

BigInt& BigInt::operator-=(const BigInt& other)
{
    if (this == &other)
    {
        sign = false;
        magnitude.assign(1, 0);
        return *this;
    }

    const bool otherSign = !other.sign;

    if (this->sign == otherSign)
    {
        this->magnitude = AddOnlyMagnitude(this->magnitude, other.magnitude);
    }
    else
    {
        if (CompareMagnitudeLT(this->magnitude, other.magnitude))
        {
            this->sign = otherSign;
            this->magnitude = SubtractOnlyMagnitude(other.magnitude, this->magnitude);
        }
        else
        {
            this->magnitude = SubtractOnlyMagnitude(this->magnitude, other.magnitude);
        }
    }

    this->CheckZero();
    return *this;
}

BigInt& BigInt::operator--()
{
    if (magnitude.size() == 1 && magnitude[0] == 0)
    {
        sign = true;
        magnitude[0] = 1;
        return *this;
    }

    if (sign)
    {
        AddOneToMagnitude(magnitude);
    }
    else
    {
        SubtractOneFromMagnitude(magnitude);
        CheckZero();
    }

    return *this;
}

BigInt BigInt::operator--(int)
{
    BigInt result(*this);
    --*this;
    return result;
}

BigInt BigInt::operator*(const BigInt& other) const
{
    BigInt result;
    result.magnitude.assign(magnitude.size() + other.magnitude.size(), 0);

    for (std::size_t i = 0; i < magnitude.size(); ++i)
    {
        std::uint64_t carry = 0;
        const std::uint64_t a = this->magnitude[i];

        for (std::size_t j = 0; j < other.magnitude.size(); ++j)
        {
            const std::uint64_t product = a * other.magnitude[j] + carry + result.magnitude[i + j];
            result.magnitude[i + j] = static_cast<std::uint32_t>(product % BASE);
            carry = product / BASE;
        }

        if (carry > 0)
        {
            result.magnitude[i + other.magnitude.size()] += static_cast<std::uint32_t>(carry);
        }
    }

    //Equivalent to xor (+ (=0) if sign are equals, - (=1) if sign are different)
    result.sign = !this->sign != !other.sign;

    result.CheckZero();

    return result;
}

BigInt& BigInt::operator*=(const BigInt& other)
{
    *this = *this * other;
    return *this;
}

BigInt BigInt::operator/(const BigInt& other) const
{
    BigInt remainder;
    return DivMod(*this, other, remainder);
}

BigInt& BigInt::operator/=(const BigInt& other)
{
    BigInt remainder;
    *this = DivMod(*this, other, remainder);
    return *this;
}

BigInt BigInt::operator%(const BigInt& other) const
{
    BigInt remainder;
    DivMod(*this, other, remainder);
    return remainder;
}

BigInt& BigInt::operator%=(const BigInt& other)
{
    BigInt remainder;
    DivMod(*this, other, remainder);
    *this = std::move(remainder);
    return *this;
}

BigInt BigInt::operator-() const
{
    BigInt result = *this;
    result.sign = !result.sign;
    
    result.CheckZero();
    
    return result;
}
