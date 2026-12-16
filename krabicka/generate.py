"""Krabička DMX ovladače: ESP32-S3-Zero + modul MAX485 (GME 775-680) + Neutrik NC3FD-LX.

Dva díly, oba už otočené pro tisk (z = 0 je podložka):
  vanicka.stl  - vana se stěnami, XLR v přední stěně, panelová USB-C zásuvka v zadní, kapsy pro desky
  vicko.stl    - ploché víko s větráním, 4 šrouby M3 do sloupků ve vaně
Spustit:  python3 generate.py   (vytvoří STL, sketch.png, render.png)
"""
import math
import numpy as np
import trimesh
from manifold3d import CrossSection, Manifold

# ---------------- parametry (mm) ----------------
IN_L = 70.0        # vnitřní délka (od XLR stěny k USB stěně)
IN_W = 50.0        # vnitřní šířka
IN_H = 34.0        # vnitřní výška vany (od dna po horní hranu stěn)
WALL = 2.0         # tloušťka stěn
FLOOR = 2.0        # tloušťka dna
LID = 2.0          # tloušťka víka
R_OUT = 3.0        # zaoblení svislých hran zvenku

# Neutrik NC3FD-LX (D-size)
XLR_HOLE = 24.0    # průměr otvoru
XLR_ROOF = 13.5    # strop kapky nad středem (otvor tiskne bez podpor, schová ho příruba)
XLR_SCREW_DX = 19.0  # rozteč šroubů vodorovně
XLR_SCREW_DZ = 24.0  # rozteč šroubů svisle
XLR_SCREW_D = 3.2  # otvor pro šroub M3
XLR_Z = FLOOR + IN_H / 2 + 0.0  # střed XLR nad podložkou

# ESP32-S3-Zero (23,5 x 18) leží na dně, napájí ho panelová zásuvka přes pin 5V
ESP_L, ESP_W = 23.5, 18.0
ESP_GAP = 0.4      # vůle kapsy
ESP_BACK = 3.0     # mezera mezi kapsou ESP a zadní stěnou (vlastní USB-C ESP zůstane přístupné po sundání víka)

# Panelová USB-C zásuvka TG-USBC-P1 (GME 832-564), závit + matice, krytka
USB_PANEL_D = 12.2     # průměr díry pro závit (změř posuvkou, otestuj na testu 2)
USB_PANEL_ROOF = 6.8   # strop kapky nad středem (schová ho příruba zásuvky)
USB_PANEL_Z = 2.0 + 34.0 / 2 + 3.0   # střed zásuvky nad podložkou, nad ESP

# Modul MAX485 (GME 775-680), 46 x 12
RS_L, RS_W = 46.0, 12.0
RS_GAP = 0.5
RS_X = 27.0        # vzdálenost kapsy od vnitřní strany XLR stěny

RIB_H = 3.0        # výška okrajů kapes
RIB_T = 1.2        # tloušťka okrajů kapes

POST_D = 7.0       # sloupky pro šrouby víka
POST_HOLE = 2.5    # díra pro samořezný M3
POST_HOLE_DEPTH = 12.0
LID_HOLE = 3.4     # díra ve víku pro M3

VENT_W, VENT_L, VENT_N = 2.0, 30.0, 6   # větrací štěrbiny ve víku nad ESP
VENT_PITCH = 4.0

OUT_L, OUT_W = IN_L + 2 * WALL, IN_W + 2 * WALL
BOX_H = FLOOR + IN_H

SEG = 64


def rrect(l, w, r):
    return CrossSection.square([l - 2 * r, w - 2 * r]).translate([r, r]).offset(r, quality=SEG).simplify(0.01)


def box(x0, y0, z0, x1, y1, z1):
    return Manifold.cube([x1 - x0, y1 - y0, z1 - z0]).translate([x0, y0, z0])


def cyl_z(x, y, z0, h, d):
    return Manifold.cylinder(h, d / 2, d / 2, SEG).translate([x, y, z0])


def cyl_x(x0, length, y, z, d):
    """Válec s osou X (díra ve stěně kolmé na X)."""
    return Manifold.cylinder(length, d / 2, d / 2, SEG).rotate([0, 90, 0]).translate([x0, y, z])


def teardrop_x(x0, length, y, z, d, roof):
    """Kapka v rovině YZ: kruh + 45° střecha uříznutá ve výšce roof nad středem."""
    r = d / 2
    tip = r * math.sqrt(2)
    circle = CrossSection.circle(r, SEG)
    tri = CrossSection([[(-r / math.sqrt(2), r / math.sqrt(2)), (r / math.sqrt(2), r / math.sqrt(2)), (0, tip)]])
    shape = (circle + tri) ^ CrossSection.square([4 * r, r + roof]).translate([-2 * r, -r])
    # rovina (u, v) = (y, z) -> extruze podél X
    m = shape.extrude(length)                      # u=x', v=y', extrude z'
    m = m.rotate([90, 0, 90])                       # (u,v,w) -> (w,u,v): x=w, y=u, z=v
    return m.translate([x0, y, z])


def post_xy():
    c = POST_D / 2
    return [(WALL + c - 0.5, WALL + c - 0.5), (WALL + IN_L - c + 0.5, WALL + c - 0.5),
            (WALL + c - 0.5, WALL + IN_W - c + 0.5), (WALL + IN_L - c + 0.5, WALL + IN_W - c + 0.5)]


def esp_origin():
    x1 = WALL + IN_L - ESP_BACK
    x0 = x1 - ESP_L - ESP_GAP
    y0 = WALL + IN_W / 2 - (ESP_W + ESP_GAP) / 2
    return x0, y0


def rs_origin():
    x0 = WALL + RS_X
    y0 = WALL + IN_W / 2 - (RS_L + RS_GAP) / 2
    return x0, y0


def vanicka():
    outer = rrect(OUT_L, OUT_W, R_OUT).extrude(BOX_H)
    inner = rrect(IN_L, IN_W, max(R_OUT - WALL, 0.5)).translate([WALL, WALL]).extrude(BOX_H).translate([0, 0, FLOOR])
    body = outer - inner

    # sloupky v rozích
    for x, y in post_xy():
        body = body + cyl_z(x, y, FLOOR - 0.01, IN_H + 0.01, POST_D)
        body = body - cyl_z(x, y, BOX_H - POST_HOLE_DEPTH, POST_HOLE_DEPTH + 1, POST_HOLE)

    # kapsa ESP: okraje, strana k zadní stěně otevřená (kabel do USB-C ESP při nouzovém flashování)
    ex, ey = esp_origin()
    pl, pw = ESP_L + ESP_GAP, ESP_W + ESP_GAP
    rib = box(ex - RIB_T, ey - RIB_T, FLOOR - 0.01, ex + pl, ey + pw + RIB_T, FLOOR + RIB_H)
    body = body + (rib - box(ex, ey, FLOOR, ex + pl + 1, ey + pw, FLOOR + RIB_H + 1))

    # kapsa MAX485 (podélně přes šířku krabičky)
    rx, ry = rs_origin()
    rl, rw = RS_W + RS_GAP, RS_L + RS_GAP
    rib = box(rx - RIB_T, ry - RIB_T, FLOOR - 0.01, rx + rl + RIB_T, ry + rw + RIB_T, FLOOR + RIB_H)
    body = body + (rib - box(rx, ry, FLOOR, rx + rl, ry + rw, FLOOR + RIB_H + 1))

    # XLR v přední stěně (x = 0)
    yc = OUT_W / 2
    body = body - teardrop_x(-1, WALL + 2, yc, XLR_Z, XLR_HOLE, XLR_ROOF)
    for dy in (-XLR_SCREW_DX / 2, XLR_SCREW_DX / 2):
        for dz in (-XLR_SCREW_DZ / 2, XLR_SCREW_DZ / 2):
            body = body - cyl_x(-1, WALL + 2, yc + dy, XLR_Z + dz, XLR_SCREW_D)

    # panelová USB-C zásuvka v zadní stěně (kapka, tiskne bez podpor)
    body = body - teardrop_x(OUT_L - WALL - 1, WALL + 2, yc, USB_PANEL_Z, USB_PANEL_D, USB_PANEL_ROOF)
    return body


def vicko():
    plate = rrect(OUT_L, OUT_W, R_OUT).extrude(LID)
    for x, y in post_xy():
        plate = plate - cyl_z(x, y, -1, LID + 2, LID_HOLE)
    ex, ey = esp_origin()
    cx = ex + (ESP_L + ESP_GAP) / 2 - 6
    cy = OUT_W / 2
    for i in range(VENT_N):
        x = cx - (VENT_N - 1) * VENT_PITCH / 2 + i * VENT_PITCH
        slot = CrossSection.square([VENT_W, VENT_L]).translate([x - VENT_W / 2, cy - VENT_L / 2]).extrude(LID + 2).translate([0, 0, -1])
        plate = plate - slot
    return plate


def to_mesh(m):
    mesh = m.to_mesh()
    return trimesh.Trimesh(mesh.vert_properties[:, :3], mesh.tri_verts, process=True)


if __name__ == "__main__":
    parts = {"vanicka": vanicka(), "vicko": vicko()}
    for n, p in parts.items():
        assert len(p.decompose()) == 1, n
        t = to_mesh(p)
        t.export(f"{n}.stl")
        ext = t.bounds[1] - t.bounds[0]
        print(f"{n}: {t.volume / 1000:.1f} cm3, {ext[0]:.1f} x {ext[1]:.1f} x {ext[2]:.1f} mm, watertight={t.is_watertight}")


def test_xlr():
    """Výřez přední stěny s otvorem XLR + pás dna, aby stál. Tiskne se stejně jako vanička."""
    yc = OUT_W / 2
    return vanicka() ^ box(-1, yc - 16, -1, WALL + 6, yc + 16, BOX_H + 1)


def test_usb():
    """Kus zadní stěny s dírou pro panelovou USB-C zásuvku + pás dna, aby stál."""
    yc = OUT_W / 2
    return vanicka() ^ box(OUT_L - WALL - 6, yc - 12, -1, OUT_L + 1, yc + 12, USB_PANEL_Z + 12)
