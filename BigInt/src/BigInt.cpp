#include "BigInt.h"

#include <stdexcept>

BigInt::BigInt() : sign(false), magnitude()
{
    magnitude.push_back(0);
}

BigInt::BigInt(const long long input) : sign(false), magnitude()
{
    if (input == 0)
    {
        magnitude.push_back(0);
        return;
    }

    std::uint64_t absValue = 0;
    if (input < 0)
    {
        sign = true;
        absValue = static_cast<std::uint64_t>(-(input + 1)) + 1u;
    }
    else
    {
        absValue = static_cast<std::uint64_t>(input);
    }

    magnitude.reserve(3);
    while (absValue > 0)
    {
        magnitude.push_back(static_cast<std::uint32_t>(absValue % BASE));
        absValue /= BASE;
    }
}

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

    const std::size_t totalDigits = input.size() - firstDigit;
    magnitude.reserve((totalDigits + BASE_DIGITS - 1) / BASE_DIGITS);

    for (std::size_t end = input.size(); end > firstDigit; )
    {
        const std::size_t start = (end - firstDigit >= BASE_DIGITS) ? (end - BASE_DIGITS) : firstDigit;
        std::uint32_t chunk = 0;

        for (std::size_t idx = start; idx < end; ++idx)
        {
            const char character = input[idx];
            if (character < '0' || character > '9') { throw std::invalid_argument("Carattere non numerico"); }
            chunk = chunk * 10u + static_cast<std::uint32_t>(character - '0');
        }

        magnitude.push_back(chunk);
        end = start;
    }
    
    CheckZero();
}
