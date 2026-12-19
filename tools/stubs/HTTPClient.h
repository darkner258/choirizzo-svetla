#pragma once
#include "Arduino.h"
#include "WiFiClientSecure.h"
enum followRedirects_t { HTTPC_DISABLE_FOLLOW_REDIRECTS, HTTPC_STRICT_FOLLOW_REDIRECTS, HTTPC_FORCE_FOLLOW_REDIRECTS };
struct HTTPClient { void setFollowRedirects(followRedirects_t); void setTimeout(uint16_t); bool begin(WiFiClient&, String);
  int GET(); String getString(); void end(); };
