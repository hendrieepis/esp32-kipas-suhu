// Aturan suhu. Tidak menyentuh sensor atau pin, jadi bisa diuji di laptop.
#pragma once
#include <ArduinoJson.h>

const float SUHU_TERENDAH = 15, SUHU_TERTINGGI = 45;  // DHT11 cuma sampai 50

struct AturanSuhu {
  float nyala = 0;  // mulai menyala di suhu ini. 0 berarti tidak ada aturan
  float mati = 0;   // berhenti di suhu ini
};

inline bool aturanWajar(const AturanSuhu &a) {
  return a.mati >= SUHU_TERENDAH && a.nyala <= SUHU_TERTINGGI && a.nyala - a.mati >= 1;
}

// Di antara dua angka, ikuti keadaan sebelumnya. Jadi relay tidak nyala-mati terus.
inline bool sedangPanas(const AturanSuhu &a, float suhu, bool tadi) {
  if (suhu >= a.nyala) return true;
  if (suhu <= a.mati) return false;
  return tadi;
}

inline bool bacaSuhu(JsonVariantConst j, AturanSuhu &hasil) {
  if (!j["nyala"].is<float>() || !j["mati"].is<float>()) return false;
  hasil.nyala = j["nyala"];
  hasil.mati = j["mati"];
  return true;
}
