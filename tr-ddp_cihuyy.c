#include <stdio.h>                                                      // Menyertakan pustaka standar input/output (printf, scanf, puts, putchar, getchar)
#include <stdlib.h>                                                     // Menyertakan pustaka fungsi sistem dan acak (system, rand, srand, exit)
#include <string.h>                                                     // Menyertakan pustaka fungsi string (strlen, strcmp)
#include <time.h>                                                       // Menyertakan pustaka waktu sistem untuk bibit angka acak (time)
#include <windows.h>                                                    // Menyertakan pustaka API Windows (COORD, Sleep, SetConsoleCursorPosition)
#include <conio.h>                                                      // Menyertakan pustaka input konsol tanpa Enter (_getch)

#define LEBAR_KOTAK 53                                                  // Mendefinisikan konstanta lebar bagian dalam bingkai menu (53 kolom)

// =====================================================================
// DEKLARASI PROTOTIPE PROSEDUR & FUNGSI SELURUH MODUL
// =====================================================================
void go(int x, int y);                                                  // Prototipe prosedur pengatur koordinat kursor konsol (kolom x, baris y)
void judul(char teks[], int y);                                         // Prototipe prosedur pencetak teks rata tengah pada layar
void splash();                                                          // Prototipe prosedur layar pembuka loading bar dan kotak login
int daftar();                                                           // Prototipe fungsi verifikasi username dan password login
void garisBintang();                                                    // Prototipe prosedur pencetak garis horizontal bingkai '*'
void barisKiri(char teks[]);                                            // Prototipe prosedur pencetak baris menu rata kiri di dalam kotak
void barisTengah(char teks[]);                                          // Prototipe prosedur pencetak baris judul rata tengah di dalam kotak
void animasi();                                                         // Prototipe prosedur animasi "Loading..." sebelum masuk ke sub-program
void borderanimasi(int x, int y, int lebar, int tinggi);                // Prototipe prosedur animasi bingkai garis ganda layar penutup
void keluar();                                                          // Prototipe prosedur layar penutup dengan hitung mundur keluar
void tungguEnter();                                                     // Prototipe prosedur jeda menunggu penekanan tombol Enter
void rumahPola();                                                       // Prototipe prosedur placeholder Menu 1 (Rumah Pola)
void restaurant();                                                      // Prototipe prosedur placeholder Menu 2 (Restaurant)
void batuGuntingKertas();                                               // Prototipe prosedur utama Menu 3 (Batu Gunting Kertas)
void bendera();                                                         // Prototipe prosedur placeholder Menu 4 (Bendera)
void author();                                                          // Prototipe prosedur placeholder Menu 5 (Author)
void opsi();                                                            // Prototipe prosedur pengendali tampilan dan navigasi List Menu

// =====================================================================
// PROGRAM UTAMA (ALUR EKSEKUSI: LOGIN -> LIST MENU -> PROGRAM 3)
// =====================================================================
int main() {                                                            // Fungsi utama tempat program gabungan mulai dieksekusi
    splash();                                                           // Memanggil prosedur splash() untuk animasi loading dan bingkai login
    if (daftar() == 1) {                                                // Memanggil fungsi daftar() dan mengecek apakah login berhasil
        opsi();                                                         // Memanggil prosedur opsi() untuk masuk ke daftar menu utama
    }                                                                   // Akhir percabangan pengecekan status login
    return 0;                                                           // Mengembalikan nilai 0 menandakan program berakhir dengan normal
}                                                                       // Akhir fungsi main()

// =====================================================================
// BAGIAN 1: FUNGSI BANTU KOORDINAT KURSOR
// =====================================================================
void go(int x, int y) {                                                 // Definisi prosedur pengatur koordinat kursor konsol
    COORD pos;                                                          // Mendeklarasikan variabel struktur koordinat Windows
    pos.X = x;                                                          // Mengisi nilai koordinat kolom horizontal X
    pos.Y = y;                                                          // Mengisi nilai koordinat baris vertikal Y
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);     // Memindahkan posisi kursor konsol ke titik (x, y)
}                                                                       // Akhir prosedur go()

// =====================================================================
// BAGIAN 2: MODUL LOGIN (SPLASH SCREEN + FORM LOGIN)
// =====================================================================
void judul(char teks[], int y) {                                        // Definisi prosedur pencetak teks tepat di tengah layar (lebar 113)
    int lebarLayar = 113;                                               // Menyimpan konstanta lebar layar konsol standar sebanyak 113 kolom
    int panjang = strlen(teks);                                         // Menghitung panjang karakter string teks menggunakan strlen()
    int x = (lebarLayar - panjang) / 2;                                 // Menghitung titik awal kolom x agar posisi teks berada di tengah
    go(x, y);                                                           // Memindahkan kursor ke koordinat tengah (x, y)
    printf("%s", teks);                                                 // Mencetak isi array string teks ke layar konsol
}                                                                       // Akhir prosedur judul()

void splash() {                                                         // Definisi prosedur animasi loading bar 0-100% dan bingkai form login
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk perulangan for

    system("color 8f");                                                 // Mengatur warna konsol: latar abu-abu (8) dan teks putih terang (f)
    judul("SELAMAT DATANG DI TUGAS RANCANG KELOMPOK", 7);               // Menampilkan teks sambutan di tengah layar pada baris ke-7

    go(29, 11);                                                         // Mengarahkan kursor ke pojok kiri atas bingkai loading bar
    putchar(201);                                                       // Mencetak karakter sudut kiri atas garis ganda ASCII (201)
    for (i = 0; i <= 50; i++) {                                         // Perulangan for sebanyak 51 kali untuk menggambar garis horizontal atas
        putchar(205);                                                   // Mencetak karakter garis horizontal ganda ASCII (205)
    }                                                                   // Akhir perulangan garis atas loading bar
    go(29, 12);                                                         // Mengarahkan kursor ke dinding kiri bingkai loading bar
    putchar(186);                                                       // Mencetak karakter garis vertikal ganda ASCII (186)
    go(29, 13);                                                         // Mengarahkan kursor ke pojok kiri bawah bingkai loading bar
    putchar(200);                                                       // Mencetak karakter sudut kiri bawah garis ganda ASCII (200)
    go(30, 13);                                                         // Mengarahkan kursor ke sebelah kanan sudut kiri bawah
    for (i = 0; i <= 50; i++) {                                         // Perulangan for sebanyak 51 kali untuk menggambar garis horizontal bawah
        putchar(205);                                                   // Mencetak karakter garis horizontal ganda ASCII (205)
    }                                                                   // Akhir perulangan garis bawah loading bar
    go(81, 11);                                                         // Mengarahkan kursor ke pojok kanan atas bingkai loading bar
    putchar(187);                                                       // Mencetak karakter sudut kanan atas garis ganda ASCII (187)
    go(81, 12);                                                         // Mengarahkan kursor ke dinding kanan bingkai loading bar
    putchar(186);                                                       // Mencetak karakter garis vertikal ganda ASCII (186)
    go(81, 13);                                                         // Mengarahkan kursor ke pojok kanan bawah bingkai loading bar
    putchar(188);                                                       // Mencetak karakter sudut kanan bawah garis ganda ASCII (188)

    for (i = 0; i <= 50; i++) {                                         // Perulangan for dari 0 sampai 50 untuk mengisi bar loading 0% - 100%
        Sleep(35);                                                      // Memberi jeda waktu 35 milidetik agar animasi terlihat berjalan
        go(49, 9);                                                      // Mengarahkan kursor ke baris ke-9 kolom 49 di atas bingkai
        printf("Loading : %d %c ", i * 2, '%');                         // Menampilkan persentase loading kelipatan 2% hingga mencapai 100%
        go(i + 30, 12);                                                 // Mengarahkan kursor ke posisi kolom pengisian di dalam bingkai
        putchar(219);                                                   // Mencetak karakter blok penuh ASCII (219) sebagai indikator bar
    }                                                                   // Akhir perulangan animasi pengisian loading bar

    system("cls");                                                      // Membersihkan seluruh tampilan layar sebelum menggambar kotak login

    go(40, 10);                                                         // Mengarahkan kursor ke titik awal pojok kiri atas kotak login
    putchar(201);                                                       // Mencetak karakter sudut kiri atas garis ganda ASCII (201)
    for (i = 0; i < 36; i++) {                                          // Perulangan for sebanyak 36 kali untuk garis atas kotak login
        putchar(205);                                                   // Mencetak karakter garis horizontal ganda ASCII (205)
        Sleep(20);                                                      // Memberi jeda 20 milidetik untuk efek animasi menggambar garis
    }                                                                   // Akhir perulangan garis atas kotak login
    putchar(187);                                                       // Mencetak karakter sudut kanan atas garis ganda ASCII (187)

    for (i = 0; i <= 10; i++) {                                         // Perulangan for sebanyak 11 baris untuk dinding kiri kotak login
        Sleep(30);                                                      // Memberi jeda 30 milidetik tiap baris dinding kiri
        go(40, i + 11);                                                 // Mengarahkan kursor ke kolom 40 pada baris ke-(i + 11)
        putchar(186);                                                   // Mencetak karakter garis vertikal ganda ASCII (186)
        putchar(' ');                                                   // Mencetak spasi kosong di sisi dalam dinding kiri
    }                                                                   // Akhir perulangan dinding kiri kotak login

    for (i = 0; i <= 10; i++) {                                         // Perulangan for sebanyak 11 baris untuk dinding kanan kotak login
        Sleep(30);                                                      // Memberi jeda 30 milidetik tiap baris dinding kanan
        go(77, i + 11);                                                 // Mengarahkan kursor ke kolom 77 pada baris ke-(i + 11)
        putchar(186);                                                   // Mencetak karakter garis vertikal ganda ASCII (186)
        putchar(' ');                                                   // Mencetak spasi kosong di sisi luar dinding kanan
    }                                                                   // Akhir perulangan dinding kanan kotak login

    go(40, 22);                                                         // Mengarahkan kursor ke pojok kiri bawah kotak login
    putchar(200);                                                       // Mencetak karakter sudut kiri bawah garis ganda ASCII (200)
    for (i = 0; i < 36; i++) {                                          // Perulangan for sebanyak 36 kali untuk garis bawah kotak login
        Sleep(20);                                                      // Memberi jeda 20 milidetik tiap segmen garis bawah
        putchar(205);                                                   // Mencetak karakter garis horizontal ganda ASCII (205)
    }                                                                   // Akhir perulangan garis bawah kotak login
    putchar(188);                                                       // Mencetak karakter sudut kanan bawah garis ganda ASCII (188)
}                                                                       // Akhir prosedur splash()

int daftar() {                                                          // Definisi fungsi proses input dan verifikasi username serta password
    char userBenar[] = "admin";                                         // Mendeklarasikan array string untuk menyimpan username yang valid
    char passBenar[] = "123";                                           // Mendeklarasikan array string untuk menyimpan password yang valid
    char user[20];                                                      // Mendeklarasikan array karakter untuk menampung input username
    char pass[20];                                                      // Mendeklarasikan array karakter untuk menampung input password
    int panjang;                                                        // Mendeklarasikan variabel penghitung panjang karakter yang diketik
    int ch;                                                             // Mendeklarasikan variabel penampung kode ASCII tombol yang ditekan

    while (1) {                                                         // Perulangan tak terbatas while(1) hingga pengguna berhasil login
        system("color 8f");                                             // Memastikan tema warna konsol tetap abu-abu dengan teks putih

        go(41, 16);                                                     // Mengarahkan kursor ke baris input username di dalam kotak
        printf("%35s", "");                                             // Menghapus sisa teks sebelumnya dengan mencetak 35 spasi kosong
        go(41, 17);                                                     // Mengarahkan kursor ke baris input password di dalam kotak
        printf("%35s", "");                                             // Menghapus sisa teks password sebelumnya dengan 35 spasi kosong
        go(41, 20);                                                     // Mengarahkan kursor ke baris pesan status di bagian bawah kotak
        printf("%35s", "");                                             // Menghapus pesan status login sebelumnya dengan 35 spasi kosong

        go(51, 16);                                                     // Mengarahkan kursor ke posisi label USERNAME di dalam kotak
        printf("USERNAME : ");                                          // Mencetak label teks "USERNAME : " ke layar
        panjang = 0;                                                    // Mengatur ulang indeks panjang karakter username ke 0
        while (1) {                                                     // Perulangan while untuk membaca karakter username satu per satu
            ch = _getch();                                              // Membaca satu karakter tombol tanpa menampilkannya otomatis
            if (ch == 0 || ch == 224) {                                 // Mengecek apakah tombol yang ditekan adalah tombol fungsi/panah
                _getch();                                               // Membuang kode kedua dari tombol spesial agar tidak terbaca huruf
            } else if (ch == 13) {                                      // Mengecek apakah pengguna menekan tombol Enter (kode ASCII 13)
                if (panjang > 0) {                                      // Memastikan username tidak kosong sebelum selesai mengetik
                    user[panjang] = '\0';                               // Menambahkan karakter null terminator di akhir string user
                    break;                                              // Keluar dari perulangan input username
                }                                                       // Akhir pengecekan panjang username > 0
            } else if (ch == 8) {                                       // Mengecek apakah pengguna menekan tombol Backspace (ASCII 8)
                if (panjang > 0) {                                      // Mengecek apakah masih ada karakter yang bisa dihapus
                    panjang--;                                          // Mengurangi indeks panjang karakter sebanyak 1
                    user[panjang] = '\0';                               // Menghapus karakter terakhir pada array user dengan null
                    printf("\b \b");                                    // Memundurkan kursor, menimpa karakter dengan spasi, lalu mundur
                }                                                       // Akhir pengecekan panjang > 0 saat Backspace
            } else if (ch > 31 && ch <= 126 && panjang <= 13) {         // Mengecek karakter cetak ASCII (32-126) dengan batas 14 huruf
                user[panjang] = ch;                                     // Menyimpan karakter ke dalam array user pada indeks panjang
                panjang++;                                              // Menaikkan indeks panjang karakter sebanyak 1
                putchar(ch);                                            // Menampilkan karakter asli yang diketik ke layar
            }                                                           // Akhir blok percabangan pembacaan karakter username
        }                                                               // Akhir perulangan input username

        go(51, 17);                                                     // Mengarahkan kursor ke posisi label PASSWORD di dalam kotak
        printf("PASSWORD : ");                                          // Mencetak label teks "PASSWORD : " ke layar
        panjang = 0;                                                    // Mengatur ulang indeks panjang karakter password ke 0
        while (1) {                                                     // Perulangan while untuk membaca karakter password satu per satu
            ch = _getch();                                              // Membaca satu karakter tombol tanpa menampilkan huruf aslinya
            if (ch == 0 || ch == 224) {                                 // Mengecek apakah tombol yang ditekan adalah tombol spesial
                _getch();                                               // Membuang kode lanjutan tombol spesial dari buffer keyboard
            } else if (ch == 13) {                                      // Mengecek apakah pengguna menekan tombol Enter (ASCII 13)
                pass[panjang] = '\0';                                   // Menutup array string pass dengan karakter null terminator
                break;                                                  // Keluar dari perulangan input password
            } else if (ch == 8) {                                       // Mengecek apakah pengguna menekan tombol Backspace (ASCII 8)
                if (panjang > 0) {                                      // Mengecek apakah masih ada karakter password yang tersimpan
                    panjang--;                                          // Mengurangi indeks panjang karakter sebanyak 1
                    pass[panjang] = '\0';                               // Menghapus karakter terakhir pada array pass
                    printf("\b \b");                                    // Menghapus satu tanda bintang '*' di layar konsol
                }                                                       // Akhir pengecekan panjang > 0 saat Backspace
            } else if (ch > 31 && ch <= 126 && panjang <= 13) {         // Mengecek karakter valid ASCII dengan batas maksimal 14 karakter
                pass[panjang] = ch;                                     // Menyimpan karakter asli ke dalam array pass
                panjang++;                                              // Menaikkan indeks panjang karakter sebanyak 1
                putchar('*');                                           // Menampilkan simbol bintang '*' sebagai sensor keamanan password
            }                                                           // Akhir blok percabangan pembacaan karakter password
        }                                                               // Akhir perulangan input password

        if (strcmp(user, userBenar) == 0 && strcmp(pass, passBenar) == 0) { // Membandingkan string input dengan kredensial yang benar
            go(52, 20);                                                 // Mengarahkan kursor ke bagian bawah dalam kotak login
            printf("Login Berhasil");                                   // Menampilkan pemberitahuan bahwa proses login sukses
            _getch();                                                   // Menunggu pengguna menekan sembarang tombol untuk melanjutkan
            system("cls");                                              // Membersihkan layar sebelum masuk ke menu utama
            return 1;                                                   // Mengembalikan nilai 1 sebagai tanda login berhasil
        } else {                                                        // Blok else jika username atau password tidak sesuai
            go(47, 20);                                                 // Mengarahkan kursor ke posisi pesan gagal di dalam kotak
            printf("Username/Password Salah.");                         // Menampilkan pesan kesalahan login kepada pengguna
            _getch();                                                   // Menunggu tombol ditekan sebelum mengulang form login
        }                                                               // Akhir blok percabangan validasi kredensial
    }                                                                   // Akhir perulangan utama form login
}                                                                       // Akhir fungsi daftar()

// =====================================================================
// BAGIAN 3: MODUL LIST MENU UTAMA & LAYAR PENUTUP
// =====================================================================
void garisBintang() {                                                   // Definisi prosedur pencetak garis pembatas bingkai bintang '*'
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk perulangan for
    printf("\t\t\t\t\t");                                               // Mencetak 5 tabulasi agar posisi kotak berada di tengah layar
    for (i = 0; i < LEBAR_KOTAK + 2; i++) {                             // Perulangan for sebanyak 55 kali (53 isi + 2 sisi bingkai)
        putchar('*');                                                   // Mencetak satu karakter bintang '*' pembentuk bingkai
    }                                                                   // Akhir perulangan pencetakan bintang
    putchar('\n');                                                      // Mencetak karakter baris baru setelah garis selesai digambar
}                                                                       // Akhir prosedur garisBintang()

void barisKiri(char teks[]) {                                           // Definisi prosedur pencetak teks rata kiri di dalam kotak menu
    printf("\t\t\t\t\t*%-*s*\n", LEBAR_KOTAK, teks);                 // Mencetak teks rata kiri dengan lebar tetap 53 kolom di antara '*'
}                                                                       // Akhir prosedur barisKiri()

void barisTengah(char teks[]) {                                         // Definisi prosedur pencetak teks rata tengah di dalam kotak menu
    int len = strlen(teks);                                             // Menghitung panjang karakter string teks menggunakan strlen()
    int kiri = (LEBAR_KOTAK - len) / 2;                                 // Menghitung jumlah spasi di sisi kiri agar teks berada di tengah
    printf("\t\t\t\t\t*%*s%s%*s*\n", kiri, "", teks, LEBAR_KOTAK - kiri - len, ""); // Mencetak teks dengan spasi kiri-kanan seimbang
}                                                                       // Akhir prosedur barisTengah()

void animasi() {                                                        // Definisi prosedur animasi "Loading..." sebelum masuk sub-program
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk perulangan titik loading
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\tLoading");          // Mencetak kata "Loading" pada posisi tengah layar konsol
    for (i = 0; i < 3; i++) {                                           // Perulangan for sebanyak 3 kali untuk menambahkan tiga titik
        Sleep(500);                                                     // Memberi jeda waktu 500 milidetik (0,5 detik) per titik
        putchar('.');                                                   // Mencetak satu karakter titik '.' ke layar
    }                                                                   // Akhir perulangan animasi titik loading
    putchar('\n');                                                      // Mencetak baris baru setelah animasi loading selesai
}                                                                       // Akhir prosedur animasi()

void borderanimasi(int x, int y, int lebar, int tinggi) {               // Definisi prosedur animasi bingkai garis ganda untuk layar Exit
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk menggambar setiap sisi
    for (i = 0; i <= lebar; i++) {                                      // Perulangan menggambar sisi atas bingkai dari kiri ke kanan
        go(x + i, y);                                                   // Mengarahkan kursor ke koordinat garis atas
        putchar(205);                                                   // Mencetak karakter garis horizontal ganda ASCII (205)
        Sleep(20);                                                      // Memberi jeda 20 milidetik untuk efek animasi
    }                                                                   // Akhir perulangan sisi atas bingkai
    for (i = 1; i < tinggi; i++) {                                      // Perulangan menggambar sisi kanan bingkai dari atas ke bawah
        go(x + lebar, y + i);                                           // Mengarahkan kursor ke koordinat garis kanan
        putchar(186);                                                   // Mencetak karakter garis vertikal ganda ASCII (186)
        Sleep(20);                                                      // Memberi jeda 20 milidetik untuk efek animasi
    }                                                                   // Akhir perulangan sisi kanan bingkai
    for (i = lebar; i >= 0; i--) {                                      // Perulangan menggambar sisi bawah bingkai dari kanan ke kiri
        go(x + i, y + tinggi);                                          // Mengarahkan kursor ke koordinat garis bawah
        putchar(205);                                                   // Mencetak karakter garis horizontal ganda ASCII (205)
        Sleep(20);                                                      // Memberi jeda 20 milidetik untuk efek animasi
    }                                                                   // Akhir perulangan sisi bawah bingkai
    for (i = tinggi - 1; i > 0; i--) {                                  // Perulangan menggambar sisi kiri bingkai dari bawah ke atas
        go(x, y + i);                                                   // Mengarahkan kursor ke koordinat garis kiri
        putchar(186);                                                   // Mencetak karakter garis vertikal ganda ASCII (186)
        Sleep(20);                                                      // Memberi jeda 20 milidetik untuk efek animasi
    }                                                                   // Akhir perulangan sisi kiri bingkai
}                                                                       // Akhir prosedur borderanimasi()

void keluar() {                                                         // Definisi prosedur layar penutup saat pengguna memilih Menu 6 (Exit)
    char baris1[] = "TERIMA KASIH";                                     // Menyimpan string ucapan terima kasih pada array karakter baris1
    char baris2[] = "TUGAS RANCANG KELOMPOK";                           // Menyimpan string judul kelompok pada array karakter baris2
    int len1 = strlen(baris1);                                          // Menghitung panjang karakter string baris1
    int len2 = strlen(baris2);                                          // Menghitung panjang karakter string baris2
    int lebar;                                                          // Mendeklarasikan variabel lebar kotak penutup
    int tinggi = 5;                                                     // Menetapkan tinggi bingkai penutup sebanyak 5 baris
    int startX;                                                         // Mendeklarasikan variabel koordinat awal kolom bingkai
    int startY = (30 - tinggi) / 2;                                     // Menghitung koordinat awal baris agar bingkai di tengah vertikal
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk hitung mundur

    if (len1 > len2) {                                                  // Percabangan if-else untuk menentukan panjang teks terlebar
        lebar = len1 + 4;                                               // Mengatur lebar kotak berdasarkan len1 ditambah ruang tepi 4 kolom
    } else {                                                            // Jika len2 lebih panjang atau sama dengan len1
        lebar = len2 + 4;                                               // Mengatur lebar kotak berdasarkan len2 ditambah ruang tepi 4 kolom
    }                                                                   // Akhir blok penentuan lebar kotak
    startX = (115 - lebar) / 2;                                         // Menghitung titik awal kolom X agar bingkai di tengah horizontal

    system("color 8f");                                                 // Mengatur warna layar penutup menjadi abu-abu dengan teks putih
    borderanimasi(startX, startY, lebar, tinggi);                       // Memanggil prosedur borderanimasi() untuk menggambar bingkai penutup

    go(startX + (lebar - len1) / 2, startY + tinggi / 2 - 1);           // Mengarahkan kursor ke posisi tengah atas di dalam bingkai
    printf("%s", baris1);                                               // Mencetak teks "TERIMA KASIH" di dalam bingkai
    go(startX + (lebar - len2) / 2, startY + tinggi / 2 + 1);           // Mengarahkan kursor ke posisi tengah bawah di dalam bingkai
    printf("%s", baris2);                                               // Mencetak teks "TUGAS RANCANG KELOMPOK" di dalam bingkai

    for (i = 5; i > 0; i--) {                                           // Perulangan for hitung mundur dari 5 detik ke 1 detik
        go(startX + (lebar - 20) / 2, startY + tinggi / 2 + 8);         // Mengarahkan kursor ke bawah bingkai untuk pesan hitung mundur
        printf("Closing in %d seconds", i);                             // Menampilkan sisa waktu penutupan program dalam detik
        Sleep(1000);                                                    // Menjeda program selama 1000 milidetik (1 detik)
    }                                                                   // Akhir perulangan hitung mundur
    exit(0);                                                            // Menghentikan eksekusi seluruh program secara langsung
}                                                                       // Akhir prosedur keluar()

void tungguEnter() {                                                    // Definisi prosedur jeda sebelum kembali ke menu utama
    printf("\n\t\t\tTekan Enter untuk kembali ke menu...");            // Mencetak instruksi untuk menekan tombol Enter
    getchar();                                                          // Menunggu pengguna menekan tombol Enter dari keyboard
}                                                                       // Akhir prosedur tungguEnter()

void rumahPola() {                                                      // Definisi prosedur sementara (placeholder) untuk Menu 1
    printf("\n\n\t\t\t[Program 1 - Rumah Pola] belum tersedia.\n");  // Menampilkan keterangan bahwa modul rekan tim belum digabung
    tungguEnter();                                                      // Memanggil prosedur tungguEnter() sebelum kembali ke menu
}                                                                       // Akhir prosedur rumahPola()

void restaurant() {                                                     // Definisi prosedur sementara (placeholder) untuk Menu 2
    printf("\n\n\t\t\t[Program 2 - Restaurant] belum tersedia.\n");  // Menampilkan keterangan bahwa modul rekan tim belum digabung
    tungguEnter();                                                      // Memanggil prosedur tungguEnter() sebelum kembali ke menu
}                                                                       // Akhir prosedur restaurant()

void bendera() {                                                        // Definisi prosedur sementara (placeholder) untuk Menu 4
    printf("\n\n\t\t\t[Program 4 - Bendera] belum tersedia.\n");     // Menampilkan keterangan bahwa modul rekan tim belum digabung
    tungguEnter();                                                      // Memanggil prosedur tungguEnter() sebelum kembali ke menu
}                                                                       // Akhir prosedur bendera()

void author() {                                                         // Definisi prosedur sementara (placeholder) untuk Menu 5
    printf("\n\n\t\t\t[Program 5 - Author] belum tersedia.\n");      // Menampilkan keterangan bahwa modul rekan tim belum digabung
    tungguEnter();                                                      // Memanggil prosedur tungguEnter() sebelum kembali ke menu
}                                                                       // Akhir prosedur author()

void opsi() {                                                           // Definisi prosedur utama untuk menampilkan dan memproses List Menu
    int pilihan;                                                        // Mendeklarasikan variabel integer pilihan untuk nomor menu pengguna
    int statusInput;                                                    // Mendeklarasikan variabel penampung hasil validasi fungsi scanf()

    while (1) {                                                         // Perulangan tak terbatas while(1) agar menu selalu tampil kembali
        system("color 1f");                                             // Mengatur warna konsol menjadi latar biru (1) dan teks putih (f)
        system("cls");                                                  // Membersihkan layar konsol sebelum menggambar kotak menu
        printf("\n\n\n\n\n\n\n\n\n\n");                              // Mencetak 10 baris kosong agar kotak menu berada di tengah vertikal

        garisBintang();                                                 // Mencetak garis bingkai atas kotak menu
        barisTengah("KELOMPOK Cihuyy");                                 // Mencetak judul header kelompok rata tengah di dalam kotak
        garisBintang();                                                 // Mencetak garis pembatas antara header dan daftar menu
        barisTengah("Menu :");                                          // Mencetak label sub-judul "Menu :" rata tengah di dalam kotak
        barisKiri(" 1. Rumah Pola");                                    // Mencetak pilihan menu nomor 1 rata kiri di dalam kotak
        barisKiri(" 2. Restaurant");                                    // Mencetak pilihan menu nomor 2 rata kiri di dalam kotak
        barisKiri(" 3. Batu Gunting Kertas");                           // Mencetak pilihan menu nomor 3 rata kiri di dalam kotak
        barisKiri(" 4. Bendera");                                       // Mencetak pilihan menu nomor 4 rata kiri di dalam kotak
        barisKiri(" 5. Author");                                        // Mencetak pilihan menu nomor 5 rata kiri di dalam kotak
        barisKiri(" 6. Exit");                                          // Mencetak pilihan menu nomor 6 rata kiri di dalam kotak
        garisBintang();                                                 // Mencetak garis bingkai bawah kotak menu
        printf("\t\t\t\t\tPilihan : ");                              // Menampilkan prompt input pilihan sejajar di bawah kotak menu

        statusInput = scanf("%d", &pilihan);                            // Membaca input bilangan bulat pengguna menggunakan scanf()
        while (getchar() != '\n');                                      // Membersihkan sisa karakter atau Enter di buffer input keyboard

        if (statusInput != 1) {                                         // Mengecek apakah pengguna memasukkan huruf/simbol (bukan angka)
            pilihan = -1;                                               // Mengubah nilai pilihan menjadi -1 agar diarahkan ke blok default
        }                                                               // Akhir blok validasi tipe input angka

        switch (pilihan) {                                              // Percabangan switch-case untuk menyeleksi nomor menu pilihan
            case 1:                                                     // Kasus jika pengguna memilih angka 1 (Rumah Pola)
                system("cls");                                          // Membersihkan layar sebelum animasi transisi
                animasi();                                              // Menampilkan animasi "Loading..."
                system("cls");                                          // Membersihkan layar setelah animasi selesai
                rumahPola();                                            // Memanggil prosedur rumahPola()
                break;                                                  // Menghentikan eksekusi switch-case setelah case 1 selesai
            case 2:                                                     // Kasus jika pengguna memilih angka 2 (Restaurant)
                system("cls");                                          // Membersihkan layar sebelum animasi transisi
                animasi();                                              // Menampilkan animasi "Loading..."
                system("cls");                                          // Membersihkan layar setelah animasi selesai
                restaurant();                                           // Memanggil prosedur restaurant()
                break;                                                  // Menghentikan eksekusi switch-case setelah case 2 selesai
            case 3:                                                     // Kasus jika pengguna memilih angka 3 (Batu Gunting Kertas)
                system("cls");                                          // Membersihkan layar sebelum animasi transisi
                animasi();                                              // Menampilkan animasi "Loading..."
                system("cls");                                          // Membersihkan layar setelah animasi selesai
                batuGuntingKertas();                                    // Memanggil prosedur batuGuntingKertas()
                break;                                                  // Menghentikan eksekusi switch-case setelah case 3 selesai
            case 4:                                                     // Kasus jika pengguna memilih angka 4 (Bendera)
                system("cls");                                          // Membersihkan layar sebelum animasi transisi
                animasi();                                              // Menampilkan animasi "Loading..."
                system("cls");                                          // Membersihkan layar setelah animasi selesai
                bendera();                                              // Memanggil prosedur bendera()
                break;                                                  // Menghentikan eksekusi switch-case setelah case 4 selesai
            case 5:                                                     // Kasus jika pengguna memilih angka 5 (Author)
                system("cls");                                          // Membersihkan layar sebelum animasi transisi
                animasi();                                              // Menampilkan animasi "Loading..."
                system("cls");                                          // Membersihkan layar setelah animasi selesai
                author();                                               // Memanggil prosedur author()
                break;                                                  // Menghentikan eksekusi switch-case setelah case 5 selesai
            case 6:                                                     // Kasus jika pengguna memilih angka 6 (Exit)
                system("cls");                                          // Membersihkan layar sebelum menampilkan layar penutup
                keluar();                                               // Memanggil prosedur keluar() untuk menutup program
                break;                                                  // Menghentikan eksekusi switch-case setelah case 6 selesai
            default:                                                    // Blok default jika angka di luar 1-6 atau input tidak valid
                puts("Pilihan tidak tersedia, coba lagi.");             // Menampilkan pemberitahuan bahwa pilihan tidak ada di menu
                Sleep(1000);                                            // Menunggu 1 detik sebelum mengulang tampilan daftar menu
                break;                                                  // Menghentikan eksekusi blok default
        }                                                               // Akhir struktur percabangan switch-case
    }                                                                   // Akhir perulangan utama daftar menu
}                                                                       // Akhir prosedur opsi()

// =====================================================================
// BAGIAN 4: MODUL PROGRAM 3 (BATU GUNTING KERTAS)
// =====================================================================
void batuGuntingKertas() {                                              // Definisi prosedur permainan Batu Gunting Kertas melawan komputer
    int pilihan;                                                        // Mendeklarasikan variabel integer untuk menyimpan pilihan pemain
    int komputer;                                                       // Mendeklarasikan variabel integer untuk pilihan acak komputer
    int statusInput;                                                    // Mendeklarasikan variabel penampung status keberhasilan scanf()
    char ulang = 'y';                                                   // Mendeklarasikan variabel karakter penentu pengulangan permainan

    system("color 3f");                                                 // Mengatur warna konsol: latar biru aqua (3) dan teks putih (f)
    srand(time(NULL));                                                  // Menginisialisasi bibit angka acak berdasarkan waktu sistem saat ini

    do {                                                                // Perulangan do-while agar permainan berjalan minimal satu putaran
        system("cls");                                                  // Membersihkan layar konsol setiap kali ronde baru dimulai
        puts("\n=== BATU GUNTING KERTAS ===");                           // Menampilkan judul header permainan menggunakan puts()
        puts("1 untuk Batu");                                           // Menampilkan keterangan pilihan angka 1 adalah Batu
        puts("2 untuk Kertas");                                         // Menampilkan keterangan pilihan angka 2 adalah Kertas
        puts("3 untuk Gunting");                                        // Menampilkan keterangan pilihan angka 3 adalah Gunting
        puts("9 untuk keluar");                                         // Menampilkan keterangan pilihan angka 9 untuk kembali ke menu
        printf("Kamu mau pake apa? : ");                                // Menampilkan prompt pertanyaan pilihan kepada pemain

        statusInput = scanf("%d", &pilihan);                            // Membaca input bilangan bulat pemain menggunakan scanf()
        while (getchar() != '\n');                                      // Membersihkan sisa karakter atau tombol Enter pada buffer input

        if (statusInput != 1) {                                         // Mengecek apakah pemain memasukkan input selain angka
            pilihan = -1;                                               // Mengatur nilai pilihan menjadi -1 agar dianggap tidak valid
        }                                                               // Akhir pengecekan validitas tipe input angka

        if (pilihan == 9) {                                             // Mengecek apakah pemain memilih angka 9 untuk keluar permainan
            puts("\nTerima Kasih Telah Bermain :D");                    // Menampilkan ucapan terima kasih sebelum keluar dari permainan
            return;                                                     // Menghentikan prosedur dan kembali ke pemanggil (menu utama)
        }                                                               // Akhir blok pengecekan pilihan keluar (angka 9)

        if (pilihan <= 0 || pilihan > 3) {                              // Mengecek apakah angka berada di luar rentang pilihan 1 sampai 3
            puts("\nPilihan tidak valid!");                             // Menampilkan pesan peringatan bahwa angka pilihan tidak sesuai
            Sleep(1000);                                                // Memberi jeda waktu 1 detik sebelum mengulang tampilan soal
            ulang = 'y';                                                // Mengatur variabel ulang ke 'y' agar perulangan tetap berlanjut
            continue;                                                   // Melompati sisa kode di bawah dan langsung ke ronde berikutnya
        }                                                               // Akhir blok validasi rentang angka 1-3

        komputer = rand() % 3 + 1;                                      // Menghasilkan angka acak 1, 2, atau 3 untuk pilihan komputer

        if (pilihan == 1 && komputer == 2) {                            // Kondisi jika pemain Batu (1) melawan komputer Kertas (2)
            puts("\nKomputer: Kertas!\nAnda kalah...");                  // Menampilkan pilihan komputer dan hasil bahwa pemain kalah
        } else if (pilihan == 1 && komputer == 3) {                     // Kondisi jika pemain Batu (1) melawan komputer Gunting (3)
            puts("\nKomputer: Gunting!\nAnda Menang...");                // Menampilkan pilihan komputer dan hasil bahwa pemain menang
        } else if (pilihan == 2 && komputer == 1) {                     // Kondisi jika pemain Kertas (2) melawan komputer Batu (1)
            puts("\nKomputer: Batu!\nAnda Menang...");                   // Menampilkan pilihan komputer dan hasil bahwa pemain menang
        } else if (pilihan == 2 && komputer == 3) {                     // Kondisi jika pemain Kertas (2) melawan komputer Gunting (3)
            puts("\nKomputer: Gunting!\nAnda Kalah...");                 // Menampilkan pilihan komputer dan hasil bahwa pemain kalah
        } else if (pilihan == 3 && komputer == 1) {                     // Kondisi jika pemain Gunting (3) melawan komputer Batu (1)
            puts("\nKomputer: Batu!\nAnda Kalah...");                    // Menampilkan pilihan komputer dan hasil bahwa pemain kalah
        } else if (pilihan == 3 && komputer == 2) {                     // Kondisi jika pemain Gunting (3) melawan komputer Kertas (2)
            puts("\nKomputer: Kertas!\nAnda Menang...");                 // Menampilkan pilihan komputer dan hasil bahwa pemain menang
        } else {                                                        // Kondisi else jika angka pilihan pemain sama dengan komputer
            puts("\nYahh... Seri nih...");                              // Menampilkan hasil pertandingan seri (imbang)
        }                                                               // Akhir blok percabangan penentuan pemenang permainan

        while (1) {                                                     // Perulangan while untuk memvalidasi jawaban konfirmasi main lagi
            printf("\nMau main lagi? (y/t): ");                          // Menampilkan pertanyaan apakah pemain ingin mengulang ronde
            if (scanf(" %c", &ulang) == 1) {                            // Membaca satu karakter non-spasi ke dalam variabel ulang
                while (getchar() != '\n');                              // Membersihkan sisa karakter Enter pada buffer input
                if (ulang == 'y' || ulang == 'Y' || ulang == 't' || ulang == 'T') { // Mengecek apakah karakter adalah y, Y, t, atau T
                    break;                                              // Keluar dari perulangan konfirmasi karena jawaban sudah valid
                }                                                       // Akhir pengecekan karakter y/Y/t/T
            }                                                           // Akhir pengecekan pembacaan scanf()
            puts("Pilihan tidak valid!");                               // Menampilkan pesan jika pengguna mengetik selain y atau t
        }                                                               // Akhir perulangan validasi konfirmasi ulang

        if (ulang == 't' || ulang == 'T') {                             // Mengecek apakah pemain memilih berhenti bermain ('t' atau 'T')
            puts("\nTerima Kasih Telah Bermain :D");                    // Menampilkan ucapan terima kasih sebelum kembali ke menu
            Sleep(1000);                                                // Memberi jeda waktu 1 detik agar pesan terbaca jelas
            return;                                                     // Mengakhiri prosedur batuGuntingKertas() dan kembali ke menu
        }                                                               // Akhir pengecekan pilihan berhenti bermain
    } while (ulang == 'y' || ulang == 'Y');                             // Mengulang ronde permainan selama pemain menjawab 'y' atau 'Y'
}                                                                       // Akhir prosedur batuGuntingKertas()
