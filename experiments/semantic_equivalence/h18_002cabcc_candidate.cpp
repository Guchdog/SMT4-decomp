#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct StaffRollVec2 {
    f32 x;
    f32 y;
};
static_assert(sizeof(StaffRollVec2) == 0x08);

struct StaffRollWork {
    void* task;            // +0x000
    u8 flag_zero;          // +0x004 (1 if arg == 0, else 0)
    u8 byte_05;            // +0x005
    u8 pad_06[0x02];       // +0x006..+0x008
    StaffRollVec2 pos_a[12]; // +0x008..+0x068
    StaffRollVec2 pos_b[12]; // +0x068..+0x0C8
    StaffRollVec2 size[12];  // +0x0C8..+0x128
    u8 byte_128;           // +0x128
    u8 pad_129[0x03];      // +0x129..+0x12C
    u32 fn_12c;            // +0x12C
    u32 fn_130;            // +0x130
    u32 fn_134;            // +0x134
    u32 fn_138;            // +0x138
    u32 fn_13c;            // +0x13C
    u32 fn_140;            // +0x140
    u32 fn_144;            // +0x144
    f32 neg_last_h;        // +0x148 (-size[11].y)
    u32 field_14c;         // +0x14C
    f32 field_150;         // +0x150
    u8 pad_154[0x604];     // +0x154..+0x758
    u32 field_758;         // +0x758
    u8 byte_75c;           // +0x75C
    u8 pad_75d[0x03];      // +0x75D..+0x760
    u32 field_760;         // +0x760
};
static_assert(offsetof(StaffRollWork, task) == 0x000);
static_assert(offsetof(StaffRollWork, flag_zero) == 0x004);
static_assert(offsetof(StaffRollWork, byte_05) == 0x005);
static_assert(offsetof(StaffRollWork, pos_a) == 0x008);
static_assert(offsetof(StaffRollWork, pos_b) == 0x068);
static_assert(offsetof(StaffRollWork, size) == 0x0C8);
static_assert(offsetof(StaffRollWork, byte_128) == 0x128);
static_assert(offsetof(StaffRollWork, fn_12c) == 0x12C);
static_assert(offsetof(StaffRollWork, fn_144) == 0x144);
static_assert(offsetof(StaffRollWork, neg_last_h) == 0x148);
static_assert(offsetof(StaffRollWork, field_14c) == 0x14C);
static_assert(offsetof(StaffRollWork, field_150) == 0x150);
static_assert(offsetof(StaffRollWork, field_758) == 0x758);
static_assert(offsetof(StaffRollWork, byte_75c) == 0x75C);
static_assert(offsetof(StaffRollWork, field_760) == 0x760);
static_assert(sizeof(StaffRollWork) == 0x764);

inline StaffRollWork*& GlobalWork() {
    return *reinterpret_cast<StaffRollWork**>(0x00432CC8u);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void Res_InitGroup(u32 group, u32 a1) {
    reinterpret_cast<void (*)(u32, u32)>(0x002C5B04u)(group, a1);
}

inline void Res_LoadEntry(u32 group, u32 index) {
    reinterpret_cast<void (*)(u32, u32)>(0x002C5AB8u)(group, index);
}

inline void Res_GetDimensions(u32 group, s32 key, s32* out_w, s32* out_h) {
    reinterpret_cast<void (*)(u32, s32, s32*, s32*)>(0x0024C3F8u)(
        group, key, out_w, out_h);
}

inline void* Task_CreateRoot(
    const char* name, u32 prio, u32 a2, u32 a3, u32 fn_a, u32 fn_b, u32 arg) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, u32)>(0x002C5978u)(
        name, prio, a2, a3, fn_a, fn_b, arg);
}

inline void Task_CreateChild(
    const char* name, u32 prio, u32 a2, u32 a3, u32 fn, u32 a5, u32 a6, void* parent) {
    reinterpret_cast<void (*)(const char*, u32, u32, u32, u32, u32, u32, void*)>(0x002C4C00u)(
        name, prio, a2, a3, fn, a5, a6, parent);
}

} // namespace

extern "C" void h18_002cabcc_candidate(u32 is_alt_mode) {
    StaffRollWork* const work = static_cast<StaffRollWork*>(
        AsdMem_Alloc(0x10000u, 0x100u, 0u, sizeof(StaffRollWork), 1u));
    GlobalWork() = work;
    work->byte_05 = 0u;
    work->byte_128 = 0u;
    work->field_150 = 0.0f;

    Res_InitGroup(0x34u, 0u);
    for (u32 i = 0; i < 12u; ++i) {
        Res_LoadEntry(0x34u, i);
    }

    for (s32 i = 0; i < 12; ++i) {
        s32 out_w = 0;
        s32 out_h = 0;
        Res_GetDimensions(0x34u, i * 1000, &out_w, &out_h);
        const f32 w = static_cast<f32>(out_w);
        const f32 h = static_cast<f32>(out_h);
        work->size[i].x = w;
        work->pos_a[i].x = 200.0f - w * 0.5f;
        work->size[i].y = h;
        work->pos_a[i].y = static_cast<f32>(static_cast<s32>(static_cast<u32>(i) * static_cast<u32>(out_h))) + 520.0f;
    }

    f32 row_index = 0.0f;
    for (u32 i = 0; i < 12u; ++i) {
        const f32 w = work->size[i].x;
        const f32 h = work->size[i].y;
        work->pos_b[i].x = 160.0f - w * 0.5f;
        work->pos_b[i].y = 240.0f + row_index * h;
        row_index += 1.0f;
    }

    work->neg_last_h = -work->size[11].y;
    work->field_150 = 1.0f;
    work->field_758 = 0u;
    work->byte_75c = 0u;
    work->field_760 = 0xA5u;
    GlobalWork()->field_14c = 0u;

    work->fn_12c = 0x00309440u;
    work->fn_130 = 0x00317068u;
    work->fn_134 = 0x0030947Cu;
    work->fn_138 = 0x0031008Cu;
    work->fn_13c = 0x00321B78u;
    work->fn_140 = 0x002EB6F4u;
    work->fn_144 = 0x0031B978u;
    work->field_14c = 0u;

    work->flag_zero = (is_alt_mode == 0u) ? 1u : 0u;
    work->byte_05 = 0u;

    void* const root_task = Task_CreateRoot(
        "STAFFROLL C", 2u, 0u, 0u, 0x002CA6B4u, 0x002F4AF0u, 0u);
    work->task = root_task;

    Task_CreateChild("STAFFROLL U", 0x7Au, 0u, 0u, 0x002E07ACu, 0u, 0u, root_task);
    Task_CreateChild("STAFFROLL UR", 0xD8u, 0u, 0u, 0x002E07ACu, 0u, 0u, root_task);
    Task_CreateChild("STAFFROLL DD", 0xE8u, 0u, 0u, 0x002F4B78u, 0u, 0u, root_task);
}
