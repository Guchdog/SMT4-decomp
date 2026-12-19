#include "types.h"
#include <cstddef>

namespace {

struct KeyBuffer {
    const u16* data; // +0x00
};
static_assert(offsetof(KeyBuffer, data) == 0x00);

struct PatternNode {
    u8 pad_00[0x04];   // +0x00..+0x04
    PatternNode* next; // +0x04
    u8 pad_08[0x02];   // +0x08..+0x0A
    u16 key;           // +0x0A
};
static_assert(offsetof(PatternNode, next) == 0x04);
static_assert(offsetof(PatternNode, key) == 0x0A);

struct AltKeyEntry {
    u16 pad_00; // +0x00
    u16 alt0;   // +0x02
    u16 alt1;   // +0x04
    u16 alt2;   // +0x06
};
static_assert(offsetof(AltKeyEntry, alt0) == 0x02);
static_assert(offsetof(AltKeyEntry, alt1) == 0x04);
static_assert(offsetof(AltKeyEntry, alt2) == 0x06);

inline const AltKeyEntry* LookupAltKeys(u16 key) {
    return reinterpret_cast<const AltKeyEntry* (*)(u32)>(0x00238BE8u)(key);
}

} // namespace

extern "C" u32 h18_00238b30_candidate(
    const KeyBuffer* keys, PatternNode** node_ptr, u32 start, u32 count) {
    const u32 end = start + count;
    for (u32 i = start; i < end; ++i) {
        const u16 actual = keys->data[i];
        const u16 expected = (*node_ptr)->key;
        if (actual != expected) {
            const AltKeyEntry* const alt = LookupAltKeys(expected);
            if (alt == nullptr) {
                return 0u;
            }
            if (alt->alt0 == 0u) {
                return 0u;
            }
            if (actual != alt->alt0) {
                if (alt->alt1 == 0u) {
                    return 0u;
                }
                if (actual != alt->alt1) {
                    if (alt->alt2 == 0u || actual != alt->alt2) {
                        return 0u;
                    }
                }
            }
        }
        *node_ptr = (*node_ptr)->next;
    }
    return 1u;
}
