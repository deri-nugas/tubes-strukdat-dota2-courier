#ifndef ITEM_LIST_H_INCLUDED
#define ITEM_LIST_H_INCLUDED

#include "tipe.h"

/* ADT List_Item: dipakai untuk Katalog dan list anak items milik Hero */
//apaa yaaa gimana yaa tes lagi
void createList(List_Item &L);
/* I.S. sembarang
   F.S. terbentuk list kosong (L.first = Nil) */

Adr_Item alokasiItem(Infotype_Item x);
/* mengembalikan address elemen baru dengan info = x dan next = Nil */

void dealokasi(Adr_Item P);
/* I.S. P terdefinisi
   F.S. memori P dikembalikan ke sistem */

void insertLast(List_Item &L, Adr_Item P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. P menjadi elemen terakhir list */

void deleteFirst(List_Item &L, Adr_Item &P);
/* I.S. list tidak kosong
   F.S. P = elemen pertama yang dilepas dari list, list mungkin menjadi kosong */

void deleteAfter(List_Item &L, Adr_Item Prec, Adr_Item &P);
/* I.S. list tidak kosong, Prec salah satu elemen list dan Prec->next tidak Nil
   F.S. P = Prec->next yang dilepas dari list */

Adr_Item searchItem(List_Item L, int idItem);
/* mengembalikan address elemen dengan idItem yang dicari, Nil jika tidak ada */

int nbList(List_Item L);
/* mengembalikan jumlah elemen list */

void printInfo(List_Item L);
/* I.S. list mungkin kosong
   F.S. menampilkan semua item, atau pesan kosong jika list kosong */

void deleteByID_Item(List_Item &L, int id, Adr_Item &P);
/* I.S. sembarang
   F.S. jika ada elemen dengan idItem = id, elemen dilepas dan P = alamatnya,
        jika tidak ada P = Nil.
        Elemen pertama memakai deleteFirst, selain itu mencari predecessor lalu deleteAfter */

#endif // ITEM_LIST_H_INCLUDED
