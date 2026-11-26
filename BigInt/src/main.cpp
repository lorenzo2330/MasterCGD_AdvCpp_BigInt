// ReSharper disable CppCompileTimeConstantCanBeReplacedWithBooleanConstant
// ReSharper disable CppClangTidyModernizeUseBoolLiterals
#include <iostream>

#include "BigInt.h"

namespace
{
[[maybe_unused]] static void PrintInput()
{
    BigInt b1("-145");
    std::cout << "b1 (-145) -> ";
    b1.PrintMagnitude(false);
    std::cout << " -> ";
    b1.Print();
    std::cout << '\n';

    BigInt b2("+10000");
    std::cout << "b2 (+10000) -> ";
    b2.PrintMagnitude(false);
    std::cout << " -> ";
    b2.Print();
    std::cout << '\n';
    
    BigInt b3("-0000");
    std::cout << "b3 (-0000) -> ";
    b3.PrintMagnitude(false);
    std::cout << " -> ";
    b3.Print();
    std::cout << '\n';
    
    BigInt b4("3");
    std::cout << "b4 (3) -> ";
    b4.PrintMagnitude(false);
    std::cout << " -> ";
    b4.Print();
    std::cout << '\n';
}

[[maybe_unused]] static void PrintEqualsOrLowerThan()
{
    BigInt b1("42");
    BigInt b2("000042");
    std::cout << "B1 (";
    b1.Print();
    std::cout << ")";
    if (b1==b2) { std::cout << " == "; } else { std::cout << " != "; }
    std::cout << "B2 (";
    b2.Print();
    std::cout << ")";
    std::cout << '\n';
    
    
    BigInt b3("999");
    BigInt b4("1000");
    std::cout << "B3 (";
    b3.Print();
    std::cout << ")";
    if (b3 < b4) { std::cout << " < "; } else { std::cout << " >= "; }
    std::cout << "B4 (";
    b4.Print();
    std::cout << ")";
    std::cout << '\n';
    
    BigInt b5("142");
    BigInt b6("157");
    std::cout << "B5 (";
    b5.Print();
    std::cout << ")";
    if (b5 < b6) { std::cout << " < "; } else { std::cout << " >= "; }
    std::cout << "B6 (";
    b6.Print();
    std::cout << ")";
    std::cout << '\n';
    
    BigInt b7("-2");
    BigInt b8("1");
    std::cout << "B7 (";
    b7.Print();
    std::cout << ")";
    if (b7 < b8) { std::cout << " < "; } else { std::cout << " >= "; }
    std::cout << "B8 (";
    b8.Print();
    std::cout << ")";
    std::cout << '\n';
    
    BigInt b9("-157");
    BigInt b0("-142");
    std::cout << "B9 (";
    b9.Print();
    std::cout << ")";
    if (b9 < b0) { std::cout << " < "; } else { std::cout << " >= "; }
    std::cout << "B0 (";
    b0.Print();
    std::cout << ")";
    std::cout << '\n';
    
    BigInt b11("0");
    BigInt b12("-0000");
    std::cout << "B11 (";
    b11.Print();
    std::cout << ")";
    if (b11 == b12) { std::cout << " == "; } else { std::cout << " != "; }
    std::cout << "B12 (";
    b12.Print();
    std::cout << ")";
    std::cout << '\n';
    
    BigInt b13("-500");
    BigInt b14("-4");
    std::cout << "B13 (";
    b13.Print();
    std::cout << ")";
    if (b13 < b14) { std::cout << " < "; } else { std::cout << " >= "; }
    std::cout << "B14 (";
    b14.Print();
    std::cout << ")";
    std::cout << '\n';
    
    BigInt b15("-4");
    BigInt b16("-4");
    std::cout << "B15 (";
    b15.Print();
    std::cout << ")";
    if (b15 < b16) { std::cout << " < "; } else { std::cout << " >= "; }
    std::cout << "B16 (";
    b16.Print();
    std::cout << ")";
    std::cout << '\n';
}

[[maybe_unused]] static void PrintComparisonOperator()
{
    BigInt b1("-4");
    BigInt b2("3");
    if (b1 == b2) { b1.Print(); std::cout << " == "; b2.Print(); std::cout << '\n'; }
    if (b1 != b2) { b1.Print(); std::cout << " != "; b2.Print(); std::cout << '\n'; }
    if (b1 < b2) { b1.Print(); std::cout << " < "; b2.Print(); std::cout << '\n'; }
    if (b1 <= b2) { b1.Print(); std::cout << " <= "; b2.Print(); std::cout << '\n'; }
    if (b1 > b2) { b1.Print(); std::cout << " > "; b2.Print(); std::cout << '\n'; }
    if (b1 >= b2) { b1.Print(); std::cout << " >= "; b2.Print(); std::cout << '\n'; }
    
    std::cout << '\n' << '\n';
    
    BigInt b3("-4");
    BigInt b4("-4");
    if (b3 == b4) { b3.Print(); std::cout << " == "; b4.Print(); std::cout << '\n'; }
    if (b3 != b4) { b3.Print(); std::cout << " != "; b4.Print(); std::cout << '\n'; }
    if (b3 < b4) { b3.Print(); std::cout << " < "; b4.Print(); std::cout << '\n'; }
    if (b3 <= b4) { b3.Print(); std::cout << " <= "; b4.Print(); std::cout << '\n'; }
    if (b3 > b4) { b3.Print(); std::cout << " > "; b4.Print(); std::cout << '\n'; }
    if (b3 >= b4) { b3.Print(); std::cout << " >= "; b4.Print(); std::cout << '\n'; }
    
    std::cout << '\n' << '\n';

    BigInt b5("4");
    BigInt b6("-4");
    if (b5 == b6) { b5.Print(); std::cout << " == "; b6.Print(); std::cout << '\n'; }
    if (b5 != b6) { b5.Print(); std::cout << " != "; b6.Print(); std::cout << '\n'; }
    if (b5 < b6) { b5.Print(); std::cout << " < "; b6.Print(); std::cout << '\n'; }
    if (b5 <= b6) { b5.Print(); std::cout << " <= "; b6.Print(); std::cout << '\n'; }
    if (b5 > b6) { b5.Print(); std::cout << " > "; b6.Print(); std::cout << '\n'; }
    if (b5 >= b6) { b5.Print(); std::cout << " >= "; b6.Print(); std::cout << '\n'; }
}

[[maybe_unused]] static void PrintSumOperator()
{
    BigInt b1("758");
    BigInt b2("467");
    BigInt b3 = b1 + b2;
    b1.Print(); std::cout << " + "; b2.Print(); std::cout << " = "; b3.Print();
    std::cout << '\n' << '\n';
    
    BigInt b4("999");
    BigInt b5("1");
    BigInt b6 = b4 + b5;
    b4.Print(); std::cout << " + "; b5.Print(); std::cout << " = "; b6.Print();
    std::cout << '\n' << '\n';
    
    BigInt b7("-24");
    BigInt b8("-9");
    BigInt b9 = b7 + b8;
    b7.Print(); std::cout << " + "; b8.Print(); std::cout << " = "; b9.Print();
    std::cout << '\n' << '\n';
    
    BigInt b10("24");
    BigInt b11("-9");
    BigInt b12 = b10 + b11;
    b10.Print(); std::cout << " + "; b11.Print(); std::cout << " = "; b12.Print();
    std::cout << '\n' << '\n';
    
    BigInt b13("9");
    BigInt b14("-24");
    BigInt b15 = b13 + b14;
    b13.Print(); std::cout << " + "; b14.Print(); std::cout << " = "; b15.Print();
    std::cout << '\n' << '\n';
    
    BigInt b16("24");
    BigInt b17("-24");
    BigInt b18 = b16 + b17;
    b16.Print(); std::cout << " + "; b17.Print(); std::cout << " = "; b18.Print();
    std::cout << '\n' << '\n';
    
    BigInt b19("10000");
    BigInt b20("-9999");
    BigInt b21 = b19 + b20;
    b19.Print(); std::cout << " + "; b20.Print(); std::cout << " = "; b21.Print();
    std::cout << '\n' << '\n';
    
    BigInt b22("1000");
    BigInt b23("-1");
    BigInt b24 = b22 + b23;
    b22.Print(); std::cout << " + "; b23.Print(); std::cout << " = "; b24.Print();
    std::cout << '\n' << '\n';
}

[[maybe_unused]] static void PrintNegativeAndSubtractOperator()
{
    BigInt b1("5");
    BigInt b2("3");
    BigInt b3 = b1 - b2;
    b1.Print(); std::cout << " - "; b2.Print(); std::cout << " = "; b3.Print();
    std::cout << '\n' << '\n';
    
    BigInt b4("3");
    BigInt b5("5");
    BigInt b6 = b4 - b5;
    b4.Print(); std::cout << " - "; b5.Print(); std::cout << " = "; b6.Print();
    std::cout << '\n' << '\n';
    
    BigInt b7("-5");
    BigInt b8("3");
    BigInt b9 = b7 - b8;
    b7.Print(); std::cout << " - "; b8.Print(); std::cout << " = "; b9.Print();
    std::cout << '\n' << '\n';
    
    BigInt b10("-5");
    BigInt b11("-3");
    BigInt b12 = b10 - b11;
    b10.Print(); std::cout << " - "; b11.Print(); std::cout << " = "; b12.Print();
    std::cout << '\n' << '\n';
    
    BigInt b13("0");
    BigInt b14("7");
    BigInt b15 = b13 - b14;
    b13.Print(); std::cout << " - "; b14.Print(); std::cout << " = "; b15.Print();
    std::cout << '\n' << '\n';
    
    BigInt b16("7");
    BigInt b17("7");
    BigInt b18 = b16 - b17;
    b16.Print(); std::cout << " - "; b17.Print(); std::cout << " = "; b18.Print();
    std::cout << '\n' << '\n';
    
    BigInt b19("5");
    BigInt b20 = -b19;
    b19.Print(); std::cout << " negate became "; b20.Print();
    std::cout << '\n' << '\n';
    
    BigInt b22("-5");
    BigInt b23 = -b22;
    b22.Print(); std::cout << " negate became "; b23.Print();
    std::cout << '\n' << '\n';
    
    BigInt b24("-0");
    BigInt b25 = -b24;
    b24.Print(); std::cout << " negate became "; b25.Print();
    std::cout << '\n' << '\n';
   
    BigInt b26("10");
    BigInt copyB26= b26;
    BigInt b27("6");
    BigInt copyB27= b27;
    BigInt b28 = b26 - b27;
    b26.Print(); std::cout << " == "; copyB26.Print(); std::cout << " -> " << (b26 == copyB26); 
    std::cout << '\n' << '\n';
    b27.Print(); std::cout << " == "; copyB27.Print(); std::cout << " -> " << (b27 == copyB27); 
    std::cout << '\n' << '\n';
}

[[maybe_unused]] static void PrintMultiplicationOperator()
{
    if constexpr (1)
    {
        BigInt b1("12");
        BigInt b2("34");
        BigInt b3 = b1 * b2;
        b1.Print(); std::cout << " * "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("99");
        BigInt b2("99");
        BigInt b3 = b1 * b2;
        b1.Print(); std::cout << " * "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("123");
        BigInt b2("1000");
        BigInt b3 = b1 * b2;
        b1.Print(); std::cout << " * "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-12");
        BigInt b2("34");
        BigInt b3 = b1 * b2;
        b1.Print(); std::cout << " * "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("12");
        BigInt b2("-34");
        BigInt b3 = b1 * b2;
        b1.Print(); std::cout << " * "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-12");
        BigInt b2("-34");
        BigInt b3 = b1 * b2;
        b1.Print(); std::cout << " * "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("0");
        BigInt b2("999");
        BigInt b3 = b1 * b2;
        b1.Print(); std::cout << " * "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-0");
        BigInt b2("-999");
        BigInt b3 = b1 * b2;
        b1.Print(); std::cout << " * "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("123456789");
        BigInt b2("987654321");
        BigInt resultChat("121932631112635269");
        BigInt b3 = b1 * b2;
        b1.Print(); std::cout << " * "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << "\nb3 == resultChatGPT -> " << (b3 == resultChat);
        std::cout << '\n' << '\n';
    }
    
}

[[maybe_unused]] static void PrintDivisionOperator()
{
    if (1)
    {
        BigInt b1("21");
        BigInt b2("3");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("12345");
        BigInt b2("12");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("999");
        BigInt b2("10");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("1");
        BigInt b2("2");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("1");
        BigInt b2("-2");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("0");
        BigInt b2("7");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-7");
        BigInt b2("3");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("7");
        BigInt b2("-3");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-7");
        BigInt b2("-3");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("123456789");
        BigInt b2("1");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("100");
        BigInt b2("3");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("1005");
        BigInt b2("10");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("1000");
        BigInt b2("999");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("10000");
        BigInt b2("100");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("8");
        BigInt b2("3");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-8");
        BigInt b2("3");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-1");
        BigInt b2("2");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-1");
        BigInt b2("-2");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        try
        {
            BigInt b1("22");
            BigInt b2("0");
            BigInt b3 = b1 / b2;
            b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
            std::cout << '\n' << '\n';
        } catch (std::exception& e)
        {
            std::cerr << e.what();
        }
    }
    
    if (1)
    {
        BigInt b1("-19");
        BigInt b2("-19");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("22");
        BigInt b2("22");
        BigInt b3 = b1 / b2;
        b1.Print(); std::cout << " / "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
}

[[maybe_unused]] static void PrintModuleOperator()
{
    if (1)
    {
        BigInt b1("7");
        BigInt b2("3");
        BigInt b3 = b1 % b2;
        b1.Print(); std::cout << " % "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("8");
        BigInt b2("3");
        BigInt b3 = b1 % b2;
        b1.Print(); std::cout << " % "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("21");
        BigInt b2("3");
        BigInt b3 = b1 % b2;
        b1.Print(); std::cout << " % "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("1");
        BigInt b2("2");
        BigInt b3 = b1 % b2;
        b1.Print(); std::cout << " % "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("0");
        BigInt b2("7");
        BigInt b3 = b1 % b2;
        b1.Print(); std::cout << " % "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-7");
        BigInt b2("3");
        BigInt b3 = b1 % b2;
        b1.Print(); std::cout << " % "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("7");
        BigInt b2("-3");
        BigInt b3 = b1 % b2;
        b1.Print(); std::cout << " % "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-7");
        BigInt b2("-3");
        BigInt b3 = b1 % b2;
        b1.Print(); std::cout << " % "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("12345");
        BigInt b2("12");
        BigInt b3 = b1 % b2;
        b1.Print(); std::cout << " % "; b2.Print(); std::cout << " = "; b3.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        try
        {
            BigInt b1("7");
            BigInt b2("0");
            BigInt b3 = b1 % b2;
            b1.Print(); std::cout << " % "; b2.Print(); std::cout << " = "; b3.Print();
            std::cout << '\n' << '\n';
        } catch (std::exception& e)
        {
            std::cerr << e.what();
        }
    }
    
}

[[maybe_unused]] static void PrintCompositeOperator()
{
    if (1)
    {
        BigInt b1("5");
        b1.Print(); std::cout << " + "; b1.Print();
        b1 += b1;
        std::cout << " = "; b1.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("5");
        BigInt b2("3");
        b1.Print(); std::cout << " + "; b2.Print();
        b1 += b2;
        std::cout << " = "; b1.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("5");
        BigInt b2("8");
        b1.Print(); std::cout << " - "; b2.Print();
        b1 -= b2;
        std::cout << " = "; b1.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-4");
        BigInt b2("6");
        b1.Print(); std::cout << " * "; b2.Print();
        b1 *= b2;
        std::cout << " = "; b1.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("20");
        BigInt b2("3");
        b1.Print(); std::cout << " / "; b2.Print();
        b1 /= b2;
        std::cout << " = "; b1.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("20");
        BigInt b2("3");
        b1.Print(); std::cout << " % "; b2.Print();
        b1 %= b2;
        std::cout << " = "; b1.Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        try
        {
            BigInt b1("20");
            BigInt b2("0");
            b1.Print(); std::cout << " / "; b2.Print();
            b1 /= b2;
            std::cout << " = "; b1.Print();
            std::cout << '\n' << '\n';
        } catch (std::exception& e)
        {
            std::cerr << e.what();
        }
        
    }
    
    if (1)
    {
        try
        {
            BigInt b1("20");
            BigInt b2("0");
            b1.Print(); std::cout << " % "; b2.Print();
            b1 %= b2;
            std::cout << " = "; b1.Print();
            std::cout << '\n' << '\n';
        } catch (std::exception& e)
        {
            std::cerr << e.what();
        }
    }
}

[[maybe_unused]] static void PrintIncrementDecrementOperator()
{
    if (1)
    {
        BigInt b1("5");
        b1.Print(); std::cout << " -> b++ = "; (b1++).Print(); std::cout << " -> ++b = "; (++b1).Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("5");
        b1.Print(); std::cout << " -> b-- = "; (b1--).Print(); std::cout << " -> --b = "; (--b1).Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("-1");
        b1.Print(); std::cout << " -> ++b = "; (++b1).Print();
        std::cout << '\n' << '\n';
    }
    
    if (1)
    {
        BigInt b1("0");
        b1.Print(); std::cout << " -> --b = "; (--b1).Print();
        std::cout << '\n' << '\n';
    }
}

[[maybe_unused]] static void PrintOutputStreamOperator()
{
    if constexpr (true)
    {
        const BigInt b1("5");
        std::cout << "Stampa tramite .Print(): "; b1.Print();
        std::cout << "\nStampa tramite <<: " << b1;
        std::cout << '\n' << '\n';
    }
    
    if constexpr (true)
    {
        const BigInt b1("-5");
        std::cout << "Stampa tramite .Print(): "; b1.Print();
        std::cout << "\nStampa tramite <<: " << b1;
        std::cout << '\n' << '\n';
    }
    
    if constexpr (true)
    {
        const BigInt b1("-008");
        std::cout << "Stampa tramite .Print(): "; b1.Print();
        std::cout << "\nStampa tramite <<: " << b1;
        std::cout << '\n' << '\n';
    }
    
    if constexpr (true)
    {
        const BigInt b1("072564389012235");
        std::cout << "Stampa tramite .Print(): "; b1.Print();
        std::cout << "\nStampa tramite <<: " << b1;
        std::cout << '\n' << '\n';
    }
}

[[maybe_unused]] static void PrintInputStreamOperator()
{
    while (true)
    {
        BigInt b;
        std::cout << "\nInput: ";
        if (std::cin >> b)
        {
            std::cout << "\nRicevuto: " << b;
        }
        else
        {
            if (std::cin.eof())
            {
                break;
            }

            std::cout << "\nInput non valido.";
            std::cin.clear();
        }
    }
}

[[maybe_unused]] static void PrintConversion()
{
    if (1)
    {
        BigInt b1("256");
        std::vector<bool> res = BigInt::ToBase2(b1);
        std::cout << '\n' << b1 << " is "; for (std::vector<bool>::const_iterator it = res.end(); it != res.begin(); --it) std::cout << *(it - 1);
        std::cout << " that is " << BigInt::ToBase10(res) << '\n';
    }
    
    if (1)
    {
        BigInt b1("006");
        std::vector<bool> res = BigInt::ToBase2(b1);
        std::cout << '\n' << b1 << " is "; for (std::vector<bool>::const_iterator it = res.end(); it != res.begin(); --it) std::cout << *(it - 1);
        std::cout << " that is " << BigInt::ToBase10(res) << '\n';
    }
    
    if (1)
    {
        BigInt b1("0");
        std::vector<bool> res = BigInt::ToBase2(b1);
        std::cout << '\n' << b1 << " is "; for (std::vector<bool>::const_iterator it = res.end(); it != res.begin(); --it) std::cout << *(it - 1);
        std::cout << " that is " << BigInt::ToBase10(res) << '\n';
    }
    
    if (1)
    {
        try
        {
            BigInt b1("-6");
            std::vector<bool> res = BigInt::ToBase2(b1);
            std::cout << '\n' << b1 << " is "; for (std::vector<bool>::const_iterator it = res.end(); it != res.begin(); --it) std::cout << *(it - 1);
            std::cout << " that is " << BigInt::ToBase10(res) << '\n';
        } catch (const std::exception& e)
        {
            std::cout << '\n' << e.what() << '\n';
        }
    }
}

[[maybe_unused]] static void PrintBitwiseOperator()
{
    if (1)
    {
        BigInt b1("12");
        BigInt b2("10");
        
        std::cout << '\n' << b1 << " & " << b2 << " = " << (b1 & b2) << std::endl;
        std::cout << '\n' << b1 << " | " << b2 << " = " << (b1 | b2) << std::endl;
        std::cout << '\n' << b1 << " ^ " << b2 << " = " << (b1 ^ b2) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("0");
        BigInt b2("0");
        BigInt b3("1");
        BigInt b4("255");
        
        std::cout << '\n' << b1 << " & " << b2 << " = " << (b1 & b2) << std::endl;
        std::cout << '\n' << b1 << " | " << b2 << " = " << (b1 | b2) << std::endl;
        std::cout << '\n' << b1 << " ^ " << b2 << " = " << (b1 ^ b2) << std::endl;
        
        std::cout << '\n' << b1 << " & " << b3 << " = " << (b1 & b3) << std::endl;
        std::cout << '\n' << b1 << " | " << b3 << " = " << (b1 | b3) << std::endl;
        std::cout << '\n' << b1 << " ^ " << b3 << " = " << (b1 ^ b3) << std::endl;
        
        std::cout << '\n' << b1 << " & " << b4 << " = " << (b1 & b4) << std::endl;
        std::cout << '\n' << b1 << " | " << b4 << " = " << (b1 | b4) << std::endl;
        std::cout << '\n' << b1 << " ^ " << b4 << " = " << (b1 ^ b4) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("1");
        BigInt b2("8");
        
        std::cout << '\n' << b1 << " & " << b2 << " = " << (b1 & b2) << std::endl;
        std::cout << '\n' << b1 << " | " << b2 << " = " << (b1 | b2) << std::endl;
        std::cout << '\n' << b1 << " ^ " << b2 << " = " << (b1 ^ b2) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("42");
        BigInt b2("42");
        std::cout << '\n' << b1 << " ^ " << b2 << " = " << (b1 ^ b2) << std::endl;
    }
    
    if (1)
    {
        try
        {
            BigInt b1("-12");
            BigInt b2("10");
            std::cout << '\n' << b1 << " & " << b2 << " = " << (b1 & b2) << std::endl;
        } catch (const std::exception& e)
        {
            std::cout << e.what() << '\n';
        }
    }
    
    if (1)
    {
        try
        {
            BigInt b1("12");
            BigInt b2("-10");
            std::cout << '\n' << b1 << " | " << b2 << " = " << (b1 | b2) << std::endl;
        } catch (const std::exception& e)
        {
            std::cout << e.what() << '\n';
        }
    }
    
    if (1)
    {
        try
        {
            BigInt b1("-12");
            BigInt b2("-10");
            std::cout << '\n' << b1 << " ^ " << b2 << " = " << (b1 ^ b2) << std::endl;
        } catch (const std::exception& e)
        {
            std::cout << e.what() << '\n';
        }
    }
    
    if (1)
    {
        BigInt b11("12");
        BigInt b12("12");
        BigInt b13("12");
        BigInt b2("10");
        
        std::cout << '\n' << b11 << " &= " << b2 << " = "; b11 &= b2; std::cout << b11 << std::endl;
        std::cout << '\n' << b12 << " |= " << b2 << " = "; b12 |= b2; std::cout << b12 << std::endl;
        std::cout << '\n' << b13 << " ^= " << b2 << " = "; b13 ^= b2; std::cout << b13 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("12");
        
        std::cout << '\n' << b1 << " & " << b1 << " = "; b1 &= b1; std::cout << b1 << std::endl;
        std::cout << '\n' << b1 << " ^ " << b1 << " = "; b1 ^= b1; std::cout << b1 << std::endl;
    }
    
    if (1)
    {
        try
        {
            BigInt b1("2");
            std::cout << '\n' << b1 << " & " << BigInt("-2") << " = "; b1 &= BigInt("-2"); std::cout << b1 << std::endl;
        } catch (const std::exception& e)
        {
            std::cout << e.what() << '\n';
        }
    }
}

[[maybe_unused]] static void PrintUnaryBitwise()
{
    if (1)
    {
        BigInt b1("0");
        std::cout << '\n' << "~" << b1 << " = " << ~b1 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("1");
        std::cout << '\n' << "~" << b1 << " = " << ~b1 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("12");
        std::cout << '\n' << "~" << b1 << " = " << ~b1 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-1");
        std::cout << '\n' << "~" << b1 << " = " << ~b1 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-12");
        std::cout << '\n' << "~" << b1 << " = " << ~b1 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("0");
        std::cout << '\n' << "~~" << b1 << " = " << ~~b1 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("12");
        std::cout << '\n' << "~~" << b1 << " = " << ~~b1 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-12");
        std::cout << '\n' << "~~" << b1 << " = " << ~~b1 << std::endl;
    }
}

[[maybe_unused]] static void PrintLeftShiftOperator()
{
    if (1)
    {
        BigInt b1("0");
        std::size_t n = 0;
        std::cout << '\n' << b1 << " << " << n << " = " << (b1 << n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("1");
        std::size_t n = 0;
        std::cout << '\n' << b1 << " << " << n << " = " << (b1 << n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("1");
        std::size_t n = 3;
        std::cout << '\n' << b1 << " << " << n << " = " << (b1 << n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("12");
        std::size_t n = 4;
        std::cout << '\n' << b1 << " << " << n << " = " << (b1 << n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-3");
        std::size_t n = 2;
        std::cout << '\n' << b1 << " << " << n << " = " << (b1 << n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("1");
        std::size_t n = 10;
        std::cout << '\n' << b1 << " << " << n << " = " << (b1 << n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("10");
        BigInt b2("-10");
        std::size_t n3 = 3;
        std::size_t n5 = 5;
        std::size_t n8 = 8;
        std::cout << '\n' << "((" << b1 << " << " << n3 << ") << " << n5 << " == (" << b1 << " << " << n8 << ") -> " << (((b1 << n3) << n5) == (b1 << n8)) << std::endl;  
        std::cout << '\n' << "((" << b2 << " << " << n3 << ") << " << n5 << " == (" << b2 << " << " << n8 << ") -> " << (((b2 << n3) << n5) == (b2 << n8)) << std::endl;  
    }
    
    if (1)
    {
        BigInt b1("10");
        std::size_t n = 0;
        std::cout << '\n' << b1 << " << " << n << " = " << (b1 << n) << " -> After, b1 is still " << b1 << std::endl;
    }
}

[[maybe_unused]] static void PrintRightShiftOperator()
{
    if (1)
    {
        BigInt b1("0");
        std::size_t n = 0;
        std::cout << '\n' << b1 << " >> " << n << " = " << (b1 >> n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("1");
        std::size_t n = 0;
        std::cout << '\n' << b1 << " >> " << n << " = " << (b1 >> n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("12");
        std::size_t n = 2;
        std::cout << '\n' << b1 << " >> " << n << " = " << (b1 >> n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("1");
        std::size_t n = 1;
        std::cout << '\n' << b1 << " >> " << n << " = " << (b1 >> n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("3");
        std::size_t n = 10;
        std::cout << '\n' << b1 << " >> " << n << " = " << (b1 >> n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-12");
        std::size_t n = 2;
        std::cout << '\n' << b1 << " >> " << n << " = " << (b1 >> n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-3");
        std::size_t n = 1;
        std::cout << '\n' << b1 << " >> " << n << " = " << (b1 >> n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-5");
        std::size_t n = 2;
        std::cout << '\n' << b1 << " >> " << n << " = " << (b1 >> n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-1");
        std::size_t n = 1;
        std::cout << '\n' << b1 << " >> " << n << " = " << (b1 >> n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-3");
        std::size_t n = 10;
        std::cout << '\n' << b1 << " >> " << n << " = " << (b1 >> n) << std::endl;
    }
    
    if (1)
    {
        BigInt b1("10");
        BigInt b2("-10");
        std::size_t n3 = 3;
        std::size_t n5 = 5;
        std::size_t n8 = 8;
        std::cout << '\n' << "((" << b1 << " >> " << n3 << ") >> " << n5 << " == (" << b1 << " >> " << n8 << ") -> " << (((b1 >> n3) >> n5) == (b1 >> n8)) << std::endl;  
        std::cout << '\n' << "((" << b2 << " >> " << n3 << ") >> " << n5 << " == (" << b2 << " >> " << n8 << ") -> " << (((b2 >> n3) >> n5) == (b2 >> n8)) << std::endl;  
    }
}

[[maybe_unused]] static void PrintLeftRightShifOperator()
{
    if (1)
    {
        BigInt b1("12");
        std::size_t n = 4;
        std::cout << '\n' << b1 << " <<= " << n << " = "; b1 <<= n; std::cout << b1 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-3");
        std::size_t n = 2;
        std::cout << '\n' << b1 << " <<= " << n << " = "; b1 <<= n; std::cout << b1 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("12");
        std::size_t n = 2;
        std::cout << '\n' << b1 << " >>= " << n << " = "; b1 >>= n; std::cout << b1 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-3");
        std::size_t n = 1;
        std::cout << '\n' << b1 << " >>= " << n << " = "; b1 >>= n; std::cout << b1 << std::endl;
    }
    
    if (1)
    {
        BigInt b1("-3");
        std::size_t n1 = 1;
        std::size_t n3 = 1;
        std::cout << '\n' << "(" << b1 << " <<= " << n3 << ") >>= " << n1 << " = "; (b1 <<= n3) >>= n1; std::cout << b1 << std::endl;
    }
}

[[maybe_unused]] static void PrintComplementTwo()
{
    if (1)
    {
        BigInt b1("-8");
        BigInt b2("-5");
        BigInt b3("5");
        std::size_t n = 4;
        std::vector<bool> res;
        
        std::cout << "\nComplementTwo(" << b1 << ", " << n << ") -> "; 
        res = BigInt::ToFixedComplementTwo(b1, n);
        for (int i = res.size(); i > 0; i--) { std::cout << res[i - 1]; }
        std::cout << " ; Then again in BigInt is " << BigInt::FromFixedComplementTwo(res);
        
        std::cout << "\nComplementTwo(" << b2 << ", " << n << ") -> "; 
        res = BigInt::ToFixedComplementTwo(b2, n);
        for (int i = res.size(); i > 0; i--) { std::cout << res[i - 1]; }
        std::cout << " ; Then again in BigInt is " << BigInt::FromFixedComplementTwo(res);
        
        std::cout << "\nComplementTwo(" << b3 << ", " << n << ") -> "; 
        res = BigInt::ToFixedComplementTwo(b3, n);
        for (int i = res.size(); i > 0; i--) { std::cout << res[i - 1]; }
        std::cout << " ; Then again in BigInt is " << BigInt::FromFixedComplementTwo(res);
    }
}

}

int main() {
    std::cout << "Hello, World!\n";
    
    
    
    return 0;
}
