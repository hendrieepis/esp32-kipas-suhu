// Memeriksa jawaban AI. Tidak menyentuh pin, jadi bisa diuji di laptop.
#pragma once
#include "jadwal.h"
#include "suhu.h"

enum Aksi { TOLAK, NYALA, MATI, CEK, JADWAL, KELAMAAN, SEKALI, YA, BATAL, LIHAT, HAPUS, SUHU, SUHU_ANEH, GABUNG };
struct Perintah {
  Aksi aksi = TOLAK;
  int menit = 0;
  Jadwal jadwal;
  AturanSuhu suhu;
};

const int MENIT_TERLAMA = 480;  // 8 jam

inline Perintah periksa(const char *teks) {
  Perintah p;
  JsonDocument j;
  if (deserializeJson(j, teks)) return p;            // bukan JSON
  const char *kipas = j["kipas"] | "";
  const struct { const char *nama; Aksi aksi; } POLOS[] = {
    {"mati", MATI}, {"cek", CEK}, {"sekali", SEKALI}, {"ya", YA}, {"batal", BATAL}, {"lihat", LIHAT},
    {"hapus", HAPUS}, {"gabung", GABUNG}};
  for (auto &x : POLOS) if (!strcmp(kipas, x.nama)) { p.aksi = x.aksi; return p; }
  if (!strcmp(kipas, "jadwal")) {
    if (bacaJadwal(j["isi"], p.jadwal)) p.aksi = jadwalKelamaan(p.jadwal) ? KELAMAAN : JADWAL;
    return p;
  }
  if (!strcmp(kipas, "suhu")) {
    if (bacaSuhu(j, p.suhu)) p.aksi = aturanWajar(p.suhu) ? SUHU : SUHU_ANEH;
    return p;
  }
  if (strcmp(kipas, "nyala")) return p;              // tidak dikenal
  if (!j["menit"].is<int>()) return p;               // harus angka bulat
  int menit = j["menit"];
  if (menit < 1 || menit > MENIT_TERLAMA) return p;  // tidak masuk akal
  p.aksi = NYALA;
  p.menit = menit;
  return p;
}
