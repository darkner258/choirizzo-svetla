import sys, generate as g
sys.path.insert(0, "/root/.claude/skills/synced/79c5e80a-331e-44b7-a9d1-71097ae23878_6d210a85-17a6-47d9-9b91-1c5b14c64f93/3d-print-design/scripts")
from bambu3mf import write_3mf
m = {n: g.to_mesh(f()) for n, f in [("r", g.ramecek), ("v", g.vicko), ("tr", g.test_ramecek), ("tv", g.test_vicko)]}
write_3mf("Krytka_displeje.3mf",
    [[("Test frame", m["tr"], 1), ("Test lid", m["tv"], 1)],
     [(f"Frame {i+1}", m["r"], 1) for i in range(4)],
     [(f"Lid {i+1}", m["v"], 1) for i in range(4)]],
    plate_names=["1 Test - PETG", "2 Frames x4 - PETG", "3 Lids x4 - PETG"],
    info={"Title": "PAR display cover", "Designer": "Jakub + Claude",
          "Description": "U frame stuck around the display and buttons on the back of the PAR, lid slides in from the top in 45 degree dovetail grooves. Print flat, no supports. Plate 1 is a fit test."})
print("ok")
