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

constexpr size_t COLOR_COUNT = sizeof(COLORS) / sizeof(COLORS[0]);

constexpr unsigned long LED_STEP_MS   = 100; // Delay after each led is lit
constexpr unsigned long SWEEP_PAUSE_MS = 500; // Extra delay after the last led of a sweep

Freenove_ESP32_WS2812 strip = Freenove_ESP32_WS2812(LED_COUNT, LED_STRIP_PIN, RMT_CHANNEL, TYPE_GRB);

size_t currentLed        = 0;
size_t currentColorIndex = 0;

unsigned long lastStepMs    = 0;
unsigned long stepIntervalMs = 0; // 0 -> the very first step runs immediately

void setLed(size_t index, const Color& color) {
  strip.setLedColorData(index, color.r, color.g, color.b);
  strip.show();
}

void setup() {
  Serial.begin(115200);
  strip.begin();
  strip.setBrightness(10);
  Serial.printf("LED Strip started on GPIO%d\n", LED_STRIP_PIN);
}

void loop() {
  unsigned long now = millis();
  if (now - lastStepMs < stepIntervalMs) {
    return; // not time yet
  }
  lastStepMs = now;

  setLed(currentLed, COLORS[currentColorIndex]);
  Serial.printf("led: %u, color: %u\n", (unsigned)currentLed, (unsigned)currentColorIndex);

  currentLed = (currentLed + 1) % LED_COUNT;
  stepIntervalMs = LED_STEP_MS;

  if (currentLed == 0) { // sweep finished: pause, then start the next colour
    currentColorIndex = (currentColorIndex + 1) % COLOR_COUNT;
    stepIntervalMs += SWEEP_PAUSE_MS;
  }
}
