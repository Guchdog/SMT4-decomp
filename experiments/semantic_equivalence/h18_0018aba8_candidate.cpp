#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct MapIfProjectionQuad {
    f32 corner[4][3];  // +0x00..+0x30
};
static_assert(sizeof(MapIfProjectionQuad) == 0x30);

struct MapIfProjectionTables {
    MapIfProjectionQuad area;     // +0x000
    u8 pad_030[0x600];            // +0x030..+0x630
    MapIfProjectionQuad field;    // +0x630
    u8 pad_660[0x600];            // +0x660..+0xC60
    MapIfProjectionQuad opening;  // +0xC60
};
static_assert(offsetof(MapIfProjectionTables, area) == 0x000);
static_assert(offsetof(MapIfProjectionTables, field) == 0x630);
static_assert(offsetof(MapIfProjectionTables, opening) == 0xC60);
static_assert(sizeof(MapIfProjectionTables) == 0xC90);

struct MapIfWork {
    void* calc_task;       // +0x000
    void* up_task;         // +0x004
    void* draw_task;       // +0x008
    u8 pad_00c[0x08];      // +0x00C..+0x014
    u8 field_014;          // +0x014
    u8 field_015;          // +0x015
    u8 field_016;          // +0x016
    u8 pad_017[0x01];      // +0x017..+0x018
    u8 field_018;          // +0x018
    u8 pad_019[0x03];      // +0x019..+0x01C
    u32 field_01c;         // +0x01C
    u8 field_020;          // +0x020
    u8 pad_021[0x0F];      // +0x021..+0x030
    u32 field_030;         // +0x030
    u32 field_034;         // +0x034
    u32 field_038;         // +0x038
    u8 pad_03c[0xCB94];    // +0x03C..+0xCBD0
    u8 field_cbd0;         // +0xCBD0
    u8 pad_cbd1[0xE7];     // +0xCBD1..+0xCCB8
    u16 field_ccb8;        // +0xCCB8
    u16 field_ccba;        // +0xCCBA
    u8 pad_ccbc[0x04];     // +0xCCBC..+0xCCC0
    u8 field_ccc0;         // +0xCCC0
    u8 pad_ccc1[0x0B];     // +0xCCC1..+0xCCCC
    f32 field_cccc;        // +0xCCCC
    f32 field_ccd0;        // +0xCCD0
    f32 field_ccd4;        // +0xCCD4
    u8 field_ccd8;         // +0xCCD8
    u8 pad_ccd9[0x07];     // +0xCCD9..+0xCCE0
    u8 field_cce0;         // +0xCCE0
    u8 pad_cce1[0x03];     // +0xCCE1..+0xCCE4
    u32 field_cce4;        // +0xCCE4
};
static_assert(offsetof(MapIfWork, calc_task) == 0x000);
static_assert(offsetof(MapIfWork, up_task) == 0x004);
static_assert(offsetof(MapIfWork, draw_task) == 0x008);
static_assert(offsetof(MapIfWork, field_014) == 0x014);
static_assert(offsetof(MapIfWork, field_015) == 0x015);
static_assert(offsetof(MapIfWork, field_016) == 0x016);
static_assert(offsetof(MapIfWork, field_018) == 0x018);
static_assert(offsetof(MapIfWork, field_01c) == 0x01C);
static_assert(offsetof(MapIfWork, field_020) == 0x020);
static_assert(offsetof(MapIfWork, field_030) == 0x030);
static_assert(offsetof(MapIfWork, field_034) == 0x034);
static_assert(offsetof(MapIfWork, field_038) == 0x038);
static_assert(offsetof(MapIfWork, field_cbd0) == 0xCBD0);
static_assert(offsetof(MapIfWork, field_ccb8) == 0xCCB8);
static_assert(offsetof(MapIfWork, field_ccba) == 0xCCBA);
static_assert(offsetof(MapIfWork, field_ccc0) == 0xCCC0);
static_assert(offsetof(MapIfWork, field_cccc) == 0xCCCC);
static_assert(offsetof(MapIfWork, field_ccd0) == 0xCCD0);
static_assert(offsetof(MapIfWork, field_ccd4) == 0xCCD4);
static_assert(offsetof(MapIfWork, field_ccd8) == 0xCCD8);
static_assert(offsetof(MapIfWork, field_cce0) == 0xCCE0);
static_assert(offsetof(MapIfWork, field_cce4) == 0xCCE4);
static_assert(sizeof(MapIfWork) == 0xCCE8);

constexpr u32 kMapIfWorkPtrAddr = 0x00447A78u;
constexpr u32 kMapIfProjectionTablesAddr = 0x004B5D30u;

constexpr u32 kCalcCbAddr = 0x0019F97Cu;
constexpr u32 kCalcUserAddr = 0x001E5D5Cu;
constexpr u32 kUpCbAddr = 0x001E8390u;
constexpr u32 kFadeCbAddr = 0x0021EE14u;
constexpr u32 kDrawCbAddr = 0x001E83FCu;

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

inline void script_vm_func_00297c9c(void* unused) {
    reinterpret_cast<void (*)(void*)>(0x00297C9Cu)(unused);
}

}  // namespace

extern "C" void h18_0018aba8_candidate(void* arg0, u32 arg1) {
    auto* const work = static_cast<MapIfWork*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapIfWork), 1u));
    *reinterpret_cast<MapIfWork**>(static_cast<std::uintptr_t>(kMapIfWorkPtrAddr)) = work;

    work->field_014 = 0u;
    work->field_016 = 0u;
    work->field_018 = 0u;
    work->field_01c = 0u;
    work->field_020 = 0u;
    work->field_030 = 0u;
    work->field_034 = 0u;
    work->field_038 = 0u;

    work->field_cbd0 = 0u;
    work->field_ccb8 = 0u;
    work->field_ccba = 0u;
    work->field_ccc0 = 0u;
    work->field_cccc = 0.0f;
    work->field_ccd0 = 0.0f;
    work->field_ccd4 = 0.0f;
    work->field_ccd8 = 0u;
    work->field_cce0 = 0u;
    work->field_cce4 = 0u;

    work->calc_task = AsdTask_CreateDraw(
        "MAPIF C", 2u, 0u, 0u, kCalcCbAddr, kCalcUserAddr, 0u, arg0);
    work->up_task = AsdTask_CreateDraw(
        "MAPIF U", 0x73u, 0u, 0u, kUpCbAddr, 0u, 0u, work->calc_task);
    AsdTask_CreateDraw(
        "MAP FADE", 0x85u, 0u, 0u, kFadeCbAddr, 0u, 0u, work->calc_task);
    work->draw_task = AsdTask_CreateDraw(
        "MIF3DL", 0x6Fu, 0u, 0u, kDrawCbAddr, 0u, 0u, work->calc_task);

    auto* const tables = reinterpret_cast<MapIfProjectionTables*>(
        static_cast<std::uintptr_t>(kMapIfProjectionTablesAddr));

    tables->area.corner[0][0] = -64.0f;
    tables->area.corner[0][1] = 16.0f;
    tables->area.corner[0][2] = 0.0f;
    tables->area.corner[1][0] = -64.0f;
    tables->area.corner[1][1] = -16.0f;
    tables->area.corner[1][2] = 0.0f;
    tables->area.corner[2][0] = 64.0f;
    tables->area.corner[2][1] = 16.0f;
    tables->area.corner[2][2] = 0.0f;
    tables->area.corner[3][0] = 64.0f;
    tables->area.corner[3][1] = -16.0f;
    tables->area.corner[3][2] = 0.0f;

    tables->field.corner[0][0] = -64.0f;
    tables->field.corner[0][1] = 0.0f;
    tables->field.corner[0][2] = 16.0f;
    tables->field.corner[1][0] = -64.0f;
    tables->field.corner[1][1] = 0.0f;
    tables->field.corner[1][2] = -16.0f;
    tables->field.corner[2][0] = 64.0f;
    tables->field.corner[2][1] = 0.0f;
    tables->field.corner[2][2] = 16.0f;
    tables->field.corner[3][0] = 64.0f;
    tables->field.corner[3][1] = 0.0f;
    tables->field.corner[3][2] = -16.0f;

    tables->opening.corner[0][0] = -64.0f;
    tables->opening.corner[0][1] = 0.0f;
    tables->opening.corner[0][2] = -16.0f;
    tables->opening.corner[1][0] = -64.0f;
    tables->opening.corner[1][1] = 0.0f;
    tables->opening.corner[1][2] = 16.0f;
    tables->opening.corner[2][0] = 64.0f;
    tables->opening.corner[2][1] = 0.0f;
    tables->opening.corner[2][2] = -16.0f;
    tables->opening.corner[3][0] = 64.0f;
    tables->opening.corner[3][1] = 0.0f;
    tables->opening.corner[3][2] = 16.0f;

    work->field_015 = static_cast<u8>(arg1);

    script_vm_func_00297c9c(&tables->opening.corner[2][2]);
}
