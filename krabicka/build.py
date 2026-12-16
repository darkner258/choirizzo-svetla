import sys, generate as g
sys.path.insert(0, "/root/.claude/skills/synced/79c5e80a-331e-44b7-a9d1-71097ae23878_6d210a85-17a6-47d9-9b91-1c5b14c64f93/3d-print-design/scripts")
from bambu3mf import write_3mf
parts = {"test_xlr": g.test_xlr(), "test_usb": g.test_usb(), "vanicka": g.vanicka(), "vicko": g.vicko()}
meshes = {}
for n, p in parts.items():
    assert len(p.decompose()) == 1, n
    t = g.to_mesh(p); t.export(f"{n}.stl"); meshes[n] = t
    e = t.bounds[1] - t.bounds[0]
    print(f"{n}: {t.volume/1000:.1f} cm3 ~{t.volume/1000*1.27:.0f} g PETG, {e[0]:.1f} x {e[1]:.1f} x {e[2]:.1f} mm")
write_3mf("DMX_krabicka.3mf",
    [[("XLR test", meshes["test_xlr"], 1), ("USB test", meshes["test_usb"], 1)],
     [("Box", meshes["vanicka"], 1)],
     [("Lid", meshes["vicko"], 1)]],
    plate_names=["1 Tests - PETG", "2 Box - PETG", "3 Lid - PETG"],
    info={"Title": "DMX controller box", "Designer": "Jakub + Claude",
          "Description": "ESP32-S3-Zero + MAX485 module + Neutrik NC3FD-LX. Plate 1 = fit tests (XLR wall, panel USB-C socket hole). Box prints upright, no supports. Lid flat. 4x 2.9x9.5 self-tapping into box posts, M3x10 + nuts for XLR, panel USB-C socket TG-USBC-P1 with its nut."})
print("3mf ok")

# ---- meshes.js pro 3D náhled ----
import json, numpy as np
def jm(t):
    return {"v": np.round(t.vertices, 2).flatten().tolist(), "f": t.faces.flatten().tolist()}
ex, ey = g.esp_origin(); rx, ry = g.rs_origin()
params = {k: getattr(g, k) for k in ["IN_L","IN_W","IN_H","WALL","FLOOR","LID","OUT_L","OUT_W","BOX_H","XLR_HOLE","XLR_SCREW_DX","XLR_SCREW_DZ","XLR_Z","ESP_L","ESP_W","ESP_BACK","USB_PANEL_D","USB_PANEL_Z","RS_L","RS_W","RS_X","POST_D"]}
params.update({"esp_x": ex, "esp_y": ey, "rs_x": rx, "rs_y": ry})
model = {"params": params, "parts": {"vanicka": jm(meshes["vanicka"]), "vicko": jm(meshes["vicko"])},
         "stats": {n: {"cm3": round(meshes[n].volume/1000, 1), "g": round(meshes[n].volume/1000*1.27), "size": [round(x,1) for x in (meshes[n].bounds[1]-meshes[n].bounds[0])]} for n in meshes}}
open("meshes.js", "w").write("window.MODEL=" + json.dumps(model, separators=(",", ":")) + ";")
print("meshes.js", len(open("meshes.js").read())//1024, "KB")
