// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 andreasaccomani - Parologio
#pragma once
#include <Arduino.h>
#include "config.h"

// ---------------------------------------------------------------
//  Griglie 12x12 (una per lingua/versione del frontale) e variante 12x9
//
//  MAIUSCOLE = parole dell'ora, minuscole = lettere di riempimento (mai accese),
//  '_' = celle "extra" scelte da chi stampa (riempite dalle impostazioni).
//  Ogni riga e' UTF-8: 12 celle, l'apostrofo e la È contano come una cella.
// ---------------------------------------------------------------

struct WordPos { uint8_t row, col, len; };
struct Segment { uint8_t row, col, len; };   // zona extra (len 0 = non presente)

enum Lang : uint8_t { LANG_IT, LANG_EN };

// Parole dell'ora in italiano (stesso elenco per v1 e v2, posizioni diverse)
enum ItWord : uint8_t {
  IT_SONO, IT_LE, IT_E_ACC, IT_L_APOS,
  IT_UNA, IT_DUE, IT_TRE, IT_QUATTRO, IT_CINQUE, IT_SEI, IT_SETTE, IT_OTTO,
  IT_NOVE, IT_DIECI, IT_UNDICI, IT_DODICI,
  IT_E, IT_MENO, IT_M_DIECI, IT_M_VENTI, IT_M_CINQUE, IT_M_UN, IT_M_QUARTO, IT_M_MEZZA,
  IT_COUNT
};

enum EnWord : uint8_t {
  EN_IT, EN_IS, EN_M_TWENTY, EN_M_FIVE, EN_M_QUARTER, EN_M_HALF, EN_M_TEN, EN_TO, EN_PAST,
  EN_ONE, EN_TWO, EN_THREE, EN_FOUR, EN_FIVE, EN_SIX, EN_SEVEN, EN_EIGHT, EN_NINE,
  EN_TEN, EN_ELEVEN, EN_TWELVE, EN_OCLOCK,
  EN_COUNT
};

#if GRID_H == 9
// --- Italiano 12x9: solo l'ora, senza zone extra (pensato per il frontale in legno) ---
static const WordPos IT_9_WORDS[IT_COUNT] = {
  {0, 0, 4}, {0, 5, 2}, {0, 8, 1}, {0, 10, 2},
  {1, 0, 3}, {1, 3, 3}, {1, 6, 3}, {2, 0, 7}, {3, 0, 6}, {1, 9, 3}, {2, 7, 5}, {5, 0, 4},
  {5, 5, 4}, {4, 0, 5}, {3, 6, 6}, {4, 6, 6},
  {5, 11, 1}, {6, 0, 4}, {6, 5, 5}, {8, 0, 5}, {8, 5, 6}, {6, 10, 2}, {7, 0, 6}, {7, 7, 5},
};
#else
// --- Italiano v1: il primo frontale stampato (È L' a fine prima riga) ---
static const WordPos IT_V1_WORDS[IT_COUNT] = {
  {0, 0, 4}, {0, 5, 2}, {0, 8, 1}, {0, 10, 2},
  {1, 0, 3}, {1, 3, 3}, {1, 6, 3}, {2, 0, 7}, {3, 0, 6}, {1, 9, 3}, {3, 6, 5}, {2, 8, 4},
  {4, 0, 4}, {4, 4, 5}, {5, 0, 6}, {5, 6, 6},
  {6, 0, 1}, {6, 2, 4}, {6, 7, 5}, {7, 0, 5}, {7, 5, 6}, {8, 0, 2}, {8, 3, 6}, {9, 0, 5},
};

// --- Italiano v3: "SONO LE DUE" in prima riga, "È L' UNA TRE" staccati in seconda ---
static const WordPos IT_V3_WORDS[IT_COUNT] = {
  {0, 0, 4}, {0, 5, 2}, {1, 0, 1}, {1, 2, 2},
  {1, 4, 3}, {0, 8, 3}, {1, 9, 3}, {2, 0, 7}, {3, 0, 6}, {4, 9, 3}, {3, 6, 5}, {2, 8, 4},
  {4, 0, 4}, {4, 4, 5}, {5, 0, 6}, {5, 6, 6},
  {6, 0, 1}, {6, 2, 4}, {6, 7, 5}, {7, 0, 5}, {7, 5, 6}, {8, 0, 2}, {8, 3, 6}, {9, 0, 5},
};

// --- Italiano v2 (frontali stampati fino al 10/12/2026): "È L'UNA" tutto attaccato in seconda riga ---
static const WordPos IT_V2_WORDS[IT_COUNT] = {
  {0, 0, 4}, {0, 5, 2}, {1, 0, 1}, {1, 1, 2},
  {1, 3, 3}, {1, 6, 3}, {1, 9, 3}, {2, 0, 7}, {3, 0, 6}, {4, 9, 3}, {3, 6, 5}, {2, 8, 4},
  {4, 0, 4}, {4, 4, 5}, {5, 0, 6}, {5, 6, 6},
  {6, 0, 1}, {6, 2, 4}, {6, 7, 5}, {7, 0, 5}, {7, 5, 6}, {8, 0, 2}, {8, 3, 6}, {9, 0, 5},
};

// --- Inglese ---
static const WordPos EN_WORDS[EN_COUNT] = {
  {0, 0, 2}, {0, 3, 2}, {0, 6, 6}, {1, 0, 4}, {1, 5, 7}, {2, 0, 4}, {2, 5, 3}, {2, 9, 2}, {3, 0, 4},
  {3, 5, 3}, {3, 9, 3}, {4, 6, 5}, {5, 0, 4}, {6, 0, 4}, {5, 5, 3}, {4, 0, 5}, {6, 5, 5}, {7, 7, 4},
  {5, 9, 3}, {7, 0, 6}, {8, 0, 6}, {9, 0, 7},
};

#endif

struct Layout {
  const char *id;          // usato nelle impostazioni
  const char *name;        // mostrato nella pagina
  Lang lang;
  const char *rows[GRID_H];
  const WordPos *words;
  uint8_t wordCount;
  Segment extras[5];
};

static const Layout LAYOUTS[] = {
#if GRID_H == 9
  {"it9", "Italiano 12x9", LANG_IT,
   {"SONO LE È L'", "UNADUETRESEI", "QUATTROSETTE", "CINQUEUNDICI", "DIECI DODICI", "OTTO NOVE  E",
    "MENO DIECIUN", "QUARTO MEZZA", "VENTICINQUE "},
   IT_9_WORDS, IT_COUNT, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}},
#else
  {"it3", "Italiano", LANG_IT,
   {"SONOrLEbDUEt", "ÈsL'UNAkzTRE", "QUATTROcOTTO", "CINQUESETTEa", "NOVEDIECISEI", "UNDICIDODICI",
    "EsMENOrDIECI", "VENTICINQUEl", "UNzQUARTO___", "MEZZAf______", "____________", "____________"},
   IT_V3_WORDS, IT_COUNT, {{0, 0, 0}, {8, 9, 3}, {9, 6, 6}, {10, 0, 12}, {11, 0, 12}}},
  {"it2", "Italiano (stampato fino al 10/12/2026: ÈL'UNA attaccato)", LANG_IT,
   {"SONOrLE_____", "ÈL'UNADUETRE", "QUATTROcOTTO", "CINQUESETTEa", "NOVEDIECISEI", "UNDICIDODICI",
    "EsMENOrDIECI", "VENTICINQUEl", "UNzQUARTO___", "MEZZAf______", "____________", "____________"},
   IT_V2_WORDS, IT_COUNT, {{0, 7, 5}, {8, 9, 3}, {9, 6, 6}, {10, 0, 12}, {11, 0, 12}}},
  {"en", "English", LANG_EN,
   {"ITlISaTWENTY", "FIVEtQUARTER", "HALFcTENsTOm", "PASTrONEdTWO", "SEVENpTHREEk", "FOURhSIXwTEN",
    "FIVEbEIGHT__", "ELEVENfNINEg", "TWELVEn_____", "O'CLOCKu____", "____________", "____________"},
   EN_WORDS, EN_COUNT, {{6, 10, 2}, {8, 7, 5}, {9, 8, 4}, {10, 0, 12}, {11, 0, 12}}},
  {"it1", "Italiano (prima versione: È L' in alto a destra)", LANG_IT,
   {"SONOrLEbÈtL'", "UNADUETRESEI", "QUATTROcOTTO", "CINQUESETTEa", "NOVEDIECIrtp", "UNDICIDODICI",
    "EsMENOrDIECI", "VENTICINQUEl", "UNzQUARTO___", "MEZZAf______", "____________", "____________"},
   IT_V1_WORDS, IT_COUNT, {{0, 0, 0}, {8, 9, 3}, {9, 6, 6}, {10, 0, 12}, {11, 0, 12}}},
#endif
};
static const uint8_t LAYOUT_COUNT = sizeof(LAYOUTS) / sizeof(LAYOUTS[0]);

// Parole dell'ora: restituisce le posizioni da accendere (max 8)
inline uint8_t timeWords(const Layout &L, int hour, int minute, WordPos *out) {
  uint8_t n = 0;
  int m5 = minute / 5;   // 0..11
  if (L.lang == LANG_IT) {
    const WordPos *W = L.words;
    static const uint8_t HOUR[13] = {IT_DODICI, IT_UNA, IT_DUE, IT_TRE, IT_QUATTRO, IT_CINQUE, IT_SEI,
                                     IT_SETTE, IT_OTTO, IT_NOVE, IT_DIECI, IT_UNDICI, IT_DODICI};
    int h12 = (hour + (m5 >= 7 ? 1 : 0)) % 12;   // dai 35 minuti: "meno" con l'ora dopo
    if (h12 == 1) { out[n++] = W[IT_E_ACC]; out[n++] = W[IT_L_APOS]; }
    else          { out[n++] = W[IT_SONO];  out[n++] = W[IT_LE]; }
    out[n++] = W[HOUR[h12]];
    static const uint8_t M[12][3] = {   // {connettore, parola, parola} (255 = niente)
      {255, 255, 255}, {IT_E, IT_M_CINQUE, 255}, {IT_E, IT_M_DIECI, 255}, {IT_E, IT_M_UN, IT_M_QUARTO},
      {IT_E, IT_M_VENTI, 255}, {IT_E, IT_M_VENTI, IT_M_CINQUE}, {IT_E, IT_M_MEZZA, 255},
      {IT_MENO, IT_M_VENTI, IT_M_CINQUE}, {IT_MENO, IT_M_VENTI, 255}, {IT_MENO, IT_M_UN, IT_M_QUARTO},
      {IT_MENO, IT_M_DIECI, 255}, {IT_MENO, IT_M_CINQUE, 255}};
    for (uint8_t k = 0; k < 3; k++) if (M[m5][k] != 255) out[n++] = W[M[m5][k]];
  } else {
    const WordPos *W = L.words;
    static const uint8_t HOUR[13] = {EN_TWELVE, EN_ONE, EN_TWO, EN_THREE, EN_FOUR, EN_FIVE, EN_SIX,
                                     EN_SEVEN, EN_EIGHT, EN_NINE, EN_TEN, EN_ELEVEN, EN_TWELVE};
    int h12 = (hour + (m5 >= 7 ? 1 : 0)) % 12;   // from :35 "... TO" the next hour
    out[n++] = W[EN_IT]; out[n++] = W[EN_IS];
    static const uint8_t M[12][3] = {
      {255, 255, 255}, {EN_M_FIVE, EN_PAST, 255}, {EN_M_TEN, EN_PAST, 255}, {EN_M_QUARTER, EN_PAST, 255},
      {EN_M_TWENTY, EN_PAST, 255}, {EN_M_TWENTY, EN_M_FIVE, EN_PAST}, {EN_M_HALF, EN_PAST, 255},
      {EN_M_TWENTY, EN_M_FIVE, EN_TO}, {EN_M_TWENTY, EN_TO, 255}, {EN_M_QUARTER, EN_TO, 255},
      {EN_M_TEN, EN_TO, 255}, {EN_M_FIVE, EN_TO, 255}};
    for (uint8_t k = 0; k < 3; k++) if (M[m5][k] != 255) out[n++] = W[M[m5][k]];
    out[n++] = W[HOUR[h12]];
    if (m5 == 0) out[n++] = W[EN_OCLOCK];
  }
  return n;
}

// ---------------------------------------------------------------
//  Celle: ogni cella e' un carattere UTF-8 (fino a 2 byte qui: lettere accentate)
// ---------------------------------------------------------------
struct Cell { char s[4]; };

// Legge il prossimo carattere UTF-8 da p, lo copia in c e restituisce i byte letti
inline uint8_t nextGlyph(const char *p, Cell &c) {
  uint8_t b = (uint8_t)p[0], n = 1;
  if (b >= 0xF0) n = 4; else if (b >= 0xE0) n = 3; else if (b >= 0xC0) n = 2;
  uint8_t k = 0;
  for (; k < n && k < 3 && p[k]; k++) c.s[k] = p[k];
  c.s[k] = 0;
  return n;
}

// Maiuscolo per ASCII e per le vocali accentate italiane (à è é ì ò ù)
inline void upperGlyph(Cell &c) {
  uint8_t b0 = (uint8_t)c.s[0], b1 = (uint8_t)c.s[1];
  if (b0 >= 'a' && b0 <= 'z') c.s[0] = b0 - 32;
  else if (b0 == 0xC3 && b1 >= 0xA0 && b1 <= 0xBE) c.s[1] = b1 - 0x20;
}

inline bool isGap(const Cell &c) {
  return c.s[0] == 0 || c.s[0] == ' ' || c.s[0] == '.' || c.s[0] == '_' || c.s[0] == '-' ||
         (uint8_t)c.s[0] == 0xC2;   // "·"
}

// Spezza una stringa UTF-8 in celle maiuscole (max n). Restituisce quante.
inline uint8_t toCells(const String &s, Cell *out, uint8_t n) {
  const char *p = s.c_str();
  uint8_t k = 0;
  while (*p && k < n) {
    p += nextGlyph(p, out[k]);
    upperGlyph(out[k]);
    k++;
  }
  return k;
}
