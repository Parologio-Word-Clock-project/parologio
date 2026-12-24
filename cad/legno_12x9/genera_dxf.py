# Genera i DXF per fresare il frontale in legno 12x9 (mm, scala 1:1).
# Vista DAL RETRO: le lettere sono gia' specchiate, il pezzo si lavora a faccia in giu'.
# Uso: python3 genera_dxf.py   (richiede: ezdxf shapely fonttools)
import os, ezdxf
from fontTools.ttLib import TTFont
from fontTools.pens.recordingPen import DecomposingRecordingPen
from shapely.geometry import Polygon, box
from shapely.ops import unary_union

FONT = "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf"
PASSO = 1000 / 60          # striscia 60 LED/m
ALTEZZA = 8.59932              # maiuscole alte come nel frontale stampato (altezza_lettere = 9)
BORDO = 17.0               # cornice attorno alla zona lettere
TASCA_GIOCO = 3.0          # la tasca sul retro supera la zona lettere di tanto
RIGHE = ["SONO LE È L'", "UNADUETRESEI", "QUATTROSETTE", "CINQUEUNDICI", "DIECI DODICI",
         "OTTO NOVE  E", "MENO DIECIUN", "QUARTO MEZZA", "VENTICINQUE "]
QUI = os.path.dirname(os.path.abspath(__file__))
tt = TTFont(FONT); gs = tt.getGlyphSet(); cmap = tt.getBestCmap()
SC = ALTEZZA / tt["OS/2"].sCapHeight

def anelli(ch):
    pen = DecomposingRecordingPen(gs); gs[cmap[ord(ch)]].draw(pen); out = []; cur = []
    for op, a in pen.value:
        if op == "moveTo": cur = [a[0]]
        elif op == "lineTo": cur.append(a[0])
        elif op == "qCurveTo":
            pts = list(a)
            for i in range(len(pts) - 1):
                c = pts[i]; e = pts[-1] if i == len(pts) - 2 else ((c[0]+pts[i+1][0])/2, (c[1]+pts[i+1][1])/2)
                p = cur[-1]
                for k in range(1, 9):
                    t = k / 8; cur.append(tuple((1-t)**2*p[j] + 2*t*(1-t)*c[j] + t*t*e[j] for j in (0, 1)))
        elif op == "closePath": out.append(cur)
    return out

def lettera(ch, cx, cy):
    """Contorni centrati in (cx, cy) e specchiati in orizzontale."""
    r = anelli(ch); xs = [p[0] for a in r for p in a]; mx = (min(xs) + max(xs)) / 2
    return [[(cx - (x - mx) * SC, cy + y * SC - ALTEZZA / 2) for x, y in a] for a in r]

def area(rs):
    g = Polygon()
    for a in rs: g = g.symmetric_difference(Polygon(a).buffer(0))
    return g

def nuovo(strati):
    d = ezdxf.new("R2010"); d.units = ezdxf.units.MM
    for n, c in strati: d.layers.add(n, color=c)
    return d, d.modelspace()

def poli(m, pts, layer): m.add_lwpolyline(pts, close=True, dxfattribs={"layer": layer})
def rett(m, x0, y0, x1, y1, layer): poli(m, [(x0,y0),(x1,y0),(x1,y1),(x0,y1)], layer)

def frontale():
    d, m = nuovo([("CONTORNO", 7), ("TASCA", 3), ("LETTERE", 1), ("CENTRI_LED", 5)])
    w, h = 12 * PASSO, 9 * PASSO; W, H = w + 2 * BORDO, h + 2 * BORDO; tutte = []
    rett(m, 0, 0, W, H, "CONTORNO")
    g = TASCA_GIOCO; rett(m, BORDO - g, BORDO - g, BORDO + w + g, BORDO + h + g, "TASCA")
    for r, riga in enumerate(RIGHE):
        assert len(riga) == 12
        for c, ch in enumerate(riga):
            x, y = W - BORDO - (c + .5) * PASSO, H - BORDO - (r + .5) * PASSO
            m.add_circle((x, y), .5, dxfattribs={"layer": "CENTRI_LED"})
            if ch == " ": continue
            rs = lettera(ch, x, y); tutte.append(area(rs))
            for a in rs: poli(m, a, "LETTERE")
    d.saveas(f"{QUI}/frontale_12x9_retro.dxf")
    return W, H, tutte

def prova():
    veli = ["0.6", "0.8", "1.0", "1.5"]
    d, m = nuovo([("CONTORNO", 7), ("TASCA", 3)] + [(f"LETTERE_VELO_{v}", i + 1) for i, v in enumerate(veli)])
    W, H = 2 * BORDO + 8 * PASSO, 2 * BORDO + PASSO
    rett(m, 0, 0, W, H, "CONTORNO"); rett(m, BORDO-3, BORDO-3, W-BORDO+3, H-BORDO+3, "TASCA")
    for i, v in enumerate(veli):
        for k, ch in enumerate("RE"):
            for a in lettera(ch, W - BORDO - (2*i + k + .5) * PASSO, H / 2): poli(m, a, f"LETTERE_VELO_{v}")
    d.saveas(f"{QUI}/prova_velo.dxf"); return W, H

if __name__ == "__main__":
    W, H, tutte = frontale(); print("frontale %.1f x %.1f mm" % (W, H)); print("prova %.1f x %.1f mm" % prova())
    u = unary_union(tutte); print("distanza minima tra lettere %.2f" % min(a.distance(b) for i, a in enumerate(tutte) for b in tutte[:i]))
    for f in (0.8, 1.0, 1.5):
        ap = u.buffer(-f/2).buffer(f/2); print(f"fresa {f}: area raggiunta {ap.area/u.area:.1%}, pezzi {len(getattr(ap,'geoms',[ap]))}/{len(getattr(u,'geoms',[u]))}")
