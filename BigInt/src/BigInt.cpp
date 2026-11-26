#include "BigInt.h"

#include <stdexcept>

BigInt::BigInt() : sign(false), magnitude()
{
    magnitude.push_back(0);
}

BigInt::BigInt(const long long input) : BigInt(std::to_string(input)) {}

BigInt::BigInt(const std::string& input) : sign(false), magnitude()
{
    if (input.empty()) { throw std::invalid_argument("Input vuoto"); }
    
    std::size_t firstDigit = 0;

    if (input[0] == '-' || input[0] == '+')
    {
        sign = input[0] == '-';
        firstDigit = 1;
    }
    
    if (firstDigit == input.size()) { throw std::invalid_argument("Manca la magnitudine"); }
    
    for (std::size_t i = input.size(); i > firstDigit; --i)
    {
        const char character = input[i - 1];

        if (character < '0' || character > '9') { throw std::invalid_argument("Carattere non numerico"); }

        magnitude.push_back(static_cast<unsigned char>(character - '0'));
    }
    
    CheckZero();
    
}

