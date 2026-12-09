// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 andreasaccomani - Parologio
#pragma once
#include <FastLED.h>
#include "config.h"

// ---------------------------------------------------------------
//  Atmosfere: animazioni di sfondo sotto le parole dell'ora.
//  Ogni effetto disegna in bg[y][x] (y = 0 in alto) a piena intensita';
//  il main poi lo attenua con il livello scelto e ci scrive sopra l'ora.
// ---------------------------------------------------------------
enum Scene : uint8_t { SC_NONE, SC_FIRE, SC_SNOW, SC_MATRIX, SC_STARS, SC_AURORA, SC_COUNT };

namespace fx {

static CRGB bg[GRID_H][GRID_W];

inline void clear() { for (auto &r : bg) for (auto &c : r) c = CRGB::Black; }

inline void fadeAll(uint8_t by) { for (auto &r : bg) for (auto &c : r) c.fadeToBlackBy(by); }

// --- Caminetto: Fire2012 in 2D, le fiamme salgono dal basso ---
inline void fire() {
  static uint8_t heat[GRID_W][GRID_H];   // [x][i], i = 0 in basso
  static uint32_t last = 0;
  if (millis() - last < 55) return;      // ~18 passi/s: fiamma naturale, non frenetica
  last = millis();
  const uint8_t COOLING = 52, SPARKING = 110;
  for (uint8_t x = 0; x < GRID_W; x++)
    for (uint8_t i = 0; i < GRID_H; i++)
      heat[x][i] = qsub8(heat[x][i], random8(0, (COOLING * 10) / GRID_H + 2));
  for (int8_t i = GRID_H - 1; i >= 2; i--)
    for (uint8_t x = 0; x < GRID_W; x++) {
      uint8_t l = x ? x - 1 : x, r = (x < GRID_W - 1) ? x + 1 : x;
      heat[x][i] = ((uint16_t)heat[x][i - 1] * 2 + heat[l][i - 1] + heat[r][i - 1] + heat[x][i - 2] * 2) / 6;
    }
  for (uint8_t x = 0; x < GRID_W; x++)
    if (random8() < SPARKING) {
      uint8_t y = random8(2);
      heat[x][y] = qadd8(heat[x][y], random8(150, 255));
    }
  for (uint8_t x = 0; x < GRID_W; x++)
    for (uint8_t i = 0; i < GRID_H; i++) bg[GRID_H - 1 - i][x] = HeatColor(scale8(heat[x][i], 240));
}

// --- Neve: fiocchi che scendono piano, con leggera oscillazione ---
inline void snow() {
  struct Flake { float x, y, v; };
  static Flake f[14];
  static bool init = false;
  if (!init) {
    for (auto &k : f) { k.x = random8(GRID_W); k.y = random8(GRID_H * 10) / 10.0f; k.v = 0.02f + random8(30) / 1000.0f; }
    init = true;
  }
  clear();
  for (auto &k : f) {
    k.y += k.v;
    if (random8() < 6) k.x = constrain(k.x + (random8(2) ? 1 : -1), 0, GRID_W - 1);
    if (k.y >= GRID_H) { k.y = -1; k.x = random8(GRID_W); k.v = 0.02f + random8(30) / 1000.0f; }
    int y0 = floorf(k.y);
    uint8_t frac = (k.y - y0) * 255;
    CRGB c(170, 190, 255);
    if (y0 >= 0 && y0 < GRID_H) bg[y0][(int)k.x] += CRGB(c).nscale8(255 - frac);
    if (y0 + 1 >= 0 && y0 + 1 < GRID_H) bg[y0 + 1][(int)k.x] += CRGB(c).nscale8(frac);
  }
}

// --- Pioggia digitale: gocce verdi con la scia ---
inline void matrix() {
  static float drop[GRID_W], speed[GRID_W];
  static int8_t lastCell[GRID_W];
  static bool init = false;
  if (!init) {
    for (uint8_t x = 0; x < GRID_W; x++) { drop[x] = -(float)random8(20); speed[x] = 0.08f + random8(80) / 1000.0f; lastCell[x] = -1; }
    init = true;
  }
  fadeAll(22);
  for (uint8_t x = 0; x < GRID_W; x++) {
    drop[x] += speed[x];
    int8_t y = (int8_t)floorf(drop[x]);
    if (y != lastCell[x] && y >= 0 && y < GRID_H) {
      if (lastCell[x] >= 0 && lastCell[x] < GRID_H) bg[lastCell[x]][x] = CRGB(0, 200, 30);
      bg[y][x] = CRGB(150, 255, 150);     // testa piu' chiara
    }
    lastCell[x] = y;
    if (y > GRID_H + 4) { drop[x] = -(float)random8(12); speed[x] = 0.08f + random8(80) / 1000.0f; }
  }
}

// --- Cielo stellato: stelline che si accendono e svaniscono ---
inline void stars() {
  fadeAll(5);
  if (random8() < 50) {
    uint8_t warm = random8(2);
    bg[random8(GRID_H)][random8(GRID_W)] = warm ? CRGB(255, 200, 120) : CRGB(160, 190, 255);
  }
}

// --- Aurora: veli verdi e viola che ondeggiano dall'alto ---
inline void aurora() {
  uint32_t t = millis();
  for (uint8_t y = 0; y < GRID_H; y++)
    for (uint8_t x = 0; x < GRID_W; x++) {
      uint8_t n = inoise8(x * 28, y * 45 + t / 12, t / 20);
      uint8_t hue = 85 + scale8(n, 110);                 // verde -> azzurro -> viola
      uint8_t v = qsub8(n, 70);
      v = qadd8(v, v);
      v = scale8(v, 255 - y * 14);                       // piu' intensa in alto
      bg[y][x] = CHSV(hue, 230, v);
    }
}

inline void render(uint8_t scene) {
  static uint8_t lastScene = 255;
  if (scene != lastScene) { clear(); lastScene = scene; }
  switch (scene) {
    case SC_FIRE:   fire(); break;
    case SC_SNOW:   snow(); break;
    case SC_MATRIX: matrix(); break;
    case SC_STARS:  stars(); break;
    case SC_AURORA: aurora(); break;
    default: break;
  }
}

}  // namespace fx
