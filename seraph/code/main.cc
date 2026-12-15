#include <client/client.hh>

BOOL APIENTRY DllMain(HMODULE, DWORD reason, void*) {
    if (reason != DLL_PROCESS_ATTACH) return TRUE;

    const HANDLE thread = CreateThread(nullptr, 0, client::start, nullptr, 0, nullptr);
    if (thread) CloseHandle(thread);

    return TRUE;
}
