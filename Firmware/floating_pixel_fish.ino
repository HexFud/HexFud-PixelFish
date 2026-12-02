// Floating Pixel Fish - draft firmware (untested).
// ESP32-C6 + SSD1309 128x64 OLED, U8g2, Hall sensor feeding, weight saved in flash.

#include <Arduino.h>
#include <U8g2lib.h>
#include <Preferences.h>
#include "pins.h"

// Change this if the image looks flipped in the reflection
// (U8G2_R0, U8G2_R2, U8G2_MIRROR, U8G2_MIRROR_VERTICAL).
#define DISPLAY_ROT U8G2_R0

// Software SPI so any GPIO can be used. Switch to the HW SPI constructor later if you want speed.
U8G2_SSD1309_128X64_NONAME2_F_4W_SW_SPI u8g2(DISPLAY_ROT, PIN_OLED_SCK, PIN_OLED_MOSI,
                                              PIN_OLED_CS, PIN_OLED_DC, PIN_OLED_RES);
Preferences prefs;

const int W = 128, H = 64;
const uint8_t *FONTS[4] = {u8g2_font_5x7_tr, u8g2_font_6x10_tr, u8g2_font_9x15_tr, u8g2_font_10x20_tr};
const int FONT_H[4] = {7, 10, 15, 20};

struct Flake  { float x, y, v; bool on; };
struct Bubble { float x, y, v, r, p; bool on; };
enum { NF = 24, NB = 10 };
Flake flakes[NF];
Bubble bubbles[NB];

uint8_t weight = 0;                 // 0..16
float fx = 64, fy = 34;             // fish centre
int dir = -1;                       // -1 = facing left
uint32_t t = 0, lastFrame = 0, lastSave = 0, lastFeedMs = 0;
bool dirty = false, lastHall = false;

uint8_t stage() { return weight < 4 ? 0 : weight < 8 ? 1 : weight < 12 ? 2 : 3; }

const char *fishStr() {
  static char s[16];
  char e = stage() < 2 ? 'o' : (stage() == 2 ? '0' : '@');
  if (dir < 0) snprintf(s, sizeof s, "<%c)))><", e);
  else         snprintf(s, sizeof s, "><(((%c>", e);
  return s;
}

void spawnBubble(float x, float y) {
  for (auto &b : bubbles) {
    if (b.on) continue;
    b.on = true; b.x = x; b.y = y;
    b.r = 1 + random(2); b.v = 0.3f + random(30) / 100.0f; b.p = random(60) / 10.0f;
    return;
  }
}

void feed() {
  int n = 0;
  for (auto &f : flakes) {
    if (f.on || n >= 8) continue;
    f.on = true; f.x = 8 + random(112); f.y = 1 + random(4); f.v = 0.25f + random(20) / 100.0f;
    n++;
  }
}

bool anyFlake() { for (auto &f : flakes) if (f.on) return true; return false; }

void step() {
  t++;
  u8g2.setFont(FONTS[stage()]);
  float fw = u8g2.getStrWidth(fishStr()), hh = FONT_H[stage()] / 2.0f;

  Flake *tg = nullptr; float best = 1e9;
  for (auto &f : flakes)
    if (f.on) { float d = fabsf(f.x - fx) + fabsf(f.y - fy); if (d < best) { best = d; tg = &f; } }
  if (tg) {
    dir = tg->x < fx ? -1 : 1;
    if (fabsf(tg->x - fx) > 2) fx += dir * 0.9f;
    fy += (tg->y - fy) * 0.04f;
  } else {
    fx += dir * 0.35f;
    fy += (36 + sinf(t / 25.0f) * 5 - fy) * 0.03f;
  }
  if (fx < fw / 2 + 2)     { fx = fw / 2 + 2;     dir = 1; }
  if (fx > W - fw / 2 - 2) { fx = W - fw / 2 - 2; dir = -1; }
  fy = constrain(fy, 9 + hh, H - 5 - hh);

  for (auto &f : flakes) {
    if (!f.on) continue;
    f.y += f.v;
    if (fabsf(f.x - fx) < fw / 2 && fabsf(f.y - fy) < hh + 2) {
      f.on = false;
      if (weight < 16) { weight++; dirty = true; }
      spawnBubble(fx + (dir < 0 ? -fw / 2 : fw / 2), fy - hh);
    } else if (f.y > H - 3) f.on = false;
  }

  if (t % 150 == 0 && weight > 0 && !anyFlake()) { weight--; dirty = true; }   // digestion
  if (random(100) < 5) spawnBubble(8 + random(112), H - 6);
  for (auto &b : bubbles)
    if (b.on) { b.y -= b.v; b.x += sinf(t / 12.0f + b.p) * 0.25f; if (b.y < 9) b.on = false; }
}

void drawFrame() {
  u8g2.clearBuffer();
  u8g2.drawHLine(0, 6, W);                                   // water line

  u8g2.setFont(u8g2_font_6x10_tr);                           // seaweed
  u8g2.drawStr(24 + (int)(sinf(t / 18.0f + 24) * 1.5f), H - 1, "{");
  u8g2.drawStr(92 + (int)(sinf(t / 18.0f + 92) * 1.5f), H - 1, "}");

  for (auto &b : bubbles) if (b.on) u8g2.drawCircle((int)b.x, (int)b.y, (int)b.r);
  for (auto &f : flakes)  if (f.on) { u8g2.drawPixel((int)f.x, (int)f.y); u8g2.drawPixel((int)f.x + 1, (int)f.y); }

  u8g2.setFont(FONTS[stage()]);                              // fish
  const char *s = fishStr();
  u8g2.drawStr((int)(fx - u8g2.getStrWidth(s) / 2.0f), (int)(fy + FONT_H[stage()] / 2.0f), s);
  u8g2.sendBuffer();
}

void setup() {
  Serial.begin(115200);
  randomSeed(esp_random());
  pinMode(PIN_HALL_OUT, INPUT);        // external pull-up on the board if the sensor is open-drain
  prefs.begin("fish", false);
  weight = prefs.getUChar("w", 0);
  u8g2.begin();
  u8g2.setContrast(120);               // moderate contrast to limit burn-in
}

void loop() {
  bool hall = digitalRead(PIN_HALL_OUT) == (HALL_ACTIVE_LOW ? LOW : HIGH);
  if (hall && !lastHall && millis() - lastFeedMs > 300) { feed(); lastFeedMs = millis(); }
  lastHall = hall;
  if (Serial.available() && Serial.read() == 'f') feed();    // test without the magnet

  if (millis() - lastFrame >= 40) {                          // about 25 fps
    lastFrame = millis();
    step();
    drawFrame();
  }
  if (dirty && millis() - lastSave > 10000) {                // save at most every 10 s
    prefs.putUChar("w", weight);
    dirty = false; lastSave = millis();
  }
}
