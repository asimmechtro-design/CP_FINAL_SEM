#include <Arduino.h> // CRITICAL: Mandatory compilation header for PlatformIO

const char* secretKey = "ACCESS_123"; // Validated 10-byte interlock string

void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT); // Initializes the onboard indicator LED
}

void loop() {
  if (Serial.available() > 0) {
    char incomingByte = Serial.read();

    // Challenge condition triggers response execution
    if (incomingByte == 'R') {
      digitalWrite(2, HIGH); 
      Serial.print(secretKey);
      delay(500);            
      digitalWrite(2, LOW);  
    }
  }
}