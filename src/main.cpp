#include <Arduino.h>
#include "Freenove_WS2812_Lib_for_ESP32.h"

constexpr uint8_t LEDS_COUNTS = 8;  // The number of led
constexpr uint8_t LEDS_PIN    = 48; // The pin connected to the Freenove 8 led strip
constexpr uint8_t CHANNEL     = 0;  // The RMT Channel

Freenove_ESP32_WS2812 strip = Freenove_ESP32_WS2812(LEDS_COUNTS, LEDS_PIN, CHANNEL, TYPE_GRB);

const uint8_t color_table[5][3] = { {255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 255}, {0, 0, 0} };

int delayval = 100;

void setup() {
  Serial.begin(115200);
  strip.begin();
  strip.setBrightness(10);
  Serial.printf("LED Strip started on GPIO%d\n", LEDS_PIN);
}

void loop() {
  for (int j=0; j<sizeof(color_table)/sizeof(color_table[0]); j++) {
    for (int i=0; i < LEDS_COUNTS; i++) {
      strip.setLedColorData(i, color_table[j][0], color_table[j][1], color_table[j][2]);
      strip.show();
      delay(delayval);
    }
    delay(500);
  }
}