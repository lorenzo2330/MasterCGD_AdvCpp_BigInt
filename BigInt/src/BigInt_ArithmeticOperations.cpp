#include "BigInt.h"

#include <algorithm>
#include <stdexcept>


BigInt BigInt::operator+(const BigInt& other) const
{
    BigInt result;
    
    if (this->sign == other.sign)
    {
        result.sign = this->sign;
        result.magnitude = AddOnlyMagnitude(this->magnitude, other.magnitude);
    }
    else
    {
        if (CompareMagnitudeLT(this->magnitude, other.magnitude))
        {
            result.sign = other.sign;
            result.magnitude = SubtractOnlyMagnitude(other.magnitude, this->magnitude);
        }
        else
        {
            result.sign = this->sign;
            result.magnitude = SubtractOnlyMagnitude(this->magnitude, other.magnitude);
        }
    }
    
    result.CheckZero();
    
    return result;
    
}

BigInt& BigInt::operator+=(const BigInt& other)
{
    *this = *this + other;
    return *this;
}

BigInt& BigInt::operator++()
{
    *this += BigInt("1");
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
    return *this + (-other);
}

BigInt& BigInt::operator-=(const BigInt& other)
{
    *this = *this - other;
    return *this;
}

BigInt& BigInt::operator--()
{
    *this -= BigInt("1");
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
    
    std::size_t carry = 0;
    
    for (unsigned int i = 0; i < magnitude.size(); i++)
    {
        for (unsigned int j = 0; j < other.magnitude.size(); j++)
        {
            //"Crea spazio"
            if (i + j >= result.magnitude.size()){ result.magnitude.push_back(0); }
            
            std::size_t oldValue = result.magnitude[i + j];
            
            result.magnitude[i + j] = ((this->magnitude[i] * other.magnitude[j] + carry + result.magnitude[i + j]) % 10);
            carry = (this->magnitude[i] * other.magnitude[j] + carry + oldValue) / 10;
        }
        
        if (carry > 0)
        {
            if (i + other.magnitude.size() >= result.magnitude.size())
            {
                result.magnitude.push_back(0);
            }
            result.magnitude[i + other.magnitude.size()] += carry;
            
            carry = 0;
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
    
    BigInt result;
    
    if (result.magnitude == other.magnitude) 
    {
        throw std::domain_error("Error: Division by zero");
    }
    
    BigInt carry;
    
    for (unsigned int i = magnitude.size(); i > 0; i--)
    {
        BigInt tmp;
        tmp.magnitude[0] = this->magnitude[i-1];
        tmp = tmp + (carry * BigInt("10"));

        result.magnitude.push_back(BasicDivision(tmp, other, carry));
    }

    std::reverse(result.magnitude.begin(), result.magnitude.end());
    
    //Equivalent to xor (+ (=0) if sign are equals, - (=1) if sign are different)
    result.sign = !this->sign != !other.sign; 
    
    result.CheckZero();
    
    return result;
}

BigInt& BigInt::operator/=(const BigInt& other)
{
    *this = *this / other;
    return *this;
}

BigInt BigInt::operator%(const BigInt& other) const
{
    //risultato = this - other * quoziente
    return *this - other * (*this / other);
}

BigInt& BigInt::operator%=(const BigInt& other)
{
    *this = *this % other;
    return *this;
}

BigInt BigInt::operator-() const
{
    BigInt result = *this;
    result.sign = !result.sign;
    
    result.CheckZero();
    
    return result;
}
