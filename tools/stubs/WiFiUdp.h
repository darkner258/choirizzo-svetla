#pragma once
#include "Arduino.h"
struct WiFiUDP { void begin(uint16_t); int parsePacket(); int read(uint8_t*, size_t); };
