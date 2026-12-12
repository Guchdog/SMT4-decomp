#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct MapEnemyEntry {
    u8  field_00;       // +0x000
    u8  pad_01[0x03];   // +0x001..+0x004
    u32 index;          // +0x004
    f32 field_08;       // +0x008
    f32 field_0c;       // +0x00C
    f32 field_10;       // +0x010
    f32 field_14;       // +0x014
    f32 field_18;       // +0x018
    f32 field_1c;       // +0x01C
    f32 field_20;       // +0x020
    f32 field_24;       // +0x024
    f32 field_28;       // +0x028
    f32 field_2c;       // +0x02C
    u32 field_30;       // +0x030
    s32 field_34;       // +0x034
    u32 field_38;       // +0x038
    f32 field_3c;       // +0x03C
    u8  pad_40[0x10];   // +0x040..+0x050
    u8  field_50;       // +0x050
    u8  pad_51[0x03];   // +0x051..+0x054
    u32 field_54;       // +0x054
    u32 field_58;       // +0x058
    u32 field_5c;       // +0x05C
    u32 field_60;       // +0x060
    u32 field_64;       // +0x064
    u32 field_68;       // +0x068
    u32 field_6c;       // +0x06C
    u32 field_70;       // +0x070
    u32 field_74;       // +0x074
    u32 field_78;       // +0x078
    u8  field_7c;       // +0x07C
    u8  field_7d;       // +0x07D
    u8  field_7e;       // +0x07E
    u8  pad_7f[0x05];   // +0x07F..+0x084
    u32 field_84;       // +0x084
    u32 field_88;       // +0x088
    u32 field_8c;       // +0x08C
    u32 field_90;       // +0x090
    u8  pad_94[0xA4];   // +0x094..+0x138
    u16 field_138;      // +0x138
    u16 field_13a;      // +0x13A
    u8  field_13c;      // +0x13C
    u8  field_13d;      // +0x13D
    u8  field_13e;      // +0x13E
    u8  pad_13f[0x01];  // +0x13F..+0x140
    u32 field_140;      // +0x140
    u8  field_144;      // +0x144
    u8  pad_145[0x03];  // +0x145..+0x148
    f32 field_148;      // +0x148
    u8  pad_14c[0x20];  // +0x14C..+0x16C
    u32 field_16c;      // +0x16C
    u32 field_170;      // +0x170
    u32 field_174;      // +0x174
    u32 field_178;      // +0x178
    u8  field_17c;      // +0x17C
    u8  field_17d;      // +0x17D
    u8  pad_17e[0x02];  // +0x17E..+0x180
};
static_assert(offsetof(MapEnemyEntry, index) == 0x004);
static_assert(offsetof(MapEnemyEntry, field_08) == 0x008);
static_assert(offsetof(MapEnemyEntry, field_14) == 0x014);
static_assert(offsetof(MapEnemyEntry, field_30) == 0x030);
static_assert(offsetof(MapEnemyEntry, field_34) == 0x034);
static_assert(offsetof(MapEnemyEntry, field_3c) == 0x03C);
static_assert(offsetof(MapEnemyEntry, field_74) == 0x074);
static_assert(offsetof(MapEnemyEntry, field_8c) == 0x08C);
static_assert(offsetof(MapEnemyEntry, field_138) == 0x138);
static_assert(offsetof(MapEnemyEntry, field_140) == 0x140);
static_assert(offsetof(MapEnemyEntry, field_148) == 0x148);
static_assert(offsetof(MapEnemyEntry, field_16c) == 0x16C);
static_assert(offsetof(MapEnemyEntry, field_170) == 0x170);
static_assert(offsetof(MapEnemyEntry, field_17c) == 0x17C);
static_assert(sizeof(MapEnemyEntry) == 0x180);

struct MapEnemySpawn {
    u32 field_00;       // +0x00
    u8  field_04;       // +0x04
    u8  field_05;       // +0x05
    u8  pad_06[0x02];   // +0x06..+0x08
};
static_assert(sizeof(MapEnemySpawn) == 0x08);

struct MapEnemyWork {
    void* task;                 // +0x000
    u32 field_004;              // +0x004
    u32 field_008;              // +0x008
    u32 field_00c;              // +0x00C
    u32 field_010;              // +0x010
    u8  pad_014[0x20];          // +0x014..+0x034
    MapEnemyEntry entries[0x20]; // +0x034..+0x3034
    u32 field_3034;             // +0x3034
    u32 field_3038;             // +0x3038
    u32 field_303c;             // +0x303C
    u32 field_3040;             // +0x3040
    u8  pad_3044[0x04];         // +0x3044..+0x3048
    u8  field_3048;             // +0x3048
    u8  field_3049;             // +0x3049
    u8  pad_304a[0x02];         // +0x304A..+0x304C
    MapEnemySpawn spawns[0x15]; // +0x304C..+0x30F4
};
static_assert(offsetof(MapEnemyWork, task) == 0x000);
static_assert(offsetof(MapEnemyWork, entries) == 0x034);
static_assert(offsetof(MapEnemyWork, field_3034) == 0x3034);
static_assert(offsetof(MapEnemyWork, field_3048) == 0x3048);
static_assert(offsetof(MapEnemyWork, spawns) == 0x304C);
static_assert(sizeof(MapEnemyWork) == 0x30F4);

constexpr u32 kMapEnemyWorkSlotAddr = 0x00447600u;
constexpr u32 kTaskCallbackAddr = 0x001D9198u;
constexpr u32 kTaskDeleteAddr = 0x0021EDECu;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void* AsdTask_CreateDraw(
    const char* name,
    u32 prio,
    u32 a2,
    u32 a3,
    u32 cb,
    u32 a5,
    u32 a6,
    void* parent) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, u32, void*)>(0x002C4C00u)(
        name, prio, a2, a3, cb, a5, a6, parent);
}

inline u32 Random_Range(u32 max_val) {
    return reinterpret_cast<u32 (*)(u32)>(0x002C0BCCu)(max_val);
}

} // namespace

extern "C" void h18_001a8924_candidate(void* parent) {
    auto** const work_slot = reinterpret_cast<MapEnemyWork**>(
        static_cast<std::uintptr_t>(kMapEnemyWorkSlotAddr));

    MapEnemyWork* const work = static_cast<MapEnemyWork*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapEnemyWork), 1u));
    *work_slot = work;

    work->task = AsdTask_CreateDraw(
        "MENEMY", 2u, 0u, 0u, kTaskCallbackAddr, kTaskDeleteAddr, 0u, parent);

    work->field_004 = 0u;
    work->field_008 = 0u;
    work->field_00c = 0u;
    work->field_010 = 0u;
    work->field_3034 = 0u;
    work->field_3038 = 0u;
    work->field_303c = 0u;
    work->field_3040 = 0u;
    work->field_3048 = 0u;
    work->field_3049 = 0u;

    for (u32 i = 0; i < 0x20u; ++i) {
        MapEnemyEntry* const entry = &work->entries[i];
        entry->field_00 = 0u;
        entry->index = i;
        entry->field_08 = 0.0f;
        entry->field_0c = 0.0f;
        entry->field_10 = 0.0f;
        entry->field_14 = entry->field_08;
        entry->field_18 = entry->field_0c;
        entry->field_1c = 0.0f;
        entry->field_20 = 0.0f;
        entry->field_24 = 0.0f;
        entry->field_28 = 0.0f;
        entry->field_2c = 0.0f;
        entry->field_30 = 0u;
        entry->field_34 = -1;
        entry->field_38 = 1u;
        entry->field_3c = 99999.0f;
        entry->field_50 = 0u;
        entry->field_54 = 0u;
        entry->field_58 = 0u;
        entry->field_5c = 0u;
        entry->field_60 = 0u;
        entry->field_64 = 0u;
        entry->field_68 = 0u;
        entry->field_6c = 0u;
        entry->field_70 = 0u;
        entry->field_74 = 0u;
        entry->field_78 = 1u;
        entry->field_7c = 0u;
        entry->field_7d = 0u;
        entry->field_7e = 0u;
        entry->field_84 = 0u;
        entry->field_88 = 0u;
        entry->field_8c = Random_Range(0x64u) + 0x1Eu;
        entry->field_90 = 0u;
        entry->field_16c = 0u;
        entry->field_13c = 0u;
        entry->field_13d = 0u;
        entry->field_138 = 0u;
        entry->field_13a = 0u;
        entry->field_13e = 0u;
        entry->field_140 = 0u;
        entry->field_144 = 0u;
        entry->field_148 = 0.0f;
        entry->field_174 = 0u;
        entry->field_170 = 999u;
        entry->field_178 = 0u;
        entry->field_17c = 0u;
        entry->field_17d = 0u;
    }

    for (u32 i = 0; i < 0x15u; ++i) {
        work->spawns[i].field_00 = 0u;
        work->spawns[i].field_04 = 0u;
        work->spawns[i].field_05 = 0u;
    }
}
