# Bahan Belajar Final Project Alprog — Sistem Penyewaan Motor

Dokumen ini buat belajar dan persiapan presentasi Kelompok 5.
Isinya penjelasan super detail tiap bagian `MotorcycleRentalSystem.cpp`, peta fungsi,
alur program, cara data disimpan, contoh hitungan, cara struk PDF
bekerja, materi yang ditunjukkan, pertanyaan dosen dan jawabannya,
dan cara menjelaskan per orang.

Kode sekarang 983 baris, termasuk komentar belajar yang detail di
dalam `MotorcycleRentalSystem.cpp` sendiri. Komentar itu tidak mengubah perilaku
program sama sekali, outputnya terbukti identik dengan versi
sebelumnya.

Menu program:

1. Dashboard
2. Tabel Armada
3. Sewa Motor
4. Kembalikan Motor
5. Kelola Motor (Tambah dan Hapus Motor)
6. Laporan
0. Keluar

---

## 1. Gambaran besar program

Program ini aplikasi rental motor di terminal. Pas dibuka, program
menanyakan tanggal hari ini, lalu menampilkan menu utama berulang
sampai pengguna memilih 0. Dari menu bisa lihat ringkasan
(Dashboard), lihat semua motor (Tabel Armada), menyewa motor,
mengembalikan motor, menambah atau menghapus motor (Kelola Motor),
dan melihat laporan.

Data awal ada 3 motor contoh: Honda Beat Rp75.000, Yamaha NMAX
Rp120.000, Honda Vario Rp90.000, semuanya berstatus Tersedia.
Transaksi awalnya kosong. Setiap sewa berhasil, struk tampil di
layar dan otomatis dibuat jadi file PDF `struk-sewa-1.pdf`,
`struk-sewa-2.pdf`, dan seterusnya mengikuti nomor transaksi.

Semua data hanya hidup di memori selama program berjalan. Program
ditutup, data hilang, karena belum memakai file atau database.
Itu memang batasan yang disengaja sesuai materi semester 1.

---

## 2. Alur program dari main()

`main()` ada di paling bawah file, baris 934–983. Alurnya:

1. Layar dibersihkan, judul besar RENTAL MOTOR dicetak.
2. Program menanyakan tanggal, bulan, tahun hari ini. Ditanya
   berulang pakai `while (true)` sampai valid: tahun 2026–2100,
   bulan 1–12, tanggal 1 sampai jumlah hari bulan itu. Batas
   tanggalnya dicek `jumlahHari()`, jadi 31 Februari ditolak dan
   29 Februari hanya diterima di tahun kabisat.
3. Masuk perulangan menu `while (pilihan != 0)`. Tiap putaran:
   layar dibersihkan, judul dan daftar menu dicetak, pengguna
   memilih nomor, lalu `switch` menjalankan fungsi menu yang
   dipilih. Pilihan di luar 0–6 masuk `default`, muncul pesan
   "Pilihan tidak valid."
4. Sesudah menu selesai, program menunggu Enter
   ("Tekan Enter untuk kembali ke menu...") supaya hasil menu
   sempat dibaca sebelum layar dibersihkan lagi.
5. Pilihan 0 mencetak "Terima kasih!" dan program selesai.

Kenapa `main()` di bawah? Karena di C++ fungsi harus sudah
ditulis sebelum dipanggil. Semua fungsi menu ditulis di atas,
`main()` tinggal memanggilnya.

---

## 3. Cara data disimpan: array paralel

Ini konsep paling penting di program ini. Data satu motor tidak
disimpan dalam satu variabel, tapi dipecah ke beberapa array yang
indeksnya sama. Namanya array paralel.

### Data motor, kapasitas 50

| Array | Isi | Contoh indeks 0 |
|---|---|---|
| `namaMotor[50]` | nama motor | "Honda Beat" |
| `platMotor[50]` | plat nomor | "AB 1234 XY" |
| `tarifMotor[50]` | tarif per hari | 75000 |
| `statusMotor[50]` | "Tersedia" atau "Disewa" | "Tersedia" |

`jumlahMotor` mencatat berapa slot yang sudah terisi, mulai dari
3. Motor baru disimpan di indeks `jumlahMotor`, lalu
`jumlahMotor` bertambah satu. ID yang tampil di layar adalah
indeks + 1, karena indeks mulai 0 tapi manusia menghitung dari 1.

### Data transaksi, kapasitas 100

Satu transaksi sewa dipecah ke array-array ini, indeks sama:

| Array | Isi |
|---|---|
| `namaPenyewa[100]` | nama yang menyewa |
| `motorDisewa[100]` | indeks motor yang disewa |
| `namaMotorDisewa[100]` | nama motor, disimpan sendiri |
| `lamaSewa[100]` | lama sewa dalam hari |
| `tglSewa/blnSewa/thnSewa[100]` | tanggal mulai |
| `tglKembali/blnKembali/thnKembali[100]` | tanggal kembali |
| `totalBayar[100]` | total sesudah diskon |
| `denda[100]` | denda telat, awalnya 0 |
| `masihAktif[100]` | true kalau belum dikembalikan |

`jumlahTransaksi` mulai 0, bertambah satu tiap sewa berhasil.
Transaksi baru selalu disimpan di indeks `jumlahTransaksi`,
yaitu slot kosong berikutnya.

Kenapa nama motor disimpan juga di transaksi
(`namaMotorDisewa`)? Supaya riwayat laporan tetap benar kalau
motornya nanti dihapus dari data motor. Kalau laporan mengambil
nama dari `namaMotor[motorDisewa[i]]`, sesudah motor dihapus dan
daftar bergeser, namanya bisa salah atau indeksnya keluar batas.

### Data pendukung

- `hariIni`, `bulanIni`, `tahunIni`: tanggal hari ini, variabel
  global yang diisi di `main()` dan dibaca semua fungsi.
- `namaBulan[12]`, `bulanPendek[12]`: nama bulan lengkap dan
  singkat. Indeks 0 isinya Januari, jadi bulan ke-n diambil dari
  indeks n-1.
- `hariDalamBulan[12]`: jumlah hari tiap bulan, Februari 28,
  nanti jadi 29 di tahun kabisat lewat `jumlahHari()`.

Variabel global artinya dideklarasikan di luar fungsi, jadi semua
fungsi bisa membaca dan mengubahnya. Itu cara program ini berbagi
data antar menu tanpa parameter yang ribet.

---

## 4. Peta fungsi

| Fungsi | Tugas | Dipanggil dari |
|---|---|---|
| `panjangTeks(teks)` | hitung jumlah huruf manual | banyak tempat |
| `panjangPas(teks, maks)` | cek panjang teks 1..maks | sewa, kelola |
| `cetakRata(teks, lebar)` | cetak teks + spasi sampai lebar pas | dashboard, tabel, laporan |
| `bacaTeks(pesan)` | baca satu baris ketikan user | semua menu |
| `bacaAngka(pesan)` | baca ketikan jadi angka, -1 kalau bukan angka | semua menu |
| `angkaJadiTeks(angka)` | ubah angka jadi teks manual | banyak tempat |
| `rupiah(angka)` | format uang, contoh Rp213.750 | banyak tempat |
| `hurufKecil(teks)` | ubah huruf besar jadi kecil | cek plat duplikat |
| `bersihkanLayar()` | cetak 50 baris kosong | judul, main |
| `garis()` | cetak garis pemisah | judul, menu |
| `judulLayar(judul)` | kepala tiap menu | semua menu |
| `tampilJudul()` | judul besar RENTAL MOTOR | main |
| `jumlahHari(bulan, tahun)` | jumlah hari satu bulan | main, hitung kembali |
| `tanggalSingkat(tgl, bln, thn)` | "30 Des 2026" | dashboard, tabel, sewa |
| `kodeTanggal(tgl, bln, thn)` | tanggal jadi satu angka 20261230 | dashboard |
| `hitungStatus(status)` | hitung motor per status | dashboard, sewa, laporan |
| `hitungPemasukan()` | total sewa + denda semua transaksi | dashboard, laporan |
| `tampilDashboard()` | layar ringkasan | menu 1 |
| `cariTransaksiAktif(motor)` | cari transaksi aktif motor ini, -1 kalau tidak ada | tabel |
| `tampilTabel()` | tabel semua motor | menu 2 |
| `hitungTanggalKembali(t)` | hitung tanggal kembali transaksi t | sewa |
| `persenDiskon(lama)` | persen diskon dari lama sewa | sewa, struk |
| `buatPDF(nama, hasil)` | buat file PDF lewat browser headless | cetak struk |
| `cetakStrukPDF(t, subtotal, potongan)` | susun isi struk, buat PDF | sewa |
| `sewaMotor()` | menu sewa | menu 3 |
| `kembalikanMotor()` | menu kembalikan + denda | menu 4 |
| `kelolaMotor()` | sub menu tambah dan hapus | menu 5 |
| `tampilLaporan()` | ringkasan + riwayat | menu 6 |
| `main()` | input tanggal + perulangan menu | pintu masuk |

---

## 5. Penjelasan tiap bagian

### Bagian 1 — Fondasi dan fungsi bantu (Orang 1, baris 1–311)

Isinya data global dan alat kecil yang dipakai semua menu.
Dibuat jadi fungsi supaya kode yang sama tidak ditulis ulang.

- `bacaTeks()` membaca ketikan huruf demi huruf pakai
  `scanf("%c")` sampai Enter. Makanya nama berspasi seperti
  "Honda Beat" bisa masuk. Sengaja tidak pakai `getline()`
  karena belum dipelajari.
- `bacaAngka()` membaca teks dulu, lalu mengubahnya jadi angka
  per karakter dengan rumus `angka = angka*10 + (teks[i]-'0')`.
  Contoh ketik "123": mulai 0, jadi 1, jadi 12, jadi 123.
  Kalau ada huruf, hasilnya -1, jadi menu yang diketik huruf
  jatuh ke pilihan tidak valid dan program tidak crash.
- `angkaJadiTeks()` kebalikannya: digit diambil dari belakang
  pakai sisa bagi 10, diubah jadi karakter pakai `'0'+digit`,
  ditaruh di depan teks. Sengaja tidak pakai `to_string()`.
- `rupiah()` menyisipkan titik tiap tiga digit dari kanan,
  contoh 213750 jadi "Rp213.750".
- `cetakRata()` pengganti `setw` manual: cetak teks, lalu tambah
  spasi pakai perulangan sampai lebarnya pas, biar kolom lurus.
- `panjangTeks()` menghitung huruf satu per satu sampai tanda
  akhir teks `'\0'`, pengganti `.length()` manual.
- `hurufKecil()` menambah 32 ke kode huruf besar, karena jarak
  kode 'A' ke 'a' memang 32. Dipakai cek plat duplikat.
- `bersihkanLayar()` mencetak 50 baris kosong. Tulisan lama
  terdorong ke atas, bukan terhapus beneran, masih bisa
  di-scroll. Dipilih biar tidak pakai `system("cls")`.
- `jumlahHari()` menjawab jumlah hari satu bulan, Februari
  tahun kabisat (habis dibagi 4) jadi 29.

### Bagian 2 — Dashboard (Orang 2, baris 312–471)

Layar ringkasan, isinya lima blok:

1. Tanggal hari ini dan tiga kotak: total motor, tersedia,
   disewa. Jumlah per status dihitung `hitungStatus()` yang
   mengecek `statusMotor` satu per satu.
2. Total pemasukan dari `hitungPemasukan()`, menjumlahkan
   `totalBayar + denda` semua transaksi.
3. Jadwal hari ini: transaksi yang tanggal sewanya sama dengan
   hari ini, ditampilkan sebagai SEWA BARU.
4. Jadwal kembali terdekat: transaksi aktif dikumpulkan ke
   array `urutan[]`, lalu diurutkan pakai bubble sort. Dua
   tanggal bersebelahan dibandingkan lewat `kodeTanggal()`
   yang mengubah tanggal jadi satu angka, contoh 2 Jan 2027
   jadi 20270102. Kalau kiri lebih akhir dari kanan, posisinya
   ditukar. Yang ditukar cuma nomor urutannya, data aslinya
   tidak pindah.
5. Batang ketersediaan: panjang 20 kotak, yang terisi `#`
   sebanding jumlahnya, rumus `jumlah*20/jumlahMotor`.
   Contoh 2 dari 3 tersedia: 2*20/3 = 13 kotak terisi.
   Dicek `jumlahMotor>0` dulu supaya tidak membagi nol.

### Bagian 3 — Tabel Armada (Orang 3, baris 472–535)

Tabel langsung menampilkan semua motor tanpa submenu. Kolomnya
ID, nama, plat, tarif, status, penyewa, tanggal kembali.
Penyewa dan tanggal kembali diambil dari transaksi aktif motor
itu lewat `cariTransaksiAktif()`, yang mencari satu per satu
(linear search) transaksi yang `masihAktif` dan
`motorDisewa`-nya cocok. Kalau tidak sedang disewa, kolomnya
tanda `-`. Di bawah tabel ada total motor.

### Bagian 4 — Sewa Motor dan struk PDF (Orang 4, baris 536–757)

Alur sewa langkah demi langkah:

1. Cek kapasitas transaksi dan ada motor Tersedia. Kalau tidak
   ada, diarahkan ke menu Kelola Motor.
2. Tampilkan motor yang Tersedia saja, user memilih nomor.
   Nomor dicek harus ada dan tidak sedang Disewa.
3. Isi nama penyewa (1–20 karakter) dan lama sewa (1–365 hari),
   keduanya divalidasi. Kalau gagal, fungsi langsung berhenti
   dan tidak ada data yang berubah.
4. Hitung uangnya: subtotal = tarif × lama, persen diskon dari
   `persenDiskon()`, potongan = subtotal × persen / 100,
   total = subtotal − potongan.
5. Transaksi disimpan di indeks `jumlahTransaksi`, tanggal
   mulai = hari ini, tanggal kembali dihitung
   `hitungTanggalKembali()`, status motor jadi Disewa,
   `jumlahTransaksi` bertambah.
6. Struk dicetak di layar, lalu `cetakStrukPDF()` membuat
   file PDF-nya otomatis.

Diskon: sewa 7 hari atau lebih 10%, 3 hari atau lebih 5%,
di bawah itu 0%. Di `persenDiskon()` yang dicek yang terbesar
dulu, karena sewa 7 hari juga memenuhi syarat 3 hari.

Tanggal kembali: tanggal sewa + lama, kalau lewat akhir bulan
dikurangi jumlah hari bulan itu dan bulan maju satu, diulang
sampai valid. Bulan lewat 12 balik ke Januari, tahun tambah.

### Bagian 5 — Kembalikan, Kelola, Laporan (Orang 5, baris 758–925)

- `kembalikanMotor()`: tampilkan transaksi aktif, user memilih
  nomor transaksi dan mengisi telat berapa hari. Denda =
  telat × Rp25.000. Sesudah itu `masihAktif` jadi false dan
  status motor balik Tersedia. Transaksi yang sudah selesai
  ditolak supaya tidak dikembalikan dua kali.
- `kelolaMotor()`: sub menu 1 Tambah, 2 Hapus, 0 Kembali.
  Tambah meminta nama, plat, tarif dengan validasi. Ketik 0 di
  nama artinya batal. Plat tidak boleh dobel, dicek perulangan
  dengan perbandingan huruf kecil, jadi beda huruf besar kecil
  tetap dianggap sama. Motor baru berstatus Tersedia.
  Hapus menampilkan daftar motor, ketik 0 buat kembali. Motor
  Disewa tidak bisa dihapus. Menghapus caranya menggeser motor
  di bawahnya naik satu per satu menimpa yang dihapus, lalu
  `jumlahMotor` berkurang. Nomor motor di transaksi lama yang
  lebih besar dari yang dihapus ikut dikurangi satu, supaya
  tetap menunjuk motor yang sama sesudah bergeser.
- `tampilLaporan()`: ringkasan jumlah motor per status, jumlah
  transaksi, aktif, selesai (total − aktif), total pemasukan,
  lalu riwayat semua transaksi satu baris per transaksi.

### Menu utama (Orang 1, baris 926–983)

Sudah dijelaskan di bab 2: input tanggal sampai valid, lalu
perulangan menu dengan `switch`.

---

## 6. Contoh hitungan

### Diskon

- Beat Rp75.000 × 3 hari: subtotal Rp225.000, diskon 5% =
  Rp11.250, total bayar Rp213.750.
- NMAX Rp120.000 × 7 hari: subtotal Rp840.000, diskon 10% =
  Rp84.000, total Rp756.000.
- Vario Rp90.000 × 2 hari: subtotal Rp180.000, diskon 0%,
  total Rp180.000.

### Denda

Telat 2 hari: 2 × Rp25.000 = Rp50.000. Denda ikut masuk total
pemasukan di Dashboard dan Laporan. Contoh gabungan: sewa Beat
Rp213.750 lalu telat 2 hari, pemasukan dari transaksi itu
Rp213.750 + Rp50.000 = Rp263.750.

### Tanggal kembali

- Sewa 30 Des 2026 selama 3 hari: 30+3 = 33, Desember 31 hari,
  33−31 = 2, bulan 13 jadi Januari 2027. Kembali 2 Jan 2027.
- Sewa 27 Feb 2028 selama 2 hari: 2028 kabisat, Februari 29
  hari, 27+2 = 29, masih di Februari. Kembali 29 Feb 2028.
- Sewa 27 Feb 2027 selama 2 hari: 2027 bukan kabisat, Februari
  28 hari, 27+2 = 29, 29−28 = 1, bulan maju. Kembali 1 Mar 2027.

### Batang ketersediaan

3 motor, 2 tersedia, 1 disewa. Tersedia: 2×20/3 = 13 kotak
`#`, 7 kotak `-`. Disewa: 1×20/3 = 6 kotak `#`, 14 kotak `-`.
Pembagian bilangan bulat, sisa dibuang.

---

## 7. Cara struk PDF bekerja

Sesudah sewa berhasil, `cetakStrukPDF()` menyusun isi struk
sebagai teks HTML: tiap baris diakhiri `<br>` (baris baru di
HTML), isinya nomor struk, penyewa, motor, plat, tanggal sewa
dan kembali, lama, tarif, subtotal, diskon, total bayar.

Lalu `buatPDF()` membungkus isi itu dengan ukuran kertas
80×100mm (ukuran struk) dan menjalankan browser tanpa tampilan
(headless) lewat `system()`, diperintah mencetak halaman itu
jadi PDF dengan `--print-to-pdf`. Di Windows browsernya
Microsoft Edge, di Linux dicoba chromium, google-chrome, lalu
brave, masing-masing diberi `timeout 20` supaya program tidak
nyangkut kalau browser macet. Pilihan perintahnya memakai
`#ifdef _WIN32`, artinya dipilih pas compile sesuai sistem
operasi. `.c_str()` mengubah string jadi teks gaya C yang
diminta `system()`. Ini satu-satunya tempat `system` dan
`c_str` dipakai, mengikuti contoh yang diberikan.

Nama file mengikuti nomor transaksi: transaksi pertama
`struk-sewa-1.pdf`, kedua `struk-sewa-2.pdf`, tersimpan di
folder program berjalan. Kalau browser tidak ada atau gagal,
muncul pesan "Gagal membuat struk PDF." dan program tetap jalan,
data sewanya tidak batal.

Di laptop Risyad sudah terpasang Chrome portabel sebagai
`chromium` di `~/.local/bin`, jadi struk PDF jalan apa adanya
di Linux. Di Windows jalurnya Edge.

---

## 8. Materi yang ditunjukkan

- **Fungsi**: program dipecah jadi 28 fungsi kecil, tiap fungsi
  satu tugas, ada yang mengembalikan nilai (`bacaAngka`,
  `persenDiskon`) ada yang tidak (`tampilTabel`, `garis`).
  Parameter dipakai buat mengirim data masuk, `return` buat
  hasil keluar.
- **Array**: array paralel data motor dan transaksi, array
  nama bulan, array urutan buat bubble sort. Indeks mulai 0.
- **Perulangan**: `for` buat jalan di array (hitung status,
  cetak tabel, geser motor), `while` buat menu utama, validasi
  tanggal, baca teks huruf demi huruf, dan hitung tanggal
  kembali.
- **Percabangan**: `if/else` buat validasi dan diskon,
  `switch` buat pilihan menu utama.
- **Bubble sort**: mengurutkan jadwal kembali terdekat di
  Dashboard.
- **Linear search**: `cariTransaksiAktif()` mencari transaksi
  satu per satu.

Yang sengaja tidak dipakai karena belum dipelajari: struct,
class, vector, pointer, file I/O, `getline`, `.length()`,
`.substr()`, `to_string()`, `setw`. Semua diganti cara manual
pakai perulangan, dan itu justru menunjukkan paham dasarnya.

---

## 9. Pertanyaan dosen dan jawabannya

- **Kenapa tidak pakai struct?** Materi semester ini fungsi,
  array, perulangan, percabangan. Data satu motor disimpan di
  beberapa array dengan indeks yang sama, namanya array paralel.
- **Kenapa ada 3 motor contoh?** Biar pas pengujian tidak usah
  mengisi terus. Motor lain tetap ditambah lewat Kelola Motor.
- **Kalau user mengetik huruf di menu?** `bacaAngka()`
  mengembalikan -1, masuk pilihan tidak valid, program tetap
  jalan, tidak crash.
- **Kapasitas datanya berapa?** 50 motor dan 100 transaksi,
  dibatasi ukuran array. Kalau penuh, muncul pesan gagal.
- **Sewa 3 hari tarif Rp75.000 totalnya?** Subtotal Rp225.000,
  diskon 5% Rp11.250, total Rp213.750.
- **Motor yang sedang disewa bisa disewa lagi?** Tidak, ditolak
  karena statusnya Disewa, dan daftar pilihan hanya menampilkan
  yang Tersedia.
- **Tanggal kembali melewati akhir bulan bagaimana?** Tanggal
  sewa ditambah lama, lalu dikurangi jumlah hari bulan itu
  berulang kali sampai valid, termasuk Februari kabisat.
- **Kenapa tanggal diubah jadi satu angka di Dashboard?** Biar
  gampang dibandingkan buat bubble sort, angka lebih besar
  berarti tanggal lebih akhir.
- **Telat 2 hari dendanya?** 2 × Rp25.000 = Rp50.000, masuk
  total pemasukan.
- **Plat sama bisa didaftarkan dua kali?** Tidak, ditolak, dan
  perbandingannya tidak peka huruf besar kecil.
- **Motor Disewa bisa dihapus?** Tidak, harus dikembalikan dulu
  sampai Tersedia.
- **Riwayat rusak kalau motor dihapus?** Tidak, nama motor
  disimpan di transaksi dan indeks transaksi lama disesuaikan
  sesudah penggeseran.
- **Data tersimpan sesudah program ditutup?** Tidak, hanya di
  memori, karena belum memakai file. Struk PDF yang tersimpan
  sebagai file.
- **Struk PDF dibuat pakai apa?** Isi struk disusun jadi HTML
  ukuran 80mm, lalu browser headless diperintah mencetaknya
  jadi PDF. Edge di Windows, Chromium/Chrome/Brave di Linux.
- **Kenapa bersihkan layar pakai baris kosong?** Biar tidak
  pakai `system("cls")`, caranya 50 baris kosong mendorong
  tulisan lama ke atas.
- **Status motor ada apa saja?** Hanya Tersedia dan Disewa.

---

## 10. Cara menjelaskan per orang

Pembagian lengkapnya ada di `TeamWorkDivision.md`. Ringkasnya:

- **Orang 1** (baris 1–311 dan 926–983): fondasi. Jelaskan
  array paralel dan contoh indeks 0, motor contoh, cara
  `bacaAngka` mengubah teks jadi angka dan menolak huruf,
  bersihkan layar pakai baris kosong, lalu `main()`: input
  tanggal valid dan perulangan menu `switch`. Laporan:
  pendahuluan dan latar belakang.
- **Orang 2** (baris 312–471): Dashboard. Jelaskan kotak
  ringkasan dan `hitungStatus`, total pemasukan, jadwal hari
  ini, bubble sort jadwal kembali dengan `kodeTanggal`, dan
  batang ketersediaan. Laporan: perancangan dan flowchart.
- **Orang 3** (baris 472–535): Tabel Armada. Jelaskan tabel
  langsung tampil, kolom-kolomnya, dan `cariTransaksiAktif`
  linear search buat kolom penyewa dan kembali. Laporan:
  implementasi Dashboard dan Tabel.
- **Orang 4** (baris 536–757): Sewa dan struk PDF. Jelaskan
  alur sewa, validasi, hitungan diskon dengan contoh angka,
  tanggal kembali melewati akhir bulan, penyimpanan transaksi,
  dan cara struk PDF dibuat. Laporan: implementasi Sewa,
  Kembali, Tambah, Hapus, Laporan.
- **Orang 5** (baris 758–925): Kembalikan, Kelola, Laporan.
  Jelaskan denda, tambah motor dan cek plat dobel, hapus motor
  dengan penggeseran dan penyesuaian indeks transaksi, lalu
  ringkasan dan riwayat laporan. Laporan: pengujian,
  kesimpulan, merapikan gabungan laporan.

Tiap orang wajib paham bagiannya dan membaca bagian lain secara
umum supaya nyambung saat ditanya. Latihan menjalankan program:
tambah motor, sewa, cek Dashboard dan Tabel, kembalikan dengan
denda, hapus motor, cek Laporan, cek file struk PDF muncul.

Compile dan jalankan:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o MotorcycleRentalSystem MotorcycleRentalSystem.cpp
./MotorcycleRentalSystem
```

Deadline: Jumat, 8 Januari 2027, 13.20 WIB.
