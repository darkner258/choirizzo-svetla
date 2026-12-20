import sys, generate as g
sys.path.insert(0, "/root/.claude/skills/synced/79c5e80a-331e-44b7-a9d1-71097ae23878_6d210a85-17a6-47d9-9b91-1c5b14c64f93/3d-print-design/scripts")
from bambu3mf import write_3mf
m = {n: g.to_mesh(f()) for n, f in [("r", g.ramecek), ("v", g.vicko)] + g.TESTY}
write_3mf("Krytka_flip.3mf",
    [[("Frame 1", m["r"], 1), ("Test hinge lid", m["test_pant_vicko"], 1), ("Test latch lid", m["test_zapadka_vicko"], 1)],
     [(f"Frame {i+2}", m["r"], 1) for i in range(3)],
     [(f"Lid {i+1}", m["v"], 1) for i in range(4)]],
    plate_names=["1 Frame + test lid strips - PETG", "2 Frames x3 - PETG", "3 Lids x4 - PETG"],
    info={"Title": "PAR display cover - flip up", "Designer": "Jakub + Claude",
          "Description": "Frame stuck around the display, lid hinges on two printed diamond pins that snap into the frame eyes (spread the frame sides to fit). Sprung latch wall holds it closed, stop holds it open at about 104 degrees. Print flat, no supports. Plate 1 is a real frame plus lid test strips for the hinge and the latch."})
print("ok")
