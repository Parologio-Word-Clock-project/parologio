// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 andreasaccomani - Parologio
#pragma once
#include <FastLED.h>
#include "config.h"

// ---------------------------------------------------------------
//  Minigiochi sulla griglia 12x12 (ogni lettera e' un pixel).
//  Comandi dal telefono: L R U D = direzioni, A = azione, S = avvia/ricomincia
// ---------------------------------------------------------------
namespace game {

enum Id : uint8_t { G_SNAKE, G_BLOCKS, G_BRICKS, G_COUNT };
static const char *NAMES[G_COUNT] = {"Serpente", "Blocchi", "Mattoni"};

static Id current = G_SNAKE;
static uint16_t score = 0;
static uint8_t lives = 0;
static bool over = false, running = false;
static uint32_t lastInput = 0, overAt = 0;
static void (*beep)(uint16_t, uint16_t) = nullptr;
static void bip(uint16_t f, uint16_t ms) { if (beep) beep(f, ms); }

// ======================= SERPENTE =======================
namespace snake {
static uint8_t sx[GRID_W * GRID_H], sy[GRID_W * GRID_H];
static uint16_t len;
static int8_t dx, dy, ndx, ndy;
static uint8_t fx, fy;
static uint16_t stepMs;
static uint32_t last;

static bool onSnake(uint8_t x, uint8_t y) {
  for (uint16_t i = 0; i < len; i++) if (sx[i] == x && sy[i] == y) return true;
  return false;
}
static void food() { do { fx = random8(GRID_W); fy = random8(GRID_H); } while (onSnake(fx, fy)); }
static void start() {
  len = 3;
  for (uint8_t i = 0; i < len; i++) { sx[i] = 5 - i; sy[i] = 6; }
  dx = ndx = 1; dy = ndy = 0;
  stepMs = 260; last = millis();
  food();
}
static void input(char k) {
  int8_t x = 0, y = 0;
  if (k == 'L') x = -1; else if (k == 'R') x = 1; else if (k == 'U') y = -1; else if (k == 'D') y = 1; else return;
  if (x == -dx && y == -dy) return;   // niente inversione su se stesso
  ndx = x; ndy = y;
}
static void update() {
  if (millis() - last < stepMs) return;
  last = millis();
  dx = ndx; dy = ndy;
  int8_t hx = sx[0] + dx, hy = sy[0] + dy;
  if (hx < 0 || hy < 0 || hx >= GRID_W || hy >= GRID_H) { over = true; return; }
  bool eat = (hx == fx && hy == fy);
  // la coda si sposta: la sua cella e' libera (a meno che si mangi)
  for (uint16_t i = 0; i < len - (eat ? 0 : 1); i++)
    if (sx[i] == hx && sy[i] == hy) { over = true; return; }
  if (eat && len < GRID_W * GRID_H) len++;
  for (uint16_t i = len - 1; i > 0; i--) { sx[i] = sx[i - 1]; sy[i] = sy[i - 1]; }
  sx[0] = hx; sy[0] = hy;
  if (eat) {
    score++;
    stepMs = max(100, stepMs - 8);
    bip(1760, 40);
    food();
  }
}
static void draw(CRGB fr[][GRID_W]) {
  for (uint16_t i = 0; i < len; i++)
    fr[sy[i]][sx[i]] = i == 0 ? CRGB(180, 255, 120) : CRGB(CHSV(96 + i * 3, 255, max(90, 230 - i * 6)));
  fr[fy][fx] = CRGB(255, 20, 40).nscale8(beatsin8(90, 140, 255));
}
}  // namespace snake

// ======================= BLOCCHI =======================
namespace blocks {
struct Shape { uint8_t n, cnt; int8_t c[4][2]; };
static const Shape SHAPES[7] = {
  {4, 4, {{0, 1}, {1, 1}, {2, 1}, {3, 1}}},   // barra
  {2, 4, {{0, 0}, {1, 0}, {0, 1}, {1, 1}}},   // quadrato
  {3, 4, {{0, 1}, {1, 1}, {2, 1}, {1, 0}}},   // T
  {3, 4, {{1, 0}, {2, 0}, {0, 1}, {1, 1}}},   // S
  {3, 4, {{0, 0}, {1, 0}, {1, 1}, {2, 1}}},   // Z
  {3, 4, {{0, 0}, {0, 1}, {1, 1}, {2, 1}}},   // J
  {3, 4, {{2, 0}, {0, 1}, {1, 1}, {2, 1}}},   // L
};
static const uint32_t COLS[8] = {0, 0xFF6A00, 0xFFD000, 0xFF2E63, 0x7CFF00, 0x00E5FF, 0x8C52FF, 0xFFB3C6};
static uint8_t board[GRID_H][GRID_W];
static int8_t cell[4][2], px, py;
static uint8_t piece, lines;
static uint32_t last;
static uint16_t gravity;

static bool fits(int8_t c[4][2], int8_t ox, int8_t oy) {
  for (uint8_t i = 0; i < 4; i++) {
    int8_t x = c[i][0] + ox, y = c[i][1] + oy;
    if (x < 0 || x >= GRID_W || y >= GRID_H) return false;
    if (y >= 0 && board[y][x]) return false;
  }
  return true;
}
static void spawn() {
  piece = random8(7);
  memcpy(cell, SHAPES[piece].c, sizeof(cell));
  px = GRID_W / 2 - SHAPES[piece].n / 2;
  py = 0;
  if (!fits(cell, px, py)) over = true;
}
static void start() {
  memset(board, 0, sizeof(board));
  lines = 0; gravity = 650; last = millis();
  spawn();
}
static void rotate() {
  uint8_t n = SHAPES[piece].n;
  if (n == 2) return;
  int8_t r[4][2];
  for (uint8_t i = 0; i < 4; i++) { r[i][0] = n - 1 - cell[i][1]; r[i][1] = cell[i][0]; }
  const int8_t kicks[5] = {0, -1, 1, -2, 2};
  for (int8_t k : kicks)
    if (fits(r, px + k, py)) { memcpy(cell, r, sizeof(cell)); px += k; return; }
}
static void lock() {
  for (uint8_t i = 0; i < 4; i++) {
    int8_t y = cell[i][1] + py;
    if (y < 0) { over = true; return; }
    board[y][cell[i][0] + px] = piece + 1;
  }
  uint8_t cleared = 0;
  for (int8_t y = GRID_H - 1; y >= 0; y--) {
    bool full = true;
    for (uint8_t x = 0; x < GRID_W; x++) if (!board[y][x]) { full = false; break; }
    if (full) {
      cleared++;
      for (int8_t yy = y; yy > 0; yy--) memcpy(board[yy], board[yy - 1], GRID_W);
      memset(board[0], 0, GRID_W);
      y++;   // ricontrolla la stessa riga
    }
  }
  static const uint8_t PTS[5] = {0, 1, 3, 5, 8};
  if (cleared) { score += PTS[cleared]; lines += cleared; gravity = max(150, 650 - lines * 25); bip(1320 + cleared * 220, 90); }
  else bip(330, 25);
  spawn();
}
static void input(char k) {
  if (k == 'L' && fits(cell, px - 1, py)) px--;
  else if (k == 'R' && fits(cell, px + 1, py)) px++;
  else if (k == 'U') rotate();
  else if (k == 'D') { if (fits(cell, px, py + 1)) { py++; last = millis(); } else lock(); }
  else if (k == 'A') { while (fits(cell, px, py + 1)) py++; lock(); }
}
static void update() {
  if (millis() - last < gravity) return;
  last = millis();
  if (fits(cell, px, py + 1)) py++; else lock();
}
static void draw(CRGB fr[][GRID_W]) {
  for (uint8_t y = 0; y < GRID_H; y++)
    for (uint8_t x = 0; x < GRID_W; x++) if (board[y][x]) fr[y][x] = CRGB(COLS[board[y][x]]).nscale8(200);
  int8_t gy = py;
  while (fits(cell, px, gy + 1)) gy++;
  for (uint8_t i = 0; i < 4; i++) {   // "ombra" di dove cadra'
    int8_t x = cell[i][0] + px, y = cell[i][1] + gy;
    if (y >= 0) fr[y][x] = CRGB(COLS[piece + 1]).nscale8(35);
  }
  for (uint8_t i = 0; i < 4; i++) {
    int8_t x = cell[i][0] + px, y = cell[i][1] + py;
    if (y >= 0) fr[y][x] = CRGB(COLS[piece + 1]);
  }
}
}  // namespace blocks

// ======================= MATTONI =======================
namespace bricks {
static const uint8_t TOP = 1, ROWS = GRID_H > 9 ? 4 : 3, PW = 3;
static bool br[ROWS][GRID_W];
static int8_t bx, by, dx, dy, pad;
static uint16_t stepMs;
static uint32_t last, holdUntil;
static uint8_t level;

static void serve() {
  bx = pad + 1; by = GRID_H - 2; dx = random8(2) ? 1 : -1; dy = -1;
  holdUntil = millis() + 900;
}
static void fill() { for (auto &r : br) for (auto &b : r) b = true; }
static void start() {
  fill(); pad = (GRID_W - PW) / 2; lives = 3; level = 1; stepMs = 170; last = millis();
  serve();
}
static void input(char k) {
  if (k == 'L' && pad > 0) pad--;
  else if (k == 'R' && pad < GRID_W - PW) pad++;
}
static bool brickAt(int8_t x, int8_t y) {
  return y >= TOP && y < TOP + ROWS && x >= 0 && x < GRID_W && br[y - TOP][x];
}
static void update() {
  if (millis() < holdUntil) { bx = pad + 1; return; }
  if (millis() - last < stepMs) return;
  last = millis();
  if (bx + dx < 0 || bx + dx >= GRID_W) dx = -dx;
  if (by + dy < 0) dy = 1;
  if (brickAt(bx, by + dy)) { br[by + dy - TOP][bx] = false; dy = -dy; score++; bip(1500, 25); }
  else if (brickAt(bx + dx, by + dy)) { br[by + dy - TOP][bx + dx] = false; dy = -dy; dx = -dx; score++; bip(1500, 25); }
  if (bx + dx < 0 || bx + dx >= GRID_W) dx = -dx;   // ricontrolla i bordi dopo un rimbalzo sul mattone
  int8_t nx = bx + dx, ny = by + dy;
  if (ny == GRID_H - 1 && nx >= pad - 1 && nx <= pad + PW) {   // racchetta (con un po' di tolleranza sui bordi)
    dy = -1;
    if (nx <= pad) dx = -1; else if (nx >= pad + PW - 1) dx = 1;
    bip(880, 25);
    return;
  }
  bx = nx; by = ny;
  if (by >= GRID_H) {
    bip(200, 250);
    if (--lives == 0) { over = true; return; }
    serve();
  }
  bool any = false;
  for (auto &r : br) for (bool b : r) any |= b;
  if (!any) { level++; stepMs = max(80, stepMs - 20); fill(); serve(); bip(2000, 150); }
}
static void draw(CRGB fr[][GRID_W]) {
  static const uint32_t RC[4] = {0xFF2E63, 0xFF8A00, 0xFFD000, 0x7CFF00};
  for (uint8_t r = 0; r < ROWS; r++)
    for (uint8_t x = 0; x < GRID_W; x++) if (br[r][x]) fr[TOP + r][x] = CRGB(RC[r]).nscale8(170);
  for (uint8_t i = 0; i < lives; i++) fr[0][i] = CRGB(255, 0, 40).nscale8(90);   // vite in alto a sinistra
  for (uint8_t i = 0; i < PW; i++) fr[GRID_H - 1][pad + i] = CRGB(0, 170, 255);
  if (by >= 0 && by < GRID_H) fr[by][bx] = CRGB(255, 255, 255);
}
}  // namespace bricks

// ======================= COMUNE =======================
inline void start(Id g) {
  current = g; score = 0; lives = 0; over = false; running = true; lastInput = millis();
  random16_add_entropy(micros());
  switch (g) {
    case G_SNAKE: snake::start(); break;
    case G_BLOCKS: blocks::start(); break;
    case G_BRICKS: bricks::start(); break;
    default: break;
  }
  bip(990, 60);
}

inline void input(char k) {
  lastInput = millis();
  if (k == 'S' || (over && k == 'A')) { start(current); return; }
  if (over || !running) return;
  switch (current) {
    case G_SNAKE: snake::input(k); break;
    case G_BLOCKS: blocks::input(k); break;
    case G_BRICKS: bricks::input(k); break;
    default: break;
  }
}

inline void update() {
  if (!running || over) return;
  switch (current) {
    case G_SNAKE: snake::update(); break;
    case G_BLOCKS: blocks::update(); break;
    case G_BRICKS: bricks::update(); break;
    default: break;
  }
  if (over) { overAt = millis(); bip(220, 400); }
}

inline void draw(CRGB fr[][GRID_W]) {
  for (uint8_t y = 0; y < GRID_H; y++) for (uint8_t x = 0; x < GRID_W; x++) fr[y][x] = CRGB::Black;
  switch (current) {
    case G_SNAKE: snake::draw(fr); break;
    case G_BLOCKS: blocks::draw(fr); break;
    case G_BRICKS: bricks::draw(fr); break;
    default: break;
  }
  if (over) {   // fine partita: tutto vira al rosso e pulsa
    uint8_t v = beatsin8(40, 60, 160);
    for (uint8_t y = 0; y < GRID_H; y++)
      for (uint8_t x = 0; x < GRID_W; x++) {
        CRGB &c = fr[y][x];
        c = CRGB(max(c.r, (uint8_t)(c.getAverageLight() / 2 + 20)), c.g / 4, c.b / 4).nscale8(v);
      }
  }
}

}  // namespace game
