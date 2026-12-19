#pragma once
#include "Arduino.h"
struct Preferences { bool begin(const char*, bool); String getString(const char*, const char*); size_t putString(const char*, const String&); bool remove(const char*);
  size_t getBytesLength(const char*); size_t getBytes(const char*, void*, size_t); size_t putBytes(const char*, const void*, size_t); bool isKey(const char*); void end(); };
