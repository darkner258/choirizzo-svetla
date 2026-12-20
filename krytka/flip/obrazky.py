import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Polygon
import numpy as np
import generate as g


def rez(ax, m, x, **kw):
    for poly in m.translate([-x, 0, 0]).rotate([0, 90, 0]).slice(0).to_polygons():
        ax.add_patch(Polygon(np.array(poly)[:, ::-1], **kw))


fr = g.ramecek(); lid = g.vicko_sestava()
fig = plt.figure(figsize=(16, 11))
# 1) zavřeno, řez středem
ax = fig.add_subplot(3, 2, (1, 2)); ax.set_title("Zavřeno – řez středem (x = střed)", loc="left", fontweight="bold")
rez(ax, fr, g.XC, fc="#555", ec="k"); rez(ax, lid, g.XC, fc="#aaa", ec="k", alpha=.9)
ax.axhline(0, color="#3a6", lw=3)
ax.text(10, -1.6, f"okno {g.WIN_H:g} (AREA_H + 2×CLEAR) – displej", color="#3a6", fontsize=9)
ax.text(-9, 8.5, f"západka: pružná stěnka CLIP_T {g.CLIP_T}, zobáček LIP {g.LIP}", color="#c00", fontsize=9)
ax.text(g.Y_H - 12, 8.5, f"pant: tištěné čepy na víčku (◇ PIN_R {g.PIN_R}) v dírách HOLE_R {g.HOLE_R}", color="#c00", fontsize=9)
ax.set_xlim(-13, g.Y_H + 6); ax.set_ylim(-2.5, 10); ax.set_aspect("equal"); ax.axis("off")
# 2) detail západky
ax = fig.add_subplot(3, 2, 3); ax.set_title("Detail západky (zavřeno)", loc="left", fontweight="bold")
rez(ax, fr, g.XC, fc="#555", ec="k"); rez(ax, lid, g.XC, fc="#aaa", ec="k", alpha=.9)
ax.axhline(0, color="#3a6", lw=3)
ax.annotate("stěnka se při zavírání\nprohne ven a zacvakne", (g.Y_CO - 0.4, 3), (-12.5, 4.5), arrowprops=dict(arrowstyle="->"), fontsize=9)
ax.annotate("mezera – stěnka není\npřilepená k panelu", (g.Y_CO - 0.4, 0.3), (-12.5, 1), arrowprops=dict(arrowstyle="->"), fontsize=9)
ax.annotate("víčko", (-4, 4.2), (-2, 7.5), arrowprops=dict(arrowstyle="->"), fontsize=9)
ax.set_xlim(-13, 0); ax.set_ylim(-0.6, 8); ax.set_aspect("equal"); ax.axis("off")
# 3) otevřeno
ax = fig.add_subplot(3, 2, 4); ax.set_title("Otevřeno – opřené o zarážky u ok (~105°)", loc="left", fontweight="bold")
rez(ax, fr, g.XC, fc="#555", ec="k"); rez(ax, g.otoc(lid, 103), g.XC, fc="#aaa", ec="k", alpha=.9)
ax.axhline(0, color="#3a6", lw=3)
ax.annotate("hrana oka víčka\nna zarážce STOP_Z", (g.Y_H + 2.2, 1.0), (g.Y_H + 5, 6), arrowprops=dict(arrowstyle="->", color="#c00"), fontsize=9, color="#c00")
ax.set_xlim(g.Y_H - 25, g.Y_H + 15); ax.set_ylim(-1, 30); ax.set_aspect("equal"); ax.axis("off")
# 4) pohled shora
ax = fig.add_subplot(3, 2, 5); ax.set_title("Zezadu na světle (víčko zavřené, průhledně)", loc="left", fontweight="bold")
for poly in fr.slice(1.0).to_polygons(): ax.add_patch(Polygon(poly, fc="#555", ec="k"))
for poly in fr.slice(4.5).to_polygons(): ax.add_patch(Polygon(poly, fc="#333", ec="k"))
for poly in lid.slice(g.TOP - 0.2).to_polygons(): ax.add_patch(Polygon(poly, fc="#bbb", ec="k", alpha=.45))
for poly in lid.slice(g.Z_H).to_polygons():
    ax.add_patch(Polygon(poly, fc="#e8908a", ec="k"))
ax.text(g.XC, -g.RAIL - g.TAB - 3, "úchyty po stranách západky – za ně se víčko zvedá", ha="center", fontsize=9)
ax.text(g.XC, g.Y_H + 4, "pant: boky rámečku roztáhnout, čepy víčka zacvaknou do ok", ha="center", fontsize=9)
ax.set_xlim(g.X0 - 30, g.X1 + 30); ax.set_ylim(-g.RAIL - g.TAB - 5, g.Y_H + 7); ax.set_aspect("equal"); ax.axis("off")
ax = fig.add_subplot(3, 2, 6); ax.set_title("Detail pantu – řez v ose čepů (levý roh)", loc="left", fontweight="bold")
for poly in fr.slice(g.Z_H).to_polygons(): ax.add_patch(Polygon(poly, fc="#555", ec="k"))
for poly in lid.slice(g.Z_H).to_polygons(): ax.add_patch(Polygon(poly, fc="#e8908a", ec="k"))
ax.annotate(f"čep víčka zajede {g.PIN_LEN:g} mm do oka rámečku", (g.X0 + g.KN - 0.8, g.Y_H), (g.X0 + 14, g.Y_H + 6), arrowprops=dict(arrowstyle="->", color="#c00"), fontsize=9, color="#c00")
ax.annotate("při nasazení roztáhnout bok\nrámečku o ~2 mm", (g.X0 + 1, g.Y_H - 8), (g.X0 + 14, g.Y_H - 12), arrowprops=dict(arrowstyle="<-", color="#c00"), fontsize=9, color="#c00")
ax.text(g.X0 + 22, g.Y_H + 0.5, "oko víčka", fontsize=9); ax.text(g.X0 + 1, g.Y_H + 3.4, "oko rámečku", fontsize=9, color="#333")
ax.set_xlim(g.X0 - 2, g.X0 + 40); ax.set_ylim(g.Y_H - 16, g.Y_H + 9); ax.set_aspect("equal"); ax.axis("off")
fig.tight_layout(); fig.savefig("sketch.png", dpi=100); print("ok")
