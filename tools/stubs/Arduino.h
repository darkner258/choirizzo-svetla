// Minimal host stubs for syntax/type checking the sketch (not functional)
#pragma once
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <functional>
#include <string>
using std::min; using std::max;
#define PROGMEM
#define ESP_ARDUINO_VERSION_MAJOR 3
template<class T, class L, class H> T constrain(T v, L lo, H hi) { return v < lo ? lo : (v > hi ? hi : v); }
uint32_t millis(); uint32_t micros(); void delay(uint32_t);
void rgbLedWrite(int, uint8_t, uint8_t, uint8_t);
class String : public std::string {
public: String() {} String(const char* s) : std::string(s) {} String(const std::string& s) : std::string(s) {} explicit String(int v) : std::string(std::to_string(v)) {}
  void replace(const char* a, const char* b) { size_t p = 0, la = strlen(a), lb = strlen(b); while ((p = find(a, p)) != npos) { std::string::replace(p, la, b); p += lb; } }
  void trim() {}
  int toInt() const { return atoi(c_str()); } float toFloat() const { return atof(c_str()); }
  bool operator==(const char* o) const { return std::string(*this) == o; }
  int indexOf(char ch, int from = 0) const { auto p = find(ch, from); return p == npos ? -1 : (int)p; }
  bool startsWith(const String& p, int off = 0) const { return compare(off, p.size(), p) == 0; }
  String substring(int a, int b) const { return String(std::string::substr(a, b - a)); }
  String operator+(const String& o) const { return String(std::string(*this) + std::string(o)); }
  String operator+(const char* o) const { return String(std::string(*this) + o); } };
struct Print { size_t printf(const char*, ...); size_t print(const char*); size_t println(const char* = ""); };
#define SERIAL_8N2 0
struct HardwareSerial : Print { void setTxBufferSize(size_t); void begin(unsigned long, int = 0, int = -1, int = -1); void updateBaudRate(unsigned long);
  size_t write(uint8_t); size_t write(const uint8_t*, size_t); void flush(); };
extern HardwareSerial Serial, Serial1;
class IPAddress { public: IPAddress() {} IPAddress(uint8_t,uint8_t,uint8_t,uint8_t) {} String toString() const; };
