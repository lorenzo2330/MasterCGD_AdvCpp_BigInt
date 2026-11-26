#include "BigInt.h"

bool BigInt::operator==(const BigInt& other) const
{
    if (this->sign != other.sign) { return false; }
    
    if (magnitude.size() != other.magnitude.size()) { return false; }
    
    for (unsigned int i = 0; i < magnitude.size(); i++)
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
        bool result = magnitude.size() < other.magnitude.size();
        return this->sign ? !result : result; 
    }
    
    if (*this == other) { return false; }
    
    std::size_t i = magnitude.size() - 1;
    
    while (magnitude[i] == other.magnitude[i]){ i--; }
    
    bool result = magnitude[i] < other.magnitude[i];
    
    return this->sign ? !result : result; 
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
