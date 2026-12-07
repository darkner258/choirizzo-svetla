#pragma once
#include "Arduino.h"
#define WIFI_STA 1
#define WIFI_AP 2
#define WL_CONNECTED 3
struct WiFiClass { void setHostname(const char*); void mode(int); void config(IPAddress, IPAddress, IPAddress);
  void begin(const char*, const char*); int status(); void setAutoReconnect(bool); void disconnect(bool);
  void softAP(const char*, const char*); void setSleep(bool); int RSSI(); IPAddress localIP(); IPAddress softAPIP(); };
extern WiFiClass WiFi;
