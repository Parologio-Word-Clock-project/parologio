// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 andreasaccomani - Parologio
// Parologio - orologio a parole 12x12 (italiano e inglese) - ESP32-C3 SuperMini + WS2812

#include <Arduino.h>
#include <FastLED.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <WebServer.h>
#include <ArduinoOTA.h>
#include <Preferences.h>
#include <esp_sntp.h>
#include <time.h>

#include "config.h"
#include "layout.h"
#include "melody.h"
#include "rtc_ds3231.h"
#include "effects.h"
#include "webpage.h"
#include "games.h"
#include "hour_anims.h"

// Valori iniziali personali (file NON pubblicato, vedi .gitignore)
#if GRID_H == 12 && __has_include("personal_defaults.h")
#include "personal_defaults.h"
#endif
#if GRID_H == 9   // variante 12x9: solo l'ora, nessuna parola extra
#define DEFAULT_LAYOUT "it9"
#define DEFAULT_EXTRA {"", "", "", "", ""}
#define DEFAULT_EVENTS ""
#define DEFAULT_OTA_PASS ""
#endif
#ifndef DEFAULT_LAYOUT
#define DEFAULT_LAYOUT "it3"
#define DEFAULT_EXTRA {"", "", "AUGURI", "BUON NATALE", "ANNO TI AMO"}
#define DEFAULT_EVENTS "BUON NATALE|24|12|3|FF2030|2\nBUON ANNO|31|12|2|FFC400|0\nTI AMO|14|2|1|FF2E63|0"
#define DEFAULT_OTA_PASS ""
#endif

// ---------------------------------------------------------------
//  Impostazioni (salvate in flash, modificabili da http://parologio.local)
// ---------------------------------------------------------------
enum ColorMode : uint8_t { CM_FIXED = 0, CM_PER_WORD = 1, CM_RAINBOW = 2, CM_FLAME = 3, CM_COUNT };

// Palette per "un colore per parola": colori scelti per stare bene insieme
struct Palette { const char *name; uint8_t n; uint32_t c[5]; };
static const Palette PALETTES[] = {
  {"Tramonto",  5, {0xFF4E1A, 0xFFB020, 0xFF2E63, 0xFF8A00, 0xC2179E}},
  {"Oceano",    5, {0x00B4D8, 0x0057FF, 0x00F5D4, 0x48CAE4, 0x6A3CFF}},
  {"Bosco",     5, {0x40C057, 0xC0E030, 0xFFC83B, 0x20C997, 0xFF922B}},
  {"Agrumi",    5, {0xFFD000, 0xFF6A00, 0x9EF01A, 0xFFA200, 0xFF3D00}},
  {"Fragola",   5, {0xFF0A54, 0xFF7096, 0xFF3D00, 0xFFB3C6, 0xC9184A}},
  {"Lavanda",   5, {0x8C52FF, 0x48BFE3, 0xD77CFF, 0x5E60CE, 0x80FFDB}},
  {"Natale",    5, {0xFF1E1E, 0x00C853, 0xFFC400, 0xFFE8C0, 0x00897B}},
  {"Pastello",  5, {0xFFADAD, 0xFFD6A5, 0xCAFFBF, 0x9BF6FF, 0xBDB2FF}},
  {"Neon",      5, {0xFF00C8, 0x00E5FF, 0xFFF200, 0x7CFF00, 0xFF5E00}},
  {"Caldi",     5, {0xFFB060, 0xFF7A30, 0xFFD890, 0xFF5020, 0xFFC070}},
};
static const uint8_t PALETTE_COUNT = sizeof(PALETTES) / sizeof(PALETTES[0]);

struct Settings {
  uint8_t colorMode = CM_FIXED;
  uint32_t colTime = 0xFFB060;     // bianco caldo
  uint32_t colSpecial = 0xFF2040;  // rosso/rosa per le parole speciali
  bool autoBright = HAS_LDR;
  uint8_t bMin = 6, bMax = 160, bManual = 90;
  uint16_t ldrDark = 150, ldrBright = 2200;  // mV letti dalla fotoresistenza
  bool sound = true;
  uint8_t wiring = (WIRING_START_BOTTOM ? 0 : 2) + (WIRING_START_LEFT ? 0 : 1);  // ingresso striscia: 0 basso-sx, 1 basso-dx, 2 alto-sx, 3 alto-dx
  uint8_t hourAnim = hanim::RAINBOW;   // animazione allo scoccare dell'ora (0 = nessuna)
  uint8_t scene = SC_NONE;     // atmosfera di sfondo
  uint8_t palette = 0;         // palette per "un colore per parola"
  uint8_t sceneLevel = 30;     // % di intensita' dello sfondo rispetto alle parole
  bool fade = true;            // dissolvenza tra i minuti
  bool nightOn = false;        // modalita' notte
  uint8_t nightFrom = 23, nightTo = 7, nightLevel = 3;   // 0 = spento
  uint8_t layout = 0;          // indice in LAYOUTS (lingua e versione del frontale)
  String extra[5];             // testo stampato nelle zone extra
  String events;               // eventi: "parole|giorno|mese|durata|RRGGBB|melodia" per riga
  bool games = true;           // giochi attivi
  String otaPass;              // password aggiornamenti via WiFi ("" = disattivati)
} cfg;

// ---------------------------------------------------------------
//  Eventi (compleanni, feste...): parole extra accese in certi giorni
// ---------------------------------------------------------------
struct Event { String words; uint8_t day, month, dur; uint32_t color; uint8_t mel; };
static const uint8_t MAX_EVENTS = 16;
Event events[MAX_EVENTS];
uint8_t eventCount = 0;
static const uint8_t MELODY_HOURS[] = {10, 20};   // ore in cui suona la melodia (minuto 0)

String cleanText(String s, bool allowSpaces = true) {
  s.replace("\"", ""); s.replace("\\", ""); s.replace("|", ""); s.replace("\n", ""); s.replace("\r", "");
  s.trim();
  return s;
}

void parseEvents() {
  eventCount = 0;
  int from = 0;
  String all = cfg.events + "\n";
  while (eventCount < MAX_EVENTS) {
    int nl = all.indexOf('\n', from);
    if (nl < 0) break;
    String line = all.substring(from, nl);
    from = nl + 1;
    String f[6];
    int k = 0, st = 0;
    for (int i = 0; i <= (int)line.length() && k < 6; i++)
      if (i == (int)line.length() || line[i] == '|') { f[k++] = line.substring(st, i); st = i + 1; }
    if (k < 6 || cleanText(f[0]).length() == 0) continue;
    Event &e = events[eventCount++];
    e.words = cleanText(f[0]);
    e.day = constrain(f[1].toInt(), 1, 31);
    e.month = constrain(f[2].toInt(), 1, 12);
    e.dur = constrain(f[3].toInt(), 1, 31);
    e.color = strtoul(f[4].c_str(), nullptr, 16) & 0xFFFFFF;
    e.mel = constrain(f[5].toInt(), 0, 2);
  }
}

String eventsToString() {
  String s;
  for (uint8_t i = 0; i < eventCount; i++) {
    char c[8];
    snprintf(c, sizeof(c), "%06X", (unsigned)events[i].color);
    if (i) s += "\n";
    s += events[i].words + "|" + events[i].day + "|" + events[i].month + "|" + events[i].dur + "|" + c + "|" + events[i].mel;
  }
  return s;
}

bool displayOn = true;         // acceso/spento dal touch (non salvato)

Preferences prefs;

void loadSettings() {
  prefs.begin("wc", true);
  cfg.colorMode  = prefs.getUChar("cm", cfg.colorMode);
  cfg.colTime    = prefs.getULong("ct", cfg.colTime);
  cfg.colSpecial = prefs.getULong("cs", cfg.colSpecial);
  cfg.autoBright = prefs.getBool("ab", cfg.autoBright);
  cfg.bMin       = prefs.getUChar("bmin", cfg.bMin);
  cfg.bMax       = prefs.getUChar("bmax", cfg.bMax);
  cfg.bManual    = prefs.getUChar("bman", cfg.bManual);
  cfg.ldrDark    = prefs.getUShort("ld", cfg.ldrDark);
  cfg.ldrBright  = prefs.getUShort("lb", cfg.ldrBright);
  cfg.sound      = prefs.getBool("snd", cfg.sound);
  cfg.wiring     = prefs.getUChar("wr", cfg.wiring) & 3;
  cfg.hourAnim   = prefs.getUChar("ha", cfg.hourAnim);   // le versioni vecchie salvavano un si/no: 1 = arcobaleno
  cfg.scene      = prefs.getUChar("sc", cfg.scene);
  cfg.palette    = prefs.getUChar("pl", cfg.palette);
  if (cfg.palette >= PALETTE_COUNT) cfg.palette = 0;
  cfg.sceneLevel = prefs.getUChar("sl", cfg.sceneLevel);
  cfg.fade       = prefs.getBool("fd", cfg.fade);
  cfg.nightOn    = prefs.getBool("no", cfg.nightOn);
  cfg.nightFrom  = prefs.getUChar("nf", cfg.nightFrom);
  cfg.nightTo    = prefs.getUChar("nt", cfg.nightTo);
  cfg.nightLevel = prefs.getUChar("nl", cfg.nightLevel);
  if (cfg.scene >= SC_COUNT) cfg.scene = SC_NONE;
  if (cfg.colorMode >= CM_COUNT) cfg.colorMode = CM_FIXED;

  // Frontale: un orologio gia' configurato prima di questa versione ha il frontale v1
  String ly = prefs.isKey("ly") ? prefs.getString("ly") : String(prefs.isKey("cm") && !prefs.isKey("ev") ? "it1" : DEFAULT_LAYOUT);
  cfg.layout = 0;
  for (uint8_t i = 0; i < LAYOUT_COUNT; i++) if (ly == LAYOUTS[i].id) cfg.layout = i;
  const char *defExtra[5] = DEFAULT_EXTRA;
  const char *exKey[5] = {"x0", "x1", "x2", "x3", "x4"};
  for (uint8_t i = 0; i < 5; i++) cfg.extra[i] = prefs.getString(exKey[i], defExtra[i]);
  cfg.events  = prefs.getString("ev", DEFAULT_EVENTS);
  cfg.games   = prefs.getBool("gm", cfg.games);
  cfg.otaPass = prefs.getString("op", DEFAULT_OTA_PASS);
  prefs.end();
  parseEvents();
}

void saveSettings() {
  prefs.begin("wc", false);
  prefs.putUChar("cm", cfg.colorMode);
  prefs.putULong("ct", cfg.colTime);
  prefs.putULong("cs", cfg.colSpecial);
  prefs.putBool("ab", cfg.autoBright);
  prefs.putUChar("bmin", cfg.bMin);
  prefs.putUChar("bmax", cfg.bMax);
  prefs.putUChar("bman", cfg.bManual);
  prefs.putUShort("ld", cfg.ldrDark);
  prefs.putUShort("lb", cfg.ldrBright);
  prefs.putBool("snd", cfg.sound);
  prefs.putUChar("ha", cfg.hourAnim);
  prefs.putUChar("wr", cfg.wiring);
  prefs.putUChar("sc", cfg.scene);
  prefs.putUChar("pl", cfg.palette);
  prefs.putUChar("sl", cfg.sceneLevel);
  prefs.putBool("fd", cfg.fade);
  prefs.putBool("no", cfg.nightOn);
  prefs.putUChar("nf", cfg.nightFrom);
  prefs.putUChar("nt", cfg.nightTo);
  prefs.putUChar("nl", cfg.nightLevel);
  prefs.putString("ly", LAYOUTS[cfg.layout].id);
  const char *exKey[5] = {"x0", "x1", "x2", "x3", "x4"};
  for (uint8_t i = 0; i < 5; i++) prefs.putString(exKey[i], cfg.extra[i]);
  prefs.putString("ev", cfg.events);
  prefs.putBool("gm", cfg.games);
  prefs.putString("op", cfg.otaPass);
  prefs.end();
}

// ---------------------------------------------------------------
//  Display
// ---------------------------------------------------------------
CRGB leds[NUM_LEDS];
CRGB frame[GRID_H][GRID_W];   // immagine da mostrare
CRGB shown[GRID_H][GRID_W];   // immagine effettivamente sui LED (insegue frame se c'e' la dissolvenza)
bool blendFrames = false;
MelodyPlayer player;
WebServer server(80);
WiFiManager wm;

uint16_t xyToIndex(uint8_t x, uint8_t y) {
  bool startBottom = (cfg.wiring & 2) == 0, startLeft = (cfg.wiring & 1) == 0;
  uint8_t p = startBottom ? (GRID_H - 1 - y) : y;  // riga fisica nella catena
  bool leftToRight = ((p % 2) == 0) == startLeft;
  uint8_t c = leftToRight ? x : (GRID_W - 1 - x);
  return SACRIFICIAL_LEDS + p * GRID_W + c;
}

void clearFrame() {
  for (auto &row : frame) for (auto &c : row) c = CRGB::Black;
}

void paintPos(const WordPos &p, CRGB color) {
  for (uint8_t i = 0; i < p.len; i++) frame[p.row][p.col + i] = color;
}

// ---------------------------------------------------------------
//  Lettere del frontale (fisse + zone extra) e ricerca delle parole extra
// ---------------------------------------------------------------
Cell cells[GRID_H][GRID_W];
bool extraCell[GRID_H][GRID_W];

void buildCells() {
  const Layout &L = LAYOUTS[cfg.layout];
  for (uint8_t r = 0; r < GRID_H; r++) {
    const char *p = L.rows[r];
    for (uint8_t c = 0; c < GRID_W && *p; c++) {
      p += nextGlyph(p, cells[r][c]);
      extraCell[r][c] = cells[r][c].s[0] == '_';
      if (extraCell[r][c]) strcpy(cells[r][c].s, " ");
    }
  }
  for (uint8_t i = 0; i < 5; i++) {
    const Segment &sg = L.extras[i];
    Cell tmp[GRID_W];
    uint8_t n = toCells(cfg.extra[i], tmp, sg.len);
    for (uint8_t k = 0; k < n; k++) if (!isGap(tmp[k])) cells[sg.row][sg.col + k] = tmp[k];
  }
}

// Cerca una parola (gia' in celle) nelle zone extra: true e posizione se trovata
bool findExtraWord(const Cell *w, uint8_t n, WordPos &out) {
  if (n == 0 || n > GRID_W) return false;
  const Layout &L = LAYOUTS[cfg.layout];
  for (uint8_t i = 0; i < 5; i++) {
    const Segment &sg = L.extras[i];
    for (int c = sg.col; c + n <= sg.col + sg.len; c++) {
      bool ok = true;
      for (uint8_t k = 0; k < n && ok; k++) ok = strcmp(cells[sg.row][c + k].s, w[k].s) == 0;
      if (ok) { out = {sg.row, (uint8_t)c, n}; return true; }
    }
  }
  return false;
}

// Applica fn a ogni parola dell'evento; restituisce quante parole NON sono state trovate
template <typename F> uint8_t forEachEventWord(const Event &e, F fn) {
  uint8_t missing = 0, idx = 0;
  int st = 0;
  String s = e.words + " ";
  for (int i = 0; i < (int)s.length(); i++) {
    if (s[i] != ' ') continue;
    String w = s.substring(st, i);
    st = i + 1;
    if (!w.length()) continue;
    Cell wc[GRID_W + 1];
    uint8_t n = toCells(w, wc, GRID_W + 1);
    WordPos pos;
    if (findExtraWord(wc, n, pos)) fn(pos, idx++); else missing++;
  }
  return missing;
}

// Giorno dell'anno senza bisestili, per confronti tipo "dal 31/12 per 2 giorni"
int dayOfYear(int d, int m) {
  static const int CUM[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
  return CUM[constrain(m, 1, 12) - 1] + d - 1;
}

bool eventActive(const Event &e, const struct tm &t) {
  int diff = (dayOfYear(t.tm_mday, t.tm_mon + 1) - dayOfYear(e.day, e.month) + 365) % 365;
  return diff < e.dur;
}

void pushFrame() {
  for (uint16_t i = 0; i < SACRIFICIAL_LEDS; i++) leds[i] = CRGB::Black;
  for (uint8_t y = 0; y < GRID_H; y++)
    for (uint8_t x = 0; x < GRID_W; x++) {
      if (blendFrames) nblend(shown[y][x], frame[y][x], 40);
      else shown[y][x] = frame[y][x];
      leds[xyToIndex(x, y)] = shown[y][x];
    }
  FastLED.show();
}

// ---------------------------------------------------------------
//  Luminosita'
// ---------------------------------------------------------------
float ldrFiltered = -1;
float brightFiltered = 80;

uint16_t readLdr() {
  uint32_t sum = 0;
  for (int i = 0; i < 8; i++) sum += analogReadMilliVolts(PIN_LDR);
  uint16_t mv = sum / 8;
  ldrFiltered = (ldrFiltered < 0) ? mv : ldrFiltered * 0.9f + mv * 0.1f;
  return (uint16_t)ldrFiltered;
}

bool nightNow = false;   // aggiornato nel loop

void updateBrightness() {
  uint8_t target = cfg.bManual;
  if (nightNow) target = max<uint8_t>(1, cfg.nightLevel);
  else if (cfg.autoBright) {
    uint16_t mv = readLdr();
    float t = (float)((int)mv - (int)cfg.ldrDark) / max(1, (int)cfg.ldrBright - (int)cfg.ldrDark);
    t = constrain(t, 0.0f, 1.0f);
    t = t * t;  // risposta piu' naturale all'occhio
    target = cfg.bMin + (uint8_t)((cfg.bMax - cfg.bMin) * t);
  }
  brightFiltered = brightFiltered * 0.85f + target * 0.15f;
  FastLED.setBrightness((uint8_t)max(1.0f, brightFiltered));
}

// ---------------------------------------------------------------
//  Ora e parole
// ---------------------------------------------------------------
bool timeValid() { return time(nullptr) > 1700000000; }

CRGB wordColor(uint8_t i, bool special) {
  switch (cfg.colorMode) {
    case CM_PER_WORD: { const Palette &p = PALETTES[cfg.palette]; return CRGB(p.c[i % p.n]); }
    case CM_RAINBOW:  return CHSV((uint8_t)(millis() / 120 + i * 20), 230, 255);
    default:          return CRGB(cfg.colTime);   // (in modalita' fiamma l'ora e' calcolata in paintFlame)
  }
}

// Parola "fiamma": ogni lettera tremola tra rosso, arancio e giallo
void paintFlame(const WordPos &p) {
  uint32_t t = millis();
  for (uint8_t i = 0; i < p.len; i++) {
    uint8_t x = p.col + i, n = inoise8(x * 60, p.row * 60, t / 3);
    frame[p.row][x] = CHSV(scale8(n, 38), 240, 150 + scale8(n, 105));
  }
}

// Disegna l'ora e gli eventi; only >= 0 mostra solo quell'evento (anteprima)
void drawClock(const struct tm &t, bool withScene, int only = -1) {
  clearFrame();
  if (withScene && cfg.scene != SC_NONE) {
    fx::render(cfg.scene);
    uint8_t lv = map(cfg.sceneLevel, 0, 100, 0, 255);
    for (uint8_t y = 0; y < GRID_H; y++)
      for (uint8_t x = 0; x < GRID_W; x++) frame[y][x] = CRGB(fx::bg[y][x]).nscale8_video(lv);
  }
  WordPos w[8];
  uint8_t n = timeWords(LAYOUTS[cfg.layout], t.tm_hour, t.tm_min, w);
  for (uint8_t i = 0; i < n; i++)
    if (cfg.colorMode == CM_FLAME) paintFlame(w[i]);
    else paintPos(w[i], wordColor(i, false));
  for (uint8_t e = 0; e < eventCount; e++) {
    if (only >= 0 ? e != only : (!timeValid() || !eventActive(events[e], t))) continue;
    forEachEventWord(events[e], [&](const WordPos &p, uint8_t k) {
      CRGB c = (cfg.colorMode == CM_PER_WORD || cfg.colorMode == CM_RAINBOW) ? wordColor(10 + k, true) : CRGB(events[e].color);
      paintPos(p, c);
    });
  }
}

// ---------------------------------------------------------------
//  Animazioni e modalita' di prova
// ---------------------------------------------------------------
enum Mode : uint8_t { MODE_CLOCK, MODE_PREVIEW_SPECIAL, MODE_TEST_WORDS, MODE_TEST_GRID, MODE_GAME, MODE_DEMO };
Mode mode = MODE_CLOCK;
uint32_t modeStart = 0;
int previewEvent = -1;
// Modalita' demo (per video e foto): l'ora avanza di demoStep minuti ogni secondo
uint8_t demoStep = 1;
time_t demoBase = 0;
const uint32_t DEMO_MAX_MS = 30UL * 60UL * 1000UL;   // dopo 30 minuti torna da sola all'ora vera
time_t demoNow() { return demoBase + (time_t)((millis() - modeStart) / 1000) * 60 * demoStep; }

void drawWaiting(bool portal) {
  // in attesa dell'ora: angoli che pulsano (blu = cerco WiFi, viola = portale di configurazione)
  clearFrame();
  uint8_t v = beatsin8(30, 20, 255);
  CRGB c = portal ? CRGB(v / 2, 0, v) : CRGB(0, v / 3, v);
  frame[0][0] = frame[0][GRID_W - 1] = frame[GRID_H - 1][0] = frame[GRID_H - 1][GRID_W - 1] = c;
}

void bootRowTest() {
  FastLED.setBrightness(40);
  for (uint8_t y = 0; y < GRID_H; y++) {
    clearFrame();
    for (uint8_t x = 0; x < GRID_W; x++) frame[y][x] = (x == 0) ? CRGB::Red : CRGB::Green;
    pushFrame();
    delay(120);
  }
  clearFrame();
  pushFrame();
}

void startPreview(int e) {
  previewEvent = e;
  mode = MODE_PREVIEW_SPECIAL;
  modeStart = millis();
  if (cfg.sound && events[e].mel) player.play((Melody)events[e].mel);
}

// ---------------------------------------------------------------
//  Pagina web
// ---------------------------------------------------------------
bool netStarted = false;

// Aggiornamenti via WiFi: attivi solo se e' stata scelta una password
void restartOta() {
  if (!netStarted) return;
  ArduinoOTA.end();
  if (!cfg.otaPass.length()) return;
  ArduinoOTA.setHostname(HOSTNAME);
  ArduinoOTA.setPassword(cfg.otaPass.c_str());
  ArduinoOTA.begin();
}

String hexColor(uint32_t c) {
  char b[8];
  snprintf(b, sizeof(b), "#%06X", (unsigned)(c & 0xFFFFFF));
  return b;
}

uint32_t parseColor(const String &s, uint32_t def) {
  if (s.length() != 7 || s[0] != '#') return def;
  return strtoul(s.c_str() + 1, nullptr, 16);
}

// ---------------- Giochi ----------------
uint16_t bestScore(uint8_t g) {
  prefs.begin("wc", true);
  uint16_t v = prefs.getUShort((String("hs") + g).c_str(), 0);
  prefs.end();
  return v;
}

void gameBeep(uint16_t f, uint16_t ms) { if (cfg.sound) player.beep(f, ms); }

void handleGamePage() { server.send_P(200, "text/html; charset=utf-8", GAME_HTML); }

void handleGame() {
  if (!cfg.games) { server.send(403, "text/plain", "giochi disattivati"); return; }
  String k = server.arg("k");
  if (k == "X") { mode = MODE_CLOCK; game::running = false; server.send(200, "text/plain", "ok"); return; }
  if (server.hasArg("g")) game::current = (game::Id)constrain(server.arg("g").toInt(), 0, game::G_COUNT - 1);
  if (mode != MODE_GAME) { player.stop(); mode = MODE_GAME; if (k != "S") k = "S"; }
  if (k.length()) game::input(k[0]);
  server.send(200, "text/plain", "ok");
}

void handleGameState() {
  static uint16_t best[game::G_COUNT];
  static bool loaded = false;
  if (!loaded) { for (uint8_t g = 0; g < game::G_COUNT; g++) best[g] = bestScore(g); loaded = true; }
  uint8_t g = game::current;
  if (game::score > best[g]) {   // nuovo record: salvato in flash
    best[g] = game::score;
    prefs.begin("wc", false);
    prefs.putUShort((String("hs") + g).c_str(), best[g]);
    prefs.end();
  }
  String j;
  j.reserve(1000);
  j += "{\"run\":" + String(mode == MODE_GAME && game::running ? 1 : 0) + ",\"g\":" + String(g);
  j += ",\"lang\":\"" + String(LAYOUTS[cfg.layout].lang == LANG_EN ? "en" : "it") + "\"";
  j += ",\"gw\":" + String(GRID_W) + ",\"gh\":" + String(GRID_H);
  j += ",\"score\":" + String(game::score) + ",\"best\":" + String(best[g]) + ",\"lives\":" + String(game::lives);
  j += ",\"over\":" + String(game::over ? 1 : 0) + ",\"px\":\"";
  char hx[7];
  for (uint8_t y = 0; y < GRID_H; y++)
    for (uint8_t x = 0; x < GRID_W; x++) {
      const CRGB &c = mode == MODE_GAME ? frame[y][x] : shown[y][x];
      snprintf(hx, sizeof(hx), "%02X%02X%02X", c.r, c.g, c.b);
      j += hx;
    }
  j += "\"}";
  server.send(200, "application/json", j);
}

void handleRoot() { server.send_P(200, "text/html; charset=utf-8", PAGE_HTML); }

// Stato completo in JSON: ora, sensori, impostazioni e i colori delle celle per l'anteprima
void handleState() {
  struct tm t;
  time_t now = time(nullptr);
  localtime_r(&now, &t);
  char ts[24];
  if (timeValid()) strftime(ts, sizeof(ts), "%H:%M:%S", &t); else strcpy(ts, "ora non sincronizzata");
  if (mode == MODE_DEMO) {
    time_t d = demoNow();
    struct tm dt;
    localtime_r(&d, &dt);
    strftime(ts, sizeof(ts), "%H:%M demo", &dt);
  }

  String j;
  j.reserve(5000);
  j += "{\"time\":\"" + String(ts) + "\",\"ldr\":" + String((int)ldrFiltered) + ",\"bright\":" + String(FastLED.getBrightness());
  j += ",\"rtc\":" + String(rtc::present ? 1 : 0) + ",\"ip\":\"" + WiFi.localIP().toString() + "\"";
  j += ",\"lang\":\"" + String(LAYOUTS[cfg.layout].lang == LANG_EN ? "en" : "it") + "\"";
  j += ",\"gw\":" + String(GRID_W) + ",\"gh\":" + String(GRID_H);
  j += ",\"cfg\":{\"sc\":" + String(cfg.scene) + ",\"sl\":" + String(cfg.sceneLevel) + ",\"cm\":" + String(cfg.colorMode) + ",\"pl\":" + String(cfg.palette);
  j += ",\"ct\":\"" + hexColor(cfg.colTime) + "\",\"cs\":\"" + hexColor(cfg.colSpecial) + "\"";
  j += ",\"ab\":" + String(cfg.autoBright) + ",\"bmin\":" + String(cfg.bMin) + ",\"bmax\":" + String(cfg.bMax) + ",\"bman\":" + String(cfg.bManual);
  j += ",\"ld\":" + String(cfg.ldrDark) + ",\"lb\":" + String(cfg.ldrBright);
  j += ",\"no\":" + String(cfg.nightOn) + ",\"nf\":" + String(cfg.nightFrom) + ",\"nt\":" + String(cfg.nightTo) + ",\"nl\":" + String(cfg.nightLevel);
  j += ",\"snd\":" + String(cfg.sound) + ",\"ha\":" + String(cfg.hourAnim) + ",\"wr\":" + String(cfg.wiring) + ",\"fd\":" + String(cfg.fade);
  j += ",\"gm\":" + String(cfg.games) + ",\"ota\":" + String(cfg.otaPass.length() ? 1 : 0);
  j += ",\"demo\":" + String(mode == MODE_DEMO ? demoStep : 0);
  j += ",\"ly\":\"" + String(LAYOUTS[cfg.layout].id) + "\",\"ex\":[";
  for (uint8_t i = 0; i < 5; i++) j += String(i ? "," : "") + "\"" + cfg.extra[i] + "\"";
  j += "],\"ev\":[";
  for (uint8_t e = 0; e < eventCount; e++) {
    const Event &v = events[e];
    char c[8];
    snprintf(c, sizeof(c), "#%06X", (unsigned)v.color);
    uint8_t miss = forEachEventWord(v, [](const WordPos &, uint8_t) {});
    j += String(e ? "," : "") + "{\"w\":\"" + v.words + "\",\"d\":" + v.day + ",\"m\":" + v.month + ",\"n\":" + v.dur +
         ",\"c\":\"" + c + "\",\"mel\":" + v.mel + ",\"miss\":" + miss + "}";
  }
  j += "]}";
  j += ",\"layouts\":[";
  for (uint8_t i = 0; i < LAYOUT_COUNT; i++) {
    const Layout &L = LAYOUTS[i];
    j += String(i ? "," : "") + "{\"id\":\"" + L.id + "\",\"n\":\"" + L.name + "\",\"seg\":[";
    for (uint8_t k = 0; k < 5; k++) j += String(k ? "," : "") + "[" + L.extras[k].row + "," + L.extras[k].col + "," + L.extras[k].len + "]";
    j += "]}";
  }
  j += "],\"cells\":[";
  for (uint8_t y = 0; y < GRID_H; y++)
    for (uint8_t x = 0; x < GRID_W; x++) {
      const char *c = cells[y][x].s;
      bool filler = c[0] >= 'a' && c[0] <= 'z';
      j += String(y || x ? "," : "") + "\"" + (extraCell[y][x] ? "+" : filler ? "-" : "") + c + "\"";
    }
  j += "]";
  j += ",\"pals\":[";
  for (uint8_t i = 0; i < PALETTE_COUNT; i++) {
    j += String(i ? "," : "") + "{\"n\":\"" + PALETTES[i].name + "\",\"c\":[";
    for (uint8_t k = 0; k < PALETTES[i].n; k++) j += String(k ? "," : "") + "\"" + hexColor(PALETTES[i].c[k]) + "\"";
    j += "]}";
  }
  j += "]";
  j += ",\"px\":\"";
  char hx[7];
  for (uint8_t y = 0; y < GRID_H; y++)
    for (uint8_t x = 0; x < GRID_W; x++) {
      snprintf(hx, sizeof(hx), "%02X%02X%02X", shown[y][x].r, shown[y][x].g, shown[y][x].b);
      j += hx;
    }
  j += "\"}";
  server.send(200, "application/json", j);
}

// Imposta uno o piu' valori (es. /api/set?sc=1) e salva
void handleSet() {
  auto has = [](const char *k) { return server.hasArg(k); };
  auto num = [](const char *k) { return (int)server.arg(k).toInt(); };
  if (has("sc"))   cfg.scene = constrain(num("sc"), 0, SC_COUNT - 1);
  if (has("sl"))   cfg.sceneLevel = constrain(num("sl"), 0, 100);
  if (has("cm"))   cfg.colorMode = constrain(num("cm"), 0, CM_COUNT - 1);
  if (has("pl"))   { cfg.palette = constrain(num("pl"), 0, PALETTE_COUNT - 1); cfg.colorMode = CM_PER_WORD; }
  if (has("ct"))   cfg.colTime = parseColor(server.arg("ct"), cfg.colTime);
  if (has("cs"))   cfg.colSpecial = parseColor(server.arg("cs"), cfg.colSpecial);
  if (has("ab"))   cfg.autoBright = num("ab");
  if (has("bmin")) cfg.bMin = constrain(num("bmin"), 1, 255);
  if (has("bmax")) cfg.bMax = constrain(num("bmax"), 1, 255);
  if (cfg.bMax < cfg.bMin) cfg.bMax = cfg.bMin;
  if (has("bman")) cfg.bManual = constrain(num("bman"), 1, 255);
  if (has("ld"))   cfg.ldrDark = constrain(num("ld"), 0, 3300);
  if (has("lb"))   cfg.ldrBright = constrain(num("lb"), 0, 3300);
  if (cfg.ldrDark > cfg.ldrBright) std::swap(cfg.ldrDark, cfg.ldrBright);
  if (cfg.ldrBright == cfg.ldrDark) cfg.ldrBright = cfg.ldrDark + 1;
  if (has("no"))   cfg.nightOn = num("no");
  if (has("nf"))   cfg.nightFrom = constrain(num("nf"), 0, 23);
  if (has("nt"))   cfg.nightTo = constrain(num("nt"), 0, 23);
  if (has("nl"))   cfg.nightLevel = constrain(num("nl"), 0, 255);
  if (has("snd"))  cfg.sound = num("snd");
  if (has("wr"))   cfg.wiring = constrain(num("wr"), 0, 3);
  if (has("ha"))   cfg.hourAnim = constrain(num("ha"), 0, hanim::COUNT - 1);
  if (has("fd"))   cfg.fade = num("fd");
  if (has("gm"))   cfg.games = num("gm");
  if (has("ly")) for (uint8_t i = 0; i < LAYOUT_COUNT; i++) if (server.arg("ly") == LAYOUTS[i].id) cfg.layout = i;
  const char *exKey[5] = {"x0", "x1", "x2", "x3", "x4"};
  for (uint8_t i = 0; i < 5; i++) if (has(exKey[i])) cfg.extra[i] = cleanText(server.arg(exKey[i])).substring(0, 40);
  if (has("ev")) { String ev = server.arg("ev"); ev.replace("\"", ""); ev.replace("\\", ""); cfg.events = ev; parseEvents(); cfg.events = eventsToString(); }
  if (has("op")) { cfg.otaPass = cleanText(server.arg("op")).substring(0, 32); restartOta(); }
  buildCells();
  saveSettings();
  displayOn = true;
  handleState();
}

void handlePreview() {
  int i = server.arg("e").toInt();
  if (i >= 0 && i < eventCount) startPreview(i);
  server.send(200, "text/plain", "ok");
}

void handleTest() {
  String m = server.arg("m");
  player.stop();
  if (m == "words") mode = MODE_TEST_WORDS;
  else if (m == "grid") mode = MODE_TEST_GRID;
  else if (m == "hour") {
    // prova di un'animazione dell'ora (k = quale, altrimenti quella scelta)
    int k = server.hasArg("k") ? server.arg("k").toInt() : cfg.hourAnim;
    mode = MODE_CLOCK;
    hanim::begin(k > 0 ? k : hanim::RAINBOW);
  }
  else if (m == "demo") {
    // parte dall'ora vera (o dalle 10:00 se non e' ancora sincronizzata), al minuto tondo
    demoStep = server.arg("s").toInt() == 5 ? 5 : 1;
    time_t now = time(nullptr);
    if (!timeValid()) now = 1767258000;   // 1 gennaio 2026, 10:00
    demoBase = now - now % 60;
    mode = MODE_DEMO;
  }
  else mode = MODE_CLOCK;
  modeStart = millis();
  server.send(200, "text/plain", "ok");
}

// ---------------------------------------------------------------
//  Tasto (touch o pulsante): breve = atmosfera successiva,
//  2 s = spegni/accendi, 5 s = reset WiFi
// ---------------------------------------------------------------
void handleButton() {
  static uint32_t pressedAt = 0;
  static bool wasDown = false;
  bool down = digitalRead(PIN_BUTTON) == (BUTTON_ACTIVE_HIGH ? HIGH : LOW);
  if (down && !wasDown) pressedAt = millis();
  if (!down && wasDown) {
    uint32_t held = millis() - pressedAt;
    if (held > 5000) {
      wm.resetSettings();
      ESP.restart();
    } else if (held > 1500) {
      displayOn = !displayOn;
    } else if (held > 40) {
      if (mode == MODE_GAME) { mode = MODE_CLOCK; game::running = false; }
      else if (player.playing()) player.stop();
      else if (!displayOn) displayOn = true;
      else { cfg.scene = (cfg.scene + 1) % SC_COUNT; saveSettings(); }
    }
  }
  wasDown = down;
}

// ---------------------------------------------------------------
//  Setup e loop
// ---------------------------------------------------------------
volatile bool ntpSynced = false;
void onTimeSync(struct timeval *) { ntpSynced = true; }

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, BUTTON_ACTIVE_HIGH ? INPUT_PULLDOWN : INPUT_PULLUP);
  analogSetPinAttenuation(PIN_LDR, ADC_11db);
  loadSettings();
  buildCells();

  FastLED.addLeds<WS2812B, PIN_LED, GRB>(leds, NUM_LEDS);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, MAX_MILLIAMPS);
  FastLED.clear(true);
  player.begin();

  setenv("TZ", TZ_INFO, 1);
  tzset();
  if (rtc::begin()) rtc::loadSystemTime();

#if BOOT_ROW_TEST
  bootRowTest();
#endif

  WiFi.mode(WIFI_STA);
  WiFi.setHostname(HOSTNAME);
  wm.setConfigPortalBlocking(false);
  wm.setConfigPortalTimeout(0);
  wm.setTitle("Parologio");
  wm.autoConnect(AP_NAME);

  sntp_set_time_sync_notification_cb(onTimeSync);
  configTzTime(TZ_INFO, NTP_SERVER_1, NTP_SERVER_2);

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/state", HTTP_GET, handleState);
  server.on("/api/set", HTTP_GET, handleSet);
  server.on("/api/preview", HTTP_GET, handlePreview);
  server.on("/api/test", HTTP_GET, handleTest);
  server.on("/gioco", HTTP_GET, handleGamePage);
  server.on("/i18n.js", HTTP_GET, []() { server.send_P(200, "application/javascript; charset=utf-8", I18N_JS); });
  server.on("/api/game", HTTP_GET, handleGame);
  server.on("/api/gstate", HTTP_GET, handleGameState);
  game::beep = gameBeep;
}

void loop() {
  static int lastMinute = -1;
  static uint32_t lastFrame = 0;

  wm.process();
  player.update();
  handleButton();

  if (!netStarted && WiFi.status() == WL_CONNECTED) {
    netStarted = true;
    server.begin();
    ArduinoOTA.onStart([]() { player.stop(); FastLED.clear(true); });
    restartOta();
    Serial.printf("WiFi ok: http://%s.local  (%s)\n", HOSTNAME, WiFi.localIP().toString().c_str());
  }
  if (netStarted) {
    server.handleClient();
    ArduinoOTA.handle();
  }
  if (ntpSynced) {
    ntpSynced = false;
    rtc::saveSystemTime();
    Serial.println("Ora sincronizzata via NTP");
  }

  if (millis() - lastFrame < 30) return;   // ~33 fotogrammi al secondo
  lastFrame = millis();
  updateBrightness();

  struct tm t;
  time_t now = time(nullptr);
  localtime_r(&now, &t);
  nightNow = cfg.nightOn && timeValid() &&
             (cfg.nightFrom <= cfg.nightTo ? (t.tm_hour >= cfg.nightFrom && t.tm_hour < cfg.nightTo)
                                           : (t.tm_hour >= cfg.nightFrom || t.tm_hour < cfg.nightTo));
  blendFrames = cfg.fade && (mode == MODE_CLOCK || mode == MODE_DEMO);

  // eventi allo scoccare del minuto
  if (timeValid() && t.tm_min != lastMinute) {
    if (lastMinute >= 0 && t.tm_min == 0) {
      if (cfg.hourAnim && !nightNow && displayOn && mode == MODE_CLOCK) hanim::begin(cfg.hourAnim);
      if (cfg.sound && !nightNow && mode != MODE_GAME)
        for (uint8_t mh : MELODY_HOURS)
          if (t.tm_hour == mh)
            for (uint8_t e = 0; e < eventCount; e++)
              if (events[e].mel && eventActive(events[e], t)) { player.play((Melody)events[e].mel); break; }
    }
    lastMinute = t.tm_min;
  }

  switch (mode) {
    case MODE_PREVIEW_SPECIAL: {
      drawClock(t, true, previewEvent);
      if (millis() - modeStart > 20000) mode = MODE_CLOCK;
      break;
    }
    case MODE_DEMO: {
      time_t d = demoNow();
      struct tm dt;
      localtime_r(&d, &dt);
      static int demoHour = -1;
      if (dt.tm_min == 0 && dt.tm_hour != demoHour && cfg.hourAnim && millis() - modeStart > 500) hanim::begin(cfg.hourAnim);
      demoHour = dt.tm_min == 0 ? dt.tm_hour : -1;
      if (hanim::active()) hanim::draw(frame); else drawClock(dt, true);
      if (millis() - modeStart > DEMO_MAX_MS) mode = MODE_CLOCK;
      break;
    }
    case MODE_GAME:
      game::update();
      game::draw(frame);
      // 3 minuti senza comandi (o 1 minuto a partita finita): si torna all'orologio
      if (millis() - game::lastInput > (game::over ? 60000UL : 180000UL)) { mode = MODE_CLOCK; game::running = false; }
      break;
    case MODE_TEST_WORDS: {
      const Layout &L = LAYOUTS[cfg.layout];
      uint8_t w = ((millis() - modeStart) / 900) % L.wordCount;
      clearFrame();
      paintPos(L.words[w], CHSV(w * 23, 220, 255));
      break;
    }
    case MODE_TEST_GRID: {
      // accende un LED alla volta nell'ordine della catena: deve seguire la serpentina
      uint16_t i = ((millis() - modeStart) / 80) % (GRID_W * GRID_H);
      clearFrame();
      for (uint8_t y = 0; y < GRID_H; y++)
        for (uint8_t x = 0; x < GRID_W; x++)
          if (xyToIndex(x, y) - SACRIFICIAL_LEDS <= i) frame[y][x] = CRGB(0, 40, 0);
      break;
    }
    default:
      if (!timeValid()) drawWaiting(wm.getConfigPortalActive());
      else if (hanim::active()) hanim::draw(frame);
      else if (!displayOn || (nightNow && cfg.nightLevel == 0)) clearFrame();
      else drawClock(t, !nightNow);
  }
  pushFrame();
}
