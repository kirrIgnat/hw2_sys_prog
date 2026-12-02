#include <windows.h>
#include <stdio.h>
#include <conio.h>

/*
 * TASK for HOOKING: intercept CreateMutex call,
 * modify its name argument to be unique (i.e. sprintf and contectinate original name with process pid)
 */

int main()
{
    HANDLE hMutex = CreateMutex(NULL, FALSE, L"MyMutex");
    if (NULL == hMutex) {
        printf("CreateMutex failed \n");
    }
    else {
        if (ERROR_ALREADY_EXISTS == GetLastError()) {
            printf("ERROR: only one instance can be run! \n");
        }
        else {
            printf("First instance is running... \n");
            printf("Press any key... \n");
            char ch = _getch();
        }

    }
}