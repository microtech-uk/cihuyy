/* =========================================================
   Program Bendera (Animasi) - Bahasa C
   Materi yang dipakai:
   - Struktur dasar program, variabel & tipe data, printf
   - Operator (aritmatika, perbandingan, logika, penugasan)
   - Percabangan if / if-else
   - Switch case (pilihan menu U / X)
   - Perulangan for, while, do-while
   - Array & string (char[], fgets, strlen, sprintf)
   - Procedure (void) & Function (return)
   - Parameter & argumen (termasuk array sebagai parameter)
   ========================================================= */

#include <stdio.h>      /* printf, puts, fgets, sprintf     */
#include <stdlib.h>     /* system                            */
#include <string.h>     /* strlen                            */
#include <conio.h>      /* getch: baca tombol tanpa Enter    */
#include <windows.h>    /* Sleep, SetConsoleTextAttribute    */

/* ---------- Pengaturan warna (lihat tabel di bawah) ----------
   Kode | Warna      | Bendera | Layar
    0   | hitam      | 0x00    | 0x0F
    1   | biru       | 0x10    | 0x1F
    2   | hijau      | 0x20    | 0x2F
    3   | aqua       | 0x30    | 0x3F
    4   | merah      | 0x40    | 0x4F
    5   | ungu       | 0x50    | 0x5F
    6   | kuning tua | 0x60    | 0x6F
    7   | abu muda   | 0x70    | 0x70
    8   | abu tua    | 0x80    | 0x8F
    9   | biru muda  | 0x90    | 0x9F
    A   | hijau muda | 0xA0    | 0xA0
    B   | aqua muda  | 0xB0    | 0xB0
    C   | merah muda | 0xC0    | 0xC0
    D   | ungu muda  | 0xD0    | 0xD0
    E   | kuning     | 0xE0    | 0xE0
    F   | putih      | 0xF0    | 0xF0
   ------------------------------------------------------------ */
#define WARNA_NORMAL 0x1F   /* warna layar (latar + teks) */
#define WARNA_ATAS   0x90   /* warna bendera bagian atas  */
#define WARNA_BAWAH  0xE0   /* warna bendera bagian bawah */

#define DELAY        10     /* jeda animasi per kotak (ms)       */
#define MAKS_DIGIT   3      /* tinggi maksimal 3 digit (999)     */


/* PROCEDURE: mengganti warna tulisan berikutnya */
void aturWarna(int warna) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), warna);
}


/* PROCEDURE: bersihkan layar lalu tampilkan judul */
void header() {
    char perintah[20];

    sprintf(perintah, "color %02X", WARNA_NORMAL);  /* contoh: "color 1F" */
    system(perintah);
    aturWarna(WARNA_NORMAL);
    system("cls");

    puts("================================");
    puts("=           Bendera            =");
    puts("================================");
}


/* PROCEDURE: membaca satu baris ketikan ke dalam array teks */
void bacaInput(char teks[], int ukuran) {
    int panjang, c;

    fgets(teks, ukuran, stdin);
    panjang = strlen(teks);

    if (panjang > 0 && teks[panjang - 1] == '\n') {
        teks[panjang - 1] = '\0';           /* hapus Enter di akhir */
    } else {
        while ((c = getchar()) != '\n' && c != EOF);   /* buang sisa ketikan */
    }
}


/* FUNCTION: mengubah teks menjadi angka.
   Mengembalikan angka > 0 jika valid, 0 jika tidak valid */
int cekAngka(char teks[]) {
    int i, panjang, angka = 0;

    panjang = strlen(teks);
    if (panjang == 0 || panjang > MAKS_DIGIT) {
        return 0;                           /* kosong (hanya Enter) / terlalu panjang */
    }

    for (i = 0; i < panjang; i++) {
        if (teks[i] < '0' || teks[i] > '9') {
            return 0;                       /* ada huruf / simbol / tanda minus */
        }
        angka = angka * 10 + (teks[i] - '0');   /* '5' -> 5 */
    }

    return angka;                           /* "0" menghasilkan 0 -> tidak valid */
}


/* PROCEDURE: menggambar bendera dengan animasi
   kiri ke kanan, lalu turun ke baris berikutnya */
void gambarBendera(int tinggi) {
    int warna[2] = {WARNA_ATAS, WARNA_BAWAH};   /* array warna tiap bagian */
    int lebar = tinggi * 5;
    int bagian, baris, kolom;

    for (bagian = 0; bagian < 2; bagian++) {           /* 0 = atas, 1 = bawah */
        for (baris = 0; baris < tinggi; baris++) {
            for (kolom = 0; kolom < lebar; kolom++) {
                aturWarna(warna[bagian]);
                printf(" ");
                aturWarna(WARNA_NORMAL);
                fflush(stdout);                         /* tampilkan langsung */
                Sleep(DELAY);                           /* jeda = animasi     */
            }
            printf("\n");
        }
    }
}


/* PROCEDURE: alur utama program bendera */
void bendera() {
    char input[50];
    int tinggi;
    int tombol;
    char pilihan;

    do {
        /* ---- 1. Input tinggi, diulang sampai valid ---- */
        do {
            header();
            printf("Masukkan tinggi bendera: ");
            bacaInput(input, sizeof(input));
            tinggi = cekAngka(input);

            if (tinggi <= 0) {
                printf("Input tidak valid. Masukkan angka positif untuk tinggi bendera.");
                while (getch() != '\r');            /* tunggu tombol Enter */
            }
        } while (tinggi <= 0);

        /* ---- 2. Gambar bendera ---- */
        gambarBendera(tinggi);

        /* ---- 3. Menu U / X tanpa Enter ---- */
        puts("U: Ulang");
        puts("X: Exit");
        printf("Pilihan: ");

        pilihan = ' ';
        while (pilihan == ' ') {
            tombol = getch();

            switch (tombol) {
                case 'U':
                case 'u':                           /* fall-through: U dan u sama */
                    pilihan = 'U';
                    break;
                case 'X':
                case 'x':
                    pilihan = 'X';
                    break;
                case 0:
                case 224:                           /* tombol khusus (panah, F1, dll.) */
                    getch();                        /* buang kode keduanya */
                    break;
                default:                            /* tombol lain diabaikan */
                    break;
            }
        }
    } while (pilihan == 'U');

    /* ---- 4. Keluar: kembalikan warna console ---- */
    system("color 07");
    system("cls");
}


int main() {
    bendera();
    return 0;
}