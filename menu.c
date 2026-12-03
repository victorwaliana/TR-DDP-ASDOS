#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

// ===================== DEKLARASI FUNGSI =====================
void clearInputBuffer();
void waitForEnter();
int readInt();
void animasiLoading();

void opsi();
void suit();
void bendera();
void rumahPola();
void author();
void hotel();
void keluar();

// ===================== FUNGSI HELPER =====================
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void waitForEnter() {
    getchar();
}

int readInt() {
    char buf[100];
    if (!fgets(buf, sizeof(buf), stdin)) return -1;
    char *endptr;
    long val = strtol(buf, &endptr, 10);
    while (*endptr == ' ' || *endptr == '\t') endptr++;
    if (endptr == buf || (*endptr != '\n' && *endptr != '\0')) return -1;
    return (int)val;
}

void animasiLoading() {
    system("cls");
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\tLoading");
    for (int i = 0; i < 3; i++) {
        printf(".");
        Sleep(300);
    }
    system("cls");
}

// ===================== MENU UTAMA =====================
void opsi() {
    int pil;
    while (1) {
        system("cls");
        system("color 1f");
        printf("\n\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t*******************************************************\n");
        printf("\t\t\t\t\t*                      KELOMPOK                       *\n");
        printf("\t\t\t\t\t*                       Menu :                        *\n");
        printf("\t\t\t\t\t* 1. Batu Gunting Kertas                              *\n");
        printf("\t\t\t\t\t* 2. Bendera                                          *\n");
        printf("\t\t\t\t\t* 3. Rumah Pola                                       *\n");
        printf("\t\t\t\t\t* 4. Author                                           *\n");
        printf("\t\t\t\t\t* 5. Hotel                                            *\n");
        printf("\t\t\t\t\t* 6. Exit                                             *\n");
        printf("\t\t\t\t\t*******************************************************\n");
        printf("\t\t\t\t\tPilihan : ");
        pil = readInt();

        switch (pil) {
            case 1:
                animasiLoading();
                suit();
                break;
            case 2:
                animasiLoading();
                bendera();
                break;
            case 3:
                animasiLoading();
                rumahPola();
                break;
            case 4:
                animasiLoading();
                author();
                break;
            case 5:
                animasiLoading();
                hotel();
                break;
            case 6:
                animasiLoading();
                keluar();
                return;
            default:
                printf("\t\t\t\t\tPilihan tidak tersedia, coba lagi.");
                Sleep(1000);
        }
    }
}

// ===================== BATU GUNTING KERTAS =====================
void suit() {
    srand(time(NULL));
    char mainLagi = 'y';

    while (mainLagi == 'y' || mainLagi == 'Y') {
        system("cls");
        system("color 3f");
        printf("\n=== BATU GUNTING KERTAS ===\n");
        printf("1 untuk Batu\n");
        printf("2 untuk Kertas\n");
        printf("3 untuk Gunting\n");
        printf("9 untuk keluar\n");
        printf("Kamu mau pake apa? : ");
        int pil = readInt();

        if (pil == 9) {
            printf("\nTerima Kasih Telah Bermain :D\n");
            Sleep(1000);
            return;
        }
        if (pil < 1 || pil > 3) {
            printf("\nPilihan tidak valid!\n");
            Sleep(1000);
            continue;
        }

        int komp = (rand() % 3) + 1;
        printf("\n");

        if (pil == komp) {
            printf("Yahh... Seri nih...\n");
        } else if (pil == 1 && komp == 2) {
            printf("Komputer: Kertas!\nAnda kalah...\n");
        } else if (pil == 1 && komp == 3) {
            printf("Komputer: Gunting!\nAnda Menang...\n");
        } else if (pil == 2 && komp == 1) {
            printf("Komputer: Batu!\nAnda Menang...\n");
        } else if (pil == 2 && komp == 3) {
            printf("Komputer: Gunting!\nAnda Kalah...\n");
        } else if (pil == 3 && komp == 1) {
            printf("Komputer: Batu!\nAnda Kalah...\n");
        } else if (pil == 3 && komp == 2) {
            printf("Komputer: Kertas!\nAnda Menang...\n");
        }

        while (1) {
            printf("\nMau main lagi? (y/t): ");
            scanf(" %c", &mainLagi);
            clearInputBuffer();
            if (mainLagi == 'y' || mainLagi == 'Y' || mainLagi == 't' || mainLagi == 'T') {
                break;
            }
            printf("Pilihan tidak valid!\n");
        }
    }
}

// ===================== BENDERA =====================
void bendera() {
    system("cls");
    system("color 0f");
    printf("================================\n");
    printf("=           Bendera            =\n");
    printf("================================\n");
    printf("Masukkan tinggi bendera: ");
    int t = readInt();

    if (t <= 0) {
        printf("Input tidak valid. Masukkan angka positif untuk tinggi bendera.\n");
        Sleep(1500);
        return;
    }

    printf("\n");
    // Bagian Pink (Atas)
    for (int i = 0; i < t; i++) {
        printf("\033[1;35m");
        for (int j = 0; j < t * 3; j++) {
            printf("*");
        }
        printf("\n");
    }
    // Bagian Hitam (Bawah)
    for (int i = 0; i < t; i++) {
        printf("\033[1;30m");
        for (int j = 0; j < t * 3; j++) {
            printf("*");
        }
        printf("\n");
    }

    printf("\033[0m\nPress Enter to Continue. . .");
    waitForEnter();
}

// ===================== RUMAH POLA (KOSONG) =====================
void rumahPola() {

}

// ===================== AUTHOR (KOSONG) =====================
void author() {

}

// ===================== HOTEL (KOSONG) =====================
void hotel() {

}

// ===================== KELUAR =====================
void keluar() {
    system("cls");
    printf("\nTERIMA KASIH GUYS\n#FTI UKSW 2026\n");
    for (int i = 3; i >= 1; i--) {
        printf("Closing in %d seconds\n", i);
        Sleep(1000);
    }
}

// ===================== MAIN =====================
int main() {
    opsi();
    return 0;
}