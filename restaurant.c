#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

/* ===== Data menu (array) ===== */
char nama[10][20] = {
    "Nasi Goreng", "Mie Goreng", "Cap Cay", "Ayam Bakar", "Ikan Bakar",
    "Air Mineral", "Es Teh", "Es Jeruk", "Soda Gembira", "Es Kelapa"
};
int harga[10]  = {15000, 10000, 12000, 20000, 25000, 5000, 4000, 6000, 15000, 10000};
int jumlah[10] = {0};   /* jumlah pesanan tiap menu */

/* ===== Prototipe ===== */
void tampilkanMenu();
void tampilkanPesanan();
void tampilkanStruk(int total, int bayar, int kembali);
void resetPesanan();
int hitungTotal();
void bersihkanInput();
void tungguTombol(char pesan[]);
int bacaAngka();

#define MAKS_JUMLAH 999   /* batas jumlah pesanan per input */

/* ===== Procedure: tampilkan daftar menu ===== */
void tampilkanMenu() {
    int i;
    char no1[5], no2[5];
    printf("\n                Selamat datang di Restaurant kami\n");
    printf("               Silahkan pilih menu yang anda inginkan:\n");
    printf("===================================================================\n\n");
    printf("MENU MAKANAN     :     MENU MINUMAN\n\n");
    printf("|NO.|  MAKANAN      |    HARGA    |NO.|  MINUMAN      |   HARGA     |\n");
    printf(" ===================================================================\n");
    for (i = 0; i < 5; i++) {
        sprintf(no1, "%d.", i + 1);
        sprintf(no2, "%d.", i + 6);
        printf("|%-3s|  %-12s |  Rp %2d.000  | |%-3s|  %-12s |  Rp %2d.000  |\n",
               no1, nama[i], harga[i] / 1000,
               no2, nama[i + 5], harga[i + 5] / 1000);
    }
    printf("\n55. Struck Pembayaran\n");
    printf("44. Reset Pilihan\n");
    printf("99.Keluar\n\n");
}

/* ===== Function: hitung total harga seluruh pesanan ===== */
int hitungTotal() {
    int i, total = 0;
    for (i = 0; i < 10; i++) {
        total += harga[i] * jumlah[i];
    }
    return total;
}

/* ===== Procedure: tampilkan rincian pesanan ===== */
void tampilkanPesanan() {
    int i;
    printf("PESANAN  MAKANAN & MINUMAN\n");
    printf("Nama pesanan   | Harga | Jumlah  | Total\n");
    printf("=============================================\n");
    for (i = 0; i < 10; i++) {
        if (jumlah[i] > 0) {
            printf("%-14s | Rp. %d.000 | %-6d | Rp.%d\n",
                   nama[i], harga[i] / 1000, jumlah[i], harga[i] * jumlah[i]);
        }
    }
    printf("\n\n==========================\n");
    printf("Total harga Adalah = Rp%d,-\n", hitungTotal());
    printf("==========================\n\n");
}

/* ===== Procedure: tampilkan struk pembayaran ===== */
void tampilkanStruk(int total, int bayar, int kembali) {
    int i;
    char baris[100];
    char waktu[40];
    time_t sekarang;

    time(&sekarang);
    strcpy(waktu, ctime(&sekarang));
    waktu[strlen(waktu) - 1] = '\0';   /* buang karakter newline */

    printf("|----------------------------------------------------------|\n");
    printf("|%-58s|\n", "                     Restaurant Kami");
    printf("|%-58s|\n", "                        TR ASDOS H");
    printf("|%-58s|\n", "");
    printf("|Nama Pesanan   | Harga Satuan | Jumlah |      Total       |\n");
    printf("|===============|==============|========|==================|\n");
    for (i = 0; i < 10; i++) {
        if (jumlah[i] > 0) {
            printf("|%-15s| Rp. %2d.000   | %-6d | Rp.%-14d|\n",
                   nama[i], harga[i] / 1000, jumlah[i], harga[i] * jumlah[i]);
        }
    }
    printf("|%-58s|\n", "");
    sprintf(baris, " Total Keseluruhan = Rp.%d", total);
    printf("|%-58s|\n", baris);
    sprintf(baris, " Bayar             = Rp.%d", bayar);
    printf("|%-58s|\n", baris);
    sprintf(baris, " Kembalian         = Rp.%d", kembali);
    printf("|%-58s|\n", baris);
    printf("|%-58s|\n", "");
    printf("|%-58s|\n", "                        Thank You");
    sprintf(baris, " Waktu/Hari : %s", waktu);
    printf("|%-58s|\n", baris);
    printf("|%-58s|\n", " perhatian : Barang Yang dibeli tidak bisa dikembalikan");
    printf("|%-58s|\n", "");
    printf("|----------------------------------------------------------|\n");
}

/* ===== Procedure: kosongkan semua pesanan ===== */
void resetPesanan() {
    int i;
    for (i = 0; i < 10; i++) {
        jumlah[i] = 0;
    }
}

/* ===== Procedure: buang sisa input sampai Enter ===== */
void bersihkanInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ===== Procedure: tampilkan pesan lalu tunggu tombol APA SAJA ===== */
void tungguTombol(char pesan[]) {
    printf("%s", pesan);
    system("pause>nul");   /* lanjut dengan menekan tombol apa pun */
}

/* ===== Function: baca satu baris dan ubah menjadi angka =====
   Mengembalikan angka (>= 0) jika valid,
   atau -1 jika tidak valid (hanya Enter, ada huruf/simbol, terlalu panjang) */
int bacaAngka() {
    char teks[20];
    int i, panjang, angka = 0;

    if (fgets(teks, sizeof(teks), stdin) == NULL) return -1;
    panjang = strlen(teks);

    if (panjang > 0 && teks[panjang - 1] == '\n') {
        teks[panjang - 1] = '\0';          /* buang Enter di akhir */
        panjang--;
    } else {
        bersihkanInput();                  /* ketikan terlalu panjang */
        return -1;
    }

    if (panjang == 0 || panjang > 9) return -1;   /* kosong / terlalu besar */

    for (i = 0; i < panjang; i++) {
        if (teks[i] < '0' || teks[i] > '9') return -1;   /* bukan angka */
        angka = angka * 10 + (teks[i] - '0');
    }
    return angka;
}

int main() {
    int pilih, qty, total, bayar, kembali;

    system("color 4F");
    tampilkanMenu();

    do {
        printf("Masukkan No Menu Yang Diinginkan   :");
        pilih = bacaAngka();   /* -1 jika tidak valid -> masuk ke "input invalid" */

        if (pilih >= 1 && pilih <= 10) {
            printf("\n%d. %s\n", pilih, nama[pilih - 1]);
            do {
                printf("jumlah pesanan  : ");
                qty = bacaAngka();
                if (qty <= 0 || qty > MAKS_JUMLAH) {
                    printf("\ninput invalid!\n\n");
                    tungguTombol("");   /* tanpa teks tambahan */
                    system("cls");
                    tampilkanMenu();
                    printf("%d. %s\n", pilih, nama[pilih - 1]);
                }
            } while (qty <= 0 || qty > MAKS_JUMLAH);
            jumlah[pilih - 1] += qty;
            printf("=============================================\n\n");
        }
        else if (pilih == 55) {
            total = hitungTotal();
            if (total == 0) {
                printf("\nBelum ada pesanan, silahkan pilih menu dulu!\n\n");
            } else {
                system("cls");
                tampilkanPesanan();
                do {
                    printf("Masukkan Uang bayar= ");
                    bayar = bacaAngka();
                    if (bayar < 0) {
                        printf("\ninput invalid!\n\n");
                        tungguTombol("");   /* tanpa teks tambahan */
                        system("cls");
                        tampilkanPesanan();
                    }
                    else if (bayar < total) {
                        printf("\nMaaf, Uang anda tidak cukup! Silahkan input uang ulang\n\n");
                        tungguTombol("");   /* tanpa teks tambahan */
                        system("cls");
                        tampilkanPesanan();
                    }
                } while (bayar < total);   /* -1 (invalid) juga < total */
                kembali = bayar - total;
                printf("\nKembalian = Rp.%d\n", kembali);
                tungguTombol("Tekan Apa Saja Untuk Melihat Struk Pembayaran\n");
                system("cls");
                tampilkanStruk(total, bayar, kembali);
                tungguTombol("Tekan tombol apa saja untuk kembali ke menu utama...");
                resetPesanan();
                system("cls");
                tampilkanMenu();
            }
        }
        else if (pilih == 44) {
            resetPesanan();
            printf("\nPilihan sudah direset.\n\n");
        }
        else if (pilih != 99) {
            printf("\ninput invalid!\n\n");
            tungguTombol("");   /* tanpa teks tambahan */
            system("cls");
            tampilkanMenu();
        }
    } while (pilih != 99);

    printf("\nTerima kasih, sampai jumpa lagi!\n");
    return 0;
}