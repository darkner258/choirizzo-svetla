#pragma once
#include <functional>
typedef int ota_error_t;
struct ArduinoOTAClass {
  ArduinoOTAClass& setHostname(const char*); ArduinoOTAClass& setPassword(const char*); ArduinoOTAClass& setMdnsEnabled(bool);
  ArduinoOTAClass& onStart(std::function<void()>); ArduinoOTAClass& onEnd(std::function<void()>);
  ArduinoOTAClass& onProgress(std::function<void(unsigned int, unsigned int)>); ArduinoOTAClass& onError(std::function<void(ota_error_t)>);
  void begin(); void handle(); };
extern ArduinoOTAClass ArduinoOTA;
