#include "cuaca.h"
#include <iostream>
#include <iomanip>
#include <cctype>

// Menginisialisasi list kota dalam keadaan kosong
void createList(ListKota &L) {
    L.first = nullptr;
}

// Mengubah string menjadi huruf kecil untuk pencocokan case-insensitive
string toLowerStr(string teks) {
    for (size_t i = 0; i < teks.length(); i++) {
        teks[i] = static_cast<char>(tolower(static_cast<unsigned char>(teks[i])));
    }
    return teks;
}

// Membuat node Parent (Kota) baru di heap
adrKota alokasiKota(string namaKota, string provinsi) {
    adrKota P = new Kota;
    P->namaKota = namaKota;
    P->provinsi = provinsi;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

// Membuat node Child (DataCuaca) baru di heap
adrCuaca alokasiCuaca(string tanggal, string kondisi, float suhu, int kelembapan) {
    adrCuaca C = new DataCuaca;
    C->tanggal = tanggal;
    C->kondisi = kondisi;
    C->suhu = suhu;
    C->kelembapan = kelembapan;
    C->next = nullptr;
    return C;
}

// Mencari node Kota berdasarkan nama (case-insensitive)
adrKota cariKota(ListKota L, string namaKota) {
    string target = toLowerStr(namaKota);
    adrKota P = L.first;
    while (P != nullptr) {
        if (toLowerStr(P->namaKota) == target) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

// Mencari node DataCuaca di dalam suatu Kota berdasarkan tanggal
adrCuaca cariDataCuaca(adrKota K, string tanggal) {
    if (K == nullptr) {
        return nullptr;
    }
    adrCuaca C = K->firstChild;
    while (C != nullptr) {
        if (C->tanggal == tanggal) {
            return C;
        }
        C = C->next;
    }
    return nullptr;
}

// Menambahkan Kota baru di akhir list (Insert Last Parent)
// Mengembalikan false jika nama kota sudah terdaftar
bool tambahKota(ListKota &L, string namaKota, string provinsi) {
    if (cariKota(L, namaKota) != nullptr) {
        return false; // Tolak duplikat nama kota
    }

    adrKota baru = alokasiKota(namaKota, provinsi);
    if (L.first == nullptr) {
        L.first = baru;
    } else {
        adrKota P = L.first;
        while (P->next != nullptr) {
            P = P->next;
        }
        P->next = baru;
    }
    return true;
}

// Menambahkan DataCuaca baru ke Kota tertentu di akhir list child (Insert Last Child)
bool tambahDataCuaca(ListKota &L, string namaKota, string tanggal, string kondisi, float suhu, int kelembapan) {
    adrKota K = cariKota(L, namaKota);
    if (K == nullptr) {
        return false; // Kota tidak ditemukan
    }
    if (cariDataCuaca(K, tanggal) != nullptr) {
        return false; // Data cuaca pada tanggal tersebut sudah ada di kota ini
    }

    adrCuaca baru = alokasiCuaca(tanggal, kondisi, suhu, kelembapan);
    if (K->firstChild == nullptr) {
        K->firstChild = baru;
    } else {
        adrCuaca C = K->firstChild;
        while (C->next != nullptr) {
            C = C->next;
        }
        C->next = baru;
    }
    return true;
}

// Menghapus seluruh node Child milik sebuah Kota untuk mencegah memory leak
void hapusSemuaChild(adrKota K) {
    if (K == nullptr) {
        return;
    }
    adrCuaca C = K->firstChild;
    while (C != nullptr) {
        adrCuaca temp = C;
        C = C->next;
        delete temp;
    }
    K->firstChild = nullptr;
}

// Menghapus Kota beserta seluruh data cuacanya (Delete Parent & All Children)
bool hapusKota(ListKota &L, string namaKota) {
    if (L.first == nullptr) {
        return false;
    }

    string target = toLowerStr(namaKota);
    adrKota P = L.first;
    adrKota prev = nullptr;

    while (P != nullptr && toLowerStr(P->namaKota) != target) {
        prev = P;
        P = P->next;
    }

    if (P == nullptr) {
        return false; // Kota tidak ditemukan
    }

    // Wajib hapus semua child terlebih dahulu sebelum menghapus parent
    hapusSemuaChild(P);

    if (prev == nullptr) {
        L.first = P->next; // Node yang dihapus berada di awal list
    } else {
        prev->next = P->next; // Node berada di tengah atau akhir list
    }

    delete P;
    return true;
}

// Menghapus satu DataCuaca tertentu dari suatu Kota berdasarkan tanggal (Delete Child)
bool hapusDataCuaca(ListKota &L, string namaKota, string tanggal) {
    adrKota K = cariKota(L, namaKota);
    if (K == nullptr || K->firstChild == nullptr) {
        return false;
    }

    adrCuaca C = K->firstChild;
    adrCuaca prev = nullptr;

    while (C != nullptr && C->tanggal != tanggal) {
        prev = C;
        C = C->next;
    }

    if (C == nullptr) {
        return false; // Tanggal tidak ditemukan pada kota tersebut
    }

    if (prev == nullptr) {
        K->firstChild = C->next; // Child pertama yang dihapus
    } else {
        prev->next = C->next; // Child di tengah atau akhir
    }

    delete C;
    return true;
}

// Membersihkan seluruh memori Multi-Linked List sebelum program keluar
void hapusSemuaData(ListKota &L) {
    adrKota P = L.first;
    while (P != nullptr) {
        adrKota temp = P;
        P = P->next;
        hapusSemuaChild(temp);
        delete temp;
    }
    L.first = nullptr;
}

// Menampilkan daftar seluruh Kota (Parent) saja beserta jumlah catatan cuacanya
void tampilkanDaftarKota(ListKota L) {
    if (L.first == nullptr) {
        cout << "\n[!] Daftar kota masih kosong.\n";
        return;
    }

    cout << "\n================ DAFTAR KOTA (PARENT) ================\n";
    cout << left
         << setw(4) << "No"
         << setw(18) << "Nama Kota"
         << setw(20) << "Provinsi"
         << setw(18) << "Jumlah Data Cuaca" << "\n";
    cout << "------------------------------------------------------\n";

    adrKota P = L.first;
    int no = 1;
    while (P != nullptr) {
        int jumlahCuaca = 0;
        adrCuaca C = P->firstChild;
        while (C != nullptr) {
            jumlahCuaca++;
            C = C->next;
        }

        cout << left
             << setw(4) << no
             << setw(18) << P->namaKota
             << setw(20) << P->provinsi
             << jumlahCuaca << " catatan\n";
        P = P->next;
        no++;
    }
    cout << "------------------------------------------------------\n";
    cout << "Total Kota Terdaftar: " << (no - 1) << "\n";
}

// Menampilkan detail satu Kota beserta tabel riwayat cuacanya
void tampilkanDetailKota(adrKota K) {
    if (K == nullptr) {
        cout << "[!] Data kota tidak ditemukan.\n";
        return;
    }

    cout << "=================================================================\n";
    cout << "Kota     : " << K->namaKota << " (" << K->provinsi << ")\n";
    cout << "=================================================================\n";

    if (K->firstChild == nullptr) {
        cout << "  (Belum ada catatan data cuaca untuk kota ini)\n\n";
        return;
    }

    cout << "  " << left
         << setw(4) << "No"
         << setw(14) << "Tanggal"
         << setw(14) << "Kondisi"
         << setw(12) << "Suhu (C)"
         << setw(14) << "Kelembapan" << "\n";
    cout << "  -------------------------------------------------------------\n";

    adrCuaca C = K->firstChild;
    int no = 1;
    while (C != nullptr) {
        cout << "  " << left
             << setw(4) << no
             << setw(14) << C->tanggal
             << setw(14) << C->kondisi
             << setw(12) << fixed << setprecision(1) << C->suhu
             << C->kelembapan << " %\n";
        C = C->next;
        no++;
    }
    cout << "\n";
}

// Menampilkan seluruh Kota dan daftar data cuacanya
void tampilkanSemuaData(ListKota L) {
    if (L.first == nullptr) {
        cout << "\n[!] Daftar kota masih kosong.\n";
        return;
    }

    cout << "\n================ DAFTAR KOTA & PRAKIRAAN CUACA ================\n\n";
    adrKota P = L.first;
    int jumlahKota = 0;
    while (P != nullptr) {
        tampilkanDetailKota(P);
        P = P->next;
        jumlahKota++;
    }
    cout << "Total Kota Terdaftar: " << jumlahKota << "\n";
}

// Menghitung rata-rata suhu dan kelembapan dari kota yang dipilih
void hitungRataRataKota(ListKota L, string namaKota) {
    adrKota K = cariKota(L, namaKota);
    if (K == nullptr) {
        cout << "[!] Kota \"" << namaKota << "\" tidak ditemukan.\n";
        return;
    }

    if (K->firstChild == nullptr) {
        cout << "[!] Kota " << K->namaKota << " belum memiliki data cuaca.\n";
        return;
    }

    float totalSuhu = 0.0f;
    int totalKelembapan = 0;
    int jumlahData = 0;

    adrCuaca C = K->firstChild;
    while (C != nullptr) {
        totalSuhu += C->suhu;
        totalKelembapan += C->kelembapan;
        jumlahData++;
        C = C->next;
    }

    float rataSuhu = totalSuhu / jumlahData;
    float rataKelembapan = static_cast<float>(totalKelembapan) / jumlahData;

    cout << "\n--- Statistik Cuaca Kota " << K->namaKota << " ---\n";
    cout << "Jumlah Catatan      : " << jumlahData << " hari\n";
    cout << fixed << setprecision(1);
    cout << "Rata-rata Suhu      : " << rataSuhu << " C\n";
    cout << "Rata-rata Kelembapan: " << rataKelembapan << " %\n";
}

// Mencari dan menampilkan catatan cuaca dengan suhu tertinggi dan terendah dari seluruh kota
void cariSuhuEkstrem(ListKota L) {
    if (L.first == nullptr) {
        cout << "[!] Daftar kota masih kosong.\n";
        return;
    }

    bool adaData = false;
    adrKota kotaMax = nullptr, kotaMin = nullptr;
    adrCuaca cuacaMax = nullptr, cuacaMin = nullptr;

    adrKota P = L.first;
    while (P != nullptr) {
        adrCuaca C = P->firstChild;
        while (C != nullptr) {
            if (!adaData) {
                adaData = true;
                kotaMax = P;
                cuacaMax = C;
                kotaMin = P;
                cuacaMin = C;
            } else {
                if (C->suhu > cuacaMax->suhu) {
                    kotaMax = P;
                    cuacaMax = C;
                }
                if (C->suhu < cuacaMin->suhu) {
                    kotaMin = P;
                    cuacaMin = C;
                }
            }
            C = C->next;
        }
        P = P->next;
    }

    if (!adaData) {
        cout << "[!] Belum ada data cuaca yang tercatat di kota mana pun.\n";
        return;
    }

    cout << "\n--- Catatan Suhu Ekstrem Seluruh Kota ---\n";
    cout << fixed << setprecision(1);
    cout << "Suhu Tertinggi : " << cuacaMax->suhu << " C\n";
    cout << "  -> Kota      : " << kotaMax->namaKota << " (" << kotaMax->provinsi << ")\n";
    cout << "  -> Tanggal   : " << cuacaMax->tanggal << " | Kondisi: " << cuacaMax->kondisi
         << " | Kelembapan: " << cuacaMax->kelembapan << "%\n\n";

    cout << "Suhu Terendah  : " << cuacaMin->suhu << " C\n";
    cout << "  -> Kota      : " << kotaMin->namaKota << " (" << kotaMin->provinsi << ")\n";
    cout << "  -> Tanggal   : " << cuacaMin->tanggal << " | Kondisi: " << cuacaMin->kondisi
         << " | Kelembapan: " << cuacaMin->kelembapan << "%\n";
}

// Memfilter dan menampilkan semua kota yang memiliki kondisi cuaca tertentu
void filterKondisiCuaca(ListKota L, string kondisiTarget) {
    if (L.first == nullptr) {
        cout << "[!] Daftar kota masih kosong.\n";
        return;
    }

    string target = toLowerStr(kondisiTarget);
    bool ditemukan = false;

    cout << "\n--- Hasil Filter Kondisi Cuaca: \"" << kondisiTarget << "\" ---\n";
    cout << left
         << setw(16) << "Kota"
         << setw(18) << "Provinsi"
         << setw(14) << "Tanggal"
         << setw(12) << "Suhu (C)"
         << setw(12) << "Kelembapan" << "\n";
    cout << "------------------------------------------------------------------------\n";

    adrKota P = L.first;
    while (P != nullptr) {
        adrCuaca C = P->firstChild;
        while (C != nullptr) {
            if (toLowerStr(C->kondisi) == target) {
                ditemukan = true;
                cout << left
                     << setw(16) << P->namaKota
                     << setw(18) << P->provinsi
                     << setw(14) << C->tanggal
                     << setw(12) << fixed << setprecision(1) << C->suhu
                     << C->kelembapan << " %\n";
            }
            C = C->next;
        }
        P = P->next;
    }

    if (!ditemukan) {
        cout << "[!] Tidak ada catatan cuaca dengan kondisi \"" << kondisiTarget << "\".\n";
    }
}
