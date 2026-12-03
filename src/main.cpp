#include <Arduino.h>

const byte ledPins[] = {38, 39, 40};
const byte channels[] = {0, 1, 2};
byte red, blue, green;

void setColor(byte r, byte g, byte b ) {
  ledcWrite(ledPins[0], 255-r);
  ledcWrite(ledPins[1], 255-g);
  ledcWrite(ledPins[2], 255-b);
}

void setup() {
  for(int i=0; i < 3; i++) {
    ledcAttachChannel(ledPins[i], 1000, 8, channels[i]);
  }
}

void loop() {
  red = random(0, 256);
  green = random (0, 256);
  blue = random (0, 256);

  setColor(red, green, blue);
  delay(1000);
}