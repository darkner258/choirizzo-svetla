// =====================================================================
//  Světla – samostatný ovladač DMX pro Waveshare ESP32-S3-Zero
// ---------------------------------------------------------------------
//  http://svetla.local          ovládání (iPad/mobil)
//  http://svetla.local/upravit  úprava nálad a efektů (ukládá se do ESP)
//  http://svetla.local/nahled   náhled skutečného výstupu na zdi
//
//  - Art-Net (QLC+) má přednost: když chodí Art-Net, ESP ho jen přeposílá
//  - DMX výstup: UART1 na GP5 -> MAX485 DI (DE+RE na 5 V)
//  - Onboard RGB LED (GP21) ukazuje výstup světla 1
//
//  Arduino IDE: deska "ESP32S3 Dev Module", USB CDC On Boot: Enabled
//  Žádné externí knihovny nejsou potřeba.
// =====================================================================

#include <WiFi.h>
#include <WiFiUdp.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <ArduinoOTA.h>
#include <Preferences.h>
#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <WiFiClientSecure.h>
#include <math.h>
#include "engine.h"
#include "ui.h"
#include "ws.h"

// ---------- Verze a tajné údaje ----------
#if __has_include("version.h")
#include "version.h"                         // FW_VERSION – generuje ota.sh / GitHub Actions
#endif
#ifndef FW_VERSION
#define FW_VERSION "dev"
#endif

// WiFi a hesla jsou v secrets.h (mimo git, vzor v secrets.example.h). Při prvním startu
// se uloží do paměti ESP, takže veřejně sestavený firmware z GitHubu (s prázdnými
// secrets) je pak převezme a hesla nikde ve veřejném souboru nejsou.
#include "secrets.h"
#ifndef OTA_PASSWORD
#define OTA_PASSWORD ""
#endif
#ifndef AP_PASSWORD
#define AP_PASSWORD ""
#endif
const char* LEGACY_PASS = "svetla1234";      // původní heslo, jen když žádné jiné není
String wifiSsid, wifiPass, otaPass, apPass;

// Aktualizace firmware tlačítkem v Úpravách (stahuje poslední build z GitHubu)
const char* FW_BASE_URL = "https://github.com/darkner258/choirizzo-svetla/releases/download/latest/";

const bool  USE_STATIC_IP = false;           // na kapelní WiFi doporučeno true
IPAddress   STATIC_IP(192, 168, 1, 50);
IPAddress   GATEWAY  (192, 168, 1, 1);
IPAddress   SUBNET   (255, 255, 255, 0);

const char* HOSTNAME = "svetla";             // -> http://svetla.local

// ---------- Záložní AP (když WiFi nenajde) ----------
const char* AP_SSID = "BandLights";
const uint32_t WIFI_TIMEOUT_MS = 20000;

// ---------- Světla ----------
const int NUM_FIXTURES  = 4;                 // Light4Me PAR RGBW 18x10W, režim 8CH
const int FIX_CHANNELS  = 8;                 // 1 dim, 2 R, 3 G, 4 B, 5 W, 6 strobo, 7 funkce, 8 rychlost
const int START_ADDRESS = 1;                 // světlo 1 = d001, 2 = d009, 3 = d017, 4 = d025
const uint8_t STROBE_VALUE = 200;            // rychlost strobo (kanál 6) při podržení tlačítka
const uint32_t FADE_MS  = 700;               // prolnutí při přepnutí na pevnou barvu

// ---------- Art-Net / DMX ----------
const uint16_t ARTNET_PORT     = 6454;
const uint16_t ARTNET_UNIVERSE = 0;          // QLC+ Universe 1
const uint32_t ARTNET_HOLD_MS  = 3000;       // jak dlouho po posledním paketu má Art-Net přednost
const int      DMX_TX_PIN = 5;               // GP5 -> MAX485 DI
const int      LED_PIN    = 21;              // onboard WS2812
const uint32_t FRAME_US   = 25000;           // 40 snímků DMX za sekundu

// =====================================================================

WiFiUDP     udp;
WebServer   server(80);
Preferences prefs;

uint8_t dmx[513];                            // [0] = start code, [1..512] kanály
uint8_t artDmx[513];
uint8_t outDmx[513];                         // co skutečně odešlo (pro náhled)
uint8_t pkt[600];
uint32_t lastArtnetMs = 0;
bool apMode = false;

// ---------- stav ovladače ----------
Config   cfg;
String   cfgText;
uint32_t cfgVersion = 0;

int      look        = -1;                   // -1 = nic, 0.. nálady, 100.. efekty
int      song        = -1;                   // vybraná skladba (-1 = žádná, board ukazuje vše)
uint8_t  brightness  = 255;                  // cílový jas z webu
int      identFix    = -1;                    // „Najdi světla“: rozsvítí jen toto světlo (0..)
uint32_t identUntil  = 0;
float    brightOut   = 255.0f;               // jas posílaný do světel (plynule dojíždí k cíli)
uint32_t lastRenderMs = 0;
const float BRIGHT_SMOOTH_MS = 90.0f;
const bool  HIRES_DIM = true;                // jemnější přechody: intenzitu nese master dimmer (CH1), barvy poměr        // časová konstanta dojezdu jasu (posuvník bez schodů)
bool     blackout    = false;
bool     strobeOn    = false;
uint32_t strobeSeenMs = 0;                   // keep-alive z webu (pojistka proti zaseknutí)

double   bpm         = 120.0;
uint32_t beatEpochMs = 0;                    // čas doby 0

RGBW     current[NUM_FIXTURES];              // poslední vykreslená barva (bez jasu)
RGBW     fadeFrom[NUM_FIXTURES];
bool     frameNow    = false;                // poslat DMX hned (po příkazu z webu), ne až v dalším taktu
double   fxOrigin    = 0;
float    fxSpeed     = 1.0f;                 // rychlost efektů (0,25× … 2×), tempo se nemění                    // doba, od které efekt počítá kroky (start efektu)
uint32_t fadeStartMs = 0;
uint32_t fadeLenMs   = 0;

// =====================================================================
//  Pomocné funkce
// =====================================================================

// Onboard LED na Waveshare ESP32-S3-Zero má prohozenou červenou a zelenou
// oproti tomu, co čeká rgbLedWrite -> R a G se tu prohazují.
// Týká se jen náhledové LED, DMX výstup do světel to neovlivňuje.
void setLed(uint8_t r, uint8_t g, uint8_t b) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  rgbLedWrite(LED_PIN, g, r, b);
#else
  neopixelWrite(LED_PIN, g, r, b);
#endif
}

double beatLenMs() { return 60000.0 / bpm; }
double beatsNow(uint32_t now) { return (double)(int32_t)(now - beatEpochMs) / beatLenMs(); }

void setBpm(double newBpm, uint32_t now) {
  newBpm = constrain(newBpm, 30.0, 300.0);
  double b = beatsNow(now);                  // zachovat pozici v rytmu
  bpm = newBpm;
  beatEpochMs = now - (uint32_t)(b * beatLenMs());
}

void alignBeat(uint32_t now) {               // TAP = teď je začátek doby
  double b = floor(beatsNow(now) + 0.5);
  beatEpochMs = now - (uint32_t)(b * beatLenMs());
}

// Změna rychlosti bez skoku: efekt zůstane na stejném místě, jen dál běží jinak rychle
void setSpeed(float s, uint32_t now) {
  if (!(s >= 0.1f && s <= 8.0f)) return;
  double b = beatsNow(now);
  double pos = (b - fxOrigin) * fxSpeed;
  fxSpeed = s;
  fxOrigin = b - pos / fxSpeed;
}

// fade: -1 = podle pravidla (nálady a prolínací efekty prolnout, střihové
// efekty okamžitě), 0 = okamžitě, 1 = prolnout – nastavuje se u části skladby
void startLook(int id, uint32_t now, int fade = -1) {
  for (int i = 0; i < NUM_FIXTURES; i++) fadeFrom[i] = current[i];
  fadeStartMs = now;
  bool f = fade < 0 ? fadesIn(cfg, id) : fade > 0;
  fadeLenMs = f ? FADE_MS : 0;
  look = id;
  // efekt začíná vždy svým prvním krokem (Zaplňování tmou, střih první barvou…),
  // počátek se zaokrouhlí na celý krok, takže zůstane v rytmu dob
  if (isEffectId(cfg, id)) {
    double step = cfg.fx[id - EFFECT_ID_BASE].step;
    fxOrigin = step > 0 ? floor(beatsNow(now) * fxSpeed / step) * step / fxSpeed : 0;
  }
}

// =====================================================================
//  Konfigurace (uložená v NVS)
// =====================================================================

bool applyConfig(const String& text, String& err) {
  char e[96] = "";
  if (!parseConfig(text.c_str(), cfg, e, sizeof(e))) { err = e; return false; }
  cfgText = text;
  cfgVersion++;
  if (!isLookId(cfg, look) && !isEffectId(cfg, look)) look = -1;
  if (song >= cfg.nSongs) song = -1;
  return true;
}

// Konfigurace se ukládá jako blob "cfgb" (NVS řetězec má limit 4000 bajtů,
// se setlistem by nestačil). Starší verze ukládala řetězec "cfg" – ten se
// načte jako záloha a při dalším uložení se smaže.
String readSavedConfig() {
  size_t n = prefs.getBytesLength("cfgb");
  if (n > 0 && n <= (size_t)MAX_CONFIG_TEXT) {
    static char buf[MAX_CONFIG_TEXT + 1];
    prefs.getBytes("cfgb", buf, n);
    buf[n] = 0;
    return String(buf);
  }
  if (prefs.isKey("cfg")) return prefs.getString("cfg", "");
  return String();
}

bool writeSavedConfig(const String& text) {
  if (prefs.putBytes("cfgb", text.c_str(), text.length()) != text.length()) return false;
  if (prefs.isKey("cfg")) prefs.remove("cfg");
  return true;
}

void loadConfig() {
  prefs.begin("svetla", false);
  String saved = readSavedConfig();
  String err;
  if (saved.length() == 0 || !applyConfig(saved, err)) {
    if (saved.length()) Serial.printf("Ulozena konfigurace je vadna (%s) -> vychozi\n", err.c_str());
    applyConfig(String(DEFAULT_CONFIG), err);
  }
}

// =====================================================================
//  Engine
// =====================================================================

void renderEngine(uint32_t now) {
  float t = (fadeLenMs == 0) ? 1.0f
          : constrain((float)(now - fadeStartMs) / fadeLenMs, 0.0f, 1.0f);
  double beats = beatsNow(now);
  uint32_t dt = lastRenderMs ? now - lastRenderMs : 0;
  lastRenderMs = now;
  float k = dt >= 1 ? 1.0f - expf(-(float)dt / BRIGHT_SMOOTH_MS) : 0.0f;
  brightOut += ((float)brightness - brightOut) * k;
  if (fabsf(brightOut - brightness) < 0.5f) brightOut = brightness;
  uint8_t dim = (uint8_t)lroundf(brightOut);

  for (int i = 0; i < NUM_FIXTURES; i++) {
    current[i] = mixRGBW(fadeFrom[i], targetColor(cfg, look, fixturePos(cfg, i, NUM_FIXTURES), NUM_FIXTURES,
                                                  (beats - fxOrigin) * fxSpeed), t);

    int base = START_ADDRESS + i * FIX_CHANNELS;    // index do dmx[]
    if (base + FIX_CHANNELS - 1 > 512) break;
    RGBW c = current[i];
    if (identFix >= 0) c = (i == identFix) ? RGBW{0, 0, 0, 255} : RGBW_BLACK;   // „Najdi světla“
    uint8_t strobe = 0;
    if (strobeOn) { c = {0, 0, 0, 255}; strobe = STROBE_VALUE; }

    if (HIRES_DIM) {
      // Výstup světla = master/255 * barva. Master nastavíme co nejníž (těsně nad nejsilnější
      // barvou) a barvy roztáhneme nahoru: dvě 8bitová čísla dohromady dají jemnější kroky
      // než jedno, takže pomalé přechody a tmavé odstíny neskáčou po schodech.
      float s = brightOut / 255.0f;
      float T[4] = { constrain(c.r, 0.0f, 255.0f) * s, constrain(c.g, 0.0f, 255.0f) * s,
                     constrain(c.b, 0.0f, 255.0f) * s, constrain(c.w, 0.0f, 255.0f) * s };
      float peak = fmaxf(fmaxf(T[0], T[1]), fmaxf(T[2], T[3]));
      if (peak < 0.05f) {
        for (int k = 0; k < 5; k++) dmx[base + k] = 0;
      } else {
        float m = ceilf(peak);
        if (m > 255.0f) m = 255.0f;
        dmx[base + 0] = (uint8_t)m;
        for (int k = 0; k < 4; k++) dmx[base + 1 + k] = (uint8_t)lroundf(constrain(T[k] * 255.0f / m, 0.0f, 255.0f));
      }
    } else {
      dmx[base + 0] = dim;
      dmx[base + 1] = (uint8_t)constrain(c.r, 0.0f, 255.0f);
      dmx[base + 2] = (uint8_t)constrain(c.g, 0.0f, 255.0f);
      dmx[base + 3] = (uint8_t)constrain(c.b, 0.0f, 255.0f);
      dmx[base + 4] = (uint8_t)constrain(c.w, 0.0f, 255.0f);
    }
    dmx[base + 5] = strobe;
    dmx[base + 6] = 0;                       // funkce: běžné DMX řízení
    dmx[base + 7] = 0;
  }
}

// =====================================================================
//  DMX výstup (neblokující: data odchází z bufferu na pozadí)
// =====================================================================

// BREAK (>=88 us) + MAB + start code + 512 kanálů
// Break = odeslání 0x00 při 83 333 baud (9 bitů x 12 us = 108 us low)
void sendDmxFrame() {
  Serial1.flush();                           // dokončit předchozí snímek (obvykle už hotovo)
  Serial1.updateBaudRate(83333);
  Serial1.write((uint8_t)0x00);
  Serial1.flush();                           // ~0,13 ms
  Serial1.updateBaudRate(250000);
  Serial1.write(dmx, sizeof(dmx));           // do TX bufferu, vrací se hned
}

void updateLed() {
  int b = START_ADDRESS;                     // světlo 1
  uint16_t dim = outDmx[b];
  uint16_t r = min(255, outDmx[b + 1] + outDmx[b + 4]);
  uint16_t g = min(255, outDmx[b + 2] + outDmx[b + 4]);
  uint16_t bl = min(255, outDmx[b + 3] + outDmx[b + 4]);
  setLed((r * dim) / 1020, (g * dim) / 1020, (bl * dim) / 1020);
}

// =====================================================================
//  Art-Net vstup
// =====================================================================

void handleArtnet() {
  int len;
  while ((len = udp.parsePacket()) > 0) {
    int n = udp.read(pkt, sizeof(pkt));
    if (n < 18 || memcmp(pkt, "Art-Net", 8) != 0) continue;
    uint16_t opcode = pkt[8] | (pkt[9] << 8);
    if (opcode != 0x5000) continue;          // jen ArtDMX
    uint16_t universe = pkt[14] | (pkt[15] << 8);
    uint16_t dataLen  = (pkt[16] << 8) | pkt[17];
    if (universe != ARTNET_UNIVERSE || dataLen > 512 || n < 18 + dataLen) continue;
    memcpy(&artDmx[1], &pkt[18], dataLen);
    lastArtnetMs = millis();
  }
}

bool artnetActive() { return lastArtnetMs != 0 && millis() - lastArtnetMs < ARTNET_HOLD_MS; }

// =====================================================================
//  Web
// =====================================================================

void sendPage(const char* html) {
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, "text/html; charset=utf-8", html);
}

// Pořadí světel zleva jako "2,1,3,4" (pro náhled)
const char* orderStr() {
  static char s[4 * MAX_ORDER];
  int n = 0;
  for (int p = 0; p < NUM_FIXTURES; p++)
    for (int i = 0; i < NUM_FIXTURES; i++)
      if (fixturePos(cfg, i, NUM_FIXTURES) == p) n += snprintf(s + n, sizeof(s) - n, "%s%d", p ? "," : "", i + 1);
  s[n] = 0;
  return s;
}

int stateJson(char* buf, size_t size) {
  uint32_t now = millis();
  double len = beatLenMs();
  double ph = fmod((double)(int32_t)(now - beatEpochMs), len);
  if (ph < 0) ph += len;
  return snprintf(buf, size,
    "{\"look\":%d,\"song\":%d,\"speed\":%.2f,\"bpm\":%.2f,\"beatMs\":%d,\"bright\":%u,\"blackout\":%d,\"strobe\":%d,"
    "\"src\":\"%s\",\"rssi\":%d,\"fx\":%d,\"ch\":%d,\"addr\":%d,\"cfg\":%lu,\"order\":\"%s\",\"ident\":%d}",
    look, song, fxSpeed, bpm, (int)ph, brightness, blackout ? 1 : 0, strobeOn ? 1 : 0,
    artnetActive() ? "artnet" : "esp", apMode ? 0 : (int)WiFi.RSSI(),
    NUM_FIXTURES, FIX_CHANNELS, START_ADDRESS, (unsigned long)cfgVersion, orderStr(), identFix);
}

void handleState() {
  char buf[400];
  stateJson(buf, sizeof(buf));
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", buf);
}

// Výstup světel jako hex: NUM_FIXTURES x FIX_CHANNELS bajtů (po blackoutu)
int dmxHex(char* buf) {
  static const char HEX_CHARS[] = "0123456789abcdef";
  const int n = NUM_FIXTURES * FIX_CHANNELS;
  int count = min(n, 512 - (START_ADDRESS - 1));
  for (int i = 0; i < count; i++) {
    uint8_t v = outDmx[START_ADDRESS + i];
    buf[2 * i] = HEX_CHARS[v >> 4];
    buf[2 * i + 1] = HEX_CHARS[v & 15];
  }
  buf[2 * count] = 0;
  return 2 * count;
}

void handleDmx() {
  char buf[2 * 512 + 1];
  dmxHex(buf);
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain", buf);
}

void handleConfigGet() {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain; charset=utf-8", cfgText);
}

void handleConfigPost() {
  String err;
  if (server.hasArg("reset")) {
    prefs.remove("cfg");
    prefs.remove("cfgb");
    applyConfig(String(DEFAULT_CONFIG), err);
    server.send(200, "text/plain", "ok");
    return;
  }
  String body = server.arg("plain");
  if (!applyConfig(body, err)) { server.send(400, "text/plain; charset=utf-8", err); return; }
  if (!writeSavedConfig(body)) { server.send(500, "text/plain", "ulozeni selhalo"); return; }
  server.send(200, "text/plain", "ok");
}

// Hodnota z "c=look&v=101&f=0" (hodnoty jsou jen čísla a krátká slova, bez kódování)
bool qget(const String& q, const char* key, String& out) {
  String k = String(key) + "=";
  int start = 0;
  while (start < (int)q.length()) {
    int amp = q.indexOf('&', start);
    if (amp < 0) amp = q.length();
    if (q.startsWith(k, start)) { out = q.substring(start + k.length(), amp); return true; }
    start = amp + 1;
  }
  return false;
}

// Společné pro HTTP (/cmd?…) i WebSocket. false = neznámý příkaz.
bool applyCmd(const String& q) {
  uint32_t now = millis();
  frameNow = true;
  String c, v, a;
  qget(q, "c", c);
  qget(q, "v", v);

  if (c == "look") {
    int id = v.toInt();
    int fade = qget(q, "f", a) ? a.toInt() : -1;
    if (id >= 0 && qget(q, "b", a)) {        // část skladby s vlastním tempem:
      setBpm(a.toFloat(), now);              // nové tempo a stisk = začátek doby
      alignBeat(now);
    }
    if (id == -1 || isLookId(cfg, id) || isEffectId(cfg, id)) startLook(id, now, id == -1 ? -1 : fade);
  } else if (c == "ident") {                 // „Najdi světla“: jedno světlo bíle na 4 s, -1 = konec
    int k = v.toInt();
    identFix = (k >= 0 && k < NUM_FIXTURES) ? k : -1;
    identUntil = now + 4000;
  } else if (c == "stop") {                  // okamžitě tma, bez prolnutí
    look = -1;
    for (int i = 0; i < NUM_FIXTURES; i++) { current[i] = RGBW_BLACK; fadeFrom[i] = RGBW_BLACK; }
    fadeLenMs = 0;
    strobeOn = false;
  } else if (c == "bright") {
    brightness = (uint8_t)constrain(v.toInt(), 0, 255);
  } else if (c == "blackout") {
    blackout = v.toInt() != 0;
  } else if (c == "strobe") {
    strobeOn = v.toInt() != 0;
    strobeSeenMs = now;
  } else if (c == "song") {                  // vybrat skladbu: nastaví její tempo, světla nemění
    int id = v.toInt();
    setSpeed(1.0f, now);                     // nová skladba = normální rychlost
    if (id >= 0 && id < cfg.nSongs) {
      song = id;
      if (cfg.songs[id].bpm > 0) setBpm(cfg.songs[id].bpm, now);
    } else {
      song = -1;
    }
  } else if (c == "speed") {                 // rychlost efektů; efekt pokračuje plynule
    setSpeed(v.toFloat(), now);
  } else if (c == "bpm") {
    setBpm(v.toFloat(), now);
  } else if (c == "tap") {
    if (qget(q, "bpm", a)) setBpm(a.toFloat(), now);
    alignBeat(now);
  } else {
    return false;
  }
  return true;
}

void handleCmd() {
  String q;
  for (int i = 0; i < server.args(); i++) q += server.argName(i) + "=" + server.arg(i) + "&";
  if (applyCmd(q)) server.send(204);
  else server.send(400, "text/plain", "unknown command");
}

// ---------- WebSocket (port 81): rychlé příkazy, stav a DMX pro náhled ----------
MiniWs ws(81);
const uint8_t WS_SUB_DMX = 1;

void pushState() {
  char buf[410] = "S:";
  int n = stateJson(buf + 2, sizeof(buf) - 2);
  ws.sendAll(buf, 2 + n);
}

void onWsMessage(int client, const char* msg, size_t len) {
  if (len == 1 && msg[0] == 'p') return;                       // keep-alive
  if (!strcmp(msg, "sub=dmx")) { ws.flags(client) |= WS_SUB_DMX; return; }
  if (applyCmd(String(msg))) pushState();                      // hned potvrdit novým stavem
}

// =====================================================================
//  WiFi
// =====================================================================

bool connectStation() {
  WiFi.setHostname(HOSTNAME);
  WiFi.mode(WIFI_STA);
  if (USE_STATIC_IP) WiFi.config(STATIC_IP, GATEWAY, SUBNET);
  if (wifiSsid.length() == 0) { Serial.println("WiFi neni nastavena (secrets.h)"); return false; }
  WiFi.begin(wifiSsid.c_str(), wifiPass.c_str());

  Serial.printf("Pripojuji k %s", wifiSsid.c_str());
  uint32_t t0 = millis();
  bool blink = false;
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < WIFI_TIMEOUT_MS) {
    blink = !blink;
    setLed(blink ? 10 : 0, blink ? 6 : 0, 0);  // bliká žlutě = připojuje se
    Serial.print(".");
    delay(250);
  }
  Serial.println();
  return WiFi.status() == WL_CONNECTED;
}

// =====================================================================

// Nahrávání firmware přes WiFi: Arduino IDE → Tools → Port → „svetla at …“.
// Během nahrávání krabička neposílá DMX – světla nejdřív zhasnou.
void setupOta() {
  ArduinoOTA.setHostname(HOSTNAME);
  ArduinoOTA.setPassword(otaPass.c_str());
  ArduinoOTA.setMdnsEnabled(false);          // mDNS už běží, jen ohlásíme OTA službu
  MDNS.enableArduino(3232, true);
  ArduinoOTA.onStart([]() {
    memset(dmx, 0, sizeof(dmx));             // tma, ať nic nezamrzne rozsvícené
    for (int i = 0; i < 3; i++) { sendDmxFrame(); delay(30); }
    setLed(10, 0, 10);                       // fialová = nahrává se firmware
    Serial.println("OTA: start");
  });
  ArduinoOTA.onProgress([](unsigned int done, unsigned int total) {
    setLed((done / 4096) % 2 ? 10 : 0, 0, (done / 4096) % 2 ? 10 : 0);   // bliká fialově
  });
  ArduinoOTA.onEnd([]() { setLed(0, 10, 0); Serial.println("OTA: hotovo, restart"); });
  ArduinoOTA.onError([](ota_error_t e) { setLed(10, 0, 0); Serial.printf("OTA chyba %u\n", e); });
  ArduinoOTA.begin();
}

// Údaje přeložené ze secrets.h mají přednost a uloží se; prázdné se doplní z paměti.
void loadNetSecrets() {
  Preferences p;
  p.begin("net", false);
  auto pick = [&](const char* key, const char* built, const char* fallback) -> String {
    String stored = p.getString(key, "");
    if (strlen(built)) {
      if (stored != built) p.putString(key, String(built));
      return String(built);
    }
    return stored.length() ? stored : String(fallback);
  };
  wifiSsid = pick("ssid", WIFI_SSID, "");
  wifiPass = pick("pass", WIFI_PASS, "");
  otaPass  = pick("ota",  OTA_PASSWORD, LEGACY_PASS);
  apPass   = pick("ap",   AP_PASSWORD, LEGACY_PASS);
  p.end();
}

// =====================================================================
//  Aktualizace z GitHubu (tlačítko v Úpravách)
// =====================================================================

volatile bool fwUpdateReq = false;
String fwStatus = "";

static String jsonSafe(String s) { s.replace("\\", "/"); s.replace("\"", "'"); s.replace("\n", " "); return s; }

String fetchLatestVersion(String& err) {
  WiFiClientSecure cli;
  cli.setInsecure();                         // GitHub přesměrovává na CDN; obsah ověří kontrola obrazu
  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.setTimeout(8000);
  if (!http.begin(cli, String(FW_BASE_URL) + "version.txt")) { err = "nelze otevřít URL"; return ""; }
  int code = http.GET();
  String v;
  if (code == 200) { v = http.getString(); v.trim(); }
  else err = "GitHub odpověděl " + String(code);
  http.end();
  return v;
}

void handleFwGet() {
  String latest, err;
  if (server.hasArg("check")) {
    if (apMode) err = "krabička není připojená k internetu";
    else latest = fetchLatestVersion(err);
  }
  String j = String("{\"cur\":\"") + FW_VERSION + "\",\"latest\":\"" + jsonSafe(latest) +
             "\",\"err\":\"" + jsonSafe(err) + "\",\"status\":\"" + jsonSafe(fwStatus) + "\"}";
  server.send(200, "application/json", j);
}

void handleFwPost() {
  if (apMode) { server.send(409, "text/plain", "bez internetu"); return; }
  fwStatus = "nahrávám";
  fwUpdateReq = true;                        // samotná aktualizace až v loop(), ať odpověď odejde
  server.send(202, "text/plain", "ok");
}

void runFwUpdate() {
  fwUpdateReq = false;
  delay(200);
  memset(dmx, 0, sizeof(dmx));               // tma, ať nic nezamrzne rozsvícené
  for (int i = 0; i < 3; i++) { sendDmxFrame(); delay(30); }
  setLed(10, 0, 10);
  Serial.println("Aktualizace z GitHubu...");

  WiFiClientSecure cli;
  cli.setInsecure();
  httpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  httpUpdate.rebootOnUpdate(true);
  httpUpdate.onProgress([](int done, int total) {
    setLed((done / 4096) % 2 ? 10 : 0, 0, (done / 4096) % 2 ? 10 : 0);   // bliká fialově
  });
  t_httpUpdate_return r = httpUpdate.update(cli, String(FW_BASE_URL) + "svetla.bin");
  if (r == HTTP_UPDATE_FAILED) {
    fwStatus = "chyba: " + httpUpdate.getLastErrorString();
    Serial.println(fwStatus.c_str());
    setLed(10, 0, 0);
  } else if (r == HTTP_UPDATE_NO_UPDATES) {
    fwStatus = "beze změny";
  }
}

void setup() {
  Serial.begin(115200);
  loadNetSecrets();
  memset(dmx, 0, sizeof(dmx));
  memset(artDmx, 0, sizeof(artDmx));
  memset(outDmx, 0, sizeof(outDmx));
  for (int i = 0; i < NUM_FIXTURES; i++) { current[i] = RGBW_BLACK; fadeFrom[i] = RGBW_BLACK; }

  loadConfig();

  Serial1.setTxBufferSize(1024);             // celý DMX snímek se vejde -> neblokuje
  Serial1.begin(250000, SERIAL_8N2, -1, DMX_TX_PIN);

  if (connectStation()) {
    WiFi.setAutoReconnect(true);
    setLed(0, 10, 0);                        // zelená = připojeno
  } else {
    Serial.println("Sit nenalezena -> zalozni AP");
    WiFi.disconnect(true);
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, apPass.c_str());
    apMode = true;
    setLed(0, 0, 10);                        // modrá = záložní AP
  }
  WiFi.setSleep(false);

  MDNS.begin(HOSTNAME);
  MDNS.addService("http", "tcp", 80);
  setupOta();

  server.on("/",        HTTP_GET,  []() { sendPage(INDEX_HTML); });
  server.on("/upravit", HTTP_GET,  []() { sendPage(EDIT_HTML); });
  server.on("/nahled",  HTTP_GET,  []() { sendPage(NAHLED_HTML); });
  server.on("/state",   HTTP_GET,  handleState);
  server.on("/cmd",     HTTP_GET,  handleCmd);
  server.on("/dmx",     HTTP_GET,  handleDmx);
  server.on("/config",  HTTP_GET,  handleConfigGet);
  server.on("/config",  HTTP_POST, handleConfigPost);
  server.on("/fw",      HTTP_GET,  handleFwGet);
  server.on("/fw",      HTTP_POST, handleFwPost);
  server.onNotFound([]() { server.send(404, "text/plain", "not found"); });
  server.begin();
  ws.begin(onWsMessage);

  udp.begin(ARTNET_PORT);
  beatEpochMs = millis();

  String ip = (apMode ? WiFi.softAPIP() : WiFi.localIP()).toString();
  Serial.printf("Ovladani: http://%s.local  (http://%s)\n", HOSTNAME, ip.c_str());
  Serial.printf("Upravy:   http://%s.local/upravit\n", HOSTNAME);
  Serial.printf("Nahled:   http://%s.local/nahled\n", HOSTNAME);
  Serial.printf("Firmware: %s\n", FW_VERSION);
}

void loop() {
  ArduinoOTA.handle();
  server.handleClient();
  if (fwUpdateReq) runFwUpdate();
  ws.loop();
  handleArtnet();

  uint32_t now = millis();
  if (strobeOn && now - strobeSeenMs > 800) strobeOn = false;   // pojistka
  if (identFix >= 0 && (int32_t)(now - identUntil) > 0) identFix = -1;

  static uint32_t lastFrameUs = 0;
  if (micros() - lastFrameUs >= FRAME_US || frameNow) {
    lastFrameUs = micros();
    frameNow = false;

    if (artnetActive()) memcpy(dmx, artDmx, sizeof(dmx));
    else renderEngine(now);

    dmx[0] = 0;
    // blackout zhasne vše kromě strobo (strobo se drží prstem, má přednost)
    if (blackout && !(strobeOn && !artnetActive())) memset(&dmx[1], 0, 512);

    sendDmxFrame();
    memcpy(outDmx, dmx, sizeof(dmx));
    updateLed();

    static uint32_t lastDmxPush = 0;                           // náhled: ~30 snímků/s
    if (now - lastDmxPush >= 33) {
      lastDmxPush = now;
      char buf[2 + 2 * 512 + 1] = "D:";
      int n = dmxHex(buf + 2);
      ws.sendAll(buf, 2 + n, WS_SUB_DMX);
    }
  }

  static uint32_t lastStatePush = 0;                           // board: stav ~7× za sekundu
  if (now - lastStatePush >= 150) { lastStatePush = now; pushState(); }

  static uint32_t lastLogMs = 0;
  if (now - lastLogMs >= 5000) {
    lastLogMs = now;
    Serial.printf("[%s] %s | look %d | %.1f BPM | jas %u%s%s\n",
                  apMode ? "AP" : WiFi.localIP().toString().c_str(),
                  artnetActive() ? "Art-Net" : "ESP", look, bpm, brightness,
                  blackout ? " | BLACKOUT" : "", strobeOn ? " | STROBO" : "");
  }
}
