#include <Arduino.h>

class Config {
public:
  static constexpr uint8_t ADC_POT_PIN = 16;
  static constexpr uint32_t PWM_PERIOD_TIME = 10000; // 10 micros
  static constexpr uint8_t MOTOR_PIN = 17;
};

uint32_t lastSwitchTime = 0;
bool pinState = LOW;
void setup() {
  Serial.begin(115200);

  pinMode(Config::ADC_POT_PIN, INPUT);
  pinMode(Config::MOTOR_PIN, OUTPUT);

  analogReadResolution(12);

  analogSetAttenuation(ADC_11db);
}

void loop() {
  uint32_t potValue = analogRead(Config::ADC_POT_PIN);
  uint32_t highTime = map(potValue, 0, 4095, 0, Config::PWM_PERIOD_TIME);
  uint32_t lowTime = Config::PWM_PERIOD_TIME - highTime;

  uint32_t currentTime = micros();

  if (highTime == 0) {
    if (pinState != LOW) {
      pinState = LOW;
      digitalWrite(Config::MOTOR_PIN, LOW);
      lastSwitchTime = currentTime;
    }
    return;
  }

  if (highTime >= Config::PWM_PERIOD_TIME) {
    if (pinState != HIGH) {
      pinState = HIGH;
      digitalWrite(Config::MOTOR_PIN, HIGH);
      lastSwitchTime = currentTime;
    }
    return;
  }

  if (pinState == LOW && currentTime - lastSwitchTime >= lowTime) {
    pinState = HIGH;
    digitalWrite(Config::MOTOR_PIN, HIGH);
    lastSwitchTime = currentTime;
    return;
  };

  if (pinState == HIGH && currentTime - lastSwitchTime >= highTime) {
    pinState = LOW;
    digitalWrite(Config::MOTOR_PIN, LOW);
    lastSwitchTime = currentTime;
    return;
  }
}