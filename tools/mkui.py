"""Pack web pages into ui.h: python3 mkui.py out.h NAME=file.html [NAME=file.html ...]"""
import sys
out = sys.argv[1]
parts = ['// Vygenerovano z web/*.html - webove stranky ovladace\n#pragma once\n#include <pgmspace.h>\n']
for arg in sys.argv[2:]:
    name, path = arg.split('=', 1)
    html = open(path, encoding='utf-8').read()
    assert ')rawliteral' not in html
    parts.append(f'const char {name}[] PROGMEM = R"rawliteral(' + html + ')rawliteral";\n')
open(out, 'w', encoding='utf-8').write(''.join(parts))
