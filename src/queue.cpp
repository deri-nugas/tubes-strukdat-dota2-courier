#include <iostream>
#include "queue.h"
#include "hero_list.h"

using namespace std;

void createQueue(Queue &Q)
{
    Q.head = Nil;
    Q.tail = Nil;
}

bool isEmpty(Queue Q)
{
    return Q.head == Nil;
}

Adr_Request alokasiRequest(Infotype_Request x)
{
    Adr_Request P = new Elm_Request;
    P->info = x;
    P->next = Nil;
    P->prev = Nil;
    return P;
}

void dealokasi(Adr_Request P)
{
    delete P;
}

void enqueue(Queue &Q, Adr_Request P)
{
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        P->prev = Q.tail;
        Q.tail->next = P;
        Q.tail = P;
    }
}

void dequeue(Queue &Q, Adr_Request &P)
{
    P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = Nil;
        Q.tail = Nil;
    } else {
        Q.head = P->next;
        Q.head->prev = Nil;
        P->next = Nil;
    }
}

/*void printInfo(Queue Q, List_Hero LH)
{
    if (isEmpty(Q)) {
        cout << "Antrean pengiriman kosong." << endl;
    } else {
        Adr_Request P = Q.head;
        int no = 1;
        while (P != Nil) {
            Adr_Hero H = searchHero(LH, P->info.idHero);
            cout << no << ". Tiket #" << P->info.idRequest << " | "
                 << P->info.item.namaItem << " -> ";
            if (H != Nil) {
                cout << H->info.namaHero;
            } else {
                cout << "Hero tidak ditemukan";
            }
            cout << endl;
            P = P->next;
            no++;
        }
    }
} */
