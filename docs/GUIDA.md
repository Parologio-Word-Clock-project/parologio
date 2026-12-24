# Parologio — word clock 12×12 (italiano e inglese)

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

In `makerworld/` trovi già pronti il frontale a **3 colori** (cornice nera, lettere traslucide, diffusore bianco),
in italiano (`IT_frontale_*.stl`) e in inglese (`EN_front_*.stl`), il retro (`retro_con_piedini_NERO.stl`)
e la scatola (`scatola_elettronica_NERO.stl`). I profili di stampa pronti sono su
[MakerWorld](https://makerworld.com/it/models/3780685-parologio-parametric-12x12-word-clock-esp32).
Per un frontale con parole extra tue usa `cad/parologio_frontale_pmm.scad` (anche dal *Parametric Model Maker*
di MakerWorld); tutte le parti si esportano anche da `cad/parologio.scad` (menu `part`).
Misure da controllare **prima** di stampare il frontale:
- **12 LED della tua striscia devono misurare 200 mm** (passo 16,67 mm);
- **larghezza della striscia ≈ 10 mm** (se è diversa cambia `strip_w` nel file `.scad`).

### Frontale (3 parti in un unico oggetto)
1. In Bambu Studio importa **insieme** i tre STL del frontale (cornice, lettere, diffusore).
2. Alla domanda *"Caricare come singolo oggetto con più parti?"* rispondi **Sì**.
3. Assegna i filamenti:
   - cornice → **nero** (PLA opaco)
   - lettere → **traslucido** (PLA/PETG trasparente; in alternativa bianco)
   - diffusore → **bianco**
4. Il frontale è già orientato **a faccia in giù**: le lettere si leggono dal lato piatto sul piano.
   Usa il piatto **texturizzato** per una finitura opaca senza riflessi.
5. Impostazioni: strato 0,2 mm, 3 perimetri, riempimento 15%, **nessun supporto**, torre di spurgo sì.
   I cambi colore avvengono solo nei primi 12 strati: il resto è tutto nero.

### Retro
`retro_con_piedini_NERO.stl` — lato LED appoggiato sul piano (le linee guida incise restano sotto), nessun supporto.
I due **piedini da scrivania** sono stampati insieme al retro (pinne verticali, nessuno sbalzo).
Per la versione da muro: nel file `.scad` metti `montaggio = "muro";` e riesporta retro e scatola.

### Scatola elettronica
`scatola_elettronica_NERO.stl` — già capovolta (il "tetto" sul piano), nessun supporto.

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
1. Carica il firmware sull'ESP32 **prima** di saldarlo a qualsiasi cosa: basta l'ESP32 nudo collegato
   al PC con un cavo USB-C nella sua presa (vedi *5. Firmware → Primo caricamento*).
   Se il caricamento riesce, la scheda è buona: solo allora inizia a saldare.
2. Su breadboard collega ESP32 + LED sacrificale + uno spezzone di 3–4 LED.
   All'accensione si accendono le righe una alla volta (primo LED rosso, gli altri verdi):
   è il test di avvio. Con uno spezzone corto vedi solo i primi LED, va bene così.

### Striscia sul retro
1. Taglia **12 pezzi da 12 LED** sulle piazzole di rame (+ 1 LED singolo per il sacrificale).
2. Guarda il retro **dal lato LED** (quello con le linee incise). La scritta **IN** è in basso a sinistra.
3. Incolla i pezzi tra le linee guida, **con le frecce stampate sulla striscia nello stesso verso
   delle frecce incise**: la riga in basso va verso destra, quella sopra verso sinistra, e così via a serpentina.
   Se hai già saldato partendo da un altro angolo (per esempio in alto a destra), non dissaldare:
   nella pagina web, in *Prove e strumenti → Ingresso della striscia*, scegli l'angolo in cui entra il filo dati
   e controlla con *Cablaggio righe*.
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

### Primo caricamento (via USB-C dell'ESP32, prima di saldare)
Va fatto una volta sola, con l'ESP32 ancora **nudo**: niente fili saldati, niente breadboard.
1. Installa **Visual Studio Code** + estensione **PlatformIO**.
2. Scarica il repository (pulsante *Code → Download ZIP* su GitHub, oppure `git clone`) e apri la cartella `firmware/`.
   Al primo avvio PlatformIO scarica da solo le librerie e la piattaforma ESP32: serve qualche minuto.
3. Collega l'ESP32 al PC con un cavo USB-C **dati** (alcuni cavi caricano soltanto: se il PC non vede nulla, cambia cavo).
4. Barra in basso di PlatformIO: **ambiente `supermini` → Upload**
   (oppure da terminale `pio run -e supermini -t upload`).
   Se non lo riconosce: tieni premuto **BOOT**, premi e rilascia **RESET**, rilascia BOOT e riprova.
5. A fine caricamento compare **SUCCESS**. Se vuoi, prova subito il WiFi (vedi *Primo avvio*): l'ESP32 da solo
   crea già la rete `Parologio`.

> Se devi ricaricare via cavo a orologio montato, **scollega prima l'alimentatore** della presa USB-C della scatola:
> non alimentare l'ESP32 da due parti insieme. Di solito però non serve: gli aggiornamenti successivi passano via WiFi.

### Primo avvio
1. Gli angoli lampeggiano **viola**: cerca col telefono la rete WiFi **`Parologio`**.
2. Si apre la pagina di configurazione: scegli la tua rete e inserisci la password.
3. Gli angoli diventano **blu** (sincronizzazione ora) e poi compare l'ora.

### Pagina di controllo: `http://parologio.local`
Le sezioni si aprono e si chiudono toccando il titolo. La pagina è in italiano o in inglese, secondo il frontale scelto.
- **Atmosfera:** sfondo animato sotto le parole (caminetto, neve, pioggia digitale, cielo stellato, aurora) e sua intensità.
- **Colore delle parole:** fisso, uno per parola (con palette), arcobaleno, fiamma.
- **Frontale e parole extra:** lingua del frontale e le stesse parole extra usate per stamparlo.
- **Giorni speciali:** in quei giorni le parole scelte si accendono insieme all'ora, con colore e melodia
  ("Tanti auguri" o "Jingle Bells", alle **10:00 e alle 20:00**). Per un compleanno aggiungi un giorno speciale
  con la data e la melodia "Tanti auguri". Il pulsante ▶ lo mostra subito.
- **Luminosità automatica:** a luce spenta premi «buio», a luce accesa «luce»: l'orologio si tara da solo.
- **Notte:** orari in cui resta acceso solo con l'ora, più tenue (0 = spento).
- **Altro:** animazione allo scoccare dell'ora (arcobaleno, fuochi d'artificio, onde, spirale, coriandoli,
  tenda colorata, cuore, a sorpresa; ▶ per provarla), dissolvenza tra i minuti, giochi.
- **Prove e strumenti:** tutte le parole, cablaggio righe, modalità demo, password degli aggiornamenti via WiFi.

### Tasto touch
Il TTP223 sente il dito attraverso la plastica: va incollato **dentro**, dietro la cornice in basso del frontale, senza fori.
Con un pulsante meccanico verso GND metti `BUTTON_ACTIVE_HIGH 0` in `config.h`.

- tocco breve: atmosfera successiva (oppure ferma la melodia, esce dal gioco, riaccende il display);
- **2 secondi**: spegne / riaccende il display;
- **5 secondi**: cancella il WiFi salvato e riapre `Parologio`.

### Aggiornamenti successivi senza aprire l'orologio
1. Nella pagina dell'orologio, *Prove e strumenti*, scegli la **password degli aggiornamenti** (almeno 4 caratteri).
   Finché non la scegli gli aggiornamenti via WiFi sono spenti.
2. Nella cartella `firmware/` crea un file **`personal.ini`** (è escluso da git, così la password non finisce online):
   ```ini
   [env:ota]
   upload_port = parologio.local
   upload_flags =
       --auth=LA_TUA_PASSWORD
       --host_port=34500
   ```
   Se `parologio.local` non viene trovato, al posto suo scrivi l'indirizzo IP dell'orologio (lo vedi nel router).
3. PC e orologio sulla stessa rete WiFi: **ambiente `ota` → Upload** (oppure `pio run -e ota -t upload`).
   Le impostazioni salvate nell'orologio (colori, parole extra, giorni speciali) restano.
   Se il caricamento si ferma subito, il firewall di Windows può bloccare la porta 34500: consenti l'accesso a Python.

### Personalizzazioni rapide (`firmware/src/`)
Parole extra, giorni speciali e colori si cambiano dalla pagina web: non serve toccare il codice.
- `config.h` → pin, verso del cablaggio, limite di corrente, fuso orario, server dell'ora, test di avvio.
- `layout.h` → griglie delle lettere (italiano e inglese) e posizione delle zone extra.
- `main.cpp` → ore in cui suona la melodia (`MELODY_HOURS`, di serie 10 e 20) e valori iniziali.
- **Valori iniziali tuoi** (parole extra, giorni speciali, frontale già scelti al primo avvio): crea
  `firmware/src/personal_defaults.h` (escluso da git) con `DEFAULT_LAYOUT`, `DEFAULT_EXTRA`, `DEFAULT_EVENTS`
  e `DEFAULT_OTA_PASS`, sul modello di quelli all'inizio di `main.cpp`.
