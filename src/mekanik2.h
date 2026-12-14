#ifndef MEKANIK2_H_INCLUDED
#define MEKANIK2_H_INCLUDED

#include "tipe.h"

/* Mekanik 2: Proses Pengantaran */

void muatKurir(Queue &Q, Courier &K);
/* I.S. sembarang
   F.S. jika K.statusKurir = "IDLE" dan antrean tidak kosong: tiket di-dequeue ke kargo
        sampai KAPASITAS_KURIR atau antrean habis, status "BERJALAN", sisaLangkah = JARAK_TRIP.
        Jika tidak, ditampilkan pesan penolakan */

void jalankanStep(Courier &K, List_Hero &LH);
/* I.S. sembarang
   F.S. jika status "BERJALAN": sisaLangkah berkurang 1, dan bila menjadi 0 maka
        serahkanMuatan dipanggil. Jika status "IDLE", ditampilkan pesan penolakan */

#endif // MEKANIK2_H_INCLUDED
