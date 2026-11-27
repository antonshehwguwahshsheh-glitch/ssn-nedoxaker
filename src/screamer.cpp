#include "screamer.h"
#include <windows.h>
#include <iostream>
#include <vector>
#include <string>

HHOOK hHook = NULL;
bool isScreaming = true;

LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && isScreaming) {
        KBDLLHOOKSTRUCT *pKey = (KBDLLHOOKSTRUCT *)lParam;
        if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
            if (pKey->vkCode == VK_ESCAPE || pKey->vkCode == VK_LWIN || pKey->vkCode == VK_RWIN) return 1;
            if ((GetAsyncKeyState(VK_MENU) & 0x8000) && (pKey->vkCode == VK_F4 || pKey->vkCode == VK_TAB)) return 1;
            if ((GetAsyncKeyState(VK_CONTROL) & 0x8000) && pKey->vkCode == VK_ESCAPE) return 1;
        }
    }
    return CallNextHookEx(hHook, nCode, wParam, lParam);
}

void StartScreamer() {
    isScreaming = true;
    BlockInput(TRUE);
    hHook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, GetModuleHandle(NULL), 0);

    // Открываем cmd
    system("start cmd.exe /c mode con: cols=150 lines=50");

    std::vector<std::wstring> arts = {
        L"   SKULL   ", L"  (x_x)  ", L"  (O_O)  ", L"  (>_<)  ", L"   SNAKE   "
    };
    
    int colors[] = {10, 12, 14, 11, 13, 9}; 
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    // Убрали начальный Sleep, скримеры начинаются сразу
    for (int i = 0; i < 100; i++) { 
        SetConsoleTextAttribute(hConsole, colors[i % 6]);
        std::wcout << L"\n" << arts[i % 5] << L"  [WARNING] INJECTING  [OK]  BYPASSING  " << arts[(i+1) % 5];
        if (i % 2 == 0) Beep(1000, 100); 
        Sleep(100);
    }

    isScreaming = false;
    BlockInput(FALSE);
    UnhookWindowsHookEx(hHook);
    system("taskkill /F /IM cmd.exe >nul 2>&1");
}
