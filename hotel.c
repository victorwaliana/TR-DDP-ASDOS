#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Tamu {
    char nama[100];
    int nomorKamar;
    int lamaMenginap;
};

struct Tamu tamu[MAX];
int jumlahTamu = 0;

// Membaca angka
int inputAngka() {
    char input[100];
    int angka;

    if (fgets(input, sizeof(input), stdin) == NULL) {
        return -1;
    }

    if (sscanf(input, "%d", &angka) != 1) {
        return -1;
    }

    return angka;
}

// Tambah tamu
void tambahTamu() {
    if (jumlahTamu >= MAX) {
        printf("\nData tamu sudah penuh!\n");
        return;
    }

    printf("\n=== TAMBAH TAMU ===\n");

    printf("Nama Tamu       : ");
    fgets(tamu[jumlahTamu].nama, 100, stdin);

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

// Lihat semua tamu
void lihatTamu() {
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

// Ubah lama menginap
void ubahLamaMenginap() {
    int kamar, ditemukan = 0;

    printf("\n=== UBAH LAMA MENGINAP ===\n");

    printf("Masukkan Nomor Kamar : ");
    kamar = inputAngka();

    for (int i = 0; i < jumlahTamu; i++) {
        if (tamu[i].nomorKamar == kamar) {
            ditemukan = 1;

            printf("Nama Tamu            : %s\n", tamu[i].nama);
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

// Check-out / hapus tamu
void checkoutTamu() {
    int kamar, ditemukan = 0;

    printf("\n=== CHECK-OUT TAMU ===\n");

    printf("Masukkan Nomor Kamar : ");
    kamar = inputAngka();

    for (int i = 0; i < jumlahTamu; i++) {
        if (tamu[i].nomorKamar == kamar) {
            ditemukan = 1;

            printf("\nNama Tamu    : %s\n", tamu[i].nama);
            printf("Nomor Kamar  : %d\n", tamu[i].nomorKamar);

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

// Menu utama
void tampilkanMenu() {
    printf("\n");
    printf("========================================\n");
    printf("         PROGRAM HOTEL SEDERHANA        \n");
    printf("========================================\n");
    printf("1. Tambah Tamu\n");
    printf("2. Lihat Semua Tamu\n");
    printf("3. Ubah Lama Menginap\n");
    printf("4. Check-Out / Hapus Tamu\n");
    printf("5. Keluar\n");
    printf("========================================\n");
    printf("Pilih menu: ");
}

// Program utama
int main() {

    #ifdef _WIN32
        system("color 1F");
    #endif

    int pilihan;

    do {
        tampilkanMenu();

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
                printf("\nTerima kasih telah menggunakan program!\n");
                break;

            default:
                printf("\nPilihan tidak valid! Silakan coba lagi.\n");
        }

    } while (pilihan != 5);

    return 0;
}