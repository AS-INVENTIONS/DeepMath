/**
 * DeepMath Library Example
 * ------------------------
 * This example demonstrates basic arithmetic operations with high precision
 * using the DeepMath library for Arduino.
 * 
 * Operations: Addition, Subtraction, Multiplication, and Division.
 */

#include <DeepMath.h>

DeepMath math;

void setup() {
  Serial.begin(9600);
  while (!Serial); // Wait for Serial Monitor to open

  Serial.println("--- DeepMath Library Demo ---");
  Serial.println();

  // 1. High Precision Addition
  // Standard float would lose precision here
  String addResult = math.CALC("123.456789", '+', "0.000011", 0);
  Serial.print("Addition: 123.456789 + 0.000011 = ");
  Serial.println(addResult); // Output: 123.456800

  // 2. Large Number Multiplication
  String multResult = math.CALC("123456.78", '*', "10.5", 0);
  Serial.print("Multiplication: 123456.78 * 10.5 = ");
  Serial.println(multResult); // Output: 1296296.190

  // 3. Precise Division (Setting result to 10 decimal places)
  // Dividing 10 by 3 usually gives 3.33 but we can define the precision
  String divResult = math.CALC("10", '/', "3", 10);
  Serial.print("Division (10/3 to 10 dec): ");
  Serial.println(divResult); // Output: 3.3333333333

  // 4. Subtraction with Negative Result
  String subResult = math.CALC("5.50", '-', "12.75", 0);
  Serial.print("Subtraction: 5.50 - 12.75 = ");
  Serial.println(subResult); // Output: -7.25

  // 5. Converting String to Long Long and vice versa
  long long bigNum = math.StoL("123456789012345");
  Serial.print("String to Long conversion: ");
  Serial.println(math.LtoS(bigNum));

  // 6. Analyzing a String
  const char* myNum = "456.78912";
  int decimals = math.AnalyseStr(myNum, 'F');
  Serial.print("Decimal digits in 456.78912: ");
  Serial.println(decimals); // Output: 5

  Serial.println();
  Serial.println("--- Demo Completed ---");
}

void loop() {
  // Nothing to do here
}
