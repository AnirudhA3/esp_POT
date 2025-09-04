#include <Arduino.h>

// Define a structure to hold LED control data
struct LedControl {
  int potPin;       // Potentiometer pin
  int ledPin;       // LED pin
  int potValue;     // Raw ADC value
  int ledValue;     // PWM duty cycle
  bool ledOn;       // Flag to indicate LED ON/OFF
  unsigned long lastUpdate; // For non-blocking timing
  int interval;     // Update interval (ms)
};

// Create an instance
LedControl ledCtrl = {
  .potPin = 34,
  .ledPin = 2,
  .potValue = 0,
  .ledValue = 0,
  .ledOn = true,
  .lastUpdate = 0,
  .interval = 20
};

// potPin=34, ledPin=2 (onboard), update every ms

void setup() {
  // Configure PWM channel
  ledcSetup(0,10000, 12);         // channel 0, 10kHz, 12-bit resolution
  ledcAttachPin(ledCtrl.ledPin, 0); // attach LED pin to channel 0

  // Initialize Serial Monitor
  Serial.begin(115200);
}

void loop() {
  unsigned long now = millis();

  // Check if it's time to update (non-blocking)
  if (now - ledCtrl.lastUpdate >= ledCtrl.interval) {
    ledCtrl.lastUpdate = now;

    // Read potentiometer
    ledCtrl.potValue = analogRead(ledCtrl.potPin);


    ledCtrl.ledValue = constrain(ledCtrl.potValue, 0, 4095);

    // Check flag to decide LED state
    if (ledCtrl.ledOn) {
      ledcWrite(0, ledCtrl.ledValue); // Adjust brightness
    } 

    // Print ADC, PWM, and duty cycle values every 100 ms
    static unsigned long lastPrintTime = 0;
    if (now - lastPrintTime >= 1000) {
      lastPrintTime = now;
      Serial.print("ADC Value: ");
      Serial.print(ledCtrl.potValue);
      Serial.print(" | Duty Cycle: ");
      Serial.print((ledCtrl.ledValue / 4095.0) * 100);
      Serial.println("%");
    }
  }
}
