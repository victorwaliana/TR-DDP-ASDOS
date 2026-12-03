#include <stdio.h>
#include <string.h>
#include <windows.h>

// ==================================
// FUNGSI ANIMASI AWAL
// ==================================

void animasiAwal(void) {
    int i, j;

    // Tampilan selamat datang
    printf("\n\n");
    printf("============================================\n");
    printf("   SELAMAT DATANG DI TUGAS RANCANG KELOMPOK\n");
    printf("============================================\n\n");

    // Animasi loading
    for (i = 0; i <= 100; i += 10) {

        printf("\rLoading : %d %% [", i);

        for (j = 0; j < 10; j++) {
            if (j < i / 10) {
                printf("#");
            } else {
                printf(" ");
            }
        }

        printf("]");
        fflush(stdout);
        Sleep(200);
    }

    printf("\n\n");
    printf("Persiapan selesai!\n\n");
}


// ==================================
// FUNGSI LOGIN
// ==================================

int login(void) {
    char username[50];
    char password[50];

    while (1) {

        printf("========== LOGIN ==========\n");

        printf("USERNAME : ");
        scanf("%49s", username);

        printf("PASSWORD : ");
        scanf("%49s", password);

        if (strcmp(username, "victor") == 0 &&
            strcmp(password, "123") == 0) {

            printf("\nLogin Berhasil!\n");
            printf("Tekan Enter untuk melanjutkan...");

            getchar();
            getchar();

            return 1;

        } else {
            printf("\nLogin Gagal! Silakan coba lagi.\n\n");
        }
    }
}


// ==================================
// FUNGSI RUMAH POLA
// ==================================


void rumahPola(void) {
    int tinggi;
    int i, j;
    int lebar;
    char bahan, pilihan;

    while (1) {

        // Tampilan judul
        printf("\n");
        printf("             ||       RUMAH POLA       ||\n");
        printf("             +=========================+\n\n");

        // Input tinggi rumah
        printf("Tentukan Tinggi       : ");

    if (scanf("%d", &tinggi) != 1) {
    printf("Input harus berupa angka!\n");

        while (getchar() != '\n');

        continue;
    }

        // Validasi tinggi
        if (tinggi < 1 || tinggi > 10) {
            printf("Tinggi harus antara 1 sampai 10!\n");
            continue;
        }

        // Input bahan rumah
        printf("Masukan Bahan Rumah   : ");
        scanf(" %c", &bahan);

        printf("\n");

        // Menentukan lebar rumah
        lebar = 5 * tinggi;

        // BAGIAN 1: CEROBONG
        for (i = 0; i < tinggi; i++) {

            for (j = 0; j < (lebar - tinggi) / 2; j++) {
                printf(" ");
            }

            for (j = 0; j < tinggi; j++) {
                printf("%c", bahan);
                Sleep(20);
            }

            printf("\n");
        }

        // BAGIAN 2: ATAP
        for (i = 0; i < tinggi; i++) {

            for (j = 0; j < (2 * (tinggi - 1 - i)) / 2; j++) {
                printf(" ");
            }

            for (j = 0; j < lebar - 2 * (tinggi - 1 - i); j++) {
                printf("%c", bahan);
                Sleep(20);
            }

            printf("\n");
        }

        // BAGIAN 3: BADAN RUMAH
        for (i = 0; i < tinggi; i++) {

            for (j = 0; j < lebar; j++) {
                printf("%c", bahan);
                Sleep(20);
            }

            printf("\n");
        }

        // PILIHAN SETELAH RUMAH SELESAI
        printf("\nU: Ulang\n");
        printf("X: Exit\n");
        printf("Pilihan: ");

        while (1) {

            scanf(" %c", &pilihan);

            if (pilihan == 'U' || pilihan == 'u') {
                break;
            }
            else if (pilihan == 'X' || pilihan == 'x') {
                return;
            }
            else {
                printf("\nPilihan tidak tersedia! Silakan coba lagi.\n");
                printf("Pilihan: ");
            }
        }
    }
}
