#include "types.h"

namespace {

struct UniteBibleRowView {
    u16 id;          // +0x00
    u8 race;         // +0x02: UniteCtrl bucket (0..0x37)
    u8 field_03;     // +0x03: secondary sort value
    u8 field_04;     // +0x04
    u8 field_05;     // +0x05
    u16 flags;       // +0x06: bit 0 = available
    u8 raw[0x94 - 0x08];
};

static_assert(offsetof(UniteBibleRowView, id) == 0x00);
static_assert(offsetof(UniteBibleRowView, race) == 0x02);
static_assert(offsetof(UniteBibleRowView, field_03) == 0x03);
static_assert(offsetof(UniteBibleRowView, flags) == 0x06);
static_assert(sizeof(UniteBibleRowView) == 0x94);

struct UniteCtrlEntryView {
    u16 demon_id;    // +0x00
    u16 field_02;    // +0x02
};

static_assert(sizeof(UniteCtrlEntryView) == 4);

struct UniteCtrlRosterView {
    u8 counts[0x38];                 // +0x000
    UniteCtrlEntryView* buckets[0x38]; // +0x038
    u8 field_118;                    // +0x118
    u8 pad_119;                      // +0x119
    u16 field_11a;                   // +0x11A
    u8 field_11c;                    // +0x11C
    u8 pad_11d;                      // +0x11D
    u16 field_11e;                   // +0x11E
    u8 field_120;                    // +0x120
    u8 field_121;                    // +0x121
    u8 field_122[4];                 // +0x122
    u8 field_126[4];                 // +0x126
    u8 field_12a[4];                 // +0x12A
    u8 field_12e[4];                 // +0x12E
    u8 field_132;                    // +0x132
    u8 pad_133;                      // +0x133
    u16 field_134;                   // +0x134
    u8 field_136;                    // +0x136
    u8 pad_137;                      // +0x137
    u16 field_138;                   // +0x138
    u16 field_13a;                   // +0x13A
    u8 pad_13c[7];                   // +0x13C..+0x143
    u8 field_143;                    // +0x143
    u8 pad_144[0x38];                // +0x144..+0x17C
    u8 field_17c;                    // +0x17C
    u8 pad_17d[3];                   // +0x17D..+0x180
};

static_assert(offsetof(UniteCtrlRosterView, counts) == 0x000);
static_assert(offsetof(UniteCtrlRosterView, buckets) == 0x038);
static_assert(offsetof(UniteCtrlRosterView, field_118) == 0x118);
static_assert(offsetof(UniteCtrlRosterView, field_11a) == 0x11A);
static_assert(offsetof(UniteCtrlRosterView, field_11c) == 0x11C);
static_assert(offsetof(UniteCtrlRosterView, field_11e) == 0x11E);
static_assert(offsetof(UniteCtrlRosterView, field_120) == 0x120);
static_assert(offsetof(UniteCtrlRosterView, field_121) == 0x121);
static_assert(offsetof(UniteCtrlRosterView, field_122) == 0x122);
static_assert(offsetof(UniteCtrlRosterView, field_126) == 0x126);
static_assert(offsetof(UniteCtrlRosterView, field_12a) == 0x12A);
static_assert(offsetof(UniteCtrlRosterView, field_12e) == 0x12E);
static_assert(offsetof(UniteCtrlRosterView, field_132) == 0x132);
static_assert(offsetof(UniteCtrlRosterView, field_134) == 0x134);
static_assert(offsetof(UniteCtrlRosterView, field_136) == 0x136);
static_assert(offsetof(UniteCtrlRosterView, field_138) == 0x138);
static_assert(offsetof(UniteCtrlRosterView, field_13a) == 0x13A);
static_assert(offsetof(UniteCtrlRosterView, field_143) == 0x143);
static_assert(offsetof(UniteCtrlRosterView, field_17c) == 0x17C);
static_assert(sizeof(UniteCtrlRosterView) == 0x180);

constexpr u32 kNumRaces = 0x38u;
constexpr u32 kComparatorAddr = 0x00219600u;

inline const void* Tbb_GetGlobalSubTable(u32 a, u32 b) {
    return reinterpret_cast<const void* (*)(u32, u32)>(0x002C0EC4u)(a, b);
}

inline const void* Tbb_GetPayloadData(const void* table) {
    return reinterpret_cast<const void* (*)(const void*)>(0x002C0E9Cu)(table);
}

inline u32 Tbb_GetRowCount(const void* table) {
    return reinterpret_cast<u32 (*)(const void*)>(0x002C0E4Cu)(table);
}

inline const UniteBibleRowView* Battle_GetTalkEntry(u16 index) {
    return reinterpret_cast<const UniteBibleRowView* (*)(u16)>(0x002B9364u)(index);
}

inline void* AsdMem_Alloc(u32 align_a, u32 align_b, u32 flags, u32 size, u32 count) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        align_a, align_b, flags, size, count);
}

inline void qsort_thumb(void* base, u32 nmemb, u32 size, u32 comparator_addr) {
    // 0x002B7F0A is a Thumb entry; bit 0 selects Thumb state via BLX.
    reinterpret_cast<void (*)(void*, u32, u32, u32)>(0x002B7F0Bu)(
        base, nmemb, size, comparator_addr);
}

}  // namespace

extern "C" void* h18_003c9ebc_candidate(void* dst) {
    auto* roster = static_cast<UniteCtrlRosterView*>(dst);

    const void* table = Tbb_GetGlobalSubTable(0u, 0u);
    const void* payload = Tbb_GetPayloadData(table);
    (void)payload;
    u32 row_count = Tbb_GetRowCount(table);

    u8 local_counts[kNumRaces];
    for (u32 i = 0; i < kNumRaces; ++i) {
        local_counts[i] = 0;
        roster->counts[i] = 0;
    }

    for (u32 i = 0; i < row_count; ++i) {
        const UniteBibleRowView* row = Battle_GetTalkEntry(static_cast<u16>(i));
        u32 race = row->race;
        if (race >= kNumRaces) {
            continue;
        }
        if ((row->flags & 1u) == 0u) {
            continue;
        }
        ++roster->counts[race];
    }

    for (u32 i = 0; i < kNumRaces; ++i) {
        roster->buckets[i] = nullptr;
        u8 count = roster->counts[i];
        if (count != 0u) {
            roster->buckets[i] = static_cast<UniteCtrlEntryView*>(
                AsdMem_Alloc(0x100u, 0x100u, 0u, static_cast<u32>(count) << 2, 1u));
        }
    }

    for (u32 i = 0; i < row_count; ++i) {
        const UniteBibleRowView* row = Battle_GetTalkEntry(static_cast<u16>(i));
        u32 race = row->race;
        if (race < kNumRaces && (row->flags & 1u) != 0u) {
            u8 index = local_counts[race];
            UniteCtrlEntryView* entries = roster->buckets[race];
            entries[index].demon_id = row->id;
            entries[index].field_02 = row->field_03;
            local_counts[race] = static_cast<u8>(index + 1u);
        }
    }

    for (u32 i = 0; i < kNumRaces; ++i) {
        UniteCtrlEntryView* entries = roster->buckets[i];
        if (entries != nullptr) {
            qsort_thumb(entries, roster->counts[i], sizeof(UniteCtrlEntryView), kComparatorAddr);
        }
    }

    roster->field_11c = 0;
    roster->field_11e = 0;
    roster->field_118 = 0;
    roster->field_11a = 0;
    roster->field_143 = 0;
    roster->field_120 = 0;
    roster->field_121 = 0;
    for (u32 i = 0; i < 4u; ++i) {
        roster->field_122[i] = 0;
        roster->field_126[i] = 0;
        roster->field_12a[i] = 0;
        roster->field_12e[i] = 0;
    }
    roster->field_132 = 0;
    roster->field_134 = static_cast<u16>(roster->field_134 & 0x03FFu);
    roster->field_136 = 0;
    roster->field_138 = 0xFFFFu;
    roster->field_13a = 0xFFFFu;
    roster->field_17c = 0;

    return roster;
}
