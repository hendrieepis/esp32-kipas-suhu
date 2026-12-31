# Kipas yang merasakan suhu: ESP32-C6 + DHT11 + Telegram + AI

![Kamar panas, kipas nyala sendiri](docs/gambar/kamar-panas.png)

Kirim "kalau kamar lebih dari 30 derajat nyalain, kalau sudah 27 matiin" ke bot. AI menulis aturannya sekali, lalu ESP32-C6 yang menjaga terus, bahkan waktu internet mati.

**Tutorial lengkap: https://hendrieepis.github.io/esp32-kipas-suhu/**

![Blok diagram cara kerja](docs/gambar/alur.svg)

## Cara singkat

1. Cabut USB. Sambungkan DHT11: VCC ke 3V3, GND ke GND, DATA ke pin 6.
2. **Sudah punya [episode 4](https://github.com/hendrieepis/esp32-jadwal-kalimat) atau [5](https://github.com/hendrieepis/esp32-voice-note)?** Salin `include/secrets.h` yang lama, upload program ini, lalu ganti isi `Code.gs` dengan `server/Kode.gs` dan terbitkan **New version**.
3. **Baru mulai di sini?** Ikuti [langkah demi langkah](https://hendrieepis.github.io/esp32-kipas-suhu/langkah/).

**Sensor tidak terbaca?** [Tes kabel jumpernya dulu](https://hendrieepis.github.io/esp32-kipas-suhu/kabel/), baru bongkar programnya.

**Chat terlalu ramai?** Ganti `KIRIM_KABAR` jadi `false` di `src/main.cpp`. Kabar otomatis tidak memakai token AI, yang memakai adalah kalimat yang kalian kirim.

**Jangan dipakai untuk kompor atau pemanas.**

## Uji di laptop

```bash
node uji/uji_server.mjs                              # tanpa internet, tanpa kunci
DEEPSEEK_API_KEY=... node uji/uji_kalimat.mjs        # tiap kalimat 5 kali
```

Video: [episode 6 seri ESP32 + AI](https://youtu.be/0myHXca0C4c). Lanjutan dari [esp32-voice-note](https://github.com/hendrieepis/esp32-voice-note). Lisensi: [MIT](LICENSE).
