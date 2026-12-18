#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct EffPartsBlob {
    u8 pad_00[0x0C]; // +0x00..+0x0C (untouched)
    u16 tag;         // +0x0C
    u8 pad_0e[0x02]; // +0x0E..+0x10 (untouched)
    void* data;      // +0x10
    s32 size;        // +0x14
    void* alloc;     // +0x18
};
static_assert(offsetof(EffPartsBlob, tag) == 0x0C);
static_assert(offsetof(EffPartsBlob, data) == 0x10);
static_assert(offsetof(EffPartsBlob, size) == 0x14);
static_assert(offsetof(EffPartsBlob, alloc) == 0x18);
static_assert(sizeof(EffPartsBlob) == 0x1C);

inline void AsdMem_Free(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(ptr);
}

inline void* AsdMem_AllocEffect(u32 a0, u32 a1, u32 a2, u32 size, u32 align, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32, u32)>(0x002C34A4u)(
        a0, a1, a2, size, align, flag);
}

inline void* AsdMem_Copy(void* dst, const void* src, u32 size) {
    return reinterpret_cast<void* (*)(void*, const void*, u32)>(0x002C5FF4u)(
        dst, src, size);
}

} // namespace

extern "C" void h18_0024972c_candidate(
    EffPartsBlob* self, const void* src, s32 size, u16 tag) {
    if (self->alloc != nullptr) {
        AsdMem_Free(self->alloc);
        self->data = nullptr;
        self->size = 0;
        self->alloc = nullptr;
    }

    if (src == nullptr || size <= 0) {
        return;
    }

    void* const buf = AsdMem_AllocEffect(
        0x10000u, 0x100u, 0u, static_cast<u32>(size), 0x10u, 1u);
    self->tag = tag;
    self->alloc = buf;
    self->data = buf;
    self->size = size;
    AsdMem_Copy(buf, src, static_cast<u32>(size));
}
