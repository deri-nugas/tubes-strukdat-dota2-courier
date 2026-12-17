# Tubes Struktur Data 
# Simulasi DOTA 2 Courier

Simulasi berbasis console (C++, Code::Blocks) untuk mekanik *Courier Delivery* pada Dota 2.
Hero membeli item, tiket pembelian masuk antrean, kurir memuat tiket ke kargo, berjalan
beberapa langkah, lalu menyerahkan item ke inventaris Hero tujuan.

Tugas Besar 1 Struktur Data, Kelompok 2, Program Studi PJJ Informatika, Telkom University.

| Nama | NIM |
| :--- | :--- |
| Azza Insanul Khalis | 103042500040 |
| Oktaviana Deri | 103042500035 |

## Struktur Data yang Dipakai

| Struktur | Dipakai untuk |
| :--- | :--- |
| Queue berbasis Doubly Linked List (`head`, `tail`) | Antrean tiket pengiriman |
| Singly Linked List | Kargo kurir (`List_Muatan`) |
| Multi Linked List relasi M-N | `List_Hero` (induk), Katalog, dan `items` milik tiap Hero (`List_Item`) |

Tidak memakai `std::vector`, `list`, `queue`, `stack`, `map`, `set`, `sort`, maupun `find`.

## Cara Build dan Menjalankan

1. Clone repo, lalu buka `src/courier.cbp` lewat **File > Open** di Code::Blocks.
2. Tekan **Build and Run (F9)**. Compiler flag (`-Wall -Wextra -std=c++11`) sudah diatur di proyek.

## Struktur Folder

```
src/
  tipe.h                      tipe data dan konstanta (Bab 4)
  item_list.h / .cpp          ADT List_Item (Katalog dan items Hero)
  hero_list.h / .cpp          ADT List_Hero, jualItemHero, serahkanMuatan
  queue.h / .cpp              ADT Queue (Doubly Linked List)
  kargo.h / .cpp              ADT kargo (List_Muatan) dan createCourier
  mekanik1.h / .cpp           beliItem, cekSlotHero, hitungTiketHero
  mekanik2.h / .cpp           muatKurir, jalankanStep
  main.cpp                    menu, data awal, dan alur program
  courier.cbp                 proyek Code::Blocks
docs/
  catatan_kendala.md          bug dan solusinya
  catatan_ai.md               catatan penggunaan AI
COMMIT_LOG.md                 ringkasan setiap sesi kerja
```

## Konstanta Sistem

| Konstanta | Nilai | Arti |
| :--- | :--- | :--- |
| `KAPASITAS_KURIR` | 6 | maksimal tiket di kargo |
| `SLOT_HERO` | 9 | maksimal item di inventaris Hero |
| `JARAK_TRIP` | 3 | jumlah step satu perjalanan |

Konstanta ada di `src/tipe.h` dan bisa dikecilkan saat demo (misalnya `SLOT_HERO` menjadi 2).

## Fitur Menu

| No | Fitur | Mekanik |
| :--- | :--- | :--- |
| 1 | Tambah Hero | Pendukung |
| 2 | Lihat semua Hero | Pendukung |
| 3 | Tambah item ke Katalog | Pendukung |
| 4 | Lihat Katalog | Pendukung |
| 5 | Beli item | 1 |
| 6 | Lihat antrean pengiriman | 1 |
| 7 | Muat kurir | 2 |
| 8 | Jalankan step | 2 |
| 9 | Lihat status kurir dan kargo | 2 |
| 10 | Lihat item Hero | Pendukung |
| 11 | Cari item milik Hero | Pendukung |
| 12 | Jual item Hero | Pendukung |

Menu utama: 1 Hero dan Katalog (fitur 1-4), 2 Antrean (fitur 5-6), 3 Kurir (fitur 7-9),
4 Inventaris Hero (fitur 10-12), 0 Keluar.

## Data Awal

- Hero: 1 Axe (1500 gold), 2 Lina (1200 gold)
- Katalog: 1 Tango (90), 2 Clarity (50), 3 Magic Stick (200), 4 Boots of Speed (500), 5 Ring of Health (800)

## Aturan Perilaku Program

- `nomorTiket` mulai dari 1 dan hanya naik kalau tiket berhasil dibuat.
- Menjual item mengembalikan gold penuh sesuai `hargaGold`.
- `idHero` dan `idItem` harus unik.
- Pesan hasil diawali `Berhasil.` atau `Gagal.`
- Nama dibaca dengan `getline`. Input yang salah (huruf, kosong, terlalu panjang) ditolak dan tidak membuat program crash.

## Skenario Demo

1. Lihat Hero dan Katalog.
2. Axe membeli Tango dan Boots of Speed, Lina membeli Clarity.
3. Lihat antrean (3 tiket, urutan sesuai pembelian).
4. Muat kurir, lalu lihat status kurir dan kargo.
5. Jalankan step sampai `sisaLangkah` 0, lalu lihat item Axe dan Lina.
6. Kecilkan `SLOT_HERO` (misalnya 2) untuk menunjukkan pembelian yang ditolak karena slot penuh.
7. Jual satu item, lalu cari item milik Hero.

## Pembagian Tugas

| Anggota | Bagian |
| :--- | :--- |
| Oktaviana Deri | ADT Queue DLL dan kargo, `createCourier`, `beliItem`, `cekSlotHero`, `hitungTiketHero`, `muatKurir`, `jalankanStep`, menu 5-9, Laporan Bab 1-4 |
| Azza Insanul Khalis | `List_Item`, `List_Hero`, `deleteByID_Item`, `jualItemHero`, `serahkanMuatan`, menu 1-4 dan 10-12, `main.cpp`, data awal, Laporan Bab 5-8, README |

## Aturan Git Kelompok

- Kerja hanya di file bagian sendiri, urutan: `git pull`, kerjakan, `git add <nama file>`, `git commit`, `git push`.
- Tidak memakai `git add .` supaya `courier.cbp` tidak ikut berubah tanpa sengaja.
- Jangan push kode yang tidak bisa di-Build.
