// =====================================================================
//  PAROLOGIO - frontale parametrico (MakerWorld Parametric Model Maker)
//  Orologio a parole 12x12 per striscia LED WS2812 60 LED/m (passo 16,67 mm)
//  Licenza CC BY-NC-SA 4.0
//
//  Il frontale si stampa A FACCIA IN GIU' in tre filamenti:
//  cornice (scuro) + lettere (traslucido) + diffusore (bianco).
//  Con due soli filamenti: lettere e diffusore entrambi bianchi.
//  Le parole extra vanno scritte UGUALI anche nella pagina dell'orologio
//  (Frontale e parole extra -> Parole extra): il firmware le dispone allo stesso modo.
// =====================================================================

/* [Quadrante · Clock face] */
// IT: lingua delle parole dell'ora (IT = italiano, EN = inglese) · EN: language of the time words (IT = Italian, EN = English)
lingua = "IT"; // [IT, EN]

/* [Parole extra · Extra words] */
// IT: parole personali (nomi, auguri, feste). Riempiono in ordine le righe libere sotto l'ora, fino a 33 lettere. Separale con uno spazio; la barra (/) passa alla zona successiva. Scrivile uguali nella pagina web dell'orologio. · EN: your own words (names, greetings, holidays). They fill the free rows below the time in reading order, up to 33 letters. Separate them with a space; a slash (/) jumps to the next area. Type the same words in the clock's web page.
parole_extra = "AUGURI BUON NATALE ANNO TI AMO";
// IT: cosa mettere nelle celle libere: casuale = lettere a caso, ripeti parole = le tue lettere ripetute, punto = un puntino · EN: what goes in the empty cells: casuale = random letters, ripeti parole = your letters repeated, punto = a small dot
riempitivo = "casuale"; // [casuale, ripeti parole, punto]

/* [Aspetto · Look] */
// IT: font delle lettere; per l'italiano scegline uno con le lettere accentate (È) · EN: letter font; for Italian pick one with accented letters (È)
font_lettere = "Liberation Sans:style=Bold"; // font
// IT: altezza delle lettere in mm · EN: letter height in mm
altezza_lettere = 9; // [6:0.5:11]
// IT: colore della cornice nell'anteprima e nel 3MF · EN: frame color in the preview and in the 3MF
colore_frontale = "#1A1A1A"; // color
// IT: colore delle lettere (consigliato PLA traslucido o naturale) · EN: letter color (translucent or natural PLA recommended)
colore_lettere = "#DCE3E6"; // color
// IT: colore del diffusore, il velo da 0,6 mm dietro le lettere (consigliato PLA bianco) · EN: diffuser color, the 0.6 mm layer behind the letters (white PLA recommended)
colore_diffusore = "#FFFFFF"; // color

/* [Esportazione · Export] */
// IT: parti da generare: frontale completo (3 colori, per AMS) oppure solo cornice / solo lettere / solo diffusore (un pezzo alla volta, senza AMS). copertura = lastrina sottile da calzare sopra un frontale gia' stampato (rovinato o da cambiare colore): stesse parole e stesso font del frontale, 2 colori · EN: parts to generate: frontale completo = full front (3 colors, for AMS); solo cornice = frame only, solo lettere = letters only, solo diffusore = diffuser only (one part at a time, without AMS). copertura = cover, a thin plate that slips over an already printed front (damaged, or to change color): same words and font as that front, 2 colors
parte = "frontale completo"; // [frontale completo, solo cornice, solo lettere, solo diffusore, copertura]
// IT: solo per la copertura: spessore della lastrina (0,2 = 1 strato, 0,4 = 2 strati, copre meglio). Il bordino scende per tutti i 18,8 mm del fianco: se lo vuoi piu' corto taglialo · EN: cover only: plate thickness (0.2 = 1 layer, 0.4 = 2 layers, hides more). The rim runs the full 18.8 mm of the side: trim it if you want it shorter
spessore_copertura = 0.4; // [0.2, 0.4]

/* [Hidden] */
$fn = 32;
P = 1000 / 60;            // passo LED
N = 12;
G = N * P;                // 200 mm
border = 16;
OUT = G + 2 * border;     // 232 mm
t_front = 1.8;            // spessore pannello frontale (lettere)
t_diff = 0.6;             // spessore diffusore
wall_t = 1.2;             // pareti della griglia anti-luce
wall_h = 14;              // distanza lettere-LED
out_wall = 2.4;
DEPTH = t_front + wall_h + 3;
r_corner = 4;
strip_w = 10;
strip_t = 0.8;
edge_notch = 3.5;
boss_pos = OUT / 2 - 8;
screw_hole = 2.8;
ldr_x = 18;

// --------------------------------------------------------------------
//  Griglie: MAIUSCOLE = parole dell'ora, minuscole = riempimento,
//  "_" = celle libere per le parole extra (uguali al firmware, layout.h)
// --------------------------------------------------------------------
ROWS_IT = ["SONOrLEbDUEt", "ÈsL'UNAkzTRE", "QUATTROcOTTO", "CINQUESETTEa", "NOVEDIECISEI", "UNDICIDODICI",
           "EsMENOrDIECI", "VENTICINQUEl", "UNzQUARTO___", "MEZZAf______", "____________", "____________"];
ROWS_EN = ["ITlISaTWENTY", "FIVEtQUARTER", "HALFcTENsTOm", "PASTrONEdTWO", "SEVENpTHREEk", "FOURhSIXwTEN",
           "FIVEbEIGHT__", "ELEVENfNINEg", "TWELVEn_____", "O'CLOCKu____", "____________", "____________"];
// Zone per le parole extra: solo quelle sotto l'ora, cosi' le frasi restano insieme in basso
// (le celle libere in alto, EN riga 7, ricevono lettere di riempimento)
// Griglia italiana "it3" del firmware: SONO LE DUE in prima riga, È L' UNA TRE staccati in seconda
SEG_IT = [[8, 9, 3], [9, 6, 6], [10, 0, 12], [11, 0, 12]];
SEG_EN = [[8, 7, 5], [9, 8, 4], [10, 0, 12], [11, 0, 12]];
ROWS = lingua == "EN" ? ROWS_EN : ROWS_IT;
SEG = lingua == "EN" ? SEG_EN : SEG_IT;
FILL = "RBTKPFZGHMVCLDSNU";

// ---------- testo ----------
function upper(c) = let(o = ord(c))
  ((o >= 97 && o <= 122) || (o >= 224 && o <= 254 && o != 247)) ? chr(o - 32) : c;
function up(s) = len(s) == 0 ? "" : str(upper(s[0]), up(substr(s, 1)));
function substr(s, a, n = -1) = let(e = n < 0 ? len(s) : min(len(s), a + n))
  a >= e ? "" : str(s[a], substr(s, a + 1, e - a - 1));
// parole separate da spazi
function words(s, i = 0, cur = "", acc = []) =
  i >= len(s) ? (cur == "" ? acc : concat(acc, [cur]))
  : s[i] == " " ? words(s, i + 1, "", cur == "" ? acc : concat(acc, [cur]))
  : words(s, i + 1, str(cur, s[i]), acc);

// Disposizione in ordine di lettura: ogni parola va nella zona corrente se ci sta
// (con uno spazio dalla precedente), altrimenti nella prima zona successiva dove entra.
// "/" passa alla zona successiva. Stesso algoritmo nel firmware.
// Risultato: [[zona, colonna nella zona, parola], ...] (zona -1 = non entra)
function place(W, i = 0, z = 0, pos = 0, acc = []) =
  i >= len(W) ? acc
  : W[i] == "/" ? place(W, i + 1, pos > 0 ? z + 1 : z, 0, acc)
  : z >= len(SEG) ? place(W, i + 1, z, pos, concat(acc, [[-1, 0, W[i]]]))
  : let(w = W[i], gap = pos > 0 ? 1 : 0)
    max([for (k = [z : len(SEG) - 1]) SEG[k][2]]) < len(w) ? place(W, i + 1, z, pos, concat(acc, [[-1, 0, w]]))  // troppo lunga: si salta solo lei
    : (pos + gap + len(w) <= SEG[z][2]) ? place(W, i + 1, z, pos + gap + len(w), concat(acc, [[z, pos + gap, w]]))
    : place(W, i, z + 1, 0, acc);

PLACED = place(words(up(parole_extra)));
LETTERS = [for (c = up(parole_extra)) if (c != " " && c != "/") c];

// carattere della cella extra (r,c) se coperta da una parola, altrimenti undef
function extra_char(r, c) = let(h = [for (p = PLACED) if (p[0] >= 0)
    let(s = SEG[p[0]], c0 = s[1] + p[1]) if (s[0] == r && c >= c0 && c < c0 + len(p[2])) p[2][c - c0]])
  len(h) ? h[0] : undef;
function filler(r, c) =
  riempitivo == "punto" ? "·"
  : (riempitivo == "ripeti parole" && len(LETTERS) > 0) ? LETTERS[(r * 12 + c) % len(LETTERS)]
  : FILL[(r * 7 + c * 13) % len(FILL)];
function cell(r, c) = let(b = ROWS[r][c])
  b == "_" ? (let(x = extra_char(r, c)) x == undef ? filler(r, c) : x)
  : (ord(b) >= 97 && ord(b) <= 122) ? filler(r, c)
  : b;

// segnalazioni (non bloccano il render)
for (p = PLACED) if (p[0] < 0)
  echo(str("ATTENZIONE: \"", p[2], "\" non entra nel frontale ed e' stata tolta"));
echo(str("Parole extra disposte: ", [for (z = [0 : len(SEG) - 1])
  str("zona ", z + 1, " (riga ", SEG[z][0] + 1, "): ", [for (p = PLACED) if (p[0] == z) p[2]])]));

// ---------- geometria ----------
function cx(c) = (c - (N - 1) / 2) * P;
function cy(r) = ((N - 1) / 2 - r) * P;

module rounded_square(s, r) { offset(r) square([s - 2 * r, s - 2 * r], center = true); }

module letters_2d() {
  for (r = [0 : N - 1], c = [0 : N - 1]) let(ch = cell(r, c))
    if (ch == "·") translate([cx(c), cy(r)]) circle(d = 1.6);
    else translate([cx(c), cy(r) - altezza_lettere * 0.36])
      text(ch, size = altezza_lettere, font = font_lettere, halign = "center", valign = "baseline");
}

module cornice() {
  // pannello con i fori delle lettere (operazioni in 2D: veloci)
  linear_extrude(t_front) difference() {
    rounded_square(OUT, r_corner);
    letters_2d();
    translate([ldr_x, -(G / 2 + border / 2)]) circle(d = 5.3);   // fotoresistenza
  }
  // griglia anti-luce con le tacche per la striscia e per i ponticelli
  translate([0, 0, t_front]) difference() {
    linear_extrude(wall_h) for (i = [0 : N]) {
      translate([-G / 2 + i * P - wall_t / 2, -G / 2 - wall_t / 2]) square([wall_t, G + wall_t]);
      translate([-G / 2 - wall_t / 2, -G / 2 + i * P - wall_t / 2]) square([G + wall_t, wall_t]);
    }
    for (r = [0 : N - 1]) translate([-G / 2 - 5, cy(r) - (strip_w + 0.6) / 2, wall_h - strip_t]) cube([G + 10, strip_w + 0.6, strip_t + 1]);
    for (r = [0 : N - 1], sx = [-1, 1]) translate([sx * G / 2 - 3, cy(r) - (strip_w + 2) / 2, wall_h - edge_notch]) cube([6, strip_w + 2, edge_notch + 1]);
  }
  // bordo esterno
  linear_extrude(DEPTH) difference() {
    rounded_square(OUT, r_corner);
    rounded_square(OUT - 2 * out_wall, max(0.5, r_corner - out_wall));
  }
  // torrette per le viti del retro e manicotto della fotoresistenza
  for (sx = [-1, 1], sy = [-1, 1]) translate([sx * boss_pos, sy * boss_pos, t_front])
    difference() { cylinder(d = 8, h = wall_h); cylinder(d = screw_hole, h = wall_h + 1); }
  translate([ldr_x, -(G / 2 + border / 2), t_front])
    difference() { cylinder(d = 8, h = 5); translate([0, 0, -1]) cylinder(d = 5.3, h = 7); }
}

module lettere() {
  linear_extrude(t_front) intersection() { letters_2d(); square(G, center = true); }
}

module diffusore() {
  // un velo in ogni cella, appoggiato sopra le lettere
  s = P - wall_t - 0.1;
  translate([0, 0, t_front]) linear_extrude(t_diff)
    for (r = [0 : N - 1], c = [0 : N - 1]) translate([cx(c) - s / 2, cy(r) - s / 2]) square([s, s]);
}

// Copertura: lastrina + bordino che calza sui fianchi del frontale (gioco 0,2 mm per lato)
cover_wall = 0.8;
cover_gap = 0.2;
module copertura_cornice() {
  t = spessore_copertura;
  difference() {
    union() {
      linear_extrude(t) rounded_square(OUT + 2 * (cover_gap + cover_wall), r_corner + cover_gap + cover_wall);
      linear_extrude(t + DEPTH) difference() {
        rounded_square(OUT + 2 * (cover_gap + cover_wall), r_corner + cover_gap + cover_wall);
        rounded_square(OUT + 2 * cover_gap, r_corner + cover_gap);
      }
    }
    translate([0, 0, -1]) linear_extrude(t + 2) {
      letters_2d();
      translate([ldr_x, -(G / 2 + border / 2)]) circle(d = 5.3);
    }
  }
}
module copertura_lettere() {
  linear_extrude(spessore_copertura) intersection() { letters_2d(); square(G, center = true); }
}

// Modellato visto dal davanti: lo specchio lo rende leggibile stampato a faccia in giu'
mirror([1, 0, 0]) {
  if (parte == "frontale completo" || parte == "solo cornice")   color(colore_frontale) cornice();
  if (parte == "frontale completo" || parte == "solo lettere")   color(colore_lettere) lettere();
  if (parte == "frontale completo" || parte == "solo diffusore") color(colore_diffusore) diffusore();
  if (parte == "copertura") { color(colore_frontale) copertura_cornice(); color(colore_lettere) copertura_lettere(); }
}
