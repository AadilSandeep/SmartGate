// Replace these with your actual Blynk credentials
#define BLYNK_TEMPLATE_ID "TMPL3yKlBmV9r"
#define BLYNK_TEMPLATE_NAME "Smart Lock"
#define BLYNK_AUTH_TOKEN "YALeZZ7n0nDR-jOjXNBwYuvJ-o2cTBnr"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

// Wokwi's simulated WiFi network
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

Servo lockServo;
const int servoPin = 19;

// This function runs every time the V0 widget (Switch) changes state
BLYNK_WRITE(V0) {
  int buttonState = param.asInt(); // Read the switch state (0 or 1)

  if (buttonState == 1) {
    lockServo.write(90); // Rotate to 90° to unlock
    Serial.println("Door Unlocked");
    Blynk.virtualWrite(V1, "Door Unlocked"); // Send text to dashboard
  } else {
    lockServo.write(0);  // Return to 0° to lock
    Serial.println("Door Locked");
    Blynk.virtualWrite(V1, "Door Locked");   // Send text to dashboard
  }
}

void setup() {
  Serial.begin(115200);
  
  // Initialize the servo motor
  lockServo.attach(servoPin);
  lockServo.write(0); // Ensure door starts in the locked position
  
  // Connect to WiFi and Blynk Cloud
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();
}