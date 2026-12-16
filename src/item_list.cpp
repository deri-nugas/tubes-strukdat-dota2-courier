// tes bagianku azza 103042500040

#include <iostream>
#include <iomanip>
#include "item_list.h"

using namespace std;

/* Implementasi ADT List_Item (Singly Linked List)
   Dipakai untuk Katalog dan list anak items milik Hero. */

// Bikin list item baru yang masih kosong
void createList(List_Item &L)
{
    /* I.S. sembarang
       F.S. terbentuk list kosong (L.first = Nil) */
    L.first = Nil; // belum ada elemen pertama
}

// Bikin 1 node item baru di memori dengan data x dan next mengarah ke Nil
Adr_Item alokasiItem(Infotype_Item x)
{
    /* mengembalikan address elemen baru dengan info = x dan next = Nil */
    Adr_Item P = new Elm_Item; // alokasi memori baru untuk 1 node item
    P->info = x;               // isi data item (idItem, namaItem, hargaGold)
    P->next = Nil;             // node baru belum menunjuk ke node lain
    return P;                  // balikin alamat memori node baru
}

// Balikin memori node item ke sistem biar tidak terjadi memory leak
void dealokasi(Adr_Item P)
{
    /* I.S. P terdefinisi
       F.S. memori P dikembalikan ke sistem */
    delete P; // bebaskan memori node P
}

// Masukin node item P ke posisi paling belakang list
void insertLast(List_Item &L, Adr_Item P)
{
    /* I.S. sembarang, P sudah dialokasikan
       F.S. P menjadi elemen terakhir list */
    if (L.first == Nil) {
        // Kalau list kosong, P langsung jadi elemen pertama
        L.first = P;
    } else {
        // Kalau sudah ada isi, jalan sampai ketemu elemen paling akhir
        Adr_Item Q = L.first;
        while (Q->next != Nil) {
            Q = Q->next; // geser Q ke node berikutnya
        }
        Q->next = P; // sambungkan buntut lama ke P
    }
}

// Lepas node paling depan dari list dan kembalikan alamatnya lewat parameter P
void deleteFirst(List_Item &L, Adr_Item &P)
{
    /* I.S. list tidak kosong
       F.S. P = elemen pertama yang dilepas dari list, list mungkin menjadi kosong */
    if (L.first == Nil) {
        P = Nil;            /* pengaman bila dipanggil pada list kosong */
    } else {
        P = L.first;        // simpan alamat elemen pertama ke P
        L.first = P->next;  // geser kepala list ke elemen kedua (atau Nil jika cuma 1)
        P->next = Nil;      // putuskan tautan P dari list
    }
}

// Lepas node setelah Prec (Prec->next) dan kembalikan alamatnya lewat P
void deleteAfter(List_Item &L, Adr_Item Prec, Adr_Item &P)
{
    /* I.S. list tidak kosong, Prec salah satu elemen list dan Prec->next tidak Nil
       F.S. P = Prec->next yang dilepas dari list */
    if (L.first == Nil || Prec == Nil || Prec->next == Nil) {
        P = Nil;            /* pengaman bila I.S. tidak terpenuhi */
    } else {
        P = Prec->next;        // ambil node target yang berada tepat setelah Prec
        Prec->next = P->next;  // sambungkan Prec langsung ke node setelah P
        P->next = Nil;         // putuskan tautan P dari list
    }
}

// Cari item berdasarkan idItem; balikin alamatnya jika ketemu, atau Nil jika tidak ada
Adr_Item searchItem(List_Item L, int idItem)
{
    /* mengembalikan address elemen dengan idItem yang dicari, Nil jika tidak ada */
    Adr_Item P = L.first; // mulai dari node pertama
    while (P != Nil && P->info.idItem != idItem) {
        // terus geser selama belum mentok dan ID belum sama
        P = P->next;
    }
    return P; // alamat node yang cocok, atau Nil kalau tidak ketemu
}

// Hitung jumlah elemen (node) yang ada di dalam list
int nbList(List_Item L)
{
    /* mengembalikan jumlah elemen list */
    int n = 0;            // penghitung jumlah node
    Adr_Item P = L.first; // mulai dari awal list
    while (P != Nil) {
        n++;              // tambah hitungan setiap ketemu 1 node
        P = P->next;      // pindah ke node berikutnya
    }
    return n; // total banyaknya item di list
}

// Cetak daftar item ke layar (atau "(kosong)" jika tidak ada item)
void printInfo(List_Item L)
{
    /* I.S. list mungkin kosong
       F.S. menampilkan semua item, atau pesan kosong jika list kosong */
    if (L.first == Nil) {
        cout << "  (kosong)" << endl; // tidak ada item di list
    } else {
        // Cetak header kolom rapi dengan lebar tetap
        cout << "  " << left << setw(6) << "ID"
             << setw(24) << "Nama Item"
             << "Harga" << endl;
        Adr_Item P = L.first;
        while (P != Nil) {
            // Cetak tiap baris item
            cout << "  " << left << setw(6) << P->info.idItem
                 << setw(24) << P->info.namaItem
                 << P->info.hargaGold << " gold" << endl;
            P = P->next; // lanjut ke item berikutnya
        }
    }
}

// Hapus/lepas item berdasarkan id; alamat node yang dilepas dikembalikan lewat P
void deleteByID_Item(List_Item &L, int id, Adr_Item &P)
{
    /* I.S. sembarang
       F.S. jika ada elemen dengan idItem = id, elemen dilepas dan P = alamatnya,
            jika tidak ada P = Nil.
            Elemen pertama memakai deleteFirst, selain itu mencari predecessor lalu deleteAfter */
    P = Nil; // default jika tidak ditemukan atau list kosong
    if (L.first == Nil) {
        return; // list kosong, langsung keluar
    }
    if (L.first->info.idItem == id) {
        // Jika yang cocok ternyata elemen pertama, pakai deleteFirst
        deleteFirst(L, P);
    } else {
        // Cari predecessor (Prec) yaitu node tepat sebelum node dengan idItem == id
        Adr_Item Prec = L.first;
        while (Prec->next != Nil && Prec->next->info.idItem != id) {
            Prec = Prec->next;
        }
        // Jika ditemukan (Prec->next tidak Nil), lepas pakai deleteAfter
        if (Prec->next != Nil) {
            deleteAfter(L, Prec, P);
        }
    }
}
