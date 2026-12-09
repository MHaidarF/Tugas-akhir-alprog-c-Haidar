1. Analisis masalah
Penjual makanan kecil sering mencatat pesanan secara manual. Akibatnya pesanan tercecer, total harian sulit dihitung, dan pesanan pelanggan tertentu sulit dicari. Pengguna: penjual di warung/kantin kecil.

2. Bukti empathize
Berdasarkan pengamatan saya, pencatatan pesanan makanan secara manual dapat menimbulkan kesalahan saat pesanan sedang ramai. Penjual perlu mencatat menu, jumlah pesanan, dan total harga dengan teliti. Sistem pemesanan sederhana diharapkan dapat membantu proses tersebut menjadi lebih mudah dan teratur.

3. Solusi dan batasan
Program terminal berbahasa C yang mencatat pesanan, menghitung total, merekap pendapatan, mengurutkan, dan mencari pesanan. Batasan: tanpa pembayaran online, GUI, database, login, dan penyimpanan file.

4. Rancangan data
Dua struct: `Menu` (nama, harga) dan `Pesanan` (id, pelanggan, idxMenu, jumlah, total, selesai). Pesanan disimpan di array of struct berkapasitas 50 dengan penghitung `n`. Menu disimpan di array `daftarMenu`.

5. Pembagian fungsi
Lihat `docs/rancangan.md`. Fungsi dibagi menurut tanggung jawab: input/validasi, tampilan, fitur utama (tambah, tampil, rekap, urut, cari, status, hapus), dan fungsi bantu.

6. Algoritma
- Rekap: satu loop menjumlahkan total, mencari total terbesar, menghitung status selesai, dan menjumlah porsi per menu.
- Hapus: mencari indeks ID, menggeser data setelahnya ke kiri, lalu mengurangi `n`.

7. Pemilihan algoritma sorting
Bubble sort dipilih karena sederhana, mudah dijelaskan, dan cukup untuk data kecil (maksimal 50). Kompleksitasnya O(n²), tetapi pada n = 50 waktunya tidak terasa. Sorting berguna agar pesanan bernilai terbesar bisa diprioritaskan atau daftar mudah dibaca urut nama. Yang ditukar adalah seluruh struct agar atribut satu pesanan tetap utuh.

8. Pemilihan algoritma searching
Sequential search dipilih karena data tidak terurut berdasarkan kunci pencarian (nama atau ID), sedangkan binary search mensyaratkan data terurut menurut kunci yang dicari. Untuk n kecil, sequential search cukup cepat. Satu pelanggan dapat punya beberapa pesanan, sehingga pencarian menampilkan semua yang cocok. Perbandingan teks memakai fungsi buatan sendiri `samaTanpaHuruf` agar huruf besar/kecil tidak berpengaruh.

9. Batasan
Data hilang saat program ditutup, kapasitas 50 pesanan, satu menu per pesanan, menu tetap di kode, dan pencarian nama harus sama persis.
