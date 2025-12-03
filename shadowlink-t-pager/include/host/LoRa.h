// Mock LoRa for desktop builds
#pragma once
#include <cstdint>
#include <string>

// Provide a LoRa object with member functions to match typical Arduino library usage (LoRa.setFrequency(...))
class LoRaClass {
public:
    void setFrequency(uint64_t) {}
    int setTxPower(int p) { return p; }
    void begin(uint64_t) {}
    void beginPacket() {}
    void print(const char* s) { (void)s; }
    void print(const std::string& s) { print(s.c_str()); }
    int endPacket() { return 1; }
    int parsePacket() { return 0; }
    int available() { return 0; }
    int read() { return -1; }
};

// Inline global object (requires C++17)
inline LoRaClass LoRa;
