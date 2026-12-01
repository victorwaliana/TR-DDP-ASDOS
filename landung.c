#include <stdio.h>
#include <stdlib.h>

void infoAuthor() {
    printf("\n=== INFO AUTHOR ===\n");
    printf("Nama : [Isi Nama Anda]\n");
    printf("NIM  : [Isi NIM Anda]\n");
}

int main() {
    int menuUtama = 0, subMenu = 0, malam = 0;
    long totalBayar = 0;

    do {
        printf("\n=========================================\n");
        printf("           MENU UTAMA HOTEL              \n");
        printf("=========================================\n");
        printf("1. Author\n");
        printf("2. Booking Kamar\n");
        printf("3. Layanan & Fasilitas\n");
        printf("4. Cek Total Tagihan\n");
        printf("5. Exit\n");
        printf("-----------------------------------------\n");
        printf("Pilih menu (1-5): ");

        
        if (scanf("%d", &menuUtama) != 1) {
            printf("\n[!] Error: Masukkan hanya angka (1-5)!\n");
            while (getchar() != '\n'); 
            continue; 
        }

        switch (menuUtama) {
            case 1:
                infoAuthor();
                break;

            case 2:
                printf("\n--- PILIHAN KAMAR ---\n");
                printf("1. Standard Room  (Rp 350.000/malam)\n");
                printf("2. Superior Room  (Rp 500.000/malam)\n");
                printf("3. Deluxe Room    (Rp 750.000/malam)\n");
                printf("4. Kembali\n");
                printf("Pilih kamar (1-4): ");
                scanf("%d", &subMenu);

                if (subMenu >= 1 && subMenu <= 3) {
                    printf("Lama menginap (malam): ");
                    scanf("%d", &malam);

                    if (subMenu == 1) totalBayar += 350000 * malam;
                    else if (subMenu == 2) totalBayar += 500000 * malam;
                    else if (subMenu == 3) totalBayar += 750000 * malam;

                    printf(">> Kamar berhasil dipesan!\n");
                }
                break;

            case 3:
                printf("\n--- PILIHAN LAYANAN ---\n");
                printf("1. Extra Bed    (Rp 100.000)\n");
                printf("2. Sarapan Pagi (Rp 50.000)\n");
                printf("3. Kembali\n");
                printf("Pilih layanan (1-3): ");
                scanf("%d", &subMenu);

                if (subMenu == 1) totalBayar += 100000;
                else if (subMenu == 2) totalBayar += 50000;
                break;

            case 4:
                printf("\nTotal Tagihan: Rp %ld\n", totalBayar);
                break;

            case 5:
                printf("\nKeluar dari program\n");
                exit(0);

            default:
                printf("\n[!] Pilihan tidak ada. Masukkan angka 1-5.\n");
        }
    } while (menuUtama != 5);

    return 0;
}
