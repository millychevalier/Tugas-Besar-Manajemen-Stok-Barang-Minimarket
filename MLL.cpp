    #include "Stok.h"

// hambapenat 😭

adrRak createRak(string namaRak, int kapasitas) {
    adrRak p = new Rak;
    p->namaRak = namaRak;
    p->kapasitas = kapasitas;
    p->firstBarang = NULL;
    p->next = NULL;
    return p;
}

void addRak(adrRak &firstRak, adrRak p) {
    if (firstRak == NULL) {
        firstRak = p;
    } else {
        adrRak curr = firstRak;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = p;
    }
}

adrRak findRak(adrRak firstRak, string namaRak) {
    adrRak r = firstRak;
    while (r != NULL && r->namaRak != namaRak) {
        r = r->next;
    }
    return r;
}

void deleteRak(adrRak &firstRak, string namaRak) {
    adrRak curr = firstRak;
    adrRak prev = NULL;
    while (curr != NULL && curr->namaRak != namaRak) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) {
        cout << "Rak tidak ditemukan" << endl;
        return;
    }
    if (prev == NULL) {
        firstRak = curr->next;
    } else {
        prev->next = curr->next;
    }
    while (curr->firstBarang != NULL) {
        adrBarang b = curr->firstBarang;
        curr->firstBarang = b->next;
        delete b;
    }
    delete curr;
    cout << "Rak berhasil dihapus" << endl;
}

int hitungIsiRak(adrRak q) {
    int total = 0;
    adrBarang b = q->firstBarang;
    while (b != NULL) {
        total += b->stok;
        b = b->next;
    }
    return total;
}

int sisaKapasitasRak(adrRak q) {
    return q->kapasitas - hitungIsiRak(q);
}

void printKapasitasRak(adrRak q) {
    cout << "Rak: " << q->namaRak << " | Kapasitas: " << q->kapasitas << " | Terisi: " << hitungIsiRak(q) << " | Sisa: " << sisaKapasitasRak(q) << endl;
}

void printSemuaRak(adrRak firstRak) {
    if (firstRak == NULL) {
        cout << "Belum ada rak" << endl;
        return;
    }
    adrRak r = firstRak;
    while (r != NULL) {
        printKapasitasRak(r);
        r = r->next;
    }
}

void beliBarang(adrRak firstRak, string namaBarang, int jumlah) {
    int tersedia = totalStokSatuBarang(firstRak, namaBarang);
    if (jumlah <= 0 || jumlah > tersedia) {
        cout << "Pembelian gagal, stok tersedia: " << tersedia << endl;
        return;
    }
    adrRak r = firstRak;
    while (r != NULL && jumlah > 0) {
        adrBarang b = findBarang(r, namaBarang);
        if (b != NULL && b->stok > 0) {
            int ambil = b->stok < jumlah ? b->stok : jumlah;
            b->stok -= ambil;
            jumlah -= ambil;
            cout << "Diambil " << ambil << " dari rak " << r->namaRak << endl;
        }
        r = r->next;
    }
    cout << "Pembelian berhasil, sisa stok " << namaBarang << ": " << totalStokSatuBarang(firstRak, namaBarang) << endl;
}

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
    if (p->stok > sisaKapasitasRak(q)) {
        cout << "Gagal, sisa kapasitas rak hanya " << sisaKapasitasRak(q) << endl;
        delete p;
        p = NULL;
        return;
    }
    // Nama yang sama di rak yang sama: stoknya digabung
    adrBarang lama = findBarang(q, p->nama);
    if (lama != NULL) {
        if (lama->kategori != p->kategori) {
            cout << "Gagal, barang ini sudah terdaftar dengan kategori " << lama->kategori << endl;
        } else {
            lama->stok += p->stok;
            cout << "Stok barang berhasil ditambah" << endl;
        }
        delete p;
        p = NULL;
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
    cout << "Barang berhasil ditambahkan" << endl;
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
    if (firstRak == NULL) {
        cout << "Belum ada rak" << endl;
        return;
    }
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
