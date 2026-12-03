#include <stdio.h>                                                      // Menyertakan pustaka standar input/output (printf, putchar)
#include <stdlib.h>                                                     // Menyertakan pustaka fungsi sistem (system)
#include <string.h>                                                     // Menyertakan pustaka manipulasi string (strlen, strcmp)
#include <windows.h>                                                    // Menyertakan pustaka API Windows (COORD, Sleep, SetConsoleCursorPosition)
#include <conio.h>                                                      // Menyertakan pustaka input konsol tanpa Enter (_getch)

// =====================================================================
// DEKLARASI PROTOTIPE PROSEDUR & FUNGSI (MODUL 1: LOGIN)
// =====================================================================
void go(int x, int y);                                                  // Prototipe prosedur untuk memindahkan posisi kursor konsol
void judul(char teks[], int y);                                         // Prototipe prosedur untuk mencetak teks rata tengah pada baris y
void splash();                                                          // Prototipe prosedur untuk menampilkan animasi loading dan kotak login
int daftar();                                                           // Prototipe fungsi untuk memproses input dan validasi login

// =====================================================================
// FUNGSI UTAMA (PENGUJIAN MODUL LOGIN SECARA MANDIRI)
// =====================================================================
int main() {                                                            // Fungsi utama tempat eksekusi program dimulai
    splash();                                                           // Memanggil prosedur splash() untuk layar pembuka dan bingkai kotak
    if (daftar() == 1) {                                                // Memanggil fungsi daftar() dan mengecek apakah login berhasil (nilai 1)
        printf("\n\n\t\t\tLogin sukses! (lanjut ke list menu = file 2)\n"); // Menampilkan pesan bahwa login berhasil dijalankan
        printf("\t\t\tTekan sembarang tombol untuk keluar...");         // Menampilkan instruksi kepada pengguna untuk menutup program
        _getch();                                                       // Menunggu penekanan satu tombol keyboard sebelum keluar
    }                                                                   // Akhir blok percabangan if
    return 0;                                                           // Mengembalikan nilai 0 menandakan program selesai dengan normal
}                                                                       // Akhir fungsi main()

// =====================================================================
// DEFINISI PROSEDUR & FUNGSI
// =====================================================================
void go(int x, int y) {                                                 // Definisi prosedur pengatur koordinat kursor (kolom x, baris y)
    COORD pos;                                                          // Mendeklarasikan variabel struktur COORD dari pustaka Windows
    pos.X = x;                                                          // Mengisi nilai koordinat horizontal (kolom) ke anggota struktur X
    pos.Y = y;                                                          // Mengisi nilai koordinat vertikal (baris) ke anggota struktur Y
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);     // Memindahkan posisi kursor aktif di jendela konsol ke (x, y)
}                                                                       // Akhir prosedur go()

void judul(char teks[], int y) {                                        // Definisi prosedur pencetak teks tepat di tengah layar (lebar 113)
    int lebarLayar = 113;                                               // Menyimpan konstanta lebar layar konsol standar sebanyak 113 kolom
    int panjang = strlen(teks);                                         // Menghitung jumlah karakter pada array string teks menggunakan strlen()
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
