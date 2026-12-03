#include <stdio.h>                                                      // Menyertakan pustaka standar input/output (printf, scanf, putchar, getchar)
#include <stdlib.h>                                                     // Menyertakan pustaka fungsi sistem (system, exit)
#include <string.h>                                                     // Menyertakan pustaka fungsi string untuk menghitung panjang teks (strlen)
#include <windows.h>                                                    // Menyertakan pustaka API Windows (COORD, Sleep, SetConsoleCursorPosition)

#define LEBAR_KOTAK 53                                                  // Mendefinisikan konstanta lebar bagian dalam kotak menu (53 kolom)

// =====================================================================
// DEKLARASI PROTOTIPE PROSEDUR (MODUL 2: LIST MENU UTAMA)
// =====================================================================
void go(int x, int y);                                                  // Prototipe prosedur pengatur koordinat kursor konsol
void garisBintang();                                                    // Prototipe prosedur pencetak garis horizontal bingkai '*'
void barisKiri(char teks[]);                                            // Prototipe prosedur pencetak baris teks rata kiri di dalam kotak
void barisTengah(char teks[]);                                          // Prototipe prosedur pencetak baris teks rata tengah di dalam kotak
void animasi();                                                         // Prototipe prosedur animasi "Loading..." sebelum masuk ke sub-program
void borderanimasi(int x, int y, int lebar, int tinggi);                // Prototipe prosedur animasi bingkai garis ganda pada layar Exit
void keluar();                                                          // Prototipe prosedur tampilan penutup dan hitung mundur keluar
void tungguEnter();                                                     // Prototipe prosedur jeda menunggu tombol Enter ditekan
void rumahPola();                                                       // Prototipe prosedur placeholder untuk Menu 1 (Rumah Pola)
void restaurant();                                                      // Prototipe prosedur placeholder untuk Menu 2 (Restaurant)
void batuGuntingKertas();                                               // Prototipe prosedur untuk Menu 3 (Batu Gunting Kertas)
void bendera();                                                         // Prototipe prosedur placeholder untuk Menu 4 (Bendera)
void author();                                                          // Prototipe prosedur placeholder untuk Menu 5 (Author)
void opsi();                                                            // Prototipe prosedur utama pengendali tampilan dan navigasi menu

// =====================================================================
// FUNGSI UTAMA (PENGUJIAN MODUL LIST MENU SECARA MANDIRI)
// =====================================================================
int main() {                                                            // Fungsi utama program untuk menjalankan modul menu secara terpisah
    opsi();                                                             // Memanggil prosedur opsi() untuk menampilkan daftar menu utama
    return 0;                                                           // Mengembalikan nilai 0 menandakan program selesai dengan normal
}                                                                       // Akhir fungsi main()

// =====================================================================
// DEFINISI PROSEDUR TAMPILAN & NAVIGASI MENU
// =====================================================================
void go(int x, int y) {                                                 // Definisi prosedur pengatur posisi kursor ke kolom x dan baris y
    COORD pos;                                                          // Mendeklarasikan variabel struktur koordinat Windows
    pos.X = x;                                                          // Mengisi nilai koordinat kolom horizontal X
    pos.Y = y;                                                          // Mengisi nilai koordinat baris vertikal Y
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);     // Memindahkan posisi kursor konsol ke titik (x, y)
}                                                                       // Akhir prosedur go()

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

void batuGuntingKertas() {                                              // Definisi prosedur stub Program 3 untuk pengujian mandiri modul menu
    printf("\n\n\t\t\t[Program 3 - Batu Gunting Kertas] ada di file 3.\n"); // Menampilkan informasi lokasi kode Program 3
    tungguEnter();                                                      // Memanggil prosedur tungguEnter() sebelum kembali ke menu
}                                                                       // Akhir prosedur batuGuntingKertas()

void opsi() {                                                           // Definisi prosedur utama untuk menampilkan dan memproses List Menu
    int pilihan;                                                        // Mendeklarasikan variabel integer pilihan untuk nomor menu pengguna
    int statusInput;                                                    // Mendeklarasikan variabel penampung hasil validasi fungsi scanf()

    while (1) {                                                         // Perulangan tak terbatas while(1) agar menu selalu tampil kembali
        system("color 1f");                                             // Mengatur warna konsol menjadi latar biru (1) dan teks putih (f)
        system("cls");                                                  // Membersihkan layar konsol sebelum menggambar kotak menu
        printf("\n\n\n\n\n\n\n\n\n\n");                              // Mencetak 10 baris kosong agar kotak menu berada di tengah vertikal

        garisBintang();                                                 // Mencetak garis bingkai atas kotak menu
        barisTengah("KELOMPOK");                                        // Mencetak judul header kelompok rata tengah di dalam kotak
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
