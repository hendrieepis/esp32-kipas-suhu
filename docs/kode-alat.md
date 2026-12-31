# Bedah kode alat

| File | Isinya |
|---|---|
| `include/suhu.h` | **baru**: aturan suhu dan cara membandingkannya |
| `include/dht11.h` | **baru**: membaca sensornya |
| `include/jadwal.h` | jadwal, dari [episode 4](https://hendrieepis.github.io/esp32-jadwal-kalimat/kode-alat/) |
| `include/perintah.h` | memeriksa jawaban dari server |
| `src/main.cpp` | Wi-Fi, sensor, relay, dan tombol |

## 1. Aturannya cuma dua angka

```cpp
struct AturanSuhu {
  float nyala = 0;  // mulai menyala di suhu ini. 0 berarti tidak ada aturan
  float mati = 0;   // berhenti di suhu ini
};
```

`struct` itu seperti formulir: beberapa isian yang dibawa bersama. `float` berarti angkanya boleh berkoma, misalnya 29,5.

## 2. Masuk akal tidak?

```cpp
inline bool aturanWajar(const AturanSuhu &a) {
  return a.mati >= SUHU_TERENDAH && a.nyala <= SUHU_TERTINGGI && a.nyala - a.mati >= 1;
}
```

Tiga syarat, semuanya harus benar: angka mati paling rendah 15, angka nyala paling tinggi 45, dan jaraknya paling sedikit 1 derajat.

AI dan server sudah menyaring, tapi alat tetap memeriksa sendiri. Yang menggerakkan relay harus yang paling hati-hati.

## 3. Panas atau tidak?

Ini jantungnya episode ini:

```cpp
inline bool sedangPanas(const AturanSuhu &a, float suhu, bool tadi) {
  if (suhu >= a.nyala) return true;
  if (suhu <= a.mati) return false;
  return tadi;
}
```

1. Sudah sampai angka nyala? Panas.
2. Sudah turun sampai angka mati? Tidak panas.
3. Di antaranya? Kembalikan `tadi`, yaitu jawaban sebelumnya.

Coba ikuti dengan aturan 30 dan 27:

| Suhu | `tadi` | Hasilnya | Karena |
|---|---|---|---|
| 28 | tidak | tidak | di antara, ikut `tadi` |
| 30,2 | tidak | **panas** | lewat 30 |
| 28 | panas | panas | di antara, ikut `tadi` |
| 26,9 | panas | **tidak** | lewat 27 |

Suhu 28 muncul dua kali dengan hasil berbeda. Itulah gunanya `tadi`.

## 4. Membaca sensor

```cpp
  if (!bacaDht11(PIN_SENSOR, suhu, lembap)) {  // coba lagi nanti
    Serial.println("Sensor suhu tidak terbaca. Cek kabelnya.");
    return;
  }
  terbaca = millis();
```

`bacaDht11()` mengisi `suhu` dan `lembap`, lalu menjawab berhasil atau tidak. Tanda `!` berarti "tidak". Gagal? Pergi saja, coba lagi nanti. Angka yang lama tidak berubah.

Berhasil? Catat juga **kapan** terbacanya, dengan `millis()`: jumlah milidetik sejak alat menyala.

### Kenapa tidak memakai library?

**Di video, kodenya masih `sensor.readTemperature()` dari library DHT.** Setelah videonya jadi, kami menemukan masalahnya: alat kami restart sendiri.

DHT11 mengirim angkanya sebagai pulsa yang sangat pendek. Supaya tidak ada yang terlewat, alat berhenti mengurus hal lain selama membaca. Istilahnya, interupsinya dimatikan.

Nah, kalau satu pulsa tetap terlewat, library itu terus menunggu. ESP32-C6 cuma memberi waktu 0,3 detik. Lewat dari itu, programnya dianggap macet, lalu alatnya restart.

Di `include/dht11.h`, menunggunya kita batasi:

```cpp
  while (digitalRead(pin) == keadaan)
    if (micros() - mulai > 200) return -1;
```

Pulsa DHT11 paling lama sekitar 90 mikrodetik. Sudah 200 dan belum berubah? Berhenti, lalu coba lagi 2,5 detik kemudian.

## 5. Bertindak waktu berubah

```cpp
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
```

`panas && !tadi` artinya "sekarang panas, padahal tadi tidak". Jadi kipas dinyalakan sekali, bukan tiap 2,5 detik.

Itu juga yang membuat perintah kalian dihormati. Kalian mematikan kipas waktu masih panas? `tadi` tetap panas, jadi tidak dinyalakan lagi sampai kamarnya sempat dingin.

`olehSuhu` mencatat siapa yang menyalakan. Kipas yang kalian nyalakan sendiri tidak ikut dimatikan waktu dingin.

## 6. Izin semenit

```cpp
  if (olehSuhu) kipas.batas((millis() - sejak + SENSOR_HILANG) / 1000);
```

`kipas.batas()` milik library [RelayAman](https://github.com/hendrieepis/RelayAman): berapa detik relay boleh menyala, dihitung sejak dinyalakan.

- `millis() - sejak`: sudah berapa lama menyala.
- `+ SENSOR_HILANG`: ditambah 60.000 milidetik, yaitu semenit.
- `/ 1000`: dijadikan detik.

Baris ini cuma tercapai kalau sensornya terbaca, karena yang gagal sudah `return` di bagian 4. Tidak terbaca semenit berarti batasnya tidak ditambah, lalu relay mati sendiri.

## 7. Kabar dan sakelarnya

```cpp
void kabari(const String &teks) {
  Serial.println(teks);
  if (!KIRIM_KABAR || WiFi.status() != WL_CONNECTED) return;
  Balasan b;
  strlcpy(b.teks, teks.c_str(), sizeof b.teks);
  xQueueOverwrite(kotakKabar, &b);  // cukup kabar yang terbaru
}
```

1. Selalu tulis ke Monitor.
2. `KIRIM_KABAR` bernilai `false`, atau Wi-Fi mati? Berhenti.
3. Selain itu, taruh di kotak kabar. `xQueueOverwrite` mengganti isi yang lama, jadi yang terkirim cuma kabar terbaru.

**Kenapa ditaruh di kotak, tidak langsung dikirim?** Mengirim bisa makan waktu 20 detik. Kalau langsung, sensor tidak terbaca selama itu. Jadi ada dua tugas: satu mengurus relay dan sensor, satu lagi mengurus internet.

## 8. Sensor diberi jeda

```cpp
  if (millis() - bacaan >= 2500) {  // DHT11 perlu jeda 2 detik lebih
    bacaan = millis();
    ikutiSuhu();
  }
```

DHT11 lambat. Kalau ditanya terlalu sering, jawabannya bacaan lama. Pola `millis()` ini menunggu tanpa menghentikan yang lain, tidak seperti `delay(2500)`.

[Tes kabel jumper](kabel.md){ .tombol }
