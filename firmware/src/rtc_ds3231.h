// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 andreasaccomani - Parologio
#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <time.h>
#include <sys/time.h>
#include "config.h"

// Supporto minimo e opzionale al modulo RTC DS3231 (rilevato in automatico).
// L'RTC conserva l'ora UTC: serve solo quando manca il WiFi o dopo un blackout.

namespace rtc {

static const uint8_t ADDR = 0x68;
static bool present = false;

static uint8_t bcd2bin(uint8_t v) { return (v & 0x0F) + 10 * (v >> 4); }
static uint8_t bin2bcd(uint8_t v) { return ((v / 10) << 4) | (v % 10); }

inline bool begin() {
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.beginTransmission(ADDR);
  present = (Wire.endTransmission() == 0);
  return present;
}

// Imposta l'orologio di sistema dall'RTC. Ritorna true se l'ora e' plausibile.
inline bool loadSystemTime() {
  if (!present) return false;
  Wire.beginTransmission(ADDR);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;
  if (Wire.requestFrom(ADDR, (uint8_t)7) != 7) return false;
  struct tm t = {};
  t.tm_sec  = bcd2bin(Wire.read() & 0x7F);
  t.tm_min  = bcd2bin(Wire.read());
  t.tm_hour = bcd2bin(Wire.read() & 0x3F);
  Wire.read();  // giorno della settimana
  t.tm_mday = bcd2bin(Wire.read());
  t.tm_mon  = bcd2bin(Wire.read() & 0x1F) - 1;
  t.tm_year = bcd2bin(Wire.read()) + 100;
  if (t.tm_year < 124) return false;  // RTC mai impostato
  // mktime usa il fuso locale: convertiamo da UTC impostando temporaneamente TZ=UTC
  setenv("TZ", "UTC0", 1); tzset();
  time_t epoch = mktime(&t);
  setenv("TZ", TZ_INFO, 1); tzset();
  struct timeval tv = {epoch, 0};
  settimeofday(&tv, nullptr);
  return true;
}

inline void saveSystemTime() {
  if (!present) return;
  time_t now = time(nullptr);
  struct tm t;
  gmtime_r(&now, &t);
  Wire.beginTransmission(ADDR);
  Wire.write(0x00);
  Wire.write(bin2bcd(t.tm_sec));
  Wire.write(bin2bcd(t.tm_min));
  Wire.write(bin2bcd(t.tm_hour));
  Wire.write(bin2bcd(t.tm_wday + 1));
  Wire.write(bin2bcd(t.tm_mday));
  Wire.write(bin2bcd(t.tm_mon + 1));
  Wire.write(bin2bcd(t.tm_year - 100));
  Wire.endTransmission();
}

}  // namespace rtc
