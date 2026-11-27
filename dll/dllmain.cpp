#include <windows.h>

DWORD WINAPI CheatThread(LPVOID lpParam) {
    while (true) {
        if (GetAsyncKeyState(VK_F5) & 0x8000) { /* Fly */ }
        if (GetAsyncKeyState(VK_F6) & 0x8000) { /* Speed */ }
        Sleep(10);
    }
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
        case DLL_PROCESS_ATTACH:
            DisableThreadLibraryCalls(hModule);
            CreateThread(NULL, 0, CheatThread, NULL, 0, NULL);
            break;
        case DLL_PROCESS_DETACH:
            break;
    }
    return TRUE;
}
