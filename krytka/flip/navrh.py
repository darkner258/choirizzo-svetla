import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Circle, Polygon
import numpy as np
fig, axs = plt.subplots(1, 2, figsize=(15, 5.5))
def base(ax, title):
    ax.set_title(title, loc="left", fontweight="bold")
    ax.axhline(0, color="#3a6", lw=4); ax.text(2, -2.2, "panel světla (rámeček nalepený)", color="#3a6", fontsize=9)
    ax.add_patch(Rectangle((0, 0), 5, 5, fc="#555", ec="k"))           # spodní lišta
    ax.add_patch(Rectangle((45, 0), 5, 5, fc="#555", ec="k"))          # horní lišta
    ax.add_patch(Rectangle((47, 5), 4, 4, fc="#555", ec="k"))          # pant rámečku (krajní očka)
    ax.add_patch(Rectangle((8, 0.3), 34, 1.2, fc="#2d7a4d", ec="none")); ax.text(18, 1.8, "displej", color="#2d7a4d", fontsize=9)
    ax.text(0.3, 2, "spodní\nlišta", color="w", fontsize=8); ax.text(45.3, 2, "horní\nlišta", color="w", fontsize=8)
    ax.set_aspect("equal"); ax.axis("off")
ax = axs[0]; base(ax, "Zavřeno – zacvaknuté")
ax.add_patch(Rectangle((1, 5), 48, 2, fc="#999", ec="k"))
ax.add_patch(Polygon([(1, 5), (3, 5), (3, 2.2), (5.6, 3.3), (5.6, 2.6), (1, 1.5)], fc="#999", ec="k"))  # háček
ax.add_patch(Circle((49, 7), 1.0, fc="w", ec="k")); ax.add_patch(Circle((49, 7), 0.87, fc="#e8c547", ec="none"))
ax.annotate("PANT_D 1.75 – kousek filamentu\njako čep", (49, 7), (36, 13), arrowprops=dict(arrowstyle="->"), fontsize=9)
ax.annotate("háček zacvakne pod hranu\nspodní lišty (ZAPADKA)", (5, 3), (-2, 11), arrowprops=dict(arrowstyle="->", color="#c00"), fontsize=9, color="#c00")
ax.set_xlim(-4, 58); ax.set_ylim(-3, 16)
ax = axs[1]; base(ax, "Otevřeno – drží nahoře")
c = np.array([49, 7]); a = np.radians(-110)
R = np.array([[np.cos(a), -np.sin(a)], [np.sin(a), np.cos(a)]])
pts = np.array([[1, 5], [49, 5], [49, 7], [1, 7]]) - c
ax.add_patch(Polygon(pts @ R.T + c, fc="#999", ec="k"))
ax.add_patch(Circle(c, 1.0, fc="w", ec="k")); ax.add_patch(Circle(c, 0.87, fc="#e8c547", ec="none"))
ax.annotate("plochá vačka na oku pantu\nzapadne o zarážku (OTEVRENO 110°)", (49.5, 8.5), (53, 30), arrowprops=dict(arrowstyle="->", color="#c00"), fontsize=9, color="#c00")
ax.text(8, 10, "na displej a tlačítka\nje volný přístup", fontsize=9)
ax.set_xlim(-4, 75); ax.set_ylim(-3, 52)
fig.tight_layout(); fig.savefig("navrh_flip.png", dpi=110)
