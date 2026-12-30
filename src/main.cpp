#include <Arduino.h>
#include <DHT.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <RelayAman.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "perintah.h"
#include "secrets.h"

const int PIN_RELAY = 19;   // papan relay ESP32-C6
const int PIN_TOMBOL = 9;   // tombol BOOT di ESP32-C6
const int PIN_SENSOR = 6;   // kaki data DHT11

const char ZONA[] = "WIB-7";  // WITA-8 atau WIT-9, sesuai tempat alatnya

const bool KIRIM_KABAR = true;  // false kalau chat-nya terlalu ramai

extern const uint8_t awal[] asm("_binary_x509_crt_bundle_start");
extern const uint8_t akhir[] asm("_binary_x509_crt_bundle_end");

struct Balasan { char teks[600]; };
QueueHandle_t kotakPerintah, kotakBalasan, kotakKabar;  // penghubung kedua tugas

// ===== Tugas 1: menunggu pesan. Tidak pernah menyentuh relay. =====

// Mengirim balasan (kalau ada), lalu menunggu pesan berikutnya.
int tanyaServer(const String &balas, String &jawaban) {
  JsonDocument req;
  req["alat"] = NAMA_ALAT;
  req["kartu"] = KARTU;
  req["balas"] = balas;
  String isi, tujuan;
  serializeJson(req, isi);

  WiFiClientSecure client;
  client.setCACertBundle(awal, akhir - awal);
  int kode;
  {
    HTTPClient http;
    http.setTimeout(45000);  // server menahan jawabannya sampai 20 detik
    http.begin(client, SERVER_URL);
    http.addHeader("Content-Type", "application/json");
    kode = http.POST(isi);
    tujuan = http.getLocation();
    http.end();
  }
  if (kode == 302) {  // Google menaruh jawabannya di alamat lain
    HTTPClient http;
    http.setTimeout(20000);
    http.begin(client, tujuan);
    kode = http.GET();
    if (kode == 200) jawaban = http.getString();
    http.end();
  }
  return kode;
}

void tungguPesan(void *) {
  String balas;
  for (;;) {
    if (WiFi.status() != WL_CONNECTED) { delay(1000); continue; }
    Balasan k;  // kabar yang tidak ditanyakan, misalnya kipas menyala sendiri
    if (xQueueReceive(kotakKabar, &k, 0)) balas = balas == "" ? String(k.teks) : String(k.teks) + "\n\n" + balas;
    String jawaban;
    int kode = tanyaServer(balas, jawaban);
    balas = "";
    JsonDocument j;
    if (kode != 200 || deserializeJson(j, jawaban)) {
      Serial.printf("Server tidak menjawab (%d). Dicoba lagi.\n", kode);
      delay(10000);
      continue;
    }
    if (j["kosong"] | false) continue;  // tidak ada pesan, tanya lagi
    Serial.println("Dari server: " + jawaban);
    String galat = j["galat"] | "";
    if (galat == "jatah") balas = "Jatah hari ini habis.";
    else if (galat == "saldo") balas = "Saldo AI habis.";
    else if (galat == "ai" || galat == "sibuk" || galat == "kunci") balas = "AI tidak menjawab. Kipas tidak diubah.";
    else if (galat != "") delay(10000);  // kartu, pemilik, atau server: lihat monitor
    else {
      Perintah p = periksa(jawaban.c_str());  // tetap diperiksa lagi di alat
      Balasan b;
      xQueueSend(kotakPerintah, &p, portMAX_DELAY);
      xQueueReceive(kotakBalasan, &b, portMAX_DELAY);
      balas = b.teks;
    }
  }
}

// ===== Tugas 2: loop(). Cuma di sini relay digerakkan. =====

RelayAman kipas(PIN_RELAY);
Preferences simpanan;       // tetap ada walaupun listrik mati
DHT sensor(PIN_SENSOR, DHT11);
Jadwal jadwal;
AturanSuhu aturan;          // yang dipakai cuma salah satu: jadwal atau suhu
Perintah draf;              // menunggu dijawab "ya"
bool menyala = false;
bool sedangJadwal = false;  // sekarang di dalam waktu jadwal
unsigned long sejak = 0, lama = 0;

const unsigned long SENSOR_HILANG = 60000;  // semenit tidak terbaca, kipas dimatikan
const unsigned long BACAAN_BASI = 10000;    // lebih tua dari 10 detik tidak dilaporkan
float suhu = 0, lembap = 0;
unsigned long terbaca = 0;  // kapan sensor terakhir terbaca. 0 berarti belum pernah
bool panas = false;
bool olehSuhu = false;      // kipas dinyalakan oleh aturan suhu, bukan oleh orang

// Dititipkan ke tugas 1, terkirim paling lama sekitar 20 detik lagi.
// Internet mati? Tidak dikirim, daripada kabarnya sampai waktu sudah basi.
void kabari(const String &teks) {
  Serial.println(teks);
  if (!KIRIM_KABAR || WiFi.status() != WL_CONNECTED) return;
  Balasan b;
  strlcpy(b.teks, teks.c_str(), sizeof b.teks);
  xQueueOverwrite(kotakKabar, &b);  // cukup kabar yang terbaru
}

String angka(float x) {  // 26.7 menjadi "26,7"
  char teks[12];
  snprintf(teks, sizeof teks, "%.4g", x);
  String s = teks;
  s.replace('.', ',');
  return s;
}

void nyalakan(unsigned long detik) {
  kipas.mati();  // supaya hitungannya mulai dari nol
  kipas.batas(detik);
  kipas.nyala();
  menyala = true;
  olehSuhu = false;
  sejak = millis();
  lama = detik * 1000;
}
void matikan() { kipas.mati(); menyala = olehSuhu = false; }

// Menyalakan kipas saat waktu jadwalnya dimulai. Tidak perlu internet.
// Dimatikan orang di tengah jadwal? Tetap mati sampai jadwal berikutnya.
void ikutiJadwal() {
  struct tm t;
  if (!getLocalTime(&t, 0)) return;  // jamnya belum diketahui
  int hari = (t.tm_wday + 6) % 7;    // Senin = 0
  int kini = hari * SEHARI + t.tm_hour * 60 + t.tm_min;
  int sisa = sisaJadwal(jadwal, kini);
  if (sisa && !sedangJadwal) {
    nyalakan(max(1, sisa * 60 - t.tm_sec));
    kabari("Jadwalnya mulai. Kipas kunyalakan.");
  }
  sedangJadwal = sisa > 0;
}

bool sensorSehat() { return terbaca && millis() - terbaca < BACAAN_BASI; }

// Membaca sensor, lalu menyalakan atau mematikan kipas. Tidak perlu internet.
// Dimatikan orang waktu masih panas? Tetap mati sampai kamarnya dingin dulu.
void ikutiSuhu() {
  float c = sensor.readTemperature(), l = sensor.readHumidity();
  if (isnan(c) || isnan(l)) {  // coba lagi nanti
    Serial.println("Sensor suhu tidak terbaca. Cek kabelnya.");
    return;
  }
  suhu = c;
  lembap = l;
  terbaca = millis();
  if (!aturan.nyala) return;
  bool tadi = panas;
  panas = sedangPanas(aturan, suhu, tadi);
  if (panas && !tadi) {
    nyalakan(SENSOR_HILANG / 1000);
    olehSuhu = true;
    kabari("Suhu " + angka(suhu) + "°C. Kipas kunyalakan.");
  }
  if (!panas && olehSuhu) {
    matikan();
    kabari("Suhu " + angka(suhu) + "°C. Kipas kumatikan.");
  }
  // Tiap terbaca, waktunya ditambah semenit. Sensor rusak? Kipas mati sendiri.
  if (olehSuhu) kipas.batas((millis() - sejak + SENSOR_HILANG) / 1000);
}

// Aturan baru selalu menggantikan yang lama.
void pakaiAturan(const Jadwal &j, const AturanSuhu &a) {
  jadwal = j;
  aturan = a;
  simpanan.putBytes("jadwal", &jadwal, sizeof jadwal);
  simpanan.putBytes("suhu", &aturan, sizeof aturan);
  if (olehSuhu) matikan();
  sedangJadwal = panas = false;
  ikutiJadwal();
  ikutiSuhu();
  xQueueReset(kotakKabar);  // keadaannya sudah ada di balasan
}

String teksSuhu() {
  if (!sensorSehat()) return "\nSensor suhu tidak terbaca.";
  return "\nSuhu " + angka(suhu) + "°C, lembap " + angka(lembap) + "%.";
}

String keadaanKipas() {
  if (!menyala) return "Kipas mati.";
  if (olehSuhu && !sensorSehat()) return "Kipas masih nyala, sebentar lagi mati sendiri.";
  if (olehSuhu) return "Kipas nyala sampai suhunya " + angka(aturan.mati) + "°C.";
  unsigned long lewat = millis() - sejak;
  unsigned long sisa = lewat < lama ? (lama - lewat + 59999) / 60000 : 0;
  return "Kipas nyala, sisa " + String(sisa) + " menit.";
}
String keadaan() { return keadaanKipas() + teksSuhu(); }

String teksJadwal(const Jadwal &j) {
  char teks[480];
  tulisJadwal(j, teks, sizeof teks);
  return teks;
}
String teksAturan(const AturanSuhu &a) {
  return "- Nyala mulai " + angka(a.nyala) + "°C\n- Mati di " + angka(a.mati) + "°C";
}

// Balasannya dibuat setelah relay bergerak, dari keadaan yang sebenarnya.
String jalankan(const Perintah &p) {
  Perintah menunggu = draf;
  draf = Perintah();  // "ya" cuma berlaku untuk pertanyaan yang baru saja
  struct tm t;
  switch (p.aksi) {
    case NYALA: nyalakan(p.menit * 60UL); return keadaan();
    case MATI: matikan(); return keadaan();
    case CEK: return keadaan();
    case JADWAL:
      draf = p;
      return "Jadwalnya begini?\n" + teksJadwal(p.jadwal) + (aturan.nyala ? "\nAturan suhu yang lama diganti." : "") + "\nBalas ya atau tidak.";
    case SUHU:
      draf = p;
      return "Aturannya begini?\n" + teksAturan(p.suhu) + (jadwal.jumlah ? "\nJadwal yang lama diganti." : "") + "\nBalas ya atau tidak.";
    case SUHU_ANEH: return "Suhunya harus antara 15 dan 45°C, dan angka nyala lebih tinggi dari angka mati. Aturan tidak diubah.";
    case GABUNG: return "Baru bisa salah satu, jadwal atau suhu. Aturan tidak diubah.";
    case KELAMAAN: return "Paling lama 12 jam sekali menyala. Jadwal tidak diubah.";
    case SEKALI: return "Baru bisa jadwal yang berulang tiap minggu. Jadwal tidak diubah.";
    case YA:
      if (menunggu.aksi == TOLAK) return "Tidak ada aturan yang menunggu jawaban.";
      pakaiAturan(menunggu.jadwal, menunggu.suhu);
      return (menunggu.aksi == SUHU ? "Aturan suhu dipakai. " : "Jadwal dipakai. ") + keadaan();
    case BATAL: return menunggu.aksi != TOLAK ? "Batal. Aturan tidak diubah." : "Tidak ada yang dibatalkan.";
    case LIHAT:
      if (aturan.nyala) return teksAturan(aturan) + teksSuhu();
      if (!jadwal.jumlah) return "Belum ada jadwal atau aturan suhu.";
      return teksJadwal(jadwal) + (getLocalTime(&t, 0) ? "" : "\nJamnya belum diketahui, jadi belum jalan.");
    case HAPUS: pakaiAturan(Jadwal(), AturanSuhu()); return "Jadwal dan aturan suhu dihapus. " + keadaan();
    default: return "Maaf, tidak paham. Kipas tidak diubah.";
  }
}

void setup() {
  Serial.begin(115200);
  Serial.setTxTimeoutMs(0);  // jangan menunggu kalau Monitor tidak dibuka
  kipas.mulai();
  sensor.begin();
  pinMode(PIN_TOMBOL, INPUT_PULLUP);
  simpanan.begin("kipas");
  Jadwal lama;
  bool utuh = simpanan.isKey("jadwal") && simpanan.getBytes("jadwal", &lama, sizeof lama) == sizeof lama;
  if (utuh && lama.jumlah >= 0 && lama.jumlah <= JADWAL_TERBANYAK && !jadwalKelamaan(lama)) jadwal = lama;
  AturanSuhu a;
  utuh = simpanan.isKey("suhu") && simpanan.getBytes("suhu", &a, sizeof a) == sizeof a;
  if (utuh && aturanWajar(a)) aturan = a;
  WiFi.begin(WIFI_NAMA, WIFI_SANDI);
  setenv("TZ", ZONA, 1);
  tzset();
  kotakPerintah = xQueueCreate(1, sizeof(Perintah));
  kotakBalasan = xQueueCreate(1, sizeof(Balasan));
  kotakKabar = xQueueCreate(1, sizeof(Balasan));
  xTaskCreate(tungguPesan, "pesan", 12288, NULL, 1, NULL);
}

void loop() {
  static bool dulu = HIGH, tersambung = false;
  static unsigned long terakhir = 0, bacaan = 0;
  if (tersambung != (WiFi.status() == WL_CONNECTED)) {
    tersambung = !tersambung;
    if (tersambung) configTzTime(ZONA, "time.google.com", "pool.ntp.org");  // jam dari internet
    Serial.println(tersambung ? "Wi-Fi tersambung. Kirim pesan ke bot kalian." : "Wi-Fi terputus.");
  }
  Perintah p;
  if (xQueueReceive(kotakPerintah, &p, 0)) {
    Balasan b;
    strlcpy(b.teks, jalankan(p).c_str(), sizeof b.teks);
    Serial.println(b.teks);
    xQueueSend(kotakBalasan, &b, 0);
  }
  if (millis() - terakhir >= 1000) {
    terakhir = millis();
    ikutiJadwal();
  }
  if (millis() - bacaan >= 2500) {  // DHT11 perlu jeda 2 detik lebih
    bacaan = millis();
    ikutiSuhu();
  }
  if (kipas.cek()) {
    kabari(olehSuhu ? "Sensor suhu tidak terbaca. Kipas kumatikan." : "Waktunya habis. Kipas kumatikan.");
    menyala = olehSuhu = panas = false;  // masih panas? Aturan suhu menyalakannya lagi
  }
  bool kini = digitalRead(PIN_TOMBOL);  // tetap bekerja tanpa internet
  if (dulu == HIGH && kini == LOW) {
    menyala ? matikan() : nyalakan(3600);
    Serial.println(menyala ? "tombol: nyala" : "tombol: mati");
    delay(200);
  }
  dulu = kini;
  delay(5);  // memberi giliran ke tugas lain
}
