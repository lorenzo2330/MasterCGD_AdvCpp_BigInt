#pragma once
#include <string>
#include <ostream>
#include <vector>

class BigInt
{
    bool sign;
    std::vector<unsigned char> magnitude;
    
    //Helper - Magnitude
    static bool CompareMagnitudeLT(const std::vector<unsigned char>& first, const std::vector<unsigned char>& second);
    static std::vector<unsigned char> AddOnlyMagnitude(const std::vector<unsigned char>& m1, const std::vector<unsigned char>& m2);
    static std::vector<unsigned char> SubtractOnlyMagnitude(const std::vector<unsigned char>& greater, const std::vector<unsigned char>& lower);
    
    //Helper - Operation
    static unsigned char BasicDivision(BigInt dividend, const BigInt& divisor, BigInt& carry);
    static void SameSize(std::vector<bool>& first, std::vector<bool>& second);
    static BigInt PowerOfTwo(std::size_t number);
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