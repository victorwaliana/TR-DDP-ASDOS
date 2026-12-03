#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAMU 50
#define HARGA_PER_MALAM 350000 // Tarif per malam (Rp 350.000)

// ==========================================
// STRUKTUR DATA TAMU RESERVASI
// ==========================================

struct TamuReservasi {
    int noKamar;
    char nama[50];
    int lamaMenginap;
    long totalBiaya;
};

// Variabel global untuk menampung data reservasi
struct TamuReservasi daftarTamu[MAX_TAMU];
int jumlahTamuReservasi = 0;

// ==========================================
// DEKLARASI FUNGSI
// ==========================================

void menuHotel(void);
void tampilkanMenuUtama(void);

void fungsiTambahTamu(void);
void fungsiLihatSemuaTamu(void);
void fungsiUbahLamaMenginap(void);
void fungsiCheckOutTamu(void);

void infoAuthor(void);
void fiturHotel(void);

int inputAngkaReservasi(void);

// ==========================================
// MEMBACA INPUT ANGKA
// ==========================================

int inputAngkaReservasi(void) {
    char input[100];
    int angka;
    char sisa;

    if (fgets(input, sizeof(input), stdin) == NULL) {
        return -1;
    }

    if (sscanf(input, "%d %c", &angka, &sisa) != 1) {
        return -1;
    }

    return angka;
}

// ==========================================
// FUNGSI MENU HOTEL
// ==========================================

void menuHotel(void) {
    int pilihan;

    do {
        tampilkanMenuUtama();

        printf("Pilih menu (1-7): ");
        pilihan = inputAngkaReservasi();

        switch (pilihan) {

            case 1:
                fungsiTambahTamu();
                break;

            case 2:
                fungsiLihatSemuaTamu();
                break;

            case 3:
                fungsiUbahLamaMenginap();
                break;

            case 4:
                fungsiCheckOutTamu();
                break;

            case 5:
                infoAuthor();
                break;

            case 6:
                fiturHotel();
                break;

            case 7:
                printf("\nKembali ke Menu Utama...\n");
                return;

            default:
                printf("\n[!] Pilihan tidak valid. Silakan pilih angka 1-7.\n");
        }

    } while (pilihan != 7);
}

// ==========================================
// MENAMPILKAN MENU HOTEL
// ==========================================

void tampilkanMenuUtama(void) {
    printf("\n============================================\n");
    printf("      SISTEM RESERVASI & TAMU HOTEL\n");
    printf("============================================\n");
    printf("1. Tambah Tamu\n");
    printf("2. Lihat Semua Tamu\n");
    printf("3. Ubah Lama Menginap\n");
    printf("4. Check-Out / Hapus Tamu\n");
    printf("5. Author\n");
    printf("6. Pengelolaan Tamu\n");
    printf("7. Kembali ke Menu Utama\n");
    printf("--------------------------------------------\n");
}

// ==========================================
// FUNGSI 1: TAMBAH TAMU
// ==========================================

void fungsiTambahTamu(void) {

    if (jumlahTamuReservasi >= MAX_TAMU) {
        printf("\n[!] Kapasitas hotel sudah penuh!\n");
        return;
    }

    struct TamuReservasi t;

    printf("\n--- TAMBAH TAMU BARU ---\n");

    printf("Nomor Kamar   : ");
    t.noKamar = inputAngkaReservasi();

    if (t.noKamar <= 0) {
        printf("[!] Nomor kamar tidak valid!\n");
        return;
    }

    for (int i = 0; i < jumlahTamuReservasi; i++) {

        if (daftarTamu[i].noKamar == t.noKamar) {
            printf("[!] Maaf, kamar nomor %d sudah terisi.\n",
                   t.noKamar);
            return;
        }
    }

    printf("Nama Tamu     : ");

    if (fgets(t.nama, sizeof(t.nama), stdin) == NULL) {
        return;
    }

    t.nama[strcspn(t.nama, "\n")] = '\0';

    if (strlen(t.nama) == 0) {
        printf("[!] Nama tamu tidak boleh kosong!\n");
        return;
    }

    printf("Lama Menginap (malam): ");
    t.lamaMenginap = inputAngkaReservasi();

    if (t.lamaMenginap <= 0) {
        printf("[!] Lama menginap tidak valid!\n");
        return;
    }

    t.totalBiaya =
        (long)t.lamaMenginap * HARGA_PER_MALAM;

    daftarTamu[jumlahTamuReservasi] = t;
    jumlahTamuReservasi++;

    printf("[v] Tamu berhasil ditambahkan! Total biaya: Rp %ld\n",
           t.totalBiaya);
}

// ==========================================
// FUNGSI 2: LIHAT SEMUA TAMU
// ==========================================

void fungsiLihatSemuaTamu(void) {

    printf("\n--- DAFTAR TAMU MENGINAP ---\n");

    if (jumlahTamuReservasi == 0) {
        printf("Belum ada tamu yang terdaftar.\n");
        return;
    }

    printf("%-10s | %-20s | %-12s | %-15s\n",
           "No Kamar", "Nama Tamu",
           "Lama (Malam)", "Total Biaya");

    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < jumlahTamuReservasi; i++) {

        printf("%-10d | %-20s | %-12d | Rp %-12ld\n",
               daftarTamu[i].noKamar,
               daftarTamu[i].nama,
               daftarTamu[i].lamaMenginap,
               daftarTamu[i].totalBiaya);
    }
}

// ==========================================
// FUNGSI 3: UBAH LAMA MENGINAP
// ==========================================

void fungsiUbahLamaMenginap(void) {

    if (jumlahTamuReservasi == 0) {
        printf("\n[!] Tidak ada data tamu untuk diubah.\n");
        return;
    }

    int cariKamar;
    int ditemukan = 0;

    printf("\n--- UBAH LAMA MENGINAP ---\n");
    printf("Masukkan Nomor Kamar tamu: ");

    cariKamar = inputAngkaReservasi();

    if (cariKamar <= 0) {
        printf("[!] Nomor kamar tidak valid!\n");
        return;
    }

    for (int i = 0; i < jumlahTamuReservasi; i++) {

        if (daftarTamu[i].noKamar == cariKamar) {

            printf("Tamu ditemukan: %s (Lama menginap saat ini: %d malam)\n",
                   daftarTamu[i].nama,
                   daftarTamu[i].lamaMenginap);

            printf("Masukkan lama menginap baru (malam): ");

            int lamaBaru = inputAngkaReservasi();

            if (lamaBaru <= 0) {
                printf("[!] Lama menginap tidak valid!\n");
                return;
            }

            daftarTamu[i].lamaMenginap = lamaBaru;

            daftarTamu[i].totalBiaya =
                (long)lamaBaru * HARGA_PER_MALAM;

            printf("[v] Data berhasil diperbarui! Total biaya baru: Rp %ld\n",
                   daftarTamu[i].totalBiaya);

            ditemukan = 1;
            break;
        }
    }

    if (!ditemukan) {
        printf("[!] Kamar nomor %d tidak ditemukan.\n",
               cariKamar);
    }
}

// ==========================================
// FUNGSI 4: CHECK-OUT / HAPUS TAMU
// ==========================================

void fungsiCheckOutTamu(void) {

    if (jumlahTamuReservasi == 0) {
        printf("\n[!] Tidak ada data tamu untuk Check-Out.\n");
        return;
    }

    int cariKamar;
    int ditemukan = 0;

    printf("\n--- CHECK-OUT / HAPUS TAMU ---\n");
    printf("Masukkan Nomor Kamar yang akan Check-Out: ");

    cariKamar = inputAngkaReservasi();

    if (cariKamar <= 0) {
        printf("[!] Nomor kamar tidak valid!\n");
        return;
    }

    for (int i = 0; i < jumlahTamuReservasi; i++) {

        if (daftarTamu[i].noKamar == cariKamar) {

            printf("\nDetail Check-Out:\n");
            printf("Nama Tamu    : %s\n",
                   daftarTamu[i].nama);

            printf("Total Tagihan: Rp %ld\n",
                   daftarTamu[i].totalBiaya);

            // Menghapus data dengan menggeser array
            for (int j = i; j < jumlahTamuReservasi - 1; j++) {
                daftarTamu[j] = daftarTamu[j + 1];
            }

            jumlahTamuReservasi--;

            ditemukan = 1;

            printf("[v] Tamu kamar %d berhasil Check-Out dan dihapus dari daftar.\n",
                   cariKamar);

            break;
        }
    }

    if (!ditemukan) {
        printf("[!] Kamar nomor %d tidak ditemukan.\n",
               cariKamar);
    }
}

// ==========================================
// FUNGSI 5: AUTHOR
// ==========================================

void infoAuthor(void) {

    printf("\n============================================\n");
    printf("               TENTANG AUTHOR\n");
    printf("============================================\n");
    printf("Nama Pembuat : [Laurensius Landung R.C]\n");
    printf("NIM          : [672026083]\n");
    printf("Kelas / Prodi: [Teknik Informatika]\n");
    printf("Mata Kuliah  : DDP / Bahasa C\n");
    printf("============================================\n");

    printf("Tekan Enter untuk kembali ke menu hotel...");

    getchar();
}
