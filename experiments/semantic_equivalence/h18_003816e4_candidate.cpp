#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct QcListEntry {
    u16 index;     // +0x00
    u16 value;     // +0x02
    u32 quantity;  // +0x04
};
static_assert(offsetof(QcListEntry, index) == 0x00);
static_assert(offsetof(QcListEntry, value) == 0x02);
static_assert(offsetof(QcListEntry, quantity) == 0x04);
static_assert(sizeof(QcListEntry) == 0x08);

inline u32 QcTable_GetRowCount(void* context, u32 category) {
    return reinterpret_cast<u32 (*)(void*, u32)>(0x003EA530u)(context, category);
}

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline const u8* QcTable_GetRows(void* context, u32 category, u32 row) {
    return reinterpret_cast<const u8* (*)(void*, u32, u32)>(0x00235758u)(
        context, category, row);
}

inline bool Flag_CheckEventBit(u32 flag_id) {
    return reinterpret_cast<bool (*)(u32)>(0x002C0BA8u)(flag_id);
}

inline s32 QcSave_CountCompleted() {
    return reinterpret_cast<s32 (*)()>(0x00348D84u)();
}

inline u16 QcProgress_Get14() {
    return reinterpret_cast<u16 (*)()>(0x00343CD4u)();
}

inline u16 QcProgress_Get16() {
    return reinterpret_cast<u16 (*)()>(0x00343C9Cu)();
}

inline u16 QcProgress_Get18() {
    return reinterpret_cast<u16 (*)()>(0x00343E00u)();
}

inline u16 QcProgress_Get1a() {
    return reinterpret_cast<u16 (*)()>(0x00343C8Cu)();
}

inline u32 Random_Range(u32 range_plus_one) {
    return reinterpret_cast<u32 (*)(u32)>(0x002C0BCCu)(range_plus_one);
}

inline void AsdMem_Free(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x002C4360u)(ptr);
}

}  // namespace

extern "C" u32 h18_003816e4_candidate(
    void* state,
    u32 block,
    void* context,
    s32 selected,
    u32 ext_offset,
    s32 min_index,
    s32 max_index) {
    u8* const block_base =
        static_cast<u8*>(state) + static_cast<std::uintptr_t>(block) * 0x50u;
    s32* const slots = reinterpret_cast<s32*>(block_base + 0x10);
    for (s32 i = 0; i < 20; ++i) {
        slots[i] = -2;
    }

    const u8 category = static_cast<const u8*>(state)[0];
    const u16 target_index =
        *reinterpret_cast<const u16*>(static_cast<const u8*>(state) + 0x0C);

    const s32 row_count = static_cast<s32>(QcTable_GetRowCount(context, category));
    QcListEntry* const out = static_cast<QcListEntry*>(
        AsdMem_AllocAlign(
            0x100u,
            0x100u,
            0u,
            static_cast<u32>(row_count) * sizeof(QcListEntry),
            1u));
    const u8* const rows = QcTable_GetRows(context, category, 0u);

    s32 count = 0;
    s32 total = 0;
    for (s32 i = 0; i < row_count; ++i) {
        const u8* const row = rows + static_cast<std::uintptr_t>(i) * 0x20u;
        const u8* const extended = row + static_cast<std::uintptr_t>(ext_offset);
        if (extended[0x1A] == 0u) {
            continue;
        }
        const u16 flag = *reinterpret_cast<const u16*>(row + 0x18);
        if (flag != 0u && Flag_CheckEventBit(flag)) {
            continue;
        }
        out[count].index = static_cast<u16>(i);
        out[count].value = *reinterpret_cast<const u16*>(row + 0x16);
        out[count].quantity = extended[0x1A];
        ++count;
        total += extended[0x1A];
    }

    if (target_index != 0u && count > 0) {
        for (s32 i = 0; i < count; ++i) {
            if (out[i].value == target_index) {
                slots[0] = out[i].index;
                total -= static_cast<s32>(out[i].quantity);
                out[i].quantity = 0u;
                break;
            }
        }
    }

    const s32 completed = QcSave_CountCompleted();
    s32 budget = 0;
    switch (block) {
        case 0:
            budget = static_cast<s32>(QcProgress_Get14()) / 20 + completed / 10;
            break;
        case 1: {
            const s32 value = static_cast<s32>(QcProgress_Get16());
            budget = value / 10 + completed / 10;
            if (value < 10) {
                budget = 0;
            }
            break;
        }
        case 2: {
            const s32 value = static_cast<s32>(QcProgress_Get18());
            budget = value / 10 + completed / 10;
            if (value < 10) {
                budget = 0;
            }
            break;
        }
        case 3: {
            const s32 value = static_cast<s32>(QcProgress_Get1a());
            budget = value / 10 + completed / 10;
            if (value < 10) {
                budget = 0;
            }
            break;
        }
        default:
            budget = 0;
            break;
    }
    if (budget > 0x50) {
        budget = 0x50;
    }

    u32 result = 0u;
    bool chose = false;
    for (s32 i = 0; i < 20; ++i) {
        if (slots[i] != -2) {
            continue;
        }

        bool take = false;
        if (selected >= 0) {
            take = (selected == i);
        } else {
            take = !chose;
            if (take && i < min_index) {
                take = false;
            }
            if (take && i > max_index) {
                take = false;
            }
            if (take && i != max_index) {
                if (budget == 0) {
                    take = false;
                } else if (Random_Range(0x63u) >= static_cast<u32>(budget)) {
                    take = false;
                }
            }
        }

        if (take) {
            chose = true;
            slots[i] = -1;
            result = 1u;
            continue;
        }

        s32 rem = static_cast<s32>(Random_Range(static_cast<u16>(total)));
        for (s32 j = 0; j < count; ++j) {
            QcListEntry* const entry = &out[j];
            if (entry->quantity == 0u) {
                continue;
            }
            rem -= static_cast<s32>(entry->quantity);
            if (rem > 0) {
                continue;
            }
            const u16 type = entry->value;
            if (type == 3 || type == 4 || type == 5) {
                if (!(min_index < i && i < max_index)) {
                    continue;
                }
            }
            slots[i] = entry->index;
            total -= static_cast<s32>(entry->quantity);
            entry->quantity = 0u;
            break;
        }
    }

    AsdMem_Free(out);
    return result;
}
