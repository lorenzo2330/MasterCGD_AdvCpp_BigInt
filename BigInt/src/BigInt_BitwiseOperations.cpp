#include "BigInt.h"

#include <algorithm>
#include <stdexcept>

BigInt BigInt::operator&(const BigInt& other) const
{
    BigInt result = *this;
    result &= other;
    return result;
}

BigInt& BigInt::operator&=(const BigInt& other)
{
    const std::size_t sizeFirst = ToBase2(IsNegative(*this) ? -(*this) : *this).size() + 1;
    const std::size_t sizeSecond = ToBase2(IsNegative(other) ? -other : other).size() + 1;
    const std::size_t width = std::max(sizeFirst, sizeSecond);

    const std::vector<bool> first = ToFixedComplementTwo(*this, width);
    const std::vector<bool> second = ToFixedComplementTwo(other, width);

    std::vector<bool> result;
    result.reserve(width);

    for (std::size_t i = 0; i < width; ++i)
    {
        result.push_back(first[i] && second[i]);
    }

    *this = FromFixedComplementTwo(result);
    return *this;
}

BigInt BigInt::operator|(const BigInt& other) const
{
    BigInt result = *this;
    result |= other;
    return result;
}

BigInt& BigInt::operator|=(const BigInt& other)
{
    const std::size_t sizeFirst = ToBase2(IsNegative(*this) ? -(*this) : *this).size() + 1;
    const std::size_t sizeSecond = ToBase2(IsNegative(other) ? -other : other).size() + 1;
    const std::size_t width = std::max(sizeFirst, sizeSecond);

    const std::vector<bool> first = ToFixedComplementTwo(*this, width);
    const std::vector<bool> second = ToFixedComplementTwo(other, width);

    std::vector<bool> result;
    result.reserve(width);

    for (std::size_t i = 0; i < width; ++i)
    {
        result.push_back(first[i] || second[i]);
    }

    *this = FromFixedComplementTwo(result);
    return *this;
}

BigInt BigInt::operator^(const BigInt& other) const
{
    BigInt result = *this;
    result ^= other;
    return result;
}

BigInt& BigInt::operator^=(const BigInt& other)
{
    const std::size_t sizeFirst = ToBase2(IsNegative(*this) ? -(*this) : *this).size() + 1;
    const std::size_t sizeSecond = ToBase2(IsNegative(other) ? -other : other).size() + 1;
    const std::size_t width = std::max(sizeFirst, sizeSecond);

    const std::vector<bool> first = ToFixedComplementTwo(*this, width);
    const std::vector<bool> second = ToFixedComplementTwo(other, width);

    std::vector<bool> result;
    result.reserve(width);

    for (std::size_t i = 0; i < width; ++i)
    {
        result.push_back(first[i] != second[i]);
    }

    *this = FromFixedComplementTwo(result);
    return *this;
}

BigInt BigInt::operator~() const
{
    BigInt result = -(*this);
    --result;
    return result;
}

BigInt BigInt::operator<<(std::size_t shift) const
{
    BigInt result = *this;
    result <<= shift;
    return result;
}

BigInt& BigInt::operator<<=(std::size_t shift)
{
    if (shift == 0 || (magnitude.size() == 1 && magnitude[0] == 0))
    {
        return *this;
    }

    magnitude.reserve(magnitude.size() + (shift / 29) + 1);

    for (std::size_t i = 0; i < shift; ++i)
    {
        Double();
    }

    return *this;
}

BigInt BigInt::operator>>(std::size_t shift) const
{
    BigInt result = *this;
    result >>= shift;
    return result;
}

BigInt& BigInt::operator>>=(std::size_t shift)
{
    if (shift == 0 || (magnitude.size() == 1 && magnitude[0] == 0))
    {
        return *this;
    }

    bool hadRemainder = false;
    const bool wasNegative = sign;

    for (std::size_t i = 0; i < shift; ++i)
    {
        if (magnitude.size() == 1 && magnitude[0] == 0)
        {
            break;
        }

        if (!IsEven())
        {
            hadRemainder = true;
        }

        Halve();
    }

    if (wasNegative && hadRemainder)
    {
        --(*this);
    }

    return *this;
}

std::vector<bool> BigInt::ToBase2(const BigInt& value)
{
    if (IsNegative(value))
    {
        throw std::domain_error("Error: Negative conversion");
    }

    std::vector<bool> result;

    if (value.magnitude.size() == 1 && value.magnitude[0] == 0)
    {
        result.push_back(false);
        return result;
    }

    result.reserve(value.magnitude.size() * 30);
    BigInt tmp = value;

    while (!(tmp.magnitude.size() == 1 && tmp.magnitude[0] == 0))
    {
        result.push_back(!tmp.IsEven());
        tmp.Halve();
    }

    return result;
}

BigInt BigInt::ToBase10(const std::vector<bool>& value)
{
    BigInt result;
    result.magnitude.reserve((value.size() / 29) + 1);

    for (std::size_t i = value.size(); i > 0; --i)
    {
        result.Double();
        if (value[i - 1])
        {
            ++result;
        }
    }

    return result;
}

std::vector<bool> BigInt::ToFixedComplementTwo(const BigInt& value, std::size_t size)
{
    if (size == 0) { throw std::domain_error("Error: Two's complement width must be greater than zero"); }
 
    bool negative = IsNegative(value);
    BigInt absoluteValue = negative ? -value : value;
    std::vector<bool> result = ToBase2(absoluteValue);
    
    if (!negative && !(absoluteValue.magnitude.size() == 1 && absoluteValue.magnitude[0] == 0) && result.size() >= size)
    {
        throw std::domain_error("Error: Positive value does not fit in signed width"); 
    }
    
    if (negative)
    {
        if (result.size() > size)
        {
            throw std::invalid_argument("Error: Negative value does not fit in signed width");
        }
        
        if (result.size() == size)
        {
            bool isMinimumSignedValue = result.back();

            for (std::size_t i = 0; i < size - 1; ++i)
            {
                if (result[i])
                {
                    isMinimumSignedValue = false;
                    break;
                }
            }

            if (!isMinimumSignedValue)
            {
                throw std::invalid_argument("Error: Negative value does not fit in signed width");
            }
        }
    }

    result.reserve(size);
    while (result.size() < size) { result.push_back(false); } 
    
    if (!negative)
    {
        return result;
    }

    for (std::size_t i = 0; i < size; ++i)
    {
        result[i] = !result[i];
    }

    bool carry = true;

    for (std::size_t i = 0; i < size && carry; ++i)
    {
        if (!result[i])
        {
            result[i] = true;
            carry = false;
        }
        else
        {
            result[i] = false;
        }
    }

    return result;
}

BigInt BigInt::FromFixedComplementTwo(const std::vector<bool>& bits)
{
    if (bits.empty())
    {
        throw std::invalid_argument("Error: Two's complement vector cannot be empty");
    }

    if (!bits.back())
    {
        return ToBase10(bits);
    }

    std::vector<bool> magnitude = bits;

    for (std::size_t i = 0; i < magnitude.size(); ++i)
    {
        magnitude[i] = !magnitude[i];
    }

    bool carry = true;

    for (std::size_t i = 0; i < magnitude.size() && carry; ++i)
    {
        if (!magnitude[i])
        {
            magnitude[i] = true;
            carry = false;
        }
        else
        {
            magnitude[i] = false;
        }
    }

    return -ToBase10(magnitude);
}
