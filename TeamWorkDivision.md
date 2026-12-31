# Pembagian Kerja Kelompok 5 — Final Project Alprog

Program: Sistem Penyewaan Motor (`MotorcycleRentalSystem.cpp`)
Deadline: Jumat, 8 Januari 2027, 13.20 WIB

Kode yang ada dipakai apa adanya. Pembagian ini adalah pembagian
**menjelaskan kode**, bukan membangun ulang dari nol. Tiap orang wajib
paham bagiannya dan siap menjawab pertanyaan dosen tentang bagian itu.

Menu program:

1. Dashboard
2. Tabel Armada
3. Sewa Motor
4. Kembalikan Motor
5. Kelola Motor (Tambah dan Hapus Motor)
6. Laporan
0. Keluar

Data awal ada 3 motor contoh: Honda Beat, Yamaha NMAX, Honda Vario,
semuanya Tersedia. Motor lain dan transaksi diisi lokal saat program
berjalan, lewat menu Kelola Motor dan Sewa Motor. Tanggal hari
ini diinput sekali di awal program. Setiap membuka menu, layar otomatis
dibersihkan dulu. Setiap sewa berhasil, struknya otomatis
juga dibuat jadi file PDF, namanya `struk-sewa-1.pdf` dan seterusnya
mengikuti nomor transaksi.

Kode dibagi 5 bagian yang jelas terpisah di dalam `MotorcycleRentalSystem.cpp`,
satu bagian satu orang, ditandai komentar pemisah
`BAGIAN 1` sampai `BAGIAN 5`. Status motor hanya dua:
Tersedia dan Disewa.

| Orang | Nama | Baris di `MotorcycleRentalSystem.cpp` | Bagian kode | Bagian laporan |
|---|---|---|---|---|
| 1 |  | 1–198 dan 689–729 | Fondasi, data array, fungsi bantu, judul, menu utama, input tanggal | Pendahuluan dan latar belakang |
| 2 |  | 199–319 | Dashboard | Perancangan dan flowchart |
| 3 |  | 320–368 | Tabel Armada | Implementasi Dashboard dan Tabel |
| 4 |  | 369–547 | Sewa Motor dan struk PDF | Implementasi Sewa, Kembali, Tambah, Hapus, Laporan |
| 5 |  | 548–688 | Kembalikan, Kelola Motor, Laporan | Pengujian, kesimpulan, merapikan gabungan laporan |

Nomor baris mengikuti `MotorcycleRentalSystem.cpp` versi kode murni, total 729 baris.
Semua baris 1–729 terbagi habis ke lima orang, tidak ada yang dobel
dan tidak ada yang kosong.

Ada dua versi kode yang isinya sama persis, bedanya cuma komentar:
`MotorcycleRentalSystem.cpp` versi murni buat presentasi dan pengumpulan, dan
`MotorcycleRentalSystem-Explained.cpp` versi penjelasan detail buat belajar.
Nomor baris di dokumen ini mengikuti versi murni.

Pembagian isi laporan ini menyesuaikan format resmi dari Pak Majid.
Kalau format resminya beda, isi yang sama tinggal dipindah ke bab
yang sesuai.

---

## Orang 1 — Fondasi dan Menu Utama

Baris: 1–198 dan 689–729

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
2. Data awal ada 3 motor contoh, `jumlahMotor` mulai dari 3.
   `jumlahTransaksi` mulai dari 0, isinya bertambah saat program berjalan.
3. `bacaAngka()` membaca ketikan sebagai teks lalu mengubahnya jadi
   angka per karakter. Kalau ada huruf, hasilnya -1 dan program tidak
   crash.
4. `bersihkanLayar()` mencetak 50 baris kosong memakai perulangan,
   jadi tulisan lama terdorong ke atas dan layar terlihat bersih.
5. `main()` meminta tanggal hari ini sekali di awal dengan validasi,
   lalu berputar di menu memakai perulangan `while` dan percabangan
   `switch` sampai pengguna memilih 0.

Materi yang ditunjukkan: array, fungsi, perulangan, percabangan.

Pertanyaan dosen yang mungkin muncul:

- Kenapa tidak pakai struct? Materi semester ini array dan fungsi, jadi
  data satu motor disimpan di beberapa array dengan indeks yang sama.
- Kenapa ada motor contoh? Biar pas ngetes tidak usah ngisi terus,
  motor lain tetap diisi lewat menu Kelola Motor.
- Kalau pengguna mengetik huruf di menu? `bacaAngka()` mengembalikan
  -1, masuk ke pilihan tidak valid, program tetap jalan.
- Kapasitas datanya berapa? 50 motor dan 100 transaksi, dibatasi
  ukuran array.

Bagian laporan: pendahuluan dan latar belakang.

---

## Orang 2 — Dashboard

Baris: 199–319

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
3. Jadwal hari ini menampilkan sewa baru hari ini. Sewa selalu mulai
   hari ini dan lama minimal 1 hari, jadi tanggal kembali tidak pernah
   sama dengan hari ini.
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
- Dashboard pas baru dibuka? Langsung ada 3 motor contoh, semuanya
  Tersedia, pemasukan masih Rp0.
- Status motor ada apa saja? Hanya Tersedia dan Disewa.

Bagian laporan: perancangan dan flowchart.

---

## Orang 3 — Tabel Armada

Baris: 320–368

Nama:

Fungsi yang dijelaskan:

- `cariTransaksiAktif()`
- `tampilTabel()`

Alur penjelasan:

1. Menu Tabel Armada langsung menampilkan semua motor, tanpa submenu.
   Kolomnya ID, nama, plat, tarif, status, penyewa, dan tanggal
   kembali. Di bawah tabel ada total motor, lalu tekan Enter untuk
   kembali ke menu utama.
2. Penyewa dan tanggal kembali diambil dari transaksi aktif motor itu
   lewat `cariTransaksiAktif()`, yang mencari satu per satu di array
   transaksi. Kalau motor tidak sedang disewa, kolomnya tanda `-`.
3. Pas baru dibuka tabel langsung menampilkan 3 motor contoh.

Materi yang ditunjukkan: array, perulangan, percabangan, fungsi.
Catatan: fitur cari nama dan urutkan tarif sudah dihapus biar tidak
boros fitur, jadi linear search dan bubble sort tidak lagi ada di
bagian Tabel. Bubble sort masih ada di Dashboard untuk mengurutkan
jadwal kembali terdekat.

Pertanyaan dosen yang mungkin muncul:

- Kenapa tabelnya tidak ada menu cari? Biar sederhana, semua motor
  langsung tampil sekaligus.
- Penyewa dan tanggal kembali diambil dari mana? Dari transaksi yang
  masih aktif untuk motor itu, dicari pakai `cariTransaksiAktif()`.
- Tabel pas baru dibuka? Langsung ada Beat, NMAX, Vario, total 3 motor.

Bagian laporan: implementasi Dashboard dan Tabel.

---

## Orang 4 — Sewa Motor dan Struk PDF

Baris: 369–547

Nama:

Fungsi yang dijelaskan:

- `persenDiskon()`
- `hitungTanggalKembali()`
- `sewaMotor()`
- `buatPDF()` dan `cetakStrukPDF()`

Alur penjelasan:

1. Program menampilkan motor yang statusnya Tersedia. Kalau tidak ada,
   pengguna diarahkan ke menu Kelola Motor.
2. Nomor motor dicek: harus ada dan tidak sedang disewa. Nama penyewa
   dan lama sewa juga divalidasi.
3. Sewa selalu mulai hari ini, tanggalnya dari input di awal program.
   Tanggal kembali dihitung `hitungTanggalKembali()` dengan menambah
   lama sewa, lalu mengurangi jumlah hari bulan itu berulang kali
   kalau melewati akhir bulan atau akhir tahun.
4. Diskon dari `persenDiskon()`: sewa 3 hari atau lebih diskon 5%,
   7 hari atau lebih diskon 10%.
5. Transaksi disimpan ke array, termasuk nama motornya di
   `namaMotorDisewa[]` supaya riwayat laporan tetap benar kalau
   motornya nanti dihapus. Status motor berubah jadi Disewa, lalu
   struk sewa dicetak di layar.
6. Sesudah itu `cetakStrukPDF()` menyusun isi struk ukuran 80mm dan
   `buatPDF()` menjalankannya jadi file PDF lewat browser tanpa
   tampilan: Edge di Windows, Chromium/Chrome/Brave di Linux. Nama
   filenya mengikuti nomor transaksi, contoh `struk-sewa-1.pdf`.

Materi yang ditunjukkan: percabangan, perulangan, array, fungsi.

Pertanyaan dosen yang mungkin muncul:

- Sewa 3 hari tarif Rp100.000 totalnya berapa? Subtotal Rp300.000,
  diskon 5% jadi Rp285.000.
- Motor yang sedang disewa bisa disewa lagi? Tidak, ditolak karena
  statusnya Disewa.
- Tanggal kembali kalau melewati akhir bulan? Dihitung dengan
  perulangan mengurangi hari dalam bulan sampai tanggalnya valid,
  termasuk Februari tahun kabisat.

Bagian laporan: implementasi Sewa, Kembali, Tambah, Hapus, dan Laporan.

---

## Orang 5 — Kembalikan, Kelola Motor, dan Laporan

Baris: 548–688

Nama:

Fungsi yang dijelaskan:

- `kembalikanMotor()`
- `kelolaMotor()` (tambah dan hapus motor jadi satu)
- `tampilLaporan()`

Alur penjelasan:

1. Kembalikan Motor menampilkan transaksi yang masih aktif. Pengguna
   memilih nomor transaksi dan mengisi telat berapa hari. Denda
   Rp25.000 per hari telat, status motor kembali Tersedia, transaksi
   ditandai selesai.
2. Kelola Motor membuka sub menu 1. Tambah Motor, 2. Hapus Motor, 0. Kembali. Tambah Motor meminta nama, plat, dan tarif dengan validasi. Kalau
   di nama motor pengguna mengetik 0, program langsung kembali ke
   menu utama tanpa menambah apa-apa. Plat tidak boleh sama dengan
   yang sudah terdaftar, dicek memakai perulangan dan perbandingan
   huruf kecil. Motor baru langsung berstatus Tersedia dan
   `jumlahMotor` bertambah satu.
3. Hapus Motor menampilkan daftar motor dan statusnya. Ketik 0 buat
   kembali. Motor yang sedang Disewa tidak bisa dihapus. Motor
   Tersedia dihapus dengan menggeser motor di bawahnya naik satu
   per satu, `jumlahMotor` berkurang, dan nomor motor di transaksi
   lama yang indeksnya lebih besar ikut dikurangi satu supaya tetap
   menunjuk motor yang sama. Nama motor di riwayat laporan diambil
   dari `namaMotorDisewa[]`, jadi tidak rusak sesudah motor dihapus.
4. Laporan merangkum jumlah motor per status, jumlah transaksi aktif
   dan selesai, total pemasukan, lalu riwayat semua transaksi.

Materi yang ditunjukkan: perulangan, percabangan, array, fungsi.

Pertanyaan dosen yang mungkin muncul:

- Telat 2 hari dendanya berapa? 2 kali Rp25.000 sama dengan Rp50.000,
  dan denda ikut masuk total pemasukan.
- Plat yang sama bisa didaftarkan dua kali? Tidak, ditolak, dan
  perbandingannya tidak peka huruf besar kecil.
- Motor yang sedang disewa bisa dihapus? Tidak, ditolak. Harus
  dikembalikan dulu sampai statusnya Tersedia.
- Riwayat laporan rusak kalau motornya dihapus? Tidak, nama motor
  disimpan juga di transaksi dan indeks transaksi lama disesuaikan.
- Data tersimpan setelah program ditutup? Tidak, data hanya hidup di
  memori selama program berjalan karena belum memakai file.

Bagian laporan: pengujian, kesimpulan, dan merapikan gabungan laporan.

---

## Aturan bersama

- Tiap orang membaca dan memahami bagiannya sebelum presentasi, dan
  tetap membaca bagian lain secara umum supaya nyambung saat ditanya.
- Latihan menjalankan program dari 3 motor contoh: tambah motor, sewa,
  cek Dashboard dan Tabel, kembalikan dengan denda, hapus motor,
  cek Laporan.
- Compile dan uji alur penuh sebelum kumpul:
  `g++ -std=c++17 -O2 -Wall -Wextra -o MotorcycleRentalSystem MotorcycleRentalSystem.cpp` lalu `./MotorcycleRentalSystem`
- Deadline Jumat, 8 Januari 2027, 13.20 WIB.
