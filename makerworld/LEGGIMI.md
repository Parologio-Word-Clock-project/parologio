# Parologio – file per MakerWorld

Mesh già pronte per creare i profili di stampa in Bambu Studio.
Cornice, lettere e diffusore hanno la **stessa origine**: caricati insieme restano allineati.

Firmware, guida di montaggio e file CAD: [github.com/Parologio-Word-Clock-project/parologio](https://github.com/Parologio-Word-Clock-project/parologio)

Profili di stampa pronti: [Parologio su MakerWorld](https://makerworld.com/it/models/3780685-parologio-parametric-12x12-word-clock-esp32)

| File | Parte | Filamento |
|---|---|---|
| `IT_frontale_cornice_NERO.stl` + `IT_frontale_lettere_TRASLUCIDO.stl` + `IT_frontale_diffusore_BIANCO.stl` | Frontale italiano (parole extra di esempio: AUGURI / BUON NATALE / ANNO TI AMO) | nero + traslucido + bianco |
| `EN_front_frame_BLACK.stl` + `EN_front_letters_TRANSLUCENT.stl` + `EN_front_diffuser_WHITE.stl` | Frontale inglese (MERRY XMAS / HAPPY NEW YEAR) | nero + traslucido + bianco |
| `retro_con_piedini_NERO.stl` | Retro con piedini e culla dell'elettronica | nero |
| `scatola_elettronica_NERO.stl` | Scatola dell'elettronica (136 × 52 × 26 mm) | nero |

## Profilo a tre colori del frontale (Bambu Studio)
1. Trascina **insieme** i tre STL dello stesso frontale → alla domanda
   «caricare come un unico oggetto con più parti?» rispondi **Sì**.
2. Nella lista oggetti: *cornice* → filamento 1 (nero), *lettere* → filamento 2 (traslucido),
   *diffusore* → filamento 3 (bianco). Con due soli filamenti: lettere e diffusore entrambi bianchi.
3. La faccia stampata è quella sul piatto (testo specchiato in vista dall'alto: è corretto).
4. Impostazioni consigliate: ugello 0,4, strato 0,2, 3 perimetri, riempimento 15 %, torre di spurgo,
   piatto texturizzato PEI per un frontale opaco. Nessun supporto.
5. Affetta, controlla tempi e grammi, **Pubblica** (o salva il progetto .3mf e caricalo come profilo).

## Profilo scocca
Piatto 1: retro (lato LED sul piatto, piedini verso l'alto, nessun supporto).
Piatto 2: scatola dell'elettronica (già capovolta, nessun supporto).

## Ingombri
- Frontale 232 × 232 × 18,8 mm → serve un piatto ≥ 232 mm (non entra in 180 × 180).
- Retro 226,7 × 226,7 × 63,8 mm.
