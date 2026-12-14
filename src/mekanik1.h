#ifndef MEKANIK1_H_INCLUDED
#define MEKANIK1_H_INCLUDED

#include "tipe.h"

/* Mekanik 1: Antrean Permintaan Pengiriman */

int hitungTiketHero(Queue Q, Courier K, int idHero);
/* mengembalikan jumlah tiket milik idHero di antrean ditambah di kargo */

bool cekSlotHero(Adr_Hero H, Queue Q, Courier K);
/* mengembalikan true jika nbList(H->items) + hitungTiketHero < SLOT_HERO */

void beliItem(List_Hero &LH, List_Item Katalog, Queue &Q, Courier K,
              int &nomorTiket, int idHero, int idItem);
/* I.S. sembarang
   F.S. jika Hero dan item ada, gold cukup, dan slot muat: gold dipotong, tiket dibuat
        dengan idRequest = nomorTiket, di-enqueue, nomorTiket bertambah 1.
        Jika tidak lolos: ditampilkan alasan "Gagal.", tidak ada perubahan data */

#endif // MEKANIK1_H_INCLUDED
