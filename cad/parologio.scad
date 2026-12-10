// ================================================================
//  PAROLOGIO - orologio a parole 12x12 per striscia WS2812 60 LED/m
//  CAD parametrico (OpenSCAD). Licenza CC BY-NC-SA 4.0
//
//  Parti (variabile `part`): telaio NERO, lettere TRASLUCIDO, diffusore BIANCO
//  (questi tre vanno caricati INSIEME come un unico oggetto multi-parte),
//  retro e scatola (nero).
// ================================================================

/* [Frontale] */
// Lingua e disposizione delle lettere (deve coincidere con l'impostazione "Frontale stampato" dell'orologio)
lingua = "italiano"; // [italiano, english, italiano_dic2026, italiano_v1]

/* [Parole extra (spazio = lettera di riempimento)] */
// Zona 1 - IT: riga 1 a destra di "SONO LE" (5 lettere) | EN: riga 7 (2 lettere) | IT v1: non presente
extra_1 = "";
// Zona 2 - IT: riga 9 (3 lettere) | EN: riga 9 (5 lettere)
extra_2 = "";
// Zona 3 - IT: riga 10 dopo MEZZA (6 lettere) | EN: riga 10 dopo O'CLOCK (4 lettere)
extra_3 = "AUGURI";
// Zona 4 - riga 11 (12 lettere)
extra_4 = "BUON NATALE";
// Zona 5 - riga 12 (12 lettere)
extra_5 = "ANNO TI AMO";

/* [Parte da esportare] */
part = "anteprima"; // [anteprima, telaio, lettere, diffusore, retro, scatola, cover_telaio, cover_lettere]

/* [Hidden] */

// ---------- Striscia ----------
P       = 1000 / 60;   // passo LED (mm) - misuralo: 12 LED devono fare 200 mm
N       = 12;          // lettere per lato
strip_w = 10;          // larghezza striscia (mm) - MISURALA
strip_t = 0.8;         // spessore PCB + biadesivo nei punti senza LED

// ---------- Frontale ----------
border   = 16;         // cornice attorno alla griglia
t_front  = 1.8;        // spessore pannello lettere
t_diff   = 0.6;        // spessore diffusore
wall_t   = 1.2;        // pareti griglia (3 perimetri da 0.4)
wall_h   = 14;
edge_notch = 3.5;      // profondita' tacche per i ponticelli nelle pareti di bordo         // distanza LED - lettere (piu' alta = luce piu' uniforme)
out_wall = 2.4;        // bordo esterno
r_corner = 4;
font     = "DejaVu Sans:style=Bold";
font_size = 9;

// ---------- Retro ----------
t_back   = 3;
gap      = 0.25;       // gioco tra retro e bordo
screw_hole   = 2.8;    // foro per vite M3 autofilettante nella plastica
screw_clear  = 3.4;    // foro passante M3
montaggio    = "scrivania";  // "scrivania" (piedini inclinati) oppure "muro" (asole)
box_h        = (montaggio == "muro") ? 20 : 16;   // altezza scatola elettronica
tilt         = 6;      // inclinazione all'indietro sulla scrivania (gradi)
foot_len     = 80;     // profondita' dei piedini lungo il piano
foot_x       = 75;     // distanza dei piedini dal centro
foot_t       = 8;      // spessore dei piedini

// ---------- Derivate ----------
G   = N * P;                    // 200 mm
OUT = G + 2 * border;           // 232 mm
DEPTH = t_front + wall_h + t_back;
Z_BACK = t_front + wall_h;      // faccia LED del retro
boss_pos = OUT / 2 - 8;
ldr_x = 18;                     // posizione fotoresistenza nella cornice in basso
$fn = 40;

// Griglie: MAIUSCOLE = parole dell'ora, minuscole = riempimento, "_" = zona extra
// (identiche al firmware, file firmware/src/layout.h)
LAYOUTS = [
  ["italiano", ["SONOrLEbDUEt", "ÈsL'kUNAzTRE", "QUATTROcOTTO", "CINQUESETTEa", "NOVEDIECISEI", "UNDICIDODICI",
                "EsMENOrDIECI", "VENTICINQUEl", "UNzQUARTO___", "MEZZAf______", "____________", "____________"],
   [[0, 0, 0], [8, 9, 3], [9, 6, 6], [10, 0, 12], [11, 0, 12]]],
  ["italiano_dic2026", ["SONOrLE_____", "ÈL'UNADUETRE", "QUATTROcOTTO", "CINQUESETTEa", "NOVEDIECISEI", "UNDICIDODICI",
                "EsMENOrDIECI", "VENTICINQUEl", "UNzQUARTO___", "MEZZAf______", "____________", "____________"],
   [[0, 7, 5], [8, 9, 3], [9, 6, 6], [10, 0, 12], [11, 0, 12]]],
  ["english",  ["ITlISaTWENTY", "FIVEtQUARTER", "HALFcTENsTOm", "PASTrONEdTWO", "SEVENpTHREEk", "FOURhSIXwTEN",
                "FIVEbEIGHT__", "ELEVENfNINEg", "TWELVEn_____", "O'CLOCKu____", "____________", "____________"],
   [[6, 10, 2], [8, 7, 5], [9, 8, 4], [10, 0, 12], [11, 0, 12]]],
  ["italiano_v1", ["SONOrLEbÈtL'", "UNADUETRESEI", "QUATTROcOTTO", "CINQUESETTEa", "NOVEDIECIrtp", "UNDICIDODICI",
                "EsMENOrDIECI", "VENTICINQUEl", "UNzQUARTO___", "MEZZAf______", "____________", "____________"],
   [[0, 0, 0], [8, 9, 3], [9, 6, 6], [10, 0, 12], [11, 0, 12]]],
];
LAY = LAYOUTS[max(0, search([lingua], LAYOUTS)[0])];
EXTRA = [extra_1, extra_2, extra_3, extra_4, extra_5];
FILL = "RBTKPFZGHMVCLDSNU";

function upper(c) = let(o = ord(c))
  ((o >= 97 && o <= 122) || (o >= 224 && o <= 254 && o != 247)) ? chr(o - 32) : c;
function is_gap(c) = c == " " || c == "_" || c == "." || c == "-" || c == "·";
function filler(r, c) = FILL[(r * 7 + c * 13) % len(FILL)];
// zona extra che contiene la cella (r,c): [indice, posizione nella zona] o undef
function seg_at(r, c) = let(h = [for (i = [0 : 4]) let(s = LAY[2][i])
  if (s[2] > 0 && s[0] == r && c >= s[1] && c < s[1] + s[2]) [i, c - s[1]]]) len(h) ? h[0] : undef;
function cell(r, c) = let(b = LAY[1][r][c])
  b == "_" ? (let(z = seg_at(r, c), t = EXTRA[z[0]], k = z[1])
              (k < len(t) && !is_gap(t[k])) ? upper(t[k]) : filler(r, c))
           : upper(b);
GRID = [for (r = [0 : N - 1]) [for (c = [0 : N - 1]) cell(r, c)]];

// Controlli: testi troppo lunghi
for (i = [0 : 4]) if (len(EXTRA[i]) > LAY[2][i][2])
  echo(str("ATTENZIONE: extra_", i + 1, " ha ", len(EXTRA[i]), " lettere, ne entrano ", LAY[2][i][2], ": il resto viene tagliato"));

// centro della cella (col, riga) visto DAL DAVANTI (x verso destra, y verso l'alto)
function cx(c) = (c - (N - 1) / 2) * P;
function cy(r) = ((N - 1) / 2 - r) * P;

module rounded_square(s, r) {
  offset(r) square([s - 2 * r, s - 2 * r], center = true);
}

// ---------- 2D: lettere ----------
module letters_2d() {
  for (r = [0 : N - 1], c = [0 : N - 1])
    translate([cx(c), cy(r) - font_size * 0.36])
      text(GRID[r][c], size = font_size, font = font, halign = "center", valign = "baseline");
}

// ---------- Frontale ----------
module front_plate_with_holes() {
  difference() {
    linear_extrude(t_front) rounded_square(OUT, r_corner);
    translate([0, 0, -1]) linear_extrude(t_front + 2) letters_2d();
    // foro fotoresistenza (5 mm) nella cornice in basso
    translate([ldr_x, -(G / 2 + border / 2), -1]) cylinder(d = 5.3, h = t_front + 2);
  }
}

module grid_walls() {
  translate([0, 0, t_front])
  difference() {
    union() {
      for (i = [0 : N]) {
        translate([-G / 2 + i * P - wall_t / 2, -G / 2 - wall_t / 2, 0]) cube([wall_t, G + wall_t, wall_h]);  // verticali
        translate([-G / 2 - wall_t / 2, -G / 2 + i * P - wall_t / 2, 0]) cube([G + wall_t, wall_t, wall_h]);  // orizzontali
      }
    }
    // tacche nelle pareti verticali dove passa la striscia (lato retro)
    for (r = [0 : N - 1])
      translate([-G / 2 - 5, cy(r) - (strip_w + 0.6) / 2, wall_h - strip_t])
        cube([G + 10, strip_w + 0.6, strip_t + 1]);
    // tacche profonde nelle pareti di bordo (sinistra/destra) per i ponticelli saldati
    for (r = [0 : N - 1], sx = [-1, 1])
      translate([sx * G / 2 - 3, cy(r) - (strip_w + 2) / 2, wall_h - edge_notch])
        cube([6, strip_w + 2, edge_notch + 1]);
  }
}

module outer_wall() {
  linear_extrude(DEPTH)
    difference() {
      rounded_square(OUT, r_corner);
      rounded_square(OUT - 2 * out_wall, max(0.5, r_corner - out_wall));
    }
}

module screw_bosses() {
  for (sx = [-1, 1], sy = [-1, 1])
    translate([sx * boss_pos, sy * boss_pos, t_front])
      difference() {
        cylinder(d = 8, h = wall_h);
        cylinder(d = screw_hole, h = wall_h + 1);
      }
}

module ldr_sleeve() {
  translate([ldr_x, -(G / 2 + border / 2), t_front])
    difference() { cylinder(d = 8, h = 5); translate([0, 0, -1]) cylinder(d = 5.3, h = 7); }
}

module telaio() {
  front_plate_with_holes();
  grid_walls();
  outer_wall();
  screw_bosses();
  ldr_sleeve();
}

module lettere() {
  linear_extrude(t_front) intersection() {
    letters_2d();
    square(G, center = true);
  }
}

module diffusore() {
  s = P - wall_t - 0.1;
  translate([0, 0, t_front])
    for (r = [0 : N - 1], c = [0 : N - 1])
      translate([cx(c) - s / 2, cy(r) - s / 2, 0]) cube([s, s, t_diff]);
}

// ---------- Retro ----------
BACK = OUT - 2 * out_wall - 2 * gap;
box_w = 72; box_d = 52;                         // impronta scatola elettronica
box_c = [0, -(OUT / 2) + 6 + box_d / 2];        // centro scatola (vista dal davanti)
box_screws = [for (sx = [-1, 1], sy = [-1, 1]) [box_c[0] + sx * (box_w / 2 - 5), box_c[1] + sy * (box_d / 2 - 5)]];
key_pos = [[-60, OUT / 2 - 30], [60, OUT / 2 - 30]];

module retro() {
  translate([0, 0, Z_BACK])
  difference() {
    union() {
      linear_extrude(t_back) rounded_square(BACK, max(0.5, r_corner - out_wall));
      // colonnine per le viti della scatola
      for (p = box_screws) translate([p[0], p[1], t_back]) cylinder(d = 7, h = 8);
      // culla per ESP32-C3 SuperMini (18 x 22.5 mm)
      translate([box_c[0] - 18, box_c[1] - 4, t_back])
        difference() {
          translate([-1.6, -1.6, 0]) cube([18.6 + 3.2, 23 + 1.6, 3]);
          translate([0, 0, -1]) cube([18.6, 23 + 2, 5]);
        }
      // torrette con asola per appenderlo (alte come la scatola)
      if (montaggio == "muro")
        for (k = key_pos) translate([k[0] - 9, k[1] - 14, t_back]) cube([18, 28, box_h]);
      // piedini da scrivania
      if (montaggio == "scrivania")
        for (sx = [-1, 1]) translate([sx * foot_x, 0, -Z_BACK]) foot();
    }
    // fori viti verso il frontale
    for (sx = [-1, 1], sy = [-1, 1])
      translate([sx * boss_pos, sy * boss_pos, -1]) cylinder(d = screw_clear, h = t_back + 2);
    // fori viti scatola
    for (p = box_screws) translate([p[0], p[1], -1]) cylinder(d = screw_hole, h = t_back + 10);
    // asola passaggio cavi (striscia + fotoresistenza) dentro la scatola
    translate([-16, -(G / 2) - 7, -1]) cube([38, 6, t_back + 2]);
    // linee guida per la striscia, incise sul lato LED (0.4 mm)
    for (r = [0 : N - 1], s = [-1, 1])
      translate([-G / 2, cy(r) + s * (strip_w / 2 + 0.3) - 0.3, -0.01]) cube([G, 0.6, 0.4]);
    // frecce di direzione della serpentina (sul lato LED, nella cornice)
    for (r = [0 : N - 1]) {
      ltr = ((N - 1 - r) % 2) == 0;   // riga in basso verso destra
      translate([ltr ? -G / 2 - 6 : G / 2 + 6, cy(r), -0.01])
        linear_extrude(0.4) rotate(ltr ? 0 : 180) polygon([[-2.5, -2.5], [2.5, 0], [-2.5, 2.5]]);
    }
    // "IN" vicino all'inizio della striscia
    translate([-G / 2 - 6, cy(N - 1) - 7, -0.01]) linear_extrude(0.4)
      text("IN", size = 3.5, font = font, halign = "center", valign = "center");
    // asole a chiave per appendere al muro
    if (montaggio == "muro")
      for (k = key_pos) translate([k[0], k[1], t_back + box_h]) keyhole();
  }
}

// Piedino: pinna verticale sul retro. L'orologio appoggia sullo spigolo frontale in basso
// e sulla punta del piedino, inclinato all'indietro di `tilt` gradi.
// Coordinate dell'orologio: y verso l'alto, z dal frontale verso il retro.
function desk(t) = [-OUT / 2 + t * sin(tilt), t * cos(tilt)];   // punto sul piano d'appoggio
module foot() {
  A = [-BACK / 2, DEPTH];
  B = [-BACK / 2 + 75, DEPTH];
  pts = [A, desk(foot_len - 10), desk(foot_len), B];
  // il vincolo: la scatola non deve toccare il piano
  box_corner = [box_c[1] - box_d / 2, DEPTH + box_h];
  assert((box_corner[0] + OUT / 2) * cos(tilt) - box_corner[1] * sin(tilt) > 1,
         "La scatola tocca il piano: riduci tilt o box_h");
  rotate([90, 0, 90]) translate([0, 0, -foot_t / 2]) linear_extrude(foot_t) polygon(pts);
}

module keyhole() {
  // testa vite fino a 9 mm, gambo fino a 4.5 mm
  translate([0, -7, -box_h - 1]) cylinder(d = 9.5, h = box_h + 2);          // ingresso testa
  translate([-2.3, -7, -3]) cube([4.6, 14, 4]);                               // asola gambo
  translate([-5, -7, -box_h + 2]) cube([10, 14, box_h - 5]);                  // camera testa
}

// ---------- Scatola elettronica ----------
// Stesse 4 viti del retro gia' stampato (box_screws), ma coperchio piu' largo e profondo.
cov_w    = 136;            // larghezza esterna (arriva a ~3 mm dai piedini)
cov_d    = box_d;          // 52 mm, come prima
cov_h    = 26;             // profondita' (era 16)
usb_slot = [9.6, 3.8];     // apertura per presa USB-C
usb_holes = 15.7;          // interasse fori flangia RUNCCI-YUN misurato (17.7 esterno - fori d 2); fori d 2.2
usb_pos  = [-48, 0];       // centro presa sul coperchio (coordinate scatola)
col_gap  = 0.5;            // gioco attorno alle colonnine del retro
head_z   = 11;             // fondo della sede testa: viti M3x12
module scatola() {
  wall = 2;
  assert(cov_w / 2 < foot_x - foot_t / 2 - 1, "La scatola tocca i piedini");
  assert(5.97 - (DEPTH + cov_h) * sin(tilt) > 1, "La scatola tocca il piano: riduci cov_h");
  difference() {
    union() {
      difference() {
        translate([-cov_w / 2, -cov_d / 2, 0]) linear_extrude(cov_h) offset(4) offset(-4) square([cov_w, cov_d]);
        translate([-cov_w / 2 + wall, -cov_d / 2 + wall, -1]) cube([cov_w - 2 * wall, cov_d - 2 * wall, cov_h - wall + 1]);
      }
      // tubi per le viti: appoggiano sulle colonnine del retro (alte 8 mm)
      for (p = box_screws) translate([p[0] - box_c[0], p[1] - box_c[1], 8]) cylinder(d = 10, h = cov_h - 8);
    }
    // incavi per le colonnine del retro
    for (p = box_screws) translate([p[0] - box_c[0], p[1] - box_c[1], -1]) cylinder(d = 7 + 2 * col_gap, h = 8 + 1);
    for (p = box_screws) translate([p[0] - box_c[0], p[1] - box_c[1], 7]) {
      cylinder(d = screw_clear, h = cov_h);
      translate([0, 0, head_z - 7]) cylinder(d = 6.5, h = cov_h);   // sede testa profonda (M3x12)
    }
    // presa USB-C sul coperchio (faccia coi forellini), lontana da piedini, viti e buzzer
    translate([usb_pos[0] - usb_slot[0] / 2, usb_pos[1] - usb_slot[1] / 2, cov_h - wall - 1]) cube([usb_slot[0], usb_slot[1], wall + 2]);
    for (s = [-1, 1]) translate([usb_pos[0] + s * usb_holes / 2, usb_pos[1], cov_h - wall - 1]) cylinder(d = 2.2, h = wall + 2);
    // fori per il suono del buzzer
    for (i = [-2 : 2], j = [-1 : 1]) translate([i * 4 + 18, j * 4, cov_h - 3]) cylinder(d = 2, h = 5);
  }
}


// ---------- Copertura del frontale (rifacimento del primo strato) ----------
// Lastrina sottile + bordino che calza sui fianchi del frontale gia' stampato.
cover_t    = 0.2;   // spessore lastrina (0.2 = 1 strato, 0.4 = 2 strati)
cover_wall = 0.8;   // spessore bordino (2 linee con ugello 0.4: 0.4 lo slicer lo scarta)
cover_lip  = 16;    // quanto scende il bordino sui fianchi del frontale (telaio alto 18.8)
cover_gap  = 0.2;   // gioco tra bordino e frontale, per lato
module cover_telaio() {
  R = OUT / 2 + cover_gap + cover_wall;
  difference() {
    union() {
      linear_extrude(cover_t) rounded_square(2 * R, r_corner + cover_gap + cover_wall);
      linear_extrude(cover_t + cover_lip) difference() {
        rounded_square(2 * R, r_corner + cover_gap + cover_wall);
        rounded_square(OUT + 2 * cover_gap, r_corner + cover_gap);
      }
    }
    translate([0, 0, -1]) linear_extrude(cover_t + 2) letters_2d();
    translate([ldr_x, -(G / 2 + border / 2), -1]) cylinder(d = 5.3, h = cover_t + 2);
  }
}
module cover_lettere() {
  linear_extrude(cover_t) letters_2d();   // intera, accento della È compreso
}

// ---------- Uscita ----------
// Tutto e' modellato "visto dal davanti"; lo specchio in X rende corrette le parti
// guardandole dal lato giusto (frontale stampato a faccia in giu').
module out(z0 = 0) { mirror([1, 0, 0]) translate([0, 0, -z0]) children(); }

if (part == "telaio")         out() telaio();
else if (part == "lettere")   out() lettere();
else if (part == "diffusore") out() diffusore();
else if (part == "cover_telaio")  out() cover_telaio();
else if (part == "cover_lettere") out() cover_lettere();
else if (part == "retro")     out(Z_BACK) retro();
else if (part == "scatola")   mirror([1, 0, 0]) translate([0, 0, cov_h]) rotate([180, 0, 0]) scatola();
else {
  out() {
    color("#222") telaio();
    color("#eef") lettere();
    color("white") diffusore();
    color("#333") retro();
    color("#444") translate([box_c[0], box_c[1], DEPTH]) scatola();
  }
}
