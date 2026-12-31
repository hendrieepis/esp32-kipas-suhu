// Membaca DHT11 tanpa library.
// Library yang umum dipakai bisa menunggu terlalu lama kalau satu pulsa terlewat.
// Interupsinya sedang mati, jadi ESP32-C6 mengira programnya macet, lalu restart.
#pragma once
#include <Arduino.h>

// Lama pulsa dalam mikrodetik, atau -1 kalau lebih dari 200. Pulsa DHT11 paling lama 90.
inline int lamaPulsa(int pin, int keadaan) {
  uint32_t mulai = micros();
  while (digitalRead(pin) == keadaan)
    if (micros() - mulai > 200) return -1;
  return micros() - mulai;
}

// Sensor mengirim 40 bit: pulsa HIGH yang pendek berarti 0, yang panjang berarti 1.
inline bool terimaBit(int pin, uint8_t data[5]) {
  if (lamaPulsa(pin, LOW) < 0 || lamaPulsa(pin, HIGH) < 0) return false;  // salam pembuka
  for (int i = 0; i < 40; i++) {
    int rendah = lamaPulsa(pin, LOW), tinggi = lamaPulsa(pin, HIGH);
    if (rendah < 0 || tinggi < 0) return false;  // langsung berhenti, jangan menunggu
    data[i / 8] = data[i / 8] << 1 | (tinggi > rendah);
  }
  return true;
}

inline bool bacaDht11(int pin, float &suhu, float &lembap) {
  uint8_t data[5] = {};
  pinMode(pin, OUTPUT);
  digitalWrite(pin, LOW);  // membangunkan sensor
  delay(20);
  noInterrupts();          // paling lama beberapa milidetik
  pinMode(pin, INPUT_PULLUP);
  delayMicroseconds(55);   // sensor mulai menjawab setelah 20 sampai 40
  bool lengkap = terimaBit(pin, data);
  interrupts();
  // Angka kelima itu jumlah empat angka sebelumnya. Tidak cocok berarti salah dengar.
  if (!lengkap || uint8_t(data[0] + data[1] + data[2] + data[3]) != data[4]) return false;
  if (!data[0] && !data[2]) return false;  // semuanya nol: jalurnya tersangkut di GND
  lembap = data[0] + data[1] * 0.1f;
  suhu = data[2] + (data[3] & 0x0f) * 0.1f;
  if (data[3] & 0x80) suhu = -suhu;
  return true;
}
