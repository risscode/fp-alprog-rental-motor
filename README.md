# Sistem Penyewaan Motor

Final Project Algoritma dan Pemrograman — Kelompok 5 IF01
Universitas Amikom Yogyakarta.

Dibangun hanya dengan materi dasar: array paralel, fungsi,
perulangan, dan percabangan. Satu file utama: `main.cpp`.
`v1.cpp` adalah versi lama yang fiturnya lebih banyak,
disimpan sebagai pembanding. Data awal kosong dan diisi lokal
saat program berjalan (tanpa database/file).

## Compile dan jalankan

```sh
g++ -std=c++17 -O2 -Wall -Wextra -o main main.cpp
./main
```

Menu: 1 Dashboard, 2 Tabel Armada, 3 Sewa Motor,
4 Kembalikan Motor, 5 Tambah Motor, 6 Laporan, 0 Keluar.

Aturan: diskon sewa >= 3 hari 5%, >= 7 hari 10%;
denda telat Rp25.000/hari.
