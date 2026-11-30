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
    if (shift == 0 || IsZero())
    {
        return *this;
    }

    magnitude.reserve(magnitude.size() + (shift / 29) + 1);

    while (shift > 0)
    {
        const std::size_t chunk = std::min<std::size_t>(shift, SMALL_BITS);
        MulSmall(1u << chunk);
        shift -= chunk;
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
    if (shift == 0 || IsZero())
    {
        return *this;
    }

    const bool wasNegative = sign;
    bool lostBits = false;      

    while (shift > 0 && !IsZero())
    {
        const std::size_t chunk = std::min<std::size_t>(shift, SMALL_BITS);
        if (DivSmall(1u << chunk) != 0)
        {
            lostBits = true;
        }
        shift -= chunk;
    }

    if (wasNegative && lostBits)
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

    if (value.IsZero())
    {
        result.push_back(false);
        return result;
    }

    result.reserve(value.magnitude.size() * SMALL_BITS);
    BigInt tmp = value;

    while (!tmp.IsZero())
    {
        const std::uint32_t chunk = tmp.DivSmall(1u << SMALL_BITS);
        for (unsigned bit = 0; bit < SMALL_BITS; ++bit)
        {
            result.push_back(((chunk >> bit) & 1u) != 0);
        }
    }

    while (result.size() > 1 && !result.back())
    {
        result.pop_back();
    }

    return result;
}

BigInt BigInt::ToBase10(const std::vector<bool>& value)
{
    BigInt result;
    result.magnitude.reserve((value.size() / 29) + 1);

    std::size_t position = value.size();
    while (position > 0)
    {
        const std::size_t take = std::min<std::size_t>(position, SMALL_BITS);

        std::uint32_t chunk = 0;
        for (std::size_t i = 0; i < take; ++i)
        {
            chunk = (chunk << 1) | (value[position - 1 - i] ? 1u : 0u);
        }
        position -= take;

        result.MulSmall(1u << take);
        result += BigInt(static_cast<long long>(chunk));
    }

    return result;
}

std::vector<bool> BigInt::ToFixedComplementTwo(const BigInt& value, std::size_t size)
{
    if (size == 0) { throw std::domain_error("Error: Two's complement width must be greater than zero"); }
 
    bool negative = IsNegative(value);
    BigInt absoluteValue = negative ? -value : value;
    std::vector<bool> result = ToBase2(absoluteValue);
    
    if (!negative && !(absoluteValue.IsZero()) && result.size() >= size)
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