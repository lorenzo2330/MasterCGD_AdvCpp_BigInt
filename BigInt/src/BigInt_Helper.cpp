#include "BigInt.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>


bool BigInt::CompareMagnitudeLT(const std::vector<std::uint32_t>& first, const std::vector<std::uint32_t>& second)
{
    if (first.size() != second.size())
    {
        return first.size() < second.size(); 
    }
    
    for (std::size_t i = first.size(); i > 0; --i)
    {
        if (first[i - 1] < second[i - 1]) { return true; }
        if (first[i - 1] > second[i - 1]) { return false; }
    }
    return false;
}

std::vector<std::uint32_t> BigInt::AddOnlyMagnitude(const std::vector<std::uint32_t>& m1, const std::vector<std::uint32_t>& m2)
{
    std::vector<std::uint32_t> result;
    result.reserve(std::max(m1.size(), m2.size()) + 1);
    
    std::size_t i = 0;
    std::size_t j = 0;
    std::uint64_t carry = 0;
        
    while (i < m1.size() || j < m2.size() || carry > 0)
    {
        const std::uint64_t first = i < m1.size() ? m1[i] : 0;
        const std::uint64_t second = j < m2.size() ? m2[j] : 0;
        
        const std::uint64_t sum = first + second + carry;
        result.push_back(static_cast<std::uint32_t>(sum % BASE));
        carry = sum / BASE;
        ++i;
        ++j;
    }
    
    return result;
}

std::vector<std::uint32_t> BigInt::SubtractOnlyMagnitude(const std::vector<std::uint32_t>& greater, const std::vector<std::uint32_t>& lower)
{
    std::vector<std::uint32_t> result;
    result.reserve(greater.size());
    
    std::size_t i = 0;
    std::size_t j = 0;
    std::int64_t borrow = 0;
    
    while (i < greater.size() || j < lower.size())
    {
        std::int64_t diff = static_cast<std::int64_t>(i < greater.size() ? greater[i] : 0)
                          - static_cast<std::int64_t>(j < lower.size() ? lower[j] : 0)
                          - borrow;

        if (diff < 0)
        {
            diff += static_cast<std::int64_t>(BASE);
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }
        
        result.push_back(static_cast<std::uint32_t>(diff));
        
        ++i;
        ++j;
    }
    
    return result;
}

void BigInt::AddOneToMagnitude(std::vector<std::uint32_t>& mag)
{
    std::uint32_t carry = 1;
    for (std::size_t i = 0; i < mag.size() && carry > 0; ++i)
    {
        const std::uint32_t sum = mag[i] + carry;
        if (sum >= BASE)
        {
            mag[i] = sum - BASE;
            carry = 1;
        }
        else
        {
            mag[i] = sum;
            carry = 0;
        }
    }

    if (carry > 0)
    {
        mag.push_back(1);
    }
}

void BigInt::SubtractOneFromMagnitude(std::vector<std::uint32_t>& mag)
{
    for (std::size_t i = 0; i < mag.size(); ++i)
    {
        if (mag[i] > 0)
        {
            --mag[i];
            break;
        }
        mag[i] = BASE - 1;
    }
}

std::uint32_t BigInt::BasicDivision(BigInt& dividend, const BigInt& divisor)
{
    if (CompareMagnitudeLT(dividend.magnitude, divisor.magnitude))
    {
        return 0;
    }

    std::vector<std::uint32_t> multiples[30];
    multiples[0] = divisor.magnitude;
    int maxBit = 0;

    while (maxBit + 1 < 30)
    {
        std::vector<std::uint32_t> next = AddOnlyMagnitude(multiples[maxBit], multiples[maxBit]);
        if (CompareMagnitudeLT(dividend.magnitude, next))
        {
            break;
        }
        ++maxBit;
        multiples[maxBit] = std::move(next);
    }

    std::uint32_t result = 0;
    for (int k = maxBit; k >= 0; --k)
    {
        if (!CompareMagnitudeLT(dividend.magnitude, multiples[k]))
        {
            dividend.magnitude = SubtractOnlyMagnitude(dividend.magnitude, multiples[k]);
            dividend.CheckZero();
            result |= (1u << k);
        }
    }

    return result;
}

BigInt BigInt::DivMod(const BigInt& dividend, const BigInt& divisor, BigInt& remainder)
{
    if (divisor.IsZero())
    {
        throw std::domain_error("Error: Division by zero");
    }

    if (divisor.magnitude.size() == 1)
    {
        BigInt quotient = dividend;
        const std::uint32_t rest = quotient.DivSmall(divisor.magnitude[0]);
        quotient.sign = !dividend.sign != !divisor.sign;
        quotient.CheckZero();

        remainder = BigInt(static_cast<long long>(rest));
        remainder.sign = dividend.sign;
        remainder.CheckZero();

        return quotient;
    }

    BigInt quotient;
    quotient.magnitude.clear();
    quotient.magnitude.reserve(dividend.magnitude.size());

    BigInt current;
    current.sign = false;
    current.magnitude.assign(1, 0);
    current.magnitude.reserve(dividend.magnitude.size());

    for (std::size_t i = dividend.magnitude.size(); i > 0; --i)
    {
        if (!current.IsZero())
        {
            current.magnitude.insert(current.magnitude.begin(), 0);
        }
        current.magnitude[0] = dividend.magnitude[i - 1];

        quotient.magnitude.push_back(BasicDivision(current, divisor));
    }

    std::reverse(quotient.magnitude.begin(), quotient.magnitude.end());
    quotient.sign = !dividend.sign != !divisor.sign;
    quotient.CheckZero();

    remainder = std::move(current);
    remainder.sign = dividend.sign;
    remainder.CheckZero();

    return quotient;
}

void BigInt::SameSize(std::vector<bool>& first, std::vector<bool>& second)
{
    const std::size_t maxSize = std::max(first.size(), second.size());
    first.resize(maxSize, false);
    second.resize(maxSize, false);
}


BigInt BigInt::Pow(std::size_t exponent) const
{
    if (exponent == 0) { return BigInt(1); }

    BigInt unit;
    if (PowOfUnit((exponent & 1u) != 0, unit)) { return unit; }

    const long double estimatedDigits = static_cast<long double>(exponent) * Log10Approx();
    if (estimatedDigits > static_cast<long double>(MaxPowDigits))
    {
        throw std::length_error("Error: BigInt::Pow result exceeds MaxPowDigits digits");
    }

    BigInt result(1);
    BigInt base = *this;

    while (exponent > 0)
    {
        if (exponent & 1) { result *= base; }

        exponent >>= 1;

        if (exponent > 0) { base *= base; }
    }

    return result; 
}

BigInt BigInt::Pow(const BigInt& exponent) const
{
    if (IsNegative(exponent))
    {
        throw std::domain_error("Error: Negative exponent in BigInt::Pow");
    }

    if (exponent.IsZero()) { return BigInt(1); }

    BigInt unit;
    if (PowOfUnit(!exponent.IsEven(), unit)) { return unit; }

    if (exponent.magnitude.size() > 2)
    {
        throw std::length_error("Error: BigInt::Pow exponent too large");
    }

    std::uint64_t small = exponent.magnitude[0];
    if (exponent.magnitude.size() == 2)
    {
        small += static_cast<std::uint64_t>(exponent.magnitude[1]) * BASE;
    }

    if (small > std::numeric_limits<std::size_t>::max())
    {
        throw std::length_error("Error: BigInt::Pow exponent too large");
    }

    return Pow(static_cast<std::size_t>(small));
}

bool BigInt::PowOfUnit(bool oddExponent, BigInt& result) const
{
    if (magnitude.size() != 1 || magnitude[0] > 1) { return false; }

    if (IsZero())
    {
        result = BigInt();
    }
    else
    {
        result = (sign && oddExponent) ? BigInt(-1) : BigInt(1);
    }
    return true;
}

double BigInt::Log10Approx() const
{
    double top = magnitude.back();
    if (magnitude.size() > 1)
    {
        top += magnitude[magnitude.size() - 2] / static_cast<double>(BASE);
    }
    return std::log10(top) + static_cast<double>((magnitude.size() - 1) * BASE_DIGITS);
}

BigInt BigInt::PowerOfTwo(std::size_t number)
{
    BigInt result(1);
    result <<= number;
    return result;
}

void BigInt::MulSmall(std::uint32_t factor)
{
    std::uint64_t carry = 0;
    for (std::size_t i = 0; i < magnitude.size(); ++i)
    {
        const std::uint64_t current = static_cast<std::uint64_t>(magnitude[i]) * factor + carry;
        magnitude[i] = static_cast<std::uint32_t>(current % BASE);
        carry = current / BASE;
    }

    while (carry > 0)
    {
        magnitude.push_back(static_cast<std::uint32_t>(carry % BASE));
        carry /= BASE;
    }
}

std::uint32_t BigInt::DivSmall(std::uint32_t divisor)
{
    std::uint64_t rest = 0;
    for (std::size_t i = magnitude.size(); i > 0; --i)
    {
        const std::uint64_t current = rest * BASE + magnitude[i - 1];
        magnitude[i - 1] = static_cast<std::uint32_t>(current / divisor);
        rest = current % divisor;
    }

    CheckZero();
    return static_cast<std::uint32_t>(rest);
}

BigInt BigInt::Abs(const BigInt& value)
{
    return IsNegative(value) ? -value : value;
}

std::size_t BigInt::DigitCount() const
{
    if (magnitude.empty())
    {
        return 0;
    }

    std::size_t count = (magnitude.size() - 1) * BASE_DIGITS;
    std::uint32_t top = magnitude.back();
    do
    {
        ++count;
        top /= 10u;
    } while (top > 0);

    return count;
}

unsigned int BigInt::Digit(std::size_t position) const
{
    const std::size_t limbIndex = position / BASE_DIGITS;
    const std::size_t digitOffset = position % BASE_DIGITS;

    if (limbIndex >= magnitude.size())
    {
        throw std::out_of_range("BigInt::Digit: position out of range");
    }

    std::uint32_t value = magnitude[limbIndex];
    for (std::size_t i = 0; i < digitOffset; ++i)
    {
        value /= 10u;
    }

    if (limbIndex == magnitude.size() - 1 && digitOffset > 0 && value == 0)
    {
        throw std::out_of_range("BigInt::Digit: position out of range");
    }

    return value % 10u;
}


bool BigInt::IsZero() const
{
    return magnitude.size() == 1 && magnitude[0] == 0;
}

bool BigInt::IsEven() const
{
    if (magnitude.empty())
    {
        return true;
    }
    return (magnitude[0] % 2u) == 0;
}

bool BigInt::IsNegative(const BigInt& value)
{
    return value.sign;
}

void BigInt::CheckZero()
{
    while (magnitude.size() > 1 && magnitude.back() == 0) { magnitude.pop_back(); }
    
    if (magnitude.size() == 1 && magnitude[0] == 0) { sign = false; }
}