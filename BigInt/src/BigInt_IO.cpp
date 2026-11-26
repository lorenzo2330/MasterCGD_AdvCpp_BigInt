#include "BigInt.h"

#include <iostream>
#include <stdexcept>

std::string BigInt::ToString() const
{
    std::string result;
    result.reserve(magnitude.size() + 1);
    
    if (sign) { result.push_back('-'); }
    
    for (std::size_t i = magnitude.size(); i > 0; --i)
    {
        result.push_back(static_cast<char>(magnitude[i - 1] + '0'));
    }
    
    return result;
}

BigInt::operator std::string() const
{
    return ToString();
}

void BigInt::Print() const
{
    if (sign) { std::cout << '-'; } else { std::cout << '+'; }
    for (std::size_t i = magnitude.size(); i > 0; i--) { std::cout << static_cast<unsigned char>(magnitude[i - 1] + '0'); }
}

void BigInt::PrintMagnitude(bool endl /* = true*/) const
{
    std::cout << "Magnitude: { ";
    for (std::size_t i = 0; i < magnitude.size(); i++)
    {
        std::cout << static_cast<unsigned char>(magnitude[i] + '0');
        if (i != magnitude.size() - 1)
        {
            std::cout << ", ";
        }
    }
    std::cout << " }";
    if (endl) std::cout << std::endl;
}

std::ostream& operator<<(std::ostream& output, const BigInt& value)
{
    return output << value.ToString();
}

std::istream& operator>>(std::istream& input, BigInt& final_value)
{
    std::string inputString;
    input >> inputString;
    
    try
    {
        const BigInt result(inputString);
        final_value = result;
    } catch ([[maybe_unused]] const std::invalid_argument& e)
    {
        input.setstate(std::ios_base::failbit);
    }
    return input;
}
