"""Krabička DMX ovladače: univerzální deska (perfboard) s ESP32-S3-Zero a modulem MAX485,
Neutrik NC3FD-LX v přední stěně, panelová USB-C zásuvka (GME 832-564) v zadní stěně.

Dva díly, oba už otočené pro tisk (z = 0 je podložka):
  vanicka.stl  - vana s hladkým dnem (perfboard se nalepí oboustrannou pěnovou páskou)
  vicko.stl    - ploché víko s větráním, 4 samořezné šrouby 2,9 mm do sloupků ve vaně
Rozložení desky odpovídá perfboard.py (deska otočená o 180°: ESP u zadní stěny,
svorkovnice A/B modulu u XLR).
"""
import math
import numpy as np
import trimesh
from manifold3d import CrossSection, Manifold

# ---------------- parametry (mm) ----------------
WALL = 2.0         # tloušťka stěn
FLOOR = 2.0        # tloušťka dna (vnitřek je úplně hladký)
LID = 2.0          # tloušťka víka
R_OUT = 3.0        # zaoblení svislých hran zvenku
IN_H = 34.0        # vnitřní výška vany

# Perfboard 21 x 15 děr (perfboard.py), uříznutý s okrajem
PITCH = 2.54
PCB_COLS, PCB_ROWS = 21, 15
PCB_L = 54.0       # délka desky (podél krabičky) - změř po uříznutí
PCB_W = 39.0       # šířka desky - změř po uříznutí
PCB_T = 1.6        # tloušťka desky
TAPE = 1.5         # pěnová oboustranná páska pod deskou (srovná vyčnívající spoje)
PCB_FRONT = 27.0   # mezera od vnitřní strany XLR stěny k desce (místo pro tělo XLR)
PCB_BACK = 3.0     # mezera od desky k zadní stěně

IN_L = PCB_FRONT + PCB_L + PCB_BACK   # vnitřní délka
IN_W = 54.0                           # vnitřní šířka (deska + místo pro sloupky)

# Neutrik NC3FD-LX (D-size)
XLR_HOLE = 24.0
XLR_ROOF = 13.5    # strop kapky nad středem (tiskne bez podpor, schová ho příruba)
XLR_SCREW_DX = 19.0
XLR_SCREW_DZ = 24.0
XLR_SCREW_D = 3.2
XLR_Z = FLOOR + IN_H / 2
XLR_BODY_L, XLR_BODY_D = 22.0, 22.0   # tělo za panelem (kontrola kolizí)

# Panelová USB-C zásuvka TG-USBC-P1
USB_PANEL_D = 11.9     # díra pro závit (12,2 z testu o 0,3 menší)
USB_PANEL_ROOF = 6.8
USB_PANEL_Z = 26.0     # střed nad podložkou, nad ESP na lištách
USB_BODY_L = 16.0      # délka těla zásuvky uvnitř

# výšky součástek (kontrola kolizí)
HEADER_H = 8.5     # dutinkové lišty pod ESP
ESP_L, ESP_W, ESP_T = 23.5, 18.0, 1.0
ESP_PARTS = 2.5    # součástky na ESP
MOD_LIFT = 2.5     # modul MAX485 na svých kolících nad perfboardem
MOD_L, MOD_W, MOD_T = 46.0, 12.0, 1.6
TERM_H = 10.0      # šroubovací svorkovnice na modulu

POST_D = 7.0
POST_HOLE = 2.5    # samořezný šroub 2,9 mm
POST_HOLE_DEPTH = 12.0
LID_HOLE = 3.4

VENT_W, VENT_L, VENT_N, VENT_PITCH = 2.0, 30.0, 8, 4.0

OUT_L, OUT_W = IN_L + 2 * WALL, IN_W + 2 * WALL
BOX_H = FLOOR + IN_H
SEG = 64

PCB_X = WALL + PCB_FRONT
PCB_Y = WALL + (IN_W - PCB_W) / 2
PCB_Z = FLOOR + TAPE                  # spodek desky
PCB_TOP = PCB_Z + PCB_T


def hole(c, r):
    """Díra perfboardu (c, r) z perfboard.py -> souřadnice v krabičce. Deska otočená o 180°."""
    ex = (PCB_L - (PCB_COLS - 1) * PITCH) / 2
    ey = (PCB_W - (PCB_ROWS - 1) * PITCH) / 2
    return PCB_X + PCB_L - ex - c * PITCH, PCB_Y + PCB_W - ey - r * PITCH


def components():
    """Koupené díly v krabičce: (název, typ, rozměry, barva). box = (x0,y0,z0,x1,y1,z1),
    cylx = (x0, délka, y, z, průměr)."""
    out = []
    out.append(("Pěnová páska", "box", (PCB_X, PCB_Y, FLOOR, PCB_X + PCB_L, PCB_Y + PCB_W, PCB_Z), "#d9d9d9"))
    out.append(("Perfboard", "box", (PCB_X, PCB_Y, PCB_Z, PCB_X + PCB_L, PCB_Y + PCB_W, PCB_TOP), "#3f8f4a"))
    for r in (1, 7):
        xa, ya = hole(1, r); xb, _ = hole(9, r)
        out.append(("Lišta ESP", "box", (min(xa, xb) - 1.3, ya - 1.3, PCB_TOP, max(xa, xb) + 1.3, ya + 1.3, PCB_TOP + HEADER_H), "#1b1b1b"))
    xc, yc = hole(5, 4)
    ez = PCB_TOP + HEADER_H
    out.append(("ESP32-S3-Zero", "box", (xc - ESP_L / 2, yc - ESP_W / 2, ez, xc + ESP_L / 2, yc + ESP_W / 2, ez + ESP_T), "#1f7a44"))
    out.append(("ESP součástky", "box", (xc - ESP_L / 2 + 2, yc - ESP_W / 2 + 2, ez + ESP_T, xc + ESP_L / 2 - 2, yc + ESP_W / 2 - 2, ez + ESP_T + ESP_PARTS), "#2b2b2b"))
    xa, _ = hole(3, 11.5); xb, ym = hole(19, 11.5)
    xm = (xa + xb) / 2
    mz = PCB_TOP + MOD_LIFT
    out.append(("MAX485", "box", (xm - MOD_L / 2, ym - MOD_W / 2, mz, xm + MOD_L / 2, ym + MOD_W / 2, mz + MOD_T), "#2457b5"))
    xt = xm - MOD_L / 2       # svorkovnice je na konci u sloupce 19 -> po otočení u XLR
    out.append(("Svorkovnice A/B", "box", (xt, ym - 5, mz + MOD_T, xt + 7.5, ym + 5, mz + MOD_T + TERM_H), "#2f8f2f"))
    out.append(("XLR tělo", "cylx", (WALL, XLR_BODY_L, OUT_W / 2, XLR_Z, XLR_BODY_D), "#a7adb3"))
    out.append(("XLR příruba", "box", (-2.5, OUT_W / 2 - 13, XLR_Z - 15.5, 0, OUT_W / 2 + 13, XLR_Z + 15.5), "#1d1f22"))
    out.append(("USB-C zásuvka", "cylx", (OUT_L - WALL - USB_BODY_L, USB_BODY_L, OUT_W / 2, USB_PANEL_Z, USB_PANEL_D), "#26282b"))
    out.append(("USB-C příruba", "cylx", (OUT_L, 2.0, OUT_W / 2, USB_PANEL_Z, 16.0), "#26282b"))
    return out


def _aabb(kind, d):
    if kind == "box":
        return d
    x0, l, y, z, dia = d
    return (x0, y - dia / 2, z - dia / 2, x0 + l, y + dia / 2, z + dia / 2)


def check_clearance(min_gap=1.0):
    """Koupené díly nesmí narazit do sebe, do víka ani do sloupků. Vrací (a, b, mezera)."""
    comps = {n: _aabb(k, d) for n, k, d, _ in components()}
    pairs = [("ESP součástky", "USB-C zásuvka"), ("ESP32-S3-Zero", "USB-C zásuvka"),
             ("Svorkovnice A/B", "XLR tělo"), ("MAX485", "XLR tělo"), ("Perfboard", "XLR tělo")]
    res = []
    for a, b in pairs:
        A, B = comps[a], comps[b]
        gap = max(B[0] - A[3], A[0] - B[3], B[1] - A[4], A[1] - B[4], B[2] - A[5], A[2] - B[5])
        res.append((a, b, round(gap, 2)))
        assert gap >= min_gap, f"kolize {a} x {b}: {gap:.2f} mm"
    top = max(c[5] for n, c in comps.items() if "příruba" not in n)
    assert top <= BOX_H - 0.5, f"díl {top:.1f} mm narazí do víka"
    for x, y in post_xy():
        r = POST_D / 2
        hit = PCB_X - r < x < PCB_X + PCB_L + r and PCB_Y - r < y < PCB_Y + PCB_W + r
        assert not hit, "sloupek zasahuje do desky"
    return res


def rrect(l, w, r):
    return CrossSection.square([l - 2 * r, w - 2 * r]).translate([r, r]).offset(r, quality=SEG).simplify(0.01)


def box(x0, y0, z0, x1, y1, z1):
    return Manifold.cube([x1 - x0, y1 - y0, z1 - z0]).translate([x0, y0, z0])


def cyl_z(x, y, z0, h, d):
    return Manifold.cylinder(h, d / 2, d / 2, SEG).translate([x, y, z0])


def cyl_x(x0, length, y, z, d):
    return Manifold.cylinder(length, d / 2, d / 2, SEG).rotate([0, 90, 0]).translate([x0, y, z])


def teardrop_x(x0, length, y, z, d, roof):
    """Kapka v rovině YZ: kruh + 45° střecha uříznutá ve výšce roof nad středem."""
    r = d / 2
    tip = r * math.sqrt(2)
    circle = CrossSection.circle(r, SEG)
    tri = CrossSection([[(-r / math.sqrt(2), r / math.sqrt(2)), (r / math.sqrt(2), r / math.sqrt(2)), (0, tip)]])
    shape = (circle + tri) ^ CrossSection.square([4 * r, r + roof]).translate([-2 * r, -r])
    return shape.extrude(length).rotate([90, 0, 90]).translate([x0, y, z])


def post_xy():
    c = POST_D / 2
    return [(WALL + c - 0.5, WALL + c - 0.5), (WALL + IN_L - c + 0.5, WALL + c - 0.5),
            (WALL + c - 0.5, WALL + IN_W - c + 0.5), (WALL + IN_L - c + 0.5, WALL + IN_W - c + 0.5)]


def vanicka():
    outer = rrect(OUT_L, OUT_W, R_OUT).extrude(BOX_H)
    inner = rrect(IN_L, IN_W, max(R_OUT - WALL, 0.5)).translate([WALL, WALL]).extrude(BOX_H).translate([0, 0, FLOOR])
    body = outer - inner
    for x, y in post_xy():
        body = body + cyl_z(x, y, FLOOR - 0.01, IN_H + 0.01, POST_D)
        body = body - cyl_z(x, y, BOX_H - POST_HOLE_DEPTH, POST_HOLE_DEPTH + 1, POST_HOLE)
    yc = OUT_W / 2
    body = body - teardrop_x(-1, WALL + 2, yc, XLR_Z, XLR_HOLE, XLR_ROOF)
    for dy in (-XLR_SCREW_DX / 2, XLR_SCREW_DX / 2):
        for dz in (-XLR_SCREW_DZ / 2, XLR_SCREW_DZ / 2):
            body = body - cyl_x(-1, WALL + 2, yc + dy, XLR_Z + dz, XLR_SCREW_D)
    body = body - teardrop_x(OUT_L - WALL - 1, WALL + 2, yc, USB_PANEL_Z, USB_PANEL_D, USB_PANEL_ROOF)
    return body


def vicko():
    plate = rrect(OUT_L, OUT_W, R_OUT).extrude(LID)
    for x, y in post_xy():
        plate = plate - cyl_z(x, y, -1, LID + 2, LID_HOLE)
    cx, cy = PCB_X + PCB_L / 2, OUT_W / 2
    for i in range(VENT_N):
        x = cx - (VENT_N - 1) * VENT_PITCH / 2 + i * VENT_PITCH
        plate = plate - CrossSection.square([VENT_W, VENT_L]).translate([x - VENT_W / 2, cy - VENT_L / 2]).extrude(LID + 2).translate([0, 0, -1])
    return plate


def _flat(m):
    """Plát stěny položí vnější plochou na podložku (tiskne se za pár minut, díry naplocho)."""
    m = m.rotate([0, 90, 0])
    b = m.bounding_box()
    return m.translate([-b[0], -b[1], -b[2]])


def test_xlr():
    """Plát přední stěny s otvorem a šrouby XLR, naplocho."""
    yc = OUT_W / 2
    return _flat(vanicka() ^ box(0, yc - 16, 0, WALL, yc + 16, BOX_H))


def test_usb():
    """Plát zadní stěny s dírou pro USB-C zásuvku, naplocho."""
    yc = OUT_W / 2
    return _flat(vanicka() ^ box(OUT_L - WALL, yc - 12, USB_PANEL_Z - 12, OUT_L, yc + 12, BOX_H))


def to_mesh(m):
    mesh = m.to_mesh()
    return trimesh.Trimesh(mesh.vert_properties[:, :3], mesh.tri_verts, process=True)


if __name__ == "__main__":
    for a, b, gap in check_clearance():
        print(f"mezera {a} x {b}: {gap} mm")
    for n, p in {"vanicka": vanicka(), "vicko": vicko()}.items():
        assert len(p.decompose()) == 1, n
        t = to_mesh(p)
        ext = t.bounds[1] - t.bounds[0]
        print(f"{n}: {t.volume / 1000:.1f} cm3, {ext[0]:.1f} x {ext[1]:.1f} x {ext[2]:.1f} mm")
