#pragma once
#include "Arduino.h"
enum HTTPMethod { HTTP_GET, HTTP_POST };
struct WebServer { WebServer(int) {} void on(const char*, HTTPMethod, std::function<void()>);
  void onNotFound(std::function<void()>); void begin(); void handleClient();
  String arg(const char*); String arg(int); String argName(int); int args(); bool hasArg(const char*); void sendHeader(const char*, const char*);
  void send(int, const char* = nullptr, const char* = nullptr); void send(int, const char*, const String&); void send_P(int, const char*, const char*); void send_P(int, const char*, const char*, size_t); };
