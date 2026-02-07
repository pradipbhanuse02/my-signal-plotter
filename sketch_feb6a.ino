#include <Arduino.h>

void setup() {
  Serial.begin(9600);  // Start serial communication
}

void loop() {
  static int sample = 0;

  // Generate sine wave value (0–5V range) for A0
  float angle = (sample % 360) * PI / 180.0;   // convert degrees to radians
  float sineVoltage = (sin(angle) + 1) * 2.5;  // shift sine (-1..1) → (0..5V)

  // Print timestamp first
  Serial.print(millis());
  Serial.print(",");

  // Send simulated sine wave for A0
  Serial.print(sineVoltage, 3);

  // Read real voltages from A1–A7
  for (int pin = A1; pin <= A7; pin++) {
    int rawValue = analogRead(pin);                // 0–1023
    float voltage = rawValue * (5.0 / 1023.0);     // convert to volts
    Serial.print(",");
    Serial.print(voltage, 3);
  }

  Serial.println();  // End of line

  sample++;
  delay(2);  // ~50 Hz sine wave update
}