#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace {
DWORD WINAPI InitializePlugin(void*) {
    OutputDebugStringA("[WinterAtmosphere] ASI loaded. Graphics hooks are not installed yet.\n");
    return 0;
}
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        HANDLE thread = CreateThread(nullptr, 0, InitializePlugin, nullptr, 0, nullptr);
        if (thread) CloseHandle(thread);
    }
    return TRUE;
}
