"""Nakreslí sketch.png (pojmenované rozměry) a render.png (3D pohled) z generate.py."""
import sys
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d.art3d import Poly3DCollection
import trimesh
import generate as g

sys.path.insert(0, "/root/.claude/skills/synced/79c5e80a-331e-44b7-a9d1-71097ae23878_6d210a85-17a6-47d9-9b91-1c5b14c64f93/3d-print-design/scripts")
from sketch import sheet, panel, shape, dim, name, save, line  # noqa: E402

# ---------- render ----------
def draw(ax, mesh, color, alpha=1.0, offset=(0, 0, 0)):
    m = mesh.copy()
    m.apply_translation(offset)
    tris = m.vertices[m.faces]
    n = m.face_normals
    light = np.clip(n @ np.array([0.4, -0.5, 0.8]) / np.linalg.norm([0.4, -0.5, 0.8]), 0, 1) * 0.55 + 0.45
    base = np.array(matplotlib.colors.to_rgb(color))
    cols = np.clip(base[None, :] * light[:, None], 0, 1)
    pc = Poly3DCollection(tris, facecolors=np.c_[cols, np.full(len(cols), alpha)], edgecolor="none")
    ax.add_collection3d(pc)


def boxmesh(x0, y0, z0, x1, y1, z1):
    b = trimesh.creation.box(extents=[x1 - x0, y1 - y0, z1 - z0])
    b.apply_translation([(x0 + x1) / 2, (y0 + y1) / 2, (z0 + z1) / 2])
    return b


van = g.to_mesh(g.vanicka())
vic = g.to_mesh(g.vicko())
comps = []
for nm, kind, d, col in g.components():
    if kind == "box":
        comps.append((boxmesh(*d), col))
    else:
        x0, l, y, z, dia = d
        c = trimesh.creation.cylinder(radius=dia / 2, height=l, sections=40)
        c.apply_transform(trimesh.transformations.rotation_matrix(np.pi / 2, [0, 1, 0]))
        c.apply_translation([x0 + l / 2, y, z])
        comps.append((c, col))

fig = plt.figure(figsize=(14, 7.5))
for k, (elev, azim, title) in enumerate([(28, -55, "Vanička s perfboardem (víko nadzvednuté)"), (22, 130, "Druhý pohled: XLR zvenku")]):
    ax = fig.add_subplot(1, 2, k + 1, projection="3d")
    draw(ax, van, "#aeb4bd", 0.28)
    draw(ax, vic, "#7d8590", 0.45, (0, 0, g.BOX_H + 22))
    for m, c in comps:
        draw(ax, m, c)
    ax.set_xlim(-10, 95); ax.set_ylim(-20, 75); ax.set_zlim(-5, 85)
    ax.set_box_aspect((105, 95, 90))
    ax.view_init(elev, azim)
    ax.axis("off")
    ax.set_title(title, fontsize=13, fontweight="bold")
fig.text(0.02, 0.03, "světle zelená = perfboard na pěnové pásce   tmavě zelená = ESP32-S3-Zero na lištách   modrá = MAX485   šedá = Neutrik XLR   černý válec = USB-C zásuvka", fontsize=11)
fig.tight_layout()
fig.savefig("render.png", dpi=110)

# ---------- sketch ----------
from manifold3d import CrossSection  # noqa: E402

fig, ax = sheet("DMX krabička – názvy a rozměry (mm)", [["top", "front"], ["top", "back"]],
                subtitle="Hodnoty = parametry v generate.py. Napiš třeba „IN_L 80“ a změním jeden řádek.",
                width_ratios=[1.6, 1], size=(15, 9))
A = ax["top"]
panel(A, "Shora (vanička bez víka)")
shape(A, g.rrect(g.OUT_L, g.OUT_W, g.R_OUT).to_polygons())
shape(A, g.rrect(g.IN_L, g.IN_W, 1).translate([g.WALL, g.WALL]).to_polygons(), fill="#ffffff")
shape(A, CrossSection.square([g.PCB_L, g.PCB_W]).translate([g.PCB_X, g.PCB_Y]).to_polygons(), fill="#cfe8d6")
cm = {n: d for n, k, d, c in g.components()}
e_ = cm["ESP32-S3-Zero"]; shape(A, CrossSection.square([e_[3] - e_[0], e_[4] - e_[1]]).translate([e_[0], e_[1]]).to_polygons(), fill="#8fc7a0")
m_ = cm["MAX485"]; shape(A, CrossSection.square([m_[3] - m_[0], m_[4] - m_[1]]).translate([m_[0], m_[1]]).to_polygons(), fill="#cfdcf5")
for x, y in g.post_xy():
    shape(A, CrossSection.circle(g.POST_D / 2, 32).translate([x, y]).to_polygons(), fill="#d8d8d8")
shape(A, CrossSection.square([22, 22]).translate([g.WALL, g.OUT_W / 2 - 11]).to_polygons(), fill="#eeeeee")
dim(A, (0, 0), (g.OUT_L, 0), f"OUT_L = {g.OUT_L:g}", off=-7)
dim(A, (g.WALL, g.WALL), (g.WALL + g.IN_L, g.WALL), f"IN_L = {g.IN_L:g}", off=-3)
dim(A, (g.OUT_L, 0), (g.OUT_L, g.OUT_W), f"OUT_W = {g.OUT_W:g}", off=-8)
dim(A, (g.WALL + g.IN_L, g.WALL), (g.WALL + g.IN_L, g.WALL + g.IN_W), f"IN_W = {g.IN_W:g}", off=-3, upright=True)
dim(A, (g.WALL, g.PCB_Y + g.PCB_W + 2), (g.PCB_X, g.PCB_Y + g.PCB_W + 2), f"PCB_FRONT = {g.PCB_FRONT:g}", off=0)
dim(A, (g.PCB_X, g.PCB_Y - 1), (g.PCB_X + g.PCB_L, g.PCB_Y - 1), f"PCB_L = {g.PCB_L:g}", off=0)
dim(A, (g.PCB_X + 2, g.PCB_Y), (g.PCB_X + 2, g.PCB_Y + g.PCB_W), f"PCB_W = {g.PCB_W:g}", off=0, upright=True)
name(A, (g.WALL + 11, g.OUT_W / 2), "tělo XLR", (12, g.OUT_W + 8))
name(A, ((m_[0] + m_[3]) / 2, (m_[1] + m_[4]) / 2), "MAX485 (svorky u XLR)", (g.PCB_X, -20))
name(A, ((e_[0] + e_[3]) / 2, (e_[1] + e_[4]) / 2), "ESP na lištách", (g.PCB_X + 30, g.OUT_W + 12))
name(A, (g.PCB_X + g.PCB_L / 2, g.PCB_Y + 20), "perfboard na pásce,\ndno úplně hladké", (g.PCB_X + 8, g.OUT_W + 12))
name(A, (g.post_xy()[3][0], g.post_xy()[3][1]), "sloupek (šroub 2,9)", (g.OUT_L + 2, g.OUT_W + 10))
name(A, (0, g.OUT_W / 2), "přední stěna\n= XLR", (-26, g.OUT_W / 2 + 18))
name(A, (g.OUT_L, g.OUT_W / 2), "zadní stěna\n= USB-C zásuvka", (g.OUT_L + 6, g.OUT_W / 2 + 18))
A.set_xlim(-30, g.OUT_L + 30); A.set_ylim(-28, g.OUT_W + 24)

B = ax["front"]
panel(B, "Přední stěna – XLR")
shape(B, CrossSection.square([g.OUT_W, g.BOX_H]).to_polygons())
td = (CrossSection.circle(g.XLR_HOLE / 2, 64) + CrossSection([[(-8.49, 8.49), (8.49, 8.49), (0, 16.97)]])) ^ CrossSection.square([60, g.XLR_HOLE / 2 + g.XLR_ROOF]).translate([-30, -g.XLR_HOLE / 2])
shape(B, td.translate([g.OUT_W / 2, g.XLR_Z]).to_polygons(), fill="#ffffff")
for dy in (-g.XLR_SCREW_DX / 2, g.XLR_SCREW_DX / 2):
    for dz in (-g.XLR_SCREW_DZ / 2, g.XLR_SCREW_DZ / 2):
        shape(B, CrossSection.circle(g.XLR_SCREW_D / 2, 24).translate([g.OUT_W / 2 + dy, g.XLR_Z + dz]).to_polygons(), fill="#ffffff")
dim(B, (g.OUT_W / 2 - 12, g.XLR_Z), (g.OUT_W / 2 + 12, g.XLR_Z), f"XLR_HOLE = {g.XLR_HOLE:g}", off=0)
dim(B, (g.OUT_W / 2 - g.XLR_SCREW_DX / 2, 2), (g.OUT_W / 2 + g.XLR_SCREW_DX / 2, 2), f"XLR_SCREW_DX = {g.XLR_SCREW_DX:g}", off=-6)
dim(B, (g.OUT_W + 1, g.XLR_Z - g.XLR_SCREW_DZ / 2), (g.OUT_W + 1, g.XLR_Z + g.XLR_SCREW_DZ / 2), f"XLR_SCREW_DZ = {g.XLR_SCREW_DZ:g}", off=-4, upright=True)
dim(B, (-1, 0), (-1, g.BOX_H), f"BOX_H = {g.BOX_H:g}", off=4, upright=True)
name(B, (g.OUT_W / 2, g.XLR_Z + 14), "kapka (tisk bez podpor,\nzakryje ji příruba)", (g.OUT_W / 2 - 10, g.BOX_H + 10))
B.set_xlim(-30, g.OUT_W + 40); B.set_ylim(-14, g.BOX_H + 18)

C = ax["back"]
panel(C, "Zadní stěna – panelová USB-C zásuvka")
shape(C, CrossSection.square([g.OUT_W, g.BOX_H]).to_polygons())
r = g.USB_PANEL_D / 2
tdu = (CrossSection.circle(r, 64) + CrossSection([[(-r / 2**0.5, r / 2**0.5), (r / 2**0.5, r / 2**0.5), (0, r * 2**0.5)]])) ^ CrossSection.square([40, r + g.USB_PANEL_ROOF]).translate([-20, -r])
shape(C, tdu.translate([g.OUT_W / 2, g.USB_PANEL_Z]).to_polygons(), fill="#ffffff")
dim(C, (g.OUT_W / 2 - r, g.USB_PANEL_Z), (g.OUT_W / 2 + r, g.USB_PANEL_Z), f"USB_PANEL_D = {g.USB_PANEL_D:g}", off=-9)
dim(C, (g.OUT_W + 1, 0), (g.OUT_W + 1, g.USB_PANEL_Z), f"USB_PANEL_Z = {g.USB_PANEL_Z:g}", off=-3, upright=True)
C.set_xlim(-10, g.OUT_W + 40); C.set_ylim(-5, g.BOX_H + 5)
save(fig, "sketch.png")
print("ok")
