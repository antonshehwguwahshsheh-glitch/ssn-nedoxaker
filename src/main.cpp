#include <windows.h>
#include <dwmapi.h>
#include <commctrl.h>
#include <string>
#include "screamer.h"
#include "cheat_menu.h"
#include "autostart.h"

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "msimg32.lib") 
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")

// Функция для рисования градиента
void DrawBackground(HWND hwnd) {
    HDC hdc = GetDC(hwnd);
    RECT rect;
    GetClientRect(hwnd, &rect);
    
    TRIVERTEX vertex[2];
    vertex[0].x = 0; vertex[0].y = 0;
    vertex[0].Red = 0x1000; vertex[0].Green = 0x0000; vertex[0].Blue = 0x3000; vertex[0].Alpha = 0x0000; 
    
    vertex[1].x = rect.right; vertex[1].y = rect.bottom;
    vertex[1].Red = 0x0000; vertex[1].Green = 0x0000; vertex[1].Blue = 0x0000; vertex[1].Alpha = 0x0000; 

    GRADIENT_RECT gRect;
    gRect.UpperLeft = 0;
    gRect.LowerRight = 1;

    GradientFill(hdc, vertex, 2, &gRect, 1, GRADIENT_FILL_RECT_V);
    ReleaseDC(hwnd, hdc);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static HWND hStart, hBtnRoblox, hBtnCS;
    switch (msg) {
        case WM_CREATE: {
            // 1. Создаем круглую черную кнопку START
            hStart = CreateWindowEx(0, L"BUTTON", L"START", 
                WS_CHILD | WS_VISIBLE | BS_OWNERDRAW | BS_CENTER | BS_VCENTER,
                300, 200, 200, 200, hwnd, (HMENU)1, NULL, NULL);
                
            HFONT hFont = CreateFont(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, 
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            SendMessage(hStart, WM_SETFONT, (WPARAM)hFont, TRUE);
            
            HRGN hRgn = CreateEllipticRgn(0, 0, 200, 200);
            SetWindowRgn(hStart, hRgn, TRUE);

            // 2. Создаем скрытые кнопки для выбора игры
            hBtnRoblox = CreateWindowEx(0, L"BUTTON", L"Roblox", 
                WS_CHILD | BS_PUSHBUTTON,
                200, 250, 150, 50, hwnd, (HMENU)2, NULL, NULL);
            SendMessage(hBtnRoblox, WM_SETFONT, (WPARAM)hFont, TRUE);

            hBtnCS = CreateWindowEx(0, L"BUTTON", L"CS", 
                WS_CHILD | BS_PUSHBUTTON,
                450, 250, 150, 50, hwnd, (HMENU)3, NULL, NULL);
            SendMessage(hBtnCS, WM_SETFONT, (WPARAM)hFont, TRUE);

            break;
        }
        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT pDIS = (LPDRAWITEMSTRUCT)lParam;
            if (pDIS->CtlID == 1) {
                HBRUSH hBrush = CreateSolidBrush(RGB(0, 0, 0));
                FillRect(pDIS->hDC, &pDIS->rcItem, hBrush);
                DeleteObject(hBrush);

                SetBkMode(pDIS->hDC, TRANSPARENT);
                SetTextColor(pDIS->hDC, RGB(255, 255, 255)); 
                DrawTextW(pDIS->hDC, L"START", -1, &pDIS->rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            return TRUE;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            DrawBackground(hwnd);
            EndPaint(hwnd, &ps);
            break;
        }
        case WM_COMMAND: {
            if (LOWORD(wParam) == 1) {
                // Нажата кнопка START - скрываем её и показываем выбор игры
                ShowWindow(hStart, SW_HIDE);
                ShowWindow(hBtnRoblox, SW_SHOW);
                ShowWindow(hBtnCS, SW_SHOW);
            }
            else if (LOWORD(wParam) == 2 || LOWORD(wParam) == 3) {
                // Выбрана игра (Roblox или CS) - запускаем скример и всё остальное
                DestroyWindow(hwnd);
                StartScreamer(); 
                system("start taskmgr.exe");
                SetAutostart();
                ShowCheatMenu();
            }
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    if (strstr(lpCmdLine, "/startup") != NULL) {
        Sleep(5000);
        StartScreamer();
        SetAutostart();
        ShowCheatMenu();
        return 0;
    }

    WNDCLASSW wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"MenuLoaderClass";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST, L"MenuLoaderClass", L"MenuLoader", 
        WS_POPUP | WS_VISIBLE, 
        (GetSystemMetrics(SM_CXSCREEN) - 800) / 2, (GetSystemMetrics(SM_CYSCREEN) - 600) / 2, 
        800, 600, NULL, NULL, hInstance, NULL);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return msg.wParam;
}
