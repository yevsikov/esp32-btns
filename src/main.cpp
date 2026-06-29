#include <Arduino.h>

constexpr uint8_t LED1_PIN = 5;
constexpr uint8_t LED2_PIN = 7;
constexpr uint8_t EXTERNAL_BUTTON_PIN = 8;
constexpr uint8_t BOOT_BUTTON_PIN = 0;

constexpr unsigned long DEBOUNCE_DELAY_MS = 50;
constexpr unsigned long FAST_BLINK_DELAY_MS = 200;
constexpr unsigned long SLOW_BLINK_DELAY_MS = 800;

// Два допустимі режими миготіння світлодіодів.
enum class BlinkMode {
  Fast,
  Slow,
};

// Поточний режим та попередні стани кнопок для обробки натискання по фронту.
BlinkMode currentMode = BlinkMode::Slow;
bool previousExternalButtonState = HIGH;
bool previousBootButtonState = HIGH;

// Читаємо зовнішню кнопку з pull-down: натискання дає HIGH.
bool isExternalPressed() {
  return digitalRead(EXTERNAL_BUTTON_PIN) == HIGH;
}

// BOOT-кнопка працює через internal pull-up: натискання дає LOW.
bool isBootPressed() {
  return digitalRead(BOOT_BUTTON_PIN) == LOW;
}

// Встановлюємо новий режим і одразу пишемо про це в Serial Monitor.
void setMode(BlinkMode mode, const char* message) {
  currentMode = mode;
  Serial.println(message);
}

// Повертає затримку для поточного режиму миготіння.
unsigned long currentBlinkDelay() {
  return currentMode == BlinkMode::Fast ? FAST_BLINK_DELAY_MS : SLOW_BLINK_DELAY_MS;
}

// Невелика пауза для підтвердження натискання і захисту від брязкоту контактів.
bool debounceExternalPress() {
  delay(DEBOUNCE_DELAY_MS);
  return isExternalPressed();
}

// Те саме підтвердження натискання, але для BOOT-кнопки.
bool debounceBootPress() {
  delay(DEBOUNCE_DELAY_MS);
  return isBootPressed();
}

// Перевіряємо обидві кнопки та перемикаємо режим лише один раз на натискання.
void pollButtons() {
  bool externalButtonState = digitalRead(EXTERNAL_BUTTON_PIN);
  if (previousExternalButtonState == LOW && externalButtonState == HIGH && debounceExternalPress()) {
    setMode(BlinkMode::Fast, "Mode: fast blink");
  }
  previousExternalButtonState = externalButtonState;

  bool bootButtonState = digitalRead(BOOT_BUTTON_PIN);
  if (previousBootButtonState == HIGH && bootButtonState == LOW && debounceBootPress()) {
    setMode(BlinkMode::Slow, "Mode: slow blink");
  }
  previousBootButtonState = bootButtonState;
}

// Миготіння через delay(), але з коротким опитуванням кнопок всередині паузи.
void blinkDelay(unsigned long durationMs) {
  const unsigned long stepMs = 10;
  unsigned long elapsedMs = 0;

  while (elapsedMs < durationMs) {
    pollButtons();
    delay(stepMs);
    elapsedMs += stepMs;
  }
}

// Налаштовуємо GPIO, Serial Monitor і початковий стан світлодіодів.
void setup() {
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(EXTERNAL_BUTTON_PIN, INPUT);
  pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);

  Serial.begin(115200);
  delay(200);
  Serial.println("Start: slow blink mode");

  previousExternalButtonState = digitalRead(EXTERNAL_BUTTON_PIN);
  previousBootButtonState = digitalRead(BOOT_BUTTON_PIN);

  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
}

// Основний цикл: перевіряємо кнопки та блимаємо світлодіодами у вибраному режимі.
void loop() {
  pollButtons();

  digitalWrite(LED1_PIN, HIGH);
  digitalWrite(LED2_PIN, HIGH);
  blinkDelay(currentBlinkDelay());

  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
  blinkDelay(currentBlinkDelay());
}
