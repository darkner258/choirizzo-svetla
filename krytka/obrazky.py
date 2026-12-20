import numpy as np, matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Polygon, Rectangle
import trimesh, generate as g

fr = g.to_mesh(g.ramecek()); li = g.to_mesh(g.vicko())
fig = plt.figure(figsize=(15, 10))

# 1) pohled zezadu světla (jak to bude vypadat), rámeček + víčko napůl vysunuté
ax = fig.add_subplot(2, 3, (1, 4)); ax.set_title("Zezadu na světle (víčko napůl vytažené)", loc="left", fontweight="bold")
ax.add_patch(Rectangle((-10, -10), g.OUT_W + 20, g.OUT_H + 20, fc="#2b2b2b"))
ax.add_patch(Rectangle((g.RAIL + g.CLEAR, g.RAIL + g.CLEAR), g.AREA_W, g.AREA_H, fc="#3a6", alpha=.6))
ax.text(g.OUT_W/2, g.RAIL + g.CLEAR + g.AREA_H/2, f"displej + tlačítka\nAREA {g.AREA_W:g} × {g.AREA_H:g}", ha="center", va="center", color="w", fontsize=9)
U = [(0,0),(g.OUT_W,0),(g.OUT_W,g.OUT_H),(g.OUT_W-g.RAIL,g.OUT_H),(g.OUT_W-g.RAIL,g.RAIL),(g.RAIL,g.RAIL),(g.RAIL,g.OUT_H),(0,g.OUT_H)]
ax.add_patch(Polygon(U, fc="#555", ec="k"))
lw = li.bounds[1][0]-li.bounds[0][0]; lh = li.bounds[1][1]-li.bounds[0][1]
x0 = (g.OUT_W - lw)/2; y0 = g.RAIL - g.GROOVE + g.FIT + 34
ax.add_patch(Rectangle((x0, y0), lw, lh, fc="#888", ec="k", alpha=.85))
ax.annotate("", (g.OUT_W+5, y0+5), (g.OUT_W+5, y0+25), arrowprops=dict(arrowstyle="->", lw=2, color="#f80"))
ax.text(g.OUT_W+7, y0+15, "zasunout\ndolů", color="#f80", fontsize=9)
ax.text(g.OUT_W/2, -4, f"rámeček {g.OUT_W:g} × {g.OUT_H:g} mm", ha="center", color="w", fontsize=9)
ax.set_xlim(-12, g.OUT_W+22); ax.set_ylim(-12, g.OUT_H+52); ax.set_aspect("equal"); ax.axis("off")

# 2) řez napříč (rybina)
ax = fig.add_subplot(2, 3, (2, 3)); ax.set_title("Řez napříč lištou – rybina 45° (zvětšeno)", loc="left", fontweight="bold")
def xz_section(man, y):
    # řez rovinou y = konst: otočit tak, aby y šlo do z, pak manifold.slice
    m = man.rotate([-90, 0, 0])          # (x, y, z) -> (x, z, -y)... ověřeno níže přes bbox
    return m
fm = g.ramecek().rotate([90, 0, 0])      # (x, y, z) -> (x, -z, y)
for poly in fm.slice(g.OUT_H * 0.6).to_polygons():
    pts = np.array(poly); pts[:, 1] = -pts[:, 1]
    ax.add_patch(Polygon(pts, fc="#555", ec="k"))
lm = g.vicko_sestava().rotate([90, 0, 0])
off = g.RAIL
for poly in lm.slice(20).to_polygons():
    pts = np.array(poly); pts[:, 1] = -pts[:, 1]
    ax.add_patch(Polygon(pts + [off, g.GAP], fc="#999", ec="k"))
ax.axhline(0, color="#3a6", lw=3); ax.text(g.OUT_W/2, -0.9, "panel světla (sem se lepí)", ha="center", color="#3a6")
def dim(x0,y0,x1,y1,t,dx=0,dy=0):
    ax.annotate("", (x0,y0), (x1,y1), arrowprops=dict(arrowstyle="<->", color="#c00"))
    ax.text((x0+x1)/2+dx, (y0+y1)/2+dy, t, color="#c00", ha="center", fontsize=9, bbox=dict(fc="w", ec="none", pad=1))
dim(-1.5, 0, -1.5, g.GAP, f"GAP = {g.GAP:g}", dx=-4)
dim(-1.5, g.GAP, -1.5, g.TOP, f"LID = {g.LID:g}", dx=-4)
dim(0, -2.2, g.WALL, -2.2, f"WALL = {g.WALL:g}")
dim(g.WALL, -2.2, g.RAIL, -2.2, f"GROOVE = {g.GROOVE:g}")
dim(g.RAIL, g.TOP+1, g.RAIL+g.WIN_W*0.25, g.TOP+1, f"okno {g.WIN_W:g} (AREA_W + 2×CLEAR)", dx=6)
ax.text(g.RAIL+2, g.GAP+0.4, "víčko", fontsize=9)
ax.set_xlim(-10, g.RAIL+20); ax.set_ylim(-4, g.TOP+3); ax.set_aspect("equal"); ax.axis("off")
ax.text(-9, g.TOP+2.2, f"vůle do strany FIT = {g.FIT:g}, na tloušťku FIT_Z = {g.FIT_Z:g}", fontsize=9)
ax = fig.add_subplot(2, 3, (5, 6)); ax.set_title("Aretace – podélný řez středem dole (víčko zacvaknuté)", loc="left", fontweight="bold")
xc = g.RAIL + g.WIN_W / 2
frs = g.ramecek().rotate([0, -90, 0])          # (x,y,z)->(z?,..) řez rovinou x = xc
for poly in g.ramecek().translate([-xc, 0, 0]).rotate([0, 90, 0]).slice(0).to_polygons():
    pts = np.array(poly)[:, ::-1]; pts[:, 1] = pts[:, 1]
    ax.add_patch(Polygon(np.c_[pts[:, 0], pts[:, 1]], fc="#555", ec="k"))
lid = g.vicko_sestava().translate([g.RAIL, g.RAIL - g.FIT, g.GAP])
for poly in lid.translate([-xc, 0, 0]).rotate([0, 90, 0]).slice(0).to_polygons():
    pts = np.array(poly)[:, ::-1]
    ax.add_patch(Polygon(pts, fc="#999", ec="k"))
ax.axhline(0, color="#3a6", lw=3)
ax.text(g.RAIL - g.GROOVE_B + g.BUMP_Y + 1, -1.2, "výstupek jazýčku v důlku", fontsize=9, color="#c00")
ax.text(g.RAIL + 6, g.TOP + 0.8, f"jazýček {g.TONGUE_W:g} × {g.TONGUE_L:g} mm (zářezy kolem) – při zasouvání se prohne nahoru", fontsize=9)
ax.set_xlim(-2, g.RAIL + 30); ax.set_ylim(-2.5, g.TOP + 2); ax.set_aspect("equal"); ax.axis("off")
fig.tight_layout(); fig.savefig("sketch.png", dpi=110); print("ok")
