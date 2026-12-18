#pragma once
#include <windows.h>
#include <process.h>
#include <type_traits>

// Explicit unload joins before plugin code can unload. At process termination
// Windows has already stopped the other threads; do not destroy a joinable
// std::thread or wait under the loader lock. Windows reclaims process handles.
class ShutdownSafeWorker {
public:
    using Entry = unsigned (__stdcall*)(void*);
    ShutdownSafeWorker() noexcept = default;
    ShutdownSafeWorker(const ShutdownSafeWorker&) = delete;
    ShutdownSafeWorker& operator=(const ShutdownSafeWorker&) = delete;
    bool Start(Entry entry, void* argument = nullptr) noexcept {
        if (handle_ || !entry) return false;
        handle_ = reinterpret_cast<HANDLE>(
            _beginthreadex(nullptr, 0, entry, argument, 0, nullptr));
        return handle_ != nullptr;
    }
    bool JoinAndClose() noexcept {
        if (!handle_) return true;
        if (WaitForSingleObject(handle_, INFINITE) != WAIT_OBJECT_0) return false;
        const bool closed = CloseHandle(handle_) != FALSE;
        if (closed) handle_ = nullptr;
        return closed;
    }
private:
    HANDLE handle_ = nullptr;
};
static_assert(std::is_trivially_destructible_v<ShutdownSafeWorker>);
