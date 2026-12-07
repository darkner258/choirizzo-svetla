# Choirizzo – světla

DMX ovladač pro backdrop světla kapely: ESP32-S3 Zero + MAX485 → 4× Light4Me PAR RGBW 18x10W (režim 8CH, adresy d001, d009, d017, d025). Ovládá se z iPadu přes web, notebook na koncertě není potřeba.

| Adresa | K čemu |
|---|---|
| http://svetla.local | ovládání: skladby, nálady, efekty, jas, tempo, strobo, blackout |
| http://svetla.local/upravit | úpravy nálad, efektů, repertoáru a setlistu |
| http://svetla.local/nahled | náhled barev na zdi |

## Soubory

- `svetla/svetla.ino` – firmware (WiFi, web, DMX, Art-Net vstup, OTA)
- `svetla/engine.h` – výpočet barev, efektů a načítání nastavení
- `svetla/ws.h` – WebSocket na portu 81: příkazy z boardu a stav/DMX pro náhled bez čekání
- `svetla/nastaveni.h` – výchozí nálady, efekty, skladby a setlist (načte se tlačítkem Výchozí)
- `svetla/web/*.html` – stránky; `svetla/ui.h` se z nich generuje (`tools/check.sh`)
- `svetla/secrets.h` – WiFi kapely, **není v gitu**, vzor `secrets.example.h`
- `ota.sh` – aktualizace z terminálu
- `tools/` – testy enginu a kontrola syntaxe bez desky

## Aktualizace z terminálu

Jednou: `brew install arduino-cli` a `cp svetla/secrets.example.h svetla/secrets.h` (doplnit WiFi). Poprvé nahrát přes USB s Partition Scheme Minimal SPIFFS.

```
./ota.sh        # git pull + překlad + nahrání přes WiFi na svetla.local
./ota.sh usb    # totéž přes USB
```

Nastavení v krabičce (nálady, skladby…) aktualizace nepřepíše.
