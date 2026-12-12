#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct AsdSequenceEntry {
    u32 selector;  // +0x00
    u32 callback;  // +0x04
    u32 field_08;  // +0x08
};

struct AsdSequenceState {
    AsdSequenceEntry* table;  // +0x00
    u32 field_04;             // +0x04
    s32 current;              // +0x08
    u32 requested;            // +0x0C
    void* buffer;             // +0x10
    u32 buffer_size;          // +0x14
};

static_assert(sizeof(AsdSequenceEntry) == 0x0C);
static_assert(offsetof(AsdSequenceState, current) == 0x08);
static_assert(offsetof(AsdSequenceState, requested) == 0x0C);
static_assert(offsetof(AsdSequenceState, buffer) == 0x10);
static_assert(offsetof(AsdSequenceState, buffer_size) == 0x14);
static_assert(sizeof(AsdSequenceState) == 0x18);

constexpr u32 kAsdSequenceAddr = 0x004E3F4Cu;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void AsdMem_Copy(void* dst, const void* src, u32 size) {
    reinterpret_cast<void (*)(void*, const void*, u32)>(0x002C5FF4u)(dst, src, size);
}

} // namespace

extern "C" void h18_002c59b8_candidate(u32 index, const void* data, u32 size) {
    auto* const state =
        reinterpret_cast<AsdSequenceState*>(static_cast<std::uintptr_t>(kAsdSequenceAddr));
    if (state->table[index].selector == 0u) {
        return;
    }

    state->requested = index;
    if (data != nullptr) {
        void* const buf = AsdMem_Alloc(0x100u, 0x100u, 0u, size, 1u);
        state->buffer = buf;
        state->buffer_size = size;
        AsdMem_Copy(buf, data, size);
    } else {
        state->buffer = nullptr;
        state->buffer_size = 0u;
    }

    if (state->current >= 0) {
        reinterpret_cast<void (*)()>(state->table[state->current].callback)();
    }
}
