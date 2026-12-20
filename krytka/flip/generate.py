"""Překlápěcí krytka displeje na zadní straně PARu: rámeček + víčko na pantu.

Rámeček ve tvaru U se nalepí kolem displeje. Víčko leží na rámečku a otáčí se na pantu
nahoře: oko víčka má na obou koncích tištěný čep, který zapadne do díry v oku rámečku.
Při nasazování se boky rámečku roztáhnou (rámeček ještě není nalepený).
Zavřeno: na spodní liště rámečku stojí pružná stěnka (nosník upnutý na obou koncích)
se zobáčkem, který přesahuje přes hranu víčka. Při zavírání se stěnka prohne ven a zacvakne,
při otevírání stačí zatáhnout za úchyt vedle ní. Víčko nemá žádné zářezy.
Otevřeno: na oku víčka je hrana, která se kolem OPEN_DEG opře o zarážku rámečku;
víčko je pak za svislou polohou a drží nahoře samo.
Oba díly se tisknou naplocho bez podpor, z = 0 je podložka:
  ramecek.stl - lepicí plocha dole
  vicko.stl   - vnější strana dole
Souřadnice sestavy: x doprava, y nahoru (pant nahoře), z od světla.
"""
import numpy as np
import trimesh
from manifold3d import CrossSection, Manifold

# ---------------- parametry (mm) ----------------
AREA_W = 50.0      # šířka zakrývané plochy
AREA_H = 40.0      # výška zakrývané plochy
CLEAR = 1.0        # vůle okna kolem plochy
GAP = 3.0          # výška rámečku = místo pro vystouplá tlačítka
LID = 2.4          # tloušťka víčka
RAIL = 8.0         # šířka bočních a spodní lišty (lepicí plocha)
RAIL_T = 3.0       # rozestup osy pantu od okna (bez lišty, místo pro víčko a oko)
TAB = 3.0          # o kolik víčko přečnívá dole (za to se otevírá)

# pant
PIN_R = 1.2        # čep na víčku: čtverec natočený o 45°, PIN_R = od středu do rohu
PIN_LEN = 4.0      # jak hluboko čep zajede do oka rámečku
HOLE_R = 1.35      # poloměr díry v oku rámečku (rohy čepu mají vůli 0.15)
STOP_LEN = 6.0     # délka zarážek u ok rámečku
KR = 2.5           # poloměr oka pantu
KN = 10.0          # délka krajních ok rámečku
AX = 0.4           # axiální vůle mezi očky
HG = 2.8           # osa pantu za horní lištou (vůle oka víčka od lišty 0.3)
CORNER = 1.2       # hrana na oku víčka (zarážka v otevřené poloze, zároveň opora při tisku)
STOP_Z = 0.9       # výška zarážky rámečku (vyšší = víčko se zastaví dřív)

# západka
CLIP_L = 16.0      # pružná délka stěnky (delší = měkčí)
CLIP_T = 0.8       # tloušťka stěnky (tlustší = tužší)
LIP = 1.0          # o kolik zobáček přesahuje přes víčko (víc = drží pevněji)
CLIP_SLIT = 0.5    # mezera za stěnkou
CLIP_FLOOR = 0.6   # stěnka začíná nad panelem (nepřilepí se)
NOTCH = 4.0        # tuhá část stěnky na každém konci (víčko je tam zkrácené)

WIN_W = AREA_W + 2 * CLEAR
WIN_H = AREA_H + 2 * CLEAR
TOP = GAP + LID
Y_R = WIN_H + RAIL_T            # konec bočních lišt, začátek ok
Y_H = Y_R + HG                  # osa pantu
Z_H = TOP - KR                  # oko je tečné k vnější ploše víčka
X0, X1 = -RAIL, WIN_W + RAIL    # vnější šířka
LK0, LK1 = X0 + KN + AX, X1 - KN - AX   # oko víčka
XC = WIN_W / 2
Y_CO = -RAIL + CLIP_T              # vnitřní líc stěnky
Y_LE = Y_CO + 0.1                  # hrana víčka pod zobáčkem
SEG = 64
assert Z_H - KR > 0.2, "oko víčka by drhlo o panel"
strain = 6 * CLIP_T * LIP / CLIP_L ** 2
if __name__ == "__main__":
    L = Y_R + RAIL
    print(f"roztažení boků o {AX + PIN_LEN:.1f} mm: přetvoření {3*RAIL*(AX+PIN_LEN)/(2*L*L)*100:.2f} %")
    print(f"pružná stěnka: přetvoření {strain*100:.2f} %, síla ~{192*2000*(TOP*CLIP_T**3/12)*LIP/CLIP_L**3:.0f} N")


def box(x0, y0, z0, x1, y1, z1):
    return Manifold.cube([x1 - x0, y1 - y0, z1 - z0]).translate([x0, y0, z0])


def along_x(cs, x0, x1):
    """Profil v rovině (y, z) vytáhnout podél x."""
    m = cs.extrude(x1 - x0)                  # (y, z, x)
    m = m.rotate([90, 0, 90])                # -> (x, y, z)
    b = m.bounding_box()
    return m.translate([x0 - b[0], 0, 0])


def circle(cy, cz, r):
    return CrossSection.circle(r, SEG).translate([cy, cz])


def teardrop(cy, cz, d, up=True):
    r = d / 2
    s = 1 if up else -1
    tip = CrossSection([[(-r * 0.7071, s * r * 0.7071), (0, s * r * 1.4142), (r * 0.7071, s * r * 0.7071)]])
    return (CrossSection.circle(r, SEG) + tip).translate([cy, cz])


def ramecek():
    body = box(X0, -RAIL, 0, X1, Y_R, GAP) - box(0, 0, -1, WIN_W, Y_R + 1, GAP + 1)   # U
    # krajní očka: kruh + plná pata k podložce, díra pro čep víčka
    ok = circle(Y_H, Z_H, KR) + CrossSection.square([Y_H + KR - Y_R, Z_H]).translate([Y_R - 0.01, 0])
    hole = teardrop(Y_H, Z_H, 2 * HOLE_R, up=True) ^ CrossSection.square([10, Z_H + HOLE_R * 1.15]).translate([Y_H - 5, 0])
    ok = ok - hole                                     # kapka se seříznutou špičkou (krátký most)
    for a, b in ((X0, X0 + KN), (X1 - KN, X1)):
        body = body + along_x(ok, a, b)
    # zarážky pro otevřenou polohu (pod okem víčka, za osou) – jen u ok, boky zůstanou volné
    body = body + box(X0 + KN - 0.01, Y_H + 1.6, 0, X0 + KN + STOP_LEN, Y_H + KR + 1.5, STOP_Z)
    body = body + box(X1 - KN - STOP_LEN, Y_H + 1.6, 0, X1 - KN + 0.01, Y_H + KR + 1.5, STOP_Z)
    # západka: stěnka po celé délce zářezu + tuhé konce, zobáček se 45° plochami
    a, b = XC - CLIP_L / 2 - NOTCH, XC + CLIP_L / 2 + NOTCH
    zl = TOP + 0.05                                   # spodek zobáčku
    wall = box(a, -RAIL, 0, b, Y_CO, zl + LIP + 0.6)
    lip = CrossSection([[(Y_CO - 0.01, zl), (Y_CO + LIP, zl + LIP), (Y_CO + LIP, zl + LIP + 0.2), (Y_CO - 0.01, zl + 2 * LIP + 0.6)]])
    body = body + wall + along_x(lip, XC - CLIP_L / 2 + 1, XC + CLIP_L / 2 - 1)   # zobáček jen na pružné části
    body = body - box(XC - CLIP_L / 2, Y_CO, -1, XC + CLIP_L / 2, Y_CO + CLIP_SLIT, GAP + 0.1)   # mezera za stěnkou (jen v liště)
    body = body - box(XC - CLIP_L / 2, -RAIL - 1, -1, XC + CLIP_L / 2, Y_CO + 0.01, CLIP_FLOOR)  # stěnka nad panelem
    return body


def vicko_sestava():
    """Víčko zavřené, v souřadnicích sestavy."""
    plate = box(X0, -RAIL - TAB, GAP, X1, Y_R - 0.3, TOP)
    # oko: kruh, spojka k desce, hrana CORNER na vnější straně
    ok = CrossSection.hull(circle(Y_H, Z_H, KR) + CrossSection.square([KR + CORNER, 0.01]).translate([Y_H - KR, TOP - 0.01]))
    ok = ok + CrossSection.square([Y_H - (Y_R - 0.5), LID]).translate([Y_R - 0.5, GAP])
    plate = plate + along_x(ok, LK0, LK1)
    # čepy: čtverec natočený o 45° (všechny stěny 45° -> tisk bez podpor, v kulaté díře se vystředí)
    r = PIN_R
    pin = CrossSection([[(r, 0), (0, r), (-r, 0), (0, -r)]]).translate([Y_H, Z_H])
    plate = plate + along_x(pin, LK0 - AX - PIN_LEN, LK0 + 0.01) + along_x(pin, LK1 - 0.01, LK1 + AX + PIN_LEN)
    # výřez pro západku: víčko tam končí za stěnkou
    a, b = XC - CLIP_L / 2 - NOTCH - 0.3, XC + CLIP_L / 2 + NOTCH + 0.3
    plate = plate - box(a, -RAIL - TAB - 1, GAP - 1, b, Y_LE, TOP + 1)
    ch = CrossSection([[(Y_LE - 0.01, GAP - 0.01), (Y_LE + 0.6, GAP - 0.01), (Y_LE - 0.01, GAP + 0.6)]])   # spodní hrana: náběh při zavírání
    plate = plate - along_x(ch, a, b)
    return plate


def otoc(m, deg):
    """Otevřít víčko o deg stupňů kolem osy pantu."""
    return m.translate([0, -Y_H, -Z_H]).rotate([-deg, 0, 0]).translate([0, Y_H, Z_H])


def vicko():
    m = vicko_sestava().rotate([0, 180, 0])
    b = m.bounding_box()
    return m.translate([-b[0], -b[1], -b[2]])


def _flat(m, flip=False):
    if flip:
        m = m.rotate([0, 180, 0])
    b = m.bounding_box()
    return m.translate([-b[0], -b[1], -b[2]])


CA, CB = XC - CLIP_L / 2 - NOTCH - 5, XC + CLIP_L / 2 + NOTCH + 5   # rozsah testu západky


def test_pant_vicko():
    return _flat(vicko_sestava() ^ box(X0 - 5, Y_R - 6, -1, X1 + 5, Y_H + 10, 10), flip=True)


def test_zapadka_vicko():
    return _flat(vicko_sestava() ^ box(CA, -RAIL - TAB - 1, -1, CB, -2, 10), flip=True)


TESTY = [("test_pant_vicko", test_pant_vicko), ("test_zapadka_vicko", test_zapadka_vicko)]


def to_mesh(m):
    mg = m.to_mesh()
    return trimesh.Trimesh(vertices=np.asarray(mg.vert_properties)[:, :3], faces=np.asarray(mg.tri_verts), process=True)


if __name__ == "__main__":
    for n, f in [("ramecek", ramecek), ("vicko", vicko)] + TESTY:
        m = f()
        assert len(m.decompose()) == 1, n
        t = to_mesh(m)
        t.export(f"{n}.stl")
        e = t.bounds[1] - t.bounds[0]
        print(f"{n}: {t.volume/1000:.2f} cm3 ~{t.volume/1000*1.27:.1f} g, {e[0]:.1f} x {e[1]:.1f} x {e[2]:.1f} mm")
