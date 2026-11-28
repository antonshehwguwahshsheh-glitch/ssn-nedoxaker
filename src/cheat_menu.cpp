#include "cheat_menu.h"
#include <windows.h>
#include "injector.h"

LRESULT CALLBACK CheatProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            CreateWindowExW(0, L"BUTTON", L"Roblox: Fly (F5)", WS_CHILD | WS_VISIBLE | BS_CHECKBOX, 20, 20, 200, 30, hwnd, (HMENU)10, NULL, NULL);
            CreateWindowExW(0, L"BUTTON", L"Roblox: Speed (F6)", WS_CHILD | WS_VISIBLE | BS_CHECKBOX, 20, 60, 200, 30, hwnd, (HMENU)11, NULL, NULL);
            CreateWindowExW(0, L"BUTTON", L"CS: Radar", WS_CHILD | WS_VISIBLE | BS_CHECKBOX, 20, 100, 200, 30, hwnd, (HMENU)12, NULL, NULL);
            CreateWindowExW(0, L"BUTTON", L"АКТИВИРОВАТЬ (F7)", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 20, 150, 200, 40, hwnd, (HMENU)1, NULL, NULL);
            break;
        }
        case WM_COMMAND: {
            if (LOWORD(wParam) == 1) {
                InjectRoblox();
                InjectCS();
            }
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return 0;
}

void ShowCheatMenu() {
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = CheatProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = L"CheatClass";
    wc.hbrBackground = (HBRUSH)CreateSolidBrush(RGB(30, 30, 30));
    RegisterClassW(&wc);

    CreateWindowExW(WS_EX_TOPMOST, L"CheatClass", L"Чит-Меню", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 200, 200, 300, 250, NULL, NULL, GetModuleHandle(NULL), NULL);
}
