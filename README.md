# Parologio

Orologio a parole 12×12 da stampare in 3D: l'ora si legge accendendo le parole giuste
("SONO LE DIECI E UN QUARTO", "IT IS QUARTER PAST TEN").
Griglia **italiana** e **inglese**, parole extra personalizzabili (nomi, auguri, feste),
pagina di controllo dal telefono, atmosfere animate e minigiochi.

- Codice, firmware e guida: [github.com/Parologio-Word-Clock-project/parologio](https://github.com/Parologio-Word-Clock-project/parologio)
- File di stampa e profili Bambu Studio: [Parologio su MakerWorld](https://makerworld.com/it/models/3780685-parologio-parametric-12x12-word-clock-esp32)

![Griglie italiana e inglese](docs/griglie_it_en.png)

## Cosa fa
- **Ora a parole** ogni 5 minuti, in italiano o in inglese
- **Zone extra** sul frontale (fino a 35 lettere) con le parole che vuoi tu
- **Giorni speciali**: compleanni, Natale, San Valentino... le parole extra si accendono da sole, con melodia
- **Pagina web** dal telefono (`http://parologio.local`): colori, palette, luminosità automatica, modalità notte
- **Atmosfere**: caminetto, neve, pioggia digitale, cielo stellato, aurora
- **Minigiochi** (serpente, blocchi, mattoni) con il telefono come joystick
- Sensore **touch** per cambiare atmosfera o spegnere
- **Festa allo scoccare dell'ora**: arcobaleno, fuochi d'artificio, onde, spirale, coriandoli, tenda colorata, cuore o a sorpresa
- **Modalità demo** (1 o 5 minuti al secondo) per foto e video

## Varianti
- **12×12**: l'orologio stampato in 3D, con zone extra (ambiente firmware `supermini`)
- **12×9 in legno**: rettangolare, solo l'ora, lettere fresate dal retro e invisibili da spento (ambiente `variante_12x9`, file in [cad/legno_12x9](cad/legno_12x9/LEGGIMI.md)) — in sviluppo

## Struttura
```
cad/        parologio_frontale_pmm.scad: frontale per MakerWorld (Parametric Model Maker)
            parologio.scad: tutte le parti (frontale, scatola, retro)
            legno_12x9/: DXF per il frontale in legno 12x9
firmware/   progetto PlatformIO per ESP32-C3 SuperMini
docs/       guida di montaggio, schema dei collegamenti
```

## Hardware
- ESP32-C3 SuperMini
- Striscia WS2812 60 LED/m (144 LED + 1)
- Alimentazione USB-C 5 V (caricatore ≥ 15 W)
- Fotoresistenza, buzzer passivo, sensore touch TTP223

Guida completa: [docs/GUIDA.md](docs/GUIDA.md)

## Firmware
1. Installa [PlatformIO](https://platformio.org/) (estensione di VS Code)
2. Primo caricamento via cavo USB: ambiente `supermini` → Upload
3. Al primo avvio collegati alla rete WiFi **Parologio** e scegli la tua rete di casa
4. Apri `http://parologio.local`, imposta **Frontale stampato** e scrivi le **parole extra** uguali a quelle usate per stampare il frontale (si dispongono allo stesso modo)
5. In *Prove e strumenti* scegli la password per gli aggiornamenti via WiFi

## Licenze
- Firmware: [GPL-3.0](LICENSE) — puoi modificarlo e ridistribuirlo, ma le versioni distribuite devono restare open source con la stessa licenza
- CAD, STL e immagini: [CC BY-NC-SA 4.0](cad/LICENSE.md)
