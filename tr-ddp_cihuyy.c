#include <stdio.h>                                                      // Menyertakan pustaka standar input/output (printf, scanf, puts, putchar, fgets)
#include <stdlib.h>                                                     // Menyertakan pustaka fungsi sistem dan acak (system, rand, srand, exit)
#include <string.h>                                                     // Menyertakan pustaka manipulasi string (strlen, strcmp, strcpy, strchr)
#include <ctype.h>                                                      // Menyertakan pustaka klasifikasi dan konversi karakter (toupper)
#include <time.h>                                                       // Menyertakan pustaka waktu sistem untuk struk dan angka acak (time, ctime)
#include <windows.h>                                                    // Menyertakan pustaka API Windows (COORD, Sleep, SetConsoleCursorPosition)
#include <conio.h>                                                      // Menyertakan pustaka input konsol tanpa menekan Enter (_getch)

// =====================================================================
// KONSTANTA GLOBAL SELURUH MODUL
// =====================================================================
#define LEBAR_KOTAK    53                                               // Menetapkan lebar bagian dalam bingkai kotak menu utama (53 kolom)
#define BG             "\x1b[42m"                                       // Kode warna ANSI untuk latar belakang hijau pada modul Rumah Pola
#define RESET          "\x1b[0m" BG                                     // Kode ANSI untuk mereset warna huruf sambil menjaga latar tetap hijau
#define ABU            "\x1b[37m"                                       // Kode warna ANSI abu-abu untuk bagian cerobong pada Rumah Pola
#define KUNING         "\x1b[93m"                                       // Kode warna ANSI kuning terang untuk atap kiri pada Rumah Pola
#define CYAN           "\x1b[96m"                                       // Kode warna ANSI biru cyan terang untuk atap kanan pada Rumah Pola
#define MERAH          "\x1b[91m"                                       // Kode warna ANSI merah terang untuk dinding kiri pada Rumah Pola
#define PUTIH          "\x1b[97m"                                       // Kode warna ANSI putih terang untuk dinding kanan pada Rumah Pola
#define MARGIN         10                                               // Menetapkan jarak margin kiri gambar rumah dari tepi layar (10 spasi)
#define KECEPATAN      15                                               // Menetapkan jeda animasi per karakter gambar rumah (15 milidetik)
#define KECEPATAN_TEKS 8                                                // Menetapkan jeda animasi ketik teks header Rumah Pola (8 milidetik)
#define MAKS_JUMLAH    999                                              // Menetapkan batas maksimal jumlah porsi per pesanan pada Restaurant
#define WARNA_NORMAL   0x1F                                             // Kode warna konsol Windows biru teks putih untuk modul Bendera
#define WARNA_ATAS     0x90                                             // Kode warna konsol Windows biru muda untuk bagian atas Bendera
#define WARNA_BAWAH    0xE0                                             // Kode warna konsol Windows kuning untuk bagian bawah Bendera
#define DELAY          10                                               // Menetapkan jeda animasi per blok warna Bendera (10 milidetik)
#define MAKS_DIGIT     3                                                // Menetapkan batas maksimal digit input tinggi Bendera (hingga 999)
#define JUMLAH_AUTHOR  4                                                // Menetapkan jumlah anggota kelompok pada modul Author (4 orang)
#define GESER_KIRI     32                                               // Menetapkan jumlah spasi indentasi kiri pada tampilan modul Author

// =====================================================================
// VARIABEL ARRAY GLOBAL (MODUL RESTAURANT)
// =====================================================================
char namaMenu[10][20] = {                                               // Array 2D string untuk menyimpan 10 nama menu makanan dan minuman
    "Nasi Goreng", "Mie Goreng", "Cap Cay", "Ayam Bakar", "Ikan Bakar", // Inisialisasi 5 nama menu makanan pada indeks 0 sampai 4
    "Air Mineral", "Es Teh", "Es Jeruk", "Soda Gembira", "Es Kelapa"    // Inisialisasi 5 nama menu minuman pada indeks 5 sampai 9
};                                                                      // Akhir inisialisasi array namaMenu
int hargaMenu[10] = {15000, 10000, 12000, 20000, 25000, 5000, 4000, 6000, 15000, 10000}; // Array harga satuan setiap menu dalam Rupiah
int jumlahPesanan[10] = {0};                                            // Array penghitung jumlah porsi yang dipesan untuk tiap menu

// =====================================================================
// DEKLARASI PROTOTIPE PROSEDUR & FUNGSI SELURUH MODUL
// =====================================================================
void go(int x, int y);                                                  // Prototipe prosedur pengatur koordinat kursor konsol (kolom x, baris y)
void judul(char teks[], int y);                                         // Prototipe prosedur pencetak teks rata tengah pada layar konsol
void splash();                                                          // Prototipe prosedur layar pembuka loading bar 0-100% dan kotak login
int daftar();                                                           // Prototipe fungsi verifikasi username dan password pada form login
void garisBintang();                                                    // Prototipe prosedur pencetak garis horizontal bingkai bintang '*'
void barisKiri(char teks[]);                                            // Prototipe prosedur pencetak baris menu rata kiri di dalam kotak
void barisTengah(char teks[]);                                          // Prototipe prosedur pencetak baris judul rata tengah di dalam kotak
void animasi();                                                         // Prototipe prosedur animasi "Loading..." sebelum masuk ke sub-program
void borderanimasi(int x, int y, int lebar, int tinggi);                // Prototipe prosedur animasi bingkai garis ganda pada layar penutup
void keluar();                                                          // Prototipe prosedur layar penutup dengan hitung mundur keluar
void ketikKarakter(char c, int ms);                                     // Prototipe prosedur pencetak satu karakter dengan efek ketik dan jeda
void ketikTeksRumah(char teks[], int ms);                               // Prototipe prosedur pencetak string dengan efek mengetik (Rumah Pola)
void bersihRumah();                                                     // Prototipe prosedur pembersih layar berlatar hijau (Rumah Pola)
void spasiRumah(int n);                                                 // Prototipe prosedur pencetak spasi indentasi sebanyak n kali
void cetakPola(char warna[], int n, char c);                            // Prototipe prosedur pencetak n karakter berwarna ANSI pada Rumah Pola
void gambarRumah(int t, char c);                                        // Prototipe prosedur pembentuk pola cerobong, atap, dan badan rumah
void headerRumah();                                                     // Prototipe prosedur pencetak bingkai judul program Rumah Pola
void buangSisaInput();                                                  // Prototipe prosedur pembersih sisa karakter pada buffer input stdin
char bacaPilihanRumah();                                                // Prototipe fungsi pembaca dan validator pilihan U/X pada Rumah Pola
void rumahPola();                                                       // Prototipe prosedur utama Menu 1 (Program Rumah Pola)
void tampilkanMenuResto();                                              // Prototipe prosedur pencetak daftar menu makanan dan minuman
int hitungTotalResto();                                                 // Prototipe fungsi penghitung total biaya seluruh pesanan Restaurant
void tampilkanPesananResto();                                           // Prototipe prosedur pencetak rincian pesanan sementara sebelum bayar
void tampilkanStrukResto(int total, int bayar, int kembali);            // Prototipe prosedur pencetak struk pembayaran lengkap dengan waktu
void resetPesananResto();                                               // Prototipe prosedur pengatur ulang seluruh jumlah pesanan ke nol
void bersihkanInputResto();                                             // Prototipe prosedur pengosong sisa karakter pada buffer input Restaurant
void tungguTombolResto(char pesan[]);                                    // Prototipe prosedur penampil pesan dan penunggu penekanan tombol
int bacaAngkaResto();                                                   // Prototipe fungsi pembaca baris teks dan konversi ke bilangan bulat
void restaurant();                                                      // Prototipe prosedur utama Menu 2 (Program Kasir Restaurant)
void batuGuntingKertas();                                               // Prototipe prosedur utama Menu 3 (Permainan Batu Gunting Kertas)
void aturWarnaBendera(int warna);                                       // Prototipe prosedur pengubah atribut warna teks konsol Windows
void headerBendera();                                                   // Prototipe prosedur pembersih layar dan pencetak judul Bendera
void bacaInputBendera(char teks[], int ukuran);                         // Prototipe prosedur pembaca satu baris string input pada Bendera
int cekAngkaBendera(char teks[]);                                       // Prototipe fungsi validator dan konverter string ke angka positif
void gambarBendera(int tinggi);                                         // Prototipe prosedur penggambar animasi bendera dua warna
void bendera();                                                         // Prototipe prosedur utama Menu 4 (Program Animasi Bendera)
void barisKosongAuthor(int n);                                          // Prototipe prosedur pencetak baris baru sebanyak n kali pada Author
void geserKiriAuthor();                                                 // Prototipe prosedur pencetak spasi rata kiri pada tampilan Author
void ketikAuthor(char teks[], int jeda);                                // Prototipe prosedur pencetak teks beranimasi ketik pada modul Author
void tampilGarisAuthor();                                               // Prototipe prosedur pencetak garis pembatas judul THE AUTHOR
void tampilAuthorItem(char nama[], char nim[]);                         // Prototipe prosedur pencetak satu data nama dan NIM anggota tim
void author();                                                          // Prototipe prosedur utama Menu 5 (Program Daftar Author)
void opsi();                                                            // Prototipe prosedur pengendali tampilan dan navigasi List Menu

// =====================================================================
// PROGRAM UTAMA (ALUR EKSEKUSI: LOGIN -> LIST MENU -> SUB-PROGRAM 1-6)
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
                rumahPola();                                            // Memanggil prosedur program aktif rumahPola()
                break;                                                  // Menghentikan eksekusi switch-case setelah case 1 selesai
            case 2:                                                     // Kasus jika pengguna memilih angka 2 (Restaurant)
                system("cls");                                          // Membersihkan layar sebelum animasi transisi
                animasi();                                              // Menampilkan animasi "Loading..."
                system("cls");                                          // Membersihkan layar setelah animasi selesai
                restaurant();                                           // Memanggil prosedur program aktif restaurant()
                break;                                                  // Menghentikan eksekusi switch-case setelah case 2 selesai
            case 3:                                                     // Kasus jika pengguna memilih angka 3 (Batu Gunting Kertas)
                system("cls");                                          // Membersihkan layar sebelum animasi transisi
                animasi();                                              // Menampilkan animasi "Loading..."
                system("cls");                                          // Membersihkan layar setelah animasi selesai
                batuGuntingKertas();                                    // Memanggil prosedur program aktif batuGuntingKertas()
                break;                                                  // Menghentikan eksekusi switch-case setelah case 3 selesai
            case 4:                                                     // Kasus jika pengguna memilih angka 4 (Bendera)
                system("cls");                                          // Membersihkan layar sebelum animasi transisi
                animasi();                                              // Menampilkan animasi "Loading..."
                system("cls");                                          // Membersihkan layar setelah animasi selesai
                bendera();                                              // Memanggil prosedur program aktif bendera()
                break;                                                  // Menghentikan eksekusi switch-case setelah case 4 selesai
            case 5:                                                     // Kasus jika pengguna memilih angka 5 (Author)
                system("cls");                                          // Membersihkan layar sebelum animasi transisi
                animasi();                                              // Menampilkan animasi "Loading..."
                system("cls");                                          // Membersihkan layar setelah animasi selesai
                author();                                               // Memanggil prosedur program aktif author()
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
// BAGIAN 4: MODUL PROGRAM 1 (RUMAH POLA)
// =====================================================================
void ketikKarakter(char c, int ms) {                                     // Definisi prosedur pencetak satu karakter dengan jeda animasi
    putchar(c);                                                         // Mencetak satu karakter c ke layar konsol
    fflush(stdout);                                                     // Memaksa buffer stdout tampil langsung tanpa ditahan
    Sleep(ms);                                                          // Memberi jeda waktu selama ms milidetik
}                                                                       // Akhir prosedur ketikKarakter()

void ketikTeksRumah(char teks[], int ms) {                               // Definisi prosedur pencetak string beranimasi ketik pada Rumah Pola
    int i;                                                              // Mendeklarasikan variabel pencacah indeks string i
    for (i = 0; teks[i] != '\0'; i++) {                                 // Perulangan for membaca setiap karakter hingga null terminator
        ketikKarakter(teks[i], ms);                                     // Memanggil ketikKarakter() untuk mencetak karakter ke-i
    }                                                                   // Akhir perulangan pencetakan string
}                                                                       // Akhir prosedur ketikTeksRumah()

void bersihRumah() {                                                    // Definisi prosedur pembersih layar dan pengatur latar hijau ANSI
    printf(BG "\x1b[97m\x1b[2J\x1b[H");                                 // Mengisi latar hijau, teks putih terang, hapus layar, dan reset kursor
}                                                                       // Akhir prosedur bersihRumah()

void spasiRumah(int n) {                                                // Definisi prosedur pencetak spasi kosong sebanyak n kali
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk perulangan spasi
    for (i = 0; i < n; i++) {                                           // Perulangan for sebanyak n kali
        putchar(' ');                                                   // Mencetak satu karakter spasi ke layar
    }                                                                   // Akhir perulangan pencetakan spasi
}                                                                       // Akhir prosedur spasiRumah()

void cetakPola(char warna[], int n, char c) {                           // Definisi prosedur pencetak n karakter bahan rumah berwarna ANSI
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk perulangan karakter
    printf("%s", warna);                                                // Mengaktifkan kode warna ANSI yang dikirim melalui parameter warna
    for (i = 0; i < n; i++) {                                           // Perulangan for sebanyak n kali sesuai lebar bagian rumah
        ketikKarakter(c, KECEPATAN);                                    // Mencetak karakter bahan c dengan efek animasi ketik
    }                                                                   // Akhir perulangan pencetakan karakter pola
    printf(RESET "\x1b[97m");                                           // Mereset warna huruf sambil mempertahankan latar hijau layar
}                                                                       // Akhir prosedur cetakPola()

void gambarRumah(int t, char c) {                                       // Definisi prosedur penggambar struktur rumah berdasarkan tinggi t
    int i;                                                              // Mendeklarasikan variabel pencacah baris i

    for (i = 0; i < t; i++) {                                           // Perulangan for sebanyak t baris untuk menggambar cerobong asap
        spasiRumah(MARGIN + 3 * t + 1);                                 // Memberi spasi kiri agar cerobong berada di atas sisi kanan atap
        cetakPola(ABU, t, c);                                           // Mencetak blok cerobong berwarna abu-abu selebar t karakter
        printf("\n");                                                   // Pindah ke baris baru setelah satu baris cerobong selesai
    }                                                                   // Akhir perulangan cerobong asap

    for (i = 1; i <= t; i++) {                                          // Perulangan for sebanyak t baris untuk menggambar bagian atap
        spasiRumah(MARGIN + (t - i));                                   // Memberi spasi kiri yang mengecil tiap baris agar atap miring
        cetakPola(KUNING, 2 * i - 1, c);                                // Mencetak atap segitiga kiri berwarna kuning (lebar ganjil 2i-1)
        cetakPola(CYAN, 3 * t, c);                                      // Mencetak atap jajar genjang kanan berwarna cyan selebar 3t
        printf("\n");                                                   // Pindah ke baris baru setelah satu baris atap selesai
    }                                                                   // Akhir perulangan bagian atap

    for (i = 0; i < t; i++) {                                           // Perulangan for sebanyak t baris untuk menggambar badan rumah
        spasiRumah(MARGIN);                                             // Memberi spasi indentasi kiri sebesar MARGIN
        cetakPola(MERAH, 2 * t, c);                                     // Mencetak dinding depan kiri berwarna merah selebar 2t
        cetakPola(PUTIH, 3 * t, c);                                     // Mencetak dinding samping kanan berwarna putih selebar 3t
        printf("\n");                                                   // Pindah ke baris baru setelah satu baris badan rumah selesai
    }                                                                   // Akhir perulangan badan rumah
}                                                                       // Akhir prosedur gambarRumah()

void headerRumah() {                                                    // Definisi prosedur pencetak judul bingkai program Rumah Pola
    ketikTeksRumah("+=============================================+\n", KECEPATAN_TEKS); // Mencetak garis bingkai atas judul
    ketikTeksRumah("||                RUMAH POLA                 ||\n", KECEPATAN_TEKS); // Mencetak teks judul tengah RUMAH POLA
    ketikTeksRumah("+=============================================+\n\n", KECEPATAN_TEKS); // Mencetak garis bingkai bawah judul
}                                                                       // Akhir prosedur headerRumah()

void buangSisaInput() {                                                 // Definisi prosedur pembersih sisa karakter pada buffer keyboard
    int ch;                                                             // Mendeklarasikan variabel penampung karakter sementara
    while ((ch = getchar()) != '\n' && ch != EOF);                      // Membaca dan membuang karakter hingga bertemu newline atau EOF
}                                                                       // Akhir prosedur buangSisaInput()

char bacaPilihanRumah() {                                               // Definisi fungsi pembaca dan validator pilihan U atau X
    char input[100];                                                    // Mendeklarasikan array string untuk menampung baris input pengguna
    char p;                                                             // Mendeklarasikan variabel karakter untuk menyimpan huruf kapital

    while (1) {                                                         // Perulangan tak terbatas hingga pengguna memasukkan U atau X
        printf("Pilihan: ");                                            // Menampilkan prompt pilihan kepada pengguna
        if (fgets(input, sizeof(input), stdin) == NULL) {               // Membaca satu baris input pengguna menggunakan fgets()
            return 'X';                                                 // Mengembalikan 'X' jika terjadi EOF pada aliran input
        }                                                               // Akhir pengecekan NULL pada fgets()

        if (strchr(input, '\n') == NULL) {                              // Mengecek apakah input melebihi kapasitas array (tanpa Enter)
            buangSisaInput();                                           // Membuang sisa karakter berlebih di buffer keyboard
        }                                                               // Akhir pengecekan sisa buffer panjang

        p = toupper((unsigned char)input[0]);                           // Mengonversi karakter pertama input menjadi huruf kapital

        if ((p == 'U' || p == 'X') && input[1] == '\n') {               // Memastikan input tepat satu huruf ('U' atau 'X') diikuti Enter
            return p;                                                   // Mengembalikan karakter pilihan yang valid ('U' atau 'X')
        }                                                               // Akhir pengecekan validitas karakter pilihan

        printf("Pilihan tidak valid. Tekan U untuk mengulang atau X untuk keluar.\n"); // Menampilkan pesan kesalahan input pilihan
    }                                                                   // Akhir perulangan validasi pilihan U/X
}                                                                       // Akhir fungsi bacaPilihanRumah()

void rumahPola() {                                                      // Definisi prosedur utama Menu 1 (Program Rumah Pola)
    int tinggi;                                                         // Mendeklarasikan variabel integer untuk menyimpan tinggi rumah
    char bahan;                                                         // Mendeklarasikan variabel karakter untuk bahan penyusun rumah
    char pilih = 'U';                                                   // Mendeklarasikan variabel penentu pengulangan dengan nilai awal 'U'
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);                         // Mengambil handle output konsol Windows aktif
    DWORD mode = 0;                                                     // Mendeklarasikan variabel penampung mode konsol Windows

    GetConsoleMode(h, &mode);                                           // Membaca konfigurasi mode konsol Windows saat ini
    SetConsoleMode(h, mode | 0x0004);                                   // Mengaktifkan dukungan warna ANSI (ENABLE_VIRTUAL_TERMINAL_PROCESSING)

    do {                                                                // Perulangan do-while agar program Rumah Pola berjalan minimal sekali
        bersihRumah();                                                  // Membersihkan layar dan menerapkan latar warna hijau
        headerRumah();                                                  // Menampilkan judul program Rumah Pola

        printf("    Tentukan Tinggi     : ");                           // Menampilkan prompt input tinggi rumah
        if (scanf("%d", &tinggi) != 1 || tinggi < 1) {                  // Membaca dan memvalidasi bahwa tinggi adalah bilangan bulat >= 1
            if (feof(stdin)) {                                          // Mengecek apakah aliran input berakhir (EOF)
                break;                                                  // Keluar dari perulangan jika terjadi EOF
            }                                                           // Akhir pengecekan EOF
            buangSisaInput();                                           // Membersihkan sisa input yang tidak valid dari buffer
            printf("Input tinggi tidak valid!\n");                      // Menampilkan pesan kesalahan jika tinggi tidak valid
            system("pause");                                            // Menjeda layar menunggu pengguna menekan sembarang tombol
            pilih = 'U';                                                // Mengatur variabel pilih ke 'U' agar mengulang input
            continue;                                                   // Melompati sisa kode dan mengulang dari awal do-while
        }                                                               // Akhir blok validasi input tinggi

        printf("    Masukan Bahan Rumah : ");                           // Menampilkan prompt input karakter bahan rumah
        if (scanf(" %c", &bahan) != 1) {                                // Membaca satu karakter non-spasi sebagai bahan penyusun rumah
            break;                                                      // Keluar dari perulangan jika pembacaan gagal
        }                                                               // Akhir pengecekan pembacaan karakter bahan
        buangSisaInput();                                               // Membuang sisa karakter Enter setelah pembacaan scanf()

        printf("\n");                                                   // Mencetak satu baris kosong pemisah sebelum gambar rumah
        gambarRumah(tinggi, bahan);                                     // Memanggil gambarRumah() untuk menggambar rumah beranimasi

        printf("\nU: Ulang\nX: Exit\n");                                // Menampilkan opsi menu ulang (U) atau keluar (X)
        pilih = bacaPilihanRumah();                                     // Membaca pilihan U/X yang valid dari pengguna
    } while (pilih == 'U');                                             // Mengulang program Rumah Pola selama pengguna memilih 'U'

    printf("\x1b[0m\x1b[2J\x1b[H");                                     // Mereset warna ANSI dan membersihkan layar sebelum kembali ke menu
}                                                                       // Akhir prosedur rumahPola()

// =====================================================================
// BAGIAN 5: MODUL PROGRAM 2 (RESTAURANT)
// =====================================================================
void tampilkanMenuResto() {                                             // Definisi prosedur pencetak daftar menu makanan dan minuman
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk perulangan 5 baris
    char no1[5];                                                        // Mendeklarasikan array string penampung nomor urut makanan (1-5)
    char no2[5];                                                        // Mendeklarasikan array string penampung nomor urut minuman (6-10)

    printf("\n                Selamat datang di Restaurant kami\n");    // Menampilkan salam pembuka di bagian atas layar
    printf("               Silahkan pilih menu yang anda inginkan:\n"); // Menampilkan instruksi pemilihan menu kepada pelanggan
    printf("===================================================================\n\n"); // Mencetak garis pembatas judul daftar menu
    printf("MENU MAKANAN     :     MENU MINUMAN\n\n");                 // Menampilkan label kolom kiri (Makanan) dan kanan (Minuman)
    printf("|NO.|  MAKANAN      |    HARGA    |NO.|  MINUMAN      |   HARGA     |\n"); // Mencetak header tabel daftar menu
    printf(" ===================================================================\n"); // Mencetak garis horizontal header tabel
    for (i = 0; i < 5; i++) {                                           // Perulangan for 5 kali untuk menampilkan makanan dan minuman sejajar
        sprintf(no1, "%d.", i + 1);                                     // Memformat string nomor urut makanan ke dalam array no1
        sprintf(no2, "%d.", i + 6);                                     // Memformat string nomor urut minuman ke dalam array no2
        printf("|%-3s|  %-12s |  Rp %2d.000  | |%-3s|  %-12s |  Rp %2d.000  |\n", // Mencetak baris pasangan menu makanan dan minuman
               no1, namaMenu[i], hargaMenu[i] / 1000,                   // Argumen nomor, nama, dan harga makanan dalam ribuan
               no2, namaMenu[i + 5], hargaMenu[i + 5] / 1000);          // Argumen nomor, nama, dan harga minuman dalam ribuan
    }                                                                   // Akhir perulangan pencetakan daftar menu
    printf("\n55. Struck Pembayaran\n");                                // Menampilkan kode perintah 55 untuk mencetak struk pembayaran
    printf("44. Reset Pilihan\n");                                      // Menampilkan kode perintah 44 untuk mengosongkan keranjang pesanan
    printf("99.Keluar\n\n");                                            // Menampilkan kode perintah 99 untuk keluar ke menu utama
}                                                                       // Akhir prosedur tampilkanMenuResto()

int hitungTotalResto() {                                                // Definisi fungsi penghitung total harga seluruh pesanan aktif
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk indeks array menu
    int total = 0;                                                      // Mendeklarasikan akumulator total dengan nilai awal 0
    for (i = 0; i < 10; i++) {                                          // Perulangan for memeriksa seluruh 10 item menu
        total += hargaMenu[i] * jumlahPesanan[i];                       // Menambahkan hasil kali harga satuan dan jumlah pesanan ke total
    }                                                                   // Akhir perulangan perhitungan total harga
    return total;                                                       // Mengembalikan nilai total harga seluruh pesanan
}                                                                       // Akhir fungsi hitungTotalResto()

void tampilkanPesananResto() {                                          // Definisi prosedur pencetak daftar pesanan sementara sebelum bayar
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk memeriksa item pesanan
    printf("PESANAN  MAKANAN & MINUMAN\n");                             // Menampilkan judul rincian pesanan pelanggan
    printf("Nama pesanan   | Harga | Jumlah  | Total\n");               // Menampilkan header kolom rincian pesanan
    printf("=============================================\n");          // Mencetak garis pemisah header rincian pesanan
    for (i = 0; i < 10; i++) {                                          // Perulangan for memeriksa seluruh 10 item menu
        if (jumlahPesanan[i] > 0) {                                     // Mengecek apakah menu ke-i memiliki jumlah pesanan lebih dari 0
            printf("%-14s | Rp. %d.000 | %-6d | Rp.%d\n",               // Mencetak nama item, harga satuan, kuantitas, dan subtotal
                   namaMenu[i], hargaMenu[i] / 1000, jumlahPesanan[i], hargaMenu[i] * jumlahPesanan[i]); // Argumen data item pesanan
        }                                                               // Akhir pengecekan item yang dipesan
    }                                                                   // Akhir perulangan pencetakan rincian pesanan
    printf("\n\n==========================\n");                         // Mencetak garis pembatas bagian total harga
    printf("Total harga Adalah = Rp%d,-\n", hitungTotalResto());        // Menampilkan total harga keseluruhan yang harus dibayar
    printf("==========================\n\n");                           // Mencetak garis penutup total harga
}                                                                       // Akhir prosedur tampilkanPesananResto()

void tampilkanStrukResto(int total, int bayar, int kembali) {           // Definisi prosedur pencetak struk transaksi lengkap dengan waktu
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk daftar item di struk
    char baris[100];                                                    // Mendeklarasikan array string untuk memformat baris teks struk
    char waktu[40];                                                     // Mendeklarasikan array string untuk menyimpan waktu transaksi
    time_t sekarang;                                                    // Mendeklarasikan variabel tipe time_t untuk waktu sistem

    time(&sekarang);                                                    // Mengambil waktu sistem saat ini ke variabel sekarang
    strcpy(waktu, ctime(&sekarang));                                    // Mengonversi waktu sistem menjadi string dan menyalinnya ke waktu
    waktu[strlen(waktu) - 1] = '\0';                                    // Menghapus karakter newline di akhir string waktu

    printf("|----------------------------------------------------------|\n"); // Mencetak garis tepi atas bingkai struk pembayaran
    printf("|%-58s|\n", "                     Restaurant Kami");        // Mencetak nama restoran di bagian atas struk
    printf("|%-58s|\n", "                        TR ASDOS H");           // Mencetak sub-judul identitas tugas rancang di struk
    printf("|%-58s|\n", "");                                            // Mencetak baris kosong pemisah di dalam bingkai struk
    printf("|Nama Pesanan   | Harga Satuan | Jumlah |      Total       |\n"); // Mencetak header kolom tabel item pada struk
    printf("|===============|==============|========|==================|\n"); // Mencetak garis pemisah header tabel struk
    for (i = 0; i < 10; i++) {                                          // Perulangan for mencetak setiap item menu yang dipesan
        if (jumlahPesanan[i] > 0) {                                     // Mengecek apakah item menu ke-i dipesan (jumlah > 0)
            printf("|%-15s| Rp. %2d.000   | %-6d | Rp.%-14d|\n",        // Mencetak baris detail item pesanan di dalam bingkai struk
                   namaMenu[i], hargaMenu[i] / 1000, jumlahPesanan[i], hargaMenu[i] * jumlahPesanan[i]); // Argumen nama, harga, qty, subtotal
        }                                                               // Akhir pengecekan item menu pada struk
    }                                                                   // Akhir perulangan pencetakan item pada struk
    printf("|%-58s|\n", "");                                            // Mencetak baris kosong sebelum ringkasan pembayaran
    sprintf(baris, " Total Keseluruhan = Rp.%d", total);                // Memformat teks total keseluruhan belanja ke array baris
    printf("|%-58s|\n", baris);                                         // Mencetak baris total keseluruhan di dalam bingkai struk
    sprintf(baris, " Bayar             = Rp.%d", bayar);                // Memformat teks nominal uang pembayaran ke array baris
    printf("|%-58s|\n", baris);                                         // Mencetak baris nominal pembayaran di dalam bingkai struk
    sprintf(baris, " Kembalian         = Rp.%d", kembali);              // Memformat teks uang kembalian ke array baris
    printf("|%-58s|\n", baris);                                         // Mencetak baris uang kembalian di dalam bingkai struk
    printf("|%-58s|\n", "");                                            // Mencetak baris kosong pemisah sebelum footer struk
    printf("|%-58s|\n", "                        Thank You");            // Mencetak ucapan terima kasih pada bagian bawah struk
    sprintf(baris, " Waktu/Hari : %s", waktu);                          // Memformat informasi tanggal dan jam transaksi ke array baris
    printf("|%-58s|\n", baris);                                         // Mencetak baris waktu transaksi di dalam bingkai struk
    printf("|%-58s|\n", " perhatian : Barang Yang dibeli tidak bisa dikembalikan"); // Mencetak catatan kebijakan pembelian di struk
    printf("|%-58s|\n", "");                                            // Mencetak baris kosong penutup di dalam struk
    printf("|----------------------------------------------------------|\n"); // Mencetak garis tepi bawah bingkai struk pembayaran
}                                                                       // Akhir prosedur tampilkanStrukResto()

void resetPesananResto() {                                              // Definisi prosedur pengosong seluruh data pesanan pelanggan
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk indeks menu
    for (i = 0; i < 10; i++) {                                          // Perulangan for mengatur seluruh elemen jumlahPesanan ke 0
        jumlahPesanan[i] = 0;                                           // Mengosongkan jumlah pesanan untuk menu ke-i
    }                                                                   // Akhir perulangan reset jumlah pesanan
}                                                                       // Akhir prosedur resetPesananResto()

void bersihkanInputResto() {                                            // Definisi prosedur pembersih sisa karakter pada buffer stdin
    int c;                                                              // Mendeklarasikan variabel penampung karakter sementara
    while ((c = getchar()) != '\n' && c != EOF);                        // Membuang karakter tersisa sampai bertemu Enter atau EOF
}                                                                       // Akhir prosedur bersihkanInputResto()

void tungguTombolResto(char pesan[]) {                                  // Definisi prosedur penampil pesan jeda sebelum lanjut
    printf("%s", pesan);                                                // Mencetak pesan instruksi yang dikirim melalui parameter pesan
    system("pause>nul");                                                // Menahan eksekusi program hingga pengguna menekan sembarang tombol
}                                                                       // Akhir prosedur tungguTombolResto()

int bacaAngkaResto() {                                                  // Definisi fungsi pembaca baris input dan pengubah ke integer valid
    char teks[20];                                                      // Mendeklarasikan array string penampung input teks pengguna
    int i;                                                              // Mendeklarasikan variabel pencacah indeks karakter i
    int panjang;                                                        // Mendeklarasikan variabel penyimpan panjang string input
    int angka = 0;                                                      // Mendeklarasikan variabel hasil konversi angka dengan nilai awal 0

    if (fgets(teks, sizeof(teks), stdin) == NULL) {                     // Membaca satu baris ketikan pengguna dari stdin ke array teks
        return -1;                                                      // Mengembalikan -1 jika gagal membaca aliran input
    }                                                                   // Akhir pengecekan NULL pada fgets()
    panjang = strlen(teks);                                             // Menghitung panjang karakter teks yang dibaca

    if (panjang > 0 && teks[panjang - 1] == '\n') {                     // Mengecek apakah karakter terakhir adalah tombol Enter ('\n')
        teks[panjang - 1] = '\0';                                       // Menghapus karakter Enter dan menggantinya dengan null terminator
        panjang--;                                                      // Mengurangi nilai panjang string sebanyak 1
    } else {                                                            // Blok else jika input lebih panjang dari kapasitas array teks
        bersihkanInputResto();                                          // Membuang sisa karakter berlebih di buffer keyboard
        return -1;                                                      // Mengembalikan -1 menandakan input terlalu panjang / tidak valid
    }                                                                   // Akhir pengecekan karakter akhir string

    if (panjang == 0 || panjang > 9) {                                  // Mengecek jika input kosong atau melebihi 9 digit angka
        return -1;                                                      // Mengembalikan -1 menandakan input tidak valid
    }                                                                   // Akhir pengecekan batas panjang digit

    for (i = 0; i < panjang; i++) {                                     // Perulangan for memeriksa setiap karakter dalam string teks
        if (teks[i] < '0' || teks[i] > '9') {                           // Mengecek apakah terdapat karakter selain digit '0' sampai '9'
            return -1;                                                  // Mengembalikan -1 jika ditemukan huruf atau simbol
        }                                                               // Akhir pengecekan karakter digit
        angka = angka * 10 + (teks[i] - '0');                           // Mengonversi karakter digit ke nilai numerik dan mengakumulasi
    }                                                                   // Akhir perulangan konversi string ke angka
    return angka;                                                       // Mengembalikan bilangan bulat positif hasil konversi
}                                                                       // Akhir fungsi bacaAngkaResto()

void restaurant() {                                                     // Definisi prosedur utama Menu 2 (Program Kasir Restaurant)
    int pilih;                                                          // Mendeklarasikan variabel nomor pilihan menu pelanggan
    int qty;                                                            // Mendeklarasikan variabel jumlah porsi yang dipesan
    int total;                                                          // Mendeklarasikan variabel total harga belanja pelanggan
    int bayar;                                                          // Mendeklarasikan variabel nominal uang pembayaran pelanggan
    int kembali;                                                        // Mendeklarasikan variabel nominal uang kembalian pelanggan

    resetPesananResto();                                                // Memastikan keranjang pesanan bersih saat masuk ke Restaurant
    system("color 4F");                                                 // Mengatur warna konsol: latar merah (4) dan teks putih terang (F)
    tampilkanMenuResto();                                               // Menampilkan daftar menu makanan dan minuman ke layar

    do {                                                                // Perulangan do-while agar transaksi berjalan sampai memilih 99
        printf("Masukkan No Menu Yang Diinginkan   :");                 // Menampilkan prompt input nomor menu kepada pelanggan
        pilih = bacaAngkaResto();                                       // Membaca dan memvalidasi angka pilihan menu

        if (pilih >= 1 && pilih <= 10) {                                // Percabangan if jika pengguna memilih nomor menu 1 sampai 10
            printf("\n%d. %s\n", pilih, namaMenu[pilih - 1]);           // Menampilkan nomor dan nama menu yang dipilih pelanggan
            do {                                                        // Perulangan do-while meminta jumlah porsi hingga valid
                printf("jumlah pesanan  : ");                           // Menampilkan prompt input jumlah porsi pesanan
                qty = bacaAngkaResto();                                 // Membaca dan memvalidasi angka jumlah porsi
                if (qty <= 0 || qty > MAKS_JUMLAH) {                    // Mengecek apakah jumlah porsi <= 0 atau melebihi batas maksimal
                    printf("\ninput invalid!\n\n");                     // Menampilkan pesan kesalahan input tidak valid
                    tungguTombolResto("");                              // Menunggu pengguna menekan tombol sebelum mengulang layar
                    system("cls");                                      // Membersihkan layar konsol
                    tampilkanMenuResto();                               // Menampilkan kembali daftar menu utama Restaurant
                    printf("%d. %s\n", pilih, namaMenu[pilih - 1]);     // Menampilkan kembali item menu yang sedang dipilih
                }                                                       // Akhir pengecekan validitas jumlah porsi
            } while (qty <= 0 || qty > MAKS_JUMLAH);                    // Mengulang input jumlah selama nilai tidak valid
            jumlahPesanan[pilih - 1] += qty;                            // Menambahkan jumlah porsi ke array jumlahPesanan pada indeks menu
            printf("=============================================\n\n"); // Mencetak garis pemisah setelah item berhasil ditambahkan
        } else if (pilih == 55) {                                       // Percabangan else-if jika pengguna memilih 55 (Struk Pembayaran)
            total = hitungTotalResto();                                 // Menghitung total tagihan seluruh pesanan pelanggan
            if (total == 0) {                                           // Mengecek apakah belum ada satu pun menu yang dipesan
                printf("\nBelum ada pesanan, silahkan pilih menu dulu!\n\n"); // Menampilkan peringatan bahwa keranjang masih kosong
            } else {                                                    // Blok else jika sudah ada pesanan yang tercatat
                system("cls");                                          // Membersihkan layar sebelum menampilkan rincian tagihan
                tampilkanPesananResto();                                // Menampilkan rincian pesanan dan total harga yang harus dibayar
                do {                                                    // Perulangan do-while meminta uang pembayaran hingga mencukupi
                    printf("Masukkan Uang bayar= ");                    // Menampilkan prompt input nominal uang pembayaran
                    bayar = bacaAngkaResto();                           // Membaca dan memvalidasi angka uang pembayaran
                    if (bayar < 0) {                                    // Mengecek jika input pembayaran bukan angka valid (-1)
                        printf("\ninput invalid!\n\n");                 // Menampilkan pesan kesalahan input tidak valid
                        tungguTombolResto("");                          // Menunggu penekanan tombol sebelum mengulang
                        system("cls");                                  // Membersihkan layar konsol
                        tampilkanPesananResto();                        // Menampilkan kembali rincian tagihan pesanan
                    } else if (bayar < total) {                         // Mengecek jika nominal uang bayar kurang dari total tagihan
                        printf("\nMaaf, Uang anda tidak cukup! Silahkan input uang ulang\n\n"); // Menampilkan pesan uang tidak cukup
                        tungguTombolResto("");                          // Menunggu penekanan tombol sebelum mengulang
                        system("cls");                                  // Membersihkan layar konsol
                        tampilkanPesananResto();                        // Menampilkan kembali rincian tagihan pesanan
                    }                                                   // Akhir pengecekan kecukupan nominal pembayaran
                } while (bayar < total);                                // Mengulang input pembayaran selama uang bayar kurang dari total
                kembali = bayar - total;                                // Menghitung selisih uang kembalian pelanggan
                printf("\nKembalian = Rp.%d\n", kembali);               // Menampilkan nominal uang kembalian ke layar
                tungguTombolResto("Tekan Apa Saja Untuk Melihat Struk Pembayaran\n"); // Menunggu tombol sebelum mencetak struk
                system("cls");                                          // Membersihkan layar sebelum menampilkan struk pembayaran
                tampilkanStrukResto(total, bayar, kembali);             // Menampilkan struk pembayaran lengkap beserta waktu transaksi
                tungguTombolResto("Tekan tombol apa saja untuk kembali ke menu utama..."); // Menunggu tombol setelah struk dibaca
                resetPesananResto();                                    // Mengosongkan keranjang pesanan setelah transaksi selesai
                system("cls");                                          // Membersihkan layar konsol
                tampilkanMenuResto();                                   // Menampilkan kembali daftar menu awal Restaurant
            }                                                           // Akhir blok proses pembayaran
        } else if (pilih == 44) {                                       // Percabangan else-if jika pengguna memilih 44 (Reset Pilihan)
            resetPesananResto();                                        // Mengosongkan seluruh pesanan yang sudah dimasukkan
            printf("\nPilihan sudah direset.\n\n");                     // Menampilkan konfirmasi bahwa keranjang pesanan telah direset
        } else if (pilih != 99) {                                       // Percabangan else-if jika input bukan 1-10, 55, 44, maupun 99
            printf("\ninput invalid!\n\n");                             // Menampilkan pesan kesalahan bahwa nomor menu tidak tersedia
            tungguTombolResto("");                                      // Menunggu pengguna menekan tombol sebelum mengulang
            system("cls");                                              // Membersihkan layar konsol
            tampilkanMenuResto();                                       // Menampilkan kembali daftar menu utama Restaurant
        }                                                               // Akhir struktur percabangan seleksi nomor menu Restaurant
    } while (pilih != 99);                                              // Mengulang transaksi Restaurant selama pengguna belum memilih 99

    printf("\nTerima kasih, sampai jumpa lagi!\n");                     // Menampilkan pesan penutup sebelum kembali ke menu utama
    Sleep(1000);                                                        // Memberi jeda 1 detik agar pesan penutup terbaca jelas
}                                                                       // Akhir prosedur restaurant()

// =====================================================================
// BAGIAN 6: MODUL PROGRAM 3 (BATU GUNTING KERTAS)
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
            Sleep(1000);                                                // Memberi jeda waktu 1 detik agar pesan terbaca jelas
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

// =====================================================================
// BAGIAN 7: MODUL PROGRAM 4 (BENDERA)
// =====================================================================
void aturWarnaBendera(int warna) {                                      // Definisi prosedur pengatur warna teks dan latar konsol Windows
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), warna);    // Mengubah atribut warna konsol aktif sesuai kode warna
}                                                                       // Akhir prosedur aturWarnaBendera()

void headerBendera() {                                                  // Definisi prosedur pembersih layar dan pencetak judul Bendera
    char perintah[20];                                                  // Mendeklarasikan array string untuk perintah warna sistem

    sprintf(perintah, "color %02X", WARNA_NORMAL);                      // Memformat string perintah warna konsol (misal: "color 1F")
    system(perintah);                                                   // Menjalankan perintah warna pada jendela konsol Windows
    aturWarnaBendera(WARNA_NORMAL);                                     // Mengatur atribut warna penulisan berikutnya ke WARNA_NORMAL
    system("cls");                                                      // Membersihkan seluruh tampilan layar konsol

    puts("================================");                           // Mencetak garis bingkai atas judul Bendera
    puts("=           Bendera            =");                           // Mencetak teks judul tengah Bendera
    puts("================================");                           // Mencetak garis bingkai bawah judul Bendera
}                                                                       // Akhir prosedur headerBendera()

void bacaInputBendera(char teks[], int ukuran) {                        // Definisi prosedur pembaca satu baris teks input pada Bendera
    int panjang;                                                        // Mendeklarasikan variabel penyimpan panjang string yang dibaca
    int c;                                                              // Mendeklarasikan variabel penampung sisa karakter buffer

    fgets(teks, ukuran, stdin);                                         // Membaca satu baris ketikan dari keyboard ke array teks
    panjang = strlen(teks);                                             // Menghitung jumlah karakter yang tersimpan pada array teks

    if (panjang > 0 && teks[panjang - 1] == '\n') {                     // Mengecek apakah karakter terakhir adalah tombol Enter ('\n')
        teks[panjang - 1] = '\0';                                       // Menghapus karakter Enter dan menggantinya dengan null terminator
    } else {                                                            // Blok else jika ketikan melebihi kapasitas ukuran array
        while ((c = getchar()) != '\n' && c != EOF);                    // Membuang sisa karakter berlebih di buffer stdin
    }                                                                   // Akhir pengecekan akhir baris input
}                                                                       // Akhir prosedur bacaInputBendera()

int cekAngkaBendera(char teks[]) {                                      // Definisi fungsi validator dan konverter string ke angka positif
    int i;                                                              // Mendeklarasikan variabel pencacah indeks karakter i
    int panjang;                                                        // Mendeklarasikan variabel penyimpan panjang string teks
    int angka = 0;                                                      // Mendeklarasikan variabel akumulator angka dengan nilai awal 0

    panjang = strlen(teks);                                             // Menghitung panjang karakter string teks
    if (panjang == 0 || panjang > MAKS_DIGIT) {                         // Mengecek apakah string kosong atau melebihi batas MAKS_DIGIT
        return 0;                                                       // Mengembalikan 0 menandakan input tidak valid
    }                                                                   // Akhir pengecekan panjang string input

    for (i = 0; i < panjang; i++) {                                     // Perulangan for memeriksa setiap karakter dalam string teks
        if (teks[i] < '0' || teks[i] > '9') {                           // Mengecek apakah terdapat karakter di luar digit '0'-'9'
            return 0;                                                   // Mengembalikan 0 jika ditemukan huruf, spasi, atau simbol
        }                                                               // Akhir pengecekan karakter digit
        angka = angka * 10 + (teks[i] - '0');                           // Mengonversi karakter digit ke bilangan bulat dan menjumlahkan
    }                                                                   // Akhir perulangan konversi digit

    return angka;                                                       // Mengembalikan nilai angka > 0 jika valid, atau 0 jika "0"
}                                                                       // Akhir fungsi cekAngkaBendera()

void gambarBendera(int tinggi) {                                        // Definisi prosedur penggambar animasi bendera dua bagian warna
    int warna[2] = {WARNA_ATAS, WARNA_BAWAH};                           // Mendeklarasikan array berisi warna bagian atas dan bawah bendera
    int lebar = tinggi * 5;                                             // Menghitung lebar bendera proporsional sebesar 5 kali tinggi
    int bagian;                                                         // Mendeklarasikan variabel pencacah bagian (0 = atas, 1 = bawah)
    int baris;                                                          // Mendeklarasikan variabel pencacah baris per bagian
    int kolom;                                                          // Mendeklarasikan variabel pencacah kolom per baris

    for (bagian = 0; bagian < 2; bagian++) {                            // Perulangan for untuk menggambar bagian atas lalu bagian bawah
        for (baris = 0; baris < tinggi; baris++) {                      // Perulangan for sebanyak tinggi baris untuk setiap bagian
            for (kolom = 0; kolom < lebar; kolom++) {                   // Perulangan for sebanyak lebar kolom dari kiri ke kanan
                aturWarnaBendera(warna[bagian]);                        // Mengaktifkan warna blok bagian bendera yang sedang digambar
                printf(" ");                                            // Mencetak satu blok spasi berwarna membentuk kain bendera
                aturWarnaBendera(WARNA_NORMAL);                         // Mengembalikan warna teks ke WARNA_NORMAL
                fflush(stdout);                                         // Memaksa blok warna langsung tampil ke layar tanpa jeda buffer
                Sleep(DELAY);                                           // Memberi jeda DELAY milidetik untuk menciptakan efek animasi
            }                                                           // Akhir perulangan kolom mendatar
            printf("\n");                                               // Pindah ke baris baru setelah satu baris bendera selesai
        }                                                               // Akhir perulangan baris vertikal
    }                                                                   // Akhir perulangan bagian warna bendera
}                                                                       // Akhir prosedur gambarBendera()

void bendera() {                                                        // Definisi prosedur utama Menu 4 (Program Animasi Bendera)
    char input[50];                                                     // Mendeklarasikan array string penampung input tinggi bendera
    int tinggi;                                                         // Mendeklarasikan variabel penyimpan nilai tinggi bendera valid
    int tombol;                                                         // Mendeklarasikan variabel penampung kode tombol keyboard
    char pilihan;                                                       // Mendeklarasikan variabel penentu menu ulang (U) atau keluar (X)

    do {                                                                // Perulangan do-while agar program Bendera berjalan minimal sekali
        do {                                                            // Perulangan do-while meminta input tinggi sampai valid (> 0)
            headerBendera();                                            // Membersihkan layar dan mencetak judul program Bendera
            printf("Masukkan tinggi bendera: ");                        // Menampilkan prompt input tinggi bendera
            bacaInputBendera(input, sizeof(input));                     // Membaca satu baris ketikan pengguna ke array input
            tinggi = cekAngkaBendera(input);                            // Memvalidasi dan mengonversi string input menjadi bilangan bulat

            if (tinggi <= 0) {                                          // Mengecek jika input tidak valid atau bernilai <= 0
                printf("Input tidak valid. Masukkan angka positif untuk tinggi bendera."); // Menampilkan pesan kesalahan input tinggi
                while (_getch() != '\r');                               // Menunggu pengguna menekan tombol Enter sebelum mengulang
            }                                                           // Akhir pengecekan validitas tinggi bendera
        } while (tinggi <= 0);                                          // Mengulang input tinggi selama nilai tinggi <= 0

        gambarBendera(tinggi);                                          // Memanggil gambarBendera() untuk menggambar bendera beranimasi

        puts("U: Ulang");                                               // Menampilkan keterangan tombol U untuk mengulang gambar bendera
        puts("X: Exit");                                                // Menampilkan keterangan tombol X untuk kembali ke menu utama
        printf("Pilihan: ");                                            // Menampilkan prompt pilihan menu Bendera

        pilihan = ' ';                                                  // Menginisialisasi variabel pilihan dengan spasi sebelum dibaca
        while (pilihan == ' ') {                                        // Perulangan while menunggu penekanan tombol U atau X yang valid
            tombol = _getch();                                          // Membaca satu tombol keyboard tanpa perlu menekan Enter

            switch (tombol) {                                           // Percabangan switch-case untuk mengevaluasi tombol yang ditekan
                case 'U':                                               // Kasus jika pengguna menekan huruf 'U' kapital
                case 'u':                                               // Fall-through jika pengguna menekan huruf 'u' kecil
                    pilihan = 'U';                                      // Mengatur pilihan ke 'U' untuk mengulang program Bendera
                    break;                                              // Menghentikan eksekusi switch-case
                case 'X':                                               // Kasus jika pengguna menekan huruf 'X' kapital
                case 'x':                                               // Fall-through jika pengguna menekan huruf 'x' kecil
                    pilihan = 'X';                                      // Mengatur pilihan ke 'X' untuk keluar ke menu utama
                    break;                                              // Menghentikan eksekusi switch-case
                case 0:                                                 // Kasus jika tombol spesial pertama (kode 0) ditekan
                case 224:                                               // Kasus jika tombol panah/fungsi (kode 224) ditekan
                    _getch();                                           // Membuang kode kedua tombol spesial dari buffer keyboard
                    break;                                              // Menghentikan eksekusi switch-case
                default:                                                // Blok default untuk mengabaikan tombol selain U dan X
                    break;                                              // Menghentikan eksekusi blok default
            }                                                           // Akhir struktur percabangan switch-case
        }                                                               // Akhir perulangan pembacaan tombol U/X
    } while (pilihan == 'U');                                           // Mengulang program Bendera selama pilihan bernilai 'U'

    system("color 07");                                                 // Mengembalikan warna konsol standar sebelum keluar modul
    system("cls");                                                      // Membersihkan layar konsol sebelum kembali ke menu utama
}                                                                       // Akhir prosedur bendera()

// =====================================================================
// BAGIAN 8: MODUL PROGRAM 5 (AUTHOR)
// =====================================================================
void barisKosongAuthor(int n) {                                         // Definisi prosedur pencetak baris baru sebanyak n kali
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk perulangan baris
    for (i = 0; i < n; i++) {                                           // Perulangan for sebanyak n kali
        printf("\n");                                                   // Mencetak satu karakter baris baru ke layar konsol
    }                                                                   // Akhir perulangan pencetakan baris kosong
}                                                                       // Akhir prosedur barisKosongAuthor()

void geserKiriAuthor() {                                                // Definisi prosedur pencetak spasi indentasi kiri pada Author
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk perulangan spasi
    for (i = 0; i < GESER_KIRI; i++) {                                  // Perulangan for sebanyak GESER_KIRI (32 kolom)
        printf(" ");                                                    // Mencetak satu spasi kosong untuk menggeser teks ke tengah
    }                                                                   // Akhir perulangan spasi indentasi kiri
}                                                                       // Akhir prosedur geserKiriAuthor()

void ketikAuthor(char teks[], int jeda) {                               // Definisi prosedur pencetak string dengan efek animasi mengetik
    int i;                                                              // Mendeklarasikan variabel pencacah indeks string i
    for (i = 0; teks[i] != '\0'; i++) {                                 // Perulangan for membaca setiap karakter hingga null terminator
        printf("%c", teks[i]);                                          // Mencetak satu karakter teks ke layar konsol
        fflush(stdout);                                                 // Memaksa tampilan langsung muncul di layar tanpa tertahan buffer
        Sleep(jeda);                                                    // Memberi jeda waktu selama jeda milidetik per karakter
    }                                                                   // Akhir perulangan animasi ketik teks
}                                                                       // Akhir prosedur ketikAuthor()

void tampilGarisAuthor() {                                              // Definisi prosedur pencetak garis pembatas judul THE AUTHOR
    geserKiriAuthor();                                                  // Menggeser posisi kursor ke kolom indentasi kiri
    ketikAuthor("================= THE AUTHOR ===================", 20); // Mencetak teks judul pembatas dengan animasi ketik 20 ms
    printf("\n");                                                       // Pindah ke baris baru setelah judul pembatas selesai dicetak
}                                                                       // Akhir prosedur tampilGarisAuthor()

void tampilAuthorItem(char nama[], char nim[]) {                        // Definisi prosedur pencetak satu pasangan data NAMA dan NIM
    geserKiriAuthor();                                                  // Menggeser posisi kursor ke kolom indentasi kiri
    ketikAuthor("NAMA    : ", 30);                                      // Mencetak label "NAMA    : " dengan animasi ketik 30 ms
    ketikAuthor(nama, 30);                                              // Mencetak isi string nama anggota dengan animasi ketik 30 ms
    printf("\n");                                                       // Pindah ke baris baru setelah pencetakan nama selesai

    geserKiriAuthor();                                                  // Menggeser posisi kursor ke kolom indentasi kiri untuk baris NIM
    ketikAuthor("NIM     : ", 30);                                      // Mencetak label "NIM     : " dengan animasi ketik 30 ms
    ketikAuthor(nim, 30);                                               // Mencetak isi string NIM anggota dengan animasi ketik 30 ms
    printf("\n");                                                       // Pindah ke baris baru setelah pencetakan NIM selesai

    Sleep(300);                                                         // Memberi jeda 300 milidetik sebelum menampilkan anggota berikutnya
}                                                                       // Akhir prosedur tampilAuthorItem()

void author() {                                                         // Definisi prosedur utama Menu 5 (Program Daftar Author)
    int i;                                                              // Mendeklarasikan variabel pencacah i untuk perulangan anggota
    char nama[JUMLAH_AUTHOR][40] = {                                    // Mendeklarasikan array 2D string berisi 4 nama anggota kelompok
        "Jesen Marselino Pakpahan",                                     // Data nama anggota pertama (indeks 0)
        "Yoseph Immanuel Nainggolan",                                   // Data nama anggota kedua (indeks 1)
        "Matthew Sequaia Marvino Metekohy",                             // Data nama anggota ketiga (indeks 2)
        "Septuaginta Clea Gavrila Barthimeus"                           // Data nama anggota keempat (indeks 3)
    };                                                                  // Akhir inisialisasi array nama anggota
    char nim[JUMLAH_AUTHOR][10] = {                                     // Mendeklarasikan array 2D string berisi 4 NIM anggota kelompok
        "672026072",                                                    // Data NIM anggota pertama (indeks 0)
        "672026073",                                                    // Data NIM anggota kedua (indeks 1)
        "672026074",                                                    // Data NIM anggota ketiga (indeks 2)
        "672026096"                                                     // Data NIM anggota keempat (indeks 3)
    };                                                                  // Akhir inisialisasi array NIM anggota

    system("color 6F");                                                 // Mengatur warna konsol: latar kuning tua (6) dan teks putih (F)
    system("cls");                                                      // Membersihkan seluruh tampilan layar sebelum menampilkan Author

    barisKosongAuthor(2);                                               // Mencetak 2 baris kosong di bagian atas layar
    tampilGarisAuthor();                                                // Mencetak garis pembatas judul bagian atas

    barisKosongAuthor(2);                                               // Mencetak 2 baris kosong pemisah judul dan daftar anggota
    for (i = 0; i < JUMLAH_AUTHOR; i++) {                               // Perulangan for menampilkan seluruh 4 data nama dan NIM anggota
        tampilAuthorItem(nama[i], nim[i]);                              // Memanggil tampilAuthorItem() untuk mencetak anggota ke-i
        barisKosongAuthor(2);                                           // Mencetak 2 baris kosong antar data anggota kelompok
    }                                                                   // Akhir perulangan daftar anggota kelompok

    tampilGarisAuthor();                                                // Mencetak garis pembatas judul bagian bawah

    barisKosongAuthor(2);                                               // Mencetak 2 baris kosong sebelum pesan instruksi lanjut
    printf("Press Enter to Continue. . .");                             // Menampilkan pesan instruksi untuk menekan tombol Enter
    getchar();                                                          // Menunggu pengguna menekan tombol Enter sebelum kembali ke menu
}                                                                       // Akhir prosedur author()
