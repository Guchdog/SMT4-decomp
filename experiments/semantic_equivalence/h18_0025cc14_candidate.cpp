#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct EffPartsBuffer {
    u8 pad_00[0x1C];   // +0x00..+0x1C
    u16 tag;           // +0x1C
    u16 pad_1e;        // +0x1E..+0x20
    void* data;        // +0x20
    s32 size;          // +0x24
    void* owned_buf;   // +0x28
};
static_assert(offsetof(EffPartsBuffer, tag) == 0x1C);
static_assert(offsetof(EffPartsBuffer, data) == 0x20);
static_assert(offsetof(EffPartsBuffer, size) == 0x24);
static_assert(offsetof(EffPartsBuffer, owned_buf) == 0x28);
static_assert(sizeof(EffPartsBuffer) == 0x2C);

inline void AsdMem_Free(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(ptr);
}

inline void* AsdMem_AllocAligned(
    u32 a0, u32 a1, u32 a2, u32 size, u32 align, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32, u32)>(0x002C34A4u)(
        a0, a1, a2, size, align, flag);
}

inline void* MemCpy(void* dst, const void* src, u32 size) {
    return reinterpret_cast<void* (*)(void*, const void*, u32)>(0x002C5FF4u)(
        dst, src, size);
}

} // namespace

extern "C" void h18_0025cc14_candidate(
    EffPartsBuffer* self, const void* src, s32 size, u16 tag) {
    if (self->owned_buf != nullptr) {
        AsdMem_Free(self->owned_buf);
        self->data = nullptr;
        self->size = 0;
        self->owned_buf = nullptr;
    }

    if (src == nullptr || size <= 0) {
        return;
    }

    void* const buf = AsdMem_AllocAligned(
        0x10000u, 0x100u, 0u, static_cast<u32>(size), 0x10u, 1u);
    self->tag = tag;
    self->owned_buf = buf;
    self->data = buf;
    self->size = size;
    MemCpy(buf, src, static_cast<u32>(size));
}
