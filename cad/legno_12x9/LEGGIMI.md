# Parologio 12×9 — frontale in legno

Variante rettangolare: 12 colonne × 9 righe, solo l'ora, striscia LED da 60 LED/m.
Le lettere si fresano **dal retro** lasciando un velo di legno davanti: da spento si vede solo una tavola liscia.

| File | Cosa contiene |
|---|---|
| `prova_velo.dxf` | prova da fare per prima: 167,3 × 50,7 mm, lettere R ed E a 4 spessori di velo |
| `frontale_12x9_retro.dxf` | frontale completo: 234 × 184 mm |
| `genera_dxf.py` | script che genera i due DXF (misure e font modificabili in testa) |

## Per chi fresa
- Unità in **millimetri**, scala 1:1. Il disegno è **già specchiato**: si lavora con il davanti appoggiato al piano.
- Fresa da **1 mm** per le lettere (alte 8,6 mm). Con 1,5 mm i tratti si interrompono.
- Livelli del frontale:
  - `CONTORNO`: bordo esterno del pezzo
  - `TASCA`: ribasso sul retro, per arrivare vicino al davanti con una fresa più grossa
  - `LETTERE`: da svuotare fino a lasciare il velo
  - `CENTRI_LED`: solo riferimento, **non fresare**
- Profondità di partenza: tasca fino a lasciare **3 mm** di legno, poi lettere fino al velo scelto. La fresa deve avere almeno 3 mm di tagliente utile.
- Nella prova ogni livello `LETTERE_VELO_…` indica lo spessore da **lasciare** (0,6 / 0,8 / 1,0 / 1,5 mm).
- La profondità va misurata dal **piano di appoggio** (davanti del pezzo), non dalla faccia superiore: così lo spessore del velo non dipende da quello della tavola.

## Firmware
Ambiente PlatformIO `variante_12x9` (senza fotoresistenza): `pio run -e variante_12x9 -t upload`
