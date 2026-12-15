#ifndef KARGO_H_INCLUDED
#define KARGO_H_INCLUDED

#include "tipe.h"

/* ADT List_Muatan (kargo kurir) dan Courier */

void createList(List_Muatan &L);
/* I.S. sembarang
   F.S. terbentuk list kosong */

Adr_Muatan alokasiMuatan(Infotype_Request x);
/* mengembalikan address elemen baru dengan info = x dan next = Nil */

void dealokasi(Adr_Muatan P);
/* I.S. P terdefinisi
   F.S. memori P dikembalikan ke sistem */

void insertLast(List_Muatan &L, Adr_Muatan P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. P menjadi elemen terakhir kargo */

void deleteFirst(List_Muatan &L, Adr_Muatan &P);
/* I.S. kargo tidak kosong
   F.S. P = elemen pertama yang dilepas, kargo mungkin menjadi kosong */

void printInfo(List_Muatan L, List_Hero LH);
/* I.S. kargo mungkin kosong
   F.S. menampilkan isi kargo (item dan Hero tujuan), atau pesan kosong */

void createCourier(Courier &K);
/* I.S. sembarang
   F.S. statusKurir = "IDLE", sisaLangkah = 0, kargo kosong */

#endif // KARGO_H_INCLUDED
