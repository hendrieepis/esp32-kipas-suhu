# Langkah demi langkah

Kerjakan berurutan. Tiap langkah ada tanda berhasilnya, jadi kalau macet, kalian tahu macetnya di mana.

Alat episode 5 atau 6 sudah jalan? Langsung ke [jalan pintas](#jalan-pintas-dari-episode-5-atau-6).

| Langkah | Hasilnya |
|---|---|
| [1. Ambil programnya](#1-ambil-programnya) | kodenya ada di laptop |
| [2. Pasang sensornya](#2-pasang-sensornya) | alatnya punya indra |
| [3. Buat bot](#3-buat-bot) | alatnya punya kotak surat |
| [4. Buat proyek servernya](#4-buat-proyek-servernya) | kodenya ada di Google |
| [5. Simpan kunci dan token](#5-simpan-kunci-dan-token) | rahasianya di server |
| [6. Cari nomor kalian](#6-cari-nomor-kalian) | cuma kalian yang dituruti |
| [7. Buat kartu](#7-buat-kartu) | alatnya punya kartu |
| [8. Terbitkan servernya](#8-terbitkan-servernya) | server punya alamat |
| [9. Isi secrets.h dan upload](#9-isi-secretsh-dan-upload) | alat tahu ke mana bertanya |
| [10. Tanya suhunya](#10-tanya-suhunya) | sensornya terbukti terbaca |
| [11. Buat aturannya](#11-buat-aturannya) | aturannya tersimpan di alat |
| [12. Hangatkan dengan jari](#12-hangatkan-dengan-jari) | **klik! kipasnya menyala sendiri** |
| [13. Cabut sensornya](#13-cabut-sensornya) | kipasnya terbukti mati sendiri |
| [14. Pilih: kabar otomatis atau tidak](#14-pilih-kabar-otomatis-atau-tidak) | chat-nya seramai yang kalian mau |

## 1. Ambil programnya

1. Di VS Code, tekan `Ctrl+Shift+P`, ketik `Git: Clone`, lalu tekan Enter.
2. Tempel alamat ini, lalu tekan Enter: `https://github.com/hendrieepis/esp32-kipas-suhu.git`
3. Pilih folder tempat menyimpannya, lalu klik **Open**.

**Berhasil kalau** di sisi kiri terlihat folder `include`, `server`, dan `src`.

## 2. Pasang sensornya

1. **Cabut kabel USB** dari papan.
2. Punya multimeter? [Tes dulu ketiga kabelnya](kabel.md#cara-mengetesnya). Dua menit di sini bisa menghemat satu jam mencari kesalahan.
3. Sambungkan tiga kabelnya:

    | Kaki DHT11 | Ke ESP32-C6 |
    |---|---|
    | VCC, atau `+` | 3V3 |
    | GND, atau `-` | GND |
    | DATA, `OUT`, atau `S` | pin 6 |

    ![VCC ke 3V3, GND ke GND, DATA ke pin 6](gambar/pasang.svg)

4. Cocokkan sekali lagi dengan **tulisan di modul kalian**, bukan dengan urutan di gambar. Urutan kakinya bisa berbeda.
5. Baru colok lagi USB-nya.

**Kenapa 3V3, bukan 5V?** Pin ESP32-C6 dibuat untuk 3,3 volt. Kalau modulnya diberi 5V, kaki datanya bisa ikut 5V.

**Berhasil kalau** modulnya tidak panas waktu disentuh. Panas? Cabut segera, kemungkinan VCC dan GND tertukar.

## 3. Buat bot

Bot itu akun Telegram khusus untuk alat. Membuatnya cukup dengan mengobrol.

1. Di Telegram, cari **BotFather** yang bercentang biru, lalu kirim `/newbot`.
2. Kirim nama botnya, bebas. Misalnya `Kipas Kamar`.
3. Kirim username-nya. Harus berakhiran `bot`, dan cuma boleh huruf, angka, dan garis bawah. Misalnya `nama_kalian_bot`.
4. BotFather membalas dengan token, bentuknya seperti ini:

        Done! Congratulations on your new bot.
        Use this token to access the HTTP API:
        1234567890:HURUF-DAN-ANGKA-PANJANG

5. Buka bot kalian lewat link `t.me/...` di balasan itu, lalu tekan **Start**.

**Berhasil kalau** obrolan dengan bot kalian terbuka. Botnya belum menjawab, dan itu wajar.

**Ditolak "Sorry, this username is invalid"?** Biasanya karena tanda hubung. `nama-kalian-bot` ditolak, `nama_kalian_bot` boleh.

**Tokennya rahasia.** Yang memegangnya bisa membaca pesan dan membalas atas nama bot kalian. Telanjur tersebar? Kirim `/revoke` ke BotFather, lalu pakai token yang baru.

## 4. Buat proyek servernya

1. Buka [script.google.com](https://script.google.com/), lalu klik **New project**.

    ![Tombol New project](gambar/01-proyek-baru.png)

2. Klik "Untitled project" dan beri nama, misalnya `esp32-ai-telegram`.
3. Hapus semua isi `Code.gs` sampai kosong.

    ![Code.gs yang sudah dikosongkan](gambar/02-kosongkan.png)

4. Tempel semua isi `server/Kode.gs`, lalu tekan `Ctrl+S`.

**Berhasil kalau** tulisan "Unsaved changes" hilang.

## 5. Simpan kunci dan token

1. Klik **Project Settings**, ikon gerigi di sisi kiri.

    ![Menu Project Settings](gambar/03-project-settings.png)

2. Gulir ke paling bawah, sampai **Script Properties**, lalu klik **Add script property**.
3. Isi dua baris. Nama di kolom **Property** harus persis, dan **Value** tanpa tanda kutip:

    | Property | Value |
    |---|---|
    | `DEEPSEEK_API_KEY` | kunci DeepSeek |
    | `TOKEN_BOT` | token dari BotFather |

    ![Mengisi DEEPSEEK_API_KEY dan TOKEN_BOT, isinya ditutup](gambar/04-rahasia.png)

4. Klik **Save script properties** (5).

**Kenapa tidak ditulis di kode?** Kode sering disalin, dibagikan, atau masuk screenshot. Kalau terpisah, rahasianya tidak ikut.

## 6. Cari nomor kalian

Siapa saja bisa mengirim pesan ke bot kalian. Jadi server perlu tahu nomor Telegram kalian, supaya yang lain diabaikan.

1. Klik ikon `< >` untuk kembali ke kode (1). Buka pilihan fungsi di sebelah **Debug**, lalu pilih **lihatPengirim** (2).

    ![Memilih lihatPengirim](gambar/05-lihat-pengirim.png)

2. Klik **Run**.

    ![Tombol Run](gambar/06-run.png)

3. Google meminta izin, jadi klik **Review permissions**, lalu pilih akun kalian.

    ![Tombol Review permissions](gambar/07-review.png)

4. Muncul "Google hasn't verified this app"? Pastikan email yang tertulis email kalian sendiri. Klik **Advanced**, lalu **Go to esp32-ai-telegram (unsafe)**.

    ![Peringatan aplikasi belum diverifikasi, emailnya ditutup](gambar/08-belum-diverifikasi.png)

    **Kenapa muncul?** Karena program ini belum didaftarkan ke Google. Aman, karena yang membuat kalian sendiri. Kalau emailnya milik orang lain, jangan dilanjutkan.

5. Izin yang diminta cuma **Connect to an external service**, yaitu untuk menghubungi Telegram dan DeepSeek. Klik **Continue**.

    ![Izin Connect to an external service](gambar/09-izin.png)

6. Sekarang kirim `halo` ke bot kalian. Fungsinya menunggu 20 detik. Terlewat? Klik **Run** lagi, lalu kirim lagi.
7. Nomor kalian muncul di **Execution log**, setelah nama kalian. Salin angkanya.

    ![Nomor pengirim di Execution log, ditutup](gambar/10-nomor.png)

    Di log kalian ada dua baris tambahan di atasnya: nama bot, dan tulisan "Menunggu". Pastikan nama botnya benar.

8. Kembali ke **Project Settings**, tambahkan satu baris lagi: `ID_PEMILIK`, isinya angka tadi. Klik **Save script properties**.

    ![Script Properties dengan ID_PEMILIK](gambar/11-id-pemilik.png)

**Berhasil kalau** di Script Properties sekarang ada tiga baris.

**Muncul `telegram 401`?** Tokennya salah salin. Ambil lagi dari BotFather, lalu perbaiki `TOKEN_BOT`.

## 7. Buat kartu

1. Kembali ke kode, pilih fungsi **buatKartu**, lalu klik **Run**.
2. Salin kode panjang setelah `Kartu untuk kamar-adit:`.

    ![Kartu di Execution log, nomornya ditutup](gambar/12-kartu.png)

**Berhasil kalau** kartunya muncul di **Execution log**.

Kartunya telanjur masuk screenshot? Jalankan `buatKartu` sekali lagi. Yang lama langsung tidak berlaku.

## 8. Terbitkan servernya

1. Klik **Deploy**, lalu **New deployment**.

    ![Menu New deployment](gambar/13-new-deployment.png)

2. Klik gerigi di sebelah **Select type** (1), pilih **Web app** (2).
3. **Execute as** diisi **Me** (3), dan **Who has access** diisi **Anyone** (4). Lalu klik **Deploy** (5).

    ![Pengaturan deployment, emailnya ditutup](gambar/14-deploy.png)

4. Salin **Web app URL** yang berakhiran `/exec`, lalu klik **Done**.

    ![Web app URL, alamatnya ditutup](gambar/15-alamat.png)

**Berhasil kalau** kalian punya alamat yang diawali `https://script.google.com/macros/s/`.

**Kenapa Anyone?** ESP32 tidak bisa login Google. Jadi siapa saja boleh mengetuk, tapi yang tidak punya kartu tidak dibukakan.

**Mau membagikan screenshot?** Tutup juga **Deployment ID**, bukan cuma URL-nya. Isinya sama dengan alamat server kalian.

## 9. Isi secrets.h dan upload

1. Di folder `include`, salin `secrets.example.h` menjadi `secrets.h`.
2. Isi kelimanya, tanda kutipnya jangan dihapus:

        #define WIFI_NAMA "Wi-Fi rumah"
        #define WIFI_SANDI "password-nya"
        #define SERVER_URL "https://script.google.com/macros/s/.../exec"
        #define NAMA_ALAT "kamar-adit"
        #define KARTU "kode panjang dari langkah 7"

3. Simpan, sambungkan papannya, lalu **Upload** dari PlatformIO dan buka **Monitor**.
4. Tidak tinggal di zona WIB? Sebelum upload, ubah satu baris di `src/main.cpp`:

        const char ZONA[] = "WIB-7";  // WITA-8 atau WIT-9, sesuai tempat alatnya

    Tandanya memang minus. Itu cara penulisan zona waktu di ESP32, bukan salah ketik.

**Berhasil kalau** di monitor muncul `Wi-Fi tersambung. Kirim pesan ke bot kalian.`

`NAMA_ALAT` di sini harus sama dengan yang di `Kode.gs`. Token bot dan nomor Telegram kalian **tidak** diisi di sini.

## 10. Tanya suhunya

Kirim ke bot:

> suhu kamarku berapa?

**Berhasil kalau** jawabannya berisi angka, misalnya:

> Kipas mati.<br>
> Suhu 28,9°C, lembap 52%.

**Jawabannya "Sensor suhu tidak terbaca."?** Jangan buru-buru membongkar program. Buka [halaman tes kabel](kabel.md) dulu.

Coba juga jalan yang lama, `nyalain kipasnya` lalu `matiin`. Relay-nya harus berbunyi klik.

## 11. Buat aturannya

Kirim:

> kalau kamar lebih dari 30 derajat nyalain, kalau sudah 27 matiin

Botnya mengulang aturannya, lalu bertanya:

> Aturannya begini?<br>
> \- Nyala mulai 30°C<br>
> \- Mati di 27°C<br>
> Balas ya atau tidak.

Cocokkan angkanya, lalu tekan **ya**.

**Berhasil kalau** botnya menjawab `Aturan suhu dipakai.`

Angkanya boleh tidak lengkap. Yang kurang diisi server:

| Kalimat kalian | Aturannya |
|---|---|
| kalau suhunya di atas 31 nyalain sendiri ya | nyala 31, mati 29 |
| matiin otomatis kalau suhunya sudah 26 | nyala 28, mati 26 |
| nyala otomatis kalau panas | nyala 30, mati 28 |

**Punya jadwal dari episode sebelumnya?** Jadwalnya diganti oleh aturan ini. Botnya mengingatkan sebelum kalian menekan **ya**.

## 12. Hangatkan dengan jari

Menunggu kamar panas terlalu lama. Kita bohongi sensornya.

1. Tanya suhunya. Misalnya 28,9.
2. Buat aturan yang dekat dengan angka itu. Di percobaan kami: `kalau 30 derajat nyalain, 29 matiin`. Lalu tekan **ya**.
3. Jepit badan sensor yang berlubang-lubang dengan dua jari. Jangan menyentuh kakinya.
4. Tunggu sampai relay berbunyi klik.
5. Lepaskan, lalu tunggu lagi.

Ini hasil di alat kami, dalam waktu sekitar semenit:

| Balasan bot | Artinya |
|---|---|
| ![Suhu 30,2, kipas nyala](gambar/uji-a.png) | lewat 30, menyala |
| ![Suhu 29,3, kipas masih nyala](gambar/uji-b.png) | di bawah 30, tapi belum 29, jadi **masih nyala** |
| ![Suhu 28,9, kipas mati](gambar/uji-c.png) | lewat 29, mati |

**Berhasil kalau** kipasnya menyala dan mati tanpa kalian suruh.

Baris kedua yang paling penting. [Penjelasannya di sini](cara-kerja.md#kenapa-dua-angka).

## 13. Cabut sensornya

Bagaimana kalau sensornya lepas waktu kipas sedang menyala? Kita buktikan.

1. Jepit lagi sensornya sampai kipas menyala.
2. Lepaskan **kabel DATA saja**, ujung yang di sensor. VCC dan GND jangan disentuh.
3. Setelah 10 detik, tanya suhunya. Jawabannya harus:

    > Kipas masih nyala, sebentar lagi mati sendiri.<br>
    > Sensor suhu tidak terbaca.

4. Tunggu sampai semenit.

**Berhasil kalau** kipasnya mati sendiri. Setelah itu cabut USB, pasang lagi kabelnya, lalu colok lagi.

Aturannya tidak hilang. Aturan itu tersimpan di alat walaupun listriknya dicabut.

## 14. Pilih: kabar otomatis atau tidak

Tiap kipas menyala atau mati sendiri, botnya memberi kabar:

> Suhu 30,2°C. Kipas kunyalakan.

Kabar ini **tidak memakai token AI**. Tapi kalau suhunya sering naik turun, chat-nya bisa ramai.

Tidak suka? Buka `src/main.cpp`, cari baris ini:

```cpp
const bool KIRIM_KABAR = true;  // false kalau chat-nya terlalu ramai
```

Ganti `true` jadi `false`, simpan, lalu **Upload** lagi. Kipasnya tetap bekerja seperti biasa, cuma tidak bercerita.

**Berhasil kalau** kipasnya menyala sendiri tanpa ada pesan baru di Telegram.

Pilihan di tangan kalian. Mau tahu mana yang memakai token? [Tabelnya di sini](cara-kerja.md#mana-yang-memakai-token).

## Jalan pintas dari episode 5 atau 6

Kali ini **alat dan servernya sama-sama diganti**. Bot, kunci, token, nomor, dan kartunya tetap yang lama.

**Alatnya:**

1. Kerjakan [langkah 1](#1-ambil-programnya) dan [langkah 2](#2-pasang-sensornya).
2. Salin `include/secrets.h` dari folder episode lama ke folder `include` yang baru. Isinya sama persis.
3. `ZONA` kalian bukan `WIB-7`? Ganti lagi di `src/main.cpp`.
4. **Upload**. Pembaca sensornya sudah ada di `include/dht11.h`, jadi tidak perlu memasang library DHT.

**Servernya:**

1. Buka [isi Kode.gs yang baru](https://github.com/hendrieepis/esp32-kipas-suhu/blob/main/server/Kode.gs), lalu salin semuanya. Tombol salinnya ada di kanan atas kode.
2. Buka proyek kalian di [script.google.com](https://script.google.com/), hapus isi `Code.gs`, tempel kode tadi, lalu tekan `Ctrl+S`.
3. `NAMA_ALAT` kalian bukan `kamar-adit`? Ganti lagi di baris paling atas.
4. Klik **Deploy**, **Manage deployments**, lalu ikon pensil. Di **Version** pilih **New version**, lalu klik **Deploy**.

**Jangan memakai New deployment.** Alamatnya jadi baru, sedangkan alat kalian masih mengetuk alamat yang lama.

Lanjutkan ke [langkah 10](#10-tanya-suhunya).

[Lihat cara kerjanya](cara-kerja.md){ .tombol }
