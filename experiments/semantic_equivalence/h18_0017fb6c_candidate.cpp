#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct MobiclipArenaSpec {
    u32 arena_addr;
    u32 size;
    u32 align;
};

struct MobiclipCallbackSpec {
    u32 register_fn_addr;
    u32 arg0;
    u32 arg1;
};

constexpr u32 kMobiclipControlFlagAddr = 0x0044D020u;
constexpr u32 kMobiclipAudioBufferAddr = 0x004C3A38u;

constexpr MobiclipArenaSpec kArenaSpecs[] = {
    {0x004C3828u, 0x240000u, 0x100u},
    {0x004C3880u, 0x080000u, 0x100u},
    {0x004C39E0u, 0x400000u, 0x100u},
    {0x004C38D8u, 0x100000u, 0u},
    {0x004C3930u, 0x008000u, 0u},
    {0x004C3988u, 0x090000u, 0u},
};

constexpr MobiclipCallbackSpec kCallbackSpecs[] = {
    {0x003F61F0u, 0x001C2A14u, 0x001A0E50u},
    {0x003F674Cu, 0x00203B64u, 0x001DF7B0u},
    {0x003F6318u, 0x001FFAA8u, 0x001DBB34u},
    {0x003F5A3Cu, 0x001FFAA8u, 0x001DBB34u},
    {0x003F5E08u, 0x001FFAA8u, 0x001DBB34u},
    {0x003F6C40u, 0x001A0E70u, 0x0018BF34u},
};

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void AsdMemBlock_Init(void* arena, void* mem, u32 size, u32 align) {
    reinterpret_cast<void (*)(void*, void*, u32, u32)>(0x002C3B1Cu)(
        arena, mem, size, align);
}

inline void RegisterCallbackPair(u32 fn_addr, u32 arg0, u32 arg1) {
    reinterpret_cast<void (*)(void*, void*)>(static_cast<std::uintptr_t>(fn_addr))(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(arg0)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(arg1)));
}

inline void nn_sdk_func_00351b7c() {
    reinterpret_cast<void (*)()>(0x00351B7Cu)();
}

inline u32 helper_S4AudioDevice_func_0034e64c(
    void* device, u32 count, void* data, u32 size) {
    return reinterpret_cast<u32 (*)(void*, u32, void*, u32)>(0x0034E64Cu)(
        device, count, data, size);
}

} // namespace

extern "C" u32 h18_0017fb6c_candidate() {
    for (std::size_t i = 0; i < sizeof(kArenaSpecs) / sizeof(kArenaSpecs[0]); ++i) {
        const MobiclipArenaSpec& spec = kArenaSpecs[i];
        void* const mem = AsdMem_AllocAlign(0x10000u, 0x100u, 0u, spec.size, 1u);
        AsdMemBlock_Init(
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(spec.arena_addr)),
            mem,
            spec.size,
            spec.align);
    }

    *reinterpret_cast<u8*>(static_cast<std::uintptr_t>(kMobiclipControlFlagAddr)) = 0u;

    for (std::size_t i = 0; i < sizeof(kCallbackSpecs) / sizeof(kCallbackSpecs[0]); ++i) {
        const MobiclipCallbackSpec& cb = kCallbackSpecs[i];
        RegisterCallbackPair(cb.register_fn_addr, cb.arg0, cb.arg1);
    }

    nn_sdk_func_00351b7c();

    return helper_S4AudioDevice_func_0034e64c(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(kMobiclipAudioBufferAddr)),
        1u,
        nullptr,
        0u);
}
