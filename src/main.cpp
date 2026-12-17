#include <Arduino.h>
#include "Freenove_WS2812_Lib_for_ESP32.h"

constexpr int LEDS_COUNTS = 8;  // The number of led
constexpr int LEDS_PIN    = 48; // The pin connected to the Freenove 8 led strip
constexpr int CHANNEL     = 0;  // The RMT Channel

Freenove_ESP32_WS2812 strip = Freenove_ESP32_WS2812(LEDS_COUNTS, LEDS_PIN, CHANNEL, TYPE_GRB);

u_int8_t m_color[5][3] = { {255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 255}, {0, 0, 0} };

int delayval = 100;

void setup() {
  Serial.begin(115200);
  strip.begin();
  strip.setBrightness(10);
  Serial.printf("LED Strip started on GPIO%d\n", LEDS_PIN);
}

void loop() {
  for (int j=0; j<5; j++) {
    for (int i=0; i < LEDS_COUNTS; i++) {
      strip.setLedColorData(i, m_color[j][0], m_color[j][1], m_color[j][2]);
      strip.show();
      delay(delayval);
    }
    delay(500);
  }
}