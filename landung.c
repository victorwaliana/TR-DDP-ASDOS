#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAMU 50
#define HARGA_PER_MALAM 350000 // Tarif per malam (Rp 350.000)

// Struktur data tamu (PERBAIKAN: char nama[50])
struct Tamu {
    int noKamar;
    char nama[50];
    int lamaMenginap;
    long totalBiaya;
};

// Variabel global untuk menampung data
struct Tamu daftarTamu[MAX_TAMU];
int jumlahTamu = 0;

// ==========================================
// DEKLARASI FUNGSI TERPISAH
// ==========================================
void tampilkanMenuUtama();
void fungsiTambahTamu();
void fungsiLihatSemuaTamu();
void fungsiUbahLamaMenginap();
void fungsiCheckOutTamu();
void fungsiAuthor();

// ==========================================
// FUNGSI UTAMA (MAIN)
// ==========================================
int main() {
    int pilihan;

    do {
        tampilkanMenuUtama();
        printf("Pilih menu (1-6): ");
        scanf("%d", &pilihan);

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
                fungsiAuthor();
                break;
            case 6:
                printf("\nTerima kasih telah menggunakan sistem ini. Sampai jumpa!\n");
                break;
            default:
                printf("\n[!] Pilihan tidak valid. Silakan pilih angka 1-6.\n");
        }
    } while (pilihan != 6);

    return 0;
}

// ==========================================
// IMPLEMENTASI MASING-MASING FUNGSI
// ==========================================

// Fungsi 0: Menampilkan Tampilan Menu
void tampilkanMenuUtama() {
    printf("\n============================================\n");
    printf("      SISTEM RESERVASI & TAMU HOTEL\n");
    printf("============================================\n");
    printf("1. Tambah Tamu\n");
    printf("2. Lihat Semua Tamu\n");
    printf("3. Ubah Lama Menginap\n");
    printf("4. Check-Out / Hapus Tamu\n");
    printf("5. Author\n");
    printf("6. Keluar\n");
    printf("--------------------------------------------\n");
}

// Fungsi 1: Tambah Tamu
void fungsiTambahTamu() {
    if (jumlahTamu >= MAX_TAMU) {
        printf("\n[!] Kapasitas hotel sudah penuh!\n");
        return;
    }

    struct Tamu t;
    printf("\n--- TAMBAH TAMU BARU ---\n");
    printf("Nomor Kamar   : ");
    scanf("%d", &t.noKamar);

    for (int i = 0; i < jumlahTamu; i++) {
        if (daftarTamu[i].noKamar == t.noKamar) {
            printf("[!] Maaf, kamar nomor %d sudah terisi.\n", t.noKamar);
            return;
        }
    }

    printf("Nama Tamu     : ");
    getchar(); // Bersihkan buffer newline
    fgets(t.nama, sizeof(t.nama), stdin);
    t.nama[strcspn(t.nama, "\n")] = 0; // Hapus enter di akhir string

    printf("Lama Menginap (malam): ");
    scanf("%d", &t.lamaMenginap);

    t.totalBiaya = (long)t.lamaMenginap * HARGA_PER_MALAM;

    daftarTamu[jumlahTamu] = t;
    jumlahTamu++;

    printf("[v] Tamu berhasil ditambahkan! Total biaya: Rp %ld\n", t.totalBiaya);
}

// Fungsi 2: Lihat Semua Tamu
void fungsiLihatSemuaTamu() {
    printf("\n--- DAFTAR TAMU MENGINAP ---\n");
    if (jumlahTamu == 0) {
        printf("Belum ada tamu yang terdaftar.\n");
        return;
    }

    printf("%-10s | %-20s | %-12s | %-15s\n", "No Kamar", "Nama Tamu", "Lama (Malam)", "Total Biaya");
    printf("-----------------------------------------------------------------\n");
    for (int i = 0; i < jumlahTamu; i++) {
        printf("%-10d | %-20s | %-12d | Rp %-12ld\n",
               daftarTamu[i].noKamar,
               daftarTamu[i].nama,
               daftarTamu[i].lamaMenginap,
               daftarTamu[i].totalBiaya);
    }
}


void fungsiUbahLamaMenginap() {
    if (jumlahTamu == 0) {
        printf("\n[!] Tidak ada data tamu untuk diubah.\n");
        return;
    }

    int cariKamar, ditemukan = 0;
    printf("\n--- UBAH LAMA MENGINAP ---\n");
    printf("Masukkan Nomor Kamar tamu: ");
    scanf("%d", &cariKamar);

    for (int i = 0; i < jumlahTamu; i++) {
        if (daftarTamu[i].noKamar == cariKamar) {
            printf("Tamu ditemukan: %s (Lama menginap saat ini: %d malam)\n",
                   daftarTamu[i].nama, daftarTamu[i].lamaMenginap);
            printf("Masukkan lama menginap baru (malam): ");
            scanf("%d", &daftarTamu[i].lamaMenginap);

            daftarTamu[i].totalBiaya = (long)daftarTamu[i].lamaMenginap * HARGA_PER_MALAM;

            printf("[v] Data berhasil diperbarui! Total biaya baru: Rp %ld\n", daftarTamu[i].totalBiaya);
            ditemukan = 1;
            break;
        }
    }

    if (!ditemukan) {
        printf("[!] Kamar nomor %d tidak ditemukan.\n", cariKamar);
    }
}


void fungsiCheckOutTamu() {
    if (jumlahTamu == 0) {
        printf("\n[!] Tidak ada data tamu untuk Check-Out.\n");
        return;
    }

    int cariKamar, ditemukan = 0;
    printf("\n--- CHECK-OUT / HAPUS TAMU ---\n");
    printf("Masukkan Nomor Kamar yang akan Check-Out: ");
    scanf("%d", &cariKamar);

    for (int i = 0; i < jumlahTamu; i++) {
        if (daftarTamu[i].noKamar == cariKamar) {
            printf("\nDetail Check-Out:\n");
            printf("Nama Tamu    : %s\n", daftarTamu[i].nama);
            printf("Total Tagihan: Rp %ld\n", daftarTamu[i].totalBiaya);

            for (int j = i; j < jumlahTamu - 1; j++) {
                daftarTamu[j] = daftarTamu[j + 1];
            }
            jumlahTamu--;
            ditemukan = 1;
            printf("[v] Tamu kamar %d berhasil Check-Out dan dihapus dari daftar.\n", cariKamar);
            break;
        }
    }

    if (!ditemukan) {
        printf("[!] Kamar nomor %d tidak ditemukan.\n", cariKamar);
    }
}


void fungsiAuthor() {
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
    getchar();
}