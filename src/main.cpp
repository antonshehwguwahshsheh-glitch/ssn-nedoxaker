#include <windows.h>
#include <dwmapi.h>
#include <commctrl.h>
#include <string>
#include "screamer.h"
#include "cheat_menu.h"
#include "autostart.h"

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "msimg32.lib") // Для градиента
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")

// Функция для отрисовки красивого градиентного фона
void DrawBackground(HWND hwnd) {
    HDC hdc = GetDC(hwnd);
    RECT rect;
    GetClientRect(hwnd, &rect);
    
    // Создаем градиент от темно-синего к черному
    TRIVERTEX vertex[2];
    vertex[0].x = 0; vertex[0].y = 0;
    vertex[0].Red = 0x1000; vertex[0].Green = 0x0000; vertex[0].Blue = 0x3000; vertex[0].Alpha = 0x0000; // Темно-синий
    
    vertex[1].x = rect.right; vertex[1].y = rect.bottom;
    vertex[1].Red = 0x0000; vertex[1].Green = 0x0000; vertex[1].Blue = 0x0000; vertex[1].Alpha = 0x0000; // Черный

    GRADIENT_RECT gRect;
    gRect.UpperLeft = 0;
    gRect.LowerRight = 1;

    GradientFill(hdc, vertex, 2, &gRect, 1, GRADIENT_FILL_RECT_V);
    ReleaseDC(hwnd, hdc);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            // Убираем блюр с фона (он теперь красивый градиент)
            // Создаем кнопку START
            HWND hStart = CreateWindowEx(0, L"BUTTON", L"START", 
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                300, 250, 200, 80, hwnd, (HMENU)1, NULL, NULL);
                
            HFONT hFont = CreateFont(30, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, 
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            SendMessage(hStart, WM_SETFONT, (WPARAM)hFont, TRUE);
            
            // Применяем блюр (размытие) к самой кнопке (эффект стекла)
            DWM_BLURBEHIND bb = {0};
            bb.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION;
            bb.fEnable = TRUE;
            bb.hRgnBlur = CreateRectRgn(0, 0, -1, -1);
            DwmEnableBlurBehindWindow(hStart, &bb);
            break;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            DrawBackground(hwnd);
            EndPaint(hwnd, &ps);
            break;
        }
        case WM_CTLCOLORBTN: {
            // Прозрачный фон для кнопки, чтобы блюр работал
            HDC hdcButton = (HDC)wParam;
            SetBkMode(hdcButton, TRANSPARENT);
            return (LRESULT)GetStockObject(NULL_BRUSH);
        }
        case WM_COMMAND: {
            if (LOWORD(wParam) == 1) {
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

    // Окно теперь не использует WS_EX_LAYERED для всего, только для прозрачности кнопки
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
