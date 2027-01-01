# Cara kerjanya

## Dari kalimat jadi aturan

1. Kalian mengirim kalimat, lewat ketikan atau voice note.
2. Server memberikannya ke AI. AI cuma menyalin angka yang disebut: `{"kipas":"suhu","nyala":30,"mati":27}`
3. Angka yang tidak disebut diisi server.
4. Alat memeriksa angkanya. Masuk akal? Botnya bertanya, "Aturannya begini?"
5. Kalian menekan **ya**. Aturannya disimpan di alat, dan tetap ada walaupun listrik mati.

Sampai di sini tugas AI selesai.

## Setelah itu, alat bekerja sendiri

Tiap 2,5 detik ESP32-C6 mengulang tiga hal:

1. baca suhu,
2. bandingkan dengan dua angka tadi,
3. gerakkan relay, tapi **cuma kalau keadaannya berubah**.

Tidak ada langkah yang memerlukan internet. Jam pun tidak perlu diketahui, berbeda dengan jadwal di episode 5.

## Kenapa dua angka?

Suhu tidak pernah benar-benar diam. Di sekitar 30 derajat, bacaannya bisa 29,9 lalu 30,1 lalu 29,9 lagi.

![Dengan satu batas relay nyala-mati terus, dengan dua batas relay tenang](gambar/dua-angka.svg)

| Suhu | Yang dilakukan (nyala 30, mati 27) |
|---|---|
| 30 atau lebih | menyala |
| di antara 27 dan 30 | **lanjutkan keadaan terakhir** |
| 27 atau kurang | mati |

Jadi di 28 derajat kipasnya bisa menyala, bisa juga mati. Tergantung datangnya dari mana: baru turun dari 30, atau baru naik dari 27.

Kulkas dan AC juga bekerja seperti ini. Namanya **histeresis**. Tanpa itu, relay berbunyi klik terus dan cepat aus.

## Kalau sensornya rusak

Bahayanya: sensor lepas waktu kipas menyala, lalu tidak ada yang menyuruhnya mati.

Karena itu alatnya tidak pernah menyalakan kipas "sampai dingin". Tiap kali suhu terbaca, kipas cuma diberi **izin menyala semenit lagi**.

| Keadaan | Yang terjadi |
|---|---|
| Sensor terbaca | izinnya diperpanjang terus |
| Sekali dua kali gagal baca | tidak apa-apa, izinnya masih ada |
| Tidak terbaca semenit | izinnya habis, kipas mati |

Jadi kita tidak perlu menulis "kalau rusak, matikan". Mati itu yang terjadi kalau **tidak ada** kabar baik.

Suhu yang lebih tua dari 10 detik juga tidak dilaporkan. Lebih baik bot mengaku "tidak terbaca" daripada menyebut angka basi.

## Kalau kalian ikut campur

| Yang kalian lakukan | Yang terjadi |
|---|---|
| Mengirim "matiin" waktu masih panas | mati, dan tetap mati sampai suhunya turun ke angka mati dulu |
| Mengirim "nyalain" waktu dingin | menyala 60 menit, lalu mati |
| Membuat jadwal baru | menggantikan aturan suhu, setelah kalian jawab `ya` |
| Mengirim "aturan suhunya dihapus aja" | jadwal dan aturan suhu dihapus |

## Mana yang memakai token?

Kabar otomatis membuat alat ini enak dipakai, dan wajar kalau kalian khawatir token cepat habis. Ini pembagiannya:

| Kejadian | Memakai token AI? |
|---|---|
| Kipas menyala atau mati sendiri | tidak |
| Kabar otomatis, misalnya "Suhu 30,2°C. Kipas kunyalakan." | tidak |
| Menekan tombol **ya** atau **tidak** | tidak |
| Menekan tombol BOOT di papan | tidak |
| Bertanya "suhu kamarku berapa?" | **ya**, sekali |
| Menyuruh atau membuat aturan lewat ketikan | **ya**, sekali |
| Voice note | **ya**, dua kali: mendengar, lalu menerjemahkan |

Kenapa kabar otomatis gratis? Kalimatnya sudah jadi di alat. Server cuma meneruskannya ke Telegram, AI-nya tidak dipanggil.

!!! warning "Yang bikin token cepat habis"

    Bukan kipasnya, tapi **kalimat yang kalian kirim**. Bertanya suhu tiap lima menit berarti memanggil AI terus. Kabar otomatis malah bisa menghemat, karena kalian tidak perlu bertanya.

    Server membatasi 50 kalimat sehari. Mau lebih ketat? Kecilkan `JATAH_HARIAN` di `Kode.gs`, lalu terbitkan **New version**.

Yang perlu dipilih itu ramainya chat:

| | `KIRIM_KABAR = true` | `KIRIM_KABAR = false` |
|---|---|---|
| Tahu kapan kipas bekerja | ya | harus bertanya, dan bertanya memakai token |
| Tahu kalau sensornya lepas | ya | harus bertanya |
| Chat | bisa ramai | sepi |

Dua-duanya benar, **pilihan di tangan kalian**. [Cara menggantinya di langkah 14](langkah.md#14-pilih-kabar-otomatis-atau-tidak).

Kabarnya bisa telat sampai sekitar 20 detik, karena menunggu giliran alat menghubungi server. Kipasnya sendiri tidak menunggu.

[Bedah kode servernya](kode-server.md){ .tombol }
