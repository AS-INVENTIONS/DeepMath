#include "DeepMath.h"

DeepMath::DeepMath() {}

/**
 * Converts a long long value to a C-style string (char array).
 */
void DeepMath::llToString(long long n, char* str) {
    int i = 0;
    bool isNegative = false;
    if (n < 0) {
        isNegative = true;
        n = -n;
    }
    if (n == 0) str[i++] = '0';
    while (n > 0) {
        str[i++] = (n % 10) + '0';
        n /= 10;
    }
    if (isNegative) str[i++] = '-';
    str[i] = '\0';

    // Reverse the string
    for (int j = 0; j < i / 2; j++) {
        char temp = str[j];
        str[j] = str[i - j - 1];
        str[i - j - 1] = temp;
    }
}

/**
 * Parses the input string to extract specific data based on mode.
 * '0' : Numeric value ignoring the dot
 * 'F' : Count of digits after the decimal point
 * '#' : Integer part only
 */
long long DeepMath::AnalyseStr(const char* s, char mode) {
    int dotIdx = -1;
    int len = strlen(s);
    for (int i = 0; i < len; i++) {
        if (s[i] == '.') {
            dotIdx = i;
            break;
        }
    }

    if (mode == 'F') {
        return (dotIdx == -1) ? 0 : (len - 1 - dotIdx);
    }

    if (mode == '0') {
        long long val = 0;
        bool neg = (s[0] == '-');
        for (int i = (neg ? 1 : 0); i < len; i++) {
            if (s[i] >= '0' && s[i] <= '9') val = val * 10 + (s[i] - '0');
        }
        return neg ? -val : val;
    }

    if (mode == '#') {
        long long val = 0;
        bool neg = (s[0] == '-');
        for (int i = (neg ? 1 : 0); i < len; i++) {
            if (s[i] == '.') break;
            if (s[i] >= '0' && s[i] <= '9') val = val * 10 + (s[i] - '0');
        }
        return neg ? -val : val;
    }
    return 0;
}

/**
 * Custom Power function for long long results.
 */
long long DeepMath::Power(long base, long exp) {
    long long res = 1;
    while (exp > 0) {
        res *= base;
        exp--;
    }
    return res;
}

/**
 * String to Long Long conversion.
 */
long long DeepMath::StoL(const char* s) {
    long long res = 0;
    int i = 0;
    bool neg = false;
    if (s[0] == '-') {
        neg = true;
        i = 1;
    }
    while (s[i] != '\0') {
        if (s[i] >= '0' && s[i] <= '9') res = res * 10 + (s[i] - '0');
        i++;
    }
    return neg ? -res : res;
}

/**
 * Adds a decimal point to a long long value and returns as a String.
 */
String DeepMath::CALC(String a, char op, String c, int dec) {
    const char* s1 = a.c_str();
    const char* s2 = c.c_str();

    long long a0 = AnalyseStr(s1, '0');
    long long c0 = AnalyseStr(s2, '0');
    long long af = AnalyseStr(s1, 'F');
    long long cf = AnalyseStr(s2, 'F');

    long long resultVal = 0;
    int finalDecimals = 0;

    if (op == '*') {
        resultVal = a0 * c0;
        finalDecimals = af + cf;
    } 
    else if (op == '+' || op == '-') {
        finalDecimals = (af > cf) ? af : cf;
        if (af < finalDecimals) a0 *= Power(10, finalDecimals - af);
        if (cf < finalDecimals) c0 *= Power(10, finalDecimals - cf);
        resultVal = (op == '+') ? (a0 + c0) : (a0 - c0);
    } 
    else if (op == '/') {
        long long pDiff = af - cf;
        long long scaling = Power(10, dec);
        if (pDiff > 0) 
            resultVal = (a0 * scaling) / (c0 * Power(10, pDiff));
        else 
            resultVal = (a0 * scaling * Power(10, -pDiff)) / c0;
        finalDecimals = dec;
    }

    // Convert result back to decimal string
    bool isNeg = (resultVal < 0);
    if (isNeg) resultVal = -resultVal;
    
    String out = String(resultVal);
    int len = out.length();

    if (finalDecimals > 0) {
        if (len <= finalDecimals) {
            String prefix = "0.";
            for (int i = 0; i < (finalDecimals - len); i++) prefix += "0";
            out = prefix + out;
        } else {
            int dotPos = len - finalDecimals;
            out = out.substring(0, dotPos) + "." + out.substring(dotPos);
        }
    }
    
    return isNeg ? "-" + out : out;
}
