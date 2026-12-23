// Sistem Penyewaan Motor - Final Project Alprog, Kelompok 5 IF01
// Materi yang dipakai: fungsi, array, perulangan, percabangan,
// search dan sort sederhana. Satu file, tanpa struct/class/vector.
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// "Hari ini" dikunci untuk demo. Ubah 3 angka ini kalau tanggal demo lain.
const int HARI_INI = 22;
const int BULAN_INI = 12;
const int TAHUN_INI = 2026;

// Data motor (array paralel: indeks sama = motor yang sama)
// statusMotor: 1 = tersedia, 0 = disewa, 2 = servis
string namaMotor[50];
string platMotor[50];
int tarifMotor[50];
int statusMotor[50];
int tglServis[50], blnServis[50], thnServis[50];
int tglServisSelesai[50], blnServisSelesai[50], thnServisSelesai[50];
int jumlahMotor = 0;

// Data transaksi (array paralel juga)
string namaPenyewa[100];
int motorDisewa[100]; // indeks motornya
int tglSewa[100], blnSewa[100], thnSewa[100];
int tglKembali[100], blnKembali[100], thnKembali[100];
int lamaSewa[100], lamaAktual[100];
int totalBayar[100], denda[100];
bool masihAktif[100];
int jumlahTransaksi = 0;

string namaBulan[12] = {"Januari", "Februari", "Maret", "April", "Mei", "Juni",
                        "Juli", "Agustus", "September", "Oktober", "November", "Desember"};
string namaHari[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};

// Hasil geserTanggal disimpan di sini supaya fungsinya tetap sederhana.
int tglGeser, blnGeser, thnGeser;

// ---------- Fungsi bantu kecil ----------

// Membaca satu baris ketikan. Kalau input habis, dianggap "0".
string bacaTeks(string pesan) {
    string teks;
    cout << pesan;
    if (!getline(cin, teks)) return "0";
    return teks;
}

// Mengubah teks jadi angka. Hasilnya -1 kalau bukan angka.
int teksKeAngka(string teks) {
    int panjang = teks.length();
    if (panjang == 0 || panjang > 7) return -1;
    int angka = 0;
    for (int i = 0; i < panjang; i++) {
        if (teks[i] < '0' || teks[i] > '9') return -1;
        angka = angka * 10 + (teks[i] - '0');
    }
    return angka;
}

int bacaAngka(string pesan) { return teksKeAngka(bacaTeks(pesan)); }

// Mengubah 100000 menjadi Rp100.000
string rupiah(long long angka) {
    string teks = to_string(angka);
    for (int i = (int)teks.length() - 3; i > 0; i -= 3) {
        teks.insert(i, ".");
    }
    return "Rp" + teks;
}

// Mengubah huruf besar menjadi huruf kecil, untuk pencarian.
string hurufKecil(string teks) {
    for (int i = 0; i < (int)teks.length(); i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') teks[i] = teks[i] + 32;
    }
    return teks;
}

void garis(char tanda) {
    for (int i = 0; i < 100; i++) cout << tanda;
    cout << "\n";
}

void judulLayar(string teks) {
    cout << "\n";
    garis('=');
    cout << "  " << left << setw(52) << teks << "[Dashboard] [Kalender] [Agenda] [Board] [Tabel]\n";
    garis('=');
}

string labelStatus(int status) {
    if (status == 1) return "[TERSEDIA]";
    if (status == 0) return "[DISEWA]";
    return "[SERVIS]";
}

// ---------- Fungsi tanggal ----------

bool kabisat(int tahun) {
    if (tahun % 400 == 0) return true;
    if (tahun % 100 == 0) return false;
    return tahun % 4 == 0;
}

int hariDalamBulan(int bulan, int tahun) {
    int hariPerBulan[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan == 2 && kabisat(tahun)) return 29;
    return hariPerBulan[bulan - 1];
}

// Hari dalam minggu, 0 = Senin. Patokan: 1 Januari 2026 hari Kamis.
int hariKe(int tgl, int bln, int thn) {
    int lewat = tgl - 1;
    for (int t = 2026; t < thn; t++) {
        if (kabisat(t)) lewat = lewat + 366;
        else lewat = lewat + 365;
    }
    for (int b = 1; b < bln; b++) lewat = lewat + hariDalamBulan(b, thn);
    return (3 + lewat) % 7;
}

// Menggeser tanggal sebanyak n hari, hasilnya di tglGeser/blnGeser/thnGeser.
void geserTanggal(int tgl, int bln, int thn, int n) {
    tglGeser = tgl;
    blnGeser = bln;
    thnGeser = thn;
    while (n > 0) {
        tglGeser++;
        if (tglGeser > hariDalamBulan(blnGeser, thnGeser)) {
            tglGeser = 1;
            blnGeser++;
            if (blnGeser > 12) { blnGeser = 1; thnGeser++; }
        }
        n--;
    }
    while (n < 0) {
        tglGeser--;
        if (tglGeser < 1) {
            blnGeser--;
            if (blnGeser < 1) { blnGeser = 12; thnGeser--; }
            tglGeser = hariDalamBulan(blnGeser, thnGeser);
        }
        n++;
    }
}

// Angka pembanding tanggal, misalnya 20261222.
int kunciTanggal(int tgl, int bln, int thn) {
    return thn * 10000 + bln * 100 + tgl;
}

string tanggalPendek(int tgl, int bln, int thn) {
    return to_string(tgl) + " " + namaBulan[bln - 1].substr(0, 3) + " " + to_string(thn);
}

string tanggalPanjang(int tgl, int bln, int thn) {
    return namaHari[hariKe(tgl, bln, thn)] + ", " + to_string(tgl) + " " +
           namaBulan[bln - 1] + " " + to_string(thn);
}

// ---------- Fungsi hitung ----------

// Diskon: sewa 7 hari atau lebih 10%, 3 hari atau lebih 5%.
int hitungTotal(int tarif, int lama) {
    int kotor = tarif * lama;
    if (lama >= 7) return kotor - kotor / 10;
    if (lama >= 3) return kotor - kotor / 20;
    return kotor;
}

int hitungStatus(int status) {
    int jumlah = 0;
    for (int i = 0; i < jumlahMotor; i++) {
        if (statusMotor[i] == status) jumlah++;
    }
    return jumlah;
}

// Pemasukan = semua total bayar + denda yang sudah selesai.
long long hitungPemasukan() {
    long long total = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        total = total + totalBayar[i];
        if (!masihAktif[i]) total = total + denda[i];
    }
    return total;
}

// Mencari transaksi aktif milik motor ke-m. Hasilnya -1 kalau tidak ada.
int transaksiAktif(int m) {
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i] && motorDisewa[i] == m) return i;
    }
    return -1;
}

// Batang ketersediaan, contoh [####----------------] 1/5
string batang(int nilai, int total) {
    int isi = 0;
    if (total > 0) isi = nilai * 20 / total;
    string hasil = "[";
    for (int i = 0; i < 20; i++) {
        if (i < isi) hasil = hasil + "#";
        else hasil = hasil + "-";
    }
    return hasil + "] " + to_string(nilai) + "/" + to_string(total);
}

// ---------- Data awal ----------

void tambahDataMotor(string nama, string plat, int tarif) {
    namaMotor[jumlahMotor] = nama;
    platMotor[jumlahMotor] = plat;
    tarifMotor[jumlahMotor] = tarif;
    statusMotor[jumlahMotor] = 1;
    jumlahMotor++;
}

// Satu-satunya cara membuat sewa, status motor ikut berubah di sini.
void buatTransaksi(int m, string penyewa, int tgl, int bln, int thn, int lama) {
    int i = jumlahTransaksi;
    namaPenyewa[i] = penyewa;
    motorDisewa[i] = m;
    tglSewa[i] = tgl; blnSewa[i] = bln; thnSewa[i] = thn;
    geserTanggal(tgl, bln, thn, lama);
    tglKembali[i] = tglGeser; blnKembali[i] = blnGeser; thnKembali[i] = thnGeser;
    lamaSewa[i] = lama;
    lamaAktual[i] = 0;
    totalBayar[i] = hitungTotal(tarifMotor[m], lama);
    denda[i] = 0;
    masihAktif[i] = true;
    statusMotor[m] = 0;
    jumlahTransaksi++;
}

void isiDataAwal() {
    tambahDataMotor("Honda Beat", "AB 1234 XY", 75000);
    tambahDataMotor("Yamaha NMAX", "AB 5678 AB", 120000);
    tambahDataMotor("Honda Vario", "AB 9012 CD", 90000);
    tambahDataMotor("Yamaha Mio", "AB 3456 EF", 70000);
    tambahDataMotor("Honda Scoopy", "AB 7890 GH", 85000);
    buatTransaksi(2, "Rina", 19, 12, 2026, 8);
    buatTransaksi(1, "Sari", 20, 12, 2026, 5);
    buatTransaksi(0, "Budi", 22, 12, 2026, 3);
    // Scoopy sedang servis mulai 21 Desember selama 3 hari.
    statusMotor[4] = 2;
    tglServis[4] = 21; blnServis[4] = 12; thnServis[4] = 2026;
    geserTanggal(21, 12, 2026, 3);
    tglServisSelesai[4] = tglGeser; blnServisSelesai[4] = blnGeser; thnServisSelesai[4] = thnGeser;
}

// Mencetak semua acara pada satu tanggal, mengembalikan jumlahnya.
int tampilAcara(int tgl, int bln, int thn) {
    int jumlah = 0;
    int kunci = kunciTanggal(tgl, bln, thn);
    for (int i = 0; i < jumlahTransaksi; i++) {
        int m = motorDisewa[i];
        if (kunciTanggal(tglSewa[i], blnSewa[i], thnSewa[i]) == kunci) {
            cout << "  |  * SEWA BARU  " << namaMotor[m] << " -> " << namaPenyewa[i]
                 << " | " << lamaSewa[i] << " hari | " << rupiah(totalBayar[i])
                 << " | #" << i + 1 << "\n";
            jumlah++;
        }
        if (masihAktif[i] && kunciTanggal(tglKembali[i], blnKembali[i], thnKembali[i]) == kunci) {
            cout << "  |  < KEMBALI    " << namaMotor[m] << " (" << platMotor[m]
                 << ") dari " << namaPenyewa[i] << " | #" << i + 1 << "\n";
            jumlah++;
        }
    }
    for (int m = 0; m < jumlahMotor; m++) {
        if (statusMotor[m] != 2) continue;
        if (kunciTanggal(tglServis[m], blnServis[m], thnServis[m]) == kunci) {
            cout << "  |  # SERVIS     " << namaMotor[m] << " (" << platMotor[m] << ") dimulai\n";
            jumlah++;
        }
        if (kunciTanggal(tglServisSelesai[m], blnServisSelesai[m], thnServisSelesai[m]) == kunci) {
            cout << "  |  # SERVIS     " << namaMotor[m] << " estimasi selesai\n";
            jumlah++;
        }
    }
    return jumlah;
}

// ---------- Tampilan ----------

void tampilJudul() {
    cout << "██████╗ ███████╗███╗   ██╗████████╗ █████╗ ██╗\n";
    cout << "██╔══██╗██╔════╝████╗  ██║╚══██╔══╝██╔══██╗██║\n";
    cout << "██████╔╝█████╗  ██╔██╗ ██║   ██║   ███████║██║\n";
    cout << "██╔══██╗██╔══╝  ██║╚██╗██║   ██║   ██╔══██║██║\n";
    cout << "██║  ██║███████╗██║ ╚████║   ██║   ██║  ██║███████╗\n";
    cout << "╚═╝  ╚═╝╚══════╝╚═╝  ╚═══╝   ╚═╝   ╚═╝  ╚═╝╚══════╝\n";
    cout << "███╗   ███╗ ██████╗ ████████╗ ██████╗ ██████╗\n";
    cout << "████╗ ████║██╔═══██╗╚══██╔══╝██╔═══██║██╔═══██╗\n";
    cout << "██╔████╔██║██║   ██║   ██║   ██║   ██║██████╔╝\n";
    cout << "██║╚██╔╝██║██║   ██║   ██║   ██║   ██║██╔══██║\n";
    cout << "██║ ╚═╝ ██║╚██████╔╝   ██║   ╚██████╔╝██║  ██║\n";
    cout << "╚═╝     ╚═╝ ╚═════╝    ╚═╝    ╚═════╝ ╚═╝  ╚═╝\n";
}

void tampilDashboard() {
    // Hitung angka ringkasan dengan loop, tidak disimpan terpisah.
    int aktif = 0, kembaliHariIni = 0, kembaliMinggu = 0, telat = 0;
    int hariIni = kunciTanggal(HARI_INI, BULAN_INI, TAHUN_INI);
    geserTanggal(HARI_INI, BULAN_INI, TAHUN_INI, -hariKe(HARI_INI, BULAN_INI, TAHUN_INI));
    int awalMinggu = kunciTanggal(tglGeser, blnGeser, thnGeser);
    geserTanggal(tglGeser, blnGeser, thnGeser, 6);
    int akhirMinggu = kunciTanggal(tglGeser, blnGeser, thnGeser);
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (!masihAktif[i]) continue;
        aktif++;
        int k = kunciTanggal(tglKembali[i], blnKembali[i], thnKembali[i]);
        if (k == hariIni) kembaliHariIni++;
        if (k < hariIni) telat++;
        if (k >= awalMinggu && k <= akhirMinggu) kembaliMinggu++;
    }

    cout << "\n";
    tampilJudul();
    garis('=');
    cout << "  " << left << setw(62) << "RENTAL MOTOR OS / Dashboard"
         << tanggalPanjang(HARI_INI, BULAN_INI, TAHUN_INI) << "\n";
    cout << "  Sistem Manajemen Penyewaan Motor | Final Project Alprog | Kelompok 5 IF01\n";
    garis('-');
    cout << "  PROPERTI HARI INI\n";
    cout << "  Armada [" << jumlahMotor << "]   Tersedia [" << hitungStatus(1)
         << "]   Disewa [" << hitungStatus(0) << "]   Servis [" << hitungStatus(2)
         << "]   Transaksi aktif [" << aktif << "]   Kembali hari ini [" << kembaliHariIni << "]\n";
    cout << "  Pemasukan tercatat [" << rupiah(hitungPemasukan()) << "]   Kembali minggu ini ["
         << kembaliMinggu << "]   Terlambat [" << telat << "]\n";
    garis('=');
    cout << "  AGENDA HARI INI\n";
    if (tampilAcara(HARI_INI, BULAN_INI, TAHUN_INI) == 0) {
        cout << "  |  (tidak ada jadwal)\n";
    }
    cout << "  JADWAL TERDEKAT\n";
    int ditampilkan = 0;
    for (int g = 1; g <= 60 && ditampilkan < 3; g++) {
        geserTanggal(HARI_INI, BULAN_INI, TAHUN_INI, g);
        for (int i = 0; i < jumlahTransaksi && ditampilkan < 3; i++) {
            if (!masihAktif[i]) continue;
            if (kunciTanggal(tglKembali[i], blnKembali[i], thnKembali[i]) ==
                kunciTanggal(tglGeser, blnGeser, thnGeser)) {
                cout << "  " << tanggalPendek(tglGeser, blnGeser, thnGeser)
                     << "  < KEMBALI  " << namaMotor[motorDisewa[i]]
                     << " (" << namaPenyewa[i] << ")\n";
                ditampilkan++;
            }
        }
    }
    if (ditampilkan == 0) cout << "  (tidak ada jadwal kembali)\n";
    cout << "  KETERSEDIAAN ARMADA\n";
    cout << "  Tersedia " << batang(hitungStatus(1), jumlahMotor) << "\n";
    cout << "  Disewa   " << batang(hitungStatus(0), jumlahMotor) << "\n";
    cout << "  Servis   " << batang(hitungStatus(2), jumlahMotor) << "\n";
    garis('=');
    cout << "  NAVIGASI              AKSI\n"
         << "  [1] Dashboard         [6] Sewa Motor\n"
         << "  [2] Kalender          [7] Pengembalian\n"
         << "  [3] Agenda            [8] Tambah Motor\n"
         << "  [4] Board Armada      [9] Laporan\n"
         << "  [5] Tabel Armada      [0] Keluar\n";
    garis('=');
}

// Nama pendek motor, kata terakhirnya saja. "Honda Beat" menjadi "Beat".
string namaPendek(string nama) {
    int posisi = nama.rfind(' ');
    if (posisi == -1) return nama;
    return nama.substr(posisi + 1);
}

// Mengumpulkan chip acara satu tanggal ke array chip, hasilnya jumlah acara.
// filter: 0 semua, 1 sewa, 2 kembali, 3 servis.
int kumpulkanChip(int tgl, int bln, int thn, int filter, string chip[]) {
    int jumlah = 0;
    int kunci = kunciTanggal(tgl, bln, thn);
    for (int i = 0; i < jumlahTransaksi; i++) {
        string pendek = namaPendek(namaMotor[motorDisewa[i]]);
        if ((filter == 0 || filter == 1) &&
            kunciTanggal(tglSewa[i], blnSewa[i], thnSewa[i]) == kunci) {
            if (jumlah < 20) chip[jumlah] = "* " + pendek + ">" + namaPenyewa[i];
            jumlah++;
        }
        if ((filter == 0 || filter == 2) && masihAktif[i] &&
            kunciTanggal(tglKembali[i], blnKembali[i], thnKembali[i]) == kunci) {
            if (jumlah < 20) chip[jumlah] = "< " + pendek;
            jumlah++;
        }
    }
    for (int m = 0; m < jumlahMotor; m++) {
        if ((filter == 0 || filter == 3) && statusMotor[m] == 2 &&
            kunciTanggal(tglServis[m], blnServis[m], thnServis[m]) == kunci) {
            if (jumlah < 20) chip[jumlah] = "# " + namaPendek(namaMotor[m]);
            jumlah++;
        }
    }
    return jumlah;
}

void gambarKalender(int bln, int thn, int filter) {
    string namaFilter[4] = {"Semua event", "Sewa", "Kembali", "Servis"};
    string kepala[7] = {"SENIN", "SELASA", "RABU", "KAMIS", "JUMAT", "SABTU", "MINGGU"};
    judulLayar("KALENDER / " + namaBulan[bln - 1] + " " + to_string(thn));
    cout << "  Filter: ";
    for (int i = 0; i < 4; i++) {
        if (i == filter) cout << "[" << namaFilter[i] << "] ";
        else cout << namaFilter[i] << " ";
    }
    cout << "\n";

    string batas = "+";
    for (int h = 0; h < 7; h++) batas = batas + "-------------+";
    cout << batas << "\n|";
    for (int h = 0; h < 7; h++) cout << " " << left << setw(12) << kepala[h] << "|";
    cout << "\n" << batas << "\n";

    // Isi grid kalender: baris minggu, kolom hari Senin sampai Minggu.
    int kalender[6][7];
    for (int w = 0; w < 6; w++)
        for (int h = 0; h < 7; h++) kalender[w][h] = 0;
    int awal = hariKe(1, bln, thn);
    for (int t = 1; t <= hariDalamBulan(bln, thn); t++) {
        kalender[(awal + t - 1) / 7][(awal + t - 1) % 7] = t;
    }

    for (int w = 0; w < 6; w++) {
        if (w > 0 && kalender[w][0] == 0) break;
        // Tiap sel 3 baris: tanggal, chip pertama, chip kedua.
        for (int baris = 0; baris < 3; baris++) {
            cout << "|";
            for (int h = 0; h < 7; h++) {
                int t = kalender[w][h];
                string isi = "";
                if (t != 0) {
                    string chip[20];
                    int jumlahChip = kumpulkanChip(t, bln, thn, filter, chip);
                    if (baris == 0) {
                        bool adaKembali = false;
                        for (int i = 0; i < jumlahTransaksi; i++) {
                            if (masihAktif[i] &&
                                kunciTanggal(tglKembali[i], blnKembali[i], thnKembali[i]) ==
                                kunciTanggal(t, bln, thn)) adaKembali = true;
                        }
                        if (kunciTanggal(t, bln, thn) == kunciTanggal(HARI_INI, BULAN_INI, TAHUN_INI))
                            isi = "[" + to_string(t) + "]";
                        else if (adaKembali) isi = "(" + to_string(t) + ")";
                        else isi = to_string(t);
                    } else if (baris == 1 && jumlahChip > 0) {
                        isi = chip[0];
                    } else if (baris == 2 && jumlahChip > 2) {
                        isi = "+" + to_string(jumlahChip - 1) + " lagi";
                    } else if (baris == 2 && jumlahChip > 1) {
                        isi = chip[1];
                    }
                }
                cout << " " << left << setw(12) << isi.substr(0, 12) << "|";
            }
            cout << "\n";
        }
        cout << batas << "\n";
    }
    cout << "  [ ] Hari ini   ( ) Ada jadwal kembali   * Sewa   < Kembali   # Servis\n";
}

void tampilKalender() {
    int bln = BULAN_INI, thn = TAHUN_INI, filter = 0;
    string pilihan;
    do {
        gambarKalender(bln, thn, filter);
        pilihan = bacaTeks("  [n] bulan berikut  [p] bulan sebelum  [f] ganti filter  [0] kembali : ");
        if (pilihan == "n") {
            bln++;
            if (bln > 12) { bln = 1; thn++; }
        } else if (pilihan == "p") {
            if (thn > 2026 || bln > 1) {
                bln--;
                if (bln < 1) { bln = 12; thn--; }
            }
        } else if (pilihan == "f") {
            filter = (filter + 1) % 4;
        }
    } while (pilihan != "0");
}

void tampilDetailTransaksi(int nomor) {
    int i = nomor - 1;
    if (i < 0 || i >= jumlahTransaksi) {
        cout << "  Transaksi tidak ditemukan.\n";
        return;
    }
    int m = motorDisewa[i];
    int subtotal = tarifMotor[m] * lamaSewa[i];
    int persen = 0;
    if (lamaSewa[i] >= 7) persen = 10;
    else if (lamaSewa[i] >= 3) persen = 5;
    judulLayar("TRANSAKSI #" + to_string(nomor) + " / " + namaMotor[m] + " -> " + namaPenyewa[i]);
    cout << "  PROPERTI\n";
    cout << "  Motor          : " << namaMotor[m] << " (" << platMotor[m] << ")\n";
    cout << "  Penyewa        : " << namaPenyewa[i] << "\n";
    if (masihAktif[i]) cout << "  Status         : [AKTIF]\n";
    else cout << "  Status         : [SELESAI]\n";
    cout << "  Tanggal sewa   : " << tanggalPanjang(tglSewa[i], blnSewa[i], thnSewa[i]) << "\n";
    cout << "  Tanggal kembali: " << tanggalPanjang(tglKembali[i], blnKembali[i], thnKembali[i]) << " (rencana)\n";
    cout << "  Lama sewa      : " << lamaSewa[i] << " hari\n";
    cout << "  Tarif          : " << rupiah(tarifMotor[m]) << "/hari\n";
    cout << "  Subtotal       : " << rupiah(subtotal) << "\n";
    cout << "  Diskon " << persen << "%      : -" << rupiah(subtotal - totalBayar[i]) << "\n";
    cout << "  TOTAL BAYAR    : " << rupiah(totalBayar[i]) << "\n";
    cout << "  Denda          : " << rupiah(denda[i]);
    if (masihAktif[i]) cout << " (belum kembali)";
    cout << "\n";
    garis('-');
    cout << "  TIMELINE\n";
    cout << "  " << tanggalPendek(tglSewa[i], blnSewa[i], thnSewa[i])
         << "  * Transaksi dibuat, motor [TERSEDIA] -> [DISEWA]\n";
    if (masihAktif[i]) {
        cout << "  " << tanggalPendek(tglKembali[i], blnKembali[i], thnKembali[i])
             << "  < Jadwal pengembalian\n";
    } else {
        geserTanggal(tglSewa[i], blnSewa[i], thnSewa[i], lamaAktual[i]);
        cout << "  " << tanggalPendek(tglGeser, blnGeser, thnGeser)
             << "  < Motor kembali, [DISEWA] -> [TERSEDIA]\n";
    }
    garis('=');
}

void tampilAgenda() {
    string pilihan;
    do {
        judulLayar("AGENDA MINGGU INI");
        // Mulai dari Senin minggu ini, lalu jalan 7 hari.
        geserTanggal(HARI_INI, BULAN_INI, TAHUN_INI, -hariKe(HARI_INI, BULAN_INI, TAHUN_INI));
        int t = tglGeser, b = blnGeser, th = thnGeser;
        for (int h = 0; h < 7; h++) {
            cout << "  " << tanggalPanjang(t, b, th);
            if (kunciTanggal(t, b, th) == kunciTanggal(HARI_INI, BULAN_INI, TAHUN_INI))
                cout << "  [HARI INI]";
            cout << "\n";
            if (tampilAcara(t, b, th) == 0) cout << "  |  (tidak ada jadwal)\n";
            cout << "  |\n";
            geserTanggal(t, b, th, 1);
            t = tglGeser; b = blnGeser; th = thnGeser;
        }
        garis('=');
        pilihan = bacaTeks("  Ketik nomor transaksi untuk detail, atau [0] kembali : ");
        if (pilihan != "0") {
            tampilDetailTransaksi(teksKeAngka(pilihan));
            bacaTeks("  Tekan Enter untuk lanjut...");
        }
    } while (pilihan != "0");
}

void tampilBoard() {
    // Baris-baris kartu tiap kolom dikumpulkan dulu, lalu dicetak sejajar.
    string kolom[3][400];
    int tinggi[3] = {0, 0, 0};
    int statusKolom[3] = {1, 0, 2}; // tersedia, disewa, servis
    string tepi = "+" + string(26, '-') + "+";
    for (int c = 0; c < 3; c++) {
        for (int m = 0; m < jumlahMotor; m++) {
            if (statusMotor[m] != statusKolom[c]) continue;
            kolom[c][tinggi[c]] = tepi; tinggi[c]++;
            kolom[c][tinggi[c]] = "| " + namaMotor[m]; tinggi[c]++;
            kolom[c][tinggi[c]] = "| " + platMotor[m]; tinggi[c]++;
            kolom[c][tinggi[c]] = "| " + rupiah(tarifMotor[m]) + "/hari"; tinggi[c]++;
            if (statusMotor[m] == 1) {
                kolom[c][tinggi[c]] = "| [ TERSEDIA ]"; tinggi[c]++;
                kolom[c][tinggi[c]] = "| Siap disewa sekarang"; tinggi[c]++;
            } else if (statusMotor[m] == 0) {
                int i = transaksiAktif(m);
                if (i != -1) {
                    kolom[c][tinggi[c]] = "| Penyewa : " + namaPenyewa[i]; tinggi[c]++;
                    kolom[c][tinggi[c]] = "| Kembali : " +
                        tanggalPendek(tglKembali[i], blnKembali[i], thnKembali[i]); tinggi[c]++;
                    kolom[c][tinggi[c]] = "| Total   : " + rupiah(totalBayar[i]); tinggi[c]++;
                }
            } else {
                kolom[c][tinggi[c]] = "| Sejak   : " +
                    tanggalPendek(tglServis[m], blnServis[m], thnServis[m]); tinggi[c]++;
                kolom[c][tinggi[c]] = "| Estimasi: " +
                    tanggalPendek(tglServisSelesai[m], blnServisSelesai[m], thnServisSelesai[m]); tinggi[c]++;
            }
            kolom[c][tinggi[c]] = tepi; tinggi[c]++;
        }
    }
    judulLayar("BOARD ARMADA / Status kendaraan");
    cout << "  " << left << setw(30) << "TERSEDIA (" + to_string(hitungStatus(1)) + ")"
         << setw(30) << "DISEWA (" + to_string(hitungStatus(0)) + ")"
         << "SERVIS (" << hitungStatus(2) << ")\n";
    for (int baris = 0; baris < tinggi[0] || baris < tinggi[1] || baris < tinggi[2]; baris++) {
        cout << "  ";
        for (int c = 0; c < 3; c++) {
            string isi = "";
            if (baris < tinggi[c]) isi = kolom[c][baris];
            // Tutup tepi kanan kartu yang ada isinya.
            if (isi.length() > 0 && isi[0] == '|' && isi.length() < 27) {
                isi = isi + string(27 - isi.length(), ' ') + "|";
            }
            cout << left << setw(30) << isi;
        }
        cout << "\n";
    }
    garis('=');
    bacaTeks("  Tekan Enter untuk kembali...");
}

// filter: -1 semua, atau status. urutan: 0 nomor, 1 termurah, 2 termahal.
void gambarTabel(int filter, int urutan, string cari) {
    // Bubble sort pada array indeks, data asli tidak berubah urutannya.
    int urut[50];
    for (int i = 0; i < jumlahMotor; i++) urut[i] = i;
    if (urutan != 0) {
        for (int i = 0; i < jumlahMotor - 1; i++) {
            for (int j = 0; j < jumlahMotor - 1 - i; j++) {
                bool tukar = false;
                if (urutan == 1 && tarifMotor[urut[j]] > tarifMotor[urut[j + 1]]) tukar = true;
                if (urutan == 2 && tarifMotor[urut[j]] < tarifMotor[urut[j + 1]]) tukar = true;
                if (tukar) {
                    int simpan = urut[j];
                    urut[j] = urut[j + 1];
                    urut[j + 1] = simpan;
                }
            }
        }
    }
    judulLayar("TABEL ARMADA / Database kendaraan");
    cout << "  No | MOTOR          | PLAT       | TARIF/HARI  | STATUS     | PENYEWA | KEMBALI     | TOTAL\n";
    garis('-');
    int tampil = 0;
    for (int x = 0; x < jumlahMotor; x++) {
        int m = urut[x];
        if (filter != -1 && statusMotor[m] != filter) continue;
        // Linear search: nama atau plat mengandung kata kunci.
        if (hurufKecil(namaMotor[m]).find(cari) == string::npos &&
            hurufKecil(platMotor[m]).find(cari) == string::npos) continue;
        string penyewa = "-", kembali = "-", total = "-";
        int i = transaksiAktif(m);
        if (i != -1) {
            penyewa = namaPenyewa[i];
            kembali = tanggalPendek(tglKembali[i], blnKembali[i], thnKembali[i]);
            total = rupiah(totalBayar[i]);
        } else if (statusMotor[m] == 2) {
            kembali = tanggalPendek(tglServisSelesai[m], blnServisSelesai[m], thnServisSelesai[m]);
        }
        cout << "  " << left << setw(3) << m + 1 << "| " << setw(14) << namaMotor[m]
             << " | " << setw(10) << platMotor[m] << " | " << setw(11) << rupiah(tarifMotor[m])
             << " | " << setw(10) << labelStatus(statusMotor[m]) << " | " << setw(7) << penyewa
             << " | " << setw(11) << kembali << " | " << total << "\n";
        tampil++;
    }
    if (tampil == 0) cout << "  Motor tidak ditemukan.\n";
    garis('-');
    cout << "  Menampilkan " << tampil << " dari " << jumlahMotor << " motor\n";
    cout << "  Filter status : [1] Semua  [2] Tersedia  [3] Disewa  [4] Servis\n";
    cout << "  Urutkan       : [5] Nomor  [6] Tarif termurah  [7] Tarif termahal\n";
    cout << "  [8] Cari nama/plat   [9] Detail transaksi   [0] Kembali\n";
}

void tampilTabel() {
    int filter = -1, urutan = 0, pilihan;
    string cari = "";
    do {
        gambarTabel(filter, urutan, cari);
        pilihan = bacaAngka("  Pilihan : ");
        if (pilihan == 1) { filter = -1; cari = ""; }
        else if (pilihan == 2) filter = 1;
        else if (pilihan == 3) filter = 0;
        else if (pilihan == 4) filter = 2;
        else if (pilihan >= 5 && pilihan <= 7) urutan = pilihan - 5;
        else if (pilihan == 8) cari = hurufKecil(bacaTeks("  Kata kunci : "));
        else if (pilihan == 9) {
            tampilDetailTransaksi(bacaAngka("  Nomor transaksi : "));
            bacaTeks("  Tekan Enter untuk lanjut...");
        } else if (pilihan != 0) cout << "  Pilihan tidak valid.\n";
    } while (pilihan != 0);
}

// ---------- Aksi ----------

void sewaMotor() {
    judulLayar("SEWA MOTOR / Buat transaksi baru");
    if (jumlahTransaksi >= 100) { cout << "  Transaksi penuh.\n"; return; }
    for (int i = 0; i < jumlahMotor; i++) {
        if (statusMotor[i] == 1) {
            cout << "  " << i + 1 << ". " << left << setw(20) << namaMotor[i]
                 << rupiah(tarifMotor[i]) << "/hari\n";
        }
    }
    int nomor = bacaAngka("  Nomor motor : ");
    if (nomor < 1 || nomor > jumlahMotor) { cout << "  Motor tidak ditemukan.\n"; return; }
    int m = nomor - 1;
    if (statusMotor[m] == 0) { cout << "  Ditolak: motor sedang disewa.\n"; return; }
    if (statusMotor[m] == 2) { cout << "  Ditolak: motor sedang diservis.\n"; return; }
    string penyewa = bacaTeks("  Nama penyewa : ");
    if (penyewa == "") { cout << "  Nama penyewa tidak boleh kosong.\n"; return; }
    int tgl = bacaAngka("  Tanggal mulai (1-31) : ");
    int bln = bacaAngka("  Bulan (1-12) : ");
    int thn = bacaAngka("  Tahun (2026-2100) : ");
    if (bln < 1 || bln > 12 || thn < 2026 || thn > 2100 ||
        tgl < 1 || tgl > hariDalamBulan(bln, thn)) {
        cout << "  Tanggal tidak valid.\n";
        return;
    }
    int lama = bacaAngka("  Lama sewa (hari, 1-365) : ");
    if (lama < 1 || lama > 365) { cout << "  Lama sewa tidak valid.\n"; return; }
    buatTransaksi(m, penyewa, tgl, bln, thn, lama);
    int i = jumlahTransaksi - 1;
    garis('-');
    cout << "  STRUK SEWA #" << i + 1 << "\n";
    cout << "  Motor   : " << namaMotor[m] << " (" << platMotor[m] << ")\n";
    cout << "  Penyewa : " << penyewa << "\n";
    cout << "  Mulai   : " << tanggalPanjang(tgl, bln, thn) << "\n";
    cout << "  Kembali : " << tanggalPanjang(tglKembali[i], blnKembali[i], thnKembali[i]) << "\n";
    cout << "  Lama    : " << lama << " hari\n";
    cout << "  TOTAL   : " << rupiah(totalBayar[i]) << "\n";
    garis('-');
}

void kembalikanMotor() {
    judulLayar("PENGEMBALIAN / Selesaikan transaksi");
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) {
            cout << "  #" << i + 1 << " " << namaPenyewa[i] << " (" << namaMotor[motorDisewa[i]]
                 << ", " << lamaSewa[i] << " hari)\n";
        }
    }
    int nomor = bacaAngka("  Nomor transaksi : ");
    if (nomor < 1 || nomor > jumlahTransaksi) { cout << "  Transaksi tidak ditemukan.\n"; return; }
    int i = nomor - 1;
    if (!masihAktif[i]) { cout << "  Ditolak: transaksi sudah selesai.\n"; return; }
    int lama = bacaAngka("  Lama aktual pemakaian (hari) : ");
    if (lama < 1 || lama > 3650) { cout << "  Lama aktual tidak valid.\n"; return; }
    int telat = lama - lamaSewa[i];
    if (telat < 0) telat = 0;
    lamaAktual[i] = lama;
    denda[i] = telat * 25000;
    masihAktif[i] = false;
    statusMotor[motorDisewa[i]] = 1;
    garis('-');
    cout << "  STRUK KEMBALI #" << nomor << " : " << namaMotor[motorDisewa[i]]
         << " dari " << namaPenyewa[i] << "\n";
    cout << "  Telat : " << telat << " hari\n" << "  Denda : " << rupiah(denda[i]) << "\n";
    garis('-');
}

void tambahMotor() {
    judulLayar("TAMBAH MOTOR");
    if (jumlahMotor >= 50) { cout << "  Data motor penuh.\n"; return; }
    string nama = bacaTeks("  Nama motor : ");
    if (nama == "") { cout << "  Nama tidak boleh kosong.\n"; return; }
    string plat = bacaTeks("  Plat nomor : ");
    if (plat == "") { cout << "  Plat tidak boleh kosong.\n"; return; }
    for (int i = 0; i < jumlahMotor; i++) {
        if (hurufKecil(platMotor[i]) == hurufKecil(plat)) {
            cout << "  Ditolak: plat sudah terdaftar.\n";
            return;
        }
    }
    int tarif = bacaAngka("  Tarif per hari (1-1000000) : ");
    if (tarif <= 0 || tarif > 1000000) { cout << "  Tarif tidak valid.\n"; return; }
    tambahDataMotor(nama, plat, tarif);
    cout << "  Motor tersimpan dengan nomor " << jumlahMotor << ".\n";
}

void tampilLaporan() {
    int aktif = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (masihAktif[i]) aktif++;
    }
    judulLayar("LAPORAN");
    cout << "  Motor tersedia    : " << hitungStatus(1) << "\n";
    cout << "  Motor disewa      : " << hitungStatus(0) << "\n";
    cout << "  Motor servis      : " << hitungStatus(2) << "\n";
    cout << "  Transaksi aktif   : " << aktif << "\n";
    cout << "  Transaksi selesai : " << jumlahTransaksi - aktif << "\n";
    cout << "  Total pemasukan   : " << rupiah(hitungPemasukan()) << "\n";
    garis('-');
    cout << "  RIWAYAT TRANSAKSI\n";
    if (jumlahTransaksi == 0) cout << "  Belum ada transaksi.\n";
    for (int i = 0; i < jumlahTransaksi; i++) {
        cout << "  #" << left << setw(4) << i + 1 << setw(16) << namaPenyewa[i]
             << "motor " << setw(4) << motorDisewa[i] + 1
             << setw(10) << to_string(lamaSewa[i]) + " hari"
             << setw(13) << rupiah(totalBayar[i])
             << "denda " << setw(11) << rupiah(denda[i]);
        if (masihAktif[i]) cout << "Aktif\n";
        else cout << "Selesai\n";
    }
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
        if (pilihan >= 6 && pilihan <= 9) bacaTeks("  Tekan Enter untuk lanjut...");
    } while (pilihan != 0);
    return 0;
}
