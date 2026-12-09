# Pengujian

**Lingkungan Pengujian:**
- Compiler: GCC 16.2.0
- Sistem Operasi: Windows 11 64-bit

| No | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|---|---|---|---|---|---|
| 1 | Alur normal: tambah pesanan (Fani, menu 1, jumlah 2), lalu tampilkan | Tercatat sebagai #6, total Rp30000, muncul di tabel | | | |
| 2 | Belum ada data: hapus kelima data contoh (menu 7, ID 1-5), lalu pilih menu 2 | "Belum ada data pesanan." | | | |
| 3 | Cari nama "Andi" (menu 5 lalu 1) | Pesanan #1 Andi tampil, "Ditemukan 1 data." | | | |
| 4 | Cari nama "Zzz" | "Data tidak ditemukan." | | | |
| 5 | Urutkan total (menu 4 lalu 1) dari data awal | Urutan total: 36000, 30000, 20000, 17000, 12000 | | | |
| 6 | Urutkan nama (menu 4 lalu 2) | Andi, Budi, Citra, Dina, Eko | | | |
| 7 | Menu utama: ketik `99` lalu `abc` | Pesan "Input tidak valid", diulang | | | |
| 8 | Tambah pesanan dengan jumlah `0` lalu `-3` | Ditolak, diminta ulang | | | |
| 9 | Tambah pesanan dengan nama kosong (hanya Enter) | "Teks tidak boleh kosong!", diulang | | | |
| 10 | Tambah pesanan sampai 50 | "Kapasitas penuh! Maksimal 50 pesanan." | | | |
| 11 | Tandai selesai ID 1, lalu rekap | Status #1 Selesai, rekap "Selesai / Proses: 1 / 4" | | | |
| 12 | Cari ID 99 | "Data tidak ditemukan." | | | |
