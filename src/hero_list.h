#ifndef HERO_LIST_H_INCLUDED
#define HERO_LIST_H_INCLUDED

#include "tipe.h"

/* ADT List_Hero (list induk) */

void createList(List_Hero &L);
/* I.S. sembarang
   F.S. terbentuk list kosong */

Adr_Hero alokasiHero(Infotype_Hero x);
/* mengembalikan address elemen baru: info = x, next = Nil, items = list kosong */

void dealokasi(Adr_Hero P);
/* I.S. P terdefinisi
   F.S. memori P dikembalikan ke sistem */

void insertLast(List_Hero &L, Adr_Hero P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. P menjadi elemen terakhir list */

Adr_Hero searchHero(List_Hero L, int idHero);
/* mengembalikan address Hero dengan idHero yang dicari, Nil jika tidak ada */

void printInfo(List_Hero L);
/* I.S. list mungkin kosong
   F.S. menampilkan semua Hero (id, nama, gold, jumlah item) */

void jualItemHero(List_Hero &LH, int idHero, int idItem);
/* I.S. sembarang
   F.S. jika Hero dan item ditemukan, item dihapus dari items Hero dan gold bertambah
        sebesar hargaGold, jika tidak ada ditampilkan pesan gagal */

void serahkanMuatan(Courier &K, List_Hero &LH);
/* I.S. K.sisaLangkah = 0
   F.S. semua tiket di kargo dipindahkan ke items Hero tujuan, kargo kosong, status IDLE */

#endif // HERO_LIST_H_INCLUDED
