#pragma once
#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <ostream>
#include <string>
#include <vector>

/**
 * BigInt - intero con segno a precisione arbitraria ("do as ints do").
 *
 * Rappresentazione: segno + magnitudine in base 10^9, un limb (uint32_t) ogni
 * 9 cifre decimali, dal meno significativo al piu' significativo.
 * Invarianti (ripristinate da CheckZero() dopo ogni operazione):
 *   - la magnitudine non e' mai vuota e non ha limb zero in testa;
 *   - lo zero ha magnitudine {0} e segno positivo (non esiste "-0").
 *
 * Operatori: quelli che modificano l'oggetto (+=, ++, ...) e quelli unari sono
 * membri; i binari simmetrici (+, -, *, /, %, &, |, ^, confronti) sono funzioni
 * libere dichiarate dopo la classe, cosi' la conversione implicita da int vale
 * anche a sinistra: `5 + x`, `0 == x`.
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
    
    //Accesso ai dati interni per gli unici due confronti che ne hanno bisogno (gli altri riusano == e <)
    friend bool operator==(const BigInt& lhs, const BigInt& rhs);
    friend bool operator<(const BigInt& lhs, const BigInt& rhs);
    
public:
    
    static constexpr std::size_t MaxPowDigits = 1000000;    //Numero massimo di cifre decimali ammesso per il risultato di pow
    
    BigInt();
    BigInt(const long long input);
    BigInt(const std::string& input);
    
    //Helper - Operation
    BigInt Pow(std::size_t exponent) const;     //BigInt^size_t
    BigInt Pow(const BigInt& exponent) const;   //BigInt^BigInt
    
    //Operatori algebrici composti e di incremento (modificano *this, quindi sono membri)
    BigInt& operator+=(const BigInt& other);            ///< O(n)
    BigInt& operator-=(const BigInt& other);            ///< O(n); x -= x e' sicuro
    BigInt& operator*=(const BigInt& other);            ///< "Semplice in colonna", O(n*m)
    BigInt& operator/=(const BigInt& other);            ///< Vedi operator/
    BigInt& operator%=(const BigInt& other);            ///< Vedi operator%
    
    //Operatori bitwise composti
    BigInt& operator&=(const BigInt& other);            ///< Vedi operator&
    BigInt& operator|=(const BigInt& other);            ///< Vedi operator|
    BigInt& operator^=(const BigInt& other);            ///< Vedi operator^
    BigInt& operator<<=(std::size_t shift);             ///< Vedi operator<<
    BigInt& operator>>=(std::size_t shift);             ///< Vedi operator>>
    
    //Operatori di incremento / decremento composti
    BigInt& operator++();                               ///< Prefisso, O(1) ammortizzato, O(n) nel caso peggiore
    BigInt operator++(int);                             ///< Postfisso: ritorna il valore precedente
    BigInt& operator--();                               ///< Prefisso
    BigInt operator--(int);                             ///< Postfisso
    
    //Operatori unari
    BigInt operator-() const;
    BigInt operator+() const;
    BigInt operator~() const;
    explicit operator bool() const { return !IsZero(); }    //Vero se x != 0
    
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

// Operatori binari NON membri

//Operatori di confronto
bool operator==(const BigInt& lhs, const BigInt& rhs);
bool operator!=(const BigInt& lhs, const BigInt& rhs);
bool operator<(const BigInt& lhs, const BigInt& rhs);
bool operator<=(const BigInt& lhs, const BigInt& rhs);
bool operator>(const BigInt& lhs, const BigInt& rhs);
bool operator>=(const BigInt& lhs, const BigInt& rhs);

//Operatori algebrici
BigInt operator+(BigInt lhs, const BigInt& rhs);
BigInt operator-(BigInt lhs, const BigInt& rhs);
BigInt operator*(BigInt lhs, const BigInt& rhs);
BigInt operator/(BigInt lhs, const BigInt& rhs);
BigInt operator%(BigInt lhs, const BigInt& rhs);

//Operatori bitwise
BigInt operator&(BigInt lhs, const BigInt& rhs);
BigInt operator|(BigInt lhs, const BigInt& rhs);
BigInt operator^(BigInt lhs, const BigInt& rhs);
BigInt operator<<(BigInt lhs, std::size_t shift);
BigInt operator>>(BigInt lhs, std::size_t shift);

//Operatori di stream
std::ostream& operator<<(std::ostream& output, const BigInt& value);
std::istream& operator>>(std::istream& input, BigInt& final_value);

inline BigInt pow(const BigInt& base, const BigInt& exponent) { return base.Pow(exponent); }
