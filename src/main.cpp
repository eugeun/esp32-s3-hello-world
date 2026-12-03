#include <Arduino.h>

constexpr byte LED_PINS[]     = {38, 39, 40};
constexpr byte LED_CHANNELS[] = {0, 1, 2};
constexpr size_t LED_COUNT    = sizeof(LED_PINS) / sizeof(LED_PINS[0]);

constexpr uint32_t PWM_FREQ_HZ  = 1000;
constexpr uint8_t  PWM_BITS     = 8;
constexpr uint32_t MAX_DUTY     = (1 << PWM_BITS) - 1;

constexpr uint32_t COLOR_CHANGE_MS = 1500;

void setColor(byte r, byte g, byte b ) {
  ledcWrite(LED_PINS[0], MAX_DUTY-r);
  ledcWrite(LED_PINS[1], MAX_DUTY-g);
  ledcWrite(LED_PINS[2], MAX_DUTY-b);
}

void setup() {
  for(int i=0; i < 3; i++) {
    ledcAttachChannel(LED_PINS[i], PWM_FREQ_HZ, PWM_BITS, LED_CHANNELS[i]);
  }
}

void loop() {
  byte red = random(0, MAX_DUTY + 1);
  byte green = random (0, MAX_DUTY + 1);
  byte blue = random (0, MAX_DUTY + 1);

  setColor(red, green, blue);
  delay(COLOR_CHANGE_MS);
}