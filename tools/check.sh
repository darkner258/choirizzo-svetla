#!/usr/bin/env bash
# Kontrola bez desky: vygeneruje ui.h z web/*.html, spustí testy enginu
# a ověří syntaxi firmwaru proti stubům Arduino knihoven.
set -euo pipefail
cd "$(dirname "$0")/.."
python3 tools/mkui.py svetla/ui.h INDEX_HTML=svetla/web/index.html EDIT_HTML=svetla/web/upravit.html NAHLED_HTML=svetla/web/nahled.html
g++ -std=c++17 -O1 -o tools/test_engine tools/test_engine.cpp && tools/test_engine | tail -1
[ -f svetla/secrets.h ] || cp svetla/secrets.example.h svetla/secrets.h
cp svetla/svetla.ino /tmp/svetla_check.cpp
g++ -std=gnu++17 -fsyntax-only -Itools/stubs -Isvetla -include Arduino.h /tmp/svetla_check.cpp && echo "firmware: syntaxe OK"
