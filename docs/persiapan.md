# Yang disiapkan

| Barang | Keterangan |
|---|---|
| Papan relay ESP32-C6 | relay di pin 19 dan tombol BOOT di pin 9, sama seperti episode 1 dan 3 sampai 6 |
| **Sensor DHT11** | pilih yang berupa **modul** dengan 3 kaki |
| **3 kabel jumper** | siapkan beberapa cadangan. [Ini alasannya](kabel.md) |
| **Multimeter** | untuk mengetes kabel. Yang murah pun cukup |
| Kabel USB data | kabel yang cuma untuk mengisi daya tidak bisa dipakai |
| Akun Telegram dan akun Google | gratis |
| Kunci DeepSeek dan sedikit saldo | kalau belum punya, ikuti [langkah 2 di episode 1](https://hendrieepis.github.io/esp32-remote-kalimat/langkah/#2-buat-kunci-deepseek) |
| VS Code dan PlatformIO | kalau belum ada, ikuti [langkah 0 di episode 1](https://hendrieepis.github.io/esp32-remote-kalimat/langkah/#0-pasang-alatnya-sekali-saja) |
| Wi-Fi 2,4 GHz | dipakai waktu menerima perintah. Aturan suhunya tetap jalan tanpa Wi-Fi |

Tipe ESP32 lain juga bisa, tapi `PIN_RELAY`, `PIN_TOMBOL`, `PIN_SENSOR`, dan isi `platformio.ini` harus disesuaikan.

**Sensornya punya 4 kaki dan tidak ada papan kecilnya?** Itu DHT11 tanpa modul. Biasanya perlu tambahan resistor sekitar 10 kΩ antara kaki data dan VCC. Di modul 3 kaki, resistornya umumnya sudah terpasang.

## DHT11 seteliti apa?

Menurut datasheet-nya, suhunya bisa meleset sekitar 2 derajat. Untuk kipas, itu cukup. Untuk inkubator telur atau menyimpan obat, tidak.

Jadi angka 30 di layar mungkin sebenarnya 28 atau 32. Yang penting kalian memilih angka berdasarkan **bacaan sensor kalian sendiri**.

## Pilih jalan kalian

| Keadaan kalian | Mulai dari |
|---|---|
| Baru mulai di episode ini | [langkah 1](langkah.md#1-ambil-programnya), kerjakan semuanya |
| Alat episode 5 atau 6 sudah jalan | [jalan pintas](langkah.md#jalan-pintas-dari-episode-5-atau-6) |

## Istilah yang akan muncul

| Istilah | Artinya di sini |
|---|---|
| **Server** | program kecil di Google yang memegang rahasia dan berbicara dengan AI |
| **Kartu** | kode panjang yang dibawa alat, supaya server tahu itu alat kalian |
| **JSON** | cara menulis data yang gampang dibaca program, misalnya `{"kipas":"mati"}` |
| **Token AI** | satuan pemakaian AI yang dibayar. Beda dengan **token bot**, yang fungsinya seperti kunci |
| **Histeresis** | memakai dua batas, satu untuk menyala dan satu untuk mati |
| **Ohm (Ω)** | satuan hambatan. Kabel yang bagus mendekati 0 |

!!! warning "Hati-hati"

    - **Jangan dipakai untuk kompor atau pemanas.** Sensornya bisa salah baca, AI bisa salah paham.
    - **Cabut USB sebelum memasang atau melepas kabel sensor.**
    - **Kipas listrik PLN?** Jangan menyentuh papannya waktu tersambung. Untuk belajar, pakai kipas USB.

[Lanjut ke langkah demi langkah](langkah.md){ .tombol }
