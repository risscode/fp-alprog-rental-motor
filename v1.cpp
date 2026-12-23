// Sistem Penyewaan Motor - FP Alprog, Kelompok 5 IF01
#include <iostream>
#include <string>
using namespace std;

const int MAX_MOTOR = 50;
const int MAX_TRANSAKSI = 100;
const int LEBAR = 100;
const int MAKS_HARI = 365;
const int MAKS_TARIF = 1000000;
// shortcut: "hari ini" dikunci, ubah 3 angka ini (atau baca jam sistem) kalau tanggal demo lain.
const int HARI_INI = 22, BULAN_INI = 12, TAHUN_INI = 2026;

int idMotor[MAX_MOTOR];
string namaMotor[MAX_MOTOR], platMotor[MAX_MOTOR];
int tarifMotor[MAX_MOTOR], statusMotor[MAX_MOTOR]; // 1 tersedia, 0 disewa, 2 servis
int tglServis[MAX_MOTOR], blnServis[MAX_MOTOR], thnServis[MAX_MOTOR], lamaServis[MAX_MOTOR];
int jumlahMotor = 0;

int idTransaksi[MAX_TRANSAKSI];
string namaPenyewa[MAX_TRANSAKSI];
int idMotorSewa[MAX_TRANSAKSI], lamaSewa[MAX_TRANSAKSI], lamaAktual[MAX_TRANSAKSI];
int tglSewa[MAX_TRANSAKSI], blnSewa[MAX_TRANSAKSI], thnSewa[MAX_TRANSAKSI];
int totalBayar[MAX_TRANSAKSI], denda[MAX_TRANSAKSI], statusTransaksi[MAX_TRANSAKSI]; // 1 aktif, 0 selesai
int jumlahTransaksi = 0;

const string namaBulan[12] = {"Januari", "Februari", "Maret", "April", "Mei", "Juni",
    "Juli", "Agustus", "September", "Oktober", "November", "Desember"};
const string namaHari[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};

// ===== Helper kecil =====
// Cetak garis selebar layar.
void garis(char c) { cout << string(LEBAR, c) << "\n"; }

// Ratakan teks ke lebar tetap; kepanjangan dipotong.
string pad(string teks, int lebar) {
    if ((int)teks.size() > lebar) return teks.substr(0, lebar);
    return teks + string(lebar - teks.size(), ' ');
}

// 1250000 menjadi "1.250.000".
string formatRupiah(long long angka) {
    string s = to_string(angka);
    for (int i = (int)s.size() - 3; i > 0; i -= 3) s.insert(i, ".");
    return s;
}

// Baca satu baris, spasi tepi dibuang. Input habis (EOF) dianggap "0".
string bacaBaris(string pesan) {
    cout << pesan;
    string s;
    if (!getline(cin, s)) return "0";
    while (!s.empty() && (s.back() == ' ' || s.back() == '\r' || s.back() == '\t')) s.pop_back();
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.erase(0, 1);
    return s;
}

// Ubah teks jadi angka; -1 kalau bukan angka bulat positif.
int keAngka(string s) {
    if (s.empty() || s.size() > 9) return -1;
    int hasil = 0;
    for (char c : s) {
        if (c < '0' || c > '9') return -1;
        hasil = hasil * 10 + (c - '0');
    }
    return hasil;
}

int bacaAngka(string pesan) { return keAngka(bacaBaris(pesan)); }

// Huruf kecil semua, untuk pencarian.
string kecil(string s) {
    for (char &c : s)
        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
    return s;
}

// Judul layar.
void judul(string teks) {
    cout << "\n";
    garis('=');
    cout << "  " << pad(teks, 46) << "[Dashboard] [Kalender] [Agenda] [Board] [Tabel]\n";
    garis('=');
}

// ===== Helper tanggal =====
bool kabisat(int thn) { return (thn % 4 == 0 && thn % 100 != 0) || thn % 400 == 0; }

int hariDalamBulan(int bln, int thn) {
    const int hariPerBulan[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bln == 2 && kabisat(thn)) return 29;
    return hariPerBulan[bln - 1];
}

// Hari dalam minggu (0 = Senin). Patokan: 1 Januari 2026 = Kamis. Berlaku mulai 2026.
int hariKe(int tgl, int bln, int thn) {
    int lewat = tgl - 1;
    for (int t = 2026; t < thn; t++) lewat += kabisat(t) ? 366 : 365;
    for (int b = 1; b < bln; b++) lewat += hariDalamBulan(b, thn);
    return (3 + lewat) % 7;
}

int hariPertama(int bln, int thn) { return hariKe(1, bln, thn); }

// Geser tanggal n hari (boleh negatif).
void tambahHari(int &tgl, int &bln, int &thn, int n) {
    tgl += n;
    while (tgl > hariDalamBulan(bln, thn)) {
        tgl -= hariDalamBulan(bln, thn);
        bln++;
        if (bln > 12) { bln = 1; thn++; }
    }
    while (tgl < 1) {
        bln--;
        if (bln < 1) { bln = 12; thn--; }
        tgl += hariDalamBulan(bln, thn);
    }
}

// Angka pembanding tanggal.
int kunci(int tgl, int bln, int thn) { return thn * 10000 + bln * 100 + tgl; }

string tanggalPendek(int tgl, int bln, int thn) {
    return to_string(tgl) + " " + namaBulan[bln - 1].substr(0, 3) + " " + to_string(thn);
}

string tanggalPanjang(int tgl, int bln, int thn) {
    return namaHari[hariKe(tgl, bln, thn)] + ", " + to_string(tgl) + " " + namaBulan[bln - 1] + " " + to_string(thn);
}

// ===== Helper data =====
int cariIndexMotor(int id) {
    for (int i = 0; i < jumlahMotor; i++)
        if (idMotor[i] == id) return i;
    return -1;
}

int cariIndexTransaksi(int id) {
    for (int i = 0; i < jumlahTransaksi; i++)
        if (idTransaksi[i] == id) return i;
    return -1;
}

// Total sesudah diskon: >= 7 hari 10%, >= 3 hari 5%.
int hitungTotal(int tarif, int lama) {
    int kotor = tarif * lama;
    if (lama >= 7) return kotor - kotor / 10;
    if (lama >= 3) return kotor - kotor / 20;
    return kotor;
}

int hitungDenda(int hariTelat) { return hariTelat > 0 ? hariTelat * 25000 : 0; }

// Tanggal kembali rencana transaksi ke-i.
void tanggalKembali(int i, int &tgl, int &bln, int &thn) {
    tgl = tglSewa[i]; bln = blnSewa[i]; thn = thnSewa[i];
    tambahHari(tgl, bln, thn, lamaSewa[i]);
}

// Transaksi aktif milik motor, -1 kalau tidak ada.
int transaksiAktif(int id) {
    for (int i = 0; i < jumlahTransaksi; i++)
        if (statusTransaksi[i] == 1 && idMotorSewa[i] == id) return i;
    return -1;
}

string labelStatus(int status) {
    if (status == 1) return "[TERSEDIA]";
    if (status == 0) return "[DISEWA]";
    return "[SERVIS]";
}

void buatMotor(string nama, string plat, int tarif) {
    idMotor[jumlahMotor] = jumlahMotor + 1;
    namaMotor[jumlahMotor] = nama;
    platMotor[jumlahMotor] = plat;
    tarifMotor[jumlahMotor] = tarif;
    statusMotor[jumlahMotor] = 1;
    jumlahMotor++;
}

// Satu-satunya jalur membuat sewa: transaksi dan status motor berubah bersamaan.
void buatTransaksi(int m, string penyewa, int tgl, int bln, int thn, int lama) {
    int i = jumlahTransaksi;
    idTransaksi[i] = i + 1;
    namaPenyewa[i] = penyewa;
    idMotorSewa[i] = idMotor[m];
    tglSewa[i] = tgl; blnSewa[i] = bln; thnSewa[i] = thn;
    lamaSewa[i] = lama;
    totalBayar[i] = hitungTotal(tarifMotor[m], lama);
    denda[i] = 0;
    lamaAktual[i] = 0;
    statusTransaksi[i] = 1;
    statusMotor[m] = 0;
    jumlahTransaksi++;
}

// Data contoh sesuai desain PRD 3.1.
void isiDataAwal() {
    buatMotor("Honda Beat", "AB 1234 XY", 75000);
    buatMotor("Yamaha NMAX", "AB 5678 AB", 120000);
    buatMotor("Honda Vario", "AB 9012 CD", 90000);
    buatMotor("Yamaha Mio", "AB 3456 EF", 70000);
    buatMotor("Honda Scoopy", "AB 7890 GH", 85000);
    buatTransaksi(2, "Rina", 19, 12, 2026, 8);
    buatTransaksi(1, "Sari", 20, 12, 2026, 5);
    buatTransaksi(0, "Budi", 22, 12, 2026, 3);
    statusMotor[4] = 2;
    tglServis[4] = 21; blnServis[4] = 12; thnServis[4] = 2026; lamaServis[4] = 3;
}

// Kumpulkan teks acara pada satu tanggal, mengembalikan jumlah baris.
int acaraTanggal(int tgl, int bln, int thn, string baris[], int maks) {
    int n = 0;
    int k = kunci(tgl, bln, thn);
    for (int i = 0; i < jumlahTransaksi; i++) {
        int m = cariIndexMotor(idMotorSewa[i]);
        if (m == -1) continue;
        int t, b, th;
        tanggalKembali(i, t, b, th);
        if (kunci(tglSewa[i], blnSewa[i], thnSewa[i]) == k && n < maks)
            baris[n++] = "* SEWA BARU  " + namaMotor[m] + " -> " + namaPenyewa[i] + " | " +
                to_string(lamaSewa[i]) + " hari | Rp" + formatRupiah(totalBayar[i]) + " | #" + to_string(idTransaksi[i]);
        if (statusTransaksi[i] == 1 && kunci(t, b, th) == k && n < maks)
            baris[n++] = "< KEMBALI    " + namaMotor[m] + " (" + platMotor[m] + ") dari " + namaPenyewa[i] +
                " | #" + to_string(idTransaksi[i]);
    }
    for (int m = 0; m < jumlahMotor; m++) {
        if (statusMotor[m] != 2) continue;
        int t = tglServis[m], b = blnServis[m], th = thnServis[m];
        if (kunci(t, b, th) == k && n < maks)
            baris[n++] = "# SERVIS     " + namaMotor[m] + " (" + platMotor[m] + ") dimulai";
        tambahHari(t, b, th, lamaServis[m]);
        if (kunci(t, b, th) == k && n < maks)
            baris[n++] = "# SERVIS     " + namaMotor[m] + " estimasi selesai";
    }
    return n;
}

// ===== Views =====
string batang(int nilai, int total) {
    int isi = total > 0 ? nilai * 20 / total : 0;
    return "[" + string(isi, '#') + string(20 - isi, '-') + "] " + to_string(nilai) + "/" + to_string(total);
}

// Pemasukan = semua total bayar + denda transaksi selesai.
long long hitungPemasukan() {
    long long total = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        total += totalBayar[i];
        if (statusTransaksi[i] == 0) total += denda[i];
    }
    return total;
}

int hitungStatus(int status) {
    int n = 0;
    for (int i = 0; i < jumlahMotor; i++)
        if (statusMotor[i] == status) n++;
    return n;
}

void tampilDashboard() {
    int awalT = HARI_INI, awalB = BULAN_INI, awalTh = TAHUN_INI;
    tambahHari(awalT, awalB, awalTh, -hariKe(HARI_INI, BULAN_INI, TAHUN_INI));
    int akhirT = awalT, akhirB = awalB, akhirTh = awalTh;
    tambahHari(akhirT, akhirB, akhirTh, 6);
    int hariIni = kunci(HARI_INI, BULAN_INI, TAHUN_INI);
    int aktif = 0, kembaliHariIni = 0, kembaliMinggu = 0, telat = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (statusTransaksi[i] != 1) continue;
        aktif++;
        int t, b, th;
        tanggalKembali(i, t, b, th);
        int k = kunci(t, b, th);
        if (k == hariIni) kembaliHariIni++;
        if (k < hariIni) telat++;
        if (k >= kunci(awalT, awalB, awalTh) && k <= kunci(akhirT, akhirB, akhirTh)) kembaliMinggu++;
    }
    int tersedia = hitungStatus(1), disewa = hitungStatus(0), servis = hitungStatus(2);

    cout << "\n";
    garis('=');
    cout << "  " << pad("RENTAL MOTOR OS / Dashboard", 60) << tanggalPanjang(HARI_INI, BULAN_INI, TAHUN_INI) << "\n";
    garis('-');
    cout << "                        __\n"
         << "                   __  /  \\________________\n"
         << "              ____/  \\/                    \\___\n"
         << "             /  __ \\      RENTAL MOTOR       _ \\\n"
         << "            |  (__) |____/                  (__) |\n"
         << "             \\______/      ~ ~ ~ ~ ~ ~ ~    \\____/\n"
         << "  Sistem Manajemen Penyewaan Motor | Final Project Alprog | Kelompok 5 IF01\n";
    garis('-');
    cout << "  PROPERTI HARI INI\n"
         << "  Armada [" << jumlahMotor << "]   Tersedia [" << tersedia << "]   Disewa [" << disewa
         << "]   Servis [" << servis << "]   Transaksi aktif [" << aktif << "]   Kembali hari ini [" << kembaliHariIni << "]\n"
         << "  Pemasukan tercatat [Rp" << formatRupiah(hitungPemasukan()) << "]   Kembali minggu ini ["
         << kembaliMinggu << "]   Terlambat [" << telat << "]\n";
    garis('=');

    const string kiri[13] = {"NAVIGASI", "[1] Dashboard   <", "[2] Kalender", "[3] Agenda", "[4] Board Armada",
        "[5] Tabel Armada", "-------------------", "AKSI", "[6] Sewa Motor", "[7] Pengembalian",
        "[8] Tambah Motor", "[9] Laporan", "[0] Keluar"};
    string kanan[13];
    kanan[0] = "AGENDA HARI INI";
    kanan[1] = string(74, '-');
    string acara[250];
    int n = acaraTanggal(HARI_INI, BULAN_INI, TAHUN_INI, acara, 250);
    for (int i = 0; i < n && i < 2; i++) kanan[2 + i] = acara[i];
    if (n == 0) kanan[2] = "(tidak ada jadwal)";
    if (n > 2) kanan[3] = "+" + to_string(n - 1) + " lagi, lihat Agenda";
    kanan[5] = "JADWAL TERDEKAT";
    int baris = 6;
    // Cari 3 jadwal kembali terdekat dalam 60 hari ke depan.
    for (int g = 1; g <= 60 && baris < 9; g++) {
        int t = HARI_INI, b = BULAN_INI, th = TAHUN_INI;
        tambahHari(t, b, th, g);
        for (int i = 0; i < jumlahTransaksi && baris < 9; i++) {
            int rt, rb, rth;
            tanggalKembali(i, rt, rb, rth);
            int m = cariIndexMotor(idMotorSewa[i]);
            if (m != -1 && statusTransaksi[i] == 1 && kunci(rt, rb, rth) == kunci(t, b, th))
                kanan[baris++] = tanggalPendek(t, b, th) + "  < KEMBALI  " + namaMotor[m] + " (" + namaPenyewa[i] + ")";
        }
    }
    kanan[9] = "KETERSEDIAAN ARMADA";
    kanan[10] = "Tersedia " + batang(tersedia, jumlahMotor);
    kanan[11] = "Disewa   " + batang(disewa, jumlahMotor);
    kanan[12] = "Servis   " + batang(servis, jumlahMotor);
    for (int i = 0; i < 13; i++) cout << "  " << pad(kiri[i], 20) << "|  " << pad(kanan[i], 75) << "\n";
    garis('=');
}

// Isi maksimal 2 chip untuk satu sel; mengembalikan jumlah event sebenarnya.
int chipTanggal(int tgl, int bln, int thn, int filter, string chip[2]) {
    int n = 0;
    int k = kunci(tgl, bln, thn);
    for (int i = 0; i < jumlahTransaksi; i++) {
        int m = cariIndexMotor(idMotorSewa[i]);
        if (m == -1) continue;
        string pendek = namaMotor[m].substr(namaMotor[m].rfind(' ') + 1);
        int t, b, th;
        tanggalKembali(i, t, b, th);
        if ((filter == 0 || filter == 1) && kunci(tglSewa[i], blnSewa[i], thnSewa[i]) == k) {
            if (n < 2) chip[n] = "* " + pendek + ">" + namaPenyewa[i];
            n++;
        }
        if ((filter == 0 || filter == 2) && statusTransaksi[i] == 1 && kunci(t, b, th) == k) {
            if (n < 2) chip[n] = "< " + pendek;
            n++;
        }
    }
    for (int m = 0; m < jumlahMotor; m++) {
        if ((filter == 0 || filter == 3) && statusMotor[m] == 2 && kunci(tglServis[m], blnServis[m], thnServis[m]) == k) {
            if (n < 2) chip[n] = "# " + namaMotor[m].substr(namaMotor[m].rfind(' ') + 1);
            n++;
        }
    }
    return n;
}

void gambarKalender(int bln, int thn, int filter) {
    const string namaFilter[4] = {"Semua event", "Sewa", "Kembali", "Servis"};
    judul("KALENDER / " + namaBulan[bln - 1] + " " + to_string(thn));
    cout << "  Filter: ";
    for (int i = 0; i < 4; i++) cout << (i == filter ? "[" + namaFilter[i] + "] " : namaFilter[i] + " ");
    cout << "\n";
    string batas = "+";
    for (int h = 0; h < 7; h++) batas += string(13, '-') + "+";
    cout << batas << "\n|";
    const string kepala[7] = {"SENIN", "SELASA", "RABU", "KAMIS", "JUMAT", "SABTU", "MINGGU"};
    for (int h = 0; h < 7; h++) cout << pad(" " + kepala[h], 13) << "|";
    cout << "\n" << batas << "\n";

    int kalender[6][7] = {};
    int awal = hariPertama(bln, thn);
    for (int t = 1; t <= hariDalamBulan(bln, thn); t++) kalender[(awal + t - 1) / 7][(awal + t - 1) % 7] = t;

    for (int w = 0; w < 6; w++) {
        if (w > 0 && kalender[w][0] == 0) break;
        string sel[3][7];
        for (int h = 0; h < 7; h++) {
            int t = kalender[w][h];
            if (t == 0) continue;
            bool adaKembali = false;
            for (int i = 0; i < jumlahTransaksi; i++) {
                int rt, rb, rth;
                tanggalKembali(i, rt, rb, rth);
                if (statusTransaksi[i] == 1 && kunci(rt, rb, rth) == kunci(t, bln, thn)) adaKembali = true;
            }
            if (kunci(t, bln, thn) == kunci(HARI_INI, BULAN_INI, TAHUN_INI)) sel[0][h] = "[" + to_string(t) + "]";
            else if (adaKembali) sel[0][h] = "(" + to_string(t) + ")";
            else sel[0][h] = to_string(t);
            string chip[2];
            int n = chipTanggal(t, bln, thn, filter, chip);
            sel[1][h] = chip[0];
            sel[2][h] = chip[1];
            if (n > 2) sel[2][h] = "+" + to_string(n - 1) + " lagi";
        }
        for (int r = 0; r < 3; r++) {
            cout << "|";
            for (int h = 0; h < 7; h++) cout << " " << pad(sel[r][h], 12) << "|";
            cout << "\n";
        }
        cout << batas << "\n";
    }
    cout << "  [ ] Hari ini   ( ) Ada jadwal kembali   * Sewa   < Kembali   # Servis\n";
}

void tampilKalender() {
    int bln = BULAN_INI, thn = TAHUN_INI, filter = 0;
    string p;
    do {
        gambarKalender(bln, thn, filter);
        p = bacaBaris("  [n] bulan berikut  [p] bulan sebelum  [f] ganti filter  [0] kembali : ");
        if (p == "n" && kunci(1, bln, thn) < kunci(1, 12, 2100)) {
            bln++;
            if (bln > 12) { bln = 1; thn++; }
        } else if (p == "p" && kunci(1, bln, thn) > kunci(1, 1, 2026)) {
            bln--;
            if (bln < 1) { bln = 12; thn--; }
        } else if (p == "f") {
            filter = (filter + 1) % 4;
        }
    } while (p != "0");
}

void tampilDetailTransaksi(int id) {
    int i = cariIndexTransaksi(id);
    if (i == -1) { cout << "  Transaksi tidak ditemukan.\n"; return; }
    int m = cariIndexMotor(idMotorSewa[i]);
    if (m == -1) { cout << "  Motor tidak ditemukan.\n"; return; }
    int t, b, th;
    tanggalKembali(i, t, b, th);
    int subtotal = tarifMotor[m] * lamaSewa[i];
    int persen = lamaSewa[i] >= 7 ? 10 : (lamaSewa[i] >= 3 ? 5 : 0);
    judul("TRANSAKSI #" + to_string(id) + " / " + namaMotor[m] + " -> " + namaPenyewa[i]);
    cout << "  PROPERTI\n"
         << "  Motor          : " << namaMotor[m] << " (" << platMotor[m] << ")\n"
         << "  Penyewa        : " << namaPenyewa[i] << "\n"
         << "  Status         : " << (statusTransaksi[i] == 1 ? "[AKTIF]" : "[SELESAI]") << "\n"
         << "  Tanggal sewa   : " << tanggalPanjang(tglSewa[i], blnSewa[i], thnSewa[i]) << "\n"
         << "  Tanggal kembali: " << tanggalPanjang(t, b, th) << " (rencana)\n"
         << "  Lama sewa      : " << lamaSewa[i] << " hari\n"
         << "  Tarif          : Rp" << formatRupiah(tarifMotor[m]) << "/hari\n"
         << "  Subtotal       : Rp" << formatRupiah(subtotal) << "\n"
         << "  Diskon " << pad(to_string(persen) + "%", 8) << ": -Rp" << formatRupiah(subtotal - totalBayar[i]) << "\n"
         << "  TOTAL BAYAR    : Rp" << formatRupiah(totalBayar[i]) << "\n"
         << "  Denda          : Rp" << formatRupiah(denda[i]) << (statusTransaksi[i] == 1 ? " (belum kembali)" : "") << "\n";
    garis('-');
    cout << "  TIMELINE\n  " << tanggalPendek(tglSewa[i], blnSewa[i], thnSewa[i])
         << "  * Transaksi dibuat, motor [TERSEDIA] -> [DISEWA]\n";
    if (statusTransaksi[i] == 1) {
        cout << "  " << tanggalPendek(t, b, th) << "  < Jadwal pengembalian\n";
    } else {
        t = tglSewa[i]; b = blnSewa[i]; th = thnSewa[i];
        tambahHari(t, b, th, lamaAktual[i]);
        cout << "  " << tanggalPendek(t, b, th) << "  < Motor kembali, [DISEWA] -> [TERSEDIA]\n";
    }
    garis('=');
}

void tampilAgenda() {
    string p;
    do {
        int t = HARI_INI, b = BULAN_INI, th = TAHUN_INI;
        tambahHari(t, b, th, -hariKe(HARI_INI, BULAN_INI, TAHUN_INI));
        judul("AGENDA MINGGU INI");
        for (int h = 0; h < 7; h++) {
            cout << "  " << tanggalPanjang(t, b, th);
            if (kunci(t, b, th) == kunci(HARI_INI, BULAN_INI, TAHUN_INI)) cout << "  [HARI INI]";
            cout << "\n";
            string acara[250];
            int n = acaraTanggal(t, b, th, acara, 250);
            if (n == 0) cout << "  |  (tidak ada jadwal)\n";
            for (int i = 0; i < n; i++) cout << "  |  " << acara[i] << "\n";
            cout << "  |\n";
            tambahHari(t, b, th, 1);
        }
        garis('=');
        p = bacaBaris("  Ketik nomor transaksi untuk detail, atau [0] kembali : ");
        if (p != "0") {
            tampilDetailTransaksi(keAngka(p));
            bacaBaris("  Tekan Enter untuk lanjut...");
        }
    } while (p != "0");
}

void tampilBoard() {
    string kolom[3][MAX_MOTOR * 8];
    int tinggi[3] = {0, 0, 0};
    const int statusKolom[3] = {1, 0, 2};
    string tepi = "+" + string(26, '-') + "+";
    for (int c = 0; c < 3; c++) {
        for (int m = 0; m < jumlahMotor; m++) {
            if (statusMotor[m] != statusKolom[c]) continue;
            string isi[6] = {namaMotor[m], platMotor[m], "Rp" + formatRupiah(tarifMotor[m]) + "/hari", "", "", ""};
            int i = transaksiAktif(idMotor[m]);
            if (statusMotor[m] == 1) {
                isi[3] = "[ TERSEDIA ]";
                isi[4] = "Siap disewa sekarang";
            } else if (statusMotor[m] == 0 && i != -1) {
                int t, b, th;
                tanggalKembali(i, t, b, th);
                isi[3] = "Penyewa : " + namaPenyewa[i];
                isi[4] = "Kembali : " + tanggalPendek(t, b, th);
                isi[5] = "Total   : Rp" + formatRupiah(totalBayar[i]);
            } else if (statusMotor[m] == 2) {
                int t = tglServis[m], b = blnServis[m], th = thnServis[m];
                isi[3] = "Sejak   : " + tanggalPendek(t, b, th);
                tambahHari(t, b, th, lamaServis[m]);
                isi[4] = "Estimasi: " + tanggalPendek(t, b, th);
            }
            kolom[c][tinggi[c]++] = tepi;
            for (int r = 0; r < 6; r++)
                if (isi[r] != "") kolom[c][tinggi[c]++] = "| " + pad(isi[r], 24) + " |";
            kolom[c][tinggi[c]++] = tepi;
        }
    }
    judul("BOARD ARMADA / Status kendaraan");
    cout << "  " << pad("TERSEDIA (" + to_string(hitungStatus(1)) + ")", 30) << pad("DISEWA (" + to_string(hitungStatus(0)) + ")", 30)
         << "SERVIS (" << hitungStatus(2) << ")\n";
    for (int r = 0; r < tinggi[0] || r < tinggi[1] || r < tinggi[2]; r++) {
        cout << "  ";
        for (int c = 0; c < 3; c++) cout << pad(kolom[c][r], 30);
        cout << "\n";
    }
    garis('=');
    bacaBaris("  Tekan Enter untuk kembali...");
}

// filter: -1 semua, atau status. urutan: 0 ID, 1 termurah, 2 termahal.
void gambarTabel(int filter, int urutan, string cari) {
    int indeks[MAX_MOTOR];
    for (int i = 0; i < jumlahMotor; i++) indeks[i] = i;
    for (int i = 0; i < jumlahMotor - 1 && urutan != 0; i++) {
        for (int j = 0; j < jumlahMotor - 1 - i; j++) {
            int a = tarifMotor[indeks[j]], b = tarifMotor[indeks[j + 1]];
            if ((urutan == 1 && a > b) || (urutan == 2 && a < b)) {
                int simpan = indeks[j];
                indeks[j] = indeks[j + 1];
                indeks[j + 1] = simpan;
            }
        }
    }
    judul("TABEL ARMADA / Database kendaraan");
    cout << "  ID | MOTOR          | PLAT       | TARIF/HARI  | STATUS     | PENYEWA | KEMBALI     | TOTAL\n";
    garis('-');
    int tampil = 0;
    for (int x = 0; x < jumlahMotor; x++) {
        int m = indeks[x];
        if (filter != -1 && statusMotor[m] != filter) continue;
        if (kecil(namaMotor[m]).find(cari) == string::npos && kecil(platMotor[m]).find(cari) == string::npos) continue;
        string penyewa = "-", kembali = "-", total = "-";
        int i = transaksiAktif(idMotor[m]);
        int t, b, th;
        if (i != -1) {
            tanggalKembali(i, t, b, th);
            penyewa = namaPenyewa[i];
            kembali = tanggalPendek(t, b, th);
            total = "Rp" + formatRupiah(totalBayar[i]);
        } else if (statusMotor[m] == 2) {
            t = tglServis[m]; b = blnServis[m]; th = thnServis[m];
            tambahHari(t, b, th, lamaServis[m]);
            kembali = tanggalPendek(t, b, th);
        }
        cout << "  " << pad(to_string(idMotor[m]), 3) << "| " << pad(namaMotor[m], 14) << " | " << pad(platMotor[m], 10)
             << " | " << pad("Rp" + formatRupiah(tarifMotor[m]), 11) << " | " << pad(labelStatus(statusMotor[m]), 10)
             << " | " << pad(penyewa, 7) << " | " << pad(kembali, 11) << " | " << total << "\n";
        tampil++;
    }
    if (tampil == 0) cout << "  Motor tidak ditemukan.\n";
    garis('-');
    cout << "  Menampilkan " << tampil << " dari " << jumlahMotor << " motor\n"
         << "  Filter status : [1] Semua  [2] Tersedia  [3] Disewa  [4] Servis\n"
         << "  Urutkan       : [5] ID  [6] Tarif termurah  [7] Tarif termahal\n"
         << "  [8] Cari nama/plat   [9] Detail transaksi   [0] Kembali\n";
}

void tampilTabel() {
    int filter = -1, urutan = 0, p;
    string cari = "";
    do {
        gambarTabel(filter, urutan, cari);
        p = bacaAngka("  Pilihan : ");
        if (p == 1) { filter = -1; cari = ""; }
        else if (p == 2) filter = 1;
        else if (p == 3) filter = 0;
        else if (p == 4) filter = 2;
        else if (p >= 5 && p <= 7) urutan = p - 5;
        else if (p == 8) cari = kecil(bacaBaris("  Kata kunci : "));
        else if (p == 9) {
            tampilDetailTransaksi(bacaAngka("  Nomor transaksi : "));
            bacaBaris("  Tekan Enter untuk lanjut...");
        } else if (p != 0) cout << "  Pilihan tidak valid.\n";
    } while (p != 0);
}

// ===== Aksi =====
void sewaMotor() {
    judul("SEWA MOTOR / Buat transaksi baru");
    if (jumlahTransaksi >= MAX_TRANSAKSI) { cout << "  Transaksi penuh.\n"; return; }
    for (int i = 0; i < jumlahMotor; i++)
        if (statusMotor[i] == 1)
            cout << "  " << idMotor[i] << ". " << pad(namaMotor[i], 20) << "Rp" << formatRupiah(tarifMotor[i]) << "/hari\n";
    int m = cariIndexMotor(bacaAngka("  ID motor : "));
    if (m == -1) { cout << "  Motor tidak ditemukan.\n"; return; }
    if (statusMotor[m] == 0) { cout << "  Ditolak: motor sedang disewa.\n"; return; }
    if (statusMotor[m] == 2) { cout << "  Ditolak: motor sedang diservis.\n"; return; }
    string penyewa = bacaBaris("  Nama penyewa : ");
    if (penyewa == "") { cout << "  Nama penyewa tidak boleh kosong.\n"; return; }
    int tgl = bacaAngka("  Tanggal mulai (1-31) : ");
    int bln = bacaAngka("  Bulan (1-12) : ");
    int thn = bacaAngka("  Tahun (2026-2100) : ");
    if (thn < 2026 || thn > 2100 || bln < 1 || bln > 12 || tgl < 1 || tgl > hariDalamBulan(bln, thn)) {
        cout << "  Tanggal tidak valid.\n";
        return;
    }
    int lama = bacaAngka("  Lama sewa (hari, 1-365) : ");
    if (lama < 1 || lama > MAKS_HARI) { cout << "  Lama sewa tidak valid.\n"; return; }
    buatTransaksi(m, penyewa, tgl, bln, thn, lama);
    int i = jumlahTransaksi - 1, t, b, th;
    tanggalKembali(i, t, b, th);
    garis('-');
    cout << "  STRUK SEWA #" << idTransaksi[i] << "\n"
         << "  Motor   : " << namaMotor[m] << " (" << platMotor[m] << ")\n"
         << "  Penyewa : " << penyewa << "\n"
         << "  Mulai   : " << tanggalPanjang(tgl, bln, thn) << "\n"
         << "  Kembali : " << tanggalPanjang(t, b, th) << "\n"
         << "  Lama    : " << lama << " hari\n"
         << "  TOTAL   : Rp" << formatRupiah(totalBayar[i]) << "\n";
    garis('-');
}

void kembalikanMotor() {
    judul("PENGEMBALIAN / Selesaikan transaksi");
    for (int i = 0; i < jumlahTransaksi; i++)
        if (statusTransaksi[i] == 1)
            cout << "  #" << idTransaksi[i] << " " << namaPenyewa[i] << " (motor ID " << idMotorSewa[i]
                 << ", " << lamaSewa[i] << " hari)\n";
    int i = cariIndexTransaksi(bacaAngka("  ID transaksi : "));
    if (i == -1) { cout << "  Transaksi tidak ditemukan.\n"; return; }
    if (statusTransaksi[i] == 0) { cout << "  Ditolak: transaksi sudah selesai.\n"; return; }
    int m = cariIndexMotor(idMotorSewa[i]);
    if (m == -1) { cout << "  Motor tidak ditemukan.\n"; return; }
    int lama = bacaAngka("  Lama aktual pemakaian (hari) : ");
    if (lama < 1 || lama > 3650) { cout << "  Lama aktual tidak valid.\n"; return; }
    lamaAktual[i] = lama;
    denda[i] = hitungDenda(lama - lamaSewa[i]);
    statusTransaksi[i] = 0;
    statusMotor[m] = 1;
    garis('-');
    cout << "  STRUK KEMBALI #" << idTransaksi[i] << " : " << namaMotor[m] << " dari " << namaPenyewa[i] << "\n"
         << "  Telat : " << (lama > lamaSewa[i] ? lama - lamaSewa[i] : 0) << " hari\n"
         << "  Denda : Rp" << formatRupiah(denda[i]) << "\n";
    garis('-');
}

void tambahMotor() {
    judul("TAMBAH MOTOR");
    if (jumlahMotor >= MAX_MOTOR) { cout << "  Data motor penuh.\n"; return; }
    string nama = bacaBaris("  Nama motor : ");
    if (nama == "") { cout << "  Nama tidak boleh kosong.\n"; return; }
    string plat = bacaBaris("  Plat nomor : ");
    if (plat == "") { cout << "  Plat tidak boleh kosong.\n"; return; }
    for (int i = 0; i < jumlahMotor; i++)
        if (kecil(platMotor[i]) == kecil(plat)) { cout << "  Ditolak: plat sudah terdaftar.\n"; return; }
    int tarif = bacaAngka("  Tarif per hari (1-1000000) : ");
    if (tarif <= 0 || tarif > MAKS_TARIF) { cout << "  Tarif tidak valid.\n"; return; }
    buatMotor(nama, plat, tarif);
    cout << "  Motor tersimpan dengan ID " << idMotor[jumlahMotor - 1] << ".\n";
}

void tampilLaporan() {
    int aktif = 0;
    for (int i = 0; i < jumlahTransaksi; i++)
        if (statusTransaksi[i] == 1) aktif++;
    judul("LAPORAN");
    cout << "  Motor tersedia    : " << hitungStatus(1) << "\n"
         << "  Motor disewa      : " << hitungStatus(0) << "\n"
         << "  Motor servis      : " << hitungStatus(2) << "\n"
         << "  Transaksi aktif   : " << aktif << "\n"
         << "  Transaksi selesai : " << jumlahTransaksi - aktif << "\n"
         << "  Total pemasukan   : Rp" << formatRupiah(hitungPemasukan()) << "\n";
    garis('-');
    cout << "  RIWAYAT TRANSAKSI\n";
    if (jumlahTransaksi == 0) cout << "  Belum ada transaksi.\n";
    for (int i = 0; i < jumlahTransaksi; i++)
        cout << "  #" << pad(to_string(idTransaksi[i]), 4) << pad(namaPenyewa[i], 16) << "motor " << pad(to_string(idMotorSewa[i]), 4)
             << pad(to_string(lamaSewa[i]) + " hari", 10) << "Rp" << pad(formatRupiah(totalBayar[i]), 13)
             << "denda Rp" << pad(formatRupiah(denda[i]), 11) << (statusTransaksi[i] == 1 ? "Aktif" : "Selesai") << "\n";
    garis('=');
}

int main() {
    isiDataAwal();
    int pilihan;
    do {
        tampilDashboard();
        pilihan = bacaAngka("  Pilih menu [0-9] : ");
        switch (pilihan) {
            case 1: break; // Dashboard digambar ulang oleh loop
            case 2: tampilKalender(); break;
            case 3: tampilAgenda(); break;
            case 4: tampilBoard(); break;
            case 5: tampilTabel(); break;
            case 6: sewaMotor(); break;
            case 7: kembalikanMotor(); break;
            case 8: tambahMotor(); break;
            case 9: tampilLaporan(); break;
            case 0: cout << "  Terima kasih, sampai jumpa!\n"; break;
            default: cout << "  Pilihan tidak valid.\n";
        }
        // Tahan layar hasil aksi supaya sempat dibaca.
        if (pilihan >= 6 && pilihan <= 9) bacaBaris("  Tekan Enter untuk lanjut...");
    } while (pilihan != 0);
    return 0;
}