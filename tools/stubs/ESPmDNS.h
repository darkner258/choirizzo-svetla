#pragma once
struct MDNSClass { bool begin(const char*); void addService(const char*, const char*, int); void enableArduino(int, bool); };
extern MDNSClass MDNS;
