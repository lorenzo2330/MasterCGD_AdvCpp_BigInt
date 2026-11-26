#include "BigInt.h"
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>

static int g_checks = 0, g_failed = 0;

#define CHECK(cond) do { ++g_checks; if (!(cond)) { ++g_failed; \
    std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  " #cond "\n"; } } while (0)
#define CHECK_EQ(a, b) do { ++g_checks; if (!((a) == (b))) { ++g_failed; \
    std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  " #a " == " #b "  (got " << (a) << ", expected " << (b) << ")\n"; } } while (0)
#define CHECK_THROWS(expr) do { ++g_checks; bool t = false; try { (void)(expr); } catch (const std::exception&) { t = true; } \
    if (!t) { ++g_failed; std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  expected exception: " #expr "\n"; } } while (0)

static BigInt B(long long v) { return BigInt(std::to_string(v)); }
static BigInt B(const std::string& s) { return BigInt(s); }

static void TestRepresentation()
{
    CHECK_EQ(BigInt().ToString(), std::string("0"));
    CHECK_EQ(B("-0").ToString(), std::string("0"));          // niente zero negativo
    CHECK_EQ(B("+007").ToString(), std::string("7"));        // zeri iniziali eliminati
    CHECK_EQ(B("-12345678901234567890").ToString(), std::string("-12345678901234567890"));
    CHECK_THROWS(BigInt(""));
    CHECK_THROWS(BigInt("-"));
    CHECK_THROWS(BigInt("12a3"));
    BigInt a = B("42"), b = a;                               // copia
    b += B("1");
    CHECK_EQ(a.ToString(), std::string("42"));
    CHECK(B("-5") < B("3") && B("-5") < B("-3") && B("3") > B("-5") && B("7") >= B("7") && B("7") <= B("7"));
    CHECK(B("123") < B("1234") && B("-1234") < B("-123") && B("0") == B("-0"));
    std::ostringstream os; os << B("-99"); CHECK_EQ(os.str(), std::string("-99"));
    std::istringstream is("-314"); BigInt r; is >> r; CHECK_EQ(r.ToString(), std::string("-314"));
}

static void TestIdiomatic()
{
    BigInt x = B("10"), y = B("3");
    CHECK_EQ((x + y).ToString(), std::string("13"));
    BigInt z = x; z += y; CHECK_EQ(z.ToString(), std::string("13"));
    BigInt p = B("9"); CHECK_EQ((++p).ToString(), std::string("10"));
    BigInt q = B("9"); BigInt old = q++; CHECK_EQ(old.ToString(), std::string("9")); CHECK_EQ(q.ToString(), std::string("10"));
    BigInt m = B("0"); CHECK_EQ((--m).ToString(), std::string("-1"));
    BigInt n = B("5"); BigInt oldn = n--; CHECK_EQ(oldn.ToString(), std::string("5")); CHECK_EQ(n.ToString(), std::string("4"));
    CHECK_EQ(std::string(B("-8")), std::string("-8"));
}

static void TestArithmeticAgainstBuiltin()
{
    std::mt19937_64 rng(12345);
    std::uniform_int_distribution<long long> dist(-1000000000LL, 1000000000LL);
    for (int i = 0; i < 300; ++i)
    {
        long long a = dist(rng), b = dist(rng);
        BigInt A = B(a), Bb = B(b);
        CHECK_EQ((A + Bb).ToString(), std::to_string(a + b));
        CHECK_EQ((A - Bb).ToString(), std::to_string(a - b));
        CHECK_EQ((A * Bb).ToString(), std::to_string(a * b));
        CHECK_EQ((A < Bb), (a < b));
        CHECK_EQ((A == Bb), (a == b));
        if (b != 0)
        {
            CHECK_EQ((A / Bb).ToString(), std::to_string(a / b));
            CHECK_EQ((A % Bb).ToString(), std::to_string(a % b));
        }
        CHECK_EQ((A & Bb).ToString(), std::to_string(a & b));
        CHECK_EQ((A | Bb).ToString(), std::to_string(a | b));
        CHECK_EQ((A ^ Bb).ToString(), std::to_string(a ^ b));
        CHECK_EQ((~A).ToString(), std::to_string(~a));
        std::size_t s = static_cast<std::size_t>(rng() % 20);
        CHECK_EQ((A << s).ToString(), std::to_string(a * (1LL << s)));
        CHECK_EQ((A >> s).ToString(), std::to_string(a >> s));   // shift aritmetico = floor
    }
}

static void TestSpecialCases()
{
    CHECK_THROWS(B("5") / B("0"));
    CHECK_THROWS(B("5") % B("0"));
    CHECK_EQ((B("5") - B("5")).ToString(), std::string("0"));
    CHECK_EQ((B("-5") + B("5")).ToString(), std::string("0"));
    CHECK_EQ((B("0") * B("-7")).ToString(), std::string("0"));
    CHECK_EQ((B("-7") / B("2")).ToString(), std::string("-3"));  // tronca verso zero
    CHECK_EQ((B("-7") % B("2")).ToString(), std::string("-1"));  // segno del dividendo
    CHECK_EQ((B("-7") >> 1).ToString(), std::string("-4"));      // shift: floor
    CHECK_EQ((B("999999999999") + B("1")).ToString(), std::string("1000000000000"));
    CHECK_EQ((B("1000000000000") - B("1")).ToString(), std::string("999999999999"));
    CHECK_EQ((B("12345678901234567890") * B("98765432109876543210")).ToString(),
             std::string("1219326311370217952237463801111263526900"));
}

static std::string RandomDecimal(std::mt19937_64& rng, std::size_t maxDigits)
{
    std::size_t len = 1 + rng() % maxDigits;
    std::string s;
    if (rng() % 2) s.push_back('-');
    s.push_back(static_cast<char>('1' + rng() % 9));
    for (std::size_t i = 1; i < len; ++i) s.push_back(static_cast<char>('0' + rng() % 10));
    return s;
}

static void TestBigIdentities()
{
    std::mt19937_64 rng(777);
    for (int i = 0; i < 100; ++i)
    {
        BigInt a = B(RandomDecimal(rng, 40)), b = B(RandomDecimal(rng, 40));
        CHECK_EQ(((a + b) - b), a);
        CHECK_EQ(((a * b) / b), a);
        CHECK_EQ(((a / b) * b + a % b), a);                       // identita' quoziente/resto
        CHECK_EQ((a & b) + (a | b), a + b);
        CHECK_EQ((a ^ b), (a | b) - (a & b));
        CHECK_EQ(~(a & b), (~a) | (~b));                          // De Morgan
        CHECK_EQ(~(a | b), (~a) & (~b));
        CHECK_EQ(~~a, a);
        std::size_t s = rng() % 100;
        CHECK_EQ(((a << s) >> s), a);
    }
}

static void TestPow()
{
    CHECK_EQ(B("2").Pow(0).ToString(), std::string("1"));
    CHECK_EQ(B("0").Pow(0).ToString(), std::string("1"));
    CHECK_EQ(B("0").Pow(5).ToString(), std::string("0"));
    CHECK_EQ(B("-3").Pow(3).ToString(), std::string("-27"));
    CHECK_EQ(B("-3").Pow(4).ToString(), std::string("81"));
    CHECK_EQ(B("2").Pow(100).ToString(), std::string("1267650600228229401496703205376"));
    CHECK_EQ(B("3").Pow(50).ToString(), std::string("717897987691852588770249"));
    CHECK_EQ(B("10").Pow(30).ToString(), std::string("1") + std::string(30, '0'));
    std::mt19937_64 rng(99);
    for (int i = 0; i < 50; ++i)
    {
        BigInt a = B(RandomDecimal(rng, 8));
        std::size_t e = rng() % 25;
        BigInt expected("1");
        for (std::size_t k = 0; k < e; ++k) expected *= a;       // riferimento lineare
        CHECK_EQ(a.Pow(e), expected);
    }
}

static void TestTwosComplement()
{
    CHECK_THROWS(BigInt::ToFixedComplementTwo(B("200"), 8));
    CHECK_THROWS(BigInt::ToFixedComplementTwo(B("-129"), 8));
    CHECK_THROWS(BigInt::ToFixedComplementTwo(B("1"), 0));
    CHECK_EQ(BigInt::FromFixedComplementTwo(BigInt::ToFixedComplementTwo(B("-128"), 8)), B("-128"));
    CHECK_EQ(BigInt::FromFixedComplementTwo(BigInt::ToFixedComplementTwo(B("127"), 8)), B("127"));
    for (long long v = -300; v <= 300; ++v)
        CHECK_EQ(BigInt::FromFixedComplementTwo(BigInt::ToFixedComplementTwo(B(v), 12)), B(v));
}

int main()
{
    TestRepresentation();
    TestIdiomatic();
    TestArithmeticAgainstBuiltin();
    TestSpecialCases();
    TestBigIdentities();
    TestPow();
    TestTwosComplement();
    std::cout << (g_failed ? "FAILED" : "OK") << ": " << g_checks - g_failed << "/" << g_checks << " checks passed\n";
    return g_failed ? 1 : 0;
}
