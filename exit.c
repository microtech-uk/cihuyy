#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <tlhelp32.h>

#define X0 46
#define Y0 12

#define LEBAR  23
#define TINGGI 6
#define DELAY  20

#define GARIS_H L'\x2550'   /* ═ */
#define GARIS_V L'\x2551'   /* ║ */

void gotoxy(int x, int y)
{
    COORD pos;
    pos.X = (SHORT)x;
    pos.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void cetak(int x, int y, wchar_t c)
{
    DWORD n;
    gotoxy(x, y);
    WriteConsoleW(GetStdHandle(STD_OUTPUT_HANDLE), &c, 1, &n, NULL);
    Sleep(DELAY);
}

void tutup_cmd(void)
{
    DWORD pidSaya = GetCurrentProcessId();
    DWORD pidInduk = 0;
    HANDLE snap;
    PROCESSENTRY32 pe;

    snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return;


    pe.dwSize = sizeof(pe);
    if (Process32First(snap, &pe))
    {
        do {
            if (pe.th32ProcessID == pidSaya)
            {
                pidInduk = pe.th32ParentProcessID;
                break;
            }
        } while (Process32Next(snap, &pe));
    }

    
    if (pidInduk != 0)
    {
        pe.dwSize = sizeof(pe);
        if (Process32First(snap, &pe))
        {
            do {
                if (pe.th32ProcessID == pidInduk)
                {
                    if (lstrcmpiA(pe.szExeFile, "cmd.exe") == 0 ||
                        lstrcmpiA(pe.szExeFile, "powershell.exe") == 0 ||
                        lstrcmpiA(pe.szExeFile, "pwsh.exe") == 0)
                    {
                        HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, pidInduk);
                        if (h != NULL)
                        {
                            TerminateProcess(h, 0);
                            CloseHandle(h);
                        }
                    }
                    break;
                }
            } while (Process32Next(snap, &pe));
        }
    }

    CloseHandle(snap);
}

int main(void)
{
    int i;

    system("color 8F");
    system("cls");

    for (i = 0; i < LEBAR; i++)
        cetak(X0 + i, Y0, GARIS_H);

    for (i = 1; i <= TINGGI - 2; i++)
        cetak(X0 + LEBAR - 1, Y0 + i, GARIS_V);

    for (i = LEBAR - 2; i >= 0; i--)
        cetak(X0 + i, Y0 + TINGGI - 1, GARIS_H);

    for (i = TINGGI - 2; i >= 1; i--)
        cetak(X0, Y0 + i, GARIS_V);

    gotoxy(X0 + 2, Y0 + 1);
    printf("TERIMA KASIH KAKAK");
    gotoxy(X0 + 5, Y0 + 3);
    printf("#FTIUKSW2024");

    for (i = 5; i >= 1; i--)
    {
        gotoxy(X0, Y0 + 10);
        printf("Closing in %d seconds", i);
        Sleep(1000);
    }

    tutup_cmd();
    return 0;
}