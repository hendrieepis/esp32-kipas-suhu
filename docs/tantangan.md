# Tantangan

Dari yang paling mudah.

## 1. Jaraknya lebih lebar

Kalau kalian cuma menyebut satu angka, jaraknya 2 derajat. Ubah jadi 3, supaya relay lebih jarang berbunyi.

Petunjuk: ada di `lengkapi`, di `server/Kode.gs`. Angka 2-nya muncul **dua kali**. Kenapa dua-duanya harus diganti?

**Coba buktikan:** kirim "kalau suhunya di atas 31 nyalain sendiri ya". Aturannya harus nyala 31, mati 28.

## 2. Kabar cuma untuk yang penting

`KIRIM_KABAR` mematikan semua kabar, termasuk "Sensor suhu tidak terbaca". Padahal yang itu penting. Bagaimana supaya kabar nyala dan mati diam, tapi kabar sensor tetap terkirim?

<details markdown="1">
<summary>Lihat jawabannya</summary>

Di `src/main.cpp`, tambahkan satu pilihan di `kabari`:

```cpp
void kabari(const String &teks, bool penting = false) {
  Serial.println(teks);
  if ((!KIRIM_KABAR && !penting) || WiFi.status() != WL_CONNECTED) return;
```

Lalu di `loop()`, bagian `kipas.cek()`:

```cpp
    kabari(olehSuhu ? "Sensor suhu tidak terbaca. Kipas kumatikan." : "Waktunya habis. Kipas kumatikan.", olehSuhu);
```

`bool penting = false` artinya: kalau tidak disebut, dianggap tidak penting. Jadi pemanggil yang lain tidak perlu diubah.

</details>

**Coba buktikan:** isi `KIRIM_KABAR` dengan `false`, lalu ulangi [langkah 13](langkah.md#13-cabut-sensornya).

## 3. "Tiap malam, tapi kalau panas saja"

Ini yang paling seru: jadwal **dan** suhu sekaligus.

> tiap malam jam 10 sampai 4 pagi, tapi kalau di atas 29 derajat aja

Sekarang botnya menolak. Pikirkan dulu: siapa yang boleh menyalakan kipas, jadwalnya atau suhunya?

<details markdown="1">
<summary>Lihat jawabannya</summary>

Suhunya. Jadwal cuma jadi **pintu**: di luar jamnya, kamar dianggap tidak panas.

**Di `server/Kode.gs`**, ganti baris `{"kipas":"gabung"}` di dalam `ATURAN`:

```js
{"kipas":"gabung","isi":[...],"nyala":29,"mati":null} kalau jam atau hari digabung dengan suhu, misalnya "tiap malam, tapi kalau panas saja". Isinya seperti jadwal, angkanya seperti aturan suhu.
```

Lalu di `rapikan`, hapus `"gabung"` dari daftar di baris pertama, dan ganti bagian jadwalnya:

```js
  if (["jadwal", "gabung"].includes(j.kipas) && Array.isArray(j.isi) && j.isi.length <= 6)
    return { ...(j.kipas === "gabung" ? lengkapi(j.nyala, j.mati) : {}), kipas: j.kipas, isi: j.isi.map((r) => ({ hari: r.hari.map(Number), mulai: jam(r.mulai), selesai: jam(r.selesai) })) };
```

**Di `include/perintah.h`**, hapus `{"gabung", GABUNG}` dari daftar `POLOS`, lalu tambahkan sebelum bagian `"suhu"`:

```cpp
  if (!strcmp(kipas, "gabung")) {
    if (bacaJadwal(j["isi"], p.jadwal) && bacaSuhu(j, p.suhu) && aturanWajar(p.suhu))
      p.aksi = jadwalKelamaan(p.jadwal) ? KELAMAAN : GABUNG;
    return p;
  }
```

**Di `src/main.cpp`**, empat tempat. Di `ikutiJadwal`, jadwal tidak menyalakan kipas kalau ada aturan suhu:

```cpp
  if (sisa && !sedangJadwal && !aturan.nyala) {
```

Di `ikutiSuhu`, ini pintunya:

```cpp
  panas = (!jadwal.jumlah || sedangJadwal) && sedangPanas(aturan, suhu, tadi);
```

Di `jalankan`, ganti `case GABUNG` supaya bertanya dulu:

```cpp
    case GABUNG:
      draf = p;
      return "Aturannya begini?\n" + teksJadwal(p.jadwal) + "\nCuma di jam itu:\n" + teksAturan(p.suhu) + "\nBalas ya atau tidak.";
```

Dan di `case LIHAT`, tampilkan dua-duanya:

```cpp
      if (aturan.nyala) return (jadwal.jumlah ? teksJadwal(jadwal) + "\n" : "") + teksAturan(aturan) + teksSuhu();
```

Kenapa `pakaiAturan` tidak perlu diubah? Dari dulu dia menyimpan jadwal **dan** suhu. Selama ini salah satunya saja yang kosong.

</details>

**Coba buktikan:** buat aturan dengan jam yang mulai beberapa menit lagi, lalu jepit sensornya. Sebelum jamnya, kipas harus diam.

**Yang perlu diingat:** karena sekarang memakai jam, alatnya perlu internet sebentar setelah listrik mati, seperti di episode 5.

`uji/uji_server.mjs` dan `uji/uji.cpp` masih mengharapkan jawaban yang lama untuk "gabung", jadi bagian itu akan gagal. Mengubah ujinya termasuk tantangan ini.
