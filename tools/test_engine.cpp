#include <cmath>
// Host test for engine.h: config parsing, errors, effect timing and fade rules.
#include "../svetla/engine.h"
#include <cassert>
#include <cstdio>

static Config cfg;
static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static bool eq(const RGBW& a, const RGBW& b) { return fabsf(a.r-b.r)<0.6f && fabsf(a.g-b.g)<0.6f && fabsf(a.b-b.b)<0.6f && fabsf(a.w-b.w)<0.6f; }

int main() {
  char err[96];
  CHECK(parseConfig(DEFAULT_CONFIG, cfg, err, sizeof err));
  CHECK(cfg.nLooks == 9 && cfg.nFx == 14 && cfg.nSongs == 30);
  CHECK(!strcmp(cfg.songs[0].name, "Bad") && cfg.songs[0].bpm == 100 && cfg.songs[0].n == 5);
  CHECK(cfg.songs[0].id[0] == 0 && !strcmp(cfg.songs[0].label[0], "Úvod"));
  CHECK(cfg.songs[0].id[2] == 101 && !strcmp(cfg.songs[0].label[2], "Refrén"));
  CHECK(cfg.songs[26].n == 7 && !strcmp(cfg.songs[26].label[5], "Takt 109 swing"));
  CHECK(!strcmp(cfg.looks[4].name, "Fialová"));
  CHECK(eq(cfg.looks[3].a, RGBW{255,0,200,0}) && eq(cfg.looks[3].b, RGBW{0,30,255,0}));

  // fade rules
  CHECK(fadesIn(cfg, -1));            // off
  CHECK(fadesIn(cfg, 2));             // static look
  CHECK(fadesIn(cfg, 100));           // Pomalý fade
  CHECK(!fadesIn(cfg, 101));          // Barvy na dobu -> instant
  CHECK(!fadesIn(cfg, 102));          // Střídání -> instant
  CHECK(fadesIn(cfg, 103));           // Duha

  // chase: 1 beat per colour
  RGBW red{255,0,0,0}, blue{0,30,255,0}, green{0,255,40,0};
  CHECK(eq(targetColor(cfg, 101, 0, 4, 0.2), red));
  CHECK(eq(targetColor(cfg, 101, 0, 4, 1.2), blue));
  CHECK(eq(targetColor(cfg, 101, 0, 4, 2.9), green));
  CHECK(eq(targetColor(cfg, 101, 0, 4, 4.1), red));
  // alternate: even/odd swap every beat
  CHECK(eq(targetColor(cfg, 102, 0, 4, 0.5), red) && eq(targetColor(cfg, 102, 1, 4, 0.5), blue));
  CHECK(eq(targetColor(cfg, 102, 0, 4, 1.5), blue) && eq(targetColor(cfg, 102, 1, 4, 1.5), red));
  // slow fade: 8 beats per colour, 4-beat transition (red -> orange starting at beat 8)
  RGBW orange{255,90,0,0};
  CHECK(eq(targetColor(cfg, 100, 0, 4, 9.0), mixRGBW(red, orange, 0.25f)));
  CHECK(eq(targetColor(cfg, 100, 0, 4, 13.0), orange));
  // rainbow: fixtures offset by 1/4 of the cycle
  RGBW r0 = targetColor(cfg, 103, 0, 4, 0), r1 = targetColor(cfg, 103, 1, 4, 0);
  CHECK(eq(r0, RGBW{255,0,0,0}) && !eq(r0, r1));
  // negative beats (just after TAP alignment) must not crash/index out of range
  targetColor(cfg, 100, 0, 4, -0.3); targetColor(cfg, 101, 0, 4, -2.5);

  // run effect + custom config
  const char* custom =
    "L|Test|11223344|55667788\n"
    "E|Běh|run|0.5|0|FFFFFFFF,00000000\n";
  CHECK(parseConfig(custom, cfg, err, sizeof err));
  CHECK(cfg.nLooks == 1 && cfg.nFx == 1 && cfg.fx[0].type == FX_RUN);
  CHECK(eq(targetColor(cfg, 100, 0, 4, 0.1), RGBW{255,255,255,255}));
  CHECK(eq(targetColor(cfg, 100, 1, 4, 0.6), RGBW{255,255,255,255}));
  CHECK(eq(targetColor(cfg, 100, 0, 4, 0.6), RGBW{0,0,0,0}));
  CHECK(!fadesIn(cfg, 100));

  // errors keep the previous config
  Config before = cfg;
  CHECK(!parseConfig("L|X|GGGGGGGG|00000000\n", cfg, err, sizeof err)); printf("  err: %s\n", err);
  CHECK(!parseConfig("E|X|alt|1|0|FF000000\n", cfg, err, sizeof err));  printf("  err: %s\n", err);
  CHECK(!parseConfig("E|X|wobble|1|0|FF000000\n", cfg, err, sizeof err)); printf("  err: %s\n", err);
  CHECK(!parseConfig("E|X|chase|0|0|FF000000\n", cfg, err, sizeof err));  printf("  err: %s\n", err);
  CHECK(cfg.nLooks == before.nLooks && cfg.nFx == before.nFx);

  // songs: names, optional labels, spaces, bpm 0, unknown name, too many parts
  const char* songs =
    "L|Červená|FF000000|FF000000\n"
    "E|Blik|chase|1|0|FF000000,00000000\n"
    "S|Píseň A|140| Červená , Blik = Refrén ,\n"
    "S|Píseň B|0|Blik\n";
  CHECK(parseConfig(songs, cfg, err, sizeof err));
  CHECK(cfg.nSongs == 2 && cfg.songs[0].n == 2 && cfg.songs[0].id[0] == 0 && cfg.songs[0].label[0][0] == 0);
  CHECK(cfg.songs[0].id[1] == 100 && !strcmp(cfg.songs[0].label[1], "Refrén"));
  CHECK(cfg.songs[1].bpm == 0 && cfg.songs[1].id[0] == 100);
  CHECK(!parseConfig("L|A|FF000000|FF000000\nS|X|120|B\n", cfg, err, sizeof err)); printf("  err: %s\n", err);
  CHECK(!parseConfig("L|A|FF000000|FF000000\nS|X|500|A\n", cfg, err, sizeof err)); printf("  err: %s\n", err);
  CHECK(!parseConfig("L|A|FF000000|FF000000\nS|X|120|A,A,A,A,A,A,A,A,A\n", cfg, err, sizeof err)); printf("  err: %s\n", err);
  CHECK(!parseConfig("S|X|120|A\nL|A|FF000000|FF000000\n", cfg, err, sizeof err)); printf("  err: %s\n", err);
  // new effect types (4 fixtures, step 1 beat)
  {
    const char* t =
      "E|IO|inout|1|0|FF000000,0000FF00\n"
      "E|P|pulse|1|0|FF000000\n"
      "E|PP|pingpong|1|0|FF000000,00000000\n"
      "E|W|wave|4|4|FF000000,0000FF00\n"
      "E|C|center|1|0|FF000000,00000000\n"
      "E|F|fill|1|0|FF000000,00000000\n";
    CHECK(parseConfig(t, cfg, err, sizeof err));
    RGBW R{255,0,0,0}, B{0,0,255,0}, K{0,0,0,0};
    // inout: beat 0 inner = c0, outer = c1; beat 1 swapped
    CHECK(eq(targetColor(cfg,100,1,4,0.5),R) && eq(targetColor(cfg,100,0,4,0.5),B) && eq(targetColor(cfg,100,3,4,0.5),B));
    CHECK(eq(targetColor(cfg,100,1,4,1.5),B) && eq(targetColor(cfg,100,0,4,1.5),R));
    // pulse: full at beat start, quarter at half, dark near end
    CHECK(eq(targetColor(cfg,101,0,4,2.0),R) && fabs(targetColor(cfg,101,0,4,2.5).r - 63.75f) < 0.5f && targetColor(cfg,101,0,4,2.99).r < 1);
    // pingpong positions 0 1 2 3 2 1 0
    int pos[7]; for (int k = 0; k < 7; k++) { pos[k] = -1; for (int i = 0; i < 4; i++) if (eq(targetColor(cfg,102,i,4,k+0.5),R)) pos[k] = i; }
    CHECK(pos[0]==0 && pos[1]==1 && pos[2]==2 && pos[3]==3 && pos[4]==2 && pos[5]==1 && pos[6]==0);
    // wave: fixture 1 lags fixture 0 by 1 beat
    CHECK(eq(targetColor(cfg,103,1,4,5.0), targetColor(cfg,103,0,4,4.0)));
    CHECK(fadesIn(cfg,103) && !fadesIn(cfg,100) && !fadesIn(cfg,101));
    // center: inner only, all, none
    CHECK(eq(targetColor(cfg,104,1,4,0.5),R) && eq(targetColor(cfg,104,0,4,0.5),K));
    CHECK(eq(targetColor(cfg,104,0,4,1.5),R) && eq(targetColor(cfg,104,2,4,1.5),R));
    CHECK(eq(targetColor(cfg,104,1,4,2.5),K));
    // fill: 0 lit, 1, 2, 3, 4
    for (int k = 0; k < 5; k++) { int lit = 0; for (int i = 0; i < 4; i++) if (eq(targetColor(cfg,105,i,4,k+0.5),R)) lit++; CHECK(lit == k); }
  }
  // part transition flags
  CHECK(parseConfig("L|A|FF000000|FF000000\nS|X|120|A=Sloka@st\xC5\x99ih, A @prolnout\n", cfg, err, sizeof err));
  CHECK(cfg.songs[0].n == 2 && !strcmp(cfg.songs[0].label[0], "Sloka") && cfg.songs[0].label[1][0] == 0);
  CHECK(!parseConfig("L|A|FF000000|FF000000\nS|X|120|A@pomalu\n", cfg, err, sizeof err)); printf("  err: %s\n", err);
  // part bpm, suffixes in any order
  CHECK(parseConfig("L|A|FF000000|FF000000\nS|X|120|A=Sloka#98@st\xC5\x99ih,A@prolnout#140,A#60\n", cfg, err, sizeof err));
  CHECK(cfg.songs[0].n == 3 && !strcmp(cfg.songs[0].label[0], "Sloka"));
  CHECK(!parseConfig("L|A|FF000000|FF000000\nS|X|120|A#999\n", cfg, err, sizeof err)); printf("  err: %s\n", err);
  CHECK(!parseConfig("L|A|FF000000|FF000000\nS|X|120|A#abc\n", cfg, err, sizeof err)); printf("  err: %s\n", err);
  // setlist
  CHECK(parseConfig("L|A|FF000000|FF000000\nS|Jedna|120|A\nS|Dva|90|A\nP|Dva\nP| Jedna \n", cfg, err, sizeof err));
  CHECK(cfg.nSet == 2 && cfg.setlist[0] == 1 && cfg.setlist[1] == 0);
  CHECK(!parseConfig("L|A|FF000000|FF000000\nS|Jedna|120|A\nP|Tri\n", cfg, err, sizeof err)); printf("  err: %s\n", err);
  CHECK(!parseConfig("L|A|FF000000|FF000000\nP|Jedna\nS|Jedna|120|A\n", cfg, err, sizeof err)); printf("  err: %s\n", err);
  // 40 songs x 8 parts with long names fits the text limit
  {
    static char big[MAX_CONFIG_TEXT + 1]; big[0] = 0;
    strcat(big, "L|Dlouhý název nálady|FF000000|FF000000\n");
    for (int k = 0; k < 60; k++) {
      char line[400];
      snprintf(line, sizeof line, "S|Skladba %d|120|", k);
      for (int j = 0; j < 6; j++) strcat(line, j ? ",Dlouhý název nálady=Refrén" : "Dlouhý název nálady=Sloka");
      strcat(line, "\n"); strcat(big, line);
    }
    printf("  big config: %zu bytes\n", strlen(big));
    CHECK(parseConfig(big, cfg, err, sizeof err) && cfg.nSongs == 60);
  }

  // long UTF-8 name is truncated on a character boundary
  CHECK(parseConfig("L|ŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽŽ|00000000|00000000\n", cfg, err, sizeof err));
  CHECK(strlen(cfg.looks[0].name) % 2 == 0 && strlen(cfg.looks[0].name) < (size_t)NAME_LEN);

  // light order line
  CHECK(parseConfig("L|A|FF000000|0000FF00\nO|2,1,4,3\n", cfg, err, sizeof err));
  CHECK(cfg.nOrder == 4 && fixturePos(cfg, 0, 4) == 1 && fixturePos(cfg, 1, 4) == 0 && fixturePos(cfg, 3, 4) == 2);
  CHECK(fixturePos(cfg, 0, 3) == 0);                      // wrong count -> address order
  CHECK(!parseConfig("O|1,1,2,3\n", cfg, err, sizeof err));
  CHECK(!parseConfig("O|1,x,2\n", cfg, err, sizeof err));
  CHECK(parseConfig("L|A|FF000000|0000FF00\n", cfg, err, sizeof err) && cfg.nOrder == 0 && fixturePos(cfg, 2, 4) == 2);

  printf(fails ? "%d FAILED\n" : "ALL OK\n", fails);
  return fails != 0;
}
