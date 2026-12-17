#include <Arduino.h>
#include "Freenove_WS2812_Lib_for_ESP32.h"

constexpr uint8_t LEDS_COUNTS = 8;  // The number of led
constexpr uint8_t LEDS_PIN    = 48; // The pin connected to the Freenove 8 led strip
constexpr uint8_t CHANNEL     = 0;  // The RMT Channel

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

Freenove_ESP32_WS2812 strip = Freenove_ESP32_WS2812(LEDS_COUNTS, LEDS_PIN, CHANNEL, TYPE_GRB);

int delayval = 100;

void setup() {
  Serial.begin(115200);
  strip.begin();
  strip.setBrightness(10);
  Serial.printf("LED Strip started on GPIO%d\n", LEDS_PIN);
}

void loop() {
  for (int j=0; j < COLOR_COUNT; j++) {
    for (int i=0; i < LEDS_COUNTS; i++) {
      strip.setLedColorData(i, COLORS[j].r, COLORS[j].g, COLORS[j].b);
      strip.show();
      delay(delayval);
    }
    delay(500);
  }
}