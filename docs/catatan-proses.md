Entri 1: Tahap usulan masalah (2 Desember 2026)
Pekerjaan: memilih tema pemesanan makanan dan menentukan struct serta fitur.
Keputusan: sorting berdasarkan total, searching berdasarkan nama.
Perubahan: rencana awal hanya sorting berdasarkan total dan pencarian berdasarkan nama; versi akhir menambah sorting berdasarkan nama (A-Z) dan pencarian berdasarkan ID.

Entri 2: Tahap rancangan dan progres (4-7 Desember 2026)
Pekerjaan: membuat kerangka program dan menjalankan menu utama.
Kendala: input nama terbaca kosong jika memakai scanf karena karakter Enter tertinggal di buffer.
Perbaikan: beralih ke fgets + strcspn (fungsi bacaTeks).
Sebelum: scanf("%d", &x); scanf("%s", nama);
Sesudah: fgets(out, ukuran, stdin); out[strcspn(out, "\n")] = '\0';

Entri 3: Tahap hasil akhir (8-9 Desember 2026)
Pekerjaan: menguji kasus, melengkapi dokumentasi, merekam video.
Keputusan: pencarian nama dibuat tanpa membedakan huruf besar/kecil agar "andi" tetap menemukan "Andi".
Perubahan: kerangka awal hanya 5 menu; versi akhir menjadi 7 menu dengan tambahan fitur tandai pesanan selesai dan hapus pesanan, serta rekap yang menampilkan menu terlaris.
