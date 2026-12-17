#include <iostream>
#include "mekanik2.h"
#include "queue.h"
#include "kargo.h"
#include "hero_list.h"

using namespace std;

void muatKurir(Queue &Q, Courier &K)
{
    if (K.statusKurir != "IDLE") {
        cout << "Gagal. Kurir sedang berjalan." << endl;
    } else if (isEmpty(Q)) {
        cout << "Gagal. Antrean kosong." << endl;
    } else {
        int jumlah = 0;
        Adr_Request P;
        Adr_Muatan M;
        while (!isEmpty(Q) && jumlah < KAPASITAS_KURIR) {
            dequeue(Q, P);
            M = alokasiMuatan(P->info);
            insertLast(K.kargo, M);
            dealokasi(P);
            jumlah++;
        }
        K.statusKurir = "BERJALAN";
        K.sisaLangkah = JARAK_TRIP;
        cout << "Berhasil. Kurir memuat " << jumlah
             << " tiket dan berangkat (sisa langkah: " << K.sisaLangkah << ")." << endl;
    }
}

void jalankanStep(Courier &K, List_Hero &LH)
{
    if (K.statusKurir != "BERJALAN") {
        cout << "Gagal. Kurir tidak sedang berjalan (status saat ini: "
             << K.statusKurir << ")." << endl;
        return;
    }

    K.sisaLangkah--;
    cout << "Kurir melangkah. Sisa langkah: " << K.sisaLangkah << "." << endl;

    if (K.sisaLangkah <= 0) {
        K.sisaLangkah = 0;
        serahkanMuatan(K, LH);
    }
}
