#include <iostream>
#include <string>
#include "tipe.h"
#include "item_list.h"
#include "hero_list.h"

/* ------------------------------------------------------------------
   SAKELAR INTEGRASI MODUL OKTAVIANA
   0 = modul antrean/kargo/mekanik belum dipakai (menu 5-9 menampilkan
       pesan "belum aktif"), main.cpp tetap bisa di-Build sendirian.
   1 = menu 5-9 aktif. Ubah ke 1 hanya setelah queue.cpp, kargo.cpp,
       mekanik1.cpp, dan mekanik2.cpp Oktaviana sudah di-pull dan
       createCourier(Courier &K) tersedia di kargo.h.
   ------------------------------------------------------------------ */
#define ADA_MODUL_OKTAVIANA 0 // sakelar 0 biar main.cpp bisa di-build mandiri dulu

#if ADA_MODUL_OKTAVIANA
// Header milik Oktaviana hanya di-include kalau sakelar diaktifkan (1)
#include "queue.h"
#include "kargo.h"
#include "mekanik1.h"
#include "mekanik2.h"
#endif

using namespace std;

const int MAKS_ID   = 999999;       /* batas ID Hero dan ID Item */
const int MAKS_GOLD = 100000000;    /* batas gold dan harga item */

/* Kamus data program (sesuai Bab 4.5) dikumpulkan dalam satu struct
   supaya mudah dioper ke setiap fitur. */
struct Dunia {
    List_Item Katalog;  // daftar semua item yang tersedia di toko
    List_Hero ListHero; // list induk semua Hero (tiap Hero punya list items)
#if ADA_MODUL_OKTAVIANA
    Queue Antrean;      // antrean pembelian/pengiriman (bagian Oktaviana)
    Courier K;          // data kurir dan kargo (bagian Oktaviana)
    int nomorTiket;     // nomor tiket berjalan mulai dari 1
#endif
};

/* ================================================================
   INPUT AMAN: semua masukan dibaca per baris dengan getline
   sehingga input salah tidak membuat program crash atau macet.
   ================================================================ */

// Menghapus spasi, tab, dan newline di awal & akhir string
static string trim(const string &s)
{
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) {
        return ""; // string kosong atau hanya berisi whitespace
    }
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// Mengecek apakah stream input sudah mencapai EOF atau mengalami error
static bool inputHabis()
{
    return cin.fail() || cin.bad();     /* true bila input sudah habis (EOF) */
}

/* membaca satu baris teks, true jika berhasil dibaca */
static bool bacaTeks(const string &prompt, string &hasil)
{
    cout << prompt;
    if (!getline(cin, hasil)) {
        return false; // gagal baca (misalnya EOF / Ctrl+D / Ctrl+Z)
    }
    hasil = trim(hasil); // bersihkan spasi berlebih di pinggir
    return true;
}

/* membaca bilangan bulat (maksimal 9 digit). Jika bukan angka, ditampilkan
   pesan Gagal dan fungsi mengembalikan false. */
static bool bacaInt(const string &prompt, int &hasil)
{
    string s;
    if (!bacaTeks(prompt, s)) {
        return false;
    }
    size_t i = 0;
    bool negatif = false;
    // Cek tanda + atau - di awal teks
    if (!s.empty() && (s[0] == '-' || s[0] == '+')) {
        negatif = (s[0] == '-');
        i = 1;
    }
    size_t digit = s.size() - i;
    if (digit < 1 || digit > 9) {
        cout << "Gagal. Input harus berupa bilangan bulat (maksimal 9 digit)." << endl;
        return false;
    }
    int nilai = 0;
    // Validasi tiap karakter harus digit '0'-'9' dan rakit angkanya
    for (; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            cout << "Gagal. Input harus berupa bilangan bulat (maksimal 9 digit)." << endl;
            return false;
        }
        nilai = nilai * 10 + (s[i] - '0');
    }
    hasil = negatif ? -nilai : nilai;
    return true;
}

/* membaca pilihan menu, mengembalikan -1 jika tidak valid */
static int bacaPilihan()
{
    int p;
    if (!bacaInt("Pilihan: ", p)) {
        return -1;
    }
    return p;
}

/* ================================================================
   DATA AWAL (Bab 8.4)
   ================================================================ */

// Helper untuk membuat dan memasukkan Hero awal ke ListHero
static void tambahHeroAwal(Dunia &D, int id, const string &nama, int gold)
{
    Infotype_Hero x;
    x.idHero = id;
    x.namaHero = nama;
    x.gold = gold;
    insertLast(D.ListHero, alokasiHero(x));
}

// Helper untuk membuat dan memasukkan Item awal ke Katalog
static void tambahItemAwal(Dunia &D, int id, const string &nama, int harga)
{
    Infotype_Item x;
    x.idItem = id;
    x.namaItem = nama;
    x.hargaGold = harga;
    insertLast(D.Katalog, alokasiItem(x));
}

// Mengisi data bawaan (2 Hero dan 5 item Katalog) sesuai skenario awal
static void isiDataAwal(Dunia &D)
{
    /* I.S. Katalog dan ListHero sudah dibuat (kosong)
       F.S. berisi 2 Hero dan 5 item Katalog sesuai Bab 8.4 */
    tambahHeroAwal(D, 1, "Axe", 1500);
    tambahHeroAwal(D, 2, "Lina", 1200);

    tambahItemAwal(D, 1, "Tango", 90);
    tambahItemAwal(D, 2, "Clarity", 50);
    tambahItemAwal(D, 3, "Magic Stick", 200);
    tambahItemAwal(D, 4, "Boots of Speed", 500);
    tambahItemAwal(D, 5, "Ring of Health", 800);
}

/* ================================================================
   FITUR 1-4: HERO DAN KATALOG
   ================================================================ */

// Fitur 1: menambah Hero baru setelah cek rentang ID, keunikan ID, nama, dan gold
static void fiturTambahHero(Dunia &D)
{
    /* Fitur 1. I.S. sembarang
       F.S. Hero baru masuk ListHero bila ID unik dan semua masukan valid */
    cout << "\n=== Tambah Hero ===" << endl;
    int id, gold;
    string nama;

    if (!bacaInt("ID Hero: ", id)) return;
    if (id <= 0 || id > MAKS_ID) {
        cout << "Gagal. ID Hero harus antara 1 sampai " << MAKS_ID << "." << endl;
        return;
    }
    if (searchHero(D.ListHero, id) != Nil) {
        cout << "Gagal. ID Hero " << id << " sudah dipakai." << endl;
        return;
    }
    if (!bacaTeks("Nama Hero: ", nama)) return;
    if (nama.empty()) {
        cout << "Gagal. Nama Hero tidak boleh kosong." << endl;
        return;
    }
    if (!bacaInt("Gold awal: ", gold)) return;
    if (gold < 0 || gold > MAKS_GOLD) {
        cout << "Gagal. Gold harus antara 0 sampai " << MAKS_GOLD << "." << endl;
        return;
    }

    tambahHeroAwal(D, id, nama, gold);
    cout << "Berhasil. Hero " << nama << " (ID " << id << ") ditambahkan dengan "
         << gold << " gold." << endl;
}

// Fitur 2: menampilkan seluruh Hero beserta gold dan jumlah item yang dibawa
static void fiturLihatHero(Dunia &D)
{
    /* Fitur 2. F.S. semua Hero ditampilkan */
    cout << "\n=== Daftar Hero ===" << endl;
    printInfo(D.ListHero);
}

// Fitur 3: menambah item baru ke Katalog jika ID unik serta nama dan harga valid
static void fiturTambahItemKatalog(Dunia &D)
{
    /* Fitur 3. I.S. sembarang
       F.S. item baru masuk Katalog bila ID unik dan semua masukan valid */
    cout << "\n=== Tambah Item ke Katalog ===" << endl;
    int id, harga;
    string nama;

    if (!bacaInt("ID Item: ", id)) return;
    if (id <= 0 || id > MAKS_ID) {
        cout << "Gagal. ID Item harus antara 1 sampai " << MAKS_ID << "." << endl;
        return;
    }
    if (searchItem(D.Katalog, id) != Nil) {
        cout << "Gagal. ID Item " << id << " sudah dipakai." << endl;
        return;
    }
    if (!bacaTeks("Nama Item: ", nama)) return;
    if (nama.empty()) {
        cout << "Gagal. Nama Item tidak boleh kosong." << endl;
        return;
    }
    if (!bacaInt("Harga (gold): ", harga)) return;
    if (harga <= 0 || harga > MAKS_GOLD) {
        cout << "Gagal. Harga harus antara 1 sampai " << MAKS_GOLD << "." << endl;
        return;
    }

    tambahItemAwal(D, id, nama, harga);
    cout << "Berhasil. Item " << nama << " (ID " << id << ", " << harga
         << " gold) ditambahkan ke Katalog." << endl;
}

// Fitur 4: menampilkan semua item di Katalog
static void fiturLihatKatalog(Dunia &D)
{
    /* Fitur 4. F.S. isi Katalog ditampilkan */
    cout << "\n=== Katalog Item ===" << endl;
    printInfo(D.Katalog);
}

/* ================================================================
   FITUR 10-12: INVENTARIS HERO
   ================================================================ */

// Fitur 10: menampilkan daftar item yang dimiliki Hero tertentu
static void fiturLihatItemHero(Dunia &D)
{
    /* Fitur 10. F.S. item milik Hero ditampilkan, atau pesan gagal bila Hero tidak ada */
    cout << "\n=== Lihat Item Hero ===" << endl;
    int idHero;
    if (!bacaInt("ID Hero: ", idHero)) return;

    Adr_Hero H = searchHero(D.ListHero, idHero);
    if (H == Nil) {
        cout << "Gagal. Hero dengan ID " << idHero << " tidak ditemukan." << endl;
        return;
    }
    cout << "Item milik " << H->info.namaHero << " (" << nbList(H->items) << "/"
         << SLOT_HERO << " slot, gold: " << H->info.gold << "):" << endl;
    printInfo(H->items);
}

// Fitur 11: mengecek apakah Hero dengan idHero memiliki item dengan idItem
static void fiturCariItemHero(Dunia &D)
{
    /* Fitur 11. F.S. ditampilkan apakah Hero memiliki item dengan ID tersebut */
    cout << "\n=== Cari Item Milik Hero ===" << endl;
    int idHero, idItem;
    if (!bacaInt("ID Hero: ", idHero)) return;
    if (!bacaInt("ID Item: ", idItem)) return;

    Adr_Hero H = searchHero(D.ListHero, idHero);
    if (H == Nil) {
        cout << "Gagal. Hero dengan ID " << idHero << " tidak ditemukan." << endl;
        return;
    }
    Adr_Item P = searchItem(H->items, idItem);
    if (P == Nil) {
        cout << "Gagal. " << H->info.namaHero << " tidak memiliki item dengan ID "
             << idItem << "." << endl;
    } else {
        cout << "Berhasil. " << H->info.namaHero << " memiliki " << P->info.namaItem
             << " (ID " << P->info.idItem << ", " << P->info.hargaGold
             << " gold)." << endl;
    }
}

// Fitur 12: memanggil fungsi jualItemHero untuk menjual item Hero
static void fiturJualItemHero(Dunia &D)
{
    /* Fitur 12. F.S. item dijual (gold kembali penuh) bila Hero dan item ada */
    cout << "\n=== Jual Item Hero ===" << endl;
    int idHero, idItem;
    if (!bacaInt("ID Hero: ", idHero)) return;
    if (!bacaInt("ID Item: ", idItem)) return;
    jualItemHero(D.ListHero, idHero, idItem);
}

/* ================================================================
   FITUR 5-9: ANTREAN DAN KURIR  (bagian Oktaviana)
   ================================================================ */

#if ADA_MODUL_OKTAVIANA

// Saat ADA_MODUL_OKTAVIANA == 1, fitur 5-9 memanggil fungsi modul Oktaviana
static void fiturBeliItem(Dunia &D)
{
    /* Fitur 5 (Mekanik 1) */
    cout << "\n=== Beli Item ===" << endl;
    int idHero, idItem;
    if (!bacaInt("ID Hero: ", idHero)) return;
    if (!bacaInt("ID Item: ", idItem)) return;
    beliItem(D.ListHero, D.Katalog, D.Antrean, D.K, D.nomorTiket, idHero, idItem);
}

static void fiturLihatAntrean(Dunia &D)
{
    /* Fitur 6 (Mekanik 1) */
    cout << "\n=== Antrean Pengiriman ===" << endl;
    printInfo(D.Antrean, D.ListHero);
}

static void fiturMuatKurir(Dunia &D)
{
    /* Fitur 7 (Mekanik 2) */
    cout << "\n=== Muat Kurir ===" << endl;
    muatKurir(D.Antrean, D.K);
}

static void fiturJalankanStep(Dunia &D)
{
    /* Fitur 8 (Mekanik 2) */
    cout << "\n=== Jalankan Step ===" << endl;
    jalankanStep(D.K, D.ListHero);
}

static void fiturStatusKurir(Dunia &D)
{
    /* Fitur 9 (Mekanik 2) */
    cout << "\n=== Status Kurir dan Kargo ===" << endl;
    cout << "Status       : " << D.K.statusKurir << endl;
    cout << "Sisa langkah : " << D.K.sisaLangkah << endl;
    cout << "Kargo        :" << endl;
    if (D.K.kargo.first == Nil) {
        cout << "  (kosong)" << endl;
    } else {
        int no = 1;
        Adr_Muatan M = D.K.kargo.first;
        while (M != Nil) {
            Adr_Hero H = searchHero(D.ListHero, M->info.idHero);
            cout << "  " << no << ". " << M->info.item.namaItem << " -> "
                 << (H != Nil ? H->info.namaHero : string("?"))
                 << " (tiket #" << M->info.idRequest << ")" << endl;
            M = M->next;
            no++;
        }
    }
}

#else

// Saat ADA_MODUL_OKTAVIANA == 0, fitur 5-9 aman ditampilkan dengan info belum aktif
static void fiturBelumAktif()
{
    cout << "Fitur ini belum aktif: menunggu modul antrean/kargo/mekanik." << endl;
}

static void fiturBeliItem(Dunia &)       { fiturBelumAktif(); }
static void fiturLihatAntrean(Dunia &)   { fiturBelumAktif(); }
static void fiturMuatKurir(Dunia &)      { fiturBelumAktif(); }
static void fiturJalankanStep(Dunia &)   { fiturBelumAktif(); }
static void fiturStatusKurir(Dunia &)    { fiturBelumAktif(); }

#endif

/* ================================================================
   MENU
   ================================================================ */

// Submenu 1: Hero dan Katalog (fitur 1-4)
static void menuHeroKatalog(Dunia &D)
{
    int p = -1;
    while (p != 0) {
        cout << "\n--- Hero dan Katalog ---" << endl;
        cout << "1. Tambah Hero" << endl;
        cout << "2. Lihat semua Hero" << endl;
        cout << "3. Tambah item ke Katalog" << endl;
        cout << "4. Lihat Katalog" << endl;
        cout << "0. Kembali" << endl;
        p = bacaPilihan();
        if (inputHabis()) return;
        switch (p) {
            case 1: fiturTambahHero(D); break;
            case 2: fiturLihatHero(D); break;
            case 3: fiturTambahItemKatalog(D); break;
            case 4: fiturLihatKatalog(D); break;
            case 0: break;
            default: if (p != -1) cout << "Pilihan tidak valid." << endl;
        }
    }
}

// Submenu 2: Antrean (fitur 5-6)
static void menuAntrean(Dunia &D)
{
    int p = -1;
    while (p != 0) {
        cout << "\n--- Antrean ---" << endl;
        cout << "5. Beli item" << endl;
        cout << "6. Lihat antrean pengiriman" << endl;
        cout << "0. Kembali" << endl;
        p = bacaPilihan();
        if (inputHabis()) return;
        switch (p) {
            case 5: fiturBeliItem(D); break;
            case 6: fiturLihatAntrean(D); break;
            case 0: break;
            default: if (p != -1) cout << "Pilihan tidak valid." << endl;
        }
    }
}

// Submenu 3: Kurir (fitur 7-9)
static void menuKurir(Dunia &D)
{
    int p = -1;
    while (p != 0) {
        cout << "\n--- Kurir ---" << endl;
        cout << "7. Muat kurir" << endl;
        cout << "8. Jalankan step" << endl;
        cout << "9. Lihat status kurir dan kargo" << endl;
        cout << "0. Kembali" << endl;
        p = bacaPilihan();
        if (inputHabis()) return;
        switch (p) {
            case 7: fiturMuatKurir(D); break;
            case 8: fiturJalankanStep(D); break;
            case 9: fiturStatusKurir(D); break;
            case 0: break;
            default: if (p != -1) cout << "Pilihan tidak valid." << endl;
        }
    }
}

// Submenu 4: Inventaris Hero (fitur 10-12)
static void menuInventaris(Dunia &D)
{
    int p = -1;
    while (p != 0) {
        cout << "\n--- Inventaris Hero ---" << endl;
        cout << "10. Lihat item Hero" << endl;
        cout << "11. Cari item milik Hero" << endl;
        cout << "12. Jual item Hero" << endl;
        cout << "0. Kembali" << endl;
        p = bacaPilihan();
        if (inputHabis()) return;
        switch (p) {
            case 10: fiturLihatItemHero(D); break;
            case 11: fiturCariItemHero(D); break;
            case 12: fiturJualItemHero(D); break;
            case 0: break;
            default: if (p != -1) cout << "Pilihan tidak valid." << endl;
        }
    }
}

/* ================================================================
   PEMBERSIHAN MEMORI: setiap alokasi punya dealokasi
   ================================================================ */

// Menghapus dan mendealokasi seluruh node pada satu List_Item
static void bersihkanList(List_Item &L)
{
    Adr_Item P;
    while (L.first != Nil) {
        deleteFirst(L, P);
        dealokasi(P);
    }
}

// Membersihkan seluruh memori dinamis yang teralokasi selama program jalan
static void bersihkanSemua(Dunia &D)
{
    /* F.S. seluruh memori dinamis Katalog, Hero (beserta items), antrean, dan kargo dilepas */
    bersihkanList(D.Katalog); // lepas semua item di Katalog

    // Lepas tiap Hero beserta seluruh item di dalam kantongnya
    while (D.ListHero.first != Nil) {
        Adr_Hero H = D.ListHero.first;
        D.ListHero.first = H->next;
        bersihkanList(H->items);
        dealokasi(H);
    }

#if ADA_MODUL_OKTAVIANA
    // Jika modul Oktaviana aktif, bersihkan juga antrean dan kargo
    Adr_Request R;
    while (!isEmpty(D.Antrean)) {
        dequeue(D.Antrean, R);
        dealokasi(R);
    }
    while (D.K.kargo.first != Nil) {
        Adr_Muatan M = D.K.kargo.first;
        D.K.kargo.first = M->next;
        delete M;
    }
#endif
}

/* ================================================================
   PROGRAM UTAMA
   ================================================================ */

int main()
{
    Dunia D;
    createList(D.Katalog);
    createList(D.ListHero);
#if ADA_MODUL_OKTAVIANA
    createQueue(D.Antrean);
    createCourier(D.K);
    D.nomorTiket = 1;
#endif
    isiDataAwal(D);

    int p = -1;
    // Loop menu utama sampai pengguna memilih 0 (Keluar) atau input habis
    while (p != 0) {
        cout << "\n==============================" << endl;
        cout << "  SIMULASI DOTA 2 COURIER" << endl;
        cout << "==============================" << endl;
        cout << "1. Hero dan Katalog   (fitur 1-4)" << endl;
        cout << "2. Antrean            (fitur 5-6)" << endl;
        cout << "3. Kurir              (fitur 7-9)" << endl;
        cout << "4. Inventaris Hero    (fitur 10-12)" << endl;
        cout << "0. Keluar" << endl;
        p = bacaPilihan();
        if (inputHabis()) break;
        switch (p) {
            case 1: menuHeroKatalog(D); break;
            case 2: menuAntrean(D); break;
            case 3: menuKurir(D); break;
            case 4: menuInventaris(D); break;
            case 0: cout << "Sampai jumpa." << endl; break;
            default: if (p != -1) cout << "Pilihan tidak valid." << endl;
        }
    }

    bersihkanSemua(D); // pastikan semua memori dibebaskan sebelum program selesai
    return 0;
}
