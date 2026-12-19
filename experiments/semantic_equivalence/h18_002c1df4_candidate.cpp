#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;

constexpr u32 kSoundSystemAddr = 0x004E1F68u;
constexpr u32 kSlotCount = 4u;

constexpr u32 kAddrAlloc = 0x002C54F0u;
constexpr u32 kAddrInitBuf = 0x00121A98u;
constexpr u32 kAddrFinalize = 0x00121B50u;

using FnAlloc = void* (*)(u32 heap, u32 align, u32 flags, u32 size, u32 mode);
using FnInitBuf = void (*)(void* slot, void* mem, u32 size);
using FnFinalize = u32 (*)(void* slot);

struct SoundSlot {
    u8 pad_00[0x10]; // +0x00..+0x0F
    u32 handle;      // +0x10 (offset +0x4CC in SoundSystem for slot 0)
    u8 pad_14[0x2C]; // +0x14..+0x3F
    void* mem;       // +0x40
    u32 field_44;    // +0x44
    u32 field_48;    // +0x48
    u8 slot_index;   // +0x4C
    u8 pad_4d[0x03]; // +0x4D..+0x4F
};
static_assert(sizeof(SoundSlot) == 0x50u, "SoundSlot size");
static_assert(offsetof(SoundSlot, handle) == 0x10u, "handle offset");
static_assert(offsetof(SoundSlot, mem) == 0x40u, "mem offset");
static_assert(offsetof(SoundSlot, field_44) == 0x44u, "field_44 offset");
static_assert(offsetof(SoundSlot, field_48) == 0x48u, "field_48 offset");
static_assert(offsetof(SoundSlot, slot_index) == 0x4Cu, "slot_index offset");

struct SoundSystem {
    u8 pad_0000[0x04BC];          // +0x0000..+0x04BB
    SoundSlot slots[kSlotCount];  // +0x04BC..+0x05FB
    u8 pad_05fc[0x0C08];          // +0x05FC..+0x1203
    SoundSlot* active_slot;       // +0x1204
};
static_assert(offsetof(SoundSystem, slots) == 0x04BCu, "slots offset");
static_assert(offsetof(SoundSystem, active_slot) == 0x1204u, "active_slot offset");

} // namespace

extern "C" u32 h18_002c1df4_candidate(u32 slot_idx, u32 alloc_size) {
    if (slot_idx >= kSlotCount) {
        return 0u;
    }

    auto* const sys = reinterpret_cast<SoundSystem*>(kSoundSystemAddr);
    SoundSlot* const slot = &sys->slots[slot_idx];
    if (slot->handle != 0u) {
        return 0u;
    }

    void* const mem = reinterpret_cast<FnAlloc>(kAddrAlloc)(0x10000u, 0x100u, 0u, alloc_size, 1u);
    slot->mem = mem;
    reinterpret_cast<FnInitBuf>(kAddrInitBuf)(slot, mem, alloc_size);
    slot->field_48 = 0x40u;
    slot->field_44 = reinterpret_cast<FnFinalize>(kAddrFinalize)(slot);

    for (u32 i = 0u; i < kSlotCount; ++i) {
        if (sys->slots[i].handle != 0u) {
            sys->active_slot = &sys->slots[i];
            sys->slots[i].slot_index = static_cast<u8>(i);
            break;
        }
    }

    return 1u;
}
