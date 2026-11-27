#pragma once
#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

class BigInt
{
    static constexpr std::uint32_t BASE = 1000000000u; //10^9
    static constexpr std::size_t BASE_DIGITS = 9;

    bool sign;
    std::vector<std::uint32_t> magnitude;
    
    //Helper - Magnitude
    static bool CompareMagnitudeLT(const std::vector<std::uint32_t>& first, const std::vector<std::uint32_t>& second);
    static std::vector<std::uint32_t> AddOnlyMagnitude(const std::vector<std::uint32_t>& m1, const std::vector<std::uint32_t>& m2);
    static std::vector<std::uint32_t> SubtractOnlyMagnitude(const std::vector<std::uint32_t>& greater, const std::vector<std::uint32_t>& lower);
    static void AddOneToMagnitude(std::vector<std::uint32_t>& mag);
    static void SubtractOneFromMagnitude(std::vector<std::uint32_t>& mag);
    
    //Helper - Operation
    static std::uint32_t BasicDivision(BigInt& dividend, const BigInt& divisor);
    static BigInt DivMod(const BigInt& dividend, const BigInt& divisor, BigInt& remainder);
    static void SameSize(std::vector<bool>& first, std::vector<bool>& second);
    static BigInt PowerOfTwo(std::size_t number);
    void Double();
    void Halve();
    
    //Helper - Getter
    static BigInt Abs(const BigInt& value);
    std::size_t DigitCount() const;
    unsigned int Digit(std::size_t position) const;

    
    //Helper - Check
    bool IsEven() const; 
    static bool IsNegative(const BigInt& value);
    void CheckZero();
    
public:
    
    BigInt();
    BigInt(const long long input);
    BigInt(const std::string& input);
    
    //Helper - Operation
    BigInt Pow(std::size_t exponent) const;
    BigInt Pow(const BigInt& exponent) const;
    
    //Operatori di comparazione
    bool operator==(const BigInt& other) const;
    bool operator!=(const BigInt& other) const;
    bool operator<(const BigInt& other) const;
    bool operator<=(const BigInt& other) const;
    bool operator>(const BigInt& other) const;
    bool operator>=(const BigInt& other) const;
    
    //Operatori algebrici
    BigInt operator+(const BigInt& other) const;
    BigInt& operator+=(const BigInt& other);
    BigInt& operator++();    
    BigInt operator++(int);  
    BigInt operator-(const BigInt& other) const;
    BigInt& operator-=(const BigInt& other);
    BigInt& operator--();    
    BigInt operator--(int);  
    BigInt operator*(const BigInt& other) const;
    BigInt& operator*=(const BigInt& other);
    BigInt operator/(const BigInt& other) const;
    BigInt& operator/=(const BigInt& other);
    BigInt operator%(const BigInt& other) const;
    BigInt& operator%=(const BigInt& other);
    
    //Operatore di negazione
    BigInt operator-() const;
    
    //Operatori di stream
    friend std::ostream& operator<<(std::ostream& output, const BigInt& value);
    friend std::istream& operator>>(std::istream& input, BigInt& final_value);
    
    //Operatori bitwise
    BigInt operator&(const BigInt& other) const;
    BigInt& operator&=(const BigInt& other);
    BigInt operator|(const BigInt& other) const;
    BigInt& operator|=(const BigInt& other);
    BigInt operator^(const BigInt& other) const;
    BigInt& operator^=(const BigInt& other);
    BigInt operator~() const;
    BigInt operator<<(std::size_t shift) const;
    BigInt& operator<<=(std::size_t shift);
    BigInt operator>>(std::size_t shift) const;
    BigInt& operator>>=(std::size_t shift);
    
    //Conversioni
    static std::vector<bool> ToBase2(const BigInt& value);
    static BigInt ToBase10(const std::vector<bool>& value);
    static std::vector<bool> ToFixedComplementTwo(const BigInt& value, std::size_t size);
    static BigInt FromFixedComplementTwo(const std::vector<bool>& bits);
    std::string ToString() const;
    explicit operator std::string() const;
    
    //Print
    void Print() const;
    void PrintMagnitude(bool endl = true) const;
};

inline BigInt pow(const BigInt& base, const BigInt& exponent) { return base.Pow(exponent); }
