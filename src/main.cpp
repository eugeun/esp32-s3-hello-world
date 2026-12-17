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

constexpr int LED_MS   = 100;
constexpr int COLOR_MS = 500;

uint8_t lastLED        = 0;
uint8_t lastColor      = 0;

unsigned long lastLEDCheck   = 0;
unsigned long lastColorCheck = 0;

void setup() {
  Serial.begin(115200);
  strip.begin();
  strip.setBrightness(10);
  unsigned long now = millis();
  strip.setLedColorData(lastLED, COLORS[lastColor].r, COLORS[lastColor].g, COLORS[lastColor].b);
  strip.show();
  lastLEDCheck = now;
  lastColorCheck = now;
  Serial.printf("LED Strip started on GPIO%d\n", LEDS_PIN);
}

void loop() {
  unsigned long now = millis();
  if ( (now - lastLEDCheck > LED_MS) && (now - lastColorCheck > COLOR_MS) ) {
    lastLED = (lastLED < LEDS_COUNTS-1) ? ++lastLED : 0;
    strip.setLedColorData(lastLED, COLORS[lastColor].r, COLORS[lastColor].g, COLORS[lastColor].b);
    strip.show();
    lastLEDCheck = now;
    Serial.printf("lastLED: %d\n", lastLED);
  }
  if ( (now - lastColorCheck > COLOR_MS) && (lastLED == LEDS_COUNTS - 1)) {
    lastColor = (lastColor < COLOR_COUNT-1) ? ++lastColor : 0;
    lastColorCheck = now;
    Serial.printf("lastColor: %d\n", lastColor);
  }
}