#include <Arduino.h>

class Config {
public:
  static constexpr uint8_t IN_RELLAY_PIN = 16;
  static constexpr uint8_t READ_RELLAY_NO_PIN = 17;
  static constexpr uint32_t DEBOUNCE_DELAY_US = 5000;
};

volatile uint32_t relayStartedTime = 0;
volatile uint32_t relayResultTime = 0;
volatile bool measurementFinished = false;
volatile uint32_t lastInterruptTime = 0;
volatile uint8_t measurementAmount = 0;

void IRAM_ATTR relay_contact_isr() {
  uint32_t timeNow = micros();

  if (timeNow - lastInterruptTime < Config::DEBOUNCE_DELAY_US) {
    return;
  }

  lastInterruptTime = timeNow;

  if (digitalRead(Config::READ_RELLAY_NO_PIN) == LOW) {
    uint32_t relayOpenedTime = micros();

    relayResultTime = relayOpenedTime - relayStartedTime;
    measurementFinished = true;
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(Config::IN_RELLAY_PIN, OUTPUT);
  pinMode(Config::READ_RELLAY_NO_PIN, INPUT_PULLUP);

  digitalWrite(Config::IN_RELLAY_PIN, LOW);

  attachInterrupt(digitalPinToInterrupt(Config::READ_RELLAY_NO_PIN), relay_contact_isr, CHANGE);
}

void loop() {
  if (measurementAmount >= 10) {
    return;
  }

  if (relayStartedTime == 0 && !measurementFinished) {
    relayStartedTime = micros();
    digitalWrite(Config::IN_RELLAY_PIN, HIGH);
  }

  if (measurementFinished) {
    Serial.print("Relay activation time: ");
    Serial.print(relayResultTime);
    Serial.println(" us");

    digitalWrite(Config::IN_RELLAY_PIN, LOW);
    measurementFinished = false;
    relayStartedTime = 0;
    measurementAmount += 1;
  }
}