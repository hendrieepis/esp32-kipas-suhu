# Kamar panas, kipas nyala sendiri

![Nenek kepanasan, termometer 30 derajat, dan kipas yang menyala](gambar/kamar-panas.png)

Jam sepuluh malam, hujan deras. Kipasnya tetap menyala karena jadwalnya begitu, dan Nenek kedinginan. Besok siangnya panas sekali, kipasnya malah diam. Belum waktunya.

Jadwal tahu **jam berapa**, tapi tidak tahu **panas atau dingin**. Di sini kipasnya kita beri sensor suhu, lalu aturannya cukup ditulis dengan kalimat biasa:

> **Kalian:** kalau kamar lebih dari 30 derajat nyalain, kalau sudah 27 matiin<br>
> **Bot:** Aturannya begini?<br>
> \- Nyala mulai 30°C<br>
> \- Mati di 27°C<br>
> Balas ya atau tidak.

Setelah dijawab `ya`, alatnya menjaga sendiri. Internet mati pun tetap jalan.

## Kenapa AI tidak ditanya terus?

Bisa saja tiap menit suhunya dikirim ke AI, lalu AI menjawab nyala atau mati. Tapi lihat bedanya:

| | AI ditanya tiap menit | AI menulis aturannya sekali |
|---|---|---|
| Pertanyaan ke AI | 1.440 kali sehari | 1 kali |
| Internet mati | kipasnya bingung | tetap jalan |
| Jawabannya | bisa berubah-ubah | selalu sama |

## Idenya: Pak RT dan peronda

- **Pak RT** menulis aturan ronda di selembar kertas. Sekali saja, lalu pulang. Itu AI.
- **Peronda** memegang kertas itu dan sebuah termometer, lalu berjaga terus. Itu ESP32-C6.

![Blok diagram: AI menulis aturan sekali, ESP32-C6 membaca sensor dan menjalankan aturannya terus](gambar/alur.svg)

## Yang akan kalian pelajari

- memasang dan membaca sensor DHT11,
- memakai dua angka supaya relay tidak nyala-mati terus,
- membuat kipas mati sendiri kalau sensornya rusak,
- **mengetes kabel jumper**, karena sensor kami sempat tidak terbaca gara-gara itu,
- memilih kapan memakai token AI, dan kapan tidak perlu.

!!! note "Kapan tidak perlu?"

    Kipasnya memang selalu dipakai di jam yang sama? [Jadwal dari episode 4](https://hendrieepis.github.io/esp32-jadwal-kalimat/) sudah cukup, tanpa sensor.

[Mulai dari yang disiapkan](persiapan.md){ .tombol }
