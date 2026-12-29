#include "Stok.h"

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
    cout << "Masukan pilihan : ";
    cin >> pilihan;
    cout << endl;

    if(pilihan == 1)
    {

    }
    else if (pilihan == 2)
    {
        cout << "====== Sub menu manage rak ======" << endl;
        cout << "1. Tampilkan semua rak" << endl;
        cout << "2. Tampilkan kapasitas rak" << endl;
        cout << "3. Tambah rak" << endl;
        cout << "0. Kembali" << endl;
        cout << endl;
        cout << "Masukan pilihan : ";
        cin >> pilihan;
        cout << endl;

          if(pilihan == 1)
        {

        }
        else if(pilihan == 2)
        {

        }
        else if(pilihan == 3)
        {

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
        cout << "Masukan pilihan : ";
        cin >> pilihan;
        cout << endl;

        if(pilihan == 1)
        {
            printSemuaBarang(firstRak);
            cout << endl;
        }
        else if(pilihan == 2)
        {
            string kat;
            cout << "Masukan kategori : ";
            cin >> kat;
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
            cout << "Masukan nama barang : ";
            cin >> nama;
            cout << "Total stok " << nama << " : " << totalStokSatuBarang(firstRak, nama) << endl;
            cout << endl;
        }
        else if(pilihan == 5)
        {
            string kat;
            cout << "Masukan kategori : ";
            cin >> kat;
            cout << "Total stok kategori " << kat << " : " << totalStokSatuKategori(firstRak, kat) << endl;
            cout << endl;
        }
        else if (pilihan == 6)
        {
            string namaRak, namaBarang, kat;
            int stok;
            cout << "Masukan nama rak tujuan : ";
            cin >> namaRak;
            adrRak q = findRak(firstRak, namaRak);
            if (q != NULL)
            {
                cout << "Masukan nama barang : ";
                cin >> namaBarang;
                cout << "Masukan kategori : ";
                cin >> kat;
                cout << "Masukan stok : ";
                cin >> stok;
                adrBarang p = createBarang(namaBarang, kat, stok);
                addBarang(p, q);
                cout << "Barang berhasil ditambahkan" << endl;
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
            cout << "Masukan nama rak : ";
            cin >> namaRak;
            adrRak q = findRak(firstRak, namaRak);
            if (q != NULL)
            {
                cout << "Masukan nama barang yang dihapus : ";
                cin >> namaBarang;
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
            cout << "Input tidak valid";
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
