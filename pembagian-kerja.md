# Pembagian Menjelaskan Kode Final Project Alprog — Kelompok 5 IF01

Sistem Penyewaan Motor (C++ CLI). Deadline: **Jumat, 8 Januari 2027, 13.20 WIB**.

## Cara kerja kelompok

Kode `main.cpp` di repo ini **dipakai apa adanya** sebagai kode kelompok.
Tidak ada yang membangun ulang dari nol. Pembagiannya adalah pembagian
**menjelaskan kode**: tiap orang bertanggung jawab memahami bagiannya,
menjelaskannya saat presentasi, dan menjawab pertanyaan dosen tentang
bagian itu. Semua orang tetap wajib tahu gambaran besar programnya.

Data program awalnya kosong. Motor dan transaksi diisi lokal saat program
berjalan lewat menu Tambah Motor dan Sewa Motor, dan tanggal hari ini
diisi sekali di awal program. Jadi saat demo, urutannya: isi tanggal hari
ini, tambah motor, sewa motor, lalu tunjukkan Dashboard, Kalender, Agenda,
Board, Tabel, dan Laporan yang terisi dari data itu.

Nama anggota diisi sendiri di tabel ini:

| Bagian | Nama |
|---|---|
| Orang 1 | |
| Orang 2 | |
| Orang 3 | |
| Orang 4 | |
| Orang 5 | |

## Ringkasan pembagian

| Bagian | Kode yang dijelaskan | Bagian laporan |
|---|---|---|
| Orang 1 | Fondasi: data, fungsi bantu, menu utama | Pendahuluan dan latar belakang |
| Orang 2 | Dashboard + Kalender | Perancangan dan flowchart |
| Orang 3 | Agenda + Board Armada | Implementasi Dashboard, Kalender, Agenda, Board |
| Orang 4 | Tabel Armada + Sewa Motor | Implementasi Tabel, Sewa, Kembali, Tambah, Laporan |
| Orang 5 | Kembalikan + Tambah Motor + Laporan | Pengujian, kesimpulan, merapikan gabungan laporan |

## Rincian per orang

### Orang 1 — Fondasi dan menu utama

Fungsi yang dijelaskan:

- Data: array paralel motor (`namaMotor`, `platMotor`, `tarifMotor`,
  `statusMotor`, `jumlahMotor`) dan array paralel transaksi
  (`namaPenyewa`, `motorDisewa`, `lamaSewa`, tanggal sewa dan kembali,
  `totalBayar`, `denda`, `masihAktif`, `jumlahTransaksi`), plus
  `namaBulan`, `hariDalamBulan`, dan tanggal hari ini
  (`hariIni`, `bulanIni`, `tahunIni`). Awalnya semua kosong,
  `jumlahMotor` dan `jumlahTransaksi` mulai dari 0.
- `bacaTeks` — membaca satu baris ketikan.
- `bacaAngka` — membaca angka, hasil -1 kalau bukan angka.
- `rupiah` — mengubah 100000 menjadi Rp100.000.
- `hurufKecil` — mengubah huruf besar jadi kecil untuk pencarian.
- `bersihkanLayar` — membersihkan layar tiap membuka menu
  (`system("clear")` di Linux, `system("cls")` di Windows).
- `garis`, `judulLayar`, `tampilJudul` — garis pembatas, judul tiap layar,
  dan judul besar ASCII di menu utama.
- `main` — input tanggal hari ini dengan validasi, lalu perulangan menu
  1–9 dan 0 keluar, dengan `switch`.

Alur penjelasan: mulai dari kenapa data disimpan di array paralel
(indeks yang sama = motor yang sama), kenapa data awal kosong dan diisi
saat program berjalan, lalu fungsi bantu satu per satu, terakhir alur
`main` dari input tanggal sampai menu berputar.

Materi yang ditunjukkan: array, fungsi, perulangan, percabangan.

Pertanyaan dosen yang mungkin muncul:

- Kenapa tidak pakai struct? Jawaban: materi semester ini fungsi, array,
  perulangan, percabangan; array paralel cukup dan tiap kolom data
  terlihat jelas.
- Apa yang terjadi kalau menu diisi huruf? `bacaAngka` mengembalikan -1,
  `switch` masuk ke `default`, program tidak crash.
- Kenapa tanggal hari ini diinput, tidak otomatis? Supaya kode tetap
  sederhana dan tanggal demo bisa diatur; validasinya mengecek tanggal
  tidak melebihi jumlah hari di bulan itu.
- Data hilang kalau program ditutup? Iya, data hanya di memori selama
  program berjalan, itu batasan programnya.

Laporan: pendahuluan dan latar belakang — masalah penyewaan motor manual,
tujuan program, dan batasan program (data hanya selama program berjalan).

### Orang 2 — Dashboard dan Kalender

Fungsi yang dijelaskan:

- `hitungStatus` — menghitung motor per status.
- `hitungPemasukan` — total uang masuk dari sewa dan denda.
- `jumlahHari` — banyak hari dalam satu bulan, termasuk Februari kabisat.
- `hitungTanggalKembali` — tanggal sewa ditambah lama sewa, disimpan ke array.
- `tanggalSingkat` — tanggal ditulis seperti "27 Des 2026".
- `kodeTanggal` — satu angka untuk membandingkan tanggal.
- `tampilDashboard` — kotak ringkasan armada, agenda hari ini, jadwal
  kembali terdekat, dan batang ketersediaan. Saat data kosong angkanya 0
  dan ada pesan untuk mengisi lewat menu Tambah Motor.
- `penandaTanggal` — penanda acara di kalender (`*` sewa, `<` kembali).
- `tampilKalender` — grid kalender satu bulan (array dua dimensi `[6][7]`),
  tombol `n` untuk bulan berikutnya, `0` untuk kembali.

Alur penjelasan: Dashboard dulu (semua angka dihitung ulang dari array
tiap dibuka, tidak disimpan terpisah), lalu cara mengurutkan jadwal
kembali, terakhir Kalender: cara menghitung hari pertama bulan dari patokan
1 Januari 2026 hari Kamis, dan cara mengisi grid `[6][7]`.

Materi yang ditunjukkan: fungsi, array (termasuk array dua dimensi),
perulangan bersarang, percabangan, bubble sort untuk jadwal kembali terdekat.

Pertanyaan dosen yang mungkin muncul:

- Batang ketersediaan dihitung bagaimana? Jumlah per status dikali 20
  dibagi total motor; kalau totalnya 0, isinya 0 supaya tidak membagi nol.
- Kenapa jadwal kembali diurutkan pakai array indeks? Supaya data transaksi
  aslinya tidak berubah urutannya, yang ditukar hanya nomornya.
- Hari pertama bulan dihitung dari mana? Dari patokan 1 Januari 2026 hari
  Kamis, ditambah hari tahun-tahun dan bulan-bulan sebelumnya, lalu
  dimodulo 7.
- Tanggal kembali melewati akhir bulan bagaimana? `hitungTanggalKembali`
  mengurangi jumlah hari bulan itu dan pindah bulan, berulang sampai pas.

Laporan: perancangan dan flowchart — struktur menu, rancangan data array
paralel, dan flowchart alur program.

### Orang 3 — Agenda dan Board Armada

Fungsi yang dijelaskan:

- `cariTransaksiAktif` — mencari transaksi aktif untuk satu motor
  (linear search).
- `tampilAgenda` — daftar transaksi aktif urut tanggal kembali terdekat.
  Saat kosong menampilkan pesan belum ada transaksi aktif.
- `tampilBoard` — tiga kolom Tersedia, Disewa, Servis berisi kartu nama
  motor dan keterangan kecilnya. Saat data kosong menampilkan pesan untuk
  mengisi lewat menu Tambah Motor.

Alur penjelasan: Agenda adalah transaksi aktif yang dikumpulkan lalu
diurutkan tanggal kembalinya; Board adalah motor yang sama dikelompokkan
per status jadi tiga kolom, barisnya mengikuti kolom terbanyak.

Materi yang ditunjukkan: fungsi, array, perulangan, percabangan,
linear search, bubble sort.

Pertanyaan dosen yang mungkin muncul:

- Kenapa Agenda hanya transaksi aktif? Karena yang sudah selesai tidak
  perlu dijadwalkan lagi; riwayat lengkapnya ada di Laporan.
- Board tahu motor ini disewa siapa dari mana? `cariTransaksiAktif`
  mencari transaksi aktif yang nomor motornya sama.
- Kalau satu kolom kosong bagaimana? Kolomnya tetap tampil dengan angka 0,
  barisnya mengikuti kolom yang paling banyak isinya.
- Status Servis isinya dari mana? Statusnya disiapkan di data dan kolomnya
  ada, tapi menu untuk mengubah motor jadi Servis belum dibuat.

Laporan: implementasi Dashboard, Kalender, Agenda, dan Board — penjelasan
cara kerja empat tampilan itu beserta potongan kode pentingnya.

### Orang 4 — Tabel Armada dan Sewa Motor

Fungsi yang dijelaskan:

- `gambarTabel` — tabel semua motor: ID, nama, plat, tarif, status,
  penyewa, tanggal kembali. Mendukung kata kunci pencarian dan urutan
  tarif termurah. Saat data kosong menampilkan pesan untuk mengisi lewat
  menu Tambah Motor.
- `tampilTabel` — menu kecil di bawah tabel: cari nama, urutkan tarif,
  tampilkan semua, kembali.
- `persenDiskon` — diskon 5% untuk sewa 3 hari atau lebih, 10% untuk
  7 hari atau lebih.
- `sewaMotor` — pilih motor tersedia, isi penyewa dan lama sewa, tanggal
  mulai memakai tanggal hari ini, lalu keluar struknya. Kalau belum ada
  motor tersedia, diarahkan ke menu Tambah Motor; motor yang sedang
  disewa atau servis ditolak.

Alur penjelasan: Tabel menampilkan data apa adanya dengan pencarian dan
pengurutan di atasnya; Sewa adalah alur tanya-jawab lurus yang mengubah
status motor jadi Disewa dan menambah satu transaksi baru.

Materi yang ditunjukkan: fungsi, array, perulangan, percabangan,
linear search (pencarian nama), bubble sort (urut tarif).

Pertanyaan dosen yang mungkin muncul:

- Pencarian nama kok tidak peduli huruf besar-kecil? Nama motor dan kata
  kunci sama-sama diubah jadi huruf kecil dulu pakai `hurufKecil`.
- Urut tarif mengubah data asli? Tidak, yang diurutkan array indeksnya,
  data motor tetap di posisi semula.
- Diskon dihitung dari apa? Subtotal tarif kali lama sewa, potongannya
  persen sesuai lama sewa, totalnya subtotal dikurangi potongan.
- Motor yang sama disewa dua kali bisa? Tidak, statusnya sudah Disewa
  dan `sewaMotor` menolaknya.

Laporan: implementasi Tabel, Sewa, Kembali, Tambah, dan Laporan —
penjelasan cara kerja lima fitur itu beserta potongan kode pentingnya.

### Orang 5 — Kembalikan, Tambah Motor, dan Laporan

Fungsi yang dijelaskan:

- `kembalikanMotor` — pilih transaksi aktif, isi hari telat, denda
  Rp25.000 per hari dihitung otomatis, status motor kembali Tersedia.
  Kalau belum ada transaksi aktif, ditolak dengan pesan.
- `tambahMotor` — motor baru berstatus Tersedia, plat yang sudah terdaftar
  ditolak. Ini pintu masuk data karena data awal kosong.
- `tampilLaporan` — ringkasan angka armada dan transaksi, total pemasukan,
  dan riwayat semua transaksi. Saat kosong angkanya 0 dan riwayatnya
  menampilkan pesan belum ada transaksi.

Alur penjelasan: Tambah Motor mengisi data dari kosong, Kembalikan
menutup transaksi dan mengembalikan status motor, Laporan membaca semua
data yang terkumpul jadi ringkasan dan riwayat.

Materi yang ditunjukkan: fungsi, array, perulangan, percabangan,
linear search (cek plat kembar).

Pertanyaan dosen yang mungkin muncul:

- Plat kembar dicek bagaimana? Linear search membandingkan plat baru
  dengan semua plat yang sudah ada, huruf besar-kecil diabaikan.
- Denda dihitung dari apa? Hari telat yang diisi pengguna dikali
  Rp25.000, lalu ditambahkan ke total pemasukan di Laporan.
- Transaksi selesai dihapus? Tidak, `masihAktif` diubah jadi false supaya
  riwayatnya tetap ada di Laporan.
- Total pemasukan cocok dari mana? Semua `totalBayar` ditambah semua
  `denda`, dihitung ulang tiap Laporan dibuka.

Laporan: pengujian, kesimpulan, dan merapikan gabungan laporan — tabel
hasil uji tiap fitur, kesimpulan, lalu menggabungkan tulisan kelima orang
jadi satu dokumen yang rapi dan seragam.

Catatan laporan: pembagian isi di atas adalah pembagian umum. Susunan bab
akhirnya **menyesuaikan format resmi dari Pak Majid**, jadi sebelum menulis,
cocokkan dulu bab-babnya dengan format resmi itu.

## Aturan kelompok

1. Kode `main.cpp` dipakai apa adanya. Kalau ada yang diubah, sepakati dulu
   berlima dan semua orang tahu perubahannya, supaya tidak ada yang
   menjelaskan kode versi lama.
2. Tiap orang wajib bisa menjalankan demo bagiannya sendiri dari data
   kosong: isi tanggal hari ini, tambah motor, sewa, lalu tunjukkan
   tampilannya.
3. Sebelum presentasi, latihan sekali alur penuh: Dashboard, Kalender,
   Agenda, Board, Tabel (cari dan urut), Tambah Motor, Sewa, Kembalikan,
   Laporan, keluar. Compile dengan
   `g++ -std=c++17 -Wall -Wextra -o main main.cpp`, tidak ada warning,
   tidak ada crash.
4. Layar bersih setiap membuka menu apa pun, termasuk balik ke menu utama,
   dan struk atau hasil tidak hilang sebelum dibaca.
5. Semua bagian penjelasan dan laporan siap sebelum deadline
   **Jumat, 8 Januari 2027, 13.20 WIB**.
