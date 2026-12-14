#ifndef TIPE_H_INCLUDED
#define TIPE_H_INCLUDED
#include <cstddef>
#include <string>
#define Nil NULL

const int KAPASITAS_KURIR = 6;
const int SLOT_HERO = 9;
const int JARAK_TRIP = 3;

/* Item dan Katalog */
struct Infotype_Item {
    int idItem;
    std::string namaItem;
    int hargaGold;
};

typedef struct Elm_Item *Adr_Item;

struct Elm_Item {
    Infotype_Item info;
    Adr_Item next;
};

struct List_Item {
    Adr_Item first;
};

/* Hero dan kepemilikan item */
struct Infotype_Hero {
    int idHero;
    std::string namaHero;
    int gold;
};

typedef struct Elm_Hero *Adr_Hero;

struct Elm_Hero {
    Infotype_Hero info;
    Adr_Hero next;
    List_Item items;
};

struct List_Hero {
    Adr_Hero first;
};

/* Tiket dan Queue */
struct Infotype_Request {
    int idRequest;
    Infotype_Item item;
    int idHero;
};

typedef struct Elm_Request *Adr_Request;

struct Elm_Request {
    Infotype_Request info;
    Adr_Request next;
    Adr_Request prev;
};

struct Queue {
    Adr_Request head;
    Adr_Request tail;
};

/* Kargo dan Kurir */
typedef struct Elm_Muatan *Adr_Muatan;

struct Elm_Muatan {
    Infotype_Request info;
    Adr_Muatan next;
};

struct List_Muatan {
    Adr_Muatan first;
};

struct Courier {
    std::string statusKurir;
    int sisaLangkah;
    List_Muatan kargo;
};

#endif // TIPE_H_INCLUDED
