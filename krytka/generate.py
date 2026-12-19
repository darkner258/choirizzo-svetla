"""Krytka displeje a tlačítek na zadní straně PARu: rámeček ve tvaru U + posuvné víčko.

Rámeček se nalepí kolem displeje (spodní plocha na světle), víčko se zasune shora
v rybinových drážkách (45°, tiskne se bez podpor) a dosedne na spodní doraz.
Oba díly se tisknou naplocho, z = 0 je podložka:
  ramecek.stl  - lepicí plocha dole
  vicko.stl    - vnější strana nahoře, nahoře úchyt na vysunutí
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
FIT = 0.3          # vůle víčka v drážce do strany (víčko jde ztuha -> zvětšit)
FIT_Z = 0.2        # vůle na tloušťku
TAB_H = 4.0        # o kolik víčko přečnívá nahoře (úchyt)
GRIP = 1.6         # výška žebra na úchytu

WIN_W = AREA_W + 2 * CLEAR
WIN_H = AREA_H + 2 * CLEAR
RAIL = GROOVE + WALL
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
    cav = trapezoid_y(-GROOVE, WIN_W + GROOVE, LID, GAP, TOP + 0.001, -GROOVE, WIN_H + 1)
    body = body - cav                                                            # drážka pro víčko
    body = body - box(-GROOVE + LID, -GROOVE, GAP, WIN_W + GROOVE - LID, WIN_H + 1, TOP + 1)
    return body.translate([RAIL, RAIL, 0])


def vicko():
    x0, x1 = -GROOVE + FIT, WIN_W + GROOVE - FIT
    t = LID - FIT_Z
    y0 = -GROOVE + FIT
    y1 = WIN_H + TAB_H
    plate = trapezoid_y(x0, x1, t, 0, t, y0, y1)            # 45° hrany: inset = tloušťka
    grip = box(x0 + LID + 4, y1 - 3, t - 0.01, x1 - LID - 4, y1 - 1, t + GRIP)
    return (plate + grip).translate([-x0, -y0, 0])


def test_ramecek():
    """Spodní doraz + kousek lišt: ověří vůli a tuhost zasouvání."""
    return ramecek() ^ box(-1, -1, -1, OUT_W + 1, RAIL + 14, TOP + 1)


def test_vicko():
    v = vicko()
    return v ^ box(-1, -1, -1, OUT_W + 1, 20, TOP + 5)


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
