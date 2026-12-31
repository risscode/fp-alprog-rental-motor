# Sistem Penyewaan Motor

Final Project Algoritma dan Pemrograman — Kelompok 5 IF01
Universitas Amikom Yogyakarta.

Dibangun hanya dengan materi dasar: array paralel, fungsi,
perulangan, dan percabangan.

Ada dua versi kode yang isinya sama persis, bedanya cuma komentar:

- `MotorcycleRentalSystem.cpp` — versi kode murni, komentar pendek gaya mahasiswa.
  Ini yang dipakai buat presentasi dan pengumpulan.
- `MotorcycleRentalSystem-Explained.cpp` — versi dengan penjelasan detail tiap
  bagian, buat bahan belajar dan persiapan menjawab pertanyaan dosen.

`v1.cpp` adalah versi lama yang fiturnya lebih banyak,
disimpan sebagai pembanding. Data awal ada 3 motor contoh
(Honda Beat, Yamaha NMAX, Honda Vario), transaksi diisi lokal
saat program berjalan (tanpa database/file). Setiap sewa berhasil,
struknya otomatis dibuat jadi PDF (`struk-sewa-1.pdf`, dan seterusnya).

## Compile dan jalankan

```sh
g++ -std=c++17 -O2 -Wall -Wextra -o MotorcycleRentalSystem MotorcycleRentalSystem.cpp
./MotorcycleRentalSystem
```

Menu: 1 Dashboard, 2 Tabel Armada, 3 Sewa Motor,
4 Kembalikan Motor, 5 Kelola Motor (Tambah dan Hapus),
6 Laporan, 0 Keluar.

Aturan: diskon sewa >= 3 hari 5%, >= 7 hari 10%;
denda telat Rp25.000/hari.
