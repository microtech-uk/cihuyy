#include <stdio.h>                                                      // Menyertakan pustaka standar input/output (printf, scanf, puts, getchar)
#include <stdlib.h>                                                     // Menyertakan pustaka fungsi acak dan sistem (srand, rand, system)
#include <time.h>                                                       // Menyertakan pustaka waktu untuk pembangkit angka acak (time)
#include <windows.h>                                                    // Menyertakan pustaka API Windows untuk fungsi jeda waktu (Sleep)

// =====================================================================
// DEKLARASI PROTOTIPE PROSEDUR (MODUL 3: BATU GUNTING KERTAS)
// =====================================================================
void batuGuntingKertas();                                               // Prototipe prosedur utama permainan Batu Gunting Kertas

// =====================================================================
// FUNGSI UTAMA (PENGUJIAN MODUL PROGRAM 3 SECARA MANDIRI)
// =====================================================================
int main() {                                                            // Fungsi utama program untuk menjalankan game suit secara terpisah
    batuGuntingKertas();                                                // Memanggil prosedur batuGuntingKertas() untuk memulai permainan
    return 0;                                                           // Mengembalikan nilai 0 menandakan program selesai dengan normal
}                                                                       // Akhir fungsi main()

// =====================================================================
// DEFINISI PROSEDUR PERMAINAN BATU GUNTING KERTAS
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
