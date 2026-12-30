# Bedah kode server

Semuanya ada di satu file, `server/Kode.gs`. Halaman ini membahas yang **baru** untuk suhu.

Bagian lama sudah dibedah di episode sebelumnya: [jadwal dan penyaring jawaban](https://hendrieepis.github.io/esp32-jadwal-kalimat/kode-server/), dan [voice note](https://hendrieepis.github.io/esp32-voice-note/kode-server/).

## 1. Aturan baru untuk AI

Di dalam `ATURAN`, ditambahkan bagian ini:

```js
Aturan suhu, supaya kipas menyala sendiri tiap kali kamarnya panas:
{"kipas":"suhu","nyala":30,"mati":27}
- nyala: mulai menyala di suhu ini. mati: berhenti di suhu ini.
- Tulis cuma angka yang disebut pengguna. Yang tidak disebut diisi null, jangan mengarang.
- Harus ada maksud "sendiri", "otomatis", atau "kalau suhunya". Cuma mengeluh gerah berarti nyala sekarang.
- Angkanya bisa ditulis dengan huruf. "Nyala di tiga puluh satu, mati di dua puluh enam" berarti nyala 31, mati 26.
- Minta menyala waktu dingin berarti {"kipas":"tolak"}.
```

Tiap baris ada alasannya:

| Baris | Tanpa baris itu |
|---|---|
| "jangan mengarang" | AI bisa mengisi sendiri angka yang tidak kalian sebut |
| "Harus ada maksud sendiri" | "panas banget kamarku" bisa dikira aturan, padahal minta dinyalakan sekarang |
| "Angkanya bisa ditulis dengan huruf" | "tiga puluh dua" kadang ditolak. Ini benar terjadi waktu kami menguji |
| "Minta menyala waktu dingin" | kipas bisa menyala terbalik |

## 2. Mengisi angka yang kurang

```js
function lengkapi(nyala, mati) {
  if (typeof nyala !== "number") nyala = typeof mati === "number" ? mati + 2 : 30;
  if (typeof mati !== "number") mati = nyala - 2;
  return { kipas: "suhu", nyala, mati };
}
```

Baca pelan-pelan:

1. Angka nyala tidak ada? Kalau angka mati ada, pakai angka mati ditambah 2. Kalau dua-duanya tidak ada, pakai 30.
2. Angka mati tidak ada? Pakai angka nyala dikurangi 2.
3. Kirim keduanya.

`typeof nyala !== "number"` artinya "kalau nyala bukan angka". Dengan begitu `null`, tulisan, atau kosong diperlakukan sama.

**Kenapa tidak AI saja yang mengisi?** AI bagus untuk memahami kalimat. Tapi hitungan "kurangi 2" cukup dikerjakan program biasa: gratis, dan hasilnya selalu sama.

## 3. Disaring dulu

```js
  if (j.kipas === "suhu") return lengkapi(j.nyala, j.mati);
```

Baris ini ada di `rapikan`, pintu keluar semua jawaban AI. Yang lewat cuma `kipas`, `nyala`, dan `mati`. Kalau AI menambahkan hal lain, tidak ikut terkirim ke alat.

## 4. Jadwal dicampur suhu

```js
{"kipas":"gabung"} kalau jam atau hari digabung dengan suhu, misalnya "tiap malam, tapi kalau panas saja".
```

Alat ini baru bisa salah satu. Daripada AI memilih sendiri lalu setengah keinginan kalian hilang diam-diam, kalimat seperti itu diberi nama sendiri. Botnya lalu menjawab jujur: "Baru bisa salah satu, jadwal atau suhu."

Mau membuatnya bisa dua-duanya? Itu [tantangan ketiga](tantangan.md#3-tiap-malam-tapi-kalau-panas-saja).

## 5. Kabar otomatis lewat pintu lama

```js
  if (typeof p.balas === "string" && p.balas) kirimBalasan(p.balas.slice(0, 600));
  const pesan = ambilPesan();
```

Tidak ada kode baru untuk kabar otomatis. Sejak episode 3, alat sudah menitipkan `balas` tiap kali menghubungi server. Dulu isinya selalu jawaban. Sekarang boleh juga kabar.

Perhatikan urutannya: kabar dikirim **sebelum** server mengambil pesan baru, jauh sebelum `tanyaAI`. Itu sebabnya kabar tidak memakai token.

## Mengubah server

Setelah mengubah `Kode.gs`: **Deploy**, **Manage deployments**, ikon pensil, **New version**, lalu **Deploy**.

Sebelum itu, uji dulu di laptop. Perlu Node.js, tapi tidak perlu internet atau kunci:

```bash
node uji/uji_server.mjs
```

[Lanjut ke kode alatnya](kode-alat.md){ .tombol }
