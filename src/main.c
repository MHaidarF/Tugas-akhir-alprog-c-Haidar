/*
 * Tugas Akhir Algoritma dan Pemrograman C
 * Sistem Pemesanan Makanan Online (versi terminal)
 *
 * Fitur: tambah, tampil, rekap, urut (bubble sort, 2 kriteria),
 *        cari (sequential search, 2 kriteria), ubah status, hapus.
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PESANAN 50
#define JML_MENU 5
#define MAX_JUMLAH 50

typedef struct {
    char nama[30];
    int harga;
} Menu;

typedef struct {
    int id;
    char pelanggan[30];
    int idxMenu;
    int jumlah;
    int total;
    int selesai; /* 0 = diproses, 1 = selesai */
} Pesanan;

Menu daftarMenu[JML_MENU] = {
    {"Nasi Goreng", 15000},
    {"Mie Ayam", 12000},
    {"Ayam Geprek", 17000},
    {"Es Teh", 4000},
    {"Es Jeruk", 6000}
};

/* ================= INPUT HELPER ================= */

/* Membaca angka dalam rentang [min, max]; mengulang sampai valid. */
int bacaAngka(const char *prompt, int min, int max) {
    char buf[50];
    int x;
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) != NULL &&
            sscanf(buf, "%d", &x) == 1 && x >= min && x <= max) {
            return x;
        }
        printf("Input tidak valid! Masukkan angka %d-%d.\n", min, max);
    }
}

/* Membaca teks (satu baris), menolak teks kosong. */
void bacaTeks(const char *prompt, char *out, int ukuran) {
    do {
        printf("%s", prompt);
        if (fgets(out, ukuran, stdin) == NULL) {
            out[0] = '\0';
        }
        out[strcspn(out, "\n")] = '\0';
        if (out[0] == '\0') {
            printf("Teks tidak boleh kosong!\n");
        }
    } while (out[0] == '\0');
}

/* ================= FUNGSI BANTU ================= */

/* Membandingkan dua string tanpa membedakan huruf besar/kecil. */
int samaTanpaHuruf(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}

void garis(void) {
    printf("------------------------------------------------------------------\n");
}

void cetakBaris(Pesanan p) {
    printf("%-4d %-15s %-15s %-5d Rp%-8d %s\n", p.id, p.pelanggan,
           daftarMenu[p.idxMenu].nama, p.jumlah, p.total,
           p.selesai ? "Selesai" : "Diproses");
}

void cetakHeader(void) {
    garis();
    printf("%-4s %-15s %-15s %-5s %-10s %s\n",
           "ID", "Pelanggan", "Menu", "Jml", "Total", "Status");
    garis();
}

/* ================= FITUR UTAMA ================= */

void tampilMenu(void) {
    printf("\n=== DAFTAR MENU ===\n");
    for (int i = 0; i < JML_MENU; i++) {
        printf("%d. %-15s Rp%d\n", i + 1, daftarMenu[i].nama, daftarMenu[i].harga);
    }
}

void tambahPesanan(Pesanan data[], int *n, int *nextId) {
    if (*n >= MAX_PESANAN) {
        printf("Kapasitas penuh! Maksimal %d pesanan.\n", MAX_PESANAN);
        return;
    }
    Pesanan p;
    p.id = (*nextId)++;
    bacaTeks("Nama pelanggan: ", p.pelanggan, sizeof(p.pelanggan));
    tampilMenu();
    p.idxMenu = bacaAngka("Pilih menu (nomor): ", 1, JML_MENU) - 1;
    p.jumlah = bacaAngka("Jumlah (1-50): ", 1, MAX_JUMLAH);
    p.total = daftarMenu[p.idxMenu].harga * p.jumlah;
    p.selesai = 0;
    data[(*n)++] = p;
    printf("Pesanan #%d tercatat. Total: Rp%d\n", p.id, p.total);
}

void tampilPesanan(Pesanan data[], int n) {
    if (n == 0) {
        printf("Belum ada data pesanan.\n");
        return;
    }
    cetakHeader();
    for (int i = 0; i < n; i++) {
        cetakBaris(data[i]);
    }
    garis();
    printf("Jumlah data: %d dari kapasitas %d\n", n, MAX_PESANAN);
}

/* Pengolahan data: rekap pendapatan, rata-rata, terbesar, status, menu terlaris. */
void rekapPesanan(Pesanan data[], int n) {
    if (n == 0) {
        printf("Belum ada data untuk direkap.\n");
        return;
    }
    int sum = 0, maks = 0, selesai = 0;
    int porsi[JML_MENU] = {0};

    for (int i = 0; i < n; i++) {
        sum += data[i].total;
        if (data[i].total > data[maks].total) {
            maks = i;
        }
        if (data[i].selesai) {
            selesai++;
        }
        porsi[data[i].idxMenu] += data[i].jumlah;
    }

    int terlaris = 0;
    for (int m = 1; m < JML_MENU; m++) {
        if (porsi[m] > porsi[terlaris]) {
            terlaris = m;
        }
    }

    printf("\n=== REKAP PESANAN ===\n");
    printf("Jumlah pesanan    : %d\n", n);
    printf("Selesai / Proses  : %d / %d\n", selesai, n - selesai);
    printf("Total pendapatan  : Rp%d\n", sum);
    printf("Rata-rata/pesanan : Rp%d\n", sum / n);
    printf("Pesanan terbesar  : #%d (%s) Rp%d\n",
           data[maks].id, data[maks].pelanggan, data[maks].total);
    printf("Menu terlaris     : %s (%d porsi)\n",
           daftarMenu[terlaris].nama, porsi[terlaris]);
    printf("\nPorsi terjual per menu:\n");
    for (int m = 0; m < JML_MENU; m++) {
        printf("  %-15s : %d\n", daftarMenu[m].nama, porsi[m]);
    }
}

/* ================= SORTING (bubble sort) =================
 * mode 1: total terbesar -> terkecil
 * mode 2: nama pelanggan A -> Z
 * Setiap putaran, elemen "terburuk" mengendap ke ujung array. */
void urutkanPesanan(Pesanan data[], int n, int mode) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            int tukar = 0;
            if (mode == 1) {
                tukar = data[j].total < data[j + 1].total;
            } else {
                tukar = strcmp(data[j].pelanggan, data[j + 1].pelanggan) > 0;
            }
            if (tukar) {
                Pesanan tmp = data[j]; /* tukar seluruh struct */
                data[j] = data[j + 1];
                data[j + 1] = tmp;
            }
        }
    }
}

/* ================= SEARCHING (sequential search) =================
 * mode 1: nama pelanggan (tanpa membedakan huruf besar/kecil)
 * mode 2: ID pesanan
 * Mengembalikan jumlah data yang ditemukan. */
int cariPesanan(Pesanan data[], int n, int mode, const char *nama, int id) {
    int ketemu = 0;
    for (int i = 0; i < n; i++) {
        int cocok;
        if (mode == 1) {
            cocok = samaTanpaHuruf(data[i].pelanggan, nama);
        } else {
            cocok = (data[i].id == id);
        }
        if (cocok) {
            if (ketemu == 0) {
                cetakHeader();
            }
            cetakBaris(data[i]);
            ketemu++;
        }
    }
    if (ketemu == 0) {
        printf("Data tidak ditemukan.\n");
    } else {
        garis();
        printf("Ditemukan %d data.\n", ketemu);
    }
    return ketemu;
}

/* Mencari indeks array dari sebuah ID; -1 jika tidak ada. */
int cariIndeksId(Pesanan data[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (data[i].id == id) {
            return i;
        }
    }
    return -1;
}

void ubahStatus(Pesanan data[], int n) {
    if (n == 0) {
        printf("Belum ada data pesanan.\n");
        return;
    }
    int id = bacaAngka("ID pesanan yang diselesaikan: ", 1, 9999);
    int idx = cariIndeksId(data, n, id);
    if (idx == -1) {
        printf("ID %d tidak ditemukan.\n", id);
    } else if (data[idx].selesai) {
        printf("Pesanan #%d sudah berstatus Selesai.\n", id);
    } else {
        data[idx].selesai = 1;
        printf("Pesanan #%d (%s) ditandai Selesai.\n", id, data[idx].pelanggan);
    }
}

void hapusPesanan(Pesanan data[], int *n) {
    if (*n == 0) {
        printf("Belum ada data pesanan.\n");
        return;
    }
    int id = bacaAngka("ID pesanan yang dihapus: ", 1, 9999);
    int idx = cariIndeksId(data, *n, id);
    if (idx == -1) {
        printf("ID %d tidak ditemukan.\n", id);
        return;
    }
    for (int i = idx; i < *n - 1; i++) {
        data[i] = data[i + 1]; /* geser data ke kiri */
    }
    (*n)--;
    printf("Pesanan #%d dihapus.\n", id);
}

void isiDataContoh(Pesanan data[], int *n, int *nextId) {
    const char *nm[5] = {"Andi", "Budi", "Citra", "Dina", "Eko"};
    int mn[5] = {0, 2, 1, 3, 4};
    int jm[5] = {2, 1, 3, 5, 2};
    for (int i = 0; i < 5; i++) {
        data[*n].id = (*nextId)++;
        strcpy(data[*n].pelanggan, nm[i]);
        data[*n].idxMenu = mn[i];
        data[*n].jumlah = jm[i];
        data[*n].total = daftarMenu[mn[i]].harga * jm[i];
        data[*n].selesai = 0;
        (*n)++;
    }
}

/* ================= SUBMENU & MAIN ================= */

void menuUrut(Pesanan data[], int n) {
    if (n == 0) {
        printf("Belum ada data untuk diurutkan.\n");
        return;
    }
    printf("\nUrutkan berdasarkan:\n1. Total (terbesar -> terkecil)\n"
           "2. Nama pelanggan (A -> Z)\n");
    int mode = bacaAngka("Pilihan: ", 1, 2);
    urutkanPesanan(data, n, mode);
    printf("Data berhasil diurutkan.\n");
    tampilPesanan(data, n);
}

void menuCari(Pesanan data[], int n) {
    if (n == 0) {
        printf("Belum ada data untuk dicari.\n");
        return;
    }
    printf("\nCari berdasarkan:\n1. Nama pelanggan\n2. ID pesanan\n");
    int mode = bacaAngka("Pilihan: ", 1, 2);
    if (mode == 1) {
        char nama[30];
        bacaTeks("Nama dicari: ", nama, sizeof(nama));
        cariPesanan(data, n, 1, nama, 0);
    } else {
        int id = bacaAngka("ID dicari: ", 1, 9999);
        cariPesanan(data, n, 2, "", id);
    }
}

int main(void) {
    Pesanan data[MAX_PESANAN];
    int n = 0, nextId = 1, pilih;

    isiDataContoh(data, &n, &nextId);

    do {
        printf("\n=== SISTEM PEMESANAN MAKANAN ===\n"
               "1. Tambah pesanan\n"
               "2. Tampilkan pesanan\n"
               "3. Rekap pendapatan\n"
               "4. Urutkan pesanan\n"
               "5. Cari pesanan\n"
               "6. Tandai pesanan selesai\n"
               "7. Hapus pesanan\n"
               "0. Keluar\n");
        pilih = bacaAngka("Pilihan: ", 0, 7);
        switch (pilih) {
            case 1: tambahPesanan(data, &n, &nextId); break;
            case 2: tampilPesanan(data, n); break;
            case 3: rekapPesanan(data, n); break;
            case 4: menuUrut(data, n); break;
            case 5: menuCari(data, n); break;
            case 6: ubahStatus(data, n); break;
            case 7: hapusPesanan(data, &n); break;
            case 0: printf("Terima kasih!\n"); break;
        }
    } while (pilih != 0);

    return 0;
}