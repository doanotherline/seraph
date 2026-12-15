#include <client/client.hh>
#include <atomic>
#include <arsenal/arsenal.hh>
#include <pantry/pantry.hh>
#include <wardrobe/wardrobe.hh>

namespace client::detail {
#pragma region window

    HWND game_window() {
        HWND window = nullptr;
        while ((window = FindWindowExW(nullptr, window, L"UnityWndClass", nullptr))) {
            DWORD owner = 0;
            GetWindowThreadProcessId(window, &owner);
            if (owner == GetCurrentProcessId()) return window;
        }

        return nullptr;
    }

#pragma endregion

#pragma region main thread

    struct unlock {
        bool (*open)();
        bool is_open;
    };

    inline unlock unlocks[] = { 
		{ wardrobe::open, false },
		{ arsenal::open, false },
		{ pantry::open, false } 
	};

    inline std::atomic<bool> is_open{ false };

    void open_unlocks() {
        bool is_every_open = true;
        for (unlock& current : unlocks) {
            if (!current.is_open) current.is_open = current.open();
            is_every_open = is_every_open && current.is_open;
        }

        is_open = is_every_open;
    }

    LRESULT CALLBACK on_message(int code, WPARAM wide, LPARAM message) {
        if (code == HC_ACTION && !is_open && GetModuleHandleW(L"GameAssembly.dll")) open_unlocks();

        return CallNextHookEx(nullptr, code, wide, message);
    }

#pragma endregion
}

DWORD WINAPI client::start(void*) {
    HWND window = nullptr;
    while (!(window = detail::game_window())) Sleep(100);

    const HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, detail::on_message, nullptr, GetWindowThreadProcessId(window, nullptr));
    while (hook && !detail::is_open) {
        PostMessageW(window, WM_NULL, 0, 0);
        Sleep(100);
    }

    UnhookWindowsHookEx(hook);

    return 0;
}
