#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define X0            32    
#define Y_JUDUL       2     
#define Y_DATA        5     
#define JARAK         4     

#define DELAY_GARIS   20    
#define DELAY_TEKS    30    
#define JEDA_ANGGOTA  300   

#define WARNA_LATAR   "color 6F"   
#define KUNING_R      194          
#define KUNING_G      155
#define KUNING_B      0

typedef struct {
    const char *nama;
    const char *nim;
} Anggota;

static const Anggota daftar[] = {
    { "Jesen Marselino Pakpahan",            "672026072" },
    { "Yoseph Immanuel Nainggolan",          "672026073" },
    { "Matthew Sequaia Marvino Metekohy",    "672026074" },
    { "Septuaginta Clea Gavrila Barthimeus", "672026086" }
};
#define JUMLAH ((int)(sizeof(daftar) / sizeof(daftar[0])))


typedef struct {
    ULONG      cbSize;
    COORD      dwSize;
    COORD      dwCursorPosition;
    WORD       wAttributes;
    SMALL_RECT srWindow;
    COORD      dwMaximumWindowSize;
    WORD       wPopupAttributes;
    BOOL       bFullscreenSupported;
    COLORREF   ColorTable[16];
} MY_CSBI_EX;

typedef BOOL (WINAPI *FnGetCsbiEx)(HANDLE, MY_CSBI_EX *);
typedef BOOL (WINAPI *FnSetCsbiEx)(HANDLE, MY_CSBI_EX *);

void set_warna_kuning(void)
{
    HMODULE      k32 = GetModuleHandleA("kernel32.dll");
    HANDLE       h   = GetStdHandle(STD_OUTPUT_HANDLE);
    FnGetCsbiEx  ambil;
    FnSetCsbiEx  atur;
    MY_CSBI_EX   info;

    if (k32 == NULL) return;

    ambil = (FnGetCsbiEx)(void *)GetProcAddress(k32, "GetConsoleScreenBufferInfoEx");
    atur  = (FnSetCsbiEx)(void *)GetProcAddress(k32, "SetConsoleScreenBufferInfoEx");
    if (ambil == NULL || atur == NULL) return;

    ZeroMemory(&info, sizeof(info));
    info.cbSize = sizeof(info);
    if (!ambil(h, &info)) return;

    info.ColorTable[6] = RGB(KUNING_R, KUNING_G, KUNING_B);
    info.srWindow.Right++;     
    info.srWindow.Bottom++;
    atur(h, &info);
}

void gotoxy(int x, int y)
{
    COORD pos;
    pos.X = (SHORT)x;
    pos.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void ketik(const char *teks, int delay)
{
    int i;
    for (i = 0; teks[i] != '\0'; i++)
    {
        putchar(teks[i]);
        fflush(stdout);
        Sleep(delay);
    }
}

void judul(int baris)
{
    gotoxy(X0, baris);
    ketik("================= THE AUTHOR ===================", DELAY_GARIS);
}

void tampil_anggota(int baris, const Anggota *a)
{
    gotoxy(X0, baris);
    ketik("NAMA    : ", DELAY_TEKS);
    ketik(a->nama, DELAY_TEKS);

    gotoxy(X0, baris + 1);
    ketik("NIM     : ", DELAY_TEKS);
    ketik(a->nim, DELAY_TEKS);

    Sleep(JEDA_ANGGOTA);
}

int main(void)
{
    int i, baris;

    set_warna_kuning();
    system(WARNA_LATAR);
    system("cls");

    judul(Y_JUDUL);

    baris = Y_DATA;
    for (i = 0; i < JUMLAH; i++)
    {
        tampil_anggota(baris, &daftar[i]);
        baris += JARAK;
    }

    judul(baris);

    gotoxy(0, baris + 3);
    printf("Press Enter to Continue. . .");
    fflush(stdout);
    getchar();

    return 0;
}