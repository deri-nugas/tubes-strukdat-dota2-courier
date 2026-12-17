#include <iostream>
#include "mekanik1.h"
#include "hero_list.h"
#include "item_list.h"
#include "queue.h"

using namespace std;

int hitungTiketHero(Queue Q, Courier K, int idHero)
{
    int total = 0;

    Adr_Request P = Q.head;
    while (P != Nil) {
        if (P->info.idHero == idHero) {
            total++;
        }
        P = P->next;
    }

    Adr_Muatan M = K.kargo.first;
    while (M != Nil) {
        if (M->info.idHero == idHero) {
            total++;
        }
        M = M->next;
    }

    return total;
}

bool cekSlotHero(Adr_Hero H, Queue Q, Courier K)
{
    if (H == Nil) {
        return false;
    }
    int terpakai = nbList(H->items) + hitungTiketHero(Q, K, H->info.idHero);
    return terpakai < SLOT_HERO;
}

void beliItem(List_Hero &LH, List_Item Katalog, Queue &Q, Courier K,
              int &nomorTiket, int idHero, int idItem)
{
    Adr_Hero H = searchHero(LH, idHero);
    if (H == Nil) {
        cout << "Gagal. Hero dengan ID " << idHero << " tidak ditemukan." << endl;
        return;
    }

    Adr_Item It = searchItem(Katalog, idItem);
    if (It == Nil) {
        cout << "Gagal. Item dengan ID " << idItem << " tidak ditemukan di Katalog." << endl;
        return;
    }

    if (H->info.gold < It->info.hargaGold) {
        cout << "Gagal. Gold " << H->info.namaHero << " tidak cukup untuk membeli "
             << It->info.namaItem << " (butuh " << It->info.hargaGold
             << ", punya " << H->info.gold << ")." << endl;
        return;
    }

    int tiketAktif = hitungTiketHero(Q, K, idHero);
    int totalSlot = nbList(H->items) + tiketAktif;
    if (totalSlot >= SLOT_HERO) {
        cout << "Gagal. Slot inventaris " << H->info.namaHero << " penuh ("
             << totalSlot << "/" << SLOT_HERO
             << ", termasuk tiket di antrean dan kargo)." << endl;
        return;
    }

    H->info.gold -= It->info.hargaGold;

    Infotype_Request req;
    req.idRequest = nomorTiket;
    req.item = It->info;
    req.idHero = idHero;

    enqueue(Q, alokasiRequest(req));
    nomorTiket++;

    cout << "Berhasil. " << H->info.namaHero << " membeli " << It->info.namaItem
         << " (" << It->info.hargaGold << " gold). Sisa gold: " << H->info.gold
         << ". Tiket #" << req.idRequest << " masuk antrean." << endl;
}
