#include <Arduino.h>

// BTS7960 Motor Driver Pins
#define RPWM 5 // Right PWM (Forward)
#define LPWM 6 // Left PWM (Reverse)
#define R_EN 7 // Right Enable
#define L_EN 8 // Left Enable

// Selector Switch Pins
#define PIN_NAIK 2  // Up position
#define PIN_TURUN 4 // Down position

// Motor speed (0-255)
#define MOTOR_SPEED 255

void setup()
{
    // Set motor driver pins as output
    pinMode(RPWM, OUTPUT);
    pinMode(LPWM, OUTPUT);
    pinMode(R_EN, OUTPUT);
    pinMode(L_EN, OUTPUT);

    // Set selector pins as input with pullup
    pinMode(PIN_NAIK, INPUT_PULLUP);
    pinMode(PIN_TURUN, INPUT_PULLUP);

    // Enable motor driver
    digitalWrite(R_EN, HIGH);
    digitalWrite(L_EN, HIGH);

    // Initialize serial for debugging (optional)
    Serial.begin(9600);
}

void loop()
{
    // Read selector positions (LOW when selected due to pullup)
    bool naik = !digitalRead(PIN_NAIK);
    bool turun = !digitalRead(PIN_TURUN);

    if (naik)
    {
        // Motor forward (Naik/Up)
        analogWrite(RPWM, MOTOR_SPEED);
        analogWrite(LPWM, 0);
        Serial.println("Motor NAIK (Up)");
    }
    else if (turun)
    {
        // Motor reverse (Turun/Down)
        analogWrite(RPWM, 0);
        analogWrite(LPWM, MOTOR_SPEED);
        Serial.println("Motor TURUN (Down)");
    }
    else
    {
        // Motor stop (Off)
        analogWrite(RPWM, 0);
        analogWrite(LPWM, 0);
        Serial.println("Motor OFF");
    }

    delay(50); // Small delay for stability
}