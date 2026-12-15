#include <iostream>
#include "kargo.h"
#include "hero_list.h"

using namespace std;

void createList(List_Muatan &L)
{
    L.first = Nil;
}

Adr_Muatan alokasiMuatan(Infotype_Request x)
{
    Adr_Muatan P = new Elm_Muatan;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasi(Adr_Muatan P)
{
    delete P;
}

void insertLast(List_Muatan &L, Adr_Muatan P)
{
    if (L.first == Nil) {
        L.first = P;
    } else {
        Adr_Muatan Q = L.first;
        while (Q->next != Nil) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteFirst(List_Muatan &L, Adr_Muatan &P)
{
    P = L.first;
    L.first = P->next;
    P->next = Nil;
}

void printInfo(List_Muatan L, List_Hero LH)
{
    /*
    if (L.first == Nil) {
        cout << "Kargo kurir kosong." << endl;
    } else {
        Adr_Muatan P = L.first;
        int no = 1;
        while (P != Nil) {
            Adr_Hero H = searchHero(LH, P->info.idHero);
            cout << no << ". " << P->info.item.namaItem << " -> ";
            if (H != Nil) {
                cout << H->info.namaHero;
            } else {
                cout << "Hero tidak ditemukan";
            }
            cout << " (Tiket #" << P->info.idRequest << ")" << endl;
            P = P->next;
            no++;
        }
    }
    */
}

void createCourier(Courier &K)
{
    K.statusKurir = "IDLE";
    K.sisaLangkah = 0;
    createList(K.kargo);
}
