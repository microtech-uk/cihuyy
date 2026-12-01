#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define BG     "\x1b[44m"           /* latar biru */
#define RESET  "\x1b[0m" BG         /* reset warna huruf, latar tetap biru */
#define ABU    "\x1b[37m"           /* cerobong */
#define HIJAU  "\x1b[92m"           /* atap kiri */
#define CYAN   "\x1b[96m"           /* atap kanan */
#define MERAH  "\x1b[91m"           /* badan kiri */
#define PUTIH  "\x1b[97m"           /* badan kanan */

#define MARGIN 10                   /* jarak dari tepi kiri layar */

void bersih(void) {
    /* isi seluruh layar dengan latar biru, lalu kursor ke pojok kiri atas */
    printf(BG "\x1b[97m\x1b[2J\x1b[H");
}

void spasi(int n) {
    for (int i = 0; i < n; i++) putchar(' ');
}

void cetak(const char *warna, int n, char c) {
    printf("%s", warna);
    for (int i = 0; i < n; i++) putchar(c);
    printf(RESET "\x1b[97m");
}

void gambarRumah(int t, char c) {
    int i;

    /* Cerobong: t baris, lebar t */
    for (i = 0; i < t; i++) {
        spasi(MARGIN + 3 * t + 1);
        cetak(ABU, t, c);
        printf("\n");
    }

    /* Atap: t baris */
    for (i = 1; i <= t; i++) {
        spasi(MARGIN + (t - i));
        cetak(HIJAU, 2 * i - 1, c);
        cetak(CYAN, 3 * t, c);
        printf("\n");
    }

    /* Badan rumah: t baris */
    for (i = 0; i < t; i++) {
        spasi(MARGIN);
        cetak(MERAH, 2 * t, c);
        cetak(PUTIH, 3 * t, c);
        printf("\n");
    }
}

void header(void) {
    printf("||                 RUMAH POLA                  ||\n");
    printf("+=============================================+\n\n");
}

int main(void) {
    int tinggi;
    char bahan;
    char pilih = 'U';

#ifdef _WIN32
    /* Aktifkan warna ANSI di Windows */
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(h, &mode);
    SetConsoleMode(h, mode | 0x0004);
#endif

    do {
        bersih();
        header();

        printf("    Tentukan Tinggi     : ");
        if (scanf("%d", &tinggi) != 1 || tinggi < 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Input tinggi tidak valid!\n");
#ifdef _WIN32
            system("pause");
#endif
            pilih = 'U';
            continue;
        }

        printf("    Masukan Bahan Rumah : ");
        scanf(" %c", &bahan);

        printf("\n");
        gambarRumah(tinggi, bahan);

        printf("\nU: Ulang\nX: Exit\nPilihan: ");
        scanf(" %c", &pilih);
        pilih = toupper(pilih);

    } while (pilih == 'U');

    /* kembalikan warna terminal seperti semula */
    printf("\x1b[0m\x1b[2J\x1b[H");

    return 0;
}