#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct AtbcChunkHeader {
    u8 signature[8]; // +0x00..+0x08 ("EPLSIGN\0")
    s32 next_offset; // +0x08
    u32 pad_0c;      // +0x0C
};
static_assert(offsetof(AtbcChunkHeader, next_offset) == 0x08);
static_assert(sizeof(AtbcChunkHeader) == 0x10);

struct AtbcEplEntry {
    u16 begin;       // +0x00
    u16 end;         // +0x02
    u8 pad_04[0x08]; // +0x04..+0x0C
    u32 flags;       // +0x0C
    s32 filter;      // +0x10
    u8 payload[1];   // +0x14 (variable-length EPL payload passed to EffParts_Create)
};
static_assert(offsetof(AtbcEplEntry, begin) == 0x00);
static_assert(offsetof(AtbcEplEntry, end) == 0x02);
static_assert(offsetof(AtbcEplEntry, flags) == 0x0C);
static_assert(offsetof(AtbcEplEntry, filter) == 0x10);
static_assert(offsetof(AtbcEplEntry, payload) == 0x14);

struct EffectPartSlot {
    u32 flags;  // +0x00
    u32 key;    // +0x04 (32-bit zero-extended u16; original uses str r4, [r5, #4])
    void* part; // +0x08
};
static_assert(offsetof(EffectPartSlot, flags) == 0x00);
static_assert(offsetof(EffectPartSlot, key) == 0x04);
static_assert(offsetof(EffectPartSlot, part) == 0x08);
static_assert(sizeof(EffectPartSlot) == 0x0C);

struct AsdModelWork {
    u8 pad_00[0x94];              // +0x00..+0x94
    s32 atbc_chunk_count;         // +0x94
    u8 pad_98[0x08];              // +0x98..+0xA0
    s32 effect_part_count;        // +0xA0
    EffectPartSlot* effect_parts; // +0xA4
};
static_assert(offsetof(AsdModelWork, atbc_chunk_count) == 0x94);
static_assert(offsetof(AsdModelWork, effect_part_count) == 0xA0);
static_assert(offsetof(AsdModelWork, effect_parts) == 0xA4);

// 0x002C1A48 (Thumb): memcmp(lhs, rhs, len) -> 0 on match.
inline s32 MemCmp_Thumb(const void* lhs, const void* rhs, u32 len) {
    return reinterpret_cast<s32 (*)(const void*, const void*, u32)>(0x002C1A49u)(
        lhs, rhs, len);
}

// 0x002BD610 (ARM): CopyBytes(src, dst, len) -> forwards to memcpy(dst, src, len).
inline void CopyBytes_SrcDst(const void* src, void* dst, u32 len) {
    reinterpret_cast<void (*)(const void*, void*, u32)>(0x002BD610u)(src, dst, len);
}

// 0x002C4B84 (ARM): AsdMem_Alloc(a0, a1, a2, size, flag)
inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

// 0x002A51DC (ARM): EffParts_Create(payload)
inline void* EffParts_Create(void* payload) {
    return reinterpret_cast<void* (*)(void*)>(0x002A51DCu)(payload);
}

inline AtbcEplEntry* FindEplEntry(const void* atbc, s32 index) {
    const u8* cursor = static_cast<const u8*>(atbc);
    if (MemCmp_Thumb(cursor, "ATBC", 4u) != 0) {
        return nullptr;
    }

    const s32 table_count = *reinterpret_cast<const s32*>(cursor + 0x08);
    if (table_count <= 0 || index >= table_count) {
        return nullptr;
    }

    const s32 first_offset = *reinterpret_cast<const s32*>(cursor + 0x10);
    cursor += first_offset;

    for (s32 j = 0;; ++j) {
        if (MemCmp_Thumb(cursor, "EPLSIGN", 7u) != 0) {
            return nullptr;
        }

        AtbcChunkHeader header;
        CopyBytes_SrcDst(cursor, &header, sizeof(header));
        if (index == j) {
            return const_cast<AtbcEplEntry*>(
                reinterpret_cast<const AtbcEplEntry*>(cursor + 0x10));
        }
        cursor += header.next_offset;
    }
}

} // namespace

extern "C" void h18_0014ece0_candidate(AsdModelWork* model, const void* atbc, s32 filter) {
    model->effect_part_count = 0;

    s32 key_count = 0;
    for (s32 i = 0; i < model->atbc_chunk_count; ++i) {
        AtbcEplEntry* const entry = FindEplEntry(atbc, i);
        if ((entry->flags & 1u) != 0u) {
            continue;
        }
        if (entry->filter != filter) {
            continue;
        }
        const s32 begin = static_cast<s32>(entry->begin);
        const s32 end = static_cast<s32>(entry->end);
        key_count = (end - begin) + key_count + 1;
    }

    model->effect_part_count = key_count;
    if (key_count == 0) {
        model->effect_parts = nullptr;
        return;
    }

    EffectPartSlot* const keys = static_cast<EffectPartSlot*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, static_cast<u32>(key_count) * sizeof(EffectPartSlot), 1u));
    model->effect_parts = keys;

    s32 out = 0;
    for (s32 i = 0; i < model->atbc_chunk_count; ++i) {
        AtbcEplEntry* const entry = FindEplEntry(atbc, i);
        void* const payload = entry != nullptr ? static_cast<void*>(entry->payload) : nullptr;
        if ((entry->flags & 1u) != 0u) {
            continue;
        }
        if (entry->filter != filter) {
            continue;
        }

        s32 key = static_cast<s32>(entry->begin);
        if (static_cast<s32>(entry->end) < key) {
            continue;
        }
        do {
            EffectPartSlot* const slot = &model->effect_parts[out];
            void* const part = EffParts_Create(payload);
            slot->key = static_cast<u32>(key);
            slot->part = part;
            slot->flags = entry->flags;
            ++key;
            ++out;
        } while (static_cast<s32>(entry->end) >= key);
    }
}
