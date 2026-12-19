#include "types.h"
#include <cstddef>

namespace {

struct StaticLookupEntry {
    s16 id;          // +0x00
    u8 payload[0x20]; // +0x02..+0x22
};
static_assert(offsetof(StaticLookupEntry, id) == 0x00);
static_assert(offsetof(StaticLookupEntry, payload) == 0x02);
static_assert(sizeof(StaticLookupEntry) == 0x22);

struct DynamicLookupItem {
    u8 pad_00[0x20]; // +0x00..+0x20
    s16 id;          // +0x20
};
static_assert(offsetof(DynamicLookupItem, id) == 0x20);

struct FallbackHolder {
    u32 pad_00;     // +0x00
    void* fallback; // +0x04
};
static_assert(offsetof(FallbackHolder, fallback) == 0x04);

constexpr s32 kStaticTableCount = 999; // 0x3E7
constexpr s32 kStaticIdThreshold = 100;

inline StaticLookupEntry* GetStaticTable() {
    return reinterpret_cast<StaticLookupEntry*>(0x0044CE08u);
}

inline void* GetFallback() {
    return reinterpret_cast<FallbackHolder*>(0x0044CDF0u)->fallback;
}

inline s32 script_vm_func_0024f7e8() {
    return reinterpret_cast<s32 (*)()>(0x0024F7E8u)();
}

inline DynamicLookupItem* camp_func_0024f7a8(s32 index) {
    return reinterpret_cast<DynamicLookupItem* (*)(s32)>(0x0024F7A8u)(index);
}

} // namespace

extern "C" void* h18_0022cc38_candidate(void* unused, s32 target_id) {
    (void)unused;

    if (target_id >= kStaticIdThreshold) {
        StaticLookupEntry* const table = GetStaticTable();
        for (s32 i = 0; i < kStaticTableCount; ++i) {
            const s32 id = table[i].id;
            if (id == -1) {
                return GetFallback();
            }
            if (id == target_id) {
                return table[i].payload;
            }
        }
        return GetFallback();
    }

    for (s32 i = 0; i < script_vm_func_0024f7e8(); ++i) {
        DynamicLookupItem* const item = camp_func_0024f7a8(i);
        const s32 id = item->id;
        if (id == -1) {
            return GetFallback();
        }
        if (id == target_id) {
            return item;
        }
    }

    return GetFallback();
}
