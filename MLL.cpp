#include "Stok.h"

adrBarang createBarang(string nama, string kategori, int stok) {
    adrBarang p = new Barang;
    p->nama = nama;
    p->kategori = kategori;
    p->stok = stok;
    p->next = NULL;
    return p;
}

void addBarang(adrBarang &p, adrRak &q) {
    if (q == NULL || p == NULL) {
        return;
    }
    if (q->firstBarang == NULL) {
        q->firstBarang = p;
    } else {
        adrBarang curr = q->firstBarang;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = p;
    }
}

void deleteBarang(adrRak &q, string namaBarang) {
    if (q == NULL || q->firstBarang == NULL) {
        return;
    }
    adrBarang curr = q->firstBarang;
    adrBarang prev = NULL;

    while (curr != NULL && curr->nama != namaBarang) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        cout << "Barang tidak ditemukan" << endl;
        return;
    }

    if (prev == NULL) {
        q->firstBarang = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    cout << "Barang berhasil dihapus" << endl;
}

adrBarang findBarang(adrRak q, string namaBarang) {
    if (q == NULL) {
        return NULL;
    }
    adrBarang curr = q->firstBarang;
    while (curr != NULL) {
        if (curr->nama == namaBarang) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void printSemuaBarang(adrRak firstRak) {
    adrRak r = firstRak;
    while (r != NULL) {
        cout << "Rak: " << r->namaRak << endl;
        adrBarang b = r->firstBarang;
        if (b == NULL) {
            cout << "  Kosong" << endl;
        }
        while (b != NULL) {
            cout << "  - " << b->nama << " | Kategori: " << b->kategori << " | Stok: " << b->stok << endl;
            b = b->next;
        }
        r = r->next;
    }
}

void printBarangByKategori(adrRak firstRak, string kategori) {
    adrRak r = firstRak;
    bool found = false;
    while (r != NULL) {
        adrBarang b = r->firstBarang;
        while (b != NULL) {
            if (b->kategori == kategori) {
                cout << "Rak: " << r->namaRak << " | " << b->nama << " | Stok: " << b->stok << endl;
                found = true;
            }
            b = b->next;
        }
        r = r->next;
    }
    if (!found) {
        cout << "Barang dengan kategori tersebut tidak ada" << endl;
    }
}

int totalStokKeseluruhan(adrRak firstRak) {
    int total = 0;
    adrRak r = firstRak;
    while (r != NULL) {
        adrBarang b = r->firstBarang;
        while (b != NULL) {
            total += b->stok;
            b = b->next;
        }
        r = r->next;
    }
    return total;
}

int totalStokSatuBarang(adrRak firstRak, string namaBarang) {
    int total = 0;
    adrRak r = firstRak;
    while (r != NULL) {
        adrBarang b = findBarang(r, namaBarang);
        if (b != NULL) {
            total += b->stok;
        }
        r = r->next;
    }
    return total;
}

int totalStokSatuKategori(adrRak firstRak, string kategori) {
    int total = 0;
    adrRak r = firstRak;
    while (r != NULL) {
        adrBarang b = r->firstBarang;
        while (b != NULL) {
            if (b->kategori == kategori) {
                total += b->stok;
            }
            b = b->next;
        }
        r = r->next;
    }
    return total;
}
