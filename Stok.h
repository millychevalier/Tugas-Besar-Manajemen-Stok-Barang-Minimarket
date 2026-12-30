#ifndef STOK_H_INCLUDED
#define STOK_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Barang {
    string nama;
    string kategori;
    int stok;
    Barang* next;
};

struct Rak {
    string namaRak;
    int kapasitas;
    Barang* firstBarang;
    Rak* next;
};

typedef Barang* adrBarang;
typedef Rak* adrRak;

adrRak createRak(string namaRak, int kapasitas);
void addRak(adrRak &firstRak, adrRak p);
adrRak findRak(adrRak firstRak, string namaRak);
void deleteRak(adrRak &firstRak, string namaRak);
int hitungIsiRak(adrRak q);
int sisaKapasitasRak(adrRak q);
void printKapasitasRak(adrRak q);
void printSemuaRak(adrRak firstRak);

void beliBarang(adrRak firstRak, string namaBarang, int jumlah);
adrBarang createBarang(string nama, string kategori, int stok);
void addBarang(adrBarang &p, adrRak &q);
void deleteBarang(adrRak &q, string namaBarang);
adrBarang findBarang(adrRak q, string namaBarang);
void printSemuaBarang(adrRak firstRak);
void printBarangByKategori(adrRak firstRak, string kategori);
int totalStokKeseluruhan(adrRak firstRak);
int totalStokSatuBarang(adrRak firstRak, string namaBarang);
int totalStokSatuKategori(adrRak firstRak, string kategori);

#endif
