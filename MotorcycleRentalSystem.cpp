// final project alprog kelompok 5
// program rental motor sederhana
// pakai fungsi, array, perulangan, sama percabangan
#include <iostream>
using namespace std;

// tanggal hari ini diisi pas program baru dibuka
int hariIni;
int bulanIni;
int tahunIni;

string namaBulan[12] = {"January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"};
int hariDalamBulan[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
string bulanPendek[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

// data motor, nomor urutnya sama
// jadi namaMotor[0] sama platMotor[0] itu motor yang sama
// motor contoh biar nggak ngisi terus pas ngetes
string namaMotor[50] = {"Honda Beat", "Yamaha NMAX", "Honda Vario"};
string platMotor[50] = {"AB 1234 XY", "AB 5678 AB", "AB 9012 CD"};
int tarifMotor[50] = {75000, 120000, 90000};
string statusMotor[50] = {"Available", "Available", "Available"};
int jumlahMotor = 3;

// data sewa juga kosong, nanti nambah sendiri kalau ada yang nyewa
string namaPenyewa[100];
int motorDisewa[100];
// nama motornya disimpan juga di transaksi
// biar riwayat laporan tetap benar kalau motornya dihapus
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

// ===== BAGIAN 1: FUNGSI BANTU SAMA MENU UTAMA =====

// hitung panjang teksnya manual, dihitung satu-satu hurufnya
int panjangTeks(string teks) {
    int jumlah = 0;
    while (teks[jumlah] != '\0') {
        jumlah++;
    }
    return jumlah;
}

// cek panjang teksnya pas apa nggak, minimal 1 huruf
bool panjangPas(string teks, int maks) {
    return panjangTeks(teks) >= 1 && panjangTeks(teks) <= maks;
}

// cetak teks terus ditambah spasi di belakangnya
// biar kolom tabelnya lurus, lebarnya diatur sendiri
void cetakRata(string teks, int lebar) {
    cout << teks;
    for (int i = panjangTeks(teks); i < lebar; i++) {
        cout << " ";
    }
}

// buat baca ketikan user, dibaca satu-satu hurufnya sampai enter
// jadi nama yang ada spasinya tetap bisa, contoh Honda Beat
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

// buat baca angka, kalau user ngetik huruf hasilnya -1
// jadi programnya nggak langsung error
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

// ubah angka jadi teks manual
// digitnya diambil satu-satu dari belakang, terus disusun lagi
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

// biar angka uangnya ada titiknya, contoh 100000 jadi Rp100.000
// titiknya disisipkan manual sambil nyalin hurufnya satu-satu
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

// huruf besar diubah jadi huruf kecil semua
// ini dipakai buat cek plat
string hurufKecil(string teks) {
    int panjang = panjangTeks(teks);
    for (int i = 0; i < panjang; i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            teks[i] = teks[i] + 32;
        }
    }
    return teks;
}

// bersihin layar tiap buka menu
// caranya cetak baris kosong banyak-banyak
// jadi tulisan lama terdorong ke atas
void bersihkanLayar() {
    for (int i = 0; i < 50; i++) {
        cout << "\n";
    }
}

void garis() {
    cout << "================================================================================\n";
}

// judul di atas tiap menu
void judulLayar(string judul) {
    bersihkanLayar();
    garis();
    cout << "  " << judul << "\n";
    garis();
}

// judul besar di menu utama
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
    cout << "        MOTORCYCLE RENTAL INFORMATION SYSTEM\n";
    cout << "      Algorithms and Programming Final Project\n";
    cout << "============================================================\n";
}

// satu bulan itu berapa hari
// februari kalau tahun kabisat jadi 29
int jumlahHari(int bulan, int tahun) {
    if (bulan == 2 && tahun % 4 == 0) {
        return 29;
    }
    return hariDalamBulan[bulan - 1];
}

// ===== BAGIAN 2: DASHBOARD =====

// tanggal ditulis pendek aja, contohnya 25 Des 2026
string tanggalSingkat(int tgl, int bln, int thn) {
    return angkaJadiTeks(tgl) + " " + bulanPendek[bln - 1] + " " + angkaJadiTeks(thn);
}

// tanggal diubah jadi satu angka biar gampang dibandingin
// contoh 27 desember 2026 jadi 20261227
int kodeTanggal(int tgl, int bln, int thn) {
    return thn * 10000 + bln * 100 + tgl;
}

// hitung ada berapa motor yang statusnya sama
int hitungStatus(string status) {
    int jumlah = 0;
    for (int i = 0; i < jumlahMotor; i++) {
        if (statusMotor[i] == status) {
            jumlah++;
        }
    }
    return jumlah;
}

// jumlah semua uang yang masuk, dari sewa ditambah denda
long long hitungPemasukan() {
    long long total = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        total = total + totalBayar[i] + denda[i];
    }
    return total;
}

// ini buat nampilin dashboard
void tampilDashboard() {
    judulLayar("DASHBOARD");
    cout << "  Today's date: " << hariIni << " " << namaBulan[bulanIni - 1] << " " << tahunIni << "\n\n";

    cout << "  +------------------+------------------+------------------+\n";
    cout << "  | TOTAL MOTORCYCLES| AVAILABLE        | RENTED           |\n";
    cout << "  | ";
    cetakRata(angkaJadiTeks(jumlahMotor), 17);
    cout << "| ";
    cetakRata(angkaJadiTeks(hitungStatus("Available")), 17);
    cout << "| ";
    cetakRata(angkaJadiTeks(hitungStatus("Rented")), 17);
    cout << "|\n";
    cout << "  +------------------+------------------+------------------+\n";
    cout << "  Total revenue: " << rupiah(hitungPemasukan()) << "\n";
    if (jumlahMotor == 0) {
        cout << "  No motorcycle data is available. Please add one through menu 5. Manage Motorcycles.\n";
    }
    cout << "\n";

    // cek ada jadwal apa aja hari ini
    cout << "  TODAY'S SCHEDULE\n";
    int adaJadwal = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (tglSewa[i] == hariIni && blnSewa[i] == bulanIni && thnSewa[i] == tahunIni) {
            cout << "  * NEW RENTAL  " << namaMotorDisewa[i] << " -> " << namaPenyewa[i]
                 << " | " << lamaSewa[i] << " days | " << rupiah(totalBayar[i]) << "\n";
            adaJadwal++;
        }
    }
    if (adaJadwal == 0) {
        cout << "  No schedule for today.\n";
    }

    cout << "\n  UPCOMING RETURN SCHEDULE\n";
    // ambil transaksi yang masih jalan, terus diurutkan pakai bubble sort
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
        cout << "  No motorcycles are currently rented.\n";
    }

    // gambar batang ketersediaan motornya
    cout << "\n  FLEET AVAILABILITY\n";
    string daftarStatus[2] = {"Available", "Rented"};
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

// ===== BAGIAN 3: TABEL ARMADA =====

// cari motor ini lagi disewa siapa
// kalau nggak ada yang nyewa hasilnya -1
int cariTransaksiAktif(int motor) {
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i] && motorDisewa[i] == motor) {
            return i;
        }
    }
    return -1;
}

// tabelnya langsung nampilin semua motor
void tampilTabel() {
    judulLayar("TABEL ARMADA");
    cout << "  ";
    cetakRata("ID", 4);
    cetakRata("MOTORCYCLE", 16);
    cetakRata("LICENSE PLATE", 12);
    cetakRata("TARIF/HARI", 13);
    cetakRata("STATUS", 11);
    cetakRata("CUSTOMER", 12);
    cout << "RETURN DATE\n";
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
        cout << "  No motorcycle data is available. Please add one through menu 5. Manage Motorcycles.\n";
    }
    garis();
    cout << "  Total " << jumlahMotor << " motorcycles\n";
}

// ===== BAGIAN 4: SEWA MOTOR =====

// hitung tanggal kembali dari tanggal sewa ditambah lama sewa
void hitungTanggalKembali(int t) {
    int tgl = tglSewa[t] + lamaSewa[t];
    int bln = blnSewa[t];
    int thn = thnSewa[t];
    // kalau lewat akhir bulan, dikurangin terus sampai pas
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

// diskonnya, sewa 3 hari dapat 5 persen, 7 hari dapat 10 persen
int persenDiskon(int lama) {
    if (lama >= 7) {
        return 10;
    }
    if (lama >= 3) {
        return 5;
    }
    return 0;
}

// fungsi membuat PDF ukuran struk
// caranya browser dibuka tanpa tampilan, terus dicetak jadi PDF
// ini satu-satunya tempat system dan c_str dipakai, ngikutin contohnya
void buatPDF(string nama, string hasil) {
    string struk;
    string perintah;

    // mengatur ukuran struk
    struk = "<style>@page{size:80mm 100mm;margin:5mm;}pre{font-size:12px;margin:0;}</style>";
    struk += "<pre>" + hasil + "</pre>";

#ifdef _WIN32
    // di windows pakai microsoft edge
    perintah = "\"\"C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe\" "
               "--headless "
               "--user-data-dir=\"%TEMP%\\EdgePDF\" "
               "--no-pdf-header-footer "
               "--print-to-pdf=\"%CD%\\" + nama + "\" "
               "\"data:text/html," + struk + "\""
               " >nul 2>&1\"";
#else
    // di linux pakai browser yang ada, dicoba satu-satu
    // timeout biar program nggak nyangkut kalau browsernya macet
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
        cout << "  PDF receipt has been created successfully: " << nama << "\n";
    } else {
        cout << "  ERROR: The PDF receipt could not be created.\n";
    }
}

// isi struk sewanya disusun di sini, terus dibuat jadi PDF
void cetakStrukPDF(int t, int subtotal, int potongan) {
    string hasil;
    hasil = "========================<br>";
    hasil += "   MOTORCYCLE RENTAL<br>";
    hasil += "MOTORCYCLE RENTAL INFORMATION<br>";
    hasil += "========================<br>";
    hasil += "Rental receipt : " + angkaJadiTeks(t + 1) + "<br>";
    hasil += "Customer     : " + namaPenyewa[t] + "<br>";
    hasil += "Motorcycle   : " + namaMotorDisewa[t] + "<br>";
    hasil += "License plate: " + platMotor[motorDisewa[t]] + "<br>";
    hasil += "Rental date  : " + tanggalSingkat(tglSewa[t], blnSewa[t], thnSewa[t]) + "<br>";
    hasil += "Return       : " + tanggalSingkat(tglKembali[t], blnKembali[t], thnKembali[t]) + "<br>";
    hasil += "Rental period: " + angkaJadiTeks(lamaSewa[t]) + " days<br>";
    hasil += "Daily rate   : " + rupiah(tarifMotor[motorDisewa[t]]) + "/hari<br>";
    hasil += "Subtotal     : " + rupiah(subtotal) + "<br>";
    hasil += "Discount     : " + angkaJadiTeks(persenDiskon(lamaSewa[t])) + "% (-" + rupiah(potongan) + ")<br>";
    hasil += "TOTAL DUE    : " + rupiah(totalBayar[t]) + "<br>";
    hasil += "========================<br>";
    hasil += "       THANK YOU<br>";

    // nama filenya ngikutin nomor transaksi
    buatPDF("rental-receipt-" + angkaJadiTeks(t + 1) + ".pdf", hasil);
}

// menu buat nyewa motor
void sewaMotor() {
    judulLayar("PENYEWAAN SEPEDA MOTOR");
    if (jumlahTransaksi >= 100) {
        cout << "  ERROR: Transaction data capacity has been reached.\n";
        return;
    }
    // cek dulu ada motor yang bisa disewa apa nggak
    if (hitungStatus("Available") == 0) {
        cout << "  No motorcycles are currently available.\n";
        cout << "  Please add a motorcycle through menu 5. Manage Motorcycles.\n";
        return;
    }
    for (int i = 0; i < jumlahMotor; i++) {
        if (statusMotor[i] == "Available") {
            cout << "  " << i + 1 << ". ";
            cetakRata(namaMotor[i], 16);
            cout << rupiah(tarifMotor[i]) << "/hari\n";
        }
    }
    int motor = bacaAngka("  Motorcycle number : ") - 1;
    if (motor < 0 || motor >= jumlahMotor) {
        cout << "  ERROR: Motorcycle data was not found.\n";
        return;
    }
    if (statusMotor[motor] == "Rented") {
        cout << "  ERROR: That motorcycle is currently rented.\n";
        return;
    }
    string penyewa = bacaTeks("  Customer name : ");
    if (!panjangPas(penyewa, 20)) {
        cout << "  ERROR: Name must contain between 1 and 20 characters.\n";
        return;
    }
    int lama = bacaAngka("  Rental duration (days) : ");
    if (lama < 1 || lama > 365) {
        cout << "  ERROR: Rental duration must be between 1 and 365 days.\n";
        return;
    }

    int subtotal = tarifMotor[motor] * lama;
    int persen = persenDiskon(lama);
    int potongan = subtotal * persen / 100;

    // simpan data sewanya ke array
    int t = jumlahTransaksi;
    namaPenyewa[t] = penyewa;
    motorDisewa[t] = motor;
    namaMotorDisewa[t] = namaMotor[motor];
    lamaSewa[t] = lama;
    // sewanya mulai hari ini
    tglSewa[t] = hariIni;
    blnSewa[t] = bulanIni;
    thnSewa[t] = tahunIni;
    hitungTanggalKembali(t);
    totalBayar[t] = subtotal - potongan;
    denda[t] = 0;
    masihAktif[t] = true;
    statusMotor[motor] = "Rented";
    jumlahTransaksi++;

    // cetak struknya
    garis();
    cout << "  RENTAL RECEIPT #" << t + 1 << "\n";
    cout << "  Motorcycle: " << namaMotor[motor] << " (" << platMotor[motor] << ")\n";
    cout << "  Customer : " << penyewa << "\n";
    cout << "  Start    : " << tanggalSingkat(hariIni, bulanIni, tahunIni) << "\n";
    cout << "  Return   : " << tanggalSingkat(tglKembali[t], blnKembali[t], thnKembali[t]) << "\n";
    cout << "  Subtotal : " << rupiah(subtotal) << "\n";
    cout << "  Discount : " << persen << "% (-" << rupiah(potongan) << ")\n";
    cout << "  TOTAL    : " << rupiah(totalBayar[t]) << "\n";
    garis();
    // struknya sekalian dibuat jadi PDF
    cetakStrukPDF(t, subtotal, potongan);
}

// ===== BAGIAN 5: KEMBALIKAN, KELOLA MOTOR, LAPORAN =====

// menu buat ngembaliin motor
void kembalikanMotor() {
    judulLayar("RETURN MOTORCYCLE");
    int adaAktif = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) {
            adaAktif++;
        }
    }
    if (adaAktif == 0) {
        cout << "  No active transactions are available for return.\n";
        return;
    }
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) {
            cout << "  " << i + 1 << ". " << namaPenyewa[i] << " - "
                 << namaMotor[motorDisewa[i]] << " (" << lamaSewa[i] << " days)\n";
        }
    }
    int t = bacaAngka("  Transaction number : ") - 1;
    if (t < 0 || t >= jumlahTransaksi) {
        cout << "  ERROR: Transaction data was not found.\n";
        return;
    }
    if (!masihAktif[t]) {
        cout << "  ERROR: That transaction has already been completed.\n";
        return;
    }
    int telat = bacaAngka("  Number of late days (enter 0 if returned on time) : ");
    if (telat < 0 || telat > 365) {
        cout << "  ERROR: The number of late days is invalid.\n";
        return;
    }
    // dendanya 25 ribu per hari telat
    denda[t] = telat * 25000;
    masihAktif[t] = false;
    statusMotor[motorDisewa[t]] = "Available";
    cout << "  SUCCESS: " << namaMotor[motorDisewa[t]] << " has been returned. Late fee charged: " << rupiah(denda[t]) << "\n";
}

// menu kelola motor, isinya tambah sama hapus motor jadi satu
void kelolaMotor() {
    judulLayar("MANAGE MOTORCYCLES");
    cout << "  1. Add Motorcycle\n  2. Remove Motorcycle\n  0. Back to Main Menu\n";
    int pilihan = bacaAngka("  Please select a menu (0-2) : ");
    if (pilihan == 0) {
        cout << "  Returning to the main menu.\n";
        return;
    }
    if (pilihan == 1) {
        // tambah motor baru
        if (jumlahMotor >= 50) { cout << "  ERROR: Motorcycle data capacity has been reached.\n"; return; }
        string nama = bacaTeks("  Motorcycle name (enter 0 to go back) : ");
        if (nama == "0") { cout << "  Returning to the main menu.\n"; return; }
        if (!panjangPas(nama, 20)) { cout << "  ERROR: Name must contain between 1 and 20 characters.\n"; return; }
        string plat = bacaTeks("  License plate : ");
        if (!panjangPas(plat, 12)) { cout << "  ERROR: License plate must contain between 1 and 12 characters.\n"; return; }
        // cek platnya sudah ada apa belum
        for (int i = 0; i < jumlahMotor; i++) {
            if (hurufKecil(platMotor[i]) == hurufKecil(plat)) { cout << "  ERROR: That license plate is already registered.\n"; return; }
        }
        int tarif = bacaAngka("  Daily rate : ");
        if (tarif < 1 || tarif > 1000000) { cout << "  ERROR: Daily rate must be between Rp1 and Rp1.000.000.\n"; return; }
        namaMotor[jumlahMotor] = nama;
        platMotor[jumlahMotor] = plat;
        tarifMotor[jumlahMotor] = tarif;
        statusMotor[jumlahMotor] = "Available";
        jumlahMotor++;
        cout << "  SUCCESS: Motorcycle data has been saved with ID " << jumlahMotor << ".\n";
    } else if (pilihan == 2) {
        // hapus motor dari data
        if (jumlahMotor == 0) { cout << "  No motorcycle data is available to remove.\n"; return; }
        for (int i = 0; i < jumlahMotor; i++) {
            cout << "  " << i + 1 << ". ";
            cetakRata(namaMotor[i], 16);
            cetakRata(platMotor[i], 12);
            cout << statusMotor[i] << "\n";
        }
        int motor = bacaAngka("  Motorcycle number (enter 0 to go back) : ");
        if (motor == 0) { cout << "  Returning to the main menu.\n"; return; }
        motor = motor - 1;
        if (motor < 0 || motor >= jumlahMotor) { cout << "  ERROR: Motorcycle data was not found.\n"; return; }
        if (statusMotor[motor] == "Rented") { cout << "  ERROR: The motorcycle is currently rented and cannot be removed.\n"; return; }
        string namaDihapus = namaMotor[motor];
        // motor di bawahnya digeser naik satu-satu
        for (int i = motor; i < jumlahMotor - 1; i++) {
            namaMotor[i] = namaMotor[i + 1];
            platMotor[i] = platMotor[i + 1];
            tarifMotor[i] = tarifMotor[i + 1];
            statusMotor[i] = statusMotor[i + 1];
        }
        jumlahMotor--;
        // nomor motor di transaksi lama ikut digeser
        // biar tetap nunjuk motor yang sama
        for (int i = 0; i < jumlahTransaksi; i++) {
            if (motorDisewa[i] > motor) {
                motorDisewa[i]--;
            }
        }
        cout << "  SUCCESS: " << namaDihapus << " has been removed from the fleet data.\n";
    } else {
        cout << "  Invalid selection. Please try again.\n";
    }
}

// menu laporan, isinya ringkasan sama riwayat sewa
void tampilLaporan() {
    int aktif = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) {
            aktif++;
        }
    }
    judulLayar("LAPORAN");
    cout << "  Available motorcycles: " << hitungStatus("Available") << "\n";
    cout << "  Rented motorcycles   : " << hitungStatus("Rented") << "\n";
    cout << "  Total transactions: " << jumlahTransaksi << "\n";
    cout << "  Active transactions   : " << aktif << "\n";
    cout << "  Completed transactions: " << jumlahTransaksi - aktif << "\n";
    cout << "  Total revenue        : " << rupiah(hitungPemasukan()) << "\n";
    garis();
    cout << "  TRANSACTION HISTORY\n";
    if (jumlahTransaksi == 0) {
        cout << "  No transaction data is available yet.\n";
    }
    for (int i = 0; i < jumlahTransaksi; i++) {
        cout << "  ";
        cetakRata(angkaJadiTeks(i + 1), 4);
        cetakRata(namaPenyewa[i], 12);
        cetakRata(namaMotorDisewa[i], 16);
        cetakRata(angkaJadiTeks(lamaSewa[i]) + " days", 10);
        cetakRata(rupiah(totalBayar[i]), 14);
        cout << "late fee ";
        cetakRata(rupiah(denda[i]), 12);
        cout << (masihAktif[i] ? "Active" : "Completed") << "\n";
    }
    garis();
}

// ===== MENU UTAMA =====

int main() {
    // tanya tanggal hari ini dulu
    bersihkanLayar();
    tampilJudul();
    cout << "Please enter today's date first.\n";
    while (true) {
        hariIni = bacaAngka("Date (1-31)    : ");
        bulanIni = bacaAngka("Month (1-12)   : ");
        tahunIni = bacaAngka("Year           : ");
        if (tahunIni >= 2026 && tahunIni <= 2100 && bulanIni >= 1 && bulanIni <= 12
                && hariIni >= 1 && hariIni <= jumlahHari(bulanIni, tahunIni)) {
            break;
        }
        cout << "Invalid date. Please enter it again.\n";
    }

    int pilihan = -1;
    while (pilihan != 0) {
        bersihkanLayar();
        tampilJudul();
        cout << "1. Dashboard\n2. Fleet Table\n3. Rent Motorcycle\n4. Return Motorcycle\n";
        cout << "5. Manage Motorcycles\n6. Report\n0. Exit\n";
        pilihan = bacaAngka("Please select a menu (0-6): ");

        switch (pilihan) {
            case 1: tampilDashboard(); break;
            case 2: tampilTabel(); break;
            case 3: sewaMotor(); break;
            case 4: kembalikanMotor(); break;
            case 5: kelolaMotor(); break;
            case 6: tampilLaporan(); break;
            case 0: cout << "Thank you for using this system.\n"; break;
            default: cout << "Invalid selection. Please try again.\n";
        }
        if (pilihan != 0) {
            bacaTeks("Press Enter to return to the main menu...");
        }
    }
    return 0;
}