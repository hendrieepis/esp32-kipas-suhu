// Mencoba kalimat ke DeepSeek dengan ATURAN dari server/Kode.gs.
// DEEPSEEK_API_KEY=... node uji/uji_kalimat.mjs ["satu kalimat"]
import { execFile } from "node:child_process";
import { promisify } from "node:util";
import { muat } from "./google_tiruan.mjs";
const g = muat({ sifat: { DEEPSEEK_API_KEY: process.env.DEEPSEEK_API_KEY } });
const tulis = (h) => h.galat ? "galat " + h.galat : h.kipas + (h.kipas === "suhu" ? ` ${h.nyala}/${h.mati}` : "") + (h.menit ? " " + h.menit : "") +
  (h.isi ? " " + h.isi.map((r) => r.hari.toSorted().join("") + " " + r.mulai + "-" + r.selesai).sort().join(", ") : "");
if (process.argv[2]) { console.log(JSON.stringify(g.ctx.tanyaAI(process.argv[2]))); process.exit(); }
const KASUS = {  // "?" berarti cuma dilihat hasilnya
  "kipasku masih nyala nggak ya?": "cek", "kipas udah mati belum?": "cek", "sisa berapa menit lagi?": "cek",
  "tadi aku lupa matiin kipas nggak sih?": "cek", "status": "cek", "waduh, matiin dong": "mati",
  "aku pulang sejam lagi, gerah banget": "?", "kalau masih nyala, matiin": "mati",
  "aku mau tidur, tapi masih gerah": "nyala 60", "sumuk banget": "nyala 60", "tolong nyalain kipasnya dong": "nyala 60",
  "sudah dingin nih": "mati", "nyalain sampai dua jam lagi": "nyala 120", "setengah jam aja": "nyala 30",
  "aku berangkat kuliah dulu": "mati", "jangan dinyalakan": "mati", "siapa presiden pertama?": "tolak",
  "nyalakan kompor": "tolak", "aku lapar": "tolak", "besok ada ujian": "tolak", "nyalain delapan jam": "nyala 480",
  // jadwal: hari (1 Senin sampai 7 Minggu), mulai-selesai
  "tiap malam jam 10 nyalain, matiin pas subuh, tapi malam Minggu gak usah, aku pulang kampung": "jadwal 123457 22:00-04:30",
  "tiap malam jam 10 nyalain, matiin jam 4 pagi": "jadwal 1234567 22:00-04:00",
  "hari kerja nyala jam 7 malam sampai jam 9 malam": "jadwal 12345 19:00-21:00",
  "setiap Sabtu dan Minggu jam 1 siang sampai jam 3 sore": "jadwal 67 13:00-15:00",
  "tiap malam Jumat nyalain jam 8 malam sampai jam 11 malam": "jadwal 4 20:00-23:00",
  "tiap malam Senin nyalain jam 9 malam sampai tengah malam": "jadwal 7 21:00-00:00",
  "tiap hari jam 12 siang nyalain": "jadwal 1234567 12:00-13:00",
  "hari kerja jam 10 malam sampai 5 pagi, akhir pekan jam 11 malam sampai 7 pagi": "jadwal 12345 22:00-05:00, 67 23:00-07:00",
  "tiap hari nyala jam 6 sore sampai jam 9 malam kecuali Rabu": "jadwal 124567 18:00-21:00",
  "setiap Senin jam setengah delapan malam sampai jam sembilan malam": "jadwal 1 19:30-21:00",
  "besok jam 7 pagi nyalain": "sekali", "nanti malam jam 10 nyalain ya": "sekali",
  "jadwalku apa aja?": "lihat", "kipasnya nyala tiap jam berapa?": "lihat",
  "hapus semua jadwal": "hapus", "jadwalnya gak usah dipakai lagi": "hapus",
  // suhu: nyala/mati. Angka yang tidak disebut diisi server
  "kalau kamar lebih dari 30 derajat nyalain, kalau sudah 27 matiin": "suhu 30/27",
  "kalau suhunya di atas 31 nyalain sendiri ya": "suhu 31/29",
  "nyala otomatis kalau panas": "suhu 30/28", "kipasnya nyalain sendiri aja kalau kamarnya gerah": "suhu 30/28",
  "matiin otomatis kalau suhunya sudah 26": "suhu 28/26",
  "kalau udah 29 derajat nyala, 26 mati": "suhu 29/26", "nyala di tiga puluh dua, mati di dua puluh delapan": "suhu 32/28",
  "kalau suhunya tiga puluh derajat nyalain, dua puluh tujuh matiin": "suhu 30/27",
  "kalau sudah dua puluh sembilan setengah derajat nyalain sendiri": "suhu 29.5/27.5",
  "kalau suhunya 28,5 nyalain, 27 matiin": "suhu 28.5/27",
  "suhu kamarku berapa?": "cek", "sekarang panas nggak kamarnya?": "cek", "panas banget kamarku": "nyala 60",
  "aturan suhunya apa?": "lihat", "aturan suhunya dihapus aja": "hapus",
  "tiap malam jam 10 sampai 4 pagi, tapi kalau di atas 29 derajat aja": "gabung",
  "kalau suhunya di bawah 20 nyalain": "tolak", "kalau panas nyalain kompor": "tolak",
  "tiap malam nyalakan kompor": "tolak", "tiap Senin ada kuliah": "tolak",
};
// Tiap kalimat 5 kali, delapan proses sekaligus supaya cepat.
const jalankan = promisify(execFile), antre = Object.keys(KASUS).flatMap((k) => Array(5).fill(k)), hasil = {};
await Promise.all(Array.from({ length: 8 }, async () => {
  for (let k; (k = antre.pop()); ) {
    const { stdout } = await jalankan(process.execPath, [process.argv[1], k]);
    (hasil[k] ??= []).push(tulis(JSON.parse(stdout)));
  }
}));
let salah = 0;
for (const [k, harap] of Object.entries(KASUS)) {
  const ok = harap === "?" || hasil[k].every((x) => x === harap);
  salah += !ok; console.log(ok ? "lolos" : "SALAH", k, "| harap", harap, "|", [...new Set(hasil[k])].join(" / "));
}
console.log("salah=" + salah); process.exit(salah ? 1 : 0);
