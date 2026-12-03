#include <stdio.h>
#include <stdlib.h>
#include <windows.h> 

void posisiKursor(int baris, int kolom) {
    printf("\033[%d;%dH", baris, kolom);
}

void animasiKotak() {
    int i;

    for (i = 0; i < 30; i++) {
        posisiKursor(10, 26 + i);
        printf("-");
        Sleep(30);
    }

    for (i = 0; i < 5; i++) {
        posisiKursor(11 + i, 55);
        printf("|");
        Sleep(30);
    }

    for (i = 0; i < 30; i++) {
        posisiKursor(15, 55 - i);
        printf("-");
        Sleep(30);
    }

    for (i = 0; i < 5; i++) {
        posisiKursor(15 - i, 26);
        printf("|");
        Sleep(30);
    }
}

void tampilkanTulisan() {
    posisiKursor(12, 32);
    printf("TERIMA KASIH KAKAK");

    posisiKursor(13, 36);
    printf("#FTIUKSW2024");
}

void hitungMundur() {
    int i;

    for (i = 5; i >= 1; i--) {
        posisiKursor(18, 34);
        printf("Closing in %d seconds", i);

        Sleep(1000);
    }
}

int main() {

    printf("\033[100m");
    printf("\033[2J");

    animasiKotak();

    tampilkanTulisan();

    hitungMundur();

    printf("\033[0m");
    printf("\033[2J");
    printf("\033[H");

    return 0;
}
