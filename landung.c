
#include <stdio.h>
#include <stdlib.h>

// Deklarasi fungsi milik teman 3
void fiturHotel(void);

// ==========================================
// FUNGSI AUTHOR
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

    printf("Tekan Enter untuk kembali ke menu utama...");
    getchar();
}

// ==========================================
// FUNGSI MENU HOTEL
// ==========================================
void menuHotel(void) {
    int pilihan;

    do {
        printf("\n=========================================\n");
        printf("               MENU HOTEL               \n");
        printf("=========================================\n");
        printf("1. Pengelolaan Tamu\n");
        printf("2. Kembali ke Menu Utama\n");
        printf("-----------------------------------------\n");
        printf("Pilih menu (1-2): ");

        if (scanf("%d", &pilihan) != 1) {
            printf("\n[!] Masukkan angka yang benar!\n");

            while (getchar() != '\n');

            continue;
        }

        switch (pilihan) {
            case 1:
                // Membersihkan Enter sebelum masuk ke fitur teman 3
                while (getchar() != '\n');

                fiturHotel();
                break;

            case 2:
                printf("\nKembali ke Menu Utama...\n");
                return;

            default:
                printf("\n[!] Pilihan tidak tersedia!\n");
        }

    } while (pilihan != 2);
}
