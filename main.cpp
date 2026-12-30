#include "Stok.h"
#include <sstream>
#include <cstdlib>

// hambapenat 😭

string bacaTeks(string pesan) {
    string teks;
    do {
        cout << pesan;
        if (!getline(cin, teks)) exit(0);
    } while (teks.empty());
    return teks;
}

int bacaAngka(string pesan, int minimal) {
    while (true) {
        stringstream ss(bacaTeks(pesan));
        int angka;
        char sisa;
        if (ss >> angka && !(ss >> sisa) && angka >= minimal) return angka;
        cout << "Masukan angka minimal " << minimal << endl;
    }
}

int main()
{
    adrRak firstRak = NULL;

    do{
    int pilihan;
    cout << "====== Selamat datang ======" << endl;
    cout << "1.Beli barang" << endl;
    cout << "2.Manage rak" << endl;
    cout << "3.Manage barang" << endl;
    cout << "0.Keluar" << endl;
    cout << endl;
    pilihan = bacaAngka("Masukan pilihan : ", 0);
    cout << endl;

    if(pilihan == 1)
    {
        string nama = bacaTeks("Masukan nama barang : ");
        int tersedia = totalStokSatuBarang(firstRak, nama);
        if (tersedia == 0)
        {
            cout << "Barang tidak ada atau stok habis" << endl;
        }
        else
        {
            cout << "Stok tersedia : " << tersedia << endl;
            int jumlah = bacaAngka("Jumlah yang dibeli : ", 1);
            beliBarang(firstRak, nama, jumlah);
        }
        cout << endl;
    }
    else if (pilihan == 2)
    {
        cout << "====== Sub menu manage rak ======" << endl;
        cout << "1. Tampilkan semua rak" << endl;
        cout << "2. Tampilkan kapasitas rak" << endl;
        cout << "3. Tambah rak" << endl;
        cout << "4. Hapus rak" << endl;
        cout << "0. Kembali" << endl;
        cout << endl;
        pilihan = bacaAngka("Masukan pilihan : ", 0);
        cout << endl;

        if(pilihan == 1)
        {
            printSemuaRak(firstRak);
            cout << endl;
        }
        else if(pilihan == 2)
        {
            adrRak q = findRak(firstRak, bacaTeks("Masukan nama rak : "));
            if (q != NULL)
            {
                printKapasitasRak(q);
            }
            else
            {
                cout << "Rak tidak ditemukan" << endl;
            }
            cout << endl;
        }
        else if(pilihan == 3)
        {
            string namaRak = bacaTeks("Masukan nama rak : ");
            if (findRak(firstRak, namaRak) != NULL)
            {
                cout << "Nama rak sudah dipakai" << endl;
            }
            else
            {
                int kapasitas = bacaAngka("Masukan kapasitas (jumlah unit) : ", 1);
                addRak(firstRak, createRak(namaRak, kapasitas));
                cout << "Rak berhasil ditambahkan" << endl;
            }
            cout << endl;
        }
        else if(pilihan == 4)
        {
            string namaRak = bacaTeks("Masukan nama rak yang dihapus : ");
            adrRak q = findRak(firstRak, namaRak);
            if (q != NULL && q->firstBarang != NULL &&
                bacaTeks("Rak masih berisi barang, hapus semuanya? (y/n) : ") != "y")
            {
                cout << "Penghapusan dibatalkan" << endl;
            }
            else
            {
                deleteRak(firstRak, namaRak);
            }
            cout << endl;
        }
        else if(pilihan == 0)
        {
            cout << "Kembali ke menu awal " << endl;
            cout << endl;
        }
        else
        {
            cout << "Input tidak valid" << endl;
            cout << endl;
        }
    }
    else if (pilihan == 3)
    {
        cout << "====== Sub menu manage barang ======" << endl;
        cout << "1. Tampilkan semua barang" << endl;
        cout << "2. Tampilkan berdasarkan kategori" << endl;
        cout << "3. Tampilkan total stok barang keseluruhan" << endl;
        cout << "4. Tampilkan total stok satu barang" << endl;
        cout << "5. Tampilkan total stok satu kategori" << endl;
        cout << "6. Tambah barang" << endl;
        cout << "7. Hapus barang" << endl;
        cout << "0. Kembali" << endl;
        cout << endl;
        pilihan = bacaAngka("Masukan pilihan : ", 0);
        cout << endl;

        if(pilihan == 1)
        {
            printSemuaBarang(firstRak);
            cout << endl;
        }
        else if(pilihan == 2)
        {
            string kat;
            kat = bacaTeks("Masukan kategori : ");
            printBarangByKategori(firstRak, kat);
            cout << endl;
        }
        else if(pilihan == 3)
        {
            cout << "Total stok keseluruhan : " << totalStokKeseluruhan(firstRak) << endl;
            cout << endl;
        }
        else if(pilihan == 4)
        {
            string nama;
            nama = bacaTeks("Masukan nama barang : ");
            cout << "Total stok " << nama << " : " << totalStokSatuBarang(firstRak, nama) << endl;
            cout << endl;
        }
        else if(pilihan == 5)
        {
            string kat;
            kat = bacaTeks("Masukan kategori : ");
            cout << "Total stok kategori " << kat << " : " << totalStokSatuKategori(firstRak, kat) << endl;
            cout << endl;
        }
        else if (pilihan == 6)
        {
            string namaRak, namaBarang, kat;
            int stok;
            namaRak = bacaTeks("Masukan nama rak tujuan : ");
            adrRak q = findRak(firstRak, namaRak);
            if (q != NULL)
            {
                namaBarang = bacaTeks("Masukan nama barang : ");
                kat = bacaTeks("Masukan kategori : ");
                stok = bacaAngka("Masukan stok : ", 0);
                adrBarang p = createBarang(namaBarang, kat, stok);
                addBarang(p, q);
            }
            else
            {
                cout << "Rak tidak ditemukan" << endl;
            }
            cout << endl;
        }
        else if (pilihan == 7)
        {
            string namaRak, namaBarang;
            namaRak = bacaTeks("Masukan nama rak : ");
            adrRak q = findRak(firstRak, namaRak);
            if (q != NULL)
            {
                namaBarang = bacaTeks("Masukan nama barang yang dihapus : ");
                deleteBarang(q, namaBarang);
            }
            else
            {
                cout << "Rak tidak ditemukan" << endl;
            }
            cout << endl;
        }
        else if(pilihan == 0)
        {
            cout << "Kembali ke menu awal " << endl;
            cout << endl;
        }
        else
        {
            cout << "Input tidak valid" << endl;
        }
    }
    else if(pilihan == 0)
    {
        break;
    }
     else
    {
        cout << "Pilihan tidak valid" << endl;
        cout << endl;
    }


    }while(true);
    return 0;
}
