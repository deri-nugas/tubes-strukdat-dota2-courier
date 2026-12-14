#ifndef KARGO_H_INCLUDED
#define KARGO_H_INCLUDED

#include "tipe.h"

/* ADT Queue (Doubly Linked List dengan head dan tail) */

void createQueue(Queue &Q);
/* I.S. sembarang
   F.S. terbentuk queue kosong (head = tail = Nil) */

bool isEmpty(Queue Q);
/* mengembalikan true jika queue kosong */

Adr_Request alokasiRequest(Infotype_Request x);
/* mengembalikan address elemen baru dengan info = x, next = Nil, prev = Nil */

void dealokasi(Adr_Request P);
/* I.S. P terdefinisi
   F.S. memori P dikembalikan ke sistem */

void enqueue(Queue &Q, Adr_Request P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. P menjadi elemen terakhir (tail), memperhatikan kasus queue kosong */

void dequeue(Queue &Q, Adr_Request &P);
/* I.S. queue tidak kosong
   F.S. P = elemen pertama (head) yang dilepas, memperhatikan kasus tinggal satu elemen */

void printInfo(Queue Q, List_Hero LH);
/* I.S. queue mungkin kosong
   F.S. menampilkan semua tiket dari depan ke belakang, nama Hero dicari lewat searchHero */


#endif // KARGO_H_INCLUDED
