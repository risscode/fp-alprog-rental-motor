# Pembagian Kerja Kelompok 5 — Final Project Alprog

Program: Sistem Penyewaan Motor (`main.cpp`)
Deadline: Jumat, 8 Januari 2027, 13.20 WIB

Kode yang ada dipakai apa adanya. Pembagian ini adalah pembagian
**menjelaskan kode**, bukan membangun ulang dari nol. Tiap orang wajib
paham bagiannya dan siap menjawab pertanyaan dosen tentang bagian itu.

Menu program:

1. Dashboard
2. Tabel Armada
3. Sewa Motor
4. Kembalikan Motor
5. Tambah Motor
6. Laporan
0. Keluar

Data awal kosong dari kode. Data motor dan transaksi diisi lokal saat
program berjalan, lewat menu Tambah Motor dan Sewa Motor. Tanggal hari
ini diinput sekali di awal program. Setiap membuka menu, layar otomatis
dibersihkan dulu.

Kode dibagi 5 bagian yang jelas terpisah di dalam `main.cpp`,
satu bagian satu orang, ditandai komentar pemisah besar
`BAGIAN 1` sampai `BAGIAN 5`. Di bawah data bersama ada daftar
deklarasi fungsi semua bagian, jadi tiap bagian bisa dicopot dan
dipasang lagi tanpa merusak bagian lain selama deklarasinya ada.
Data bersama di Bagian 1 adalah kontrak antar bagian.

| Orang | Nama | Baris di `main.cpp` | Bagian kode | Bagian laporan |
|---|---|---|---|---|
| 1 |  | 1–181 dan 572–625 | Fondasi, data array, fungsi bantu, judul, menu utama, input tanggal | Pendahuluan dan latar belakang |
| 2 |  | 182–280 | Dashboard | Perancangan dan flowchart |
| 3 |  | 281–357 | Tabel Armada | Implementasi Dashboard dan Tabel |
| 4 |  | 358–464 | Sewa Motor | Implementasi Sewa, Kembali, Tambah, Laporan |
| 5 |  | 465–571 | Kembalikan, Tambah Motor, Laporan | Pengujian, kesimpulan, merapikan gabungan laporan |

Nomor baris mengikuti `main.cpp` versi sekarang, total 625 baris.
Semua baris 1–625 terbagi habis ke lima orang, tidak ada yang dobel
dan tidak ada yang kosong.

Pembagian isi laporan ini menyesuaikan format resmi dari Pak Majid.
Kalau format resminya beda, isi yang sama tinggal dipindah ke bab
yang sesuai.

---

## Orang 1 — Fondasi dan Menu Utama

Baris: 1–181 dan 572–625

Nama:

Fungsi dan bagian yang dijelaskan:

- Data array paralel motor dan transaksi, `jumlahMotor`, `jumlahTransaksi`
- `bacaTeks()`, `bacaAngka()`
- `rupiah()`, `hurufKecil()`
- `bersihkanLayar()`, `garis()`, `judulLayar()`, `tampilJudul()`
- `jumlahHari()`
- `main()`: input tanggal hari ini dan perulangan menu utama

Alur penjelasan:

1. Data disimpan di array paralel. Indeks yang sama berarti motor atau
   transaksi yang sama, contohnya `namaMotor[0]`, `platMotor[0]`, dan
   `tarifMotor[0]` adalah motor pertama.
2. Data awal sengaja kosong. `jumlahMotor` dan `jumlahTransaksi` mulai
   dari 0, isinya bertambah saat program berjalan.
3. `bacaAngka()` membaca ketikan sebagai teks lalu mengubahnya jadi
   angka per karakter. Kalau ada huruf, hasilnya -1 dan program tidak
   crash.
4. `bersihkanLayar()` memakai `system("cls")` di Windows dan
   `system("clear")` di Linux, dipilih otomatis oleh `#ifdef _WIN32`
   saat compile.
5. `main()` meminta tanggal hari ini sekali di awal dengan validasi,
   lalu berputar di menu memakai perulangan `while` dan percabangan
   `switch` sampai pengguna memilih 0.

Materi yang ditunjukkan: array, fungsi, perulangan, percabangan.

Pertanyaan dosen yang mungkin muncul:

- Kenapa tidak pakai struct? Materi semester ini array dan fungsi, jadi
  data satu motor disimpan di beberapa array dengan indeks yang sama.
- Kenapa data awal kosong? Supaya program benar-benar dipakai dari nol,
  data diisi lewat menu Tambah Motor dan Sewa Motor.
- Kalau pengguna mengetik huruf di menu? `bacaAngka()` mengembalikan
  -1, masuk ke pilihan tidak valid, program tetap jalan.
- Kapasitas datanya berapa? 50 motor dan 100 transaksi, dibatasi
  ukuran array.

Bagian laporan: pendahuluan dan latar belakang.

---

## Orang 2 — Dashboard

Baris: 182–280

Nama:

Fungsi yang dijelaskan:

- `hitungStatus()`, `hitungPemasukan()`
- `tanggalSingkat()`, `kodeTanggal()`
- `tampilDashboard()`

Alur penjelasan:

1. Kotak ringkasan menghitung total motor dan jumlah per status memakai
   perulangan di `hitungStatus()`.
2. Total pemasukan dijumlahkan dari semua transaksi, sewa ditambah
   denda, di `hitungPemasukan()`.
3. Jadwal hari ini menyaring transaksi yang tanggal sewa atau tanggal
   kembalinya sama dengan tanggal hari ini.
4. Jadwal kembali terdekat mengumpulkan transaksi aktif lalu
   mengurutkannya dari tanggal kembali paling dekat memakai bubble sort.
   Tanggal dibandingkan sebagai satu angka lewat `kodeTanggal()`,
   contohnya 27 Desember 2026 menjadi 20261227.
5. Batang ketersediaan menggambar tanda `#` sebanding jumlah motor per
   status. Kalau belum ada motor, batang 0 dari 0 dan tidak membagi nol.

Materi yang ditunjukkan: fungsi, array, perulangan, percabangan,
bubble sort.

Pertanyaan dosen yang mungkin muncul:

- Kenapa tanggal diubah jadi satu angka? Supaya gampang dibandingkan,
  angka yang lebih besar berarti tanggal yang lebih akhir.
- Kalau data masih kosong? Semua angka 0 dan ada pesan untuk mengisi
  lewat menu Tambah Motor.
- Status Servis kok selalu 0? Kolomnya disiapkan, tapi belum ada menu
  yang mengubah motor menjadi Servis.

Bagian laporan: perancangan dan flowchart.

---

## Orang 3 — Tabel Armada

Baris: 281–357

Nama:

Fungsi yang dijelaskan:

- `cariTransaksiAktif()`
- `gambarTabel()`, `tampilTabel()`

Alur penjelasan:

1. Tabel menampilkan semua motor: ID, nama, plat, tarif, status,
   penyewa, dan tanggal kembali. Penyewa dan tanggal kembali diambil
   dari transaksi aktif motor itu lewat `cariTransaksiAktif()`.
2. Cari nama memakai linear search. Nama motor dan kata kunci sama-sama
   diubah jadi huruf kecil dulu, lalu dicek apakah nama mengandung kata
   kunci, jadi mencari "beat" tetap ketemu "Honda Beat".
3. Urutkan tarif memakai bubble sort pada array indeks. Yang ditukar
   urutan tampilnya saja, data asli di array tidak berubah.
4. Menu kecil di bawah tabel berputar memakai perulangan sampai
   pengguna memilih 0 untuk kembali.

Materi yang ditunjukkan: linear search, bubble sort, array,
perulangan, percabangan, fungsi.

Pertanyaan dosen yang mungkin muncul:

- Kenapa yang diurutkan array indeks, bukan datanya langsung? Supaya
  data asli tidak berubah urutannya, ID motor tetap sama.
- Pencarian huruf besar kecil berpengaruh? Tidak, dua-duanya diubah
  jadi huruf kecil sebelum dibandingkan.
- Kalau motor tidak ditemukan? Ada pesan "Motor tidak ditemukan" dan
  jumlah yang ditampilkan 0.

Bagian laporan: implementasi Dashboard dan Tabel.

---

## Orang 4 — Sewa Motor

Baris: 358–464

Nama:

Fungsi yang dijelaskan:

- `persenDiskon()`
- `hitungTanggalKembali()`
- `sewaMotor()`

Alur penjelasan:

1. Program menampilkan motor yang statusnya Tersedia. Kalau tidak ada,
   pengguna diarahkan ke menu Tambah Motor.
2. Nomor motor dicek: harus ada, tidak sedang disewa, dan tidak sedang
   servis. Nama penyewa dan lama sewa juga divalidasi.
3. Sewa selalu mulai hari ini, tanggalnya dari input di awal program.
   Tanggal kembali dihitung `hitungTanggalKembali()` dengan menambah
   lama sewa, lalu mengurangi jumlah hari bulan itu berulang kali
   kalau melewati akhir bulan atau akhir tahun.
4. Diskon dari `persenDiskon()`: sewa 3 hari atau lebih diskon 5%,
   7 hari atau lebih diskon 10%.
5. Transaksi disimpan ke array, status motor berubah jadi Disewa, lalu
   struk sewa dicetak.

Materi yang ditunjukkan: percabangan, perulangan, array, fungsi.

Pertanyaan dosen yang mungkin muncul:

- Sewa 3 hari tarif Rp100.000 totalnya berapa? Subtotal Rp300.000,
  diskon 5% jadi Rp285.000.
- Motor yang sedang disewa bisa disewa lagi? Tidak, ditolak karena
  statusnya Disewa.
- Tanggal kembali kalau melewati akhir bulan? Dihitung dengan
  perulangan mengurangi hari dalam bulan sampai tanggalnya valid,
  termasuk Februari tahun kabisat.

Bagian laporan: implementasi Sewa, Kembali, Tambah, dan Laporan.

---

## Orang 5 — Kembalikan, Tambah Motor, dan Laporan

Baris: 465–571

Nama:

Fungsi yang dijelaskan:

- `kembalikanMotor()`
- `tambahMotor()`
- `tampilLaporan()`

Alur penjelasan:

1. Kembalikan Motor menampilkan transaksi yang masih aktif. Pengguna
   memilih nomor transaksi dan mengisi telat berapa hari. Denda
   Rp25.000 per hari telat, status motor kembali Tersedia, transaksi
   ditandai selesai.
2. Tambah Motor meminta nama, plat, dan tarif dengan validasi. Plat
   tidak boleh sama dengan yang sudah terdaftar, dicek memakai
   perulangan dan perbandingan huruf kecil. Motor baru langsung
   berstatus Tersedia dan `jumlahMotor` bertambah satu.
3. Laporan merangkum jumlah motor per status, jumlah transaksi aktif
   dan selesai, total pemasukan, lalu riwayat semua transaksi.

Materi yang ditunjukkan: perulangan, percabangan, array, fungsi.

Pertanyaan dosen yang mungkin muncul:

- Telat 2 hari dendanya berapa? 2 kali Rp25.000 sama dengan Rp50.000,
  dan denda ikut masuk total pemasukan.
- Plat yang sama bisa didaftarkan dua kali? Tidak, ditolak, dan
  perbandingannya tidak peka huruf besar kecil.
- Data tersimpan setelah program ditutup? Tidak, data hanya hidup di
  memori selama program berjalan karena belum memakai file.

Bagian laporan: pengujian, kesimpulan, dan merapikan gabungan laporan.

---

## Aturan bersama

- Tiap orang membaca dan memahami bagiannya sebelum presentasi, dan
  tetap membaca bagian lain secara umum supaya nyambung saat ditanya.
- Latihan menjalankan program dari data kosong: tambah motor, sewa,
  cek Dashboard dan Tabel, kembalikan dengan denda, cek Laporan.
- Compile dan uji alur penuh sebelum kumpul:
  `g++ -std=c++17 -O2 -Wall -Wextra -o main main.cpp` lalu `./main`
- Deadline Jumat, 8 Januari 2027, 13.20 WIB.
