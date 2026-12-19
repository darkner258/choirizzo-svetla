// =====================================================================
//  Světla – nálady, efekty a jejich konfigurace (čisté C++, bez Arduina)
// ---------------------------------------------------------------------
//  Konfigurace je text, jeden řádek = jedna položka:
//    L|Název|AAAAAAAA|BBBBBBBB            nálada: barva sudých / lichých světel
//    E|Název|typ|krok|přechod|C1,C2,...   efekt
//    S|Název|BPM|Nálada,Efekt=Popisek,...  skladba: tempo a její nálady/efekty (podle názvu,
//                                          popisek za '=' je nepovinný, na konci může být
//                                          @prolnout / @střih = přechod na tuto část,
//                                          #134 = při přepnutí na část nastavit tempo;
//                                          řádky S až za L a E)
//    P|Název skladby                      setlist: skladba z repertoáru, pořadí = pořadí řádků P
//                                          (řádky P až za řádky S)
//    O|2,1,3,4                            pořadí světel zleva doprava (čísla světel podle
//                                          DMX adresy: 1 = d001, 2 = d009, ...); bez řádku 1,2,3,4
//  Barvy jsou RRGGBBWW hex (R, G, B, bílá). Krok a přechod jsou v dobách.
//  Typy efektů:
//    fade     plynulé prolínání barev (barva drží "krok", přechod trvá "přechod")
//    chase    střih barev po "krok" dobách
//    alt      střídání sudá/lichá světla (2 barvy) po "krok" dobách
//    run      běžící světlo: barva 1 putuje přes světla, ostatní mají barvu 2
//    rainbow  duha, jeden oběh za "krok" dob (barvy se nezadávají)
// =====================================================================
#pragma once
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

struct RGBW { float r, g, b, w; };
#ifndef MAX_ORDER
#define MAX_ORDER 16
#endif

static inline RGBW mixRGBW(const RGBW& a, const RGBW& b, float t) {
  return { a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t,
           a.b + (b.b - a.b) * t, a.w + (b.w - a.w) * t };
}

static inline RGBW hsvColor(float h) {             // h 0..1, plná sytost a jas
  float r, g, b;
  float i = floorf(h * 6.0f), f = h * 6.0f - i;
  switch (((int)i) % 6) {
    case 0: r = 1; g = f; b = 0; break;
    case 1: r = 1 - f; g = 1; b = 0; break;
    case 2: r = 0; g = 1; b = f; break;
    case 3: r = 0; g = 1 - f; b = 1; break;
    case 4: r = f; g = 0; b = 1; break;
    default: r = 1; g = 0; b = 1 - f; break;
  }
  return { r * 255, g * 255, b * 255, 0 };
}

// ---------------------------------------------------------------------
const int MAX_LOOKS   = 16;
const int MAX_EFFECTS = 20;
const int MAX_COLORS  = 8;
const int NAME_LEN    = 64;                        // bajtů vč. nuly (UTF-8)
const int EFFECT_ID_BASE = 100;                    // ID efektu = 100 + pořadí
const int MAX_SONGS   = 60;
const int MAX_PARTS   = 8;
const int LABEL_LEN   = 32;                        // bajtů vč. nuly (UTF-8)
const int MAX_CONFIG_TEXT = 16000;

enum FxType : uint8_t { FX_FADE, FX_CHASE, FX_ALT, FX_RUN, FX_RAINBOW,
                       FX_INOUT, FX_PULSE, FX_PINGPONG, FX_WAVE, FX_CENTER, FX_FILL, FX_COUNT };
static const char* const FX_NAMES[FX_COUNT] = { "fade", "chase", "alt", "run", "rainbow",
                                                "inout", "pulse", "pingpong", "wave", "center", "fill" };

struct LookCfg   { char name[NAME_LEN]; RGBW a, b; };
struct EffectCfg { char name[NAME_LEN]; uint8_t type; float step, fade; uint8_t n; RGBW c[MAX_COLORS]; };

struct SongCfg   { char name[NAME_LEN]; float bpm; uint8_t n; int16_t id[MAX_PARTS]; char label[MAX_PARTS][LABEL_LEN]; };

struct Config {
  LookCfg   looks[MAX_LOOKS];
  int       nLooks = 0;
  EffectCfg fx[MAX_EFFECTS];
  int       nFx = 0;
  SongCfg   songs[MAX_SONGS];
  int       nSongs = 0;
  uint8_t   setlist[MAX_SONGS];                    // indexy do songs[] v pořadí setlistu
  int       nSet = 0;
  uint8_t   order[MAX_ORDER];                      // pozice zleva -> číslo světla (1..)
  int       nOrder = 0;                            // 0 = světla stojí v pořadí adres
};

// Pozice světla i (0..nFix-1) zleva; bez platného řádku O pozice = i.
static inline int fixturePos(const Config& c, int i, int nFix) {
  if (c.nOrder != nFix) return i;
  for (int p = 0; p < nFix; p++) if (c.order[p] == i + 1) return p;
  return i;
}

#include "nastaveni.h"                             // DEFAULT_CONFIG: výchozí nálady, efekty a skladby

static inline bool parseHexColor(const char* s, RGBW& out) {
  if (strlen(s) != 8) return false;
  for (int i = 0; i < 8; i++) {
    char ch = s[i];
    bool ok = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f') || (ch >= 'A' && ch <= 'F');
    if (!ok) return false;
  }
  unsigned long v = strtoul(s, nullptr, 16);
  out = { (float)((v >> 24) & 255), (float)((v >> 16) & 255), (float)((v >> 8) & 255), (float)(v & 255) };
  return true;
}

// Rozdělí řádek podle '|' (upravuje buffer). Vrací počet polí.
static inline int splitFields(char* line, char** f, int maxF) {
  int n = 0; f[n++] = line;
  for (char* p = line; *p && n < maxF; p++) if (*p == '|') { *p = 0; f[n++] = p + 1; }
  return n;
}

static inline void copyName(char* dst, const char* src, int cap = NAME_LEN) {
  size_t len = strlen(src);
  if (len >= (size_t)cap) {                        // nerozdělit UTF-8 znak
    len = cap - 1;
    while (len > 0 && ((unsigned char)src[len] & 0xC0) == 0x80) len--;
  }
  memcpy(dst, src, len); dst[len] = 0;
}

static inline char* trimSpaces(char* p) {
  while (*p == ' ') p++;
  size_t l = strlen(p);
  while (l && p[l - 1] == ' ') p[--l] = 0;
  return p;
}

// ID nálady/efektu podle názvu (nálady mají přednost), -1 když neexistuje
static inline int findByName(const Config& c, const char* nm) {
  for (int i = 0; i < c.nLooks; i++) if (!strcmp(c.looks[i].name, nm)) return i;
  for (int i = 0; i < c.nFx; i++)    if (!strcmp(c.fx[i].name, nm)) return EFFECT_ID_BASE + i;
  return -1;
}

// Načte konfiguraci. Při chybě vrátí false, popis v err (cfg se nemění).
static inline bool parseConfig(const char* text, Config& cfg, char* err, size_t errLen) {
  static Config tmp;                               // velká struktura – ne na zásobník
  tmp.nLooks = 0; tmp.nFx = 0; tmp.nSongs = 0; tmp.nSet = 0; tmp.nOrder = 0;
  size_t len = strlen(text);
  if (len > (size_t)MAX_CONFIG_TEXT) { snprintf(err, errLen, "konfigurace je moc dlouha"); return false; }
  static char buf[MAX_CONFIG_TEXT + 1];
  memcpy(buf, text, len + 1);

  int lineNo = 0;
  char* save = nullptr;
  for (char* line = strtok_r(buf, "\n", &save); line; line = strtok_r(nullptr, "\n", &save)) {
    lineNo++;
    size_t l = strlen(line);
    while (l && (line[l - 1] == '\r' || line[l - 1] == ' ')) line[--l] = 0;
    if (!l || line[0] == '#') continue;

    char* f[8];
    int n = splitFields(line, f, 8);
    if (f[0][0] == 'L' && f[0][1] == 0) {
      if (n != 4) { snprintf(err, errLen, "radek %d: nalada potrebuje 4 pole", lineNo); return false; }
      if (tmp.nLooks >= MAX_LOOKS) { snprintf(err, errLen, "max %d nalad", MAX_LOOKS); return false; }
      LookCfg& L = tmp.looks[tmp.nLooks];
      if (!f[1][0]) { snprintf(err, errLen, "radek %d: chybi nazev", lineNo); return false; }
      copyName(L.name, f[1]);
      if (!parseHexColor(f[2], L.a) || !parseHexColor(f[3], L.b)) {
        snprintf(err, errLen, "radek %d: spatna barva", lineNo); return false; }
      tmp.nLooks++;
    } else if (f[0][0] == 'E' && f[0][1] == 0) {
      if (n != 6) { snprintf(err, errLen, "radek %d: efekt potrebuje 6 poli", lineNo); return false; }
      if (tmp.nFx >= MAX_EFFECTS) { snprintf(err, errLen, "max %d efektu", MAX_EFFECTS); return false; }
      EffectCfg& E = tmp.fx[tmp.nFx];
      if (!f[1][0]) { snprintf(err, errLen, "radek %d: chybi nazev", lineNo); return false; }
      copyName(E.name, f[1]);
      E.type = FX_COUNT;
      for (int t = 0; t < FX_COUNT; t++) if (!strcmp(f[2], FX_NAMES[t])) E.type = t;
      if (E.type == FX_COUNT) { snprintf(err, errLen, "radek %d: neznamy typ efektu", lineNo); return false; }
      E.step = (float)atof(f[3]);
      E.fade = (float)atof(f[4]);
      if (!(E.step >= 0.125f && E.step <= 256)) { snprintf(err, errLen, "radek %d: krok mimo rozsah", lineNo); return false; }
      if (!(E.fade >= 0 && E.fade <= E.step)) E.fade = E.step;
      E.n = 0;
      char* cs = f[5];
      while (*cs) {
        char* comma = strchr(cs, ',');
        if (comma) *comma = 0;
        if (*cs) {
          if (E.n >= MAX_COLORS) { snprintf(err, errLen, "radek %d: max %d barev", lineNo, MAX_COLORS); return false; }
          if (!parseHexColor(cs, E.c[E.n])) { snprintf(err, errLen, "radek %d: spatna barva", lineNo); return false; }
          E.n++;
        }
        if (!comma) break;
        cs = comma + 1;
      }
      int need = (E.type == FX_RAINBOW) ? 0
               : (E.type == FX_PULSE || E.type == FX_CHASE) ? 1 : 2;
      if (E.n < need) { snprintf(err, errLen, "radek %d: efekt potrebuje aspon %d barvy", lineNo, need); return false; }
      tmp.nFx++;
    } else if (f[0][0] == 'S' && f[0][1] == 0) {
      if (n != 4) { snprintf(err, errLen, "radek %d: skladba potrebuje 4 pole", lineNo); return false; }
      if (tmp.nSongs >= MAX_SONGS) { snprintf(err, errLen, "max %d skladeb", MAX_SONGS); return false; }
      SongCfg& S = tmp.songs[tmp.nSongs];
      if (!f[1][0]) { snprintf(err, errLen, "radek %d: chybi nazev", lineNo); return false; }
      copyName(S.name, f[1]);
      S.bpm = (float)atof(f[2]);
      if (!(S.bpm == 0 || (S.bpm >= 30 && S.bpm <= 300))) { snprintf(err, errLen, "radek %d: tempo mimo 30-300", lineNo); return false; }
      S.n = 0;
      char* ps = f[3];
      while (*ps) {
        char* comma = strchr(ps, ',');
        if (comma) *comma = 0;
        // volitelné přípony v libovolném pořadí: "@prolnout" / "@střih" a "#BPM"
        for (;;) {
          char* at = strrchr(ps, '@');
          char* hs = strrchr(ps, '#');
          char* last = at > hs ? at : hs;
          if (!last) break;
          *last = 0;
          char* v = trimSpaces(last + 1);
          if (last == at) {
            if (strcmp(v, "prolnout") && strcmp(v, "st\xC5\x99ih")) {
              snprintf(err, errLen, "radek %d: za @ patri prolnout nebo strih", lineNo); return false;
            }
          } else {
            char* end = nullptr;
            double b = strtod(v, &end);
            if (end == v || *trimSpaces(end) || b < 30 || b > 300) {
              snprintf(err, errLen, "radek %d: za # patri tempo 30-300", lineNo); return false;
            }
          }
        }
        char* eq = strchr(ps, '=');                // "Nazev" nebo "Nazev=Popisek"
        if (eq) *eq = 0;
        char* nm = trimSpaces(ps);
        if (*nm) {
          if (S.n >= MAX_PARTS) { snprintf(err, errLen, "radek %d: max %d casti", lineNo, MAX_PARTS); return false; }
          char key[NAME_LEN]; copyName(key, nm);  // stejně zkrácené jako uložené názvy
          int id = findByName(tmp, key);
          if (id < 0) { snprintf(err, errLen, "radek %d: neznama nalada/efekt '%s'", lineNo, nm); return false; }
          S.id[S.n] = (int16_t)id;
          copyName(S.label[S.n], eq ? trimSpaces(eq + 1) : "", LABEL_LEN);
          S.n++;
        }
        if (!comma) break;
        ps = comma + 1;
      }
      tmp.nSongs++;
    } else if (f[0][0] == 'O' && f[0][1] == 0) {
      if (n != 2) { snprintf(err, errLen, "radek %d: poradi potrebuje 2 pole", lineNo); return false; }
      tmp.nOrder = 0;
      uint32_t seen = 0;
      for (char* q = f[1]; *q; ) {
        while (*q == ' ' || *q == ',') q++;
        if (!*q) break;
        int v = (int)strtol(q, &q, 10);
        if (v < 1 || v > MAX_ORDER || (seen & (1u << v)) || tmp.nOrder >= MAX_ORDER) {
          snprintf(err, errLen, "radek %d: poradi svetel musi byt cisla 1..%d bez opakovani", lineNo, MAX_ORDER); return false;
        }
        seen |= 1u << v;
        tmp.order[tmp.nOrder++] = (uint8_t)v;
        while (*q && *q != ',') { if (*q != ' ') { snprintf(err, errLen, "radek %d: poradi svetel jen cisla", lineNo); return false; } q++; }
      }
    } else if (f[0][0] == 'P' && f[0][1] == 0) {
      if (n != 2) { snprintf(err, errLen, "radek %d: setlist potrebuje 2 pole", lineNo); return false; }
      if (tmp.nSet >= MAX_SONGS) { snprintf(err, errLen, "max %d skladeb v setlistu", MAX_SONGS); return false; }
      char key[NAME_LEN]; copyName(key, trimSpaces(f[1]));
      int k = 0;
      while (k < tmp.nSongs && strcmp(tmp.songs[k].name, key)) k++;
      if (k == tmp.nSongs) { snprintf(err, errLen, "radek %d: neznama skladba '%s'", lineNo, key); return false; }
      tmp.setlist[tmp.nSet++] = (uint8_t)k;
    } else {
      snprintf(err, errLen, "radek %d: nezname pole", lineNo); return false;
    }
  }
  cfg = tmp;
  return true;
}

// ---------------------------------------------------------------------
//  Barva světla i (0..nFix-1) pro danou náladu/efekt v čase "beats" (doby)
// ---------------------------------------------------------------------
static const RGBW RGBW_BLACK = {0, 0, 0, 0};

static inline bool isLookId(const Config& c, int id)   { return id >= 0 && id < c.nLooks; }
static inline bool isEffectId(const Config& c, int id) { return id >= EFFECT_ID_BASE && id < EFFECT_ID_BASE + c.nFx; }

// Má se při přepnutí na tuto položku plynule prolnout?
static inline bool fadesIn(const Config& c, int id) {
  if (id < 0 || isLookId(c, id)) return true;      // pevné barvy a zhasnutí: ano
  if (isEffectId(c, id)) {
    uint8_t t = c.fx[id - EFFECT_ID_BASE].type;
    return t == FX_FADE || t == FX_RAINBOW || t == FX_WAVE;   // efekty s vlastním prolínáním: ano
  }
  return false;
}

static inline long floorDiv(double x, double step) { return (long)floor(x / step); }
static inline int  wrap(long v, int n) { return (int)(((v % n) + n) % n); }

static inline RGBW targetColor(const Config& c, int id, int i, int nFix, double beats) {
  bool even = (i % 2 == 0);
  if (isLookId(c, id)) return even ? c.looks[id].a : c.looks[id].b;
  if (!isEffectId(c, id)) return RGBW_BLACK;

  const EffectCfg& E = c.fx[id - EFFECT_ID_BASE];
  switch (E.type) {
    case FX_WAVE:                                  // jako prolínání, každé světlo o kus pozadu
      beats -= (double)E.step * i / nFix;
      // fall through
    case FX_FADE: {
      long k = floorDiv(beats, E.step);
      int cur = wrap(k, E.n), prev = wrap(k - 1, E.n);
      float t = E.fade <= 0 ? 1.0f : (float)((beats - k * (double)E.step) / E.fade);
      if (t > 1) t = 1;
      if (t < 0) t = 0;
      return mixRGBW(E.c[prev], E.c[cur], t);
    }
    case FX_CHASE:
      return E.c[wrap(floorDiv(beats, E.step), E.n)];
    case FX_ALT: {
      bool flip = wrap(floorDiv(beats, E.step), 2) != 0;
      return (even != flip) ? E.c[0] : E.c[1];
    }
    case FX_RUN: {
      int pos = wrap(floorDiv(beats, E.step), nFix);
      return (i == pos) ? E.c[0] : E.c[1];
    }
    case FX_INOUT: {                               // vnitřní (2+3) proti vnějším (1+4)
      bool inner = i > 0 && i < nFix - 1;
      bool flip = wrap(floorDiv(beats, E.step), 2) != 0;
      return (inner != flip) ? E.c[0] : E.c[1];
    }
    case FX_PULSE: {                               // na začátku kroku naplno, do konce kroku dozní
      long k = floorDiv(beats, E.step);
      float frac = (float)((beats - k * (double)E.step) / E.step);
      float e = (1.0f - frac) * (1.0f - frac);
      const RGBW& c0 = E.c[wrap(k, E.n)];
      return RGBW{ c0.r * e, c0.g * e, c0.b * e, c0.w * e };
    }
    case FX_PINGPONG: {                            // 1 2 3 4 3 2 1 2 …
      int span = nFix > 1 ? 2 * nFix - 2 : 1;
      int p = wrap(floorDiv(beats, E.step), span);
      int pos = p < nFix ? p : span - p;
      return (i == pos) ? E.c[0] : E.c[1];
    }
    case FX_CENTER: {                              // 2+3 → všechna → pozadí
      int p = wrap(floorDiv(beats, E.step), 3);
      bool inner = i > 0 && i < nFix - 1;
      bool on = (p == 0 && inner) || p == 1;
      return on ? E.c[0] : E.c[1];
    }
    case FX_FILL: {                                // pozadí → 1 → 1+2 → … → všechna
      int p = wrap(floorDiv(beats, E.step), nFix + 1);
      return (i < p) ? E.c[0] : E.c[1];
    }
    case FX_RAINBOW: {
      double h = beats / E.step + (double)i / nFix;
      return hsvColor((float)(h - floor(h)));
    }
  }
  return RGBW_BLACK;
}
