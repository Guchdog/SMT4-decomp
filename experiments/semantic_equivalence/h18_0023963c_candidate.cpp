#include "types.h"
#include <cstddef>

namespace {

struct LookupKey {
    u8 raw[8];
};
static_assert(sizeof(LookupKey) == 8);

struct ContainerItem {
    u8 pad_00[0x20]; // +0x00..+0x20
    u8 key_20[8];    // +0x20
};
static_assert(offsetof(ContainerItem, key_20) == 0x20);

struct IndexedContainer {
    u8 pad_00[0x210];            // +0x000..+0x210
    u32 count_210;               // +0x210
    u8 pad_214[0x08];            // +0x214..+0x21C
    ContainerItem* items_21c[1]; // +0x21C
    u8 pad_220[0x1A0];           // +0x220..+0x3C0
    u32 count_3c0;               // +0x3C0
    u8 pad_3c4[0x08];            // +0x3C4..+0x3CC
    ContainerItem* items_3cc[1]; // +0x3CC
    u8 pad_3d0[0x190];           // +0x3D0..+0x560
    u32 count_560;               // +0x560
    LookupKey keys_564[1];       // +0x564 (stride 8)
};
static_assert(offsetof(IndexedContainer, count_210) == 0x210);
static_assert(offsetof(IndexedContainer, items_21c) == 0x21C);
static_assert(offsetof(IndexedContainer, count_3c0) == 0x3C0);
static_assert(offsetof(IndexedContainer, items_3cc) == 0x3CC);
static_assert(offsetof(IndexedContainer, count_560) == 0x560);
static_assert(offsetof(IndexedContainer, keys_564) == 0x564);

inline const void* ui_func_00238e18(LookupKey* out_key, const LookupKey* src_key) {
    return reinterpret_cast<const void* (*)(LookupKey*, const LookupKey*)>(0x00238E18u)(
        out_key, src_key);
}

inline s32 engine_func_003e0dbc(const void* lhs_key, const void* rhs_key) {
    return reinterpret_cast<s32 (*)(const void*, const void*)>(0x003E0DBCu)(
        lhs_key, rhs_key);
}

} // namespace

extern "C" ContainerItem* h18_0023963c_candidate(
    IndexedContainer* self, s32 which, u32 index) {
    if (which == 0) {
        if (index < self->count_210) {
            return self->items_21c[index];
        }
        return nullptr;
    }

    if (index >= self->count_3c0) {
        return nullptr;
    }

    if (self->count_560 != self->count_3c0) {
        return self->items_3cc[index];
    }

    LookupKey key_buf;
    const void* const key = ui_func_00238e18(&key_buf, &self->keys_564[index]);
    for (u32 i = 0; i < self->count_3c0; ++i) {
        ContainerItem* const item = self->items_3cc[i];
        if (engine_func_003e0dbc(key, item->key_20) != 0) {
            return item;
        }
    }

    return nullptr;
}
