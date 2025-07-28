# 📐 DeepMath - High Precision Math for Arduino

**DeepMath** is a lightweight and dependency-free Arduino library by **Hafiz Amanudeen Pallimukku** for performing **high-precision decimal** and **large-number arithmetic** operations without using `float`, `double`, or complex string-based libraries like `sprintf`, `string`, or `stringstream`.

> Designed especially for memory-constrained microcontrollers like **ESP32-WROOM**, **ESP32-CAM**, **ATmega328**, etc., where native floating point operations are not reliable or precise for large values.

---

## ✨ Features

- ✅ Pure logic-based implementation (no floating point math)
- 🔢 Works with very large integers (`long long`, `unsigned long long`)
- 🔧 Manual implementations of:
  - Integer-to-string and string-to-integer conversion
  - Decimal point handling
  - Power, division, addition logic
- 🪶 Minimal dependencies (`Arduino.h`, `math.h`)
- 🚫 No dynamic memory (`malloc`, `new`, etc.)

---

## 🔧 Installation

### 🔹 Method 1: Manual

1. Download or clone this repository.
2. Move the folder into your Arduino `libraries` directory.

### 🔹 Method 2: ZIP Import

1. Open **Arduino IDE** → **Sketch** → **Include Library** → **Add .ZIP Library**.
2. Select the zipped **DeepMath** folder.

---

## 📘 Basic Usage

```cpp
#include <DeepMath.h>

DeepMath math;

void setup() {
  Serial.begin(9600);

  long long num = 1234567890123456789LL;

  // Convert large number to string
  String result = math.LtoS(num);
  Serial.println(result);

  // Convert string to large number
  Serial.println(math.StoL(result));

  // Analyse string representations
  Serial.println(math.AnalyseStr("34.567", 'T')); // Total digits: 6
  Serial.println(math.AnalyseStr("123.4567", '0')); // Remove decimal: 1234567
  Serial.println(math.AnalyseStr("123.4567", 'F')); // Digits before decimal: 3
  Serial.println(math.AnalyseStr("1234.567", '#')); // Integer part: 1234

  // Arithmetic operations (without float!)
  Serial.println(math.CALC("35.74537", '*', "1.223538", 0));     // Multiplication
  Serial.println(math.CALC("36.56776878", '/', "12.234567", 5)); // Division (precision = 5 digits)
  Serial.println(math.CALC("43.23849487", '+', "6.832734", 0));  // Addition
  Serial.println(math.CALC("68.323327", '-', "43.2367237", 0));  // Subtraction
}

void loop() {
  // Optional: continuous tasks
}
