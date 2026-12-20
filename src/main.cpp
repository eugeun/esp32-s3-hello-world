#include <Arduino.h>
#include "Freenove_WS2812_Lib_for_ESP32.h"

constexpr uint8_t LED_COUNT     = 8;  // The number of leds
constexpr uint8_t LED_STRIP_PIN = 48; // The pin connected to the Freenove 8 led strip
constexpr uint8_t RMT_CHANNEL   = 0;  // The RMT Channel

struct Color {
  uint8_t r;
  uint8_t g;
  uint8_t b;
};

constexpr Color COLORS[] = {
  {255,   0,   0}, // red
  {  0, 255,   0}, // green
  {  0,   0, 255}, // blue
  {255, 255, 255}, // white
  {  0,   0,   0}, // off
};

constexpr uint8_t COLOR_COUNT = 256;

constexpr unsigned long SWEEP_PAUSE_MS = 5;

Freenove_ESP32_WS2812 strip = Freenove_ESP32_WS2812(LED_COUNT, LED_STRIP_PIN, RMT_CHANNEL, TYPE_GRB);

size_t currentColor = 0;

unsigned long lastStepMs    = 0;
unsigned long stepIntervalMs = 0; // 0 -> the very first step runs immediately

void setup() {
  Serial.begin(115200);
  strip.begin();
  strip.setBrightness(20);
  Serial.printf("LED Strip started on GPIO%d\n", LED_STRIP_PIN);
}

void loop() {
  unsigned long now = millis();
  if (now - lastStepMs < stepIntervalMs) {
    return; // not time yet
  }
  lastStepMs = now;

  for (uint8_t i = 0; i< LED_COUNT; i++) {
    strip.setLedColorData(i, strip.Wheel( (i*COLOR_COUNT / LED_COUNT+currentColor) & COLOR_COUNT ));
  }

  strip.show();
  Serial.printf("color: %u\n", (unsigned)currentColor);
  currentColor = (currentColor + 1) % COLOR_COUNT;

  stepIntervalMs = SWEEP_PAUSE_MS;
}
