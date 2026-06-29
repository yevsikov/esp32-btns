#include <Arduino.h>

constexpr uint8_t LED1_PIN = 5;
constexpr uint8_t LED2_PIN = 7;
constexpr uint8_t EXTERNAL_BUTTON_PIN = 8;
constexpr uint8_t BOOT_BUTTON_PIN = 0;

constexpr unsigned long DEBOUNCE_DELAY_MS = 50;
constexpr unsigned long FAST_BLINK_DELAY_MS = 200;
constexpr unsigned long SLOW_BLINK_DELAY_MS = 800;

enum class BlinkMode {
  Fast,
  Slow,
};

void setup() {

}

void loop() {

}
