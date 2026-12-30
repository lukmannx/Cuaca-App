#ifndef CUACA_H
#define CUACA_H

#include <string>
using namespace std;

typedef struct Kota* adrKota;
typedef struct DataCuaca* adrCuaca;

struct DataCuaca {
    string tanggal;
    string kondisi;
    float suhu;
    int kelembapan;
    adrCuaca next;
};

struct Kota {
    string namaKota;
    string provinsi;
    adrKota next;
    adrCuaca firstChild;
};

struct ListKota {
    adrKota first;
};

void createList(ListKota &L);
adrKota alokasiKota(string namaKota, string provinsi);
adrCuaca alokasiCuaca(string tanggal, string kondisi, float suhu, int kelembapan);
string toLowerStr(string teks);
adrKota cariKota(ListKota L, string namaKota);
adrCuaca cariDataCuaca(adrKota K, string tanggal);
bool tambahKota(ListKota &L, string namaKota, string provinsi);
bool tambahDataCuaca(ListKota &L, string namaKota, string tanggal, string kondisi, float suhu, int kelembapan);
void hapusSemuaChild(adrKota K);
bool hapusKota(ListKota &L, string namaKota);
bool hapusDataCuaca(ListKota &L, string namaKota, string tanggal);
void hapusSemuaData(ListKota &L);
void tampilkanDaftarKota(ListKota L);
void tampilkanDetailKota(adrKota K);
void tampilkanSemuaData(ListKota L);
void hitungRataRataKota(ListKota L, string namaKota);
void cariSuhuEkstrem(ListKota L);
void filterKondisiCuaca(ListKota L, string kondisiTarget);

#endif
