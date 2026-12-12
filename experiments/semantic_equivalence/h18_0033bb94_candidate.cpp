#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct NkmGrowLevel {
    u16 value;
    u16 pad_02;
};
static_assert(sizeof(NkmGrowLevel) == 0x04);

struct NkmGrowEntry {
    u8 pad_00[0x3C];
    u16 members[8];       // +0x3C..+0x4B
    u8 pad_4c[0x02];      // +0x4C..+0x4D
    NkmGrowLevel levels[8];  // +0x4E..+0x6D
};
static_assert(offsetof(NkmGrowEntry, members) == 0x3C);
static_assert(offsetof(NkmGrowEntry, levels) == 0x4E);

struct NkmGrowState {
    u8 pad_00[3];
    u8 field_03;  // +0x03: bit 0x80 = eligible, bits 0x1F = rank
};
static_assert(offsetof(NkmGrowState, field_03) == 0x03);
static_assert(sizeof(NkmGrowState) == 0x04);

struct NkmGrowEventWork {
    u8 pad_00[0x34];
    u16 owned[8];   // +0x34..+0x43
    u8 pad_44[0x02];
    u16 species;    // +0x46
};
static_assert(offsetof(NkmGrowEventWork, owned) == 0x34);
static_assert(offsetof(NkmGrowEventWork, species) == 0x46);

constexpr u32 kAsdMemAllocAlignAddr = 0x002C54F0u;
constexpr u32 kBattleGetTalkEntryAddr = 0x002B9364u;
constexpr u32 kCampGetGrowStateAddr = 0x0029EC14u;
constexpr u32 kRandomRangeAddr = 0x002C0BCCu;
constexpr u32 kQsortThumbAddr = 0x002B7F0Au | 1u;  // Thumb interworking target
constexpr u32 kGrowComparatorArmAddr = 0x0032B570u;
constexpr u32 kScriptVmNotify1Addr = 0x0029C950u;
constexpr u32 kScriptVmNotify2Addr = 0x00295760u;
constexpr u32 kAsdMemFreeAddr = 0x002C4360u;

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(kAsdMemAllocAlignAddr)(
        a0, a1, a2, size, flag);
}

inline const NkmGrowEntry* Battle_GetTalkEntry(u16 species) {
    return reinterpret_cast<const NkmGrowEntry* (*)(u32)>(kBattleGetTalkEntryAddr)(species);
}

inline const NkmGrowState* Camp_GetGrowState(u32 id) {
    return reinterpret_cast<const NkmGrowState* (*)(u32)>(kCampGetGrowStateAddr)(id);
}

inline s32 Random_Range(u32 max_inclusive) {
    return reinterpret_cast<s32 (*)(u32)>(kRandomRangeAddr)(max_inclusive);
}

inline void Qsort_Thumb(void* base, u32 num, u32 size, u32 comparator_addr) {
    reinterpret_cast<void (*)(void*, u32, u32, u32)>(kQsortThumbAddr)(
        base, num, size, comparator_addr);
}

inline void ScriptVm_Notify1(NkmGrowEventWork* work) {
    reinterpret_cast<void (*)(NkmGrowEventWork*)>(kScriptVmNotify1Addr)(work);
}

inline void ScriptVm_Notify2(NkmGrowEventWork* work) {
    reinterpret_cast<void (*)(NkmGrowEventWork*)>(kScriptVmNotify2Addr)(work);
}

inline void AsdMem_Free(void* ptr) {
    reinterpret_cast<void (*)(void*)>(kAsdMemFreeAddr)(ptr);
}

} // namespace

extern "C" u16 h18_0033bb94_candidate(NkmGrowEventWork* work) {
    u16* const candidates = static_cast<u16*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, 0x3EAu, 1u));

    const NkmGrowEntry* const entry = Battle_GetTalkEntry(work->species);

    s32 rank = 0;
    for (s32 i = 0; i < 8; ++i) {
        const u16 member_id = entry->members[i];
        if (member_id == 0u) {
            continue;
        }
        const NkmGrowState* const state = Camp_GetGrowState(member_id);
        const s32 value = static_cast<s32>(state->field_03 & 0x1Fu);
        if (value > rank) {
            rank = value;
        }
    }

    if (Random_Range(0x63u) < 3) {
        ++rank;
    }

    u16 slots[16];
    for (s32 i = 0; i < 8; ++i) {
        slots[i] = work->owned[i];
    }
    for (s32 i = 0; i < 8; ++i) {
        slots[8 + i] = entry->levels[i].value;
    }
    Qsort_Thumb(slots, 0x10u, 2u, kGrowComparatorArmAddr);

    s32 count = 0;
    do {
        count = 0;
        for (u32 id = 1u; id <= 0x1F4u; ++id) {
            const NkmGrowState* const state = Camp_GetGrowState(id);
            if ((state->field_03 & 0x80u) == 0u) {
                continue;
            }
            if (static_cast<s32>(state->field_03 & 0x1Fu) != rank) {
                continue;
            }

            s32 slot = 0;
            while (slot < 0x10) {
                if (slots[slot] == static_cast<u16>(id)) {
                    break;
                }
                if (slots[slot] == 0u) {
                    break;
                }
                ++slot;
            }
            if (slot < 0x10 && slots[slot] == static_cast<u16>(id)) {
                continue;
            }
            candidates[count] = static_cast<u16>(id);
            ++count;
        }
        if (count > 0) {
            break;
        }
        --rank;
    } while (rank >= 0);

    u16 chosen = 0u;
    if (count > 0) {
        const s32 pick = Random_Range(static_cast<u16>(count - 1));
        for (s32 i = 0; i < 8; ++i) {
            if (work->owned[i] != 0u) {
                continue;
            }
            chosen = candidates[pick];
            work->owned[i] = chosen;
            break;
        }
    }

    ScriptVm_Notify1(work);
    ScriptVm_Notify2(work);
    AsdMem_Free(candidates);
    return chosen;
}
