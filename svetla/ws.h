// Minimální WebSocket server (RFC 6455) pro rychlé ovládání z prohlížeče.
// Jedno trvalé spojení místo nového HTTP požadavku na každé ťuknutí:
// příkaz dorazí za pár ms a stav/DMX posílá krabička sama.
// Jen textové zprávy do 1 kB, bez fragmentace a rozšíření – víc UI nepotřebuje.
#pragma once
#include <WiFi.h>
#include <lwip/sockets.h>

// SHA-1 + base64 jen pro handshake (vlastní, ať nezávisí na verzi mbedTLS v core)
namespace wsutil {
inline uint32_t rol(uint32_t v, int n) { return (v << n) | (v >> (32 - n)); }
inline void sha1(const uint8_t* msg, size_t len, uint8_t out[20]) {
  uint32_t h[5] = { 0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0 };
  size_t total = ((len + 8) / 64 + 1) * 64;
  for (size_t off = 0; off < total; off += 64) {
    uint8_t blk[64];
    for (int j = 0; j < 64; j++) {
      size_t k = off + j;
      blk[j] = k < len ? msg[k] : k == len ? 0x80 : 0;
    }
    if (off + 64 == total) {                         // délka v bitech na konec
      uint64_t bits = (uint64_t)len * 8;
      for (int j = 0; j < 8; j++) blk[63 - j] = (uint8_t)(bits >> (8 * j));
    }
    uint32_t w[80];
    for (int j = 0; j < 16; j++) w[j] = (blk[4*j] << 24) | (blk[4*j+1] << 16) | (blk[4*j+2] << 8) | blk[4*j+3];
    for (int j = 16; j < 80; j++) w[j] = rol(w[j-3] ^ w[j-8] ^ w[j-14] ^ w[j-16], 1);
    uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
    for (int j = 0; j < 80; j++) {
      uint32_t f, k;
      if (j < 20)      { f = (b & c) | (~b & d);          k = 0x5A827999; }
      else if (j < 40) { f = b ^ c ^ d;                   k = 0x6ED9EBA1; }
      else if (j < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
      else             { f = b ^ c ^ d;                   k = 0xCA62C1D6; }
      uint32_t t = rol(a, 5) + f + e + k + w[j];
      e = d; d = c; c = rol(b, 30); b = a; a = t;
    }
    h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
  }
  for (int j = 0; j < 5; j++) for (int k = 0; k < 4; k++) out[4*j+k] = (uint8_t)(h[j] >> (24 - 8*k));
}
inline size_t base64(const uint8_t* in, size_t len, char* out) {
  static const char T[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  size_t o = 0;
  for (size_t i = 0; i < len; i += 3) {
    uint32_t v = in[i] << 16 | (i + 1 < len ? in[i+1] << 8 : 0) | (i + 2 < len ? in[i+2] : 0);
    out[o++] = T[(v >> 18) & 63]; out[o++] = T[(v >> 12) & 63];
    out[o++] = i + 1 < len ? T[(v >> 6) & 63] : '=';
    out[o++] = i + 2 < len ? T[v & 63] : '=';
  }
  out[o] = 0;
  return o;
}
}  // namespace wsutil

class MiniWs {
public:
  static const int MAX_CLIENTS = 6;
  static const int BUF = 1024;
  // klient poslal textovou zprávu
  typedef void (*MsgFn)(int client, const char* msg, size_t len);

  explicit MiniWs(uint16_t port) : srv(port) {}

  void begin(MsgFn fn) { onMsg = fn; srv.begin(); srv.setNoDelay(true); }

  bool isOpen(int i) const { return c[i].state == OPEN; }
  uint8_t& flags(int i) { return c[i].flags; }   // libovolné značky (např. odběr DMX)

  void loop() {
    // nové spojení
    WiFiClient nc = srv.accept();
    if (nc) {
      int slot = -1;
      for (int i = 0; i < MAX_CLIENTS; i++) if (c[i].state == FREE) { slot = i; break; }
      if (slot < 0) { nc.stop(); }
      else { c[slot] = Conn(); c[slot].cl = nc; c[slot].cl.setNoDelay(true); c[slot].state = HANDSHAKE; c[slot].since = millis(); }
    }
    for (int i = 0; i < MAX_CLIENTS; i++) service(i);
  }

  void send(int i, const char* msg, size_t len) {
    if (c[i].state != OPEN || len > BUF) return;
    uint8_t f[BUF + 4]; size_t h = 0;
    f[h++] = 0x81;                                 // FIN + text
    if (len < 126) f[h++] = (uint8_t)len;
    else { f[h++] = 126; f[h++] = len >> 8; f[h++] = len & 0xFF; }
    memcpy(f + h, msg, len);
    raw(i, f, h + len);
  }
  void sendAll(const char* msg, size_t len, uint8_t needFlags = 0) {
    for (int i = 0; i < MAX_CLIENTS; i++)
      if (c[i].state == OPEN && (c[i].flags & needFlags) == needFlags) send(i, msg, len);
  }
  int count() const { int n = 0; for (int i = 0; i < MAX_CLIENTS; i++) if (c[i].state == OPEN) n++; return n; }

private:
  enum State : uint8_t { FREE, HANDSHAKE, OPEN };
  struct Conn {
    WiFiClient cl; State state = FREE; uint8_t flags = 0;
    uint32_t since = 0, lastRx = 0; size_t n = 0; uint8_t buf[BUF];
  };
  WiFiServer srv;
  Conn c[MAX_CLIENTS];
  MsgFn onMsg = nullptr;

  // Nikdy neblokuje: když klient nečte (iPad usnul) a buffer je plný,
  // spojení se zahodí a prohlížeč se znovu připojí – DMX se nezdrží.
  void raw(int i, const uint8_t* d, size_t len) {
    int r = ::send(c[i].cl.fd(), d, len, MSG_DONTWAIT);
    if (r != (int)len) drop(i);
  }

  void drop(int i) { c[i].cl.stop(); c[i].state = FREE; c[i].flags = 0; c[i].n = 0; }

  void service(int i) {
    Conn& k = c[i];
    if (k.state == FREE) return;
    if (!k.cl.connected()) { drop(i); return; }
    int av = k.cl.available();
    if (av > 0) {
      size_t room = BUF - k.n;
      if (room == 0) { drop(i); return; }            // nesmyslně dlouhá zpráva
      k.n += k.cl.read(k.buf + k.n, min((size_t)av, room));
      k.lastRx = millis();
    }
    if (k.state == HANDSHAKE) {
      if (millis() - k.since > 3000) { drop(i); return; }
      handshake(i);
    } else {
      while (frame(i)) {}
      if (k.state == OPEN && millis() - k.lastRx > 20000) drop(i);   // prohlížeč posílá ping každých 5 s
    }
  }

  void handshake(int i) {
    Conn& k = c[i];
    if (k.n < 4) return;
    k.buf[min(k.n, (size_t)BUF - 1)] = 0;
    char* end = strstr((char*)k.buf, "\r\n\r\n");
    if (!end) return;
    const char* key = strstr((char*)k.buf, "Sec-WebSocket-Key:");
    if (!key) key = strstr((char*)k.buf, "sec-websocket-key:");
    if (!key) { drop(i); return; }
    key += 18;
    while (*key == ' ') key++;
    char kb[96]; size_t kl = 0;
    while (key[kl] && key[kl] != '\r' && kl < 60) { kb[kl] = key[kl]; kl++; }
    const char* GUID = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11";
    memcpy(kb + kl, GUID, 36); kl += 36;
    uint8_t sha[20]; wsutil::sha1((const uint8_t*)kb, kl, sha);
    char acc[32]; size_t al = wsutil::base64(sha, 20, acc);
    char resp[160];
    int rl = snprintf(resp, sizeof(resp),
      "HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n"
      "Sec-WebSocket-Accept: %.*s\r\n\r\n", (int)al, (const char*)acc);
    raw(i, (const uint8_t*)resp, rl);
    if (k.state == FREE) return;
    size_t used = (end + 4) - (char*)k.buf;
    memmove(k.buf, k.buf + used, k.n - used); k.n -= used;
    k.state = OPEN; k.lastRx = millis();
  }

  // zpracuje jeden celý rámec z bufferu; false = zatím není celý
  bool frame(int i) {
    Conn& k = c[i];
    if (k.n < 2) return false;
    uint8_t op = k.buf[0] & 0x0F;
    bool masked = k.buf[1] & 0x80;
    size_t len = k.buf[1] & 0x7F, p = 2;
    if (len == 126) { if (k.n < 4) return false; len = (k.buf[2] << 8) | k.buf[3]; p = 4; }
    else if (len == 127) { drop(i); return false; }
    if (len > BUF - 8) { drop(i); return false; }
    if (k.n < p + (masked ? 4 : 0) + len) return false;
    uint8_t* data = k.buf + p + (masked ? 4 : 0);
    if (masked) { uint8_t* m = k.buf + p; for (size_t j = 0; j < len; j++) data[j] ^= m[j & 3]; }

    if (op == 0x8) { drop(i); return false; }                    // close
    if (op == 0x9) {                                             // ping -> pong
      if (len < 126) { uint8_t f[130] = { 0x8A, (uint8_t)len }; memcpy(f + 2, data, len); raw(i, f, len + 2); }
    } else if (op == 0x1 && onMsg) {
      char saved = data[len]; data[len] = 0;                     // buf má rezervu
      onMsg(i, (const char*)data, len);
      data[len] = saved;
    }
    size_t used = p + (masked ? 4 : 0) + len;
    if (k.state == OPEN) { memmove(k.buf, k.buf + used, k.n - used); k.n -= used; }
    return k.state == OPEN;
  }
};
