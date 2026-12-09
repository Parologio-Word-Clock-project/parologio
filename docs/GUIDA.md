# Parologio — word clock italiano 12×12

## 1. Cosa serve

### Elettronica
| Pezzo | Quantità | Da dove |
|---|---|---|
| Striscia WS2812E 60 LED/m | 145 LED (12 pezzi da 12 + 1 singolo) | bobina BTF |
| ESP32-C3 SuperMini | 1 | – |
| Resistenza 330 Ω | 1 | kit |
| Resistenza 10 kΩ | 1 | kit |
| Resistenza 1 kΩ | 1 | kit |
| Fotoresistenza 5528 | 1 | kit |
| Diodo 1N4007 | 1 | kit |
| Diodo 1N4148 | 1 | kit |
| Transistor 2N3904 (o PN2222) | 1 | kit |
| Buzzer **passivo** | 1 | kit |
| Condensatori elettrolitici 100 µF | 2–3 | kit |
| Sensore touch TTP223 (tasto) | 1 | casa |
| Jumper rigidi (ponticelli tra le righe) | 33 | kit |
| Cavetti Dupont (tagliati) per i collegamenti all'ESP32 | ~10 | kit |
| Cavo 0,60 mm² (alimentazione) | ~40 cm | tuo |

### Alimentazione e minuteria
| Pezzo | Note |
|---|---|
| Modulo presa USB-C femmina **con resistenze 5,1 kΩ sui CC** | vedi la nota sotto |
| Caricatore ≥ 15 W (5 V 3 A) + cavo | USB-C con cavo C-C, oppure USB-A con cavo A-C |
| Guaina termorestringente | assortita |
| Viti M3 × 12 | 4 (frontale ↔ retro) |
| Viti M3 × 12 | 4 (scatola elettronica larga, testa incassata) |
| Viti M2 × 6 + dado M2 | 2 (presa USB-C sulla scatola: fori a 15,7 mm di interasse, vedi nota) |
| *(opzionale)* modulo RTC DS3231 | tiene l'ora senza WiFi |

> **Attenzione alla presa USB-C.** Molti moduli USB-C economici **non hanno le due resistenze da 5,1 kΩ**
> sui pin CC. Senza di loro un caricatore USB-C con cavo **C-C non dà corrente** e l'orologio resta spento;
> con un caricatore **USB-A e cavo A-C** invece funziona sempre.
> Verifica: collega il modulo con un cavo C-C e misura tra V e G: 5 V = ok, 0 V = mancano le resistenze
> (usa un caricatore USB-A, oppure, se il modulo ha i pin CC1 e CC2, aggiungi una resistenza da 5,1 kΩ tra ciascuno e GND).

---

## 2. Stampa (Bambu Lab A2L + AMS)

Gli STL si esportano da `cad/parologio.scad` (menu `part`): telaio, lettere, diffusore, retro, scatola.
In `makerworld/` trovi già pronti il frontale a **3 colori** (cornice nera, lettere traslucide, diffusore bianco), il retro e la scatola.
Misure da controllare **prima** di stampare il frontale:
- **12 LED della tua striscia devono misurare 200 mm** (passo 16,67 mm);
- **larghezza della striscia ≈ 10 mm** (se è diversa cambia `strip_w` nel file `.scad`).

### Frontale (3 parti in un unico oggetto)
1. In Bambu Studio importa **insieme** `telaio.stl`, `lettere.stl`, `diffusore.stl`.
2. Alla domanda *"Caricare come singolo oggetto con più parti?"* rispondi **Sì**.
3. Assegna i filamenti:
   - `telaio` → **nero** (PLA opaco)
   - `lettere` → **trasparente** (PLA/PETG trasparente; in alternativa bianco)
   - `diffusore` → **bianco**
4. Il frontale è già orientato **a faccia in giù**: le lettere si leggono dal lato piatto sul piano.
   Usa il piatto **texturizzato** per una finitura opaca senza riflessi.
5. Impostazioni: strato 0,2 mm, 3 perimetri, riempimento 15%, **nessun supporto**, torre di spurgo sì.
   I cambi colore avvengono solo nei primi 12 strati: il resto è tutto nero.

### Retro
`retro.stl` — lato LED appoggiato sul piano (le linee guida incise restano sotto), nessun supporto.
I due **piedini da scrivania** sono stampati insieme al retro (pinne verticali, nessuno sbalzo).
Per la versione da muro: nel file `.scad` metti `montaggio = "muro";` e riesporta retro e scatola.

### Scatola elettronica
`scatola.stl` — già capovolta (il "tetto" sul piano), nessun supporto.

---

## 3. Schema dei collegamenti

```
            USB-C (modulo presa)
           VBUS ─────┬──────────────┬───────────────┬──────────────┬───────────────┐
                     │              │               │              │               │
                  [100µF]x2      ESP32 5V      1N4007 ▷|        STRISCIA 5V      buzzer (+)
                   +    –                       (anodo→catodo)   (rosso, riga 1)     │
                     │              │               │              │            buzzer (–)
           GND  ─────┴──────────────┴──────┐        │              │               │
                                           │   LED SACRIFICALE     │          collettore
                                           │   5V ◄─────┘          │           2N3904
                                           ├── GND                 │          emettitore ── GND
                                           │   DIN ◄── 330Ω ── GPIO10           base
                                           │   DOUT ─────────────► STRISCIA DIN  │
                                           │                       (verde)      1kΩ
                                           ├────────────────────── STRISCIA GND  │
                                           │                       (bianco)   GPIO4
                                           │
   ESP32 3V3 ── fotoresistenza ──┬── GPIO3
                                 └── 10kΩ ── GND

   GPIO1 ── I/O del touch TTP223 (VCC → 3.3V, GND → GND)
   DS3231: VCC→3V3, GND→GND, SDA→GPIO6, SCL→GPIO7   (opzionale)
   1N4148 in parallelo al buzzer: catodo (riga nera) verso il +   (protezione)
   ATTENZIONE: + del buzzer -> 5V dell'ESP32 ed emettitore -> G dell'ESP32.
   MAI sulle piazzole del LED sacrificale: gli impulsi del buzzer disturbano i dati (colori a caso).
```

### Pin ESP32-C3 SuperMini usati
| Pin | Collegato a |
|---|---|
| **5V** | +5 V dal modulo USB-C |
| **G** | massa comune |
| **3.3** | fotoresistenza (e DS3231) |
| **10** | 330 Ω → DIN del LED sacrificale |
| **3** | partitore fotoresistenza / 10 kΩ |
| **4** | 1 kΩ → base del 2N3904 (buzzer) |
| **1** | uscita I/O del sensore touch TTP223 |
| **6 / 7** | SDA / SCL del DS3231 (opzionale) |

**Non usare** i pin 2, 8 e 9: servono all'ESP32 per l'avvio.

### Il trucco del LED sacrificale
Il primo LED (un pezzetto da 1 LED tagliato dalla striscia) è alimentato **attraverso il 1N4007**,
quindi a circa 4,3 V. A quella tensione i 3,3 V dell'ESP32 bastano come segnale; il LED
"rigenera" i dati a livello pieno per la matrice. Resta sempre spento ed è nascosto nella scatola.
Attenzione al **verso del diodo**: la riga grigia (catodo) va verso il LED.

### Polarità del 2N3904 (lato piatto verso di te, piedini in basso)
Da sinistra: **E**mettitore – **B**ase – **C**ollettore.

---

## 4. Montaggio

### Prima di tutto: prova su breadboard
1. Carica il firmware sull'ESP32 (sezione 5) **prima** di saldarlo a qualsiasi cosa.
2. Su breadboard collega ESP32 + LED sacrificale + uno spezzone di 3–4 LED.
   All'accensione devi vedere la sequenza rossa/verde del test.

### Striscia sul retro
1. Taglia **12 pezzi da 12 LED** sulle piazzole di rame (+ 1 LED singolo per il sacrificale).
2. Guarda il retro **dal lato LED** (quello con le linee incise). La scritta **IN** è in basso a sinistra.
3. Incolla i pezzi tra le linee guida, **con le frecce stampate sulla striscia nello stesso verso
   delle frecce incise**: la riga in basso va verso destra, quella sopra verso sinistra, e così via a serpentina.
4. Alle estremità salda i ponticelli rigidi del kit tra una riga e la successiva:
   **5V–5V, GND–GND, DO→DI** (3 fili × 11 passaggi = 33 ponticelli).
5. All'inizio (IN, in basso a sinistra) salda 3 fili lunghi circa 15 cm e falli correre lungo il bordo
   in basso fino all'**asola centrale**, poi passali sul lato posteriore.

### Fotoresistenza
Infilala nel foro della cornice in basso a destra (vista dal davanti) dall'interno, nella sua boccola.
Salda due fili e passali nella stessa asola.

### Elettronica nella scatola
1. ESP32 nella culla sul retro (porta USB-C verso l'alto), fissala con una goccia di colla a caldo.
2. LED sacrificale incollato accanto, diodo e resistenza in linea con la guaina.
3. Modulo USB-C dietro la feritoia della scatola, fissato con **2 viti M2 × 6 + dado**.
   > **Avvertenza:** feritoia (9,6 × 3,8 mm) e fori (Ø 2,2 mm, **interasse 15,7 mm**) sono misurati su un
   > modulo con flangia a due fori. Se il tuo modulo ha fori in posizione diversa o non li ha, incollalo
   > con colla a caldo o epossidica, oppure cambia `usb_slot` e `usb_holes` in `cad/parologio.scad`
   > e riesporta la scatola.
4. Buzzer incollato sotto i forellini della scatola.

### Prova prima di chiudere
Alimenta, apri `http://parologio.local` → **Cablaggio righe**: i LED si devono accendere uno dopo
l'altro seguendo la serpentina, dal basso a sinistra fino in alto. Se una riga va al contrario,
è incollata nel verso sbagliato.

### Chiusura
- Frontale sul retro con **4 viti M3 × 12** negli angoli.
- Scatola sulle sue colonnine con **4 viti M3 × 12** (testa incassata); presa USB-C con **2 viti M2 × 6 + dado**.
- L'orologio appoggia sullo **spigolo frontale in basso** e sulla **punta dei due piedini**,
  inclinato all'indietro di circa 6°. Profondità d'appoggio circa 10 cm: sta anche su una mensola.
  Due gommini o feltrini adesivi sotto le punte dei piedini evitano che scivoli.

---

## 5. Firmware

### Primo caricamento (via USB-C dell'ESP32)
1. Installa **Visual Studio Code** + estensione **PlatformIO**.
2. Apri la cartella `firmware/`.
3. Collega l'ESP32 al PC (con il modulo USB-C di alimentazione **scollegato**).
4. Barra in basso di PlatformIO: **ambiente `supermini` → Upload**
   (oppure da terminale `pio run -e supermini -t upload`).
   Se non lo riconosce: tieni premuto **BOOT**, premi e rilascia **RESET**, rilascia BOOT e riprova.

### Primo avvio
1. Gli angoli lampeggiano **viola**: cerca col telefono la rete WiFi **`Parologio`**.
2. Si apre la pagina di configurazione: scegli la tua rete e inserisci la password.
3. Gli angoli diventano **blu** (sincronizzazione ora) e poi compare l'ora.

### Pagina di controllo: `http://parologio.local`
- **Colori:** fisso, uno per parola, arcobaleno; colore dell'ora e degli auguri.
- **Luminosità automatica:** leggi i mV della fotoresistenza a luce spenta e accesa e inseriscili
  come "stanza buia" e "stanza luminosa".
- **Melodie:** "Tanti auguri" o "Jingle Bells" nei giorni speciali, alle **10:00 e alle 20:00**.
- **Prove:** pulsanti per vedere subito ogni giorno speciale, tutte le parole, il cablaggio.

### Tasto touch
Il TTP223 sente il dito attraverso la plastica: va incollato **dentro**, dietro la cornice in basso del frontale, senza fori.
Con un pulsante meccanico verso GND metti `BUTTON_ACTIVE_HIGH 0` in `config.h`.

- pressione breve: cambia modalità colore (o ferma la melodia);
- **5 secondi**: cancella il WiFi salvato e riapre `Parologio`.

### Aggiornamenti successivi senza aprire l'orologio
Ambiente **`ota`** → Upload. Prima scegli la password degli aggiornamenti nella pagina dell'orologio (Prove e strumenti) e scrivila in `platformio.ini` (`--auth=`).

### Personalizzazioni rapide (`firmware/src/`)
- `layout.h` → date, parole e melodie dei giorni speciali, ore della melodia.
- `config.h` → pin, verso del cablaggio, limite di corrente, fuso orario.
