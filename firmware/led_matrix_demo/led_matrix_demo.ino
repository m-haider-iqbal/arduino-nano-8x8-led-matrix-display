// Arduino Nano 8x8 LED matrix - reference firmware, V1.0.
// Recreated for the photographed prototype; verify actual wiring before upload.
// One LED per time slot, inactive lines high impedance. No external library.
#include <Arduino.h>

constexpr uint8_t ROWS[8] = {2, 3, 4, 5, 6, 7, 8, 9};
constexpr uint8_t COLS[8] = {10, 11, 12, A0, A1, A2, A3, A4};
constexpr bool ROWS_ARE_ANODES = true;
constexpr unsigned int PIXEL_US = 150;
constexpr unsigned long STARTUP_MS = 64UL * 85UL;
constexpr unsigned long DEMO_MS = 12000UL;

uint8_t pixels[8] = {}; // bit 7 is leftmost pixel
unsigned long startedAt;

const uint8_t heart[8] = {
  0b00000000, 0b01100110, 0b11111111, 0b11111111,
  0b01111110, 0b00111100, 0b00011000, 0b00000000
};
// 5x7 glyphs, one byte per column, bit 0 = top.
const uint8_t hello[][5] = {
  {0x7F, 0x08, 0x08, 0x08, 0x7F}, // H
  {0x7F, 0x49, 0x49, 0x49, 0x41}, // E
  {0x7F, 0x40, 0x40, 0x40, 0x40}, // L
  {0x7F, 0x40, 0x40, 0x40, 0x40}, // L
  {0x3E, 0x41, 0x41, 0x41, 0x3E}  // O
};

void clearPixels() {
  for (uint8_t r = 0; r < 8; ++r) pixels[r] = 0;
}
void setPixel(uint8_t r, uint8_t c) {
  pixels[r] |= uint8_t(0x80u >> c);
}
void releasePin(uint8_t pin) {
  digitalWrite(pin, LOW); // clear output latch and internal pull-up
  pinMode(pin, INPUT);
}
void scanFrame() {
  for (uint8_t r = 0; r < 8; ++r) {
    for (uint8_t c = 0; c < 8; ++c) {
      if (!(pixels[r] & (0x80u >> c))) {
        delayMicroseconds(PIXEL_US);
        continue;
      }
      const uint8_t source = ROWS_ARE_ANODES ? ROWS[r] : COLS[c];
      const uint8_t sink   = ROWS_ARE_ANODES ? COLS[c] : ROWS[r];
      digitalWrite(sink, LOW);
      pinMode(sink, OUTPUT);
      pinMode(source, OUTPUT);
      digitalWrite(source, HIGH);
      delayMicroseconds(PIXEL_US);
      releasePin(source); // turn LED off before releasing sink
      releasePin(sink);
    }
  }
}

uint8_t messageColumn(int index) {
  if (index < 0 || index >= 30 || index % 6 == 5) return 0;
  return hello[index / 6][index % 6];
}

void render(unsigned long elapsed) {
  clearPixels();
  // Walk every pixel to reveal mapping or solder defects.
  if (elapsed < STARTUP_MS) {
    uint8_t i = uint8_t(elapsed / 85UL);
    setPixel(i / 8, i % 8);
    return;
  }
  unsigned long t = (elapsed - STARTUP_MS) % DEMO_MS;
  if (t < 2200UL) {
    for (uint8_t r = 0; r < 8; ++r) pixels[r] = heart[r];
  } else if (t < 4400UL) {
    for (uint8_t r = 0; r < 8; ++r)
      pixels[r] = ((r + t / 400UL) & 1u) ? 0xAA : 0x55;
  } else if (t < 6600UL) {
    uint8_t offset = uint8_t((t - 4400UL) / 140UL) % 8;
    for (uint8_t r = 0; r < 8; ++r) setPixel(r, (r + offset) % 8);
  } else {
    int pos = int((t - 6600UL) / 130UL) - 8;
    for (uint8_t c = 0; c < 8; ++c) {
      uint8_t column = messageColumn(pos + c);
      for (uint8_t r = 0; r < 7; ++r)
        if (column & (1u << r)) setPixel(r, c);
    }
  }
}

void setup() {
  for (uint8_t i = 0; i < 8; ++i) {
    releasePin(ROWS[i]);
    releasePin(COLS[i]);
  }
  startedAt = millis();
}

void loop() {
  render(millis() - startedAt);
  scanFrame();
}
