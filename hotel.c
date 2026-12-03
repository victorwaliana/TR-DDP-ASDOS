#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// ==========================================
// STRUKTUR DATA TAMU
// ==========================================
struct Tamu {
    char nama[100];
    int nomorKamar;
    int lamaMenginap;
};

struct Tamu tamu[MAX];
int jumlahTamu = 0;

// ==========================================
// DEKLARASI FUNGSI
// ==========================================
int inputAngka(void);
void tambahTamu(void);
void lihatTamu(void);
void ubahLamaMenginap(void);
void checkoutTamu(void);
void tampilkanMenuFiturHotel(void);
void fiturHotel(void);

// ==========================================
// MEMBACA ANGKA
// ==========================================
int inputAngka(void) {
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
// FUNGSI 1: TAMBAH TAMU
// ==========================================
void tambahTamu(void) {
    if (jumlahTamu >= MAX) {
        printf("\nData tamu sudah penuh!\n");
        return;
    }

    printf("\n=== TAMBAH TAMU ===\n");

    printf("Nama Tamu       : ");

    if (fgets(tamu[jumlahTamu].nama, 100, stdin) == NULL) {
        return;
    }

    tamu[jumlahTamu].nama[
        strcspn(tamu[jumlahTamu].nama, "\n")
    ] = '\0';

    if (strlen(tamu[jumlahTamu].nama) == 0) {
        printf("Nama tidak boleh kosong!\n");
        return;
    }

    printf("Nomor Kamar     : ");
    int kamar = inputAngka();

    if (kamar <= 0) {
        printf("Nomor kamar tidak valid!\n");
        return;
    }

    for (int i = 0; i < jumlahTamu; i++) {
        if (tamu[i].nomorKamar == kamar) {
            printf("Nomor kamar sudah digunakan!\n");
            return;
        }
    }

    tamu[jumlahTamu].nomorKamar = kamar;

    printf("Lama Menginap   : ");
    int lama = inputAngka();

    if (lama <= 0) {
        printf("Lama menginap tidak valid!\n");
        return;
    }

    tamu[jumlahTamu].lamaMenginap = lama;

    jumlahTamu++;

    printf("\nTamu berhasil ditambahkan!\n");
}

// ==========================================
// FUNGSI 2: LIHAT SEMUA TAMU
// ==========================================
void lihatTamu(void) {
    printf("\n========== DATA TAMU ==========\n");

    if (jumlahTamu == 0) {
        printf("Belum ada data tamu.\n");
        return;
    }

    printf("%-5s %-20s %-15s %-15s\n",
           "No", "Nama", "No. Kamar", "Lama Menginap");

    printf("------------------------------------------------------\n");

    for (int i = 0; i < jumlahTamu; i++) {
        printf("%-5d %-20s %-15d %-15d Hari\n",
               i + 1,
               tamu[i].nama,
               tamu[i].nomorKamar,
               tamu[i].lamaMenginap);
    }
}

// ==========================================
// FUNGSI 3: UBAH LAMA MENGINAP
// ==========================================
void ubahLamaMenginap(void) {
    int kamar;
    int ditemukan = 0;

    if (jumlahTamu == 0) {
        printf("\nBelum ada data tamu untuk diubah.\n");
        return;
    }

    printf("\n=== UBAH LAMA MENGINAP ===\n");
    printf("Masukkan Nomor Kamar : ");

    kamar = inputAngka();

    if (kamar <= 0) {
        printf("Nomor kamar tidak valid!\n");
        return;
    }

    for (int i = 0; i < jumlahTamu; i++) {
        if (tamu[i].nomorKamar == kamar) {

            ditemukan = 1;

            printf("Nama Tamu            : %s\n",
                   tamu[i].nama);

            printf("Lama Menginap Lama   : %d Hari\n",
                   tamu[i].lamaMenginap);

            printf("Lama Menginap Baru   : ");

            int lama = inputAngka();

            if (lama <= 0) {
                printf("Jumlah hari tidak valid!\n");
                return;
            }

            tamu[i].lamaMenginap = lama;

            printf("\nData berhasil diperbarui!\n");
            break;
        }
    }

    if (!ditemukan) {
        printf("Data tamu tidak ditemukan!\n");
    }
}

// ==========================================
// FUNGSI 4: CHECK-OUT / HAPUS TAMU
// ==========================================
void checkoutTamu(void) {
    int kamar;
    int ditemukan = 0;

    if (jumlahTamu == 0) {
        printf("\nBelum ada data tamu untuk Check-Out.\n");
        return;
    }

    printf("\n=== CHECK-OUT TAMU ===\n");
    printf("Masukkan Nomor Kamar : ");

    kamar = inputAngka();

    if (kamar <= 0) {
        printf("Nomor kamar tidak valid!\n");
        return;
    }

    for (int i = 0; i < jumlahTamu; i++) {
        if (tamu[i].nomorKamar == kamar) {

            ditemukan = 1;

            printf("\nNama Tamu    : %s\n",
                   tamu[i].nama);

            printf("Nomor Kamar  : %d\n",
                   tamu[i].nomorKamar);

            // Menghapus data dengan menggeser array
            for (int j = i; j < jumlahTamu - 1; j++) {
                tamu[j] = tamu[j + 1];
            }

            jumlahTamu--;

            printf("\nTamu berhasil check-out!\n");
            break;
        }
    }

    if (!ditemukan) {
        printf("Data tamu tidak ditemukan!\n");
    }
}

// ==========================================
// MENAMPILKAN MENU PENGELOLAAN TAMU
// ==========================================
void tampilkanMenuFiturHotel(void) {
    printf("\n");
    printf("========================================\n");
    printf("         PROGRAM HOTEL SEDERHANA        \n");
    printf("========================================\n");
    printf("1. Tambah Tamu\n");
    printf("2. Lihat Semua Tamu\n");
    printf("3. Ubah Lama Menginap\n");
    printf("4. Check-Out / Hapus Tamu\n");
    printf("5. Kembali ke Menu Hotel\n");
    printf("========================================\n");
    printf("Pilih menu: ");
}

// ==========================================
// FUNGSI MENU PENGELOLAAN TAMU
// ==========================================
void fiturHotel(void) {
    int pilihan;

    do {
        tampilkanMenuFiturHotel();

        pilihan = inputAngka();

        switch (pilihan) {
            case 1:
                tambahTamu();
                break;

            case 2:
                lihatTamu();
                break;

            case 3:
                ubahLamaMenginap();
                break;

            case 4:
                checkoutTamu();
                break;

            case 5:
                printf("\nKembali ke Menu Hotel...\n");
                return;

            default:
                printf("\nPilihan tidak valid! Silakan coba lagi.\n");
        }

    } while (pilihan != 5);
}
