#include <iostream>
#include <iomanip>
#include "hero_list.h"
#include "item_list.h"

using namespace std;

/* Implementasi ADT List_Hero (list induk dari Multi Linked List)
   Setiap Hero punya list anak items bertipe List_Item. */

// Bikin list Hero baru yang masih kosong (belum ada node sama sekali)
void createList(List_Hero &L)
{
    /* I.S. sembarang
       F.S. terbentuk list kosong */
    L.first = Nil; // penunjuk elemen pertama di-set ke Nil (kosong)
}

// Bikin 1 node/kotak Hero baru di memori dan siapin kantong item-nya
Adr_Hero alokasiHero(Infotype_Hero x)
{
    /* mengembalikan address elemen baru: info = x, next = Nil, items = list kosong */
    Adr_Hero P = new Elm_Hero; // minta alokasi memori baru untuk 1 Hero
    P->info = x;               // isi data Hero (id, nama, gold, dll.)
    P->next = Nil;             // belum nyambung ke Hero berikutnya
    createList(P->items);      // langsung bikin list item milik Hero ini jadi kosong
    return P;                  // balikin alamat memori node Hero yang baru dibuat
}

// Balikin memori node Hero ke sistem biar nggak bocor memori (memory leak)
void dealokasi(Adr_Hero P)
{
    /* I.S. P terdefinisi
       F.S. memori P dikembalikan ke sistem */
    delete P; // hapus node P dari heap memory
}

// Masukin Hero baru ke posisi paling belakang di list
void insertLast(List_Hero &L, Adr_Hero P)
{
    /* I.S. sembarang, P sudah dialokasikan
       F.S. P menjadi elemen terakhir list */
    if (L.first == Nil) {
        // Kalau list masih kosong, P langsung jadi elemen pertama
        L.first = P;
    } else {
        // Kalau sudah ada isi, jalan dari depan sampai ketemu elemen paling buntut
        Adr_Hero Q = L.first;
        while (Q->next != Nil) {
            Q = Q->next; // geser pointer Q ke node berikutnya
        }
        Q->next = P; // sambungin buntut lama ke P
    }
}

// Cari Hero berdasarkan idHero
Adr_Hero searchHero(List_Hero L, int idHero)
{
    /* mengembalikan address Hero dengan idHero yang dicari, Nil jika tidak ada */
    Adr_Hero P = L.first; // mulai jalan dari Hero pertama
    while (P != Nil && P->info.idHero != idHero) {
        // lanjut jalan selama belum mentok (Nil) dan ID-nya belum cocok
        P = P->next;
    }
    return P; // balikin alamat Hero jika ketemu, atau Nil jika tidak ditemukan
}

// Cetak semua data Hero ke layar dalam bentuk tabel rapi
void printInfo(List_Hero L)
{
    /* I.S. list mungkin kosong
       F.S. menampilkan semua Hero (id, nama, gold, jumlah item) */
    if (L.first == Nil) {
        // Kalau belum ada Hero sama sekali
        cout << "  (belum ada Hero)" << endl;
    } else {
        // Cetak header kolom dengan lebar tetap pakai setw
        cout << "  " << left << setw(6) << "ID"
             << setw(20) << "Nama Hero"
             << setw(10) << "Gold"
             << "Jumlah Item" << endl;

        Adr_Hero P = L.first; // mulai dari Hero pertama
        while (P != Nil) {
            // Cetak data tiap Hero + jumlah item saat ini / batas maksimal slot
            cout << "  " << left << setw(6) << P->info.idHero
                 << setw(20) << P->info.namaHero
                 << setw(10) << P->info.gold
                 << nbList(P->items) << "/" << SLOT_HERO << endl;
            P = P->next; // pindah ke Hero berikutnya
        }
    }
}

// Jual item milik Hero tertentu dan tambah gold Hero sesuai harga item
void jualItemHero(List_Hero &LH, int idHero, int idItem)
{
    /* I.S. sembarang
       F.S. jika Hero dan item ditemukan, item dihapus dari items Hero dan gold bertambah
            sebesar hargaGold, jika tidak ada ditampilkan pesan gagal */
    // 1. Cari dulu Hero-nya
    Adr_Hero H = searchHero(LH, idHero);
    if (H == Nil) {
        cout << "Gagal. Hero dengan ID " << idHero << " tidak ditemukan." << endl;
        return; // berhenti di sini kalau Hero nggak ada
    }

    // 2. Coba ambil & hapus item dari list item milik Hero tersebut
    Adr_Item P;
    deleteByID_Item(H->items, idItem, P);
    if (P == Nil) {
        // Kalau P tetap Nil, berarti Hero tidak punya item dengan ID tersebut
        cout << "Gagal. " << H->info.namaHero << " tidak memiliki item dengan ID "
             << idItem << "." << endl;
        return;
    }

    // 3. Item ketemu & terlepas: tambah gold Hero penuh, tampilkan info, lalu hapus memori item
    H->info.gold += P->info.hargaGold;      /* gold dikembalikan penuh */
    cout << "Berhasil. " << H->info.namaHero << " menjual " << P->info.namaItem
         << " (" << P->info.hargaGold << " gold). Sisa gold: " << H->info.gold
         << "." << endl;
    dealokasi(P); // bersihin memori node item yang sudah dijual
}

// Pindahkan semua muatan di kargo kurir ke list item Hero tujuan saat kurir sampai
void serahkanMuatan(Courier &K, List_Hero &LH)
{
    /* I.S. K.sisaLangkah = 0
       F.S. semua tiket di kargo dipindahkan ke items Hero tujuan, kargo kosong, status IDLE */
    Adr_Muatan M; // pointer untuk node muatan yang sedang diproses
    Adr_Hero H;   // pointer untuk Hero tujuan
    Adr_Item E;   // pointer untuk node item baru yang akan masuk ke Hero

    // Loop terus selama kargo kurir masih ada isinya
    while (K.kargo.first != Nil) {
        /* lepas muatan pertama dari kargo (deleteFirst pada List_Muatan) */
        M = K.kargo.first;          // ambil elemen paling depan kargo
        K.kargo.first = M->next;    // geser kepala kargo ke muatan berikutnya
        M->next = Nil;              // putuskan sambungan M dari list kargo

        // Cari Hero tujuan berdasarkan idHero yang ada di data muatan
        H = searchHero(LH, M->info.idHero);
        if (H != Nil) {
            // Bikin node item baru dari data item di muatan, lalu taruh di akhir list item Hero
            E = alokasiItem(M->info.item);
            insertLast(H->items, E);
            cout << "Kurir sampai. " << M->info.item.namaItem << " diserahkan ke "
                 << H->info.namaHero << "." << endl;
        } else {
            /* seharusnya tidak terjadi karena Hero tidak bisa dihapus (Bab 5.4) */
            cout << "Gagal. Hero tujuan (ID " << M->info.idHero
                 << ") tidak ditemukan, " << M->info.item.namaItem
                 << " tidak dapat diserahkan." << endl;
        }
        delete M; // hapus node muatan M karena isinya sudah dipindahkan
    }

    // Semua muatan sudah beres diserahkan, balikin status kurir jadi IDLE
    K.statusKurir = "IDLE";
    cout << "Kurir kembali IDLE." << endl;
}
