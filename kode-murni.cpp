#include <iostream>
using namespace std;

int hariIni;
int bulanIni;
int tahunIni;

string namaBulan[12] = {"Januari", "Februari", "Maret", "April", "Mei", "Juni",
    "Juli", "Agustus", "September", "Oktober", "November", "Desember"};
int hariDalamBulan[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
string bulanPendek[12] = {"Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
    "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};

string namaMotor[50] = {"Honda Beat", "Yamaha NMAX", "Honda Vario"};
string platMotor[50] = {"AB 1234 XY", "AB 5678 AB", "AB 9012 CD"};
int tarifMotor[50] = {75000, 120000, 90000};
string statusMotor[50] = {"Tersedia", "Tersedia", "Tersedia"};
int jumlahMotor = 3;

string namaPenyewa[100];
int motorDisewa[100];

string namaMotorDisewa[100];
int lamaSewa[100];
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

int panjangTeks(string teks) {
    int jumlah = 0;
    while (teks[jumlah] != '\0') {
        jumlah++;
    }
    return jumlah;
}

bool panjangPas(string teks, int maks) {
    return panjangTeks(teks) >= 1 && panjangTeks(teks) <= maks;
}

void cetakRata(string teks, int lebar) {
    cout << teks;
    for (int i = panjangTeks(teks); i < lebar; i++) {
        cout << " ";
    }
}

string bacaTeks(string pesan) {
    string teks = "";
    char huruf;
    cout << pesan;
    while (scanf("%c", &huruf) == 1) {
        if (huruf == '\n') {
            return teks;
        }
        teks = teks + huruf;
    }
    if (teks == "") {
        return "0";
    }
    return teks;
}

int bacaAngka(string pesan) {
    string teks = bacaTeks(pesan);
    int panjang = panjangTeks(teks);
    if (panjang == 0 || panjang > 7) {
        return -1;
    }
    int angka = 0;
    for (int i = 0; i < panjang; i++) {
        if (teks[i] < '0' || teks[i] > '9') {
            return -1;
        }
        angka = angka * 10 + (teks[i] - '0');
    }
    return angka;
}

string angkaJadiTeks(long long angka) {
    if (angka == 0) {
        return "0";
    }
    string teks = "";
    while (angka > 0) {
        char digit = '0' + angka % 10;
        teks = digit + teks;
        angka = angka / 10;
    }
    return teks;
}

string rupiah(long long angka) {
    string teks = angkaJadiTeks(angka);
    string hasil = "";
    int panjang = panjangTeks(teks);
    for (int i = 0; i < panjang; i++) {
        hasil = hasil + teks[i];
        int sisa = panjang - i - 1;
        if (sisa > 0 && sisa % 3 == 0) {
            hasil = hasil + '.';
        }
    }
    return "Rp" + hasil;
}

string hurufKecil(string teks) {
    int panjang = panjangTeks(teks);
    for (int i = 0; i < panjang; i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            teks[i] = teks[i] + 32;
        }
    }
    return teks;
}

void bersihkanLayar() {
    for (int i = 0; i < 50; i++) {
        cout << "\n";
    }
}

void garis() {
    cout << "================================================================================\n";
}

void judulLayar(string judul) {
    bersihkanLayar();
    garis();
    cout << "  " << judul << "\n";
    garis();
}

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

int jumlahHari(int bulan, int tahun) {
    if (bulan == 2 && tahun % 4 == 0) {
        return 29;
    }
    return hariDalamBulan[bulan - 1];
}

string tanggalSingkat(int tgl, int bln, int thn) {
    return angkaJadiTeks(tgl) + " " + bulanPendek[bln - 1] + " " + angkaJadiTeks(thn);
}

int kodeTanggal(int tgl, int bln, int thn) {
    return thn * 10000 + bln * 100 + tgl;
}

int hitungStatus(string status) {
    int jumlah = 0;
    for (int i = 0; i < jumlahMotor; i++) {
        if (statusMotor[i] == status) {
            jumlah++;
        }
    }
    return jumlah;
}

long long hitungPemasukan() {
    long long total = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        total = total + totalBayar[i] + denda[i];
    }
    return total;
}

void tampilDashboard() {
    judulLayar("DASHBOARD");
    cout << "  Hari ini: " << hariIni << " " << namaBulan[bulanIni - 1] << " " << tahunIni << "\n\n";

    cout << "  +------------------+------------------+------------------+\n";
    cout << "  | TOTAL MOTOR      | TERSEDIA         | DISEWA           |\n";
    cout << "  | ";
    cetakRata(angkaJadiTeks(jumlahMotor), 17);
    cout << "| ";
    cetakRata(angkaJadiTeks(hitungStatus("Tersedia")), 17);
    cout << "| ";
    cetakRata(angkaJadiTeks(hitungStatus("Disewa")), 17);
    cout << "|\n";
    cout << "  +------------------+------------------+------------------+\n";
    cout << "  Total pemasukan: " << rupiah(hitungPemasukan()) << "\n";
    if (jumlahMotor == 0) {
        cout << "  Belum ada data motor. Isi dulu lewat menu 5. Kelola Motor.\n";
    }
    cout << "\n";

    cout << "  JADWAL HARI INI\n";
    int adaJadwal = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (tglSewa[i] == hariIni && blnSewa[i] == bulanIni && thnSewa[i] == tahunIni) {
            cout << "  * SEWA BARU  " << namaMotorDisewa[i] << " -> " << namaPenyewa[i]
                 << " | " << lamaSewa[i] << " hari | " << rupiah(totalBayar[i]) << "\n";
            adaJadwal++;
        }
    }
    if (adaJadwal == 0) {
        cout << "  (tidak ada jadwal hari ini)\n";
    }

    cout << "\n  JADWAL KEMBALI TERDEKAT\n";

    int urutan[100];
    int tampil = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) {
            urutan[tampil] = i;
            tampil++;
        }
    }
    for (int i = 0; i < tampil - 1; i++) {
        for (int j = 0; j < tampil - 1 - i; j++) {
            int kiri = kodeTanggal(tglKembali[urutan[j]], blnKembali[urutan[j]], thnKembali[urutan[j]]);
            int kanan = kodeTanggal(tglKembali[urutan[j + 1]], blnKembali[urutan[j + 1]], thnKembali[urutan[j + 1]]);
            if (kiri > kanan) {
                int simpan = urutan[j];
                urutan[j] = urutan[j + 1];
                urutan[j + 1] = simpan;
            }
        }
    }
    for (int x = 0; x < tampil; x++) {
        int i = urutan[x];
        cout << "  " << tanggalSingkat(tglKembali[i], blnKembali[i], thnKembali[i])
             << "  < " << namaMotor[motorDisewa[i]] << " (" << namaPenyewa[i] << ")\n";
    }
    if (tampil == 0) {
        cout << "  (tidak ada motor yang disewa)\n";
    }

    cout << "\n  KETERSEDIAAN ARMADA\n";
    string daftarStatus[2] = {"Tersedia", "Disewa"};
    for (int k = 0; k < 2; k++) {
        int jumlah = hitungStatus(daftarStatus[k]);
        int isi = 0;
        if (jumlahMotor > 0) {
            isi = jumlah * 20 / jumlahMotor;
        }
        cout << "  ";
        cetakRata(daftarStatus[k], 10);
        cout << "[";
        for (int i = 0; i < isi; i++) {
            cout << "#";
        }
        for (int i = isi; i < 20; i++) {
            cout << "-";
        }
        cout << "] " << jumlah << "/" << jumlahMotor << "\n";
    }
    garis();
}

int cariTransaksiAktif(int motor) {
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i] && motorDisewa[i] == motor) {
            return i;
        }
    }
    return -1;
}

void tampilTabel() {
    judulLayar("TABEL ARMADA");
    cout << "  ";
    cetakRata("ID", 4);
    cetakRata("MOTOR", 16);
    cetakRata("PLAT", 12);
    cetakRata("TARIF/HARI", 13);
    cetakRata("STATUS", 11);
    cetakRata("PENYEWA", 12);
    cout << "KEMBALI\n";
    garis();
    for (int i = 0; i < jumlahMotor; i++) {
        string penyewa = "-";
        string kembali = "-";
        int t = cariTransaksiAktif(i);
        if (t != -1) {
            penyewa = namaPenyewa[t];
            kembali = tanggalSingkat(tglKembali[t], blnKembali[t], thnKembali[t]);
        }
        cout << "  ";
        cetakRata(angkaJadiTeks(i + 1), 4);
        cetakRata(namaMotor[i], 16);
        cetakRata(platMotor[i], 12);
        cetakRata(rupiah(tarifMotor[i]), 13);
        cetakRata(statusMotor[i], 11);
        cetakRata(penyewa, 12);
        cout << kembali << "\n";
    }
    if (jumlahMotor == 0) {
        cout << "  Belum ada data motor. Isi dulu lewat menu 5. Kelola Motor.\n";
    }
    garis();
    cout << "  Total " << jumlahMotor << " motor\n";
}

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

int persenDiskon(int lama) {
    if (lama >= 7) {
        return 10;
    }
    if (lama >= 3) {
        return 5;
    }
    return 0;
}

void buatPDF(string nama, string hasil) {
    string struk;
    string perintah;

    struk = "<style>@page{size:80mm 100mm;margin:5mm;}pre{font-size:12px;margin:0;}</style>";
    struk += "<pre>" + hasil + "</pre>";

#ifdef _WIN32

    perintah = "\"\"C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe\" "
               "--headless "
               "--user-data-dir=\"%TEMP%\\EdgePDF\" "
               "--no-pdf-header-footer "
               "--print-to-pdf=\"%CD%\\" + nama + "\" "
               "\"data:text/html," + struk + "\""
               " >nul 2>&1\"";
#else

    perintah = "timeout 20 chromium --headless --disable-gpu --no-sandbox "
               "--user-data-dir=/tmp/RentalPDF --no-pdf-header-footer "
               "--print-to-pdf=\"" + nama + "\" "
               "\"data:text/html," + struk + "\" >/dev/null 2>&1";
    perintah += " || timeout 20 google-chrome --headless --disable-gpu --no-sandbox "
                "--user-data-dir=/tmp/RentalPDF --no-pdf-header-footer "
                "--print-to-pdf=\"" + nama + "\" "
                "\"data:text/html," + struk + "\" >/dev/null 2>&1";
    perintah += " || timeout 20 brave --headless --disable-gpu --no-sandbox "
                "--user-data-dir=/tmp/RentalPDF --no-pdf-header-footer "
                "--print-to-pdf=\"" + nama + "\" "
                "\"data:text/html," + struk + "\" >/dev/null 2>&1";
#endif

    int status = system(perintah.c_str());

    if (status == 0) {
        cout << "  Struk PDF selesai dibuat: " << nama << "\n";
    } else {
        cout << "  Gagal membuat struk PDF.\n";
    }
}

void cetakStrukPDF(int t, int subtotal, int potongan) {
    string hasil;
    hasil = "========================<br>";
    hasil += "       RENTAL MOTOR<br>";
    hasil += "  SISTEM PENYEWAAN MOTOR<br>";
    hasil += "========================<br>";
    hasil += "Struk Sewa   : " + angkaJadiTeks(t + 1) + "<br>";
    hasil += "Penyewa      : " + namaPenyewa[t] + "<br>";
    hasil += "Motor        : " + namaMotorDisewa[t] + "<br>";
    hasil += "Plat         : " + platMotor[motorDisewa[t]] + "<br>";
    hasil += "Tanggal sewa : " + tanggalSingkat(tglSewa[t], blnSewa[t], thnSewa[t]) + "<br>";
    hasil += "Kembali      : " + tanggalSingkat(tglKembali[t], blnKembali[t], thnKembali[t]) + "<br>";
    hasil += "Lama sewa    : " + angkaJadiTeks(lamaSewa[t]) + " hari<br>";
    hasil += "Tarif        : " + rupiah(tarifMotor[motorDisewa[t]]) + "/hari<br>";
    hasil += "Subtotal     : " + rupiah(subtotal) + "<br>";
    hasil += "Diskon       : " + angkaJadiTeks(persenDiskon(lamaSewa[t])) + "% (-" + rupiah(potongan) + ")<br>";
    hasil += "TOTAL BAYAR  : " + rupiah(totalBayar[t]) + "<br>";
    hasil += "========================<br>";
    hasil += "       TERIMA KASIH<br>";

    buatPDF("struk-sewa-" + angkaJadiTeks(t + 1) + ".pdf", hasil);
}

void sewaMotor() {
    judulLayar("SEWA MOTOR");
    if (jumlahTransaksi >= 100) {
        cout << "  GAGAL: data transaksi penuh.\n";
        return;
    }

    if (hitungStatus("Tersedia") == 0) {
        cout << "  Belum ada motor yang tersedia.\n";
        cout << "  Tambah motor dulu lewat menu 5. Kelola Motor.\n";
        return;
    }
    for (int i = 0; i < jumlahMotor; i++) {
        if (statusMotor[i] == "Tersedia") {
            cout << "  " << i + 1 << ". ";
            cetakRata(namaMotor[i], 16);
            cout << rupiah(tarifMotor[i]) << "/hari\n";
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
    string penyewa = bacaTeks("  Nama penyewa : ");
    if (!panjangPas(penyewa, 20)) {
        cout << "  GAGAL: nama harus 1-20 karakter.\n";
        return;
    }
    int lama = bacaAngka("  Lama sewa (hari) : ");
    if (lama < 1 || lama > 365) {
        cout << "  GAGAL: lama sewa harus 1-365 hari.\n";
        return;
    }

    int subtotal = tarifMotor[motor] * lama;
    int persen = persenDiskon(lama);
    int potongan = subtotal * persen / 100;

    int t = jumlahTransaksi;
    namaPenyewa[t] = penyewa;
    motorDisewa[t] = motor;
    namaMotorDisewa[t] = namaMotor[motor];
    lamaSewa[t] = lama;

    tglSewa[t] = hariIni;
    blnSewa[t] = bulanIni;
    thnSewa[t] = tahunIni;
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
    cout << "  Mulai    : " << tanggalSingkat(hariIni, bulanIni, tahunIni) << "\n";
    cout << "  Kembali  : " << tanggalSingkat(tglKembali[t], blnKembali[t], thnKembali[t]) << "\n";
    cout << "  Subtotal : " << rupiah(subtotal) << "\n";
    cout << "  Diskon   : " << persen << "% (-" << rupiah(potongan) << ")\n";
    cout << "  TOTAL    : " << rupiah(totalBayar[t]) << "\n";
    garis();

    cetakStrukPDF(t, subtotal, potongan);
}

void kembalikanMotor() {
    judulLayar("KEMBALIKAN MOTOR");
    int adaAktif = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) {
            adaAktif++;
        }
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

void kelolaMotor() {
    judulLayar("KELOLA MOTOR");
    cout << "  1. Tambah Motor\n  2. Hapus Motor\n  0. Kembali\n";
    int pilihan = bacaAngka("  Pilih (0-2) : ");
    if (pilihan == 0) {
        cout << "  Kembali ke menu utama.\n";
        return;
    }
    if (pilihan == 1) {

        if (jumlahMotor >= 50) { cout << "  GAGAL: data motor penuh.\n"; return; }
        string nama = bacaTeks("  Nama motor (ketik 0 buat kembali) : ");
        if (nama == "0") { cout << "  Kembali ke menu utama.\n"; return; }
        if (!panjangPas(nama, 20)) { cout << "  GAGAL: nama harus 1-20 karakter.\n"; return; }
        string plat = bacaTeks("  Plat nomor : ");
        if (!panjangPas(plat, 12)) { cout << "  GAGAL: plat harus 1-12 karakter.\n"; return; }

        for (int i = 0; i < jumlahMotor; i++) {
            if (hurufKecil(platMotor[i]) == hurufKecil(plat)) { cout << "  GAGAL: plat sudah terdaftar.\n"; return; }
        }
        int tarif = bacaAngka("  Tarif per hari : ");
        if (tarif < 1 || tarif > 1000000) { cout << "  GAGAL: tarif harus 1-1000000.\n"; return; }
        namaMotor[jumlahMotor] = nama;
        platMotor[jumlahMotor] = plat;
        tarifMotor[jumlahMotor] = tarif;
        statusMotor[jumlahMotor] = "Tersedia";
        jumlahMotor++;
        cout << "  BERHASIL: motor tersimpan dengan ID " << jumlahMotor << ".\n";
    } else if (pilihan == 2) {

        if (jumlahMotor == 0) { cout << "  Belum ada data motor yang bisa dihapus.\n"; return; }
        for (int i = 0; i < jumlahMotor; i++) {
            cout << "  " << i + 1 << ". ";
            cetakRata(namaMotor[i], 16);
            cetakRata(platMotor[i], 12);
            cout << statusMotor[i] << "\n";
        }
        int motor = bacaAngka("  Nomor motor (0 buat kembali) : ");
        if (motor == 0) { cout << "  Kembali ke menu utama.\n"; return; }
        motor = motor - 1;
        if (motor < 0 || motor >= jumlahMotor) { cout << "  GAGAL: motor tidak ditemukan.\n"; return; }
        if (statusMotor[motor] == "Disewa") { cout << "  GAGAL: motor sedang disewa, tidak bisa dihapus.\n"; return; }
        string namaDihapus = namaMotor[motor];

        for (int i = motor; i < jumlahMotor - 1; i++) {
            namaMotor[i] = namaMotor[i + 1];
            platMotor[i] = platMotor[i + 1];
            tarifMotor[i] = tarifMotor[i + 1];
            statusMotor[i] = statusMotor[i + 1];
        }
        jumlahMotor--;

        for (int i = 0; i < jumlahTransaksi; i++) {
            if (motorDisewa[i] > motor) {
                motorDisewa[i]--;
            }
        }
        cout << "  BERHASIL: " << namaDihapus << " sudah dihapus.\n";
    } else {
        cout << "  Pilihan tidak valid.\n";
    }
}

void tampilLaporan() {
    int aktif = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) {
            aktif++;
        }
    }
    judulLayar("LAPORAN");
    cout << "  Motor tersedia    : " << hitungStatus("Tersedia") << "\n";
    cout << "  Motor disewa      : " << hitungStatus("Disewa") << "\n";
    cout << "  Jumlah transaksi  : " << jumlahTransaksi << "\n";
    cout << "  Transaksi aktif   : " << aktif << "\n";
    cout << "  Transaksi selesai : " << jumlahTransaksi - aktif << "\n";
    cout << "  Total pemasukan   : " << rupiah(hitungPemasukan()) << "\n";
    garis();
    cout << "  RIWAYAT TRANSAKSI\n";
    if (jumlahTransaksi == 0) {
        cout << "  Belum ada transaksi.\n";
    }
    for (int i = 0; i < jumlahTransaksi; i++) {
        cout << "  ";
        cetakRata(angkaJadiTeks(i + 1), 4);
        cetakRata(namaPenyewa[i], 12);
        cetakRata(namaMotorDisewa[i], 16);
        cetakRata(angkaJadiTeks(lamaSewa[i]) + " hari", 10);
        cetakRata(rupiah(totalBayar[i]), 14);
        cout << "denda ";
        cetakRata(rupiah(denda[i]), 12);
        cout << (masihAktif[i] ? "Aktif" : "Selesai") << "\n";
    }
    garis();
}

int main() {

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
        bersihkanLayar();
        tampilJudul();
        cout << "1. Dashboard\n2. Tabel Armada\n3. Sewa Motor\n4. Kembalikan Motor\n";
        cout << "5. Kelola Motor\n6. Laporan\n0. Keluar\n";
        pilihan = bacaAngka("Pilih menu (0-6): ");

        switch (pilihan) {
            case 1: tampilDashboard(); break;
            case 2: tampilTabel(); break;
            case 3: sewaMotor(); break;
            case 4: kembalikanMotor(); break;
            case 5: kelolaMotor(); break;
            case 6: tampilLaporan(); break;
            case 0: cout << "Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
        if (pilihan != 0) {
            bacaTeks("Tekan Enter untuk kembali ke menu...");
        }
    }
    return 0;
}
