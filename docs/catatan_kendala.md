# Catatan Kendala

Dokumentasi kendala teknis dan solusinya selama pengerjaan tugas besar.

| Tanggal | Kendala | Solusi | Status |
| :--- | :--- | :--- | :--- |
| 17 Des 2026 | `main.cpp` perlu memanggil fungsi modul kak Oktaviana (`createQueue`, `createCourier`, `beliItem`, `muatKurir`, `jalankanStep`), padahal `queue.cpp`, `kargo.cpp`, `mekanik1.cpp`, dan `mekanik2.cpp` belum diisi sehingga Build gagal dengan *undefined reference*. | Dipasang sakelar `ADA_MODUL_OKTAVIANA` di bagian atas `main.cpp`. Nilai 0: menu 5-9 menampilkan pesan "belum aktif" dan proyek tetap bisa di-Build. Nilai 1: menu 5-9 aktif. Diubah ke 1 setelah modul Oktaviana di-pull. | Menunggu modul Oktaviana |
| 17 Des 2026 | Sisa komentar uji coba tertinggal di `item_list.h` dan `hero_list.cpp`. | Dihapus saat file diisi. Prototype fungsi tidak diubah. | Selesai |
| 17 Des 2026 | Input angka yang salah (huruf, kosong, terlalu panjang) bisa membuat `cin >>` gagal dan program berulang tanpa henti. | Semua masukan dibaca per baris dengan `getline`, angka divalidasi manual (maksimal 9 digit), dan akhir input (EOF) ditangani agar program keluar normal. | Selesai |
