#include <stdio.h>
#include <stdlib.h>
#include <windows.h>   

#define JUMLAH_AUTHOR 4    
#define GESER_KIRI    32  

void baris_kosong(int n) {
    for (int i = 0; i < n; i++) {
        printf("\n");
    }
}

void geser_kiri() {
    for (int i = 0; i < GESER_KIRI; i++) {
        printf(" ");
    }
}


void ketik(char teks[], int jeda) {
    for (int i = 0; teks[i] != '\0'; i++) {
        printf("%c", teks[i]);
        fflush(stdout);
        Sleep(jeda);
    }
}

void tampil_garis() {
    geser_kiri();
    ketik("================= THE AUTHOR ===================", 20);
    printf("\n");
}

void tampil_author(char nama[], char nim[]) {
    geser_kiri();
    ketik("NAMA    : ", 30);
    ketik(nama, 30);
    printf("\n");

    geser_kiri();
    ketik("NIM     : ", 30);
    ketik(nim, 30);
    printf("\n");

    Sleep(300);
}

// author
int main() {
    char nama[JUMLAH_AUTHOR][40] = {
        "Jesen Marselino Pakpahan",
        "Yoseph Immanuel Nainggolan",
        "Matthew Sequaia Marvino Metekohy",
        "Septuaginta Clea Gavrila Barthimeus"
    };
    char nim[JUMLAH_AUTHOR][10] = {
        "672026072",
        "672026073",
        "672026074",
        "672026096"
    };

    system("color 6F");
    system("cls");

    
    baris_kosong(2);
    tampil_garis();

    baris_kosong(2);
    for (int i = 0; i < JUMLAH_AUTHOR; i++) {
        tampil_author(nama[i], nim[i]);

        baris_kosong(2);
    }

    tampil_garis();

    baris_kosong(2);
    printf("Press Enter to Continue. . .");
    getchar();

    return 0;
}