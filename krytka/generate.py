"""Krytka displeje a tlačítek na zadní straně PARu: rámeček ve tvaru U + posuvné víčko.

Rámeček se nalepí kolem displeje (spodní plocha na světle), víčko se zasune shora
v rybinových drážkách (45°, tiskne se bez podpor) a dosedne na spodní doraz.
Aretace: na dolním konci víčka je pružný jazýček s výstupkem, který zacvakne
do důlku ve spodní liště. Drží i vzhůru nohama, vytáhne se silnějším tahem za úchyt.
Oba díly se tisknou naplocho, z = 0 je podložka:
  ramecek.stl  - lepicí plocha dole
  vicko.stl    - vnější strana dole (výstupek jazýčku míří nahoru)
Souřadnice: x doprava, y nahoru (směr zasouvání víčka je -y), z od světla.
"""
import sys
import numpy as np
import trimesh
from manifold3d import CrossSection, Manifold

# ---------------- parametry (mm) ----------------
AREA_W = 50.0      # šířka zakrývané plochy (displej + tlačítka)
AREA_H = 40.0      # výška zakrývané plochy
CLEAR = 1.0        # vůle okna kolem plochy z každé strany
GAP = 3.0          # výška víčka nad panelem (místo pro vystouplá tlačítka)
LID = 2.0          # tloušťka víčka = výška rybiny
GROOVE = 3.0       # jak daleko víčko zajede pod lištu (dole), nahoře o LID méně (45°)
WALL = 5.0         # vnější stěna lišty (lepicí plocha = GROOVE + WALL)
FIT = 0.15          # vůle víčka v drážce do strany (víčko jde ztuha -> zvětšit)
FIT_Z = 0.1        # vůle na tloušťku
TAB_H = 6.0        # o kolik víčko přečnívá nahoře (úchyt)
GROOVE_B = 6.5     # jak hluboko víčko zajede do spodní lišty (místo pro aretaci)

# aretace
TONGUE_W = 7.0     # šířka pružného jazýčku
TONGUE_L = 12.0    # délka jazýčku (delší = měkčí)
SLIT = 0.5         # šířka zářezů kolem jazýčku
BUMP_R = 1.2       # poloměr výstupku
BUMP_H = 0.7       # o kolik výstupek vyčnívá (víc = drží pevněji)
BUMP_Y = 3.0       # vzdálenost výstupku od dolního konce víčka

WIN_W = AREA_W + 2 * CLEAR
WIN_H = AREA_H + 2 * CLEAR
RAIL = GROOVE + WALL
assert GROOVE_B + 1.5 <= RAIL, "spodní lišta je na aretaci moc úzká"
OUT_W = WIN_W + 2 * RAIL
OUT_H = WIN_H + RAIL                       # dole lišta, nahoře otevřeno
TOP = GAP + LID


def box(x0, y0, z0, x1, y1, z1):
    return Manifold.cube([x1 - x0, y1 - y0, z1 - z0]).translate([x0, y0, z0])


def trapezoid_y(xb0, xb1, inset, z0, z1, y0, y1):
    """Hranol podél y s průřezem lichoběžníku: dole x od xb0 do xb1, nahoře o 'inset' užší z obou stran."""
    cs = CrossSection([[(xb0, z0), (xb1, z0), (xb1 - inset, z1), (xb0 + inset, z1)]])
    m = cs.extrude(y1 - y0)                 # (x, z) v rovině, výška = y
    m = m.rotate([90, 0, 0])                # extruze z -> -y
    return m.translate([0, y1, 0])


def ramecek():
    # počátek: levý dolní roh okna je (0, 0)
    body = box(-RAIL, -RAIL, 0, WIN_W + RAIL, WIN_H, TOP)
    body = body - box(0, 0, -1, WIN_W, WIN_H + 1, TOP + 1)                        # okno
    cav = trapezoid_y(-GROOVE, WIN_W + GROOVE, LID, GAP, TOP + 0.001, -GROOVE_B, WIN_H + 1)
    body = body - cav                                                            # drážka pro víčko
    body = body - box(-GROOVE + LID, -GROOVE_B, GAP, WIN_W + GROOVE - LID, WIN_H + 1, TOP + 1)
    # důlek pro výstupek jazýčku (víčko zasunuté nadoraz)
    yb = -GROOVE_B + BUMP_Y                     # víčko zasunuté až na doraz
    body = body - Manifold.sphere(BUMP_R + 0.15, 48).translate([WIN_W / 2, yb, GAP + BUMP_R - BUMP_H - 0.1])
    return body.translate([RAIL, RAIL, 0])


def vicko_sestava():
    """Víčko v poloze na světle: z = 0 je strana k panelu."""
    x0, x1 = -GROOVE + FIT, WIN_W + GROOVE - FIT
    t = LID - FIT_Z
    y0 = -GROOVE_B + FIT
    y1 = WIN_H + TAB_H
    plate = trapezoid_y(x0, x1, t, 0, t, y0, y1)            # 45° hrany: inset = tloušťka
    xc = WIN_W / 2
    for sx in (-1, 1):                                        # dva zářezy -> jazýček
        xs = xc + sx * (TONGUE_W / 2 + SLIT / 2)
        plate = plate - box(xs - SLIT / 2, y0 - 1, -1, xs + SLIT / 2, y0 + TONGUE_L, t + 1)
    bump = Manifold.sphere(BUMP_R, 48).translate([xc, y0 + BUMP_Y, BUMP_R - BUMP_H])
    bump = bump ^ box(xc - 2, y0, -BUMP_H, xc + 2, y0 + 2 * BUMP_Y, 0.01)
    return plate + bump


def vicko():
    """Na tisk: vnější strana na podložce, výstupek nahoře; 45° hrany jsou převis do 45°."""
    m = vicko_sestava().rotate([0, 180, 0])
    b = m.bounding_box()
    return m.translate([-b[0], -b[1], -b[2]])


def test_ramecek():
    """Spodní doraz s důlkem + kousek lišt: ověří vůli a aretaci."""
    return ramecek() ^ box(-1, -1, -1, OUT_W + 1, RAIL + 18, TOP + 1)


def test_vicko():
    """Dolní konec víčka s jazýčkem."""
    v = vicko()
    return v ^ box(-1, -1, -1, OUT_W + 1, TONGUE_L + 10, TOP + 5)


def to_mesh(m):
    mm = m.to_mesh()
    return trimesh.Trimesh(mm.vert_properties[:, :3], mm.tri_verts, process=True)


if __name__ == "__main__":
    for n, f in [("ramecek", ramecek), ("vicko", vicko), ("test_ramecek", test_ramecek), ("test_vicko", test_vicko)]:
        m = f()
        assert len(m.decompose()) == 1, n
        t = to_mesh(m)
        t.export(f"{n}.stl")
        e = t.bounds[1] - t.bounds[0]
        print(f"{n}: {t.volume/1000:.2f} cm3 ~{t.volume/1000*1.27:.1f} g, {e[0]:.1f} x {e[1]:.1f} x {e[2]:.1f} mm")
