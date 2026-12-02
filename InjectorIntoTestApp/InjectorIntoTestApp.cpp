#include <windows.h>
#include <stdio.h>
#include "..\DetoursLib\detours.h"

int main()
{
    STARTUPINFO si;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi;
    BOOL ret = DetourCreateProcessWithDllEx(L"TestApp.exe", NULL, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi,
#ifdef _WIN64
        "DllToInject64.dll",
#else
        "DllToInject32.dll",
#endif
        NULL);
    if (!ret) {
        printf("DetourCreateProcessWithDllEx failed with %d \n", GetLastError());
    }
    //CloseHandle(pi.hProcess);
    //CloseHandle(pi.hThread);

    //

    return 0;
}