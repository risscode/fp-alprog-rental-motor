// Sistem Penyewaan Motor - Final Project Alprog, Kelompok 5
// Program ini memakai fungsi, array, perulangan, dan percabangan.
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

// ---------- Fungsi bantu ----------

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

// ---------- Fungsi tanggal ----------

// Banyak hari dalam satu bulan. Februari tahun kabisat ada 29 hari.
int jumlahHari(int bulan, int tahun) {
    if (bulan == 2 && tahun % 4 == 0) return 29;
    return hariDalamBulan[bulan - 1];
}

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

// Tanggal ditulis singkat, contoh: 25 Des 2026
string tanggalSingkat(int tgl, int bln, int thn) {
    return to_string(tgl) + " " + namaBulan[bln - 1].substr(0, 3) + " " + to_string(thn);
}

// Satu angka untuk membandingkan tanggal. Makin besar, makin akhir.
int kodeTanggal(int tgl, int bln, int thn) {
    return thn * 10000 + bln * 100 + tgl;
}

// ---------- Fungsi hitung ----------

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

// Diskon sewa: 3 hari atau lebih 5%, 7 hari atau lebih 10%.
int persenDiskon(int lama) {
    if (lama >= 7) return 10;
    if (lama >= 3) return 5;
    return 0;
}

// Mencari transaksi aktif untuk satu motor. Hasil -1 kalau tidak ada.
int cariTransaksiAktif(int motor) {
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i] && motorDisewa[i] == motor) return i;
    }
    return -1;
}

// ---------- 1. Dashboard ----------
// Ringkasan angka armada, agenda hari ini, dan jadwal kembali terdekat.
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
    if (jumlahMotor == 0) cout << "  Belum ada data motor. Isi dulu lewat menu 8. Tambah Motor.\n";
    cout << "\n";

    cout << "  AGENDA HARI INI\n";
    int adaAgenda = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (tglSewa[i] == hariIni && blnSewa[i] == bulanIni && thnSewa[i] == tahunIni) {
            cout << "  * SEWA BARU  " << namaMotor[motorDisewa[i]] << " -> " << namaPenyewa[i]
                 << " | " << lamaSewa[i] << " hari | " << rupiah(totalBayar[i]) << "\n";
            adaAgenda++;
        }
        if (masihAktif[i] && tglKembali[i] == hariIni && blnKembali[i] == bulanIni && thnKembali[i] == tahunIni) {
            cout << "  < KEMBALI    " << namaMotor[motorDisewa[i]] << " dari " << namaPenyewa[i] << "\n";
            adaAgenda++;
        }
    }
    if (adaAgenda == 0) cout << "  (tidak ada jadwal hari ini)\n";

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

// ---------- 2. Kalender ----------
// Grid satu bulan. [22] hari ini, (25) jadwal kembali,
// * ada sewa baru, < ada pengembalian.

// Penanda untuk satu tanggal, misalnya "* Beat" atau "< NMAX".
string penandaTanggal(int tgl, int bln, int thn) {
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (tglSewa[i] == tgl && blnSewa[i] == bln && thnSewa[i] == thn) {
            return "* " + namaMotor[motorDisewa[i]];
        }
        if (masihAktif[i] && tglKembali[i] == tgl && blnKembali[i] == bln && thnKembali[i] == thn) {
            return "< " + namaMotor[motorDisewa[i]];
        }
    }
    return "";
}

void tampilKalender() {
    int bln = bulanIni;
    int thn = tahunIni;
    string pilih = "";

    while (pilih != "0") {
        judulLayar("KALENDER / " + namaBulan[bln - 1] + " " + to_string(thn));

        // 1 Januari 2026 adalah hari Kamis (0 Senin, 3 Kamis).
        // Dari situ dihitung hari pertama bulan yang ditampilkan:
        // tambah hari setahun penuh, lalu hari tiap bulan sebelumnya.
        int hariPertama = 3;
        for (int t = 2026; t < thn; t++) {
            hariPertama = hariPertama + 365;
            if (t % 4 == 0) hariPertama++; // tahun kabisat
        }
        for (int b = 1; b < bln; b++) hariPertama = hariPertama + jumlahHari(b, thn);
        hariPertama = hariPertama % 7;

        string namaHari[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};
        for (int h = 0; h < 7; h++) cout << "+------------";
        cout << "+\n";
        for (int h = 0; h < 7; h++) cout << "| " << left << setw(11) << namaHari[h];
        cout << "|\n";
        for (int h = 0; h < 7; h++) cout << "+------------";
        cout << "+\n";

        // Grid kalender 6 baris minggu, 7 kolom hari. Isi 0 artinya kosong.
        int kalender[6][7] = {};
        for (int tgl = 1; tgl <= jumlahHari(bln, thn); tgl++) {
            int posisi = hariPertama + tgl - 1;
            kalender[posisi / 7][posisi % 7] = tgl;
        }

        for (int minggu = 0; minggu < 6; minggu++) {
            if (minggu > 0 && kalender[minggu][0] == 0) break;
            // Baris pertama: angka tanggalnya
            for (int h = 0; h < 7; h++) {
                int tgl = kalender[minggu][h];
                string isi = "";
                if (tgl != 0) {
                    isi = to_string(tgl);
                    if (tgl == hariIni && bln == bulanIni && thn == tahunIni) isi = "[" + isi + "]";
                }
                cout << "| " << left << setw(11) << isi;
            }
            cout << "|\n";
            // Baris kedua: penanda acaranya
            for (int h = 0; h < 7; h++) {
                int tgl = kalender[minggu][h];
                string isi = "";
                if (tgl != 0) isi = penandaTanggal(tgl, bln, thn);
                cout << "| " << left << setw(11) << isi.substr(0, 11);
            }
            cout << "|\n";
            for (int h = 0; h < 7; h++) cout << "+------------";
            cout << "+\n";
        }
        cout << "  [ ] Hari ini   * Sewa baru   < Kembali\n";
        pilih = bacaTeks("  [n] bulan berikut  [0] kembali : ");
        if (pilih == "n") {
            bln++;
            if (bln > 12) { bln = 1; thn++; }
        }
    }
}

// ---------- 3. Agenda ----------
// Daftar transaksi yang masih aktif, urut dari tanggal kembali paling dekat.
void tampilAgenda() {
    judulLayar("AGENDA");

    // Kumpulkan nomor transaksi yang masih aktif.
    int urutan[100];
    int banyak = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) {
            urutan[banyak] = i;
            banyak++;
        }
    }
    // Bubble sort berdasarkan tanggal kembali.
    for (int i = 0; i < banyak - 1; i++) {
        for (int j = 0; j < banyak - 1 - i; j++) {
            int kiri = kodeTanggal(tglKembali[urutan[j]], blnKembali[urutan[j]], thnKembali[urutan[j]]);
            int kanan = kodeTanggal(tglKembali[urutan[j + 1]], blnKembali[urutan[j + 1]], thnKembali[urutan[j + 1]]);
            if (kiri > kanan) {
                int simpan = urutan[j];
                urutan[j] = urutan[j + 1];
                urutan[j + 1] = simpan;
            }
        }
    }

    if (banyak == 0) cout << "  Belum ada transaksi aktif. Sewa dulu lewat menu 6. Sewa Motor.\n";
    for (int x = 0; x < banyak; x++) {
        int i = urutan[x];
        cout << "  " << tanggalSingkat(tglKembali[i], blnKembali[i], thnKembali[i])
             << "  < KEMBALI  " << namaMotor[motorDisewa[i]]
             << " dari " << namaPenyewa[i]
             << " | sewa " << lamaSewa[i] << " hari | " << rupiah(totalBayar[i]) << "\n";
    }
    garis();
}

// ---------- 4. Board Armada ----------
// Tiga kolom: Tersedia, Disewa, Servis. Isinya nama motor per status.
void tampilBoard() {
    judulLayar("BOARD ARMADA");
    if (jumlahMotor == 0) {
        cout << "  Belum ada data motor. Isi dulu lewat menu 8. Tambah Motor.\n";
        garis();
        return;
    }
    string kolom[3] = {"Tersedia", "Disewa", "Servis"};

    cout << "  ";
    for (int k = 0; k < 3; k++) {
        string judul = kolom[k] + " (" + to_string(hitungStatus(kolom[k])) + ")";
        cout << left << setw(26) << judul;
    }
    cout << "\n  ";
    for (int k = 0; k < 3; k++) cout << "+----------------------  ";
    cout << "\n";

    // Baris terbanyak di antara tiga kolom.
    int barisTerbanyak = 0;
    for (int k = 0; k < 3; k++) {
        if (hitungStatus(kolom[k]) > barisTerbanyak) barisTerbanyak = hitungStatus(kolom[k]);
    }

    // Tiap baris berisi motor ke-baris dari tiap kolom.
    // Baris pertama nama motor, baris kedua keterangan kecilnya.
    for (int baris = 0; baris < barisTerbanyak; baris++) {
        for (int lapis = 0; lapis < 2; lapis++) {
            cout << "  ";
            for (int k = 0; k < 3; k++) {
                string isi = "";
                int ke = 0;
                for (int i = 0; i < jumlahMotor; i++) {
                    if (statusMotor[i] != kolom[k]) continue;
                    if (ke == baris) {
                        int t = cariTransaksiAktif(i);
                        if (lapis == 0) isi = namaMotor[i];
                        else if (statusMotor[i] == "Disewa" && t != -1) isi = namaPenyewa[t];
                        else if (statusMotor[i] == "Servis") isi = "sedang servis";
                        else isi = rupiah(tarifMotor[i]) + "/hari";
                    }
                    ke++;
                }
                if (isi == "") cout << string(26, ' ');
                else cout << "| " << left << setw(20) << isi << " |  ";
            }
            cout << "\n";
        }
        cout << "  ";
        for (int k = 0; k < 3; k++) {
            if (baris < hitungStatus(kolom[k])) cout << "+----------------------  ";
            else cout << string(26, ' ');
        }
        cout << "\n";
    }
    garis();
}

// ---------- 5. Tabel Armada ----------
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
    if (jumlahMotor == 0) cout << "  Belum ada data motor. Isi dulu lewat menu 8. Tambah Motor.\n";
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

// ---------- 6. Sewa Motor ----------
// Pilih motor tersedia, isi penyewa dan lama sewa, keluar struknya.
void sewaMotor() {
    judulLayar("SEWA MOTOR");
    if (jumlahTransaksi >= 100) {
        cout << "  GAGAL: data transaksi penuh.\n";
        return;
    }
    if (hitungStatus("Tersedia") == 0) {
        cout << "  Belum ada motor yang tersedia.\n";
        cout << "  Tambah motor dulu lewat menu 8. Tambah Motor.\n";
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

// ---------- 7. Kembalikan Motor ----------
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

// ---------- 8. Tambah Motor ----------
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

// ---------- 9. Laporan ----------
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

// ---------- Menu utama ----------
// Program berputar di menu sampai pengguna memilih 0.
int main() {
    // Minta tanggal hari ini sekali di awal, dipakai Dashboard,
    // Kalender, Agenda, dan tanggal mulai sewa.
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
        cout << "2. Kalender\n";
        cout << "3. Agenda\n";
        cout << "4. Board Armada\n";
        cout << "5. Tabel Armada\n";
        cout << "6. Sewa Motor\n";
        cout << "7. Kembalikan Motor\n";
        cout << "8. Tambah Motor\n";
        cout << "9. Laporan\n";
        cout << "0. Keluar\n";
        pilihan = bacaAngka("Pilih menu (0-9): ");

        switch (pilihan) {
            case 1: tampilDashboard(); break;
            case 2: tampilKalender(); break;
            case 3: tampilAgenda(); break;
            case 4: tampilBoard(); break;
            case 5: tampilTabel(); break;
            case 6: sewaMotor(); break;
            case 7: kembalikanMotor(); break;
            case 8: tambahMotor(); break;
            case 9: tampilLaporan(); break;
            case 0: cout << "Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
        // Kalender dan Tabel sudah punya menu sendiri di dalamnya.
        if (pilihan != 0 && pilihan != 2 && pilihan != 5) {
            bacaTeks("Tekan Enter untuk kembali ke menu...");
        }
    }
    return 0;
}
