#include "types.h"

namespace {

struct UniteExtrasWorkView {
    void** vtable;          // +0x0000
    void* calc_task;        // +0x0004
    void* draw_up_task;     // +0x0008
    void* draw_down_task;   // +0x000C
    u32 field_010;          // +0x0010
    u32 field_014;          // +0x0014
    u32 field_018;          // +0x0018
    u8 pad_01C[0x78];       // +0x001C
    u8 completion;          // +0x0094
    u8 pad_095[0x33];       // +0x0095
    u8 skill_panel[0x14];   // +0x00C8
    u8 sub_panel[0x480];    // +0x00DC
    u8 result_rows[0x10];   // +0x055C
    u8 result_enabled;      // +0x056C
    u8 pad_56D[0x23];       // +0x056D
    void* ui_list;          // +0x0590
    u8 pad_594[0x14];       // +0x0594
    u8 list[0xA008];        // +0x05A8
    u8 field_a5b0;          // +0xA5B0
    u8 pad_a5b1[3];         // +0xA5B1
};

static_assert(offsetof(UniteExtrasWorkView, vtable) == 0x0000);
static_assert(offsetof(UniteExtrasWorkView, calc_task) == 0x0004);
static_assert(offsetof(UniteExtrasWorkView, draw_up_task) == 0x0008);
static_assert(offsetof(UniteExtrasWorkView, draw_down_task) == 0x000C);
static_assert(offsetof(UniteExtrasWorkView, field_014) == 0x0014);
static_assert(offsetof(UniteExtrasWorkView, field_018) == 0x0018);
static_assert(offsetof(UniteExtrasWorkView, completion) == 0x0094);
static_assert(offsetof(UniteExtrasWorkView, skill_panel) == 0x00C8);
static_assert(offsetof(UniteExtrasWorkView, sub_panel) == 0x00DC);
static_assert(offsetof(UniteExtrasWorkView, result_rows) == 0x055C);
static_assert(offsetof(UniteExtrasWorkView, result_enabled) == 0x056C);
static_assert(offsetof(UniteExtrasWorkView, ui_list) == 0x0590);
static_assert(offsetof(UniteExtrasWorkView, list) == 0x05A8);
static_assert(offsetof(UniteExtrasWorkView, field_a5b0) == 0xA5B0);
static_assert(sizeof(UniteExtrasWorkView) == 0xA5B4);

constexpr u32 kBibleLegionSkillManagerAddr = 0x0043D9F8u;
constexpr u32 kTaskCalcFn0 = 0x003AD034u;
constexpr u32 kTaskCalcFn1 = 0x003AD05Cu;
constexpr u32 kTaskDrawUpFn = 0x003AD288u;
constexpr u32 kTaskDrawDownFn = 0x003AD588u;
constexpr u32 kUiListVtable = 0x0042207Cu;

inline void unite_func_0022e490(void* list) {
    reinterpret_cast<void (*)(void*)>(0x0022E490u)(list);
}
inline void engine_func_003acd48() {
    reinterpret_cast<void (*)()>(0x003ACD48u)();
}
inline void* AsdMem_Alloc(u32 align_a, u32 align_b, u32 flags, u32 size, u32 count) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        align_a, align_b, flags, size, count);
}
inline void* AsdTask_CreateCalc(
    const char* name, u32 a, u32 b, u32 c, u32 fn0, u32 fn1, void* user_data) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*)>(0x002C5978u)(
        name, a, b, c, fn0, fn1, user_data);
}
inline void* AsdTask_CreateDraw(
    const char* name, u32 prio, u32 a, u32 b, u32 fn, u32 c, void* user_data, void* parent_task) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*, void*)>(
        0x002C4C00u)(name, prio, a, b, fn, c, user_data, parent_task);
}
inline void unite_func_00232800(void* panel, u32 a, u32 b, u32 c) {
    reinterpret_cast<void (*)(void*, u32, u32, u32)>(0x00232800u)(panel, a, b, c);
}
inline void unite_func_00233600(void* sub_panel) {
    reinterpret_cast<void (*)(void*)>(0x00233600u)(sub_panel);
}
inline void shop_func_002333d4(void* sub_panel, u32 slot) {
    reinterpret_cast<void (*)(void*, u32)>(0x002333D4u)(sub_panel, slot);
}
inline void* AsdMemory_func_002c23f8(u32 size) {
    return reinterpret_cast<void* (*)(u32)>(0x002C23F8u)(size);
}
inline void* unite_func_002333bc(void* ui) {
    return reinterpret_cast<void* (*)(void*)>(0x002333BCu)(ui);
}
inline void unite_func_003ab0d0(void* work) {
    reinterpret_cast<void (*)(void*)>(0x003AB0D0u)(work);
}
inline void unite_func_00233804(void* rows, u32 a, u32 b, u32 c) {
    reinterpret_cast<void (*)(void*, u32, u32, u32)>(0x00233804u)(rows, a, b, c);
}
inline void camp_func_0029f10c(u32 a, u32 color) {
    reinterpret_cast<void (*)(u32, u32)>(0x0029F10Cu)(a, color);
}
inline void bibleLegionDraw_func_003ad300() {
    reinterpret_cast<void (*)()>(0x003AD300u)();
}

}  // namespace

extern "C" void h18_003ab770_candidate(void* raw_work) {
    auto* work = static_cast<UniteExtrasWorkView*>(raw_work);

    work->field_014 = 0;
    work->field_018 = 0;
    work->completion = 0;
    work->field_a5b0 = 0;

    unite_func_0022e490(work->list);
    reinterpret_cast<void (*)(void*)>(work->vtable[8])(work);
    engine_func_003acd48();

    void** handle = static_cast<void**>(AsdMem_Alloc(0x100u, 0x100u, 0u, 4u, 1u));
    *reinterpret_cast<void***>(kBibleLegionSkillManagerAddr) = handle;
    handle[0] = work;

    work->calc_task = AsdTask_CreateCalc(
        "BIBLE LEGIONSKILL CALC", 2u, 0u, 0u, kTaskCalcFn0, kTaskCalcFn1, handle);
    work->draw_up_task = AsdTask_CreateDraw(
        "BIBLE LEGIONSKILL UP", 0x6Fu, 1u, 0u, kTaskDrawUpFn, 0u, handle, work->calc_task);
    work->draw_down_task = AsdTask_CreateDraw(
        "BIBLE LEGIONSKILL DOWN", 0xE6u, 1u, 0u, kTaskDrawDownFn, 0u, handle, work->calc_task);

    unite_func_00232800(work->skill_panel, 0x140u, 0u, 0x1Du);
    unite_func_00233600(work->sub_panel);
    shop_func_002333d4(work->sub_panel, 0u);
    shop_func_002333d4(work->sub_panel, 1u);

    void* ui = AsdMemory_func_002c23f8(0x68u);
    if (ui != nullptr) {
        ui = unite_func_002333bc(ui);
        *reinterpret_cast<u32*>(ui) = kUiListVtable;
    }
    work->ui_list = ui;
    *reinterpret_cast<void**>(static_cast<u8*>(ui) + 0x64) = work->skill_panel;

    unite_func_003ab0d0(work);
    unite_func_00233804(work->result_rows, 0x1Du, 0x40Eu, 0xAu);
    work->result_enabled = 1;
    camp_func_0029f10c(0u, 0x323232FFu);
    bibleLegionDraw_func_003ad300();

    work->field_014 = 1;
    work->field_018 = 0;
}
