#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct AtbcHeader {
    char magic[4];    // +0x00 "ATBC"
    u32 pad_04;       // +0x04
    s32 chunk_count;  // +0x08
    u32 pad_0c;       // +0x0C
    u32 table_offset; // +0x10
};
static_assert(offsetof(AtbcHeader, chunk_count) == 0x08);
static_assert(offsetof(AtbcHeader, table_offset) == 0x10);

struct EplSignHeader {
    char magic[8];  // +0x00 "EPLSIGN\0" (7-byte compare)
    u32 next_delta; // +0x08 offset to next EPLSIGN header
    u32 pad_0c;     // +0x0C
};
static_assert(offsetof(EplSignHeader, next_delta) == 0x08);
static_assert(sizeof(EplSignHeader) == 0x10);

struct EplSignEntry {
    u16 begin; // +0x00
    u16 end;   // +0x02
    u8 pad_04[0x08];
    u32 flags; // +0x0C
    u8 pad_10[0x04];
    u8 payload[1]; // +0x14
};
static_assert(offsetof(EplSignEntry, begin) == 0x00);
static_assert(offsetof(EplSignEntry, end) == 0x02);
static_assert(offsetof(EplSignEntry, flags) == 0x0C);
static_assert(offsetof(EplSignEntry, payload) == 0x14);

struct AtbcKeySlot {
    u32 flags;  // +0x00
    u32 key;    // +0x04 (32-bit store in original: str r4, [r5, #4])
    void* part; // +0x08
};
static_assert(offsetof(AtbcKeySlot, flags) == 0x00);
static_assert(offsetof(AtbcKeySlot, key) == 0x04);
static_assert(offsetof(AtbcKeySlot, part) == 0x08);
static_assert(sizeof(AtbcKeySlot) == 0x0C);

struct AsdModelWork {
    u8 pad_00[0x94];       // +0x00..+0x94
    s32 atbc_chunk_count;  // +0x94
    s32 atbc_key_count;    // +0x98
    AtbcKeySlot* atbc_keys; // +0x9C
};
static_assert(offsetof(AsdModelWork, atbc_chunk_count) == 0x94);
static_assert(offsetof(AsdModelWork, atbc_key_count) == 0x98);
static_assert(offsetof(AsdModelWork, atbc_keys) == 0x9C);

// 0x002C1A48 is Thumb; set bit 0 for ARM->Thumb interworking.
inline s32 AsdMem_Compare(const void* a, const void* b, u32 size) {
    return reinterpret_cast<s32 (*)(const void*, const void*, u32)>(0x002C1A49u)(a, b, size);
}

// 0x002BD610 is ARM copy helper with (src, dst, size) argument order.
inline void AsdMem_CopyFrom(const void* src, void* dst, u32 size) {
    reinterpret_cast<void (*)(const void*, void*, u32)>(0x002BD610u)(src, dst, size);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void* EffParts_Create(void* payload) {
    return reinterpret_cast<void* (*)(void*)>(0x002A51DCu)(payload);
}

inline const EplSignEntry* FindEplEntry(const u8* atbc, s32 target_index) {
    if (AsdMem_Compare(atbc, "ATBC", 4u) != 0) {
        return nullptr;
    }
    const auto* header = reinterpret_cast<const AtbcHeader*>(atbc);
    const s32 table_count = header->chunk_count;
    if (table_count <= 0 || table_count <= target_index) {
        return nullptr;
    }
    const u8* cursor = atbc + header->table_offset;
    for (s32 idx = 0;; ++idx) {
        if (AsdMem_Compare(cursor, "EPLSIGN", 7u) != 0) {
            return nullptr;
        }
        EplSignHeader chunk_hdr{};
        AsdMem_CopyFrom(cursor, &chunk_hdr, sizeof(EplSignHeader));
        const auto* entry = reinterpret_cast<const EplSignEntry*>(cursor + sizeof(EplSignHeader));
        if (idx == target_index) {
            return entry;
        }
        cursor += chunk_hdr.next_delta;
    }
}

} // namespace

extern "C" void h18_0014515c_candidate(AsdModelWork* model, const u8* atbc) {
    s32 chunk_count = 0;
    if (AsdMem_Compare(atbc, "ATBC", 4u) == 0) {
        chunk_count = reinterpret_cast<const AtbcHeader*>(atbc)->chunk_count;
    }

    model->atbc_chunk_count = chunk_count;
    model->atbc_key_count = 0;

    s32 key_count = 0;
    for (s32 i = 0; i < chunk_count; ++i) {
        const EplSignEntry* entry = FindEplEntry(atbc, i);
        if (entry == nullptr) {
            continue;
        }
        if ((entry->flags & 1u) == 0u) {
            continue;
        }
        const s32 span = static_cast<s32>(entry->end) - static_cast<s32>(entry->begin);
        key_count += span + 1;
    }

    model->atbc_key_count = key_count;
    if (key_count == 0) {
        model->atbc_keys = nullptr;
        return;
    }

    auto* keys = static_cast<AtbcKeySlot*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, static_cast<u32>(key_count) * sizeof(AtbcKeySlot), 1u));
    model->atbc_keys = keys;

    s32 out_idx = 0;
    for (s32 i = 0; i < model->atbc_chunk_count; ++i) {
        const EplSignEntry* entry = FindEplEntry(atbc, i);
        if (entry == nullptr) {
            continue;
        }
        if ((entry->flags & 1u) == 0u) {
            continue;
        }
        void* payload = const_cast<u8*>(entry->payload);
        const s32 end = static_cast<s32>(entry->end);
        for (s32 key = static_cast<s32>(entry->begin); key <= end; ++key) {
            AtbcKeySlot* slot = &keys[out_idx];
            slot->part = EffParts_Create(payload);
            slot->key = static_cast<u32>(key);
            slot->flags = entry->flags;
            ++out_idx;
        }
    }
}
