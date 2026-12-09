# Rancangan

## Struct
- `Menu`: `nama` (char[30]), `harga` (int)
- `Pesanan`: `id`, `pelanggan` (char[30]), `idxMenu`, `jumlah`, `total`, `selesai` (0 = diproses, 1 = selesai)

Data disimpan di `Pesanan data[50]` dengan penghitung `n` (jumlah data terisi).

## Daftar fungsi
| Fungsi | Tanggung jawab |
|---|---|
| `bacaAngka` | membaca angka dengan validasi rentang |
| `bacaTeks` | membaca teks, menolak kosong |
| `samaTanpaHuruf` | membandingkan teks tanpa membedakan huruf besar/kecil |
| `tampilMenu` | menampilkan daftar menu |
| `tambahPesanan` | menambah pesanan, cek kapasitas |
| `tampilPesanan` | menampilkan semua pesanan, cek kosong |
| `rekapPesanan` | total, rata-rata, terbesar, status, menu terlaris |
| `urutkanPesanan` | bubble sort (2 kriteria) |
| `cariPesanan` | sequential search (2 kriteria) |
| `cariIndeksId` | mencari posisi array dari ID |
| `ubahStatus` | menandai pesanan selesai |
| `hapusPesanan` | menghapus dan menggeser data |
| `isiDataContoh` | mengisi 5 data demo |
| `menuUrut`, `menuCari` | submenu pemilihan kriteria |
| `cetakBaris`, `cetakHeader`, `garis` | tampilan tabel |


## Pseudocode sorting (bubble sort)
```
untuk i dari 0 sampai n-2:
    untuk j dari 0 sampai n-2-i:
        jika data[j] dan data[j+1] urutannya salah (menurut kriteria):
            tukar data[j] dengan data[j+1]
```

## Pseudocode searching (sequential search)
```
ketemu = 0
untuk i dari 0 sampai n-1:
    jika data[i] cocok dengan kunci:
        tampilkan data[i]
        ketemu = ketemu + 1
jika ketemu = 0: tampilkan "tidak ditemukan"
kembalikan ketemu
```

