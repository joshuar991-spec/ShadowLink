#pragma once

#include <stdint.h>
#include <string>
#include <iostream>

inline void delay(unsigned long ms) { (void)ms; /* no-op for desktop */ }
inline unsigned long millis() { return 0; }
using String = std::string;

// Provide minimal arduino-like macros
#define HIGH 1
#define LOW 0

// Minimal Serial mock for host builds
struct SerialClass {
	void begin(unsigned long baud) { std::cout << "Serial.begin(" << baud << ")\n"; }
	void println(const std::string& s) { std::cout << s << std::endl; }
	void println(const char* s) { std::cout << s << std::endl; }
	void print(const std::string& s) { std::cout << s; }
	void print(const char* s) { std::cout << s; }
};

inline SerialClass Serial;
