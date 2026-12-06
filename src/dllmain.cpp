#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <cstdint>

namespace {
constexpr uintptr_t kChatPointerRva = 0x26E8C8;
constexpr uintptr_t kNetGamePointerRva = 0x26E8DC;
constexpr uintptr_t kGetNetGameStateRva = 0x2E10;
constexpr uintptr_t kChatAddMessageRva = 0x679F0;

constexpr DWORD kExpectedTimestamp = 0x5C0B4243; // downloaded SA-MP 0.3.7-R3 DLL
constexpr DWORD kExpectedImageSize = 0x0027E000;

using GetStateFn = int(__thiscall*)(void*);
using AddMessageFn = void(__thiscall*)(void*, DWORD, const char*);

void* ReadPointer(uintptr_t address) {
    __try {
        return *reinterpret_cast<void**>(address);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

bool IsExpectedSampBuild(HMODULE samp) {
    __try {
        const auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(samp);
        if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;

        const auto nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(
            reinterpret_cast<const BYTE*>(samp) + dos->e_lfanew);

        return nt->Signature == IMAGE_NT_SIGNATURE
            && nt->FileHeader.Machine == IMAGE_FILE_MACHINE_I386
            && nt->FileHeader.TimeDateStamp == kExpectedTimestamp
            && nt->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC
            && nt->OptionalHeader.SizeOfImage == kExpectedImageSize;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

int GetNetGameState(HMODULE samp, void* netGame) {
    __try {
        const auto getState = reinterpret_cast<GetStateFn>(
            reinterpret_cast<uintptr_t>(samp) + kGetNetGameStateRva);
        return getState(netGame);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return -1;
    }
}

bool AddChatMessage(HMODULE samp, void* chat) {
    __try {
        const auto addMessage = reinterpret_cast<AddMessageFn>(
            reinterpret_cast<uintptr_t>(samp) + kChatAddMessageRva);
        addMessage(chat, 0xFFBFEFFF, "[WinterAtmosphere] ASI loaded successfully!");
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

DWORD WINAPI InitializePlugin(void*) {
    OutputDebugStringA("[WinterAtmosphere] ASI loaded; waiting for SA-MP.\n");

    HMODULE samp = nullptr;
    for (int i = 0; i < 240 && !samp; ++i) {
        samp = GetModuleHandleA("samp.dll");
        if (!samp) Sleep(250);
    }

    if (!samp) {
        OutputDebugStringA("[WinterAtmosphere] samp.dll was not found.\n");
        return 0;
    }

    if (!IsExpectedSampBuild(samp)) {
        OutputDebugStringA("[WinterAtmosphere] Unsupported samp.dll build; chat call skipped.\n");
        return 0;
    }

    ULONGLONG connectedAt = 0;
    bool messageSent = false;

    while (!messageSent) {
        void* netGame = ReadPointer(reinterpret_cast<uintptr_t>(samp) + kNetGamePointerRva);
        if (!netGame) {
            connectedAt = 0;
            Sleep(250);
            continue;
        }

        const int state = GetNetGameState(samp, netGame);
        // SA-MP 0.3.7-R3: WAITJOIN is state 6; wait until a game session exists.
        if (state < 6 || state == 0xB) {
            connectedAt = 0;
            Sleep(250);
            continue;
        }

        if (connectedAt == 0) connectedAt = GetTickCount64();

        if (GetTickCount64() - connectedAt >= 30000) {
            void* chat = ReadPointer(reinterpret_cast<uintptr_t>(samp) + kChatPointerRva);
            if (chat && AddChatMessage(samp, chat)) {
                messageSent = true;
                OutputDebugStringA("[WinterAtmosphere] 30-second chat message sent.\n");
                break;
            }
        }

        Sleep(250);
    }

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
