// Sistem Penyewaan Motor - Final Project Alprog, Kelompok 5
// Program ini memakai fungsi, array, perulangan, dan percabangan.
//
// Struktur file ini dibagi 5 bagian, satu bagian satu orang.
// Tiap bagian bisa dicopot dan dipasang lagi selama deklarasi
// fungsinya tetap ada di daftar deklarasi di bawah data bersama.
// Data bersama di Bagian 1 adalah kontrak antar bagian:
// semua bagian membaca dan menulis array yang sama di sana.
#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib> // untuk system(), dipakai membersihkan layar
using namespace std;

// Tanggal hari ini diisi pengguna sekali di awal program.
int hariIni = 1;
int bulanIni = 1;
int tahunIni = 2026;

string namaBulan[12] = {"Januari", "Februari", "Maret", "April", "Mei", "Juni",
    "Juli", "Agustus", "September", "Oktober", "November", "Desember"};
int hariDalamBulan[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// Data motor disimpan di array paralel.
// Artinya indeks yang sama adalah motor yang sama.
// Contoh: namaMotor[0], platMotor[0], tarifMotor[0] adalah motor pertama.
// Awalnya kosong. Data diisi lokal saat program berjalan,
// lewat menu Tambah Motor, jadi tidak ada data contoh di kode.
string namaMotor[50];
string platMotor[50];
int tarifMotor[50];
string statusMotor[50];
int jumlahMotor = 0;

// Data transaksi juga array paralel dan awalnya kosong.
// Isinya bertambah tiap ada penyewaan lewat menu Sewa Motor.
string namaPenyewa[100];
int motorDisewa[100];   // nomor indeks motornya
int lamaSewa[100];      // dalam hari
int tglSewa[100];
int blnSewa[100];
int thnSewa[100];
int tglKembali[100];
int blnKembali[100];
int thnKembali[100];
int totalBayar[100];
int denda[100];
bool masihAktif[100];
int jumlahTransaksi = 0;

// ---------- Deklarasi fungsi semua bagian ----------
// Daftar ini membuat urutan bagian di bawah bebas dipindah.
// Bagian 1 - fondasi
string bacaTeks(string pesan);
int bacaAngka(string pesan);
string rupiah(long long angka);
string hurufKecil(string teks);
void bersihkanLayar();
void garis();
void judulLayar(string judul);
void tampilJudul();
int jumlahHari(int bulan, int tahun);
// Bagian 2 - Dashboard
string tanggalSingkat(int tgl, int bln, int thn);
int kodeTanggal(int tgl, int bln, int thn);
int hitungStatus(string status);
long long hitungPemasukan();
void tampilDashboard();
// Bagian 3 - Tabel Armada
int cariTransaksiAktif(int motor);
void gambarTabel(string cari, bool urutTermurah);
void tampilTabel();
// Bagian 4 - Sewa Motor
void hitungTanggalKembali(int t);
int persenDiskon(int lama);
void sewaMotor();
// Bagian 5 - Kembalikan, Tambah Motor, Laporan
void kembalikanMotor();
void tambahMotor();
void tampilLaporan();

// ============================================================
// BAGIAN 1 - FONDASI
// Isi    : data bersama di atas, fungsi bantu, judul, menu utama di akhir file
// Fungsi : bacaTeks, bacaAngka, rupiah, hurufKecil, bersihkanLayar, garis, judulLayar, tampilJudul, jumlahHari, main
// ============================================================

// Membaca satu baris ketikan pengguna.
string bacaTeks(string pesan) {
    string teks;
    cout << pesan;
    if (!getline(cin, teks)) return "0";
    return teks;
}

// Membaca angka. Kalau yang diketik bukan angka, hasilnya -1.
int bacaAngka(string pesan) {
    string teks = bacaTeks(pesan);
    int panjang = teks.length();
    if (panjang == 0 || panjang > 7) return -1;
    int angka = 0;
    for (int i = 0; i < panjang; i++) {
        if (teks[i] < '0' || teks[i] > '9') return -1;
        angka = angka * 10 + (teks[i] - '0');
    }
    return angka;
}

// Mengubah 100000 menjadi Rp100.000
string rupiah(long long angka) {
    string teks = to_string(angka);
    for (int i = teks.length() - 3; i > 0; i -= 3) {
        teks.insert(i, ".");
    }
    return "Rp" + teks;
}

// Mengubah huruf besar menjadi huruf kecil, untuk pencarian.
string hurufKecil(string teks) {
    int panjang = teks.length();
    for (int i = 0; i < panjang; i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') teks[i] = teks[i] + 32;
    }
    return teks;
}

// Membersihkan layar sebelum membuka menu atau layar baru,
// supaya tampilan sebelumnya tidak menumpuk.
// Perintahnya beda tiap sistem operasi: Windows memakai "cls",
// Linux dan macOS memakai "clear". #ifdef memilih salah satunya
// otomatis saat program di-compile, jadi kode yang sama jalan di keduanya.
void bersihkanLayar() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void garis() {
    cout << "================================================================================\n";
}

// Judul setiap layar, misalnya DASHBOARD atau LAPORAN.
// Layar dibersihkan dulu di sini, jadi setiap menu yang dibuka
// selalu mulai dari layar kosong. Hasil atau struk tidak hilang
// sebelum dibaca karena clear hanya jalan saat layar baru dibuka,
// dan setelah aksi selesai program menunggu Enter dulu.
void judulLayar(string judul) {
    bersihkanLayar();
    garis();
    cout << "  " << judul << "\n";
    garis();
}

// Judul besar ASCII yang tampil di menu utama.
void tampilJudul() {
    cout << "██████╗ ███████╗███╗   ██╗████████╗ █████╗ ██╗\n";
    cout << "██╔══██╗██╔════╝████╗  ██║╚══██╔══╝██╔══██╗██║\n";
    cout << "██████╔╝█████╗  ██╔██╗ ██║   ██║   ███████║██║\n";
    cout << "██╔══██╗██╔══╝  ██║╚██╗██║   ██║   ██╔══██║██║\n";
    cout << "██║  ██║███████╗██║ ╚████║   ██║   ██║  ██║███████╗\n";
    cout << "╚═╝  ╚═╝╚══════╝╚═╝  ╚═══╝   ╚═╝   ╚═╝  ╚═╝╚══════╝\n";
    cout << "███╗   ███╗ ██████╗ ████████╗ ██████╗ ██████╗\n";
    cout << "████╗ ████║██╔═══██╗╚══██╔══╝██╔═══██╗██╔═══██╗\n";
    cout << "██╔████╔██║██║   ██║   ██║   ██║   ██║██████╔╝\n";
    cout << "██║╚██╔╝██║██║   ██║   ██║   ██║   ██║██╔══██║\n";
    cout << "██║ ╚═╝ ██║╚██████╔╝   ██║   ╚██████╔╝██║  ██║\n";
    cout << "╚═╝     ╚═╝ ╚═════╝    ╚═╝    ╚═════╝ ╚═╝  ╚═╝\n";
    cout << "============================================================\n";
    cout << "                 SISTEM PENYEWAAN MOTOR\n";
    cout << "             Final Project Alprog - Kelompok 5\n";
    cout << "============================================================\n";
}

// Banyak hari dalam satu bulan. Februari tahun kabisat ada 29 hari.
int jumlahHari(int bulan, int tahun) {
    if (bulan == 2 && tahun % 4 == 0) return 29;
    return hariDalamBulan[bulan - 1];
}

// ============================================================
// BAGIAN 2 - DASHBOARD
// Isi    : ringkasan armada, jadwal hari ini, jadwal kembali terdekat
// Fungsi : tanggalSingkat, kodeTanggal, hitungStatus, hitungPemasukan, tampilDashboard
// ============================================================

// Tanggal ditulis singkat, contoh: 25 Des 2026
string tanggalSingkat(int tgl, int bln, int thn) {
    return to_string(tgl) + " " + namaBulan[bln - 1].substr(0, 3) + " " + to_string(thn);
}

// Satu angka untuk membandingkan tanggal. Makin besar, makin akhir.
int kodeTanggal(int tgl, int bln, int thn) {
    return thn * 10000 + bln * 100 + tgl;
}

// Menghitung motor yang statusnya sama, misalnya semua yang "Tersedia".
int hitungStatus(string status) {
    int jumlah = 0;
    for (int i = 0; i < jumlahMotor; i++) {
        if (statusMotor[i] == status) jumlah++;
    }
    return jumlah;
}

// Total semua uang masuk dari sewa dan denda.
long long hitungPemasukan() {
    long long total = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        total = total + totalBayar[i] + denda[i];
    }
    return total;
}

// Ringkasan angka armada, jadwal hari ini, dan jadwal kembali terdekat.
void tampilDashboard() {
    judulLayar("DASHBOARD");
    cout << "  Hari ini: " << hariIni << " " << namaBulan[bulanIni - 1] << " " << tahunIni << "\n\n";

    cout << "  +------------------+------------------+------------------+------------------+\n";
    cout << "  | TOTAL MOTOR      | TERSEDIA         | DISEWA           | SERVIS           |\n";
    cout << "  | " << left << setw(17) << jumlahMotor
         << "| " << setw(17) << hitungStatus("Tersedia")
         << "| " << setw(17) << hitungStatus("Disewa")
         << "| " << setw(17) << hitungStatus("Servis") << "|\n";
    cout << "  +------------------+------------------+------------------+------------------+\n";
    cout << "  Total pemasukan: " << rupiah(hitungPemasukan()) << "\n";
    if (jumlahMotor == 0) cout << "  Belum ada data motor. Isi dulu lewat menu 5. Tambah Motor.\n";
    cout << "\n";

    cout << "  JADWAL HARI INI\n";
    int adaJadwal = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (tglSewa[i] == hariIni && blnSewa[i] == bulanIni && thnSewa[i] == tahunIni) {
            cout << "  * SEWA BARU  " << namaMotor[motorDisewa[i]] << " -> " << namaPenyewa[i]
                 << " | " << lamaSewa[i] << " hari | " << rupiah(totalBayar[i]) << "\n";
            adaJadwal++;
        }
        if (masihAktif[i] && tglKembali[i] == hariIni && blnKembali[i] == bulanIni && thnKembali[i] == tahunIni) {
            cout << "  < KEMBALI    " << namaMotor[motorDisewa[i]] << " dari " << namaPenyewa[i] << "\n";
            adaJadwal++;
        }
    }
    if (adaJadwal == 0) cout << "  (tidak ada jadwal hari ini)\n";

    cout << "\n  JADWAL KEMBALI TERDEKAT\n";
    // Urutkan transaksi aktif dari tanggal kembali paling dekat (bubble sort).
    int urutan[100];
    int tampil = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) { urutan[tampil] = i; tampil++; }
    }
    for (int i = 0; i < tampil - 1; i++) {
        for (int j = 0; j < tampil - 1 - i; j++) {
            int kiri = kodeTanggal(tglKembali[urutan[j]], blnKembali[urutan[j]], thnKembali[urutan[j]]);
            int kanan = kodeTanggal(tglKembali[urutan[j + 1]], blnKembali[urutan[j + 1]], thnKembali[urutan[j + 1]]);
            if (kiri > kanan) { int simpan = urutan[j]; urutan[j] = urutan[j + 1]; urutan[j + 1] = simpan; }
        }
    }
    for (int x = 0; x < tampil; x++) {
        int i = urutan[x];
        cout << "  " << tanggalSingkat(tglKembali[i], blnKembali[i], thnKembali[i])
             << "  < " << namaMotor[motorDisewa[i]] << " (" << namaPenyewa[i] << ")\n";
    }
    if (tampil == 0) cout << "  (tidak ada motor yang disewa)\n";

    cout << "\n  KETERSEDIAAN ARMADA\n";
    string daftarStatus[3] = {"Tersedia", "Disewa", "Servis"};
    for (int k = 0; k < 3; k++) {
        int jumlah = hitungStatus(daftarStatus[k]);
        int isi = 0;
        if (jumlahMotor > 0) isi = jumlah * 20 / jumlahMotor;
        cout << "  " << left << setw(10) << daftarStatus[k]
             << "[" << string(isi, '#') << string(20 - isi, '-') << "] "
             << jumlah << "/" << jumlahMotor << "\n";
    }
    garis();
}

// ============================================================
// BAGIAN 3 - TABEL ARMADA
// Isi    : tabel semua motor, cari nama, urutkan tarif termurah
// Fungsi : cariTransaksiAktif, gambarTabel, tampilTabel
// ============================================================

// Mencari transaksi aktif untuk satu motor. Hasil -1 kalau tidak ada.
int cariTransaksiAktif(int motor) {
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i] && motorDisewa[i] == motor) return i;
    }
    return -1;
}

// Tabel semua motor. Di bawahnya bisa cari nama dan urutkan tarif.
void gambarTabel(string cari, bool urutTermurah) {
    // Urutan tampil disimpan di array indeks, data asli tidak berubah.
    int urutan[50];
    for (int i = 0; i < jumlahMotor; i++) urutan[i] = i;
    if (urutTermurah) {
        // Bubble sort tarif dari yang termurah.
        for (int i = 0; i < jumlahMotor - 1; i++) {
            for (int j = 0; j < jumlahMotor - 1 - i; j++) {
                if (tarifMotor[urutan[j]] > tarifMotor[urutan[j + 1]]) {
                    int simpan = urutan[j];
                    urutan[j] = urutan[j + 1];
                    urutan[j + 1] = simpan;
                }
            }
        }
    }

    judulLayar("TABEL ARMADA");
    cout << left << "  " << setw(4) << "ID" << setw(16) << "MOTOR" << setw(12) << "PLAT"
         << setw(13) << "TARIF/HARI" << setw(11) << "STATUS" << setw(12) << "PENYEWA" << "KEMBALI\n";
    garis();
    int tampil = 0;
    for (int x = 0; x < jumlahMotor; x++) {
        int i = urutan[x];
        // Linear search: lewati motor yang namanya tidak mengandung kata kunci.
        if (hurufKecil(namaMotor[i]).find(cari) == string::npos) continue;
        string penyewa = "-";
        string kembali = "-";
        int t = cariTransaksiAktif(i);
        if (t != -1) {
            penyewa = namaPenyewa[t];
            kembali = tanggalSingkat(tglKembali[t], blnKembali[t], thnKembali[t]);
        }
        cout << left << "  " << setw(4) << i + 1 << setw(16) << namaMotor[i] << setw(12) << platMotor[i]
             << setw(13) << rupiah(tarifMotor[i]) << setw(11) << statusMotor[i]
             << setw(12) << penyewa << kembali << "\n";
        tampil++;
    }
    if (jumlahMotor == 0) cout << "  Belum ada data motor. Isi dulu lewat menu 5. Tambah Motor.\n";
    else if (tampil == 0) cout << "  Motor tidak ditemukan.\n";
    garis();
    cout << "  Menampilkan " << tampil << " dari " << jumlahMotor << " motor\n";
}

void tampilTabel() {
    string cari = "";
    bool urutTermurah = false;
    int pilih = -1;
    while (pilih != 0) {
        gambarTabel(cari, urutTermurah);
        cout << "  [1] Cari nama motor  [2] Urutkan tarif termurah  [3] Tampilkan semua  [0] Kembali\n";
        pilih = bacaAngka("  Pilihan : ");
        if (pilih == 1) cari = hurufKecil(bacaTeks("  Nama motor yang dicari : "));
        else if (pilih == 2) urutTermurah = true;
        else if (pilih == 3) { cari = ""; urutTermurah = false; }
        else if (pilih != 0) {
            cout << "  Pilihan tidak valid.\n";
            bacaTeks("  Tekan Enter untuk lanjut...");
        }
    }
}

// ============================================================
// BAGIAN 4 - SEWA MOTOR
// Isi    : pilih motor tersedia, hitung diskon dan tanggal kembali, cetak struk
// Fungsi : hitungTanggalKembali, persenDiskon, sewaMotor
// ============================================================

// Menghitung tanggal kembali: tanggal sewa ditambah lama sewa.
// Hasilnya langsung disimpan ke array transaksi nomor t.
void hitungTanggalKembali(int t) {
    int tgl = tglSewa[t] + lamaSewa[t];
    int bln = blnSewa[t];
    int thn = thnSewa[t];
    while (tgl > jumlahHari(bln, thn)) {
        tgl = tgl - jumlahHari(bln, thn);
        bln++;
        if (bln > 12) {
            bln = 1;
            thn++;
        }
    }
    tglKembali[t] = tgl;
    blnKembali[t] = bln;
    thnKembali[t] = thn;
}

// Diskon sewa: 3 hari atau lebih 5%, 7 hari atau lebih 10%.
int persenDiskon(int lama) {
    if (lama >= 7) return 10;
    if (lama >= 3) return 5;
    return 0;
}

// Pilih motor tersedia, isi penyewa dan lama sewa, keluar struknya.
void sewaMotor() {
    judulLayar("SEWA MOTOR");
    if (jumlahTransaksi >= 100) {
        cout << "  GAGAL: data transaksi penuh.\n";
        return;
    }
    if (hitungStatus("Tersedia") == 0) {
        cout << "  Belum ada motor yang tersedia.\n";
        cout << "  Tambah motor dulu lewat menu 5. Tambah Motor.\n";
        return;
    }
    for (int i = 0; i < jumlahMotor; i++) {
        if (statusMotor[i] == "Tersedia") {
            cout << "  " << i + 1 << ". " << left << setw(16) << namaMotor[i]
                 << rupiah(tarifMotor[i]) << "/hari\n";
        }
    }
    int motor = bacaAngka("  Nomor motor : ") - 1;
    if (motor < 0 || motor >= jumlahMotor) {
        cout << "  GAGAL: motor tidak ditemukan.\n";
        return;
    }
    if (statusMotor[motor] == "Disewa") {
        cout << "  GAGAL: motor sedang disewa.\n";
        return;
    }
    if (statusMotor[motor] == "Servis") {
        cout << "  GAGAL: motor sedang diservis.\n";
        return;
    }
    string penyewa = bacaTeks("  Nama penyewa : ");
    if (penyewa.length() == 0 || penyewa.length() > 20) {
        cout << "  GAGAL: nama harus 1-20 karakter.\n";
        return;
    }
    // Sewa selalu mulai hari ini, tanggalnya dari input di awal program.
    int tgl = hariIni;
    int bln = bulanIni;
    int thn = tahunIni;
    int lama = bacaAngka("  Lama sewa (hari) : ");
    if (lama < 1 || lama > 365) {
        cout << "  GAGAL: lama sewa harus 1-365 hari.\n";
        return;
    }

    int subtotal = tarifMotor[motor] * lama;
    int potongan = subtotal * persenDiskon(lama) / 100;

    int t = jumlahTransaksi;
    namaPenyewa[t] = penyewa;
    motorDisewa[t] = motor;
    lamaSewa[t] = lama;
    tglSewa[t] = tgl;
    blnSewa[t] = bln;
    thnSewa[t] = thn;
    hitungTanggalKembali(t);
    totalBayar[t] = subtotal - potongan;
    denda[t] = 0;
    masihAktif[t] = true;
    statusMotor[motor] = "Disewa";
    jumlahTransaksi++;

    garis();
    cout << "  STRUK SEWA #" << t + 1 << "\n";
    cout << "  Motor    : " << namaMotor[motor] << " (" << platMotor[motor] << ")\n";
    cout << "  Penyewa  : " << penyewa << "\n";
    cout << "  Mulai    : " << tanggalSingkat(tgl, bln, thn) << "\n";
    cout << "  Kembali  : " << tanggalSingkat(tglKembali[t], blnKembali[t], thnKembali[t]) << "\n";
    cout << "  Subtotal : " << rupiah(subtotal) << "\n";
    cout << "  Diskon   : " << persenDiskon(lama) << "% (-" << rupiah(potongan) << ")\n";
    cout << "  TOTAL    : " << rupiah(totalBayar[t]) << "\n";
    garis();
}

// ============================================================
// BAGIAN 5 - KEMBALIKAN, TAMBAH MOTOR, LAPORAN
// Isi    : pengembalian dan denda, motor baru, ringkasan dan riwayat
// Fungsi : kembalikanMotor, tambahMotor, tampilLaporan
// ============================================================

// Pilih transaksi aktif, isi hari telat, denda dihitung otomatis.
void kembalikanMotor() {
    judulLayar("KEMBALIKAN MOTOR");
    int adaAktif = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) adaAktif++;
    }
    if (adaAktif == 0) {
        cout << "  Belum ada transaksi aktif yang bisa dikembalikan.\n";
        return;
    }
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) {
            cout << "  " << i + 1 << ". " << namaPenyewa[i] << " - "
                 << namaMotor[motorDisewa[i]] << " (" << lamaSewa[i] << " hari)\n";
        }
    }
    int t = bacaAngka("  Nomor transaksi : ") - 1;
    if (t < 0 || t >= jumlahTransaksi) {
        cout << "  GAGAL: transaksi tidak ditemukan.\n";
        return;
    }
    if (!masihAktif[t]) {
        cout << "  GAGAL: transaksi sudah selesai.\n";
        return;
    }
    int telat = bacaAngka("  Telat berapa hari (0 kalau tepat waktu) : ");
    if (telat < 0 || telat > 365) {
        cout << "  GAGAL: hari telat tidak valid.\n";
        return;
    }
    denda[t] = telat * 25000;
    masihAktif[t] = false;
    statusMotor[motorDisewa[t]] = "Tersedia";
    cout << "  BERHASIL: " << namaMotor[motorDisewa[t]] << " kembali. Denda " << rupiah(denda[t]) << "\n";
}

// Motor baru langsung berstatus Tersedia.
void tambahMotor() {
    judulLayar("TAMBAH MOTOR");
    if (jumlahMotor >= 50) {
        cout << "  GAGAL: data motor penuh.\n";
        return;
    }
    string nama = bacaTeks("  Nama motor : ");
    if (nama.length() == 0 || nama.length() > 20) {
        cout << "  GAGAL: nama harus 1-20 karakter.\n";
        return;
    }
    string plat = bacaTeks("  Plat nomor : ");
    if (plat.length() == 0 || plat.length() > 12) {
        cout << "  GAGAL: plat harus 1-12 karakter.\n";
        return;
    }
    for (int i = 0; i < jumlahMotor; i++) {
        if (hurufKecil(platMotor[i]) == hurufKecil(plat)) {
            cout << "  GAGAL: plat sudah terdaftar.\n";
            return;
        }
    }
    int tarif = bacaAngka("  Tarif per hari : ");
    if (tarif < 1 || tarif > 1000000) {
        cout << "  GAGAL: tarif harus 1-1000000.\n";
        return;
    }
    namaMotor[jumlahMotor] = nama;
    platMotor[jumlahMotor] = plat;
    tarifMotor[jumlahMotor] = tarif;
    statusMotor[jumlahMotor] = "Tersedia";
    jumlahMotor++;
    cout << "  BERHASIL: motor tersimpan dengan ID " << jumlahMotor << ".\n";
}

// Ringkasan angka dan riwayat semua transaksi.
void tampilLaporan() {
    int aktif = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) aktif++;
    }
    judulLayar("LAPORAN");
    cout << "  Motor tersedia    : " << hitungStatus("Tersedia") << "\n";
    cout << "  Motor disewa      : " << hitungStatus("Disewa") << "\n";
    cout << "  Motor servis      : " << hitungStatus("Servis") << "\n";
    cout << "  Jumlah transaksi  : " << jumlahTransaksi << "\n";
    cout << "  Transaksi aktif   : " << aktif << "\n";
    cout << "  Transaksi selesai : " << jumlahTransaksi - aktif << "\n";
    cout << "  Total pemasukan   : " << rupiah(hitungPemasukan()) << "\n";
    garis();
    cout << "  RIWAYAT TRANSAKSI\n";
    if (jumlahTransaksi == 0) cout << "  Belum ada transaksi.\n";
    for (int i = 0; i < jumlahTransaksi; i++) {
        cout << left << "  " << setw(4) << i + 1 << setw(12) << namaPenyewa[i]
             << setw(16) << namaMotor[motorDisewa[i]]
             << setw(10) << to_string(lamaSewa[i]) + " hari"
             << setw(14) << rupiah(totalBayar[i])
             << "denda " << setw(12) << rupiah(denda[i])
             << (masihAktif[i] ? "Aktif" : "Selesai") << "\n";
    }
    garis();
}

// ============================================================
// BAGIAN 1 - FONDASI (LANJUTAN)
// Isi    : menu utama, pintu masuk program
// Fungsi : main
// ============================================================

// Program berputar di menu sampai pengguna memilih 0.
int main() {
    // Minta tanggal hari ini sekali di awal, dipakai Dashboard
    // dan tanggal mulai sewa.
    bersihkanLayar();
    tampilJudul();
    cout << "Masukkan tanggal hari ini dulu.\n";
    while (true) {
        hariIni = bacaAngka("Tanggal (1-31) : ");
        bulanIni = bacaAngka("Bulan (1-12)   : ");
        tahunIni = bacaAngka("Tahun          : ");
        if (tahunIni >= 2026 && tahunIni <= 2100 && bulanIni >= 1 && bulanIni <= 12
                && hariIni >= 1 && hariIni <= jumlahHari(bulanIni, tahunIni)) {
            break;
        }
        cout << "Tanggal tidak valid, coba lagi.\n";
    }

    int pilihan = -1;
    while (pilihan != 0) {
        bersihkanLayar(); // menu utama juga selalu dibuka dari layar bersih
        tampilJudul();
        cout << "1. Dashboard\n";
        cout << "2. Tabel Armada\n";
        cout << "3. Sewa Motor\n";
        cout << "4. Kembalikan Motor\n";
        cout << "5. Tambah Motor\n";
        cout << "6. Laporan\n";
        cout << "0. Keluar\n";
        pilihan = bacaAngka("Pilih menu (0-6): ");

        switch (pilihan) {
            case 1: tampilDashboard(); break;
            case 2: tampilTabel(); break;
            case 3: sewaMotor(); break;
            case 4: kembalikanMotor(); break;
            case 5: tambahMotor(); break;
            case 6: tampilLaporan(); break;
            case 0: cout << "Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
        // Tabel sudah punya menu sendiri di dalamnya.
        if (pilihan != 0 && pilihan != 2) {
            bacaTeks("Tekan Enter untuk kembali ke menu...");
        }
    }
    return 0;
}
