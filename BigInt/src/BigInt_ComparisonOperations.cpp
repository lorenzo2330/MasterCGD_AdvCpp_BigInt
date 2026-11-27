#include "BigInt.h"

bool BigInt::operator==(const BigInt& other) const
{
    if (this->sign != other.sign) { return false; }
    
    if (magnitude.size() != other.magnitude.size()) { return false; }
    
    for (std::size_t i = 0; i < magnitude.size(); ++i)
    {
        if (magnitude[i] != other.magnitude[i]) { return false; }
    }
    
    return true;
}

bool BigInt::operator!=(const BigInt& other) const { 
    return !(*this == other);
}

bool BigInt::operator<(const BigInt& other) const
{
    //Se this e' positivo (sign = false) -> other sara' negativo -> quindi this < other sara' false  
    if (this->sign != other.sign) { return this->sign; }
    
    if (magnitude.size() != other.magnitude.size())
    {
        const bool result = magnitude.size() < other.magnitude.size();
        return this->sign ? !result : result; 
    }
    
    for (std::size_t i = magnitude.size(); i > 0; --i)
    {
        if (magnitude[i - 1] != other.magnitude[i - 1])
        {
            const bool result = magnitude[i - 1] < other.magnitude[i - 1];
            return this->sign ? !result : result;
        }
    }
    
    return false;
}

bool BigInt::operator<=(const BigInt& other) const
{
    return !(*this > other);
}

bool BigInt::operator>(const BigInt& other) const
{
    return other < *this;
}

bool BigInt::operator>=(const BigInt& other) const
{
    return !(*this < other);
}
