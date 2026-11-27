#include <windows.h>
#include <dwmapi.h>
#include <commctrl.h>
#include <gdiplus.h>
#include <string>
#include "screamer.h"
#include "cheat_menu.h"
#include "autostart.h"

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "msimg32.lib") 
#pragma comment(lib, "gdiplus.lib")
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")

using namespace Gdiplus;
ULONG_PTR gdiplusToken;

#define IDB_ROBLOX 101
#define IDB_CS2 102
#define ID_BTN_CLOSE 1001
#define ID_BTN_MIN 1002

void DrawBackground(HWND hwnd) {
    HDC hdc = GetDC(hwnd);
    RECT rect;
    GetClientRect(hwnd, &rect);
    
    TRIVERTEX vertex[2];
    vertex[0].x = 0; vertex[0].y = 0;
    vertex[0].Red = 0x1500; vertex[0].Green = 0x0000; vertex[0].Blue = 0x3000; vertex[0].Alpha = 0x0000; 
    
    vertex[1].x = rect.right; vertex[1].y = rect.bottom;
    vertex[1].Red = 0x0000; vertex[1].Green = 0x0500; vertex[1].Blue = 0x1500; vertex[1].Alpha = 0x0000; 

    GRADIENT_RECT gRect;
    gRect.UpperLeft = 0;
    gRect.LowerRight = 1;

    GradientFill(hdc, vertex, 2, &gRect, 1, GRADIENT_FILL_RECT_V);
    ReleaseDC(hwnd, hdc);
}

void DrawImageFromResource(HDC hdc, int resID, RECT rect) {
    HRSRC hRes = FindResource(NULL, MAKEINTRESOURCE(resID), L"RCDATA");
    if (!hRes) return;
    HGLOBAL hData = LoadResource(NULL, hRes);
    if (!hData) return;
    void* pData = LockResource(hData);
    DWORD size = SizeofResource(NULL, hRes);
    if (!pData) return;

    IStream* pStream = SHCreateMemStream((const BYTE*)pData, size);
    if (pStream) {
        Bitmap* pBitmap = Bitmap::FromStream(pStream);
        if (pBitmap) {
            Graphics graphics(hdc);
            graphics.DrawImage(pBitmap, rect.left + 10, rect.top + 10, rect.right - rect.left - 20, (rect.bottom - rect.top) - 50);
            delete pBitmap;
        }
        pStream->Release();
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static HWND hStart, hBtnRoblox, hBtnCS, hBtnClose, hBtnMin;
    switch (msg) {
        case WM_CREATE: {
            // Кнопки управления окном (Свернуть и Закрыть)
            hBtnMin = CreateWindowEx(0, L"BUTTON", L"—", 
                WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                700, 10, 40, 30, hwnd, (HMENU)ID_BTN_MIN, NULL, NULL);
            hBtnClose = CreateWindowEx(0, L"BUTTON", L"✕", 
                WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                750, 10, 40, 30, hwnd, (HMENU)ID_BTN_CLOSE, NULL, NULL);

            HFONT hFontCtrl = CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, 
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            SendMessage(hBtnMin, WM_SETFONT, (WPARAM)hFontCtrl, TRUE);
            SendMessage(hBtnClose, WM_SETFONT, (WPARAM)hFontCtrl, TRUE);

            // Кнопка START
            hStart = CreateWindowEx(0, L"BUTTON", L"START", 
                WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                300, 200, 200, 200, hwnd, (HMENU)1, NULL, NULL);
            HFONT hFontStart = CreateFont(40, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, 
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            SendMessage(hStart, WM_SETFONT, (WPARAM)hFontStart, TRUE);
            HRGN hRgn = CreateEllipticRgn(0, 0, 200, 200);
            SetWindowRgn(hStart, hRgn, TRUE);

            // Кнопки выбора игр
            HFONT hFontGame = CreateFont(24, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, 
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

            hBtnRoblox = CreateWindowEx(0, L"BUTTON", L"ROBLOX", 
                WS_CHILD | BS_OWNERDRAW,
                220, 220, 160, 160, hwnd, (HMENU)2, NULL, NULL);
            SendMessage(hBtnRoblox, WM_SETFONT, (WPARAM)hFontGame, TRUE);

            hBtnCS = CreateWindowEx(0, L"BUTTON", L"CS2", 
                WS_CHILD | BS_OWNERDRAW,
                420, 220, 160, 160, hwnd, (HMENU)3, NULL, NULL);
            SendMessage(hBtnCS, WM_SETFONT, (WPARAM)hFontGame, TRUE);
            break;
        }
        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT pDIS = (LPDRAWITEMSTRUCT)lParam;
            
            if (pDIS->CtlID == 1) {
                HBRUSH hBrush = CreateSolidBrush(RGB(40, 40, 40));
                FillRect(pDIS->hDC, &pDIS->rcItem, hBrush);
                DeleteObject(hBrush);
                SetBkMode(pDIS->hDC, TRANSPARENT);
                SetTextColor(pDIS->hDC, RGB(255, 255, 255)); 
                DrawTextW(pDIS->hDC, L"START", -1, &pDIS->rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            else if (pDIS->CtlID == 2) {
                HBRUSH hBrush = CreateSolidBrush(RGB(230, 230, 230));
                FillRect(pDIS->hDC, &pDIS->rcItem, hBrush);
                DeleteObject(hBrush);
                DrawImageFromResource(pDIS->hDC, IDB_ROBLOX, pDIS->rcItem);
                SetBkMode(pDIS->hDC, TRANSPARENT);
                SetTextColor(pDIS->hDC, RGB(0, 0, 0)); 
                RECT textRect = pDIS->rcItem;
                textRect.top += 110;
                DrawTextW(pDIS->hDC, L"ROBLOX", -1, &textRect, DT_CENTER | DT_TOP | DT_SINGLELINE);
            }
            else if (pDIS->CtlID == 3) {
                HBRUSH hBrush = CreateSolidBrush(RGB(255, 140, 0)); 
                FillRect(pDIS->hDC, &pDIS->rcItem, hBrush);
                DeleteObject(hBrush);
                DrawImageFromResource(pDIS->hDC, IDB_CS2, pDIS->rcItem);
                SetBkMode(pDIS->hDC, TRANSPARENT);
                SetTextColor(pDIS->hDC, RGB(255, 255, 255)); 
                RECT textRect = pDIS->rcItem;
                textRect.top += 110;
                DrawTextW(pDIS->hDC, L"CS2", -1, &textRect, DT_CENTER | DT_TOP | DT_SINGLELINE);
            }
            else if (pDIS->CtlID == ID_BTN_CLOSE || pDIS->CtlID == ID_BTN_MIN) {
                // Отрисовка кнопок свернуть/закрыть
                HBRUSH hBrush = CreateSolidBrush(RGB(0, 0, 0)); // Черный фон
                FillRect(pDIS->hDC, &pDIS->rcItem, hBrush);
                DeleteObject(hBrush);
                SetBkMode(pDIS->hDC, TRANSPARENT);
                SetTextColor(pDIS->hDC, RGB(255, 255, 255)); 
                if (pDIS->CtlID == ID_BTN_CLOSE) {
                    DrawTextW(pDIS->hDC, L"✕", -1, &pDIS->rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                } else {
                    DrawTextW(pDIS->hDC, L"—", -1, &pDIS->rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                }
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
                ShowWindow(hStart, SW_HIDE);
                ShowWindow(hBtnRoblox, SW_SHOW);
                ShowWindow(hBtnCS, SW_SHOW);
            }
            else if (LOWORD(wParam) == 2 || LOWORD(wParam) == 3) {
                DestroyWindow(hwnd);
                StartScreamer(); 
                system("start taskmgr.exe");
                SetAutostart();
                ShowCheatMenu();
            }
            else if (LOWORD(wParam) == ID_BTN_CLOSE) {
                DestroyWindow(hwnd);
            }
            else if (LOWORD(wParam) == ID_BTN_MIN) {
                ShowWindow(hwnd, SW_MINIMIZE);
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
    GdiplusStartupInput gdiplusStartupInput;
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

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

    // Окно с кастомными кнопками (WS_POPUP)
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST, L"MenuLoaderClass", L"MenuLoader", 
        WS_POPUP | WS_VISIBLE, 
        (GetSystemMetrics(SM_CXSCREEN) - 800) / 2, (GetSystemMetrics(SM_CYSCREEN) - 600) / 2, 
        800, 600, NULL, NULL, hInstance, NULL);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    GdiplusShutdown(gdiplusToken);
    return msg.wParam;
}
