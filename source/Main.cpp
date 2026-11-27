#include "../Include/Include.h"

int __stdcall DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
    if (fdwReason == DLL_PROCESS_ATTACH) 
    {
        Hack::Initialize(hinstDLL);
    }

    if (fdwReason == DLL_PROCESS_DETACH) 
    {
        Hack::Deinitialize(true);
    }

    return 1;  
}