# Pembagian Kerja Final Project Alprog — Kelompok 5 IF01

Sistem Penyewaan Motor (C++ CLI). Deadline: **Jumat, 8 Januari 2027, 13.20 WIB**.

## Cara kerja kelompok

`main.cpp` di repo ini adalah **acuan desain** yang sudah disepakati:
tampilan, menu, nama fungsi, dan nama variabelnya jadi patokan bersama.

Setiap orang **membangun ulang bagiannya sendiri dari nol** mengikuti acuan
itu, bukan copy-paste. Tujuannya supaya tiap orang paham dan bisa menjelaskan
kodenya sendiri saat presentasi. Setelah semua bagian jadi, potongan-potongan
itu digabung jadi satu `main.cpp`.

Nama anggota diisi sendiri di tabel ini:

| Bagian | Nama |
|---|---|
| Orang 1 | |
| Orang 2 | |
| Orang 3 | |
| Orang 4 | |
| Orang 5 | |

## Ringkasan pembagian

| Bagian | Kode yang dibangun ulang | Perkiraan baris | Bagian laporan |
|---|---|---|---|
| Orang 1 | Fondasi: data, fungsi bantu, menu utama | ±160 | Pendahuluan dan latar belakang |
| Orang 2 | Dashboard + Kalender | ±180 | Perancangan dan flowchart |
| Orang 3 | Agenda + Board Armada | ±95 | Implementasi Dashboard, Kalender, Agenda, Board |
| Orang 4 | Tabel Armada + Sewa Motor | ±130 | Implementasi Tabel, Sewa, Kembali, Tambah, Laporan |
| Orang 5 | Kembali + Tambah Motor + Laporan | ±85 | Pengujian, kesimpulan, merapikan gabungan laporan |

Perkiraan baris dihitung dari fungsi-fungsi di `main.cpp` acuan, belum
termasuk komentar dan baris kosong.

Beban diseimbangkan antara kode dan laporan: yang bagian kodenya paling
ringan (Orang 5 dan Orang 3) memegang laporan yang lebih banyak, yang
kodenya paling berat (Orang 2) laporan satu bab saja.

## Rincian per orang

### Orang 1 — Fondasi dan menu utama

Fungsi yang dibangun ulang:

- Data awal: array paralel motor (`namaMotor`, `platMotor`, `tarifMotor`,
  `statusMotor`, `jumlahMotor`) dan array paralel transaksi (`namaPenyewa`,
  `motorDisewa`, `lamaSewa`, tanggal sewa dan kembali, `totalBayar`, `denda`,
  `masihAktif`, `jumlahTransaksi`), plus `namaBulan`, `hariDalamBulan`,
  dan konstanta tanggal hari ini.
- `bacaTeks` — membaca satu baris ketikan.
- `bacaAngka` — membaca angka, hasil -1 kalau bukan angka.
- `rupiah` — mengubah 100000 menjadi Rp100.000.
- `hurufKecil` — mengubah huruf besar jadi kecil untuk pencarian.
- `bersihkanLayar` — membersihkan layar tiap membuka menu
  (`system("clear")` di Linux, `system("cls")` di Windows).
- `garis`, `judulLayar`, `tampilJudul` — garis pembatas, judul tiap layar,
  dan judul besar ASCII di menu utama.
- `main` — perulangan menu 1–9 dan 0 keluar, dengan `switch`.

Materi yang dipakai: array, fungsi, perulangan, percabangan.

Cara menguji bagian sendiri: compile, jalankan, pastikan menu utama tampil
dari layar bersih, pilihan huruf ditolak rapi (tidak crash), dan pilihan 0
keluar dengan benar. Menu lain boleh masih kosong selama fondasi diuji.

Laporan: pendahuluan dan latar belakang — masalah penyewaan motor manual,
tujuan program, dan batasan program (data hanya selama program berjalan).

### Orang 2 — Dashboard dan Kalender

Fungsi yang dibangun ulang:

- `hitungStatus` — menghitung motor per status.
- `hitungPemasukan` — total uang masuk dari sewa dan denda.
- `jumlahHari` — banyak hari dalam satu bulan, termasuk Februari kabisat.
- `hitungTanggalKembali` — tanggal sewa ditambah lama sewa, disimpan ke array.
- `tanggalSingkat` — tanggal ditulis seperti "25 Des 2026".
- `kodeTanggal` — satu angka untuk membandingkan tanggal.
- `tampilDashboard` — kotak ringkasan armada, agenda hari ini, jadwal
  kembali terdekat, dan batang ketersediaan.
- `penandaTanggal` — penanda acara di kalender (`*` sewa, `<` kembali, `#` servis).
- `tampilKalender` — grid kalender satu bulan (array dua dimensi `[6][7]`),
  tombol `n` untuk bulan berikutnya, `0` untuk kembali.

Materi yang dipakai: fungsi, array (termasuk array dua dimensi), perulangan
bersarang, percabangan, bubble sort untuk jadwal kembali terdekat.

Cara menguji bagian sendiri: buka Dashboard, cek angka total/tersedia/disewa/
servis dan total pemasukan cocok dengan data awal. Buka Kalender, cek
`[22]` menandai hari ini, penanda muncul di tanggal yang benar, dan tombol
`n` pindah ke Januari 2027 dengan grid yang benar.

Laporan: perancangan dan flowchart — struktur menu, rancangan data array
paralel, dan flowchart alur program.

### Orang 3 — Agenda dan Board Armada

Fungsi yang dibangun ulang:

- `cariTransaksiAktif` — mencari transaksi aktif untuk satu motor (linear search).
- `tampilAgenda` — daftar transaksi aktif urut tanggal kembali terdekat,
  ditambah jadwal servis.
- `tampilBoard` — tiga kolom Tersedia, Disewa, Servis berisi kartu nama motor
  dan keterangan kecilnya.

Materi yang dipakai: fungsi, array, perulangan, percabangan, linear search,
bubble sort.

Cara menguji bagian sendiri: buka Agenda, pastikan urutannya 25 Des, 25 Des,
27 Des. Buka Board, pastikan Yamaha Mio di kolom Tersedia, tiga motor disewa
di kolom Disewa lengkap dengan nama penyewanya, dan Honda Scoopy di Servis.
Setelah ada motor disewa atau dikembalikan, kedua tampilan harus berubah
mengikuti data.

Laporan: implementasi Dashboard, Kalender, Agenda, dan Board — penjelasan
cara kerja empat tampilan itu beserta potongan kode pentingnya.

### Orang 4 — Tabel Armada dan Sewa Motor

Fungsi yang dibangun ulang:

- `gambarTabel` — tabel semua motor: ID, nama, plat, tarif, status, penyewa,
  tanggal kembali. Mendukung kata kunci pencarian dan urutan tarif termurah.
- `tampilTabel` — menu kecil di bawah tabel: cari nama, urutkan tarif,
  tampilkan semua, kembali.
- `persenDiskon` — diskon 5% untuk sewa 3 hari atau lebih, 10% untuk 7 hari
  atau lebih.
- `sewaMotor` — pilih motor tersedia, isi penyewa, tanggal, dan lama sewa,
  lalu keluar struknya. Motor yang sedang disewa atau servis ditolak.

Materi yang dipakai: fungsi, array, perulangan, percabangan, linear search
(pencarian nama), bubble sort (urut tarif).

Cara menguji bagian sendiri: cari "beat" ketemu, cari kata ngawur muncul
"Motor tidak ditemukan", urut tarif menaruh Yamaha Mio paling atas. Sewa
motor tersedia 3 hari tarif Rp100.000 harus keluar total Rp285.000
(diskon 5%), dan menyewa motor yang sama lagi harus ditolak.

Laporan: implementasi Tabel, Sewa, Kembali, Tambah, dan Laporan —
penjelasan cara kerja lima fitur itu beserta potongan kode pentingnya.

### Orang 5 — Kembalikan, Tambah Motor, dan Laporan

Fungsi yang dibangun ulang:

- `kembalikanMotor` — pilih transaksi aktif, isi hari telat, denda
  Rp25.000 per hari dihitung otomatis, status motor kembali Tersedia.
- `tambahMotor` — motor baru berstatus Tersedia, plat yang sudah terdaftar
  ditolak.
- `tampilLaporan` — ringkasan angka armada dan transaksi, total pemasukan,
  dan riwayat semua transaksi.

Materi yang dipakai: fungsi, array, perulangan, percabangan, linear search
(cek plat kembar).

Cara menguji bagian sendiri: tambah motor baru berhasil dan muncul di Tabel,
menambah plat yang sama ditolak. Kembalikan motor telat 2 hari harus kena
denda Rp50.000 dan statusnya jadi Tersedia. Angka di Laporan harus cocok
dengan hitungan manual setelah sewa dan pengembalian.

Laporan: pengujian, kesimpulan, dan merapikan gabungan laporan — tabel hasil
uji tiap fitur, kesimpulan, lalu menggabungkan tulisan kelima orang jadi satu
dokumen yang rapi dan seragam.

Catatan laporan: pembagian isi di atas adalah pembagian umum. Susunan bab
akhirnya **menyesuaikan format resmi dari Pak Majid**, jadi sebelum menulis,
cocokkan dulu bab-babnya dengan format resmi itu.

## Aturan menggabungkan

1. Nama variabel dan nama fungsi mengikuti acuan persis, supaya potongan
   kode tiap orang langsung nyambung saat digabung.
2. Satu orang jadi integrator yang menggabungkan semua potongan jadi satu
   `main.cpp`. Peran ini bergiliran kalau penggabungan dilakukan berkali-kali,
   jangan orang yang sama terus.
3. Setiap selesai menggabung, compile dengan
   `g++ -std=c++17 -Wall -Wextra -o main main.cpp` dan uji alur penuh:
   Dashboard, Kalender, Agenda, Board, Tabel (cari dan urut), Tambah Motor,
   Sewa, Kembalikan, Laporan, keluar. Tidak ada warning, tidak ada crash.
4. Layar harus bersih setiap membuka menu apa pun, termasuk balik ke menu
   utama, dan struk atau hasil tidak boleh hilang sebelum dibaca.
5. Semua bagian kode dan laporan selesai dan tergabung sebelum deadline
   **Jumat, 8 Januari 2027, 13.20 WIB**.
