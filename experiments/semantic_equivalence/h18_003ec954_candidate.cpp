#include "types.h"
#include <cstdint>

namespace {

constexpr u32 kMutexObjAddr = 0x004E9BA8u;
constexpr u32 kStateWord0Addr = 0x00471B94u;
constexpr u32 kStateWord1Addr = 0x00471B98u;
constexpr u32 kStateWord2Addr = 0x00471B9Cu;
constexpr u32 kStateFlagAddr = 0x00471BA0u;

constexpr u32 kDtorAddr = 0x00360474u;
constexpr u32 kDsoHandleAddr = 0x00100000u;

inline void ui_func_002c3b00(void* obj) {
    reinterpret_cast<void (*)(void*)>(0x002C3B00u)(obj);
}

inline void aeabi_atexit(void* obj, void* dtor, void* dso_handle) {
    reinterpret_cast<void (*)(void*, void*, void*)>(0x00225E4Cu)(
        obj, dtor, dso_handle);
}

} // namespace

extern "C" void h18_003ec954_candidate() {
    auto* const mutex_obj =
        reinterpret_cast<u32*>(static_cast<std::uintptr_t>(kMutexObjAddr));
    *mutex_obj = 0u;
    ui_func_002c3b00(mutex_obj);

    *reinterpret_cast<u32*>(static_cast<std::uintptr_t>(kStateWord0Addr)) = 0u;

    *reinterpret_cast<u32*>(static_cast<std::uintptr_t>(kStateWord2Addr)) = 0u;
    *reinterpret_cast<u8*>(static_cast<std::uintptr_t>(kStateFlagAddr)) = 1u;

    auto* const atexit_obj =
        reinterpret_cast<u32*>(static_cast<std::uintptr_t>(kStateWord1Addr));
    *atexit_obj = 0u;
    aeabi_atexit(
        atexit_obj,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(kDtorAddr)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(kDsoHandleAddr)));
}
