#ifndef DEEPMATH_H
#define DEEPMATH_H

#include <Arduino.h>

class DeepMath {
private:
    // Helper to insert decimal point into a character buffer
    void formatDecimal(char* buffer, long long value, int decimals);
    // Lightweight long long to string conversion
    void llToString(long long n, char* str);

public:
    DeepMath();
    
    // Core functions using pointers for efficiency
    long long AnalyseStr(const char* s, char mode);
    long long Power(long base, long exp);
    long long StoL(const char* s);
    
    // Main calculation function
    // Returns a String for user convenience, but internal logic is pointer-based
    String CALC(String a, char op, String c, int dec);
};

#endif
