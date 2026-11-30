#include "test_common.h"
#include <random>
#include <string>

// Test che confrontano BigInt con i tipi nativi o con identita' algebriche su
// numeri casuali. I semi sono fissi: ogni esecuzione e' riproducibile.

namespace {

std::string RandomDecimal(std::mt19937_64& rng, std::size_t maxDigits)
{
    const std::size_t length = 1 + rng() % maxDigits;
    std::string result;
    if (rng() % 2) { result.push_back('-'); }
    result.push_back(static_cast<char>('1' + rng() % 9));
    for (std::size_t i = 1; i < length; ++i) { result.push_back(static_cast<char>('0' + rng() % 10)); }
    return result;
}

void TestArithmeticAgainstBuiltin()
{
    std::mt19937_64 rng(12345);
    std::uniform_int_distribution<long long> dist(-1000000000LL, 1000000000LL);
    for (int i = 0; i < 300; ++i)
    {
        const long long a = dist(rng);
        const long long b = dist(rng);
        const BigInt bigA(a);
        const BigInt bigB(b);

        T_CHECK_EQ((bigA + bigB).ToString(), std::to_string(a + b));
        T_CHECK_EQ((bigA - bigB).ToString(), std::to_string(a - b));
        T_CHECK_EQ((bigA * bigB).ToString(), std::to_string(a * b));
        T_CHECK_EQ((bigA < bigB), (a < b));
        T_CHECK_EQ((bigA == bigB), (a == b));
        if (b != 0)
        {
            T_CHECK_EQ((bigA / bigB).ToString(), std::to_string(a / b));
            T_CHECK_EQ((bigA % bigB).ToString(), std::to_string(a % b));
        }
        T_CHECK_EQ((bigA & bigB).ToString(), std::to_string(a & b));
        T_CHECK_EQ((bigA | bigB).ToString(), std::to_string(a | b));
        T_CHECK_EQ((bigA ^ bigB).ToString(), std::to_string(a ^ b));
        T_CHECK_EQ((~bigA).ToString(), std::to_string(~a));

        const std::size_t shift = static_cast<std::size_t>(rng() % 20);
        T_CHECK_EQ((bigA << shift).ToString(), std::to_string(a * (1LL << shift)));
        T_CHECK_EQ((bigA >> shift).ToString(), std::to_string(a >> shift));   // shift aritmetico = floor
    }
}

void TestBigIdentities()
{
    std::mt19937_64 rng(777);
    for (int i = 0; i < 100; ++i)
    {
        const BigInt a(RandomDecimal(rng, 40));
        const BigInt b(RandomDecimal(rng, 40));

        T_CHECK_EQ((a + b) - b, a);
        T_CHECK_EQ((a * b) / b, a);
        T_CHECK_EQ((a / b) * b + a % b, a);                 // identita' quoziente/resto
        T_CHECK_EQ((a & b) + (a | b), a + b);
        T_CHECK_EQ(a ^ b, (a | b) - (a & b));
        T_CHECK_EQ(~(a & b), (~a) | (~b));                  // De Morgan
        T_CHECK_EQ(~(a | b), (~a) & (~b));
        T_CHECK_EQ(~~a, a);

        const std::size_t shift = rng() % 100;
        T_CHECK_EQ((a << shift) >> shift, a);
    }
}

void TestPow()
{
    T_CHECK_EQ(BigInt("2").Pow(0).ToString(), std::string("1"));
    T_CHECK_EQ(BigInt("0").Pow(0).ToString(), std::string("1"));
    T_CHECK_EQ(BigInt("0").Pow(5).ToString(), std::string("0"));
    T_CHECK_EQ(BigInt("-3").Pow(3).ToString(), std::string("-27"));
    T_CHECK_EQ(BigInt("-3").Pow(4).ToString(), std::string("81"));
    T_CHECK_EQ(BigInt("2").Pow(100).ToString(), std::string("1267650600228229401496703205376"));
    T_CHECK_EQ(BigInt("3").Pow(50).ToString(), std::string("717897987691852588770249"));
    T_CHECK_EQ(BigInt("10").Pow(30).ToString(), std::string("1") + std::string(30, '0'));

    // Riferimento lineare: base^e come e moltiplicazioni successive
    std::mt19937_64 rng(99);
    for (int i = 0; i < 50; ++i)
    {
        const BigInt base(RandomDecimal(rng, 8));
        const std::size_t exponent = rng() % 25;
        BigInt expected(1);
        for (std::size_t k = 0; k < exponent; ++k) { expected *= base; }
        T_CHECK_EQ(base.Pow(exponent), expected);
    }
}

void TestTwosComplement()
{
    T_CHECK_THROWS(BigInt::ToFixedComplementTwo(BigInt("200"), 8));
    T_CHECK_THROWS(BigInt::ToFixedComplementTwo(BigInt("-129"), 8));
    T_CHECK_THROWS(BigInt::ToFixedComplementTwo(BigInt("1"), 0));
    T_CHECK_EQ(BigInt::FromFixedComplementTwo(BigInt::ToFixedComplementTwo(BigInt("-128"), 8)), BigInt("-128"));
    T_CHECK_EQ(BigInt::FromFixedComplementTwo(BigInt::ToFixedComplementTwo(BigInt("127"), 8)), BigInt("127"));
    for (long long v = -300; v <= 300; ++v)
    {
        T_CHECK_EQ(BigInt::FromFixedComplementTwo(BigInt::ToFixedComplementTwo(BigInt(v), 12)), BigInt(v));
    }
}

} // namespace

void RunRandomizedTests()
{
    TestArithmeticAgainstBuiltin();
    TestBigIdentities();
    TestPow();
    TestTwosComplement();
}