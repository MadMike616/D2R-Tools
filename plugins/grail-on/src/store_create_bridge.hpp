#pragma once

// Scoped interception of the game's CreateItem entry. The loader owns the
// inline hook and trampoline; no D2RCore memory is changed.
namespace StoreCreateBridge {
using CreateFn = void* (*)(void*, void*, int) noexcept;
inline CreateFn Original {};
inline thread_local CreateFn Handler {};
inline thread_local bool Used {};

class Scope {
    CreateFn previous;
    bool previousUsed;
public:
    explicit Scope(CreateFn handler) noexcept : previous(Handler), previousUsed(Used) {
        Handler = handler;
        Used = false;
    }
    ~Scope() { Handler = previous; Used = previousUsed; }
    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;
};

inline void* Create(void* game, void* specification, int flags) noexcept {
    if (Handler && !Used) {
        Used = true; // Decoder-created socket children follow the native path.
        return Handler(game, specification, flags);
    }
    return Original ? Original(game, specification, flags) : nullptr;
}
}
