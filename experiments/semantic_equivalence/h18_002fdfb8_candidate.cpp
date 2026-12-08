#include <cstddef>
#include "types.h"

namespace {

struct Npc2dSpriteView {
    u32 field_00;   // +0x00
    u32 field_04;   // +0x04
    u32 field_08;   // +0x08
    u32 field_0c;   // +0x0C
    s32 field_10;   // +0x10
    s32 field_14;   // +0x14
    f32 field_18;   // +0x18
    f32 field_1c;   // +0x1C
    f32 field_20;   // +0x20
    f32 field_24;   // +0x24
    f32 field_28;   // +0x28
    u8 pad_2c[0x10];
    u32 field_3c;   // +0x3C
    u32 field_40;   // +0x40
    u8 pad_44[0x54];
};

static_assert(offsetof(Npc2dSpriteView, field_00) == 0x00);
static_assert(offsetof(Npc2dSpriteView, field_04) == 0x04);
static_assert(offsetof(Npc2dSpriteView, field_0c) == 0x0C);
static_assert(offsetof(Npc2dSpriteView, field_10) == 0x10);
static_assert(offsetof(Npc2dSpriteView, field_14) == 0x14);
static_assert(offsetof(Npc2dSpriteView, field_18) == 0x18);
static_assert(offsetof(Npc2dSpriteView, field_20) == 0x20);
static_assert(offsetof(Npc2dSpriteView, field_24) == 0x24);
static_assert(offsetof(Npc2dSpriteView, field_28) == 0x28);
static_assert(offsetof(Npc2dSpriteView, field_3c) == 0x3C);
static_assert(offsetof(Npc2dSpriteView, field_40) == 0x40);
static_assert(sizeof(Npc2dSpriteView) == 0x98);

constexpr u32 kCampMessageBundlePtrAddr = 0x00433158u;
constexpr u32 kWidgetCb0Addr = 0x001DFB60u;
constexpr u32 kWidgetCb1Addr = 0x002DB8C4u;

inline void* AsdMem_Alloc(u32 align_a, u32 align_b, u32 flags, u32 size, u32 count) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        align_a, align_b, flags, size, count);
}

inline void AsdMem_Zero(void* dst, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(dst, size);
}

inline const void* Tbb_GetGlobalSubTable(u32 a, u32 b) {
    return reinterpret_cast<const void* (*)(u32, u32)>(0x002C0EC4u)(a, b);
}

inline const void* Tbb_GetPayloadData(const void* table) {
    return reinterpret_cast<const void* (*)(const void*)>(0x002C0E9Cu)(table);
}

inline u32 Tbb_GetRowCount(const void* table) {
    return reinterpret_cast<u32 (*)(const void*)>(0x002C0E4Cu)(table);
}

inline u32 AsdScene_LoadMode() {
    return reinterpret_cast<u32 (*)()>(0x002C1F28u)();
}

inline u32 AsdRow_Has(void* bundle, u32 key0, u32 key1, u32 flag) {
    return reinterpret_cast<u32 (*)(void*, u32, u32, u32)>(0x002AEC20u)(
        bundle, key0, key1, flag);
}

inline void AsdRow_Request(void* bundle, u32 key0, u32 key1, u32 flags) {
    reinterpret_cast<void (*)(void*, u32, u32, u32)>(0x002AEB78u)(
        bundle, key0, key1, flags);
}

inline void AsdRow_LoadNow(u32 key0, u32 key1) {
    reinterpret_cast<void (*)(u32, u32)>(0x002C5AB8u)(key0, key1);
}

inline void* AsdUi_Create(
    const char* name,
    u32 id,
    u32 a2,
    u32 a3,
    const void* cb0,
    const void* cb1,
    void* obj) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, const void*, const void*, void*)>(0x002C5978u)(
        name, id, a2, a3, cb0, cb1, obj);
}

}  // namespace

extern "C" void* h18_002fdfb8_candidate(u32 row_index) {
    auto* sprite = static_cast<Npc2dSpriteView*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, 0x98u, 1u));
    AsdMem_Zero(sprite, 0x98u);

    sprite->field_20 = 1.0f;
    sprite->field_24 = 1.0f;
    sprite->field_28 = 0.0f;
    sprite->field_04 = 4u;
    sprite->field_00 = 0u;
    sprite->field_3c = 2u;

    const void* table = Tbb_GetGlobalSubTable(0x1Au, 0u);
    const void* payload = Tbb_GetPayloadData(table);
    (void)Tbb_GetRowCount(table);

    const s16* row = reinterpret_cast<const s16*>(
        static_cast<const u8*>(payload) + (row_index - 1u) * 2u);
    sprite->field_14 = -8;
    sprite->field_40 = static_cast<u32>(static_cast<s32>(*row));
    sprite->field_10 = -0x38;

    if (AsdScene_LoadMode() != 0u) {
        sprite->field_0c = 1u;
    } else {
        sprite->field_0c = 0u;
        void* bundle = *reinterpret_cast<void* const*>(kCampMessageBundlePtrAddr);
        if (AsdRow_Has(bundle, sprite->field_3c, sprite->field_40, 1u) != 0u) {
            AsdRow_Request(bundle, sprite->field_3c, sprite->field_40, 0x10000u);
        } else {
            AsdRow_LoadNow(sprite->field_3c, sprite->field_40);
        }
    }

    sprite->field_18 = 0.33f;

    return AsdUi_Create(
        "EVE_2dTex",
        2u,
        0u,
        0u,
        reinterpret_cast<const void*>(kWidgetCb0Addr),
        reinterpret_cast<const void*>(kWidgetCb1Addr),
        sprite);
}
