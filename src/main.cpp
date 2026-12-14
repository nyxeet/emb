#include <Arduino.h>

#define ADC_PIN 4
#define RELLAY_PIN 9
#define VREF 3100
#define ADC_RESOLUTION 4095

#define UPPER_INTERVAL 1400
#define LOWER_INTERVAL 1200

unsigned long previousMillis = 0;
unsigned long adcIntervalMs = 2000;

bool rellayState = false;

int RawToMillivolts(int adcRawData)
{
  return ((long)adcRawData * VREF) / ADC_RESOLUTION;
}

float calcRelativeErrorPercent(int calcVoltageMv, int calibVoltageMv)
{
  if (calibVoltageMv == 0)
  {
    return 0.0;
  }
  return ((float)abs(calcVoltageMv - calibVoltageMv) * 100.0) / calibVoltageMv;
}

void setup()
{
  // Start the Serial Monitor
  Serial.begin(115200);
  delay(1000);

  // Set the ADC resolution to 12 bits (0-4095)
  analogReadResolution(12);

  analogSetAttenuation(ADC_11db);
  pinMode(RELLAY_PIN, OUTPUT);
}

void loop()
{
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= adcIntervalMs)
  {
    previousMillis = currentMillis;

    // Read the ADC RAW value
    int adcRawData = analogRead(ADC_PIN);
    // Convert the RAW value to millivolts
    int calcVoltageMv = RawToMillivolts(adcRawData);
    // Read the millivolts
    int calibVoltageMv = analogReadMilliVolts(ADC_PIN);

    float relErrorPercent = calcRelativeErrorPercent(calcVoltageMv, calibVoltageMv);

    Serial.printf("ADC value %d, Millivolts %d , Millivolts %d, Relative Error %.1f%%\n", adcRawData, calcVoltageMv, calibVoltageMv, relErrorPercent);

    if (!rellayState && calcVoltageMv > UPPER_INTERVAL)
    {
      rellayState = true;
      digitalWrite(RELLAY_PIN, HIGH);
    }
    else if (rellayState && calcVoltageMv < LOWER_INTERVAL)
    {
      rellayState = false;
      digitalWrite(RELLAY_PIN, LOW);
    }
  }
}