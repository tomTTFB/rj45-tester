#include <Wire.h>
#include <tinyNeoPixel.h>

#define LED_PIN PIN_PA3
#define NUM_LEDS 8
#define MCP_ADDR 0x20

tinyNeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

void writeReg(byte reg, byte val) {
  Wire.beginTransmission(MCP_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

byte readReg(byte reg) {
  Wire.beginTransmission(MCP_ADDR);
  Wire.write(reg);
  Wire.endTransmission();
  Wire.requestFrom(MCP_ADDR, 1);
  return Wire.read();
}

void setup() {
  strip.begin();
  strip.setBrightness(20);
  strip.show();

  Wire.begin();

  writeReg(0x00, 0x7F);
  writeReg(0x12, 0x80);
  writeReg(0x01, 0x7F);
  writeReg(0x0D, 0x7F);
  pinMode(PIN_PA7, INPUT_PULLUP);
}

void loop() {
  for (int i = 0; i < 8; i++) {
    if (i == 7) {
      writeReg(0x00, 0x7F);
      writeReg(0x12, 0x00);
    } else {
      writeReg(0x00, 0x7F & ~(1 << i));
      writeReg(0x12, 0x80);
    }
    delay(5);

    byte portB = readReg(0x13);
    int hitCount = 0;
    bool matchedSamePin = false;

    for (int j = 0; j < 7; j++) {
      if ((portB & (1 << j)) == 0) {
        hitCount++;
        if (j == i) {
          matchedSamePin = true;
        }
      }
    }

    if (digitalRead(PIN_PA7) == LOW) {
      hitCount++;
      if (i == 7) {
        matchedSamePin = true;
      }
    }

    writeReg(0x00, 0x7F);
    writeReg(0x12, 0x80);

    if (hitCount == 0) {
      strip.setPixelColor(i, 255, 0, 0);     // red = open
    } else if (hitCount == 1 && matchedSamePin) {
      strip.setPixelColor(i, 0, 255, 0);     // green = ok
    } else if (hitCount == 1) {
      strip.setPixelColor(i, 0, 0, 255);     // blue = swap
    } else {
      strip.setPixelColor(i, 255, 180, 0);   // yellow = short
    }
  }

  strip.show();
  delay(200);
}