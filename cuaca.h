#ifndef CUACA_H
#define CUACA_H

#include <string>
using namespace std;

// Tipe pointer untuk node Parent (Kota) dan Child (DataCuaca)
typedef struct Kota* adrKota;
typedef struct DataCuaca* adrCuaca;

// Struktur node Child: menyimpan satu catatan data cuaca
struct DataCuaca {
    string tanggal;     // Format YYYY-MM-DD
    string kondisi;     // Cerah / Berawan / Hujan / Badai
    float suhu;         // Dalam derajat Celcius
    int kelembapan;     // Dalam persen (0-100)
    adrCuaca next;      // Pointer ke data cuaca berikutnya
};

// Struktur node Parent: menyimpan data kota dan pointer ke child pertama
struct Kota {
    string namaKota;    // Nama kota (unik)
    string provinsi;    // Nama provinsi
    adrKota next;       // Pointer ke kota berikutnya
    adrCuaca firstChild;// Pointer ke data cuaca pertama milik kota ini
};

// Struktur List utama untuk menampung daftar Parent (Kota)
struct ListKota {
    adrKota first;
};

// --- Operasi Dasar Inisialisasi & Alokasi ---
void createList(ListKota &L);
adrKota alokasiKota(string namaKota, string provinsi);
adrCuaca alokasiCuaca(string tanggal, string kondisi, float suhu, int kelembapan);
string toLowerStr(string teks);

// --- Operasi Pencarian ---
adrKota cariKota(ListKota L, string namaKota);
adrCuaca cariDataCuaca(adrKota K, string tanggal);

// --- Operasi Penambahan (Insert Last) ---
bool tambahKota(ListKota &L, string namaKota, string provinsi);
bool tambahDataCuaca(ListKota &L, string namaKota, string tanggal, string kondisi, float suhu, int kelembapan);

// --- Operasi Penghapusan (Dealokasi Memori) ---
void hapusSemuaChild(adrKota K);
bool hapusKota(ListKota &L, string namaKota);
bool hapusDataCuaca(ListKota &L, string namaKota, string tanggal);
void hapusSemuaData(ListKota &L);

// --- Operasi Tampilan ---
void tampilkanDaftarKota(ListKota L);
void tampilkanDetailKota(adrKota K);
void tampilkanSemuaData(ListKota L);

// --- Operasi Analitik Cuaca ---
void hitungRataRataKota(ListKota L, string namaKota);
void cariSuhuEkstrem(ListKota L);
void filterKondisiCuaca(ListKota L, string kondisiTarget);

#endif
