#!/usr/bin/env bash
# Aktualizace krabičky z terminálu (Mac):
#   ./ota.sh          stáhne novou verzi z GitHubu, přeloží a nahraje přes WiFi
#   ./ota.sh usb      totéž, ale nahraje přes USB (první nahrání / záchrana)
#
# Jednorázově: brew install arduino-cli   (použije ESP32 core z Arduino IDE)
#              cp svetla/secrets.example.h svetla/secrets.h  a doplnit WiFi
set -euo pipefail
cd "$(dirname "$0")"

HOST="${SVETLA_HOST:-svetla.local}"          # nebo IP, např. SVETLA_HOST=192.168.4.50 ./ota.sh
OTA_PASS="${SVETLA_OTA_PASS:-svetla1234}"    # OTA_PASS ze svetla.ino
# Musí odpovídat nastavení desky v Arduino IDE (Tools): ESP32S3 Dev Module,
# USB CDC On Boot Enabled, Flash 4MB, Partition Scheme Minimal SPIFFS (OTA)
FQBN="${SVETLA_FQBN:-esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=4M,PartitionScheme=min_spiffs}"

[ -f svetla/secrets.h ] || { echo "Chybí svetla/secrets.h – zkopíruj svetla/secrets.example.h a doplň WiFi."; exit 1; }
command -v arduino-cli >/dev/null || { echo "Chybí arduino-cli: brew install arduino-cli"; exit 1; }

git pull --ff-only
arduino-cli compile --fqbn "$FQBN" --output-dir build svetla

if [ "${1:-}" = "usb" ]; then
  PORT="${SVETLA_PORT:-$(ls /dev/cu.usbmodem* 2>/dev/null | head -1)}"
  [ -n "$PORT" ] || { echo "Deska na USB nenalezena."; exit 1; }
  arduino-cli upload -p "$PORT" --fqbn "$FQBN" --input-dir build svetla
else
  ESPOTA="$(ls "$HOME"/Library/Arduino15/packages/esp32/hardware/esp32/*/tools/espota.py 2>/dev/null | sort -V | tail -1)"
  [ -n "$ESPOTA" ] || { echo "Nenalezen espota.py (součást ESP32 core v Arduino IDE)."; exit 1; }
  echo "Nahrávám do $HOST … (světla během nahrávání zhasnou)"
  python3 "$ESPOTA" -i "$HOST" -p 3232 -a "$OTA_PASS" -f build/svetla.ino.bin
fi
echo "Hotovo."
