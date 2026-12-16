"""Postup osazení perfboardu krok po kroku -> perfboard_kroky.png (data z perfboard.py)."""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, FancyBboxPatch
import perfboard as pb

COLS, ROWS = pb.COLS, pb.ROWS
RED, BLK, YEL = "#d62728", "#222222", "#e6a100"
five_main, five_dere = pb.nets["5V"][1]
gnd = pb.nets["GND"][1][0]
dmx = pb.nets["DMX"][1][0]

STEPS = [
    ("1  Shora: lišty pro ESP", False, ["esp"], [],
     "Dvě dutinkové lišty po 9 pinech: řádek 1 a řádek 7, sloupce 1–9.\nZasuň je shora, desku otoč a připájej všech 18 nožiček."),
    ("2  Shora: modul MAX485", False, ["esp", "mod"], [],
     "Kolíky modulu do sloupce 3 (RO RE DE DI) a 19 (VCC B A GND), řádky 10–13.\nSvorkovnice A/B míří ven z desky doprava. Připájej 8 kolíků."),
    ("3  Zespodu: červený spoj 5V", True, ["esp", "mod"], [(five_main, RED, True)],
     "Deska otočená, díváš se na spoje (ESP je teď vpravo). Drát od ESP 5V nahoru po pravém kraji,\npo horním kraji doleva a dolů na VCC modulu. Připájej ho v každé díře, kterou vede."),
    ("4  Zespodu: odbočka 5V na RE a DE", True, ["esp", "mod"], [(five_main, RED, False), (five_dere, RED, True)],
     "Krátká odbočka z červeného spoje na piny RE a DE modulu.\nModul tím pořád vysílá. Pozor, ať se cín nedotkne DI vedle."),
    ("5  Zespodu: černý spoj GND", True, ["esp", "mod"], [(five_main, RED, False), (five_dere, RED, False), (gnd, BLK, True)],
     "Od ESP GND dolů na spodní kraj, po něm doleva ke sloupci 13, nahoru\na po řádku 13 doleva na GND modulu. Nesmí se dotknout červeného."),
    ("6  Zespodu: žlutý spoj data", True, ["esp", "mod"], [(five_main, RED, False), (five_dere, RED, False), (gnd, BLK, False), (dmx, YEL, True)],
     "Od ESP GP5 kousek nahoru a doleva ke sloupci 10, nahoru a po řádku 13 doprava na DI.\nHotovo: multimetrem změř, že 5V a GND nejsou spojené."),
]


def board(ax, mirror, show, traces, title, text):
    X = (lambda c: COLS - 1 - c) if mirror else (lambda c: c)
    ax.add_patch(Rectangle((-0.7, -0.7), COLS + 0.4, ROWS + 0.4, fc="#cfe3c3", ec="#5d7a4f", lw=1.2))
    for c in range(COLS):
        for r in range(ROWS):
            ax.add_patch(plt.Circle((X(c), r), 0.28, fc="#d9a441", ec="#8a6a2a", lw=0.4, zorder=2))
    new_pins = set()
    if not mirror:
        if "esp" in show:
            ax.add_patch(FancyBboxPatch((0.35, 0.05), 9.25, 7.1, boxstyle="round,pad=0.1", fc="#1f7a44", ec="k", alpha=0.25 if "mod" in show else 0.45, zorder=4))
            for r in (1, 7):
                ax.add_patch(Rectangle((0.5, r - 0.4), 9, 0.8, fc="#111", alpha=0.85 if "mod" not in show else 0.4, zorder=5))
            ax.text(5, 4, "ESP32-S3-Zero\nUSB-C ←", ha="center", va="center", fontsize=9, fontweight="bold", zorder=6)
        if "mod" in show:
            ax.add_patch(FancyBboxPatch((2.4, 9.4), 17.3, 4.4, boxstyle="round,pad=0.1", fc="#2457b5", ec="k", alpha=0.45, zorder=4))
            ax.add_patch(Rectangle((19.6, 10.8), 1.6, 2.4, fc="#2f8f2f", ec="k", zorder=5))
            ax.text(11, 11.6, "MAX485", ha="center", va="center", fontsize=9, fontweight="bold", zorder=6)
    for seg, col, is_new in traces:
        xs = [X(c) for c, r in seg]; ys = [r for c, r in seg]
        ax.plot(xs, ys, color=col, lw=6 if is_new else 4, alpha=1 if is_new else 0.35, solid_capstyle="round", zorder=7)
        if is_new:
            for (c, r) in (seg[0], seg[-1]):
                ax.plot([X(c)], [r], "o", ms=11, mfc="none", mec=col, mew=2, zorder=8)
    # popisky pinů
    for (c, r), p in pb.pins.items():
        kind, nm = p.split(" ")
        if kind == "ESP" and "esp" not in show: continue
        if kind == "485" and "mod" not in show: continue
        if kind == "ESP" and nm not in ("5V", "GND", "GP5") and mirror: continue
        if kind == "ESP":
            x, y, ha = X(c), (r + 0.55 if r == 7 else r - 0.6), "center"
        else:
            left = (c == 3) != mirror
            x, y, ha = X(c) + (-0.45 if left else 0.45), r, ("right" if left else "left")
        ax.text(x, y, nm, fontsize=6.5, ha=ha, va="center", zorder=9, fontweight="bold",
                bbox=dict(boxstyle="round,pad=0.1", fc="white", ec="none", alpha=0.85))
    for c in range(0, COLS, 5): ax.text(X(c), -1.3, str(c), ha="center", fontsize=7, color="#666")
    for r in range(0, ROWS, 5): ax.text(-2.0 if not mirror else COLS + 0.7, r, str(r), va="center", fontsize=7, color="#666")
    ax.set_title(title + ("   (pohled zespodu)" if mirror else "   (pohled shora)"), fontsize=12, fontweight="bold", loc="left")
    ax.text(-2.4, -2.6, text, fontsize=9.5, va="top")
    ax.set_xlim(-3, COLS + 2); ax.set_ylim(-5.2, ROWS + 0.6); ax.set_aspect("equal"); ax.axis("off")


fig, axs = plt.subplots(3, 2, figsize=(16, 19))
for ax, (t, m, show, tr, txt) in zip(axs.flat, STEPS):
    board(ax, m, show, tr, t, txt)
fig.suptitle("Perfboard krok po kroku  ·  číslo sloupce dole, řádku na boku  ·  silná čára = co pájíš v tomhle kroku", fontsize=13, y=0.995)
fig.tight_layout(rect=(0, 0, 1, 0.985))
fig.savefig("perfboard_kroky.png", dpi=95)
print("ok")
