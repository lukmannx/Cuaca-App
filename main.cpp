#include "cuaca.h"
#include <iostream>
#include <iomanip>
#include <limits>

// Membersihkan sisa karakter di buffer input setelah penggunaan cin >>
void bersihkanBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Membaca input bilangan bulat dengan validasi agar tidak terjadi infinite loop
int bacaInt(string prompt) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            bersihkanBuffer(); // Buang newline agar getline berikutnya aman
            return nilai;
        }
        cout << "[!] Input tidak valid. Masukkan angka yang benar.\n";
        bersihkanBuffer();
    }
}

// Membaca input bilangan desimal (float) dengan validasi
float bacaFloat(string prompt) {
    float nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            bersihkanBuffer(); // Buang newline agar getline berikutnya aman
            return nilai;
        }
        cout << "[!] Input tidak valid. Masukkan angka desimal yang benar.\n";
        bersihkanBuffer();
    }
}

// Membaca teks satu baris dan memastikan tidak kosong
string bacaStringNonKosong(string prompt) {
    string teks;
    while (true) {
        cout << prompt;
        getline(cin, teks);
        if (!teks.empty()) {
            return teks;
        }
        cout << "[!] Input tidak boleh kosong.\n";
    }
}

// Memvalidasi format dasar tanggal YYYY-MM-DD
bool isFormatTanggalValid(string tgl) {
    if (tgl.length() != 10 || tgl[4] != '-' || tgl[7] != '-') {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (tgl[i] < '0' || tgl[i] > '9') {
            return false;
        }
    }
    return true;
}

// Memilih kondisi cuaca melalui menu angka agar konsisten
string pilihKondisiCuaca() {
    while (true) {
        cout << "Pilih Kondisi Cuaca:\n";
        cout << "  1. Cerah\n";
        cout << "  2. Berawan\n";
        cout << "  3. Hujan\n";
        cout << "  4. Badai\n";
        int pilih = bacaInt("Pilihan (1-4): ");
        switch (pilih) {
            case 1: return "Cerah";
            case 2: return "Berawan";
            case 3: return "Hujan";
            case 4: return "Badai";
            default: cout << "[!] Pilihan harus antara 1 sampai 4.\n";
        }
    }
}

// Mengisi data awal (dummy) otomatis saat program dimulai
void initDummyData(ListKota &L) {
    tambahKota(L, "Bandung", "Jawa Barat");
    tambahDataCuaca(L, "Bandung", "2026-12-14", "Berawan", 23.5f, 78);
    tambahDataCuaca(L, "Bandung", "2026-12-15", "Hujan", 20.0f, 90);
    tambahDataCuaca(L, "Bandung", "2026-12-16", "Cerah", 25.2f, 68);
    tambahDataCuaca(L, "Bandung", "2026-12-17", "Hujan", 21.4f, 88);
    tambahDataCuaca(L, "Bandung", "2026-12-18", "Berawan", 24.0f, 75);

    tambahKota(L, "Jakarta", "DKI Jakarta");
    tambahDataCuaca(L, "Jakarta", "2026-12-14", "Cerah", 33.4f, 65);
    tambahDataCuaca(L, "Jakarta", "2026-12-15", "Badai", 27.8f, 88);
    tambahDataCuaca(L, "Jakarta", "2026-12-16", "Berawan", 31.0f, 72);
    tambahDataCuaca(L, "Jakarta", "2026-12-17", "Cerah", 34.2f, 61);
    tambahDataCuaca(L, "Jakarta", "2026-12-18", "Hujan", 29.1f, 84);

    tambahKota(L, "Surabaya", "Jawa Timur");
    tambahDataCuaca(L, "Surabaya", "2026-12-14", "Cerah", 35.1f, 60);
    tambahDataCuaca(L, "Surabaya", "2026-12-15", "Cerah", 34.6f, 62);
    tambahDataCuaca(L, "Surabaya", "2026-12-16", "Hujan", 28.4f, 85);
    tambahDataCuaca(L, "Surabaya", "2026-12-17", "Berawan", 32.0f, 70);
    tambahDataCuaca(L, "Surabaya", "2026-12-18", "Badai", 27.5f, 89);
}

// Submenu untuk fitur Analitik Cuaca (Menu 9)
void menuAnalitikCuaca(ListKota L) {
    int subPilihan;
    do {
        cout << "\n--- MENU ANALITIK CUACA ---\n";
        cout << "1. Hitung Rata-rata Suhu & Kelembapan Kota\n";
        cout << "2. Cari Suhu Tertinggi & Terendah Seluruh Kota\n";
        cout << "3. Filter Kota Berdasarkan Kondisi Cuaca\n";
        cout << "0. Kembali ke Menu Utama\n";
        subPilihan = bacaInt("Pilih analitik (0-3): ");

        switch (subPilihan) {
            case 1: {
                string namaKota = bacaStringNonKosong("Masukkan nama kota: ");
                hitungRataRataKota(L, namaKota);
                break;
            }
            case 2:
                cariSuhuEkstrem(L);
                break;
            case 3: {
                string kondisi = pilihKondisiCuaca();
                filterKondisiCuaca(L, kondisi);
                break;
            }
            case 0:
                break;
            default:
                cout << "[!] Pilihan tidak valid.\n";
        }
    } while (subPilihan != 0);
}

void tampilkanMenuUtama() {
    cout << "\n====================================================\n";
    cout << "    APLIKASI MANAJEMEN & PRAKIRAAN CUACA (MLL)      \n";
    cout << "====================================================\n";
    cout << "1. Tambah Kota\n";
    cout << "2. Tambah Data Cuaca ke Kota\n";
    cout << "3. Hapus Kota beserta Seluruh Data Cuacanya\n";
    cout << "4. Hapus Data Cuaca Tertentu (berdasarkan Tanggal)\n";
    cout << "5. Tampilkan Daftar Kota (Parent)\n";
    cout << "6. Tampilkan Semua Kota & Data Cuaca\n";
    cout << "7. Cari Kota & Detail Riwayat Cuaca\n";
    cout << "8. Cari Data Cuaca Tertentu (Kota & Tanggal)\n";
    cout << "9. Analitik Cuaca\n";
    cout << "10. Keluar Program\n";
    cout << "====================================================\n";
}

int main() {
    ListKota daftarKota;
    createList(daftarKota);

    // Inisialisasi data dummy otomatis
    initDummyData(daftarKota);
    cout << "[INFO] Data awal (dummy) berhasil dimuat: 3 kota (Bandung, Jakarta, Surabaya), masing-masing 5 data cuaca.\n";

    int pilihan;
    do {
        tampilkanMenuUtama();
        pilihan = bacaInt("Pilih menu (1-10): ");

        switch (pilihan) {
            case 1: {
                cout << "\n--- TAMBAH KOTA BARU ---\n";
                string namaKota = bacaStringNonKosong("Nama Kota    : ");
                string provinsi = bacaStringNonKosong("Nama Provinsi: ");

                if (tambahKota(daftarKota, namaKota, provinsi)) {
                    cout << "[OK] Kota \"" << namaKota << "\" berhasil ditambahkan.\n";
                } else {
                    cout << "[!] Gagal: Kota \"" << namaKota << "\" sudah terdaftar!\n";
                }
                break;
            }
            case 2: {
                cout << "\n--- TAMBAH DATA CUACA ---\n";
                string namaKota = bacaStringNonKosong("Masukkan Nama Kota Tujuan: ");
                adrKota kotaTujuan = cariKota(daftarKota, namaKota);
                if (kotaTujuan == nullptr) {
                    cout << "[!] Kota \"" << namaKota << "\" tidak ditemukan.\n";
                    break;
                }

                string tanggal;
                while (true) {
                    tanggal = bacaStringNonKosong("Tanggal (YYYY-MM-DD)    : ");
                    if (isFormatTanggalValid(tanggal)) {
                        break;
                    }
                    cout << "[!] Format tanggal salah. Gunakan format YYYY-MM-DD (contoh: 2026-12-16).\n";
                }

                if (cariDataCuaca(kotaTujuan, tanggal) != nullptr) {
                    cout << "[!] Gagal: Data cuaca pada tanggal " << tanggal
                         << " sudah ada di kota " << kotaTujuan->namaKota << ".\n";
                    break;
                }

                string kondisi = pilihKondisiCuaca();
                float suhu = bacaFloat("Suhu (Celcius)          : ");

                int kelembapan;
                while (true) {
                    kelembapan = bacaInt("Kelembapan (0-100 %)    : ");
                    if (kelembapan >= 0 && kelembapan <= 100) {
                        break;
                    }
                    cout << "[!] Kelembapan harus bernilai antara 0 hingga 100.\n";
                }

                if (tambahDataCuaca(daftarKota, kotaTujuan->namaKota, tanggal, kondisi, suhu, kelembapan)) {
                    cout << "[OK] Data cuaca untuk " << kotaTujuan->namaKota
                         << " (" << tanggal << ") berhasil ditambahkan.\n";
                } else {
                    cout << "[!] Gagal menambahkan data cuaca.\n";
                }
                break;
            }
            case 3: {
                cout << "\n--- HAPUS KOTA ---\n";
                string namaKota = bacaStringNonKosong("Masukkan Nama Kota yang akan dihapus: ");
                if (hapusKota(daftarKota, namaKota)) {
                    cout << "[OK] Kota \"" << namaKota << "\" beserta seluruh data cuacanya berhasil dihapus.\n";
                } else {
                    cout << "[!] Kota \"" << namaKota << "\" tidak ditemukan.\n";
                }
                break;
            }
            case 4: {
                cout << "\n--- HAPUS DATA CUACA ---\n";
                string namaKota = bacaStringNonKosong("Masukkan Nama Kota          : ");
                if (cariKota(daftarKota, namaKota) == nullptr) {
                    cout << "[!] Kota \"" << namaKota << "\" tidak ditemukan.\n";
                    break;
                }
                string tanggal = bacaStringNonKosong("Tanggal yang dihapus (YYYY-MM-DD): ");
                if (hapusDataCuaca(daftarKota, namaKota, tanggal)) {
                    cout << "[OK] Data cuaca tanggal " << tanggal << " di kota \"" << namaKota << "\" berhasil dihapus.\n";
                } else {
                    cout << "[!] Data cuaca tanggal " << tanggal << " tidak ditemukan di kota \"" << namaKota << "\".\n";
                }
                break;
            }
            case 5:
                tampilkanDaftarKota(daftarKota);
                break;
            case 6:
                tampilkanSemuaData(daftarKota);
                break;
            case 7: {
                cout << "\n--- CARI KOTA ---\n";
                string namaKota = bacaStringNonKosong("Masukkan Nama Kota yang dicari: ");
                adrKota K = cariKota(daftarKota, namaKota);
                cout << "\n";
                tampilkanDetailKota(K);
                break;
            }
            case 8: {
                cout << "\n--- CARI DATA CUACA TERTENTU ---\n";
                string namaKota = bacaStringNonKosong("Masukkan Nama Kota          : ");
                adrKota K = cariKota(daftarKota, namaKota);
                if (K == nullptr) {
                    cout << "[!] Kota \"" << namaKota << "\" tidak ditemukan.\n";
                    break;
                }
                string tanggal = bacaStringNonKosong("Tanggal yang dicari (YYYY-MM-DD): ");
                adrCuaca C = cariDataCuaca(K, tanggal);
                if (C == nullptr) {
                    cout << "[!] Data cuaca tanggal " << tanggal
                         << " tidak ditemukan di kota " << K->namaKota << ".\n";
                } else {
                    cout << "\n--- Hasil Pencarian Data Cuaca ---\n";
                    cout << "Kota       : " << K->namaKota << " (" << K->provinsi << ")\n";
                    cout << "Tanggal    : " << C->tanggal << "\n";
                    cout << "Kondisi    : " << C->kondisi << "\n";
                    cout << fixed << setprecision(1);
                    cout << "Suhu       : " << C->suhu << " C\n";
                    cout << "Kelembapan : " << C->kelembapan << " %\n";
                }
                break;
            }
            case 9:
                menuAnalitikCuaca(daftarKota);
                break;
            case 10:
                hapusSemuaData(daftarKota);
                cout << "\n[OK] Seluruh memori telah dibersihkan. Terima kasih telah menggunakan aplikasi ini!\n";
                break;
            default:
                cout << "[!] Pilihan menu tidak valid. Silakan pilih 1-10.\n";
        }
    } while (pilihan != 10);

    return 0;
}
