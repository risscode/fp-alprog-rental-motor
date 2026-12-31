# Dokumentasi Tes Final Project Alprog — Sistem Penyewaan Motor

Tanggal tes: 30 Desember 2026
Program: `MotorcycleRentalSystem.cpp`, 729 baris sesudah Tambah dan Hapus Motor digabung jadi menu Kelola Motor
Penguji: Monchik sebagai tester

## Ringkasan

Program diuji penuh sesudah audit deadcode. Hasilnya **30 dari 30 kasus
lolos**. Compile bersih tanpa warning. Struk PDF otomatis terbentuk
setiap sewa berhasil dan isinya cocok. Laporan cocok dengan hitungan
manual. Ada beberapa temuan sisa di bagian bawah, sifatnya kekurangan
validasi, bukan penghalang program jalan.

## Cara compile dan run

```fish
cd "/media/Data/project/final project"
g++ -std=c++17 -O2 -Wall -Wextra -o MotorcycleRentalSystem MotorcycleRentalSystem.cpp
./MotorcycleRentalSystem
```

Di Windows, compile dari folder project lalu jalankan file `.exe`-nya.
Struk PDF di Windows memakai Microsoft Edge, di Linux memakai
Chromium/Chrome/Brave yang terpasang.

## Audit deadcode

Pemeriksaan dilakukan tiga lapis: compiler dengan `-Wall -Wextra
-Wunused`, hitungan pemanggilan tiap fungsi dan pemakaian tiap
variabel global, lalu baca alur kode manual per cabang.

Hasil pemeriksaan:

- 28 fungsi selain `main`, semuanya dipanggil minimal satu kali.
  Tidak ada fungsi mati.
- 25 variabel dan array global, semuanya dibaca dan ditulis.
  Tidak ada array nganggur.
- Tidak ada parameter tidak dipakai, baris sesudah `return`, atau
  variabel lokal tidak dibaca. Compiler tidak memberi warning apa pun.
- Pesan data kosong tetap dipertahankan karena memang bisa muncul
  kalau semua motor dihapus, dan itu terbukti di kasus tes nomor 25.

Deadcode yang ditemukan dan dihapus:

1. Cabang jadwal `KEMBALI` di Jadwal Hari Ini pada Dashboard, 4 baris.
   Sewa selalu mulai hari ini dan lama sewa minimal 1 hari, jadi
   tanggal kembali selalu besok atau lebih. Cabang itu tidak akan
   pernah jalan. Jadwal kembali tetap tampil di bagian Jadwal Kembali
   Terdekat, jadi tidak ada informasi yang hilang.
2. Nilai awal `hariIni = 1`, `bulanIni = 1`, `tahunIni = 2026`.
   Ketiganya selalu ditimpa input tanggal di awal program sebelum
   dibaca, jadi nilai awalnya tidak pernah dipakai.

Bukti perilaku tidak berubah: alur lengkap yang sama dijalankan pada
versi sebelum dan sesudah audit, outputnya identik byte per byte,
55.661 byte dua-duanya. Versi sebelum audit disimpan di
`backup/main-sebelum-audit-deadcode-2-2026-12-30.cpp`.

## Hasil tes

Semua kasus dijalankan scripted, input diketik persis seperti pengguna.
Tanggal hari ini yang dipakai 30 Desember 2026, kecuali disebut lain.

| No | Kasus | Input inti | Hasil diharapkan | Hasil nyata | Status |
|---|---|---|---|---|---|
| 1 | Tanggal invalid lalu valid | 32/13/2025 lalu 30/12/2026 | Ditolak, diminta lagi | "Tanggal tidak valid, coba lagi." lalu masuk menu | Lolos |
| 2 | Dashboard awal | Menu 1 | 3 motor, pemasukan Rp0, jadwal kosong | Sesuai | Lolos |
| 3 | Tabel awal | Menu 2 | Beat, NMAX, Vario tampil | Total 3 motor | Lolos |
| 4 | Sewa diskon 5% dan struk PDF | Beat, Budi, 3 hari | Total Rp213.750, PDF terbentuk | Sesuai, `struk-sewa-1.pdf` ada | Lolos |
| 5 | Sewa diskon 10% | NMAX, Ani, 7 hari | Total Rp756.000 | Sesuai | Lolos |
| 6 | Sewa tanpa diskon | Vario, Cici, 1 hari | Total Rp90.000 | Sesuai | Lolos |
| 7 | Sewa motor sedang disewa | Sewa Beat dua kali | Ditolak | "GAGAL: motor sedang disewa." | Lolos |
| 8 | Sewa nomor invalid | Nomor 99 | Ditolak | "GAGAL: motor tidak ditemukan." | Lolos |
| 9 | Sewa nama kosong | Nama dikosongkan | Ditolak | "GAGAL: nama harus 1-20 karakter." | Lolos |
| 10 | Sewa lama 0 hari | Lama 0 | Ditolak | "GAGAL: lama sewa harus 1-365 hari." | Lolos |
| 11 | Sewa lama 366 hari | Lama 366 | Ditolak | Pesan sama | Lolos |
| 12 | Kembalikan tepat waktu | Telat 0 | Denda Rp0, status Tersedia | Sesuai | Lolos |
| 13 | Kembalikan telat | Telat 2 hari | Denda Rp50.000 | Sesuai | Lolos |
| 14 | Kembalikan transaksi selesai | Transaksi 1 dua kali | Ditolak | "GAGAL: transaksi sudah selesai." | Lolos |
| 15 | Kembalikan nomor invalid | Nomor 99 | Ditolak | "GAGAL: transaksi tidak ditemukan." | Lolos |
| 16 | Kembalikan tanpa transaksi aktif | Menu 4 langsung | Pesan belum ada transaksi | Sesuai | Lolos |
| 17 | Tambah motor ketik 0 | Menu 5, sub menu 1, lalu 0 | Kembali, motor tetap 3 | Sesuai | Lolos |
| 18 | Tambah motor normal | Yamaha Mio, AB 9999 ZZ, 70000 | Tersimpan ID 4 | Total 4 motor | Lolos |
| 19 | Plat duplikat huruf kecil | `ab 1234 xy` | Ditolak | "GAGAL: plat sudah terdaftar." | Lolos |
| 20 | Tambah tarif invalid | Tarif 0 | Ditolak | "GAGAL: tarif harus 1-1000000." | Lolos |
| 21 | Hapus motor tersedia | Hapus Vario | Terhapus, total 2 | Sesuai | Lolos |
| 22 | Hapus motor disewa | NMAX sedang disewa | Ditolak | "GAGAL: motor sedang disewa, tidak bisa dihapus." | Lolos |
| 23 | Hapus ketik 0 | Menu 5, sub menu 2, lalu 0 | Kembali ke menu utama | Sesuai | Lolos |
| 24 | Hapus nomor invalid | Nomor 99 | Ditolak | "GAGAL: motor tidak ditemukan." | Lolos |
| 25 | Hapus semua, data kosong | Hapus 3 motor, buka semua menu | Pesan data kosong, tidak crash | Sesuai di Dashboard, Tabel, Hapus, Sewa | Lolos |
| 26 | Laporan cocok manual | Sewa Beat 3 hari, NMAX 7 hari, denda Rp50.000 | Rp213.750 + Rp756.000 + Rp50.000 = Rp1.019.750 | Total pemasukan Rp1.019.750 | Lolos |
| 27 | Menu huruf dan nomor luar | `x` lalu `9` | Ditolak, tidak crash | "Pilihan tidak valid." | Lolos |
| 28 | Tanggal kembali lintas tahun | Sewa 30 Des 2026, 3 hari | Kembali 2 Jan 2027 | Sesuai | Lolos |
| 29 | Kabisat | Sewa 28 Feb 2028, 1 hari | Kembali 29 Feb 2028 | Sesuai | Lolos |
| 30 | Dashboard jadwal | Sewa lalu menu 1 | Sewa baru dan jadwal kembali tampil | Sesuai | Lolos |

Struk PDF diuji terpisah di laptop dengan browser asli: sewa Beat
oleh Budi 3 hari menghasilkan `struk-sewa-1.pdf` satu halaman ukuran
80 x 100 mm, isinya Budi, Honda Beat, AB 1234 XY, 30 Des 2026 sampai
2 Jan 2027, tarif Rp75.000, subtotal Rp225.000, diskon 5% Rp11.250,
total bayar Rp213.750. Cocok dengan struk di layar.

## Temuan sisa yang perlu revisi

Urut dari yang paling terasa. Semuanya kekurangan validasi, program
tetap jalan dan alur utama benar.

1. **Compiler lama Windows gagal compile.** Kode memakai `scanf` dan
   `system` tanpa `#include <cstdio>` dan `<cstdlib>`. Di compiler
   modern lolos karena ikut terbawa `<iostream>`, di MinGW lama
   seperti 4.5.0 error. Ini akar error Windows yang pernah muncul.
2. **Plat duplikat lolos kalau ada spasi ekstra** di akhir, contoh
   `AB 1234 XY ` dengan spasi di belakang diterima sebagai plat baru.
3. **Nama dan plat isinya spasi saja diterima** sebagai data valid,
   karena yang dicek hanya panjang teks.
4. **Nama motor 20 karakter membuat kolom tabel bertabrakan**, contoh
   `HondaBeatStreetFI123AB 1111 AA` tanpa jarak ke kolom plat.
5. **29 Februari 2100 diterima** padahal 2100 bukan tahun kabisat.
   Aturan kabisat di kode hanya membagi 4, belum aturan 100 dan 400.
6. **Input habis di pengisian tanggal membuat loop tidak berhenti.**
   Kalau program dijalankan tanpa input, ia berputar terus meminta
   tanggal. Di pemakaian normal dengan keyboard ini tidak terjadi.
7. **Data hilang saat program ditutup.** Memang disengaja, belum
   memakai file. Sewa selalu mulai hari ini dan hari telat diisi
   manual, juga sesuai rancangan sekarang.

## Kesimpulan

Siap dipakai dan dipresentasikan. Alur utama, diskon, denda, hapus
motor, laporan, dan struk PDF semua terbukti benar. Temuan sisa di
atas layak direvisi kalau ada waktu, yang paling penting nomor 1
kalau program akan dicompile di Windows dengan compiler lama.
