#include <Arduino.h>

class Config
{
public:
  static constexpr uint8_t FIRST_LED_PIN = 18;
  static constexpr uint8_t SECOND_LED_PIN = 17;
  static constexpr uint8_t THIRD_LED_PIN = 16;
  static constexpr uint8_t FOURTH_LED_PIN = 15;
  static constexpr uint32_t FIRST_LED_INTERVAL_MS = 200;
  static constexpr uint32_t SECOND_LED_INTERVAL_MS = 500;
  static constexpr uint32_t THIRD_LED_INTERVAL_MS = 1000;
  static constexpr uint32_t FOURTH_LED_INTERVAL_MS = 1000;
};

enum class LedState
{
  Off,
  On
};

class Led
{
public:
  explicit Led(uint8_t led_pin, uint32_t interval)
      : led_pin(led_pin), interval(interval) {}

  void init()
  {
    pinMode(led_pin, OUTPUT);
  };

  void set(LedState state)
  {
    this->state = state;
    digitalWrite(led_pin, state == LedState::On ? HIGH : LOW);
  };

  LedState getState() const
  {
    return state;
  };

  void toggleLed()
  {

    uint32_t currentTime = millis();

    if ((currentTime - lastToggleTime) >= interval)
    {
      this->lastToggleTime = currentTime;
      set(state == LedState::Off ? LedState::On : LedState::Off);
    }
  };

private:
  uint8_t led_pin;
  uint32_t interval;
  LedState state{LedState::Off};
  uint32_t lastToggleTime{0};
};

Led first_led(Config::FIRST_LED_PIN, Config::FIRST_LED_INTERVAL_MS);
Led second_led(Config::SECOND_LED_PIN, Config::SECOND_LED_INTERVAL_MS);
Led third_led(Config::THIRD_LED_PIN, Config::THIRD_LED_INTERVAL_MS);
Led fourth_led(Config::FOURTH_LED_PIN, Config::FOURTH_LED_INTERVAL_MS);

void setup()
{
  first_led.init();
  second_led.init();
  third_led.init();
  fourth_led.init();
};

void loop()
{
  first_led.toggleLed();
  second_led.toggleLed();
  third_led.toggleLed();
  fourth_led.toggleLed();
};