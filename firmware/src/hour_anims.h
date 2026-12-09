// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 andreasaccomani - Parologio
#pragma once
#include <FastLED.h>
#include "config.h"

// Animazioni allo scoccare dell'ora (tutta la griglia, circa 4,5 secondi)
namespace hanim {

enum Kind : uint8_t { OFF, RAINBOW, FIREWORKS, WAVES, SPIRAL, CONFETTI, CURTAIN, HEART, RANDOM, COUNT };
const uint32_t DURATION = 4500;

static CRGB buf[GRID_H][GRID_W];
static uint8_t kind = RAINBOW;
static uint32_t start = 0;
static bool running = false;

struct Rocket { uint8_t x, y, hue; uint16_t t0; };
static Rocket rockets[5];

inline void begin(uint8_t k) {
  if (k == RANDOM || k == OFF || k >= COUNT) k = random8(RAINBOW, RANDOM);
  kind = k;
  start = millis();
  running = true;
  for (auto &r : buf) for (auto &c : r) c = CRGB::Black;
  for (uint8_t i = 0; i < 5; i++) rockets[i] = {(uint8_t)random8(2, 10), (uint8_t)random8(2, 6), random8(), (uint16_t)(i * 650 + random8(200))};
}

inline bool active() {
  if (running && millis() - start >= DURATION) running = false;
  return running;
}

inline void fadeBuf(uint8_t by) { for (auto &r : buf) for (auto &c : r) c.fadeToBlackBy(by); }

// posizione lungo una spirale dal bordo verso il centro (0..143)
inline uint8_t spiralRank(uint8_t x, uint8_t y) {
  uint8_t l = min(min(x, y), min((uint8_t)(GRID_W - 1 - x), (uint8_t)(GRID_H - 1 - y)));
  uint8_t n = GRID_W - 2 * l;                      // lato dell'anello
  uint8_t before = GRID_W * GRID_H - n * n;        // celle degli anelli esterni
  uint8_t a = x - l, b = y - l, e = n - 1, p;
  if (b == 0) p = a;                               // lato in alto, verso destra
  else if (a == e) p = e + b;                      // lato destro, verso il basso
  else if (b == e) p = 2 * e + (e - a);            // lato in basso, verso sinistra
  else p = 3 * e + (e - b);                        // lato sinistro, verso l'alto
  return before + p;
}

static const uint16_t HEART_ROWS[GRID_H] = {
  0b000000000000, 0b001100001100, 0b011110011110, 0b111111111111, 0b111111111111, 0b111111111111,
  0b011111111110, 0b001111111100, 0b000111111000, 0b000011110000, 0b000001100000, 0b000000000000};

inline void draw(CRGB out[GRID_H][GRID_W]) {
  uint32_t t = millis() - start;
  switch (kind) {
    case FIREWORKS: {
      fadeBuf(60);
      for (auto &r : rockets) {
        if (t < r.t0) continue;
        uint32_t a = t - r.t0;
        if (a < 600) {                              // salita
          uint8_t y = GRID_H - 1 - (uint8_t)((GRID_H - 1 - r.y) * a / 600);
          buf[y][r.x] = CRGB(255, 180, 80);
        } else if (a < 2000) {                      // esplosione ad anello
          float rad = (a - 600) / 1400.0f * 6.0f;
          uint8_t v = 255 - (a - 600) * 255 / 1400;
          for (uint8_t y = 0; y < GRID_H; y++)
            for (uint8_t x = 0; x < GRID_W; x++) {
              float d = sqrtf((x - r.x) * (x - r.x) + (y - r.y) * (y - r.y));
              if (fabsf(d - rad) < 0.7f) buf[y][x] = CHSV(r.hue + random8(30), 200, v);
            }
        }
      }
      break;
    }
    case WAVES:
      for (uint8_t y = 0; y < GRID_H; y++)
        for (uint8_t x = 0; x < GRID_W; x++) {
          float d = sqrtf((x - 5.5f) * (x - 5.5f) + (y - 5.5f) * (y - 5.5f));
          uint8_t w = cubicwave8((uint8_t)(d * 40 - t / 3));
          buf[y][x] = CHSV((uint8_t)(d * 18 + t / 12), 230, w);
        }
      break;
    case SPIRAL: {
      // si accende dal bordo al centro, poi si spegne nello stesso verso
      uint16_t on = min<uint32_t>(144, t * 144 / 2000);
      uint16_t off = t > 2600 ? min<uint32_t>(144, (t - 2600) * 144 / 1700) : 0;
      for (uint8_t y = 0; y < GRID_H; y++)
        for (uint8_t x = 0; x < GRID_W; x++) {
          uint8_t k = spiralRank(x, y);
          buf[y][x] = (k < on && k >= off) ? CRGB(CHSV(k * 2 + t / 10, 240, 255)) : CRGB::Black;
        }
      break;
    }
    case CONFETTI:
      fadeBuf(18);
      if (t < DURATION - 700)
        for (uint8_t i = 0; i < 3; i++) buf[random8(GRID_H)][random8(GRID_W)] = CHSV(random8(), 200, 255);
      break;
    case CURTAIN:
      // tenda colorata che scende colonna per colonna e poi si ritira
      for (uint8_t x = 0; x < GRID_W; x++) {
        int32_t a = (int32_t)t - x * 90;
        int16_t h = a < 0 ? 0 : a < 2200 ? min<int32_t>(GRID_H, a / 70) : GRID_H - min<int32_t>(GRID_H, (a - 2200) / 70);
        for (uint8_t y = 0; y < GRID_H; y++)
          buf[y][x] = y < h ? CRGB(CHSV(x * 21 + y * 6 + t / 20, 240, 255)) : CRGB::Black;
      }
      break;
    case HEART: {
      // cuore che batte due volte al secondo
      uint8_t v = 90 + scale8(beatsin8(120, 0, 255), 165);
      for (uint8_t y = 0; y < GRID_H; y++)
        for (uint8_t x = 0; x < GRID_W; x++)
          buf[y][x] = (HEART_ROWS[y] >> (GRID_W - 1 - x)) & 1 ? CRGB(CHSV(245 - y * 2, 230, v)) : CRGB::Black;
      break;
    }
    default: {  // RAINBOW: onda diagonale
      uint8_t base = t / 8;
      for (uint8_t y = 0; y < GRID_H; y++)
        for (uint8_t x = 0; x < GRID_W; x++) buf[y][x] = CHSV(base + (x + y) * 12, 255, 200);
    }
  }
  // dissolvenza d'uscita nell'ultimo mezzo secondo
  uint8_t fade = t > DURATION - 500 ? min<uint32_t>(255, (t - (DURATION - 500)) * 255 / 500) : 0;
  for (uint8_t y = 0; y < GRID_H; y++)
    for (uint8_t x = 0; x < GRID_W; x++) { out[y][x] = buf[y][x]; out[y][x].fadeToBlackBy(fade); }
}

}  // namespace hanim
