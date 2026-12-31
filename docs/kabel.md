# Tes kabel jumper

Halaman ini ada karena kejadian sungguhan waktu episode ini dibuat.

Jam 03.56 suhunya masih terbaca. Jam 04.03, jawabannya begini:

![Bot menjawab sensor suhu tidak terbaca](gambar/tidak-terbaca.png)

Programnya tidak diubah. Ternyata **kabel jumpernya**. Kabelnya diganti yang baru, lalu dites dengan multimeter, dan dari yang baru itu pun banyak yang tidak tersambung. Setelah menemukan yang bagus, jam 04.31:

![Bot menjawab suhu 28,9 derajat](gambar/terbaca-lagi.png)

## Kenapa bisa putus?

Dari luar kabelnya kelihatan mulus. Yang putus kawat di dalamnya, atau sambungan kawat ke ujung logamnya. Mata tidak bisa melihatnya, multimeter bisa.

## Cara mengetesnya

1. **Cabut kabel USB.** Jangan pernah mengukur ohm di rangkaian yang menyala.
2. **Lepaskan kabelnya dari papan dan sensor.** Kalau masih terpasang, yang terukur bisa jalan lain.
3. Putar multimeter ke **ohm (Ω)**, pilih angka terkecil, misalnya 200. Kalau ada gambar suara, mode bunyi lebih enak dipakai.
4. **Tempelkan kedua ujung multimeter satu sama lain dulu.** Angkanya harus mendekati 0. Ini untuk memastikan multimeternya sendiri beres.
5. Tempelkan ke kedua ujung kabel jumper, satu di tiap ujung.
6. Sambil mengukur, **goyangkan kabelnya** pelan-pelan, terutama dekat ujungnya.

| Yang terbaca | Artinya |
|---|---|
| mendekati 0, atau berbunyi | bagus |
| `OL`, atau `1` di sisi kiri layar | putus |
| angkanya besar | sambungannya jelek |
| berubah-ubah waktu digoyang | hampir putus |

Selain baris pertama, singkirkan kabelnya. Jangan dikembalikan ke kotak, nanti terpakai lagi.

**Ujung kabelnya lubang (female)?** Masukkan kaki komponen atau jarum pentul ke lubangnya, lalu ukur di situ.

!!! tip "Tes semuanya sekaligus"

    Baru membeli satu ikat? Tes semuanya sekali, lalu pisahkan yang jelek. Kabel baru tidak selalu bagus.

## Kabelnya bagus, tapi tetap tidak terbaca

Cek berurutan, dari yang paling sering:

1. **Urutan kaki.** Ikuti tulisan di modul, bukan gambar di internet.
2. **Pin data.** Harus di pin 6, sesuai `PIN_SENSOR` di `src/main.cpp`.
3. **Tegangan.** Ukur VCC dan GND di sisi sensor, dengan USB tersambung dan multimeter di mode **volt DC**. Harus sekitar 3,3. Hati-hati, ujungnya jangan saling menyentuh.
4. **Jenis sensor.** Program ini khusus DHT11, yang biasanya biru. DHT22 bentuknya mirip dan biasanya putih, tapi cara menulis angkanya berbeda, jadi hasilnya tidak akan benar.
5. **Sensornya sendiri.** Coba sensor lain kalau ada.

Program justru diperiksa terakhir, apalagi kalau **tadi bisa dan sekarang tidak** padahal kodenya sama.

## Pelajarannya

Waktu ada yang salah, jangan mengganti banyak hal sekaligus. Tes satu bagian, pastikan beres, baru pindah ke bagian berikutnya. Kabel didahulukan karena paling cepat dites.

[Coba tantangannya](tantangan.md){ .tombol }
