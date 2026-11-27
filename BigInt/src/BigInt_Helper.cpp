#include "BigInt.h"


bool BigInt::CompareMagnitudeLT(const std::vector<unsigned char>& first, const std::vector<unsigned char>& second)
{
    if (first.size() != second.size())
    {
        return first.size() < second.size(); 
    }
    
    for (std::size_t i = first.size(); i > 0; --i)
    {
        if (first[i-1] < second[i-1]) { return true; }
        if (first[i-1] > second[i-1]) { return false; }
    }
    return false;
}

std::vector<unsigned char> BigInt::AddOnlyMagnitude(const std::vector<unsigned char>& m1, const std::vector<unsigned char>& m2)
{
    std::vector<unsigned char> result;
    
    std::size_t i = 0;
    std::size_t j = 0;
    std::size_t carry = 0;
        
    while (i < m1.size() || j < m2.size() || carry > 0)
    {
        std::size_t first = i < m1.size() ? m1[i] : 0;
        std::size_t second = j < m2.size() ? m2[j] : 0;
        
        result.push_back((first + second + carry) % 10);
        carry = (first + second + carry) > 9 ? 1 : 0;
        i++; j++;
    }
    
    return result;
}

std::vector<unsigned char> BigInt::SubtractOnlyMagnitude(const std::vector<unsigned char>& greater, const std::vector<unsigned char>& lower)
{
    std::vector<unsigned char> result;
    
    std::size_t i = 0;
    std::size_t j = 0;
    bool borrow = false;
    
    while (i < greater.size() || j < lower.size())
    {
        std::size_t first = i < greater.size() ? greater[i] : 0;
        std::size_t second = j < lower.size() ? lower[j] : 0;
        
        if (borrow)
        {
            if (first > 0)
            {
                borrow = false;
            }
            else
            {
                first += 10;
                borrow = true;
            }
            first--; 
        }
        
        if (first < second)
        {
            first += 10;
            borrow = true;
        }
        
        result.push_back(first - second);
        
        i++;
        j++;
    }
    
    return result;
}

unsigned char BigInt::BasicDivision(BigInt dividend, const BigInt& divisor, BigInt& carry)
{
    unsigned char result = 0;
    
    while (!CompareMagnitudeLT(dividend.magnitude, divisor.magnitude))  //== while(dividend >= divisor)
    {
        dividend.magnitude = SubtractOnlyMagnitude(dividend.magnitude, divisor.magnitude);
        dividend.CheckZero();
        result++;
    }
    
    carry = dividend;
    
    return result;
}

void BigInt::SameSize(std::vector<bool>& first, std::vector<bool>& second)
{
    while (first.size() != second.size())
    {
        if (first.size() < second.size())
        {
            first.push_back(false);
        }
        else
        {
            second.push_back(false);
        }
    }
}


BigInt BigInt::Pow(std::size_t exponent) const
{
    BigInt result("1");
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

    BigInt result("1");
    BigInt base = *this;
    BigInt exp = exponent;
    const BigInt zero("0");

    while (exp > zero)
    {
        if (!exp.IsEven())
        {
            result *= base;
        }

        exp.Halve();

        if (exp > zero)
        {
            base *= base;
        }
    }

    return result;
}

BigInt BigInt::PowerOfTwo(std::size_t number)
{
    return BigInt("2").Pow(number);
}

void BigInt::Halve()
{
    if (magnitude.empty() || (*this == BigInt("0")))
    {
        sign = false;
        magnitude.assign(1, 0);
        return;
    }

    unsigned int carry = 0;
    for (std::size_t i = magnitude.size(); i > 0; --i)
    {
        const std::size_t idx = i - 1;
        const unsigned int current = carry * 10 + static_cast<unsigned int>(magnitude[idx]);
        magnitude[idx] = static_cast<unsigned char>(current / 2);
        carry = current % 2;
    }

    while (magnitude.size() > 1 && magnitude.back() == 0)
    {
        magnitude.pop_back();
    }

    CheckZero();
}

BigInt BigInt::Abs(const BigInt& value)
{
    return IsNegative(value) ? -value : value;
}

std::size_t BigInt::DigitCount() const { return magnitude.size(); }

unsigned int BigInt::Digit(std::size_t position) const
{
    if (position >= magnitude.size()) { throw std::out_of_range("BigInt::Digit: position out of range"); }
    return magnitude[position];
}


bool BigInt::IsEven() const
{
    if (magnitude.empty())
    {
        return true;
    }
    return (magnitude[0] % 2) == 0;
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
