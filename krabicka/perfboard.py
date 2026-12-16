"""Návrh zapojení na univerzální desku (rastr 2,54 mm). Kreslí perfboard.png.
Mřížka: sloupce 0..20 (x), řádky 0..14 (y), díra (c, r)."""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, FancyBboxPatch

COLS, ROWS = 21, 15

# ESP32-S3-Zero, USB-C vlevo (k zadní stěně). Rozteč řad 15,24 mm = 6 děr.
esp_bottom = ["5V", "GND", "3V3", "GP1", "GP2", "GP3", "GP4", "GP5", "GP6"]   # řádek 1, sloupce 1..9
esp_top = ["TX", "RX", "GP13", "GP12", "GP11", "GP10", "GP9", "GP8", "GP7"]   # řádek 7
pins = {}
for i, n in enumerate(esp_bottom): pins[(1 + i, 1)] = "ESP " + n
for i, n in enumerate(esp_top): pins[(1 + i, 7)] = "ESP " + n
# MAX485 modul: levá lišta sloupec 3, pravá sloupec 19, řádky 10..13
for r, n in zip(range(10, 14), ["RO", "RE", "DE", "DI"]): pins[(3, r)] = "485 " + n
for r, n in zip(range(10, 14), ["VCC", "B", "A", "GND"]): pins[(19, r)] = "485 " + n

def path(*pts):
    """Lomená čára přes body mřížky -> seznam děr."""
    out = []
    for (c0, r0), (c1, r1) in zip(pts, pts[1:]):
        dc = (c1 > c0) - (c1 < c0); dr = (r1 > r0) - (r1 < r0)
        c, r = c0, r0
        while (c, r) != (c1, r1):
            out.append((c, r)); c += dc; r += dr
    out.append(pts[-1])
    return out

nets = {
    "5V":   ("#d62728", [path((1, 1), (0, 1), (0, 14), (20, 14), (20, 10), (19, 10)),
                         path((0, 11), (3, 11), (3, 12))]),          # 5V -> RE + DE (stále vysílá)
    "GND":  ("#222222", [path((2, 1), (2, 0), (13, 0), (13, 13), (19, 13))]),
    "DMX":  ("#e6a100", [path((8, 1), (8, 2), (10, 2), (10, 13), (3, 13))]),   # GP5 -> DI
}

# kontrola: žádná díra ve dvou sítích, piny jen ve své síti
owner = {}
for n, (_, segs) in nets.items():
    for s in segs:
        for h in s:
            assert owner.get(h, n) == n, f"kolize {h}: {owner[h]} x {n}"
            owner[h] = n
            assert 0 <= h[0] < COLS and 0 <= h[1] < ROWS, h
expect = {"ESP 5V": "5V", "485 VCC": "5V", "485 RE": "5V", "485 DE": "5V", "ESP GND": "GND", "485 GND": "GND", "ESP GP5": "DMX", "485 DI": "DMX"}
for h, p in pins.items():
    if p in expect: assert owner.get(h) == expect[p], (p, owner.get(h))
    else: assert h not in owner, f"{p} je omylem v síti {owner[h]}"
print("sítě OK")

def draw(ax, mirror, title):
    X = (lambda c: COLS - 1 - c) if mirror else (lambda c: c)
    ax.set_title(title, fontsize=14, fontweight="bold", loc="left")
    ax.add_patch(Rectangle((-0.7, -0.7), COLS + 0.4, ROWS + 0.4, fc="#cfe3c3", ec="#5d7a4f", lw=1.5))
    for c in range(COLS):
        for r in range(ROWS):
            ax.add_patch(plt.Circle((X(c), r), 0.3, fc="#d9a441", ec="#8a6a2a", lw=0.6, zorder=2))
            ax.add_patch(plt.Circle((X(c), r), 0.12, fc="#fff", zorder=3))
    if not mirror:
        # obrysy dílů (shora)
        ax.add_patch(FancyBboxPatch((0.35, 0.05), 9.25, 7.1, boxstyle="round,pad=0.1", fc="#1f7a44", ec="k", alpha=0.35, zorder=4))
        ax.add_patch(Rectangle((-0.75, 2.6), 1.5, 2.8, fc="#c0c0c0", ec="k", zorder=5))
        ax.text(5, 4, "ESP32-S3-Zero\n(na dutinkových lištách)", ha="center", va="center", fontsize=10, fontweight="bold", zorder=6)
        ax.text(-0.1, 4, "USB-C", rotation=90, ha="center", va="center", fontsize=8, zorder=6)
        ax.add_patch(FancyBboxPatch((2.4, 9.4), 17.3, 4.4, boxstyle="round,pad=0.1", fc="#2457b5", ec="k", alpha=0.35, zorder=4))
        ax.add_patch(Rectangle((19.6, 10.8), 1.6, 2.4, fc="#2f8f2f", ec="k", zorder=5))
        ax.text(11, 11.6, "modul MAX485", ha="center", va="center", fontsize=10, fontweight="bold", zorder=6)
        ax.text(20.4, 12, "A/B\nšroub.", ha="center", va="center", fontsize=7, zorder=6, color="w")
    else:
        for n, (col, segs) in nets.items():
            for s in segs:
                xs = [X(c) for c, r in s]; ys = [r for c, r in s]
                ax.plot(xs, ys, color=col, lw=5, solid_capstyle="round", zorder=7, alpha=0.9)
        ax.text(X(13) + 0.4, 5, "GND\npro XLR pin 1", fontsize=8, zorder=8, ha="left")
        ax.plot([X(13)], [5], "o", ms=12, mfc="none", mec="#222", mew=2, zorder=9)
    for (c, r), p in pins.items():
        kind, nm = p.split(" ")
        if kind == "ESP":
            x, y, ha = X(c), (r + 0.5 if r == 7 else r - 0.55), "center"
        else:
            outward = (c == 3)
            left = outward != mirror
            x, y, ha = X(c) + (-0.4 if left else 0.4), r, ("right" if left else "left")
        ax.text(x, y, nm, fontsize=6.5, ha=ha, va="center", zorder=8, fontweight="bold",
                bbox=dict(boxstyle="round,pad=0.12", fc="white", ec="none", alpha=0.85))
    ax.set_xlim(-2.5, COLS + 1.5); ax.set_ylim(-1.5, ROWS + 0.5); ax.set_aspect("equal"); ax.axis("off")
    for c in range(0, COLS, 5): ax.text(X(c), -1.2, str(c), ha="center", fontsize=7, color="#666")
    for r in range(0, ROWS, 5): ax.text(-1.9 if not mirror else COLS + 0.6, r, str(r), va="center", fontsize=7, color="#666")

fig, axs = plt.subplots(1, 2, figsize=(17, 7.8))
draw(axs[0], False, "1  Shora: kam co zasadit")
draw(axs[1], True, "2  Zespodu: spoje (zrcadlově, jak desku otočíš)")
fig.text(0.01, 0.02, "červená = 5V (ESP 5V → VCC, RE, DE)    černá = GND    žlutá = DMX data (GP5 → DI)    "
         "Deska 21 × 15 děr ≈ 53 × 38 mm. Spoje cínovaným drátem po spodní straně, nic se nekříží.", fontsize=11)
fig.tight_layout(rect=(0, 0.04, 1, 1))
fig.savefig("perfboard.png", dpi=110)
print("ok")
