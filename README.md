# Sistem Penyewaan Motor

Final Project Algoritma dan Pemrograman — Kelompok 5 IF01
Universitas Amikom Yogyakarta.

Program CLI C++ untuk mengelola rental motor: daftar armada,
penyewaan, pengembalian, diskon lama sewa, denda keterlambatan,
dan laporan. Data yang sama ditampilkan dalam lima views ala
Notion: Dashboard, Kalender, Agenda, Board, dan Tabel.

Dibangun hanya dengan materi dasar: array paralel, fungsi,
perulangan, dan percabangan. Satu file utama: `main.cpp`.
`v1.cpp` adalah versi lama dengan UI dan fitur yang sama,
disimpan sebagai pembanding. Data hidup selama program berjalan
(tanpa database/file).

## Compile dan jalankan

```sh
g++ -std=c++17 -O2 -Wall -Wextra -o main main.cpp
./main
```

Menu: 1 Dashboard, 2 Kalender, 3 Agenda, 4 Board Armada,
5 Tabel Armada, 6 Sewa Motor, 7 Pengembalian, 8 Tambah Motor,
9 Laporan, 0 Keluar.

Aturan: diskon sewa >= 3 hari 5%, >= 7 hari 10%;
denda telat Rp25.000/hari.
