# Kalau ada masalah

Buka **Monitor** di PlatformIO dulu. Hampir semua jawabannya ada di sana.

## Sensornya

| Yang terjadi | Yang dilakukan |
|---|---|
| "Sensor suhu tidak terbaca." | [tes kabelnya dulu](kabel.md), baru periksa yang lain |
| Kadang terbaca, kadang tidak | biasanya kabel hampir putus. Goyangkan sambil dites |
| Modulnya panas waktu disentuh | cabut USB segera. VCC dan GND kemungkinan tertukar |
| Suhunya beda dengan termometer lain | DHT11 bisa meleset sekitar 2 derajat. Sesuaikan angka aturannya |
| Suhunya terus lebih tinggi | sensornya terlalu dekat dengan ESP32 atau adaptor. Jauhkan |
| Alatnya restart sendiri, dan di monitor muncul `Interrupt wdt timeout` | programnya masih versi lama. Ambil yang terbaru dari GitHub, lalu upload lagi. [Penjelasannya](kode-alat.md#kenapa-tidak-memakai-library) |
| Lembapnya melonjak | wajar kalau habis dipegang atau ditiup |

## Aturan suhunya

| Yang terjadi | Yang dilakukan |
|---|---|
| Sudah panas, kipasnya diam | tanya "aturan suhunya apa?". Tadi dimatikan orang? Dia menunggu kamarnya dingin dulu |
| Kipas menyala, padahal suhunya di bawah angka nyala | wajar, belum sampai angka mati. [Alasannya di sini](cara-kerja.md#kenapa-dua-angka) |
| Terlalu sering nyala dan mati | jauhkan kedua angkanya, misalnya 30 dan 26 |
| Kipas tidak pernah mati | angka matinya lebih rendah dari suhu terdingin di kamar kalian. Naikkan |
| Mati sendiri setelah semenit | sensornya tidak terbaca |
| Aturannya hilang | kalian membuat jadwal baru, atau belum menjawab `ya` |

## Bot-nya menjawab, tapi

| Jawabannya | Yang dilakukan |
|---|---|
| "Suhunya harus antara 15 dan 45°C, dan angka nyala lebih tinggi dari angka mati." | perbaiki angkanya, jaraknya paling sedikit 1 derajat |
| "Baru bisa salah satu, jadwal atau suhu." | pilih satu, atau kerjakan [tantangan 3](tantangan.md#3-tiap-malam-tapi-kalau-panas-saja) |
| "Tidak ada aturan yang menunggu jawaban." | kalian mengirim pesan lain sebelum `ya`. Kirim lagi aturannya |
| "Maaf, tidak paham." untuk kalimat suhu | servernya masih versi lama. **Deploy**, **Manage deployments**, pensil, **New version** |
| "Jatah hari ini habis." | tunggu besok, atau naikkan `JATAH_HARIAN` lalu terbitkan versi baru |
| "Saldo AI habis." | isi saldo DeepSeek. Aturan suhunya tetap jalan |
| "AI tidak menjawab. Kipas tidak diubah." | cek `DEEPSEEK_API_KEY` di Script Properties |

## Kabar otomatisnya

| Yang terjadi | Yang dilakukan |
|---|---|
| Chat terlalu ramai | ganti `KIRIM_KABAR` jadi `false`. [Caranya di langkah 14](langkah.md#14-pilih-kabar-otomatis-atau-tidak) |
| Sudah diganti, masih ramai | belum di-upload ulang ke alat |
| Kabarnya telat | wajar, bisa sampai sekitar 20 detik |
| Ada kejadian yang tidak dikabarkan | internetnya sedang mati, atau ada kabar yang lebih baru. Yang dikirim cuma yang terakhir |

## Bot-nya diam saja

| Di monitor | Yang dilakukan |
|---|---|
| `Wi-Fi terputus.`, atau tidak ada tulisan Wi-Fi | cek `WIFI_NAMA` dan `WIFI_SANDI`. Harus Wi-Fi 2,4 GHz |
| `Server tidak menjawab` | cek internet, dan pastikan `SERVER_URL` berakhiran `/exec`. **Who has access** harus **Anyone** |
| `{"galat":"kartu"}` | `KARTU` harus yang terakhir dibuat, dan `NAMA_ALAT` di `secrets.h` harus sama dengan di `Kode.gs` |
| `{"galat":"pemilik"}` | `ID_PEMILIK` belum diisi |
| `{"galat":"server"}` | biasanya `TOKEN_BOT` salah, atau dua alat memakai satu bot |

Masalah voice note? Lihat [episode 6](https://hendrieepis.github.io/esp32-voice-note/masalah/). Jadwal? [Episode 5](https://hendrieepis.github.io/esp32-jadwal-kalimat/masalah/). Kabel USB atau upload? [Episode 1](https://hendrieepis.github.io/esp32-remote-kalimat/masalah/).
