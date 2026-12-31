// Pin dan jam tiruan, supaya pembaca sensor bisa diuji di laptop.
#pragma once
#include <cstdint>
#include <algorithm>
#include <cstdio>
#include <vector>
#define HIGH 1
#define LOW 0
#define OUTPUT 1
#define INPUT_PULLUP 2
struct Pulsa { int keadaan, lama; };
inline std::vector<Pulsa> sinyal;   // keadaan pin sejak pinnya dilepas
inline uint32_t kini = 0, lepas = 0;
inline uint32_t micros() { return kini; }
inline void delay(int ms) { kini += ms * 1000; }
inline void delayMicroseconds(int us) { kini += us; }
inline void pinMode(int, int mode) { if (mode == INPUT_PULLUP) lepas = kini; }
inline void digitalWrite(int, int) {}
inline void noInterrupts() {}
inline void interrupts() {}
inline int digitalRead(int) {
  kini++;
  uint32_t t = lepas;
  for (auto &p : sinyal) if ((t += p.lama) > kini) return p.keadaan;
  return HIGH;
}
