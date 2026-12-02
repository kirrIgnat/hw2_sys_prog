// dllmain.cpp : Defines the entry point for the DLL application.
#include "framework.h"

typedef
HANDLE
(WINAPI* pfn_CreateMutexW)(
    _In_opt_ LPSECURITY_ATTRIBUTES lpMutexAttributes,
    _In_ BOOL bInitialOwner,
    _In_opt_ LPCWSTR lpName
    );
static pfn_CreateMutexW pCreateMutexW = &CreateMutexW; //after attach here will be placed pseudo-orig ptr

HANDLE
WINAPI
MyCreateMutexW(
    _In_opt_ LPSECURITY_ATTRIBUTES lpMutexAttributes,
    _In_ BOOL bInitialOwner,
    _In_opt_ LPCWSTR lpName
)
{
    wchar_t name[MAX_PATH];

    if (lpName != NULL && lstrcmpW(lpName, L"MyMutex") == 0) {
        swprintf_s(name, MAX_PATH, L"%ls_%lu", lpName, GetCurrentProcessId());
        lpName = name;
    }

    return pCreateMutexW(lpMutexAttributes, bInitialOwner, lpName);
}

BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    if (DetourIsHelperProcess()) {
        return TRUE;
    }

    LONG error;
    PVOID RealCreateMutexW = NULL;
    PVOID RealMyCreateMutexW = NULL;
    PDETOUR_TRAMPOLINE PseudoOrigCreateMutexW = NULL; //Trampoline

    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        DetourRestoreAfterWith();
        printf("simple" DETOURS_STRINGIFY(DETOURS_BITS) ".dll: Starting.\n");
        printf("pCreateMutexW points to original %p (should be CreateMutexW=%p) \n", pCreateMutexW, &CreateMutexW);
        DetourTransactionBegin();
        DetourUpdateThread(GetCurrentThread());
        DetourAttachEx(((PVOID*)&pCreateMutexW), ((PVOID)MyCreateMutexW), &PseudoOrigCreateMutexW, &RealCreateMutexW, &RealMyCreateMutexW);
        error = DetourTransactionCommit();

        if (error == NO_ERROR) {
            printf("simple" DETOURS_STRINGIFY(DETOURS_BITS) ".dll:"
                " Detoured CreateMutexW().\n");
            printf("pCreateMutexW points to pseudo-original trampoline %p (diff from CreateMutexW=%p) \n", pCreateMutexW, &CreateMutexW);
            printf("\n");
            printf("thunk CreateMutexW = %p \n", &CreateMutexW);
            printf("thunk MyCreateMutexW = %p \n", &MyCreateMutexW);
            printf("real CreateMutexW = %p \n", RealCreateMutexW);
            printf("real MyCreateMutexW = %p \n", RealMyCreateMutexW);
            printf("real trampoline = %p \n", PseudoOrigCreateMutexW);
            char ch = _getch();
            __debugbreak();
        }
        else {
            printf("simple" DETOURS_STRINGIFY(DETOURS_BITS) ".dll:"
                " Error detouring CreateMutexW(): %ld\n", error);
        }

        break;
    case DLL_PROCESS_DETACH:
        /*
                DetourTransactionBegin();
                DetourUpdateThread(GetCurrentThread());
                DetourDetach(&pCreateMutexW, MyCreateMutexW);
                error = DetourTransactionCommit();

                //printf("simple" DETOURS_STRINGIFY(DETOURS_BITS) ".dll:"
                //    " Removed SleepEx() (result=%ld).\n", error);
                //fflush(stdout);
        */
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
        break;
    }
    return TRUE;
}