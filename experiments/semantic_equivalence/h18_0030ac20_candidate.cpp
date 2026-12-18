#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct BustupTexWork {
    u32 request_id;    // +0x00
    const u8* row;     // +0x04
    u8 pad_08[0x04];   // +0x08..+0x0C
    void* row_data;    // +0x0C
    u32 key;           // +0x10
    s32 sub;           // +0x14
    s32 field_18;      // +0x18
    f32 field_1c;      // +0x1C
    f32 field_20;      // +0x20
    u8 pad_24[0x04];   // +0x24..+0x28
    f32 field_28;      // +0x28
    f32 field_2c;      // +0x2C
    u8 field_30;       // +0x30
    u8 field_31;       // +0x31
    u8 pad_32[0x4A];   // +0x32..+0x7C
    u8 field_7c;       // +0x7C
    u8 pad_7d[0x07];   // +0x7D..+0x84
    s32 field_84;      // +0x84
    u8 pad_88[0x08];   // +0x88..+0x90
};
static_assert(offsetof(BustupTexWork, request_id) == 0x00);
static_assert(offsetof(BustupTexWork, row) == 0x04);
static_assert(offsetof(BustupTexWork, row_data) == 0x0C);
static_assert(offsetof(BustupTexWork, key) == 0x10);
static_assert(offsetof(BustupTexWork, sub) == 0x14);
static_assert(offsetof(BustupTexWork, field_18) == 0x18);
static_assert(offsetof(BustupTexWork, field_1c) == 0x1C);
static_assert(offsetof(BustupTexWork, field_20) == 0x20);
static_assert(offsetof(BustupTexWork, field_28) == 0x28);
static_assert(offsetof(BustupTexWork, field_2c) == 0x2C);
static_assert(offsetof(BustupTexWork, field_30) == 0x30);
static_assert(offsetof(BustupTexWork, field_31) == 0x31);
static_assert(offsetof(BustupTexWork, field_7c) == 0x7C);
static_assert(offsetof(BustupTexWork, field_84) == 0x84);
static_assert(sizeof(BustupTexWork) == 0x90);

constexpr u32 kEventBitBustupTexGate = 0x522u;
constexpr u32 kCampMessageBundlePtrAddr = 0x00433158u;
constexpr u32 kBustupTexCalcCb = 0x001CE3A4u;
constexpr u32 kBustupTexDrawCb = 0x002CFABCu;
constexpr u32 kDefaultRowKey = 0x20u;
constexpr u32 kRowRequestFlags = 0x00010000u;
constexpr f32 kDefaultScale = 25.0f;

inline s32 Flag_CheckEventBit(u32 bit) {
    return reinterpret_cast<s32 (*)(u32)>(0x002C0BA8u)(bit);
}

inline const u8* AsdTable_FindNpcRow(u32 request_id) {
    return reinterpret_cast<const u8* (*)(u32)>(0x00245B44u)(request_id);
}

inline void* AsdTable_GetRowEntry(const u8* row, u32 index) {
    return reinterpret_cast<void* (*)(const u8*, u32)>(0x002AEF6Cu)(row, index);
}

inline void* AsdMem_Alloc(u32 align0, u32 align1, u32 flag0, u32 size, u32 flag1) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        align0, align1, flag0, size, flag1);
}

inline void AsdMem_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(ptr, size);
}

inline s32 AsdScene_LoadMode() {
    return reinterpret_cast<s32 (*)()>(0x002C1F28u)();
}

inline s32 AsdRow_Has(void* bundle, u32 key, s32 sub, u32 flag) {
    return reinterpret_cast<s32 (*)(void*, u32, s32, u32)>(0x002AEC20u)(
        bundle, key, sub, flag);
}

inline void* AsdRow_Request(void* bundle, u32 key, s32 sub, u32 flags) {
    return reinterpret_cast<void* (*)(void*, u32, s32, u32)>(0x002AEB78u)(
        bundle, key, sub, flags);
}

inline void* AsdRow_LoadNow(u32 key, s32 sub) {
    return reinterpret_cast<void* (*)(u32, s32)>(0x002C5AB8u)(key, sub);
}

inline void* AsdTask_CreateCalc(
    const char* name,
    u32 prio,
    u32 a2,
    u32 a3,
    u32 calc_cb,
    u32 draw_cb,
    BustupTexWork* work) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, BustupTexWork*)>(0x002C5978u)(
        name, prio, a2, a3, calc_cb, draw_cb, work);
}

} // namespace

extern "C" void h18_0030ac20_candidate(u32 request_id, u32 mode) {
    if (Flag_CheckEventBit(kEventBitBustupTexGate) != 0) {
        const u8* const gate_row = AsdTable_FindNpcRow(request_id);
        if (AsdTable_GetRowEntry(gate_row, 1u) == nullptr) {
            return;
        }
    }

    auto* const work = static_cast<BustupTexWork*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(BustupTexWork), 1u));
    AsdMem_Zero(work, sizeof(BustupTexWork));

    work->request_id = request_id;
    work->field_84 = -1;
    work->field_18 = -1;

    const u8* const row = AsdTable_FindNpcRow(request_id);
    work->row = row;

    if (mode == 0u) {
        work->key = kDefaultRowKey;
        work->sub = -1;
        volatile u8 unused_row_byte = row[0x2B];
        (void)unused_row_byte;
        work->field_1c = kDefaultScale;
        work->field_20 = kDefaultScale;
    }

    if (AsdScene_LoadMode() != 0) {
        work->field_7c = 1u;
    } else {
        if (work->sub != -1) {
            auto** const bundle_slot = reinterpret_cast<void**>(
                static_cast<std::uintptr_t>(kCampMessageBundlePtrAddr));
            if (AsdRow_Has(*bundle_slot, work->key, work->sub, 1u) != 0) {
                work->row_data = AsdRow_Request(
                    *bundle_slot, work->key, work->sub, kRowRequestFlags);
            } else {
                work->row_data = AsdRow_LoadNow(work->key, work->sub);
            }
        }
        work->field_7c = 0u;
    }

    work->field_28 = 0.0f;
    work->field_2c = 1.0f;
    work->field_30 = 0u;
    work->field_31 = 1u;

    AsdTask_CreateCalc(
        "EVE_BustupTex", 2u, 0u, 0u, kBustupTexCalcCb, kBustupTexDrawCb, work);
}
