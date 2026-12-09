
#include <Arduino.h>

#define LDR_PIN 4
unsigned long previousMillis = 0;
unsigned long adcIntervalMs = 2000;
const int LED_PIN = 9;

void setup()
{
  Serial.begin(115200);

  analogReadResolution(12);
  analogSetPinAttenuation(LDR_PIN, ADC_11db);
  pinMode(LED_PIN, OUTPUT);
}

void loop()
{
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= adcIntervalMs)
  {
    previousMillis = currentMillis;

    int rawValue = analogRead(LDR_PIN);
    float calculatedVoltage = (rawValue * 3100.0) / 4095.0;
    float measuredVoltage = analogReadMilliVolts(LDR_PIN);
    float error = 0;

    if (measuredVoltage != 0)
    {
      error = abs(calculatedVoltage - measuredVoltage) / measuredVoltage * 100.0;
    }

    Serial.print("RAW: ");
    Serial.println(rawValue);

    Serial.print("Calculated voltage: ");
    Serial.print(calculatedVoltage);
    Serial.println(" mV");

    Serial.print("analogReadMillivolts: ");
    Serial.print(measuredVoltage);
    Serial.println(" mV");

    Serial.print("Error: ");
    Serial.print(error);

    if (measuredVoltage < 500)
    {
      digitalWrite(LED_PIN, HIGH);
    }
    else
    {
      digitalWrite(LED_PIN, LOW);
    }
  }
}
