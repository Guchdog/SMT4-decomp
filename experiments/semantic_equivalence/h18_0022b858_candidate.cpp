#include "types.h"
#include <cstddef>

namespace {

struct ShopItemEntry {
    u8 pad_00[0x5A]; // +0x00..+0x5A
    u16 value_5a;    // +0x5A
};
static_assert(offsetof(ShopItemEntry, value_5a) == 0x5A);

struct ShopSlot {
    u8 raw[0x8C];
};
static_assert(sizeof(ShopSlot) == 0x8C);

struct ShopMenuWork {
    u8 pad_00[0xA8];         // +0x000..+0x0A8
    u8 sub_a8[0x488];        // +0x0A8..+0x530
    ShopItemEntry* items[8]; // +0x530..+0x550 (indexed by shop_func_002337a0)
    u8 pad_550[0xE1];        // +0x550..+0x631
    u8 flag_631;             // +0x631
    u8 flag_632;             // +0x632
    u8 pad_633[0x21];        // +0x633..+0x654
    ShopSlot slots[10];      // +0x654..+0xBCC (stride 0x8C)
    u8 pad_bcc[0x8C];        // +0xBCC..+0xC58
    u32 field_c58;           // +0xC58
    u32 field_c5c;           // +0xC5C
    u32 field_c60;           // +0xC60
    u32 field_c64;           // +0xC64
    u8 pad_c68[0x10];        // +0xC68..+0xC78
    u8 seen_flags[0x40];     // +0xC78..+0xCB8
    u32 field_cb8;           // +0xCB8
};
static_assert(offsetof(ShopMenuWork, sub_a8) == 0xA8);
static_assert(offsetof(ShopMenuWork, items) == 0x530);
static_assert(offsetof(ShopMenuWork, flag_631) == 0x631);
static_assert(offsetof(ShopMenuWork, flag_632) == 0x632);
static_assert(offsetof(ShopMenuWork, slots) == 0x654);
static_assert(offsetof(ShopMenuWork, field_c58) == 0xC58);
static_assert(offsetof(ShopMenuWork, field_c5c) == 0xC5C);
static_assert(offsetof(ShopMenuWork, field_c60) == 0xC60);
static_assert(offsetof(ShopMenuWork, field_c64) == 0xC64);
static_assert(offsetof(ShopMenuWork, seen_flags) == 0xC78);
static_assert(offsetof(ShopMenuWork, field_cb8) == 0xCB8);

inline void battle_func_002af854(void* slot, u32 a1, u32 a2) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x002AF854u)(slot, a1, a2);
}

inline void shop_func_002333d4(void* sub, u32 mode) {
    reinterpret_cast<void (*)(void*, u32)>(0x002333D4u)(sub, mode);
}

inline u32 shop_func_002337a0(ShopMenuWork* self) {
    return reinterpret_cast<u32 (*)(ShopMenuWork*)>(0x002337A0u)(self);
}

inline void camp_func_002a6214(u32 id) {
    reinterpret_cast<void (*)(u32)>(0x002A6214u)(id);
}

} // namespace

extern "C" void h18_0022b858_candidate(ShopMenuWork* self) {
    self->flag_631 = 0;
    self->flag_632 = 0;
    self->field_c58 = 0;
    self->field_c5c = 0;
    self->field_cb8 = 0;

    for (s32 i = 0; i < 10; ++i) {
        battle_func_002af854(&self->slots[i], 0, 0);
    }

    shop_func_002333d4(self->sub_a8, 0);
    shop_func_002333d4(self->sub_a8, 1);

    const u32 idx = shop_func_002337a0(self);
    const u32 val = static_cast<u32>(self->items[idx]->value_5a);
    const u32 val_p1 = val + 1u;
    const u32 val_p2 = val + 2u;

    self->field_c64 = val_p1;
    self->field_c60 = val_p2;

    if (self->seen_flags[val_p1] == 0) {
        camp_func_002a6214(0x2Au);
        self->seen_flags[val_p1] = 1;
    }
}
