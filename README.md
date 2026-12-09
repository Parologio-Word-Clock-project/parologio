# Parologio

Orologio a parole 12×12 da stampare in 3D: l'ora si legge accendendo le parole giuste
("SONO LE DIECI E UN QUARTO", "IT IS QUARTER PAST TEN").
Griglia **italiana** e **inglese**, parole extra personalizzabili (nomi, auguri, feste),
pagina di controllo dal telefono, atmosfere animate e minigiochi.

![Griglie italiana e inglese](docs/griglie_it_en.png)

## Cosa fa
- **Ora a parole** ogni 5 minuti, in italiano o in inglese
- **Zone extra** sul frontale (fino a 35 lettere) con le parole che vuoi tu
- **Giorni speciali**: compleanni, Natale, San Valentino... le parole extra si accendono da sole, con melodia
- **Pagina web** dal telefono (`http://parologio.local`): colori, palette, luminosità automatica, modalità notte
- **Atmosfere**: caminetto, neve, pioggia digitale, cielo stellato, aurora
- **Minigiochi** (serpente, blocchi, mattoni) con il telefono come joystick
- Sensore **touch** per cambiare atmosfera o spegnere

## Struttura
```
cad/        frontale parametrico OpenSCAD (lingua + parole extra) e scatola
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
4. Apri `http://parologio.local`, imposta **Frontale stampato** e le **parole extra** come sul tuo frontale
5. In *Prove e strumenti* scegli la password per gli aggiornamenti via WiFi

## Licenze
- Firmware: [MIT](LICENSE)
- CAD, STL e immagini: [CC BY-NC-SA 4.0](cad/LICENSE.md)
