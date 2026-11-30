#pragma once
#include <cstdint>
#include <ostream>
#include <string>
#include <vector>
#include <utility>
#include <iosfwd>

/**
 * BigInt - intero con segno a precisione arbitraria ("do as ints do").
 *
 * Rappresentazione: segno + magnitudine in base 10^9, un limb (uint32_t) ogni
 * 9 cifre decimali, dal meno significativo al piu' significativo.
 * Invarianti (ripristinate da CheckZero() dopo ogni operazione):
 *   - la magnitudine non e' mai vuota e non ha limb zero in testa;
 *   - lo zero ha magnitudine {0} e segno positivo (non esiste "-0").
 *
 * Nelle complessita' sotto, n e m sono il numero di LIMB degli operandi
 * (cifre decimali / 9), non di cifre.
 *
 * Eccezioni usate dalla classe:
 *   std::invalid_argument  stringa non valida
 *   std::domain_error      divisione per zero, esponente negativo, bit di un negativo
 *   std::length_error      risultato di pow oltre MaxPowDigits
 *   std::out_of_range      posizione di cifra inesistente
 */

class BigInt
{
    static constexpr std::uint32_t BASE = 1000000000u;      //10^9
    static constexpr std::size_t BASE_DIGITS = 9;
    
    //DivSmall e MulSmall accettano fattori fino a 2^SMALL_BITS, in modo che resto*BASE e limb*fattore siano < 2^64
    static constexpr unsigned SMALL_BITS = 30;
    static_assert(BASE <= (1u << SMALL_BITS), "Error: BASE deve entrare in un 'small' divisor");

    bool sign;                                              //true = negativo
    std::vector<std::uint32_t> magnitude;                   //little-endian, base 10^9
    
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
    void MulSmall(std::uint32_t factor);                    //magnitude *= factor
    std::uint32_t DivSmall(std::uint32_t divisor);          //magnitude /= divisor (troncando) e ritorna il resto
    bool PowOfUnit(bool oddExponent, BigInt& result) const; //scrive in result base^exponent (base dev'essere 0 / 1 / -1, esponente > 0) 
    double Log10Approx() const;                             //log10(|*this|) approssimato
    
    //Helper - Getter
    static BigInt Abs(const BigInt& value);
    
    //Helper - Check
    bool IsEven() const; 
    bool IsZero() const;
    static bool IsNegative(const BigInt& value);
    void CheckZero();
    
public:
    
    static constexpr std::size_t MaxPowDigits = 1000000;    //Numero massimo di cifre decimali ammesso per il risultato di pow
    
    BigInt();
    BigInt(const long long input);
    BigInt(const std::string& input);
    
    //Helper - Operation
    BigInt Pow(std::size_t exponent) const;     //BigInt^size_t
    BigInt Pow(const BigInt& exponent) const;   //BigInt^BigInt
    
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
    
    //Accesso alle cifre
    unsigned int Digit(std::size_t position) const;
    std::size_t DigitCount() const;
    
    //Print
    void Print() const;
    void PrintMagnitude(bool endl = true) const;
};

inline BigInt pow(const BigInt& base, const BigInt& exponent) { return base.Pow(exponent); }
