#ifndef API_H
#define API_H

#include <windows.h>

namespace api
{
    using LoadLibraryA_t = HMODULE(WINAPI *)(LPCSTR);
    using MessageBoxA_t = int(WINAPI *)(HWND, LPCSTR, LPCSTR, UINT);
    using ExitProcess_t = void(WINAPI *)(UINT);
}

#endif