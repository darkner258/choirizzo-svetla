// Zkopíruj jako secrets.h a doplň. secrets.h je v .gitignore, do GitHubu se nedostane.
// Při prvním startu se údaje uloží do paměti ESP; firmware stažený z GitHubu
// (sestavený bez secrets) je pak použije.
#pragma once
const char* WIFI_SSID = "NAZEV_SITE";        // musí jet na 2,4 GHz
const char* WIFI_PASS = "HESLO_SITE";
#define OTA_PASSWORD "ZMEN_ME"               // heslo pro nahrávání přes WiFi (ota.sh ho čte odsud)
#define AP_PASSWORD  "ZMEN_ME_8_ZNAKU"       // heslo záložní sítě BandLights, min. 8 znaků
