
#include <Arduino.h>

class Config {
public:
  static constexpr uint8_t RELAY_PIN = 16;
  static constexpr uint8_t RELAY_READ_PIN = 17;

  static constexpr uint8_t MEASUREMENTS = 10;
  static constexpr uint32_t RELAY_RETURN_DELAY_MS = 1000;
  static constexpr uint32_t TIMEOUT_MS = 500;
};

volatile uint32_t relayStartedTime = 0;
volatile uint32_t relayResultTime = 0;
volatile bool measurementFinished = false;

void IRAM_ATTR relay_contact_isr() {
  if (!measurementFinished) {
    relayResultTime = micros() - relayStartedTime;
    measurementFinished = true;
  }
}

// Настройка GPIO и прерывания
void setupRelay() {
  pinMode(Config::RELAY_PIN, OUTPUT);
  pinMode(Config::RELAY_READ_PIN, INPUT_PULLUP);

  digitalWrite(Config::RELAY_PIN, LOW);

  attachInterrupt(digitalPinToInterrupt(Config::RELAY_READ_PIN), relay_contact_isr, RISING);
}

// Ожидание исходного состояния контакта
void waitForRelayReady() {
  while (digitalRead(Config::RELAY_READ_PIN) == HIGH) {
    delay(1);
  }
}

// Включение реле и фиксация времени начала
void startMeasurement() {
  measurementFinished = false;

  relayStartedTime = micros();

  digitalWrite(Config::RELAY_PIN, HIGH);
}

// Ожидание срабатывания реле с таймаутом
bool waitForMeasurement() {
  uint32_t waitStarted = millis();

  while (!measurementFinished) {
    if (millis() - waitStarted >= Config::TIMEOUT_MS) {
      return false;
    }
  }

  return true;
}

// Выключение реле
void turnOffRelay() { digitalWrite(Config::RELAY_PIN, LOW); }

// Вывод результата
void printMeasurement(uint8_t measurementNumber, bool success) {
  if (success) {
    uint32_t result = relayResultTime;

    Serial.print("Measurement ");
    Serial.print(measurementNumber);
    Serial.print(": ");
    Serial.print(result);
    Serial.println(" us");
  } else {
    Serial.println("ERROR: Relay timeout");
  }
}

// Пауза перед следующим измерением
void waitForRelayReturn() { delay(Config::RELAY_RETURN_DELAY_MS); }

void setup() {
  Serial.begin(115200);
  delay(1000);

  setupRelay();

  Serial.println("Relay measurement started");
}

void loop() {
  static uint8_t measurementAmount = 0;

  if (measurementAmount >= Config::MEASUREMENTS) {
    return;
  }

  waitForRelayReady();

  startMeasurement();

  bool success = waitForMeasurement();

  turnOffRelay();

  printMeasurement(measurementAmount + 1, success);

  measurementAmount++;

  waitForRelayReturn();
}
