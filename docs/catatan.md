# Catatan

## Yang masih harus dijaga

- **DHT11 bisa meleset sekitar 2 derajat.** Itu dari datasheet-nya. Pilih angka dari bacaan sensor kalian sendiri.
- **Jadwal dan suhu cuma bisa salah satu.** Aturan baru menggantikan yang lama.
- **Alat cuma tahu relay-nya, bukan kipasnya.** Kabel kipasnya dicabut orang, dia tetap bilang nyala.
- **Yang diperiksa akunnya, bukan orangnya.** Siapa pun yang memegang HP kalian bisa menyuruh kipasnya.
- **Token dipakai kalimat kalian, bukan kabar otomatis.** [Tabelnya di sini](cara-kerja.md#mana-yang-memakai-token).
- **Jangan untuk kompor atau pemanas.**
- **Proyek Apps Script jangan dibagikan.** Yang bisa mengeditnya bisa membaca kunci dan tokennya.

## Sudah dicoba?

| Yang dicoba | Hasilnya |
|---|---|
| Suhu ditanya lewat Telegram dan server Google asli | dijawab, 28,9 dan 28,5 derajat |
| Aturan 30/29 di alat asli | menyala di 30,2, masih nyala di 29,3, mati di 28,9 |
| Sensor dicabut waktu kipas nyala, di alat asli | kipas mati sendiri |
| Reset waktu aturan sedang dipakai, suhu tiruan | aturannya masih ada, menyala lagi sebelum Wi-Fi tersambung |
| Dimatikan orang waktu masih panas, suhu tiruan | tetap mati |
| Kabar otomatis, di papan dengan Telegram tiruan | terkirim, AI tidak dipanggil |
| Kabar otomatis lewat Telegram asli | belum dicatat |
| 57 kalimat ke AI asli, masing-masing 5 kali | benar semua di pengujian terakhir. AI tetap bisa salah, jadi baca dulu sebelum menekan ya |
| Aturan suhu lewat voice note | belum dicatat |
| Tantangan 2 dan 3 | lolos kompilasi. Terjemahan kalimat di tantangan 3 diuji di laptop. Belum dicoba di papan |
| Dipakai berhari-hari | belum |

## Rujukan

- [Library DHT dari Adafruit](https://github.com/adafruit/DHT-sensor-library), dipakai di video. Programnya sekarang memakai `include/dht11.h`, [ini alasannya](kode-alat.md#kenapa-tidak-memakai-library)
- [RelayAman](https://github.com/hendrieepis/RelayAman)
- [UrlFetchApp](https://developers.google.com/apps-script/reference/url-fetch/url-fetch-app)
- [Dokumentasi DeepSeek](https://api-docs.deepseek.com/)

Videonya: [episode 6 seri ESP32 + AI](https://youtu.be/0myHXca0C4c). Ini lanjutan dari [episode 5, voice note](https://hendrieepis.github.io/esp32-voice-note/).
