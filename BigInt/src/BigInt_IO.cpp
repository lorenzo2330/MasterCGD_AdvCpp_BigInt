#include "BigInt.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

std::string BigInt::ToString() const
{
    std::string result;
    result.reserve(magnitude.size() * BASE_DIGITS + 1);
    
    if (sign) { result.push_back('-'); }

    result += std::to_string(magnitude.back());

    for (std::size_t i = magnitude.size() - 1; i > 0; --i)
    {
        std::string chunk = std::to_string(magnitude[i - 1]);
        result.append(BASE_DIGITS - chunk.size(), '0');
        result += chunk;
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
    std::cout << magnitude.back();

    const char prevFill = std::cout.fill('0');
    for (std::size_t i = magnitude.size() - 1; i > 0; --i)
    {
        std::cout << std::setw(static_cast<int>(BASE_DIGITS)) << magnitude[i - 1];
    }
    std::cout.fill(prevFill);
}

void BigInt::PrintMagnitude(bool endl /* = true*/) const
{
    std::cout << "Magnitude: { ";
    for (std::size_t i = 0; i < magnitude.size(); ++i)
    {
        std::cout << magnitude[i];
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
