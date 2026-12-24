// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 andreasaccomani - Parologio
#pragma once

// ---------------------------------------------------------------
//  Pin ESP32-C3 SuperMini  (evitare GPIO 2, 8, 9: pin di avvio)
// ---------------------------------------------------------------
#define PIN_LED      10   // DATI striscia (attraverso resistenza 330 ohm)
#define PIN_LDR       3   // fotoresistenza: 3V3 -- LDR -- GPIO3 -- 10k -- GND
#define PIN_BUZZER    4   // buzzer passivo (l'altro capo a GND)
#define PIN_BUTTON    1   // tasto: sensore touch TTP223 (uscita I/O) o pulsante verso GND
// 1 = sensore touch TTP223 (uscita ALTA quando tocchi, impostazione di fabbrica)
// 0 = pulsante meccanico tra GPIO1 e GND
#define BUTTON_ACTIVE_HIGH 1
#define PIN_SDA       6   // DS3231 opzionale
#define PIN_SCL       7

// ---------------------------------------------------------------
//  Matrice LED
// ---------------------------------------------------------------
// 12x12 = orologio quadrato; 12x9 = variante rettangolare (ambiente "variante_12x9" in platformio.ini)
#define GRID_W 12
#ifndef GRID_H
#define GRID_H 12
#endif
#if GRID_H != 12 && GRID_H != 9
#error "Griglie disponibili: 12x12 e 12x9"
#endif

// 0 = nessuna fotoresistenza montata: la luminosita' parte su "fissa"
#ifndef HAS_LDR
#define HAS_LDR 1
#endif

// LED "sacrificale" del trucco del diodo: e' il primo della catena e resta spento.
// Metti 0 se colleghi i dati direttamente alla matrice (o usi un 74AHCT125).
#define SACRIFICIAL_LEDS 1
#define NUM_LEDS (GRID_W * GRID_H + SACRIFICIAL_LEDS)

// Da dove entra il segnale nella matrice, GUARDANDO IL LATO DEI LED (= dal davanti).
// Default: angolo in basso a sinistra, prima riga verso destra, poi a serpentina in su.
#define WIRING_START_BOTTOM 1   // 1 = riga in basso, 0 = riga in alto
#define WIRING_START_LEFT   1   // 1 = colonna a sinistra, 0 = a destra

// Limite di corrente (mA) per non mandare in crisi il caricatore USB-C
#define MAX_MILLIAMPS 2000

// ---------------------------------------------------------------
//  Rete e ora
// ---------------------------------------------------------------
#define HOSTNAME      "parologio"          // http://parologio.local
#define AP_NAME       "Parologio"          // WiFi di configurazione al primo avvio
#define TZ_INFO       "CET-1CEST,M3.5.0,M10.5.0/3"   // Italia con ora legale automatica
#define NTP_SERVER_1  "time.inrim.it"
#define NTP_SERVER_2  "it.pool.ntp.org"

// Test righe all'accensione (utile per verificare il cablaggio)
#define BOOT_ROW_TEST 1
