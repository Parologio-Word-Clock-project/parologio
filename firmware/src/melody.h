// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 andreasaccomani - Parologio
#pragma once
#include <Arduino.h>
#include "config.h"
enum Melody : uint8_t { MEL_NONE, MEL_AUGURI, MEL_JINGLE };

// Riproduttore di melodie non bloccante per buzzer passivo (LEDC)

struct Note { uint16_t freq; uint16_t ms; };

#define N_C5 523
#define N_D5 587
#define N_E5 659
#define N_F5 698
#define N_G5 784
#define N_G4 392
#define N_A4 440
#define N_B4 494
#define N_REST 0

// "Tanti auguri a te" (melodia tradizionale, pubblico dominio)
static const Note MELODY_AUGURI[] = {
  {N_G4,300},{N_G4,150},{N_A4,450},{N_G4,450},{N_C5,450},{N_B4,900},
  {N_G4,300},{N_G4,150},{N_A4,450},{N_G4,450},{N_D5,450},{N_C5,900},
  {N_G4,300},{N_G4,150},{N_G5,450},{N_E5,450},{N_C5,450},{N_B4,450},{N_A4,900},
  {N_F5,300},{N_F5,150},{N_E5,450},{N_C5,450},{N_D5,450},{N_C5,1200},
};

// "Jingle Bells" ritornello (pubblico dominio)
static const Note MELODY_JINGLE[] = {
  {N_E5,250},{N_E5,250},{N_E5,500},{N_E5,250},{N_E5,250},{N_E5,500},
  {N_E5,250},{N_G5,250},{N_C5,375},{N_D5,125},{N_E5,1000},
  {N_F5,250},{N_F5,250},{N_F5,375},{N_F5,125},{N_F5,250},{N_E5,250},{N_E5,250},{N_E5,125},{N_E5,125},
  {N_E5,250},{N_D5,250},{N_D5,250},{N_E5,250},{N_D5,500},{N_G5,500},
};

class MelodyPlayer {
 public:
  void begin() {
    ledcSetup(kChannel, 2000, 10);
    ledcAttachPin(PIN_BUZZER, kChannel);
    ledcWriteTone(kChannel, 0);
  }

  void play(Melody m) {
    switch (m) {
      case MEL_AUGURI: notes = MELODY_AUGURI; count = sizeof(MELODY_AUGURI) / sizeof(Note); break;
      case MEL_JINGLE: notes = MELODY_JINGLE; count = sizeof(MELODY_JINGLE) / sizeof(Note); break;
      default: return;
    }
    idx = 0;
    startNote();
  }

  // Bip singolo (giochi): non interrompe una melodia in corso
  void beep(uint16_t freq, uint16_t ms) {
    if (notes && notes != &single) return;
    single = {freq, ms};
    notes = &single;
    count = 1;
    idx = 0;
    startNote();
  }

  bool playing() const { return notes != nullptr; }

  void update() {
    if (!notes) return;
    uint32_t now = millis();
    if (inGap) {
      if (now - noteStart >= notes[idx].ms) {
        idx++;
        if (idx >= count) { stop(); return; }
        startNote();
      }
    } else if (now - noteStart >= notes[idx].ms * 9 / 10) {
      ledcWriteTone(kChannel, 0);   // breve pausa per staccare le note uguali
      inGap = true;
    }
  }

  void stop() {
    ledcWriteTone(kChannel, 0);
    notes = nullptr;
  }

 private:
  static const uint8_t kChannel = 0;
  const Note *notes = nullptr;
  Note single = {0, 0};
  size_t count = 0, idx = 0;
  uint32_t noteStart = 0;
  bool inGap = false;

  void startNote() {
    noteStart = millis();
    inGap = false;
    ledcWriteTone(kChannel, notes[idx].freq);
  }
};
