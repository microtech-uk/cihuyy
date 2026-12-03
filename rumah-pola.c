#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define BG     "\x1b[42m"           /* latar hijau */
#define RESET  "\x1b[0m" BG         /* reset warna huruf, latar tetap hijau */
#define ABU    "\x1b[37m"           /* cerobong */
#define KUNING "\x1b[93m"           /* atap kiri */
#define CYAN   "\x1b[96m"           /* atap kanan */
#define MERAH  "\x1b[91m"           /* badan kiri */
#define PUTIH  "\x1b[97m"           /* badan kanan */

#define MARGIN 10                   /* jarak dari tepi kiri layar */
#define KECEPATAN 15                /* jeda per karakter rumah (ms), kecilkan = lebih cepat */
#define KECEPATAN_TEKS 8            /* jeda per karakter header (ms) */

void jeda(int ms) {
#ifdef _WIN32
    Sleep(ms);
#endif
}

/* cetak satu karakter lalu langsung ditampilkan, seperti diketik */
void ketik(char c, int ms) {
    putchar(c);
    fflush(stdout);                 /* paksa tampil sekarang, jangan ditahan buffer */
    jeda(ms);
}

/* cetak string dengan efek mengetik */
void ketikStr(const char *s, int ms) {
    while (*s) ketik(*s++, ms);
}

void bersih(void) {
    /* isi seluruh layar dengan warna latar, lalu kursor ke pojok kiri atas */
    printf(BG "\x1b[97m\x1b[2J\x1b[H");
}

void spasi(int n) {
    for (int i = 0; i < n; i++) putchar(' ');
}

void cetak(const char *warna, int n, char c) {
    printf("%s", warna);
    for (int i = 0; i < n; i++) ketik(c, KECEPATAN);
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
        cetak(KUNING, 2 * i - 1, c);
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
    ketikStr("+=============================================+\n", KECEPATAN_TEKS);
    ketikStr("||                RUMAH POLA                 ||\n", KECEPATAN_TEKS);
    ketikStr("+=============================================+\n\n", KECEPATAN_TEKS);
}

void buangSisaInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

/* hanya menerima U atau X */
char bacaPilihan(void) {
    char input[100];

    while (1) {
        printf("Pilihan: ");
        if (fgets(input, sizeof input, stdin) == NULL) return 'X';

        /* kalau input terlalu panjang, buang sisanya */
        if (strchr(input, '\n') == NULL) buangSisaInput();

        char p = toupper((unsigned char)input[0]);

        /* harus tepat 1 karakter, yaitu U atau X */
        if ((p == 'U' || p == 'X') && input[1] == '\n') return p;

        printf("Pilihan tidak valid. Tekan U untuk mengulang atau X untuk keluar.\n");
    }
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
            if (feof(stdin)) break;
            buangSisaInput();
            printf("Input tinggi tidak valid!\n");
#ifdef _WIN32
            system("pause");
#endif
            pilih = 'U';
            continue;
        }

        printf("    Masukan Bahan Rumah : ");
        if (scanf(" %c", &bahan) != 1) break;
        buangSisaInput();               /* buang Enter sisa scanf */

        printf("\n");
        gambarRumah(tinggi, bahan);

        printf("\nU: Ulang\nX: Exit\n");
        pilih = bacaPilihan();

    } while (pilih == 'U');

    /* kembalikan warna terminal seperti semula */
    printf("\x1b[0m\x1b[2J\x1b[H");

    return 0;
}