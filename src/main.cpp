#include <Arduino.h>

// -- 1.Лічильник брязкоту кнопки за допомогою переривань (ISR) --

#define BUTTON_IN 16 // Кнопка підключена до GPIO 16

volatile uint32_t button_counter = 0; // volatile обов'язковий для змінних, які змінюються всередині ISR

uint32_t last_count = 0; // Змінна для відслідковування змін у головному циклі

// Швидка функція обробки переривань (ISR), яка розміщується в оперативній пам'яті (IRAM)
void IRAM_ATTR button_isr()
{
  button_counter++;
}

void setup()
{
  Serial.begin(115200);
  delay(1000);
  Serial.println("Button Pressed! 10 раз...");

  pinMode(BUTTON_IN, INPUT_PULLUP);

  // Прив'язка переривання. FALLING означає спрацьовування при натисканні (перехід з 1 в 0)
  attachInterrupt(digitalPinToInterrupt(BUTTON_IN), button_isr, FALLING);
}

void loop()
{
  if (button_counter != last_count)
  {
    last_count = button_counter;
    Serial.print("Button Pressed! Count: ");
    Serial.println(last_count);
  }

  delay(10);
}

// // -- 2.Простий захист від брязкоту --

// #define BUTTON_IN 16 // Кнопка підключена до GPIO 16

// int count = 0;
// int lastState = HIGH;

// void setup()
// {
//   Serial.begin(115200);
//   delay(1000);
//   Serial.println("Button Pressed! 10 раз...");

//   pinMode(BUTTON_IN, INPUT_PULLUP);
// }

// void loop()
// {
//   int currentState = digitalRead(BUTTON_IN);

//   // Фиксируем перехід  HIGH -> LOW
//   if (lastState == HIGH && currentState == LOW)
//   {
//     count++;
//     count = (count % 10);

//     Serial.print("Button Pressed! Count: ");
//     Serial.println(count + 1);

//     delay(50); // Захист від брязкоту (антибрязкотовий таймер)
//   }

//   lastState = currentState;
// }

// // --3. Класичний захист від брязкоту --
// #define BUTTON_IN 16
// int count = 0;

// int buttonState = HIGH;                 // Стан кнопки
// int lastReading = HIGH;                 // Попереднє зчитане значення кнопки
// unsigned long lastDebounceTime = 0;     // Час початку відліку антибрязкоту
// const unsigned long debounceDelay = 50; // Час стабілізації (50 мс)

// void setup()
// {
//   Serial.begin(115200);
//   delay(1000);
//   Serial.println("Button Pressed! 10 раз...");

//   pinMode(BUTTON_IN, INPUT_PULLUP);
// }

// void loop()
// {
//   // 1. Зчитуємо поточний стан кнопки
//   int reading = digitalRead(BUTTON_IN);

//   // 2. Якщо сигнал змінився — скидаємо таймер
//   if (reading != lastReading)
//   {
//     lastDebounceTime = millis();
//   }

//   // 3. Перевіряємо, чи пройшов час антибрязкоту
//   if ((millis() - lastDebounceTime) > debounceDelay)
//   {

//     // 4. Якщо стан кнопки стабільний — оновлюємо стан
//     if (reading != buttonState)
//     {
//       buttonState = reading;

//       // 5. Якщо кнопка натиснута (LOW) — збільшуємо лічильник
//       if (buttonState == LOW)
//       {
//         count++;
//         count = (count % 10);

//         Serial.print("Button Pressed! Count: ");
//         Serial.println(count + 1);
//       }
//     }
//   }
//   // 6. Зберігаємо поточне зчитане
//   lastReading = reading;
// }