#include <Arduino.h>

class Config
{
public:
  static constexpr uint8_t LED_PIN = LED_BUILTIN;

  static constexpr uint32_t LED_INTERVAL_MS = 500;

  static constexpr uint8_t BUTTON_PIN = 0;
};

volatile bool button_pressed = false;
volatile uint32_t lastInterruptTime = 0;

constexpr uint32_t DEBOUNCE_DELAY_US = 50000; // 50 ms

void IRAM_ATTR button_isr()
{
  uint32_t currentTime = micros();

  if (currentTime - lastInterruptTime >= DEBOUNCE_DELAY_US)
  {
    if (digitalRead(Config::BUTTON_PIN) == LOW)
    {
      button_pressed = true;
    }

    lastInterruptTime = currentTime;
  }
}

enum class LedState
{
  Off,
  On
};

class Led
{
public:
  enum class LedRegime
  {
    Toggle = 0,
    On = 1,
    Off = 2
  };

  explicit Led(uint8_t led_pin, uint8_t button_pin)
      : led_pin(led_pin), button_pin(button_pin) {}

  void init()
  {
    pinMode(led_pin, OUTPUT);
    pinMode(button_pin, INPUT_PULLUP);
  };

  void set(LedState state)
  {
    this->state = state;
    digitalWrite(led_pin, state == LedState::On ? HIGH : LOW);
  };

  LedState getState() const
  {
    return this->state;
  };

  void toggleLed()
  {
    if (currentLedRegime == LedRegime::Toggle)
    {
      uint32_t currentTime = millis();

      if ((currentTime - lastToggleTime) >= Config::LED_INTERVAL_MS)
      {
        this->lastToggleTime = currentTime;
        set(state == LedState::Off ? LedState::On : LedState::Off);
      }
    }

    if (currentLedRegime == LedRegime::On && state == LedState::Off)
    {
      set(LedState::On);
    }

    if (currentLedRegime == LedRegime::Off && state == LedState::On)
    {
      set(LedState::Off);
    }
  };

  void changeLedRegime()
  {
    switch (currentLedRegime)
    {
    case LedRegime::Toggle:
      currentLedRegime = LedRegime::On;
      Serial.println(static_cast<uint8_t>(currentLedRegime));
      break;

    case LedRegime::On:
      currentLedRegime = LedRegime::Off;
      Serial.println(static_cast<uint8_t>(currentLedRegime));
      break;

    case LedRegime::Off:
      currentLedRegime = LedRegime::Toggle;
      Serial.println(static_cast<uint8_t>(currentLedRegime));
      break;
    }
  }

private:
  uint8_t led_pin;
  uint8_t button_pin;
  LedState state{LedState::Off};
  uint32_t lastToggleTime{0};
  LedRegime currentLedRegime{LedRegime::Toggle};
};

class LoopTimeMeasurer
{
public:
  LoopTimeMeasurer() {}
  void init()
  {
    Serial.begin(115200);
  };
  void registerStartTime()
  {
    this->startTime = micros();
  };
  void registerEndTime()
  {
    this->endTime = micros();

    totalTime += endTime - startTime;
    currentItaration += 1;
    if (currentItaration == 100000)
    {
      float loopTime = totalTime / 100000.0f;
      Serial.println("Loop time: " + String(loopTime) + " us");
      currentItaration = 0;
      totalTime = 0;
    }
  }

private:
  uint32_t currentItaration = 0;
  uint32_t startTime = 0;
  uint32_t endTime = 0;
  uint32_t totalTime = 0;
};

// Об'єкт світлодіода
Led led(Config::LED_PIN, Config::BUTTON_PIN);
LoopTimeMeasurer loopTimeMeasurer;

void setup()
{
  led.init();
  loopTimeMeasurer.init();
  attachInterrupt(digitalPinToInterrupt(Config::BUTTON_PIN),
                  button_isr,
                  CHANGE);
}

void loop()
{

  if (button_pressed)
  {
    led.changeLedRegime();
    button_pressed = false;
  }
  loopTimeMeasurer.registerStartTime();
  led.toggleLed();

  loopTimeMeasurer.registerEndTime();
};