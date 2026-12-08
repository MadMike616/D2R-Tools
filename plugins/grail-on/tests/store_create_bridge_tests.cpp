#include "../src/store_create_bridge.hpp"
#include <atomic>
#include <cassert>
#include <thread>

namespace {
int gameValue, specValue, nativeValue, decodedValue;
std::atomic<int> nativeCalls {}, decodedCalls {};
void* Native(void* game, void* spec, int flags) noexcept {
    assert(game == &gameValue && spec == &specValue && flags == 37);
    ++nativeCalls;
    return &nativeValue;
}
void* Decode(void* game, void* spec, int flags) noexcept {
    ++decodedCalls;
    // A native creation performed by the decoder must not re-enter it.
    assert(StoreCreateBridge::Create(game, spec, flags) == &nativeValue);
    return &decodedValue;
}
}

int main() {
    using namespace StoreCreateBridge;
    Original = Native;
    assert(Create(&gameValue, &specValue, 37) == &nativeValue);
    {
        Scope outer(Decode);
        std::thread other([] {
            assert(Create(&gameValue, &specValue, 37) == &nativeValue);
        });
        other.join();
        assert(Create(&gameValue, &specValue, 37) == &decodedValue);
        assert(Create(&gameValue, &specValue, 37) == &nativeValue);
        {
            Scope inner(Decode);
            assert(Create(&gameValue, &specValue, 37) == &decodedValue);
        }
        assert(Create(&gameValue, &specValue, 37) == &nativeValue);
    }
    assert(Create(&gameValue, &specValue, 37) == &nativeValue);
    assert(decodedCalls == 2 && nativeCalls == 7);
    {
        Scope failedValidation(Decode); // Leaving before any creation restores scope.
    }
    assert(!Handler && !Used);
    Original = nullptr;
    assert(Create(&gameValue, &specValue, 37) == nullptr);
}
