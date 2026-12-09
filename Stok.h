#ifndef STOK_H_INCLUDED
#define STOK_H_INCLUDED
#include <iostream>

using namespace std;

struct Barang {
    string idBarang;
    string nama;
    int stok;
};

typedef struct elmBarang *adrBarang;

struct elmBarang {
    Barang info;
    adrBarang next;
};

struct listBarang {
    adrBarang first;
};

struct Rak {
    int nomorRak;
    int kapasitas;
};

typedef struct elmRak *adrRak;

struct elmRak {
    Rak info;
    adrRak next;
    Barang listBarang;
};

struct listRak {
    adrRak first;
};

#endif // STOK_H_INCLUDED
