#include <Arduino.h>

#define LED_1_PIN 15
#define LED_2_PIN 16
#define BUTTON_PIN 17
#define DEFAULT_BUTTON_PIN 0

uint8_t modeIndex = 0;

unsigned long firstModePreviousMillis = 0;
const unsigned long firstModeInterval = 200;
bool firstModeLedState = false;

unsigned long secondModePreviousMillis = 0;
const unsigned long secondModeInterval = 1000;
bool secondModeLedState = false;

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(DEFAULT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_1_PIN, OUTPUT);
  pinMode(LED_2_PIN, OUTPUT);
}

void loop()
{
  bool buttonState = digitalRead(BUTTON_PIN);
  bool zeroButtonState = digitalRead(DEFAULT_BUTTON_PIN);

  if (buttonState == LOW)
  {
    Serial.println(buttonState);
  }

  if (zeroButtonState == LOW)
  {
    Serial.println(zeroButtonState);
  }
  if (buttonState == LOW)
  {
    modeIndex = 0;
  }

  if (zeroButtonState == LOW)
  {
    modeIndex = 1;
  }

  unsigned long currentMillis = millis();

  if (modeIndex == 0)
  {
    if (currentMillis - firstModePreviousMillis >= firstModeInterval)
    {
      firstModePreviousMillis = currentMillis;
      firstModeLedState = !firstModeLedState;

      digitalWrite(LED_1_PIN, firstModeLedState ? HIGH : LOW);
      digitalWrite(LED_2_PIN, firstModeLedState ? HIGH : LOW);
    }
  }

  if (modeIndex == 1)
  {
    if (currentMillis - secondModePreviousMillis >= secondModeInterval)
    {
      secondModePreviousMillis = currentMillis;

      secondModeLedState = !secondModeLedState;

      digitalWrite(LED_1_PIN, secondModeLedState ? HIGH : LOW);
      digitalWrite(LED_2_PIN, secondModeLedState ? LOW : HIGH);
    }
  }
  delay(50);
};