#include "BigInt.h"

#include <stdexcept>

BigInt BigInt::operator&(const BigInt& other) const
{
    const std::size_t sizeFirst = ToBase2(IsNegative(*this) ? -(*this) : *this).size() + 1;
    const std::size_t sizeSecond = ToBase2(IsNegative(other) ? -other : other).size() + 1;
    const std::size_t width = std::max(sizeFirst, sizeSecond);
    
    const std::vector<bool> first = ToFixedComplementTwo(*this, width);
    const std::vector<bool> second = ToFixedComplementTwo(other, width);
    
    std::vector<bool> result;
    
    for (unsigned int i = 0; i < width; i++)
    {
        result.push_back(first[i] && second[i]);
    }
    
    return FromFixedComplementTwo(result);
}

BigInt& BigInt::operator&=(const BigInt& other)
{
    *this = *this & other;
    return *this;
}

BigInt BigInt::operator|(const BigInt& other) const
{
    const std::size_t sizeFirst = ToBase2(IsNegative(*this) ? -(*this) : *this).size() + 1;
    const std::size_t sizeSecond = ToBase2(IsNegative(other) ? -other : other).size() + 1;
    const std::size_t width = std::max(sizeFirst, sizeSecond);
    
    const std::vector<bool> first = ToFixedComplementTwo(*this, width);
    const std::vector<bool> second = ToFixedComplementTwo(other, width);
    
    std::vector<bool> result;
    
    for (std::size_t i = 0; i < width; ++i)
    {
        result.push_back(first[i] || second[i]);
    }
    
    return FromFixedComplementTwo(result);
}

BigInt& BigInt::operator|=(const BigInt& other)
{
    *this = *this | other;
    return *this;
}

BigInt BigInt::operator^(const BigInt& other) const
{
    const std::size_t sizeFirst = ToBase2(IsNegative(*this) ? -(*this) : *this).size() + 1;
    const std::size_t sizeSecond = ToBase2(IsNegative(other) ? -other : other).size() + 1;
    const std::size_t width = std::max(sizeFirst, sizeSecond);
    
    const std::vector<bool> first = ToFixedComplementTwo(*this, width);
    const std::vector<bool> second = ToFixedComplementTwo(other, width);
    
    std::vector<bool> result;
    
    for (std::size_t i = 0; i < width; ++i)
    {
        result.push_back(first[i] != second[i]);
    }
    
    return FromFixedComplementTwo(result);
}

BigInt& BigInt::operator^=(const BigInt& other)
{
    *this = *this ^ other;
    return *this;
}

BigInt BigInt::operator~() const
{
    return -(*this) - BigInt("1");
}

BigInt BigInt::operator<<(std::size_t shift) const
{
    return (*this * PowerOfTwo(shift));
}

BigInt& BigInt::operator<<=(std::size_t shift)
{
    *this = *this << shift;
    return *this;
}

BigInt BigInt::operator>>(std::size_t shift) const
{
    BigInt divisor = PowerOfTwo(shift);
    BigInt quotient = *this / divisor;
    BigInt remainder = *this % divisor;
    
    if (IsNegative(*this) && (remainder != BigInt("0")))
    {
        quotient -= BigInt("1");
    }
    
    return quotient;
}

BigInt& BigInt::operator>>=(std::size_t shift)
{
    *this = *this >> shift;
    return *this;
}

std::vector<bool> BigInt::ToBase2(const BigInt& value)
{
    if (IsNegative(value))
    {
        throw std::domain_error("Error: Negative conversion");
    }
    
    std::vector<bool> result;
    BigInt zero;
    
    if (value == zero)
    {
        result.push_back(false);
        return result;
    }
    
    BigInt divisor = BigInt("2");
    
    BigInt tmp = value;
    
    while (tmp != zero)
    {
        result.push_back(tmp % divisor != zero);
        tmp /= divisor;
    }
    
    return result;
}

BigInt BigInt::ToBase10(const std::vector<bool>& value)
{
    BigInt result;
    BigInt multiplier("1");
    
    for (unsigned int i = 0; i < value.size(); ++i) 
    {
        if (value[i])
        {
            result += multiplier;
        }
        multiplier *= BigInt("2");
    }
    
    return result;
}

std::vector<bool> BigInt::ToFixedComplementTwo(const BigInt& value, std::size_t size)
{
    if (size == 0) { throw std::domain_error("Error: Two's complement width must be greater than zero"); }
 
    bool negative = IsNegative(value);
    BigInt absoluteValue = negative ? -value : value;
    std::vector<bool> result = ToBase2(absoluteValue);
    
    if (!negative && absoluteValue != BigInt("0") && result.size() >= size)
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

