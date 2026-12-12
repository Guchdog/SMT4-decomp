#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct NaviMainWork {
    void* proc_task;        // +0x0000
    void* down_task;        // +0x0004
    u8 field_008;           // +0x0008
    u8 field_009;           // +0x0009
    u8 field_00a;           // +0x000A
    u8 pad_00b;             // +0x000B
    u32 field_00c;          // +0x000C
    u32 field_010;          // +0x0010
    u32 field_014;          // +0x0014
    f32 field_018;          // +0x0018
    u8 pad_01c[0x0C];       // +0x001C
    u32 field_028;          // +0x0028
    u32 field_02c;          // +0x002C
    u8 pad_030[0x04];       // +0x0030
    f32 field_034;          // +0x0034
    f32 field_038;          // +0x0038
    f32 field_03c;          // +0x003C
    u8 object_040[0x122F0]; // +0x0040
    void* fade_task;        // +0x12330
    u8 fade[0x10];          // +0x12334
};

static_assert(offsetof(NaviMainWork, proc_task) == 0x0000);
static_assert(offsetof(NaviMainWork, down_task) == 0x0004);
static_assert(offsetof(NaviMainWork, field_008) == 0x0008);
static_assert(offsetof(NaviMainWork, field_009) == 0x0009);
static_assert(offsetof(NaviMainWork, field_00a) == 0x000A);
static_assert(offsetof(NaviMainWork, field_00c) == 0x000C);
static_assert(offsetof(NaviMainWork, field_010) == 0x0010);
static_assert(offsetof(NaviMainWork, field_014) == 0x0014);
static_assert(offsetof(NaviMainWork, field_018) == 0x0018);
static_assert(offsetof(NaviMainWork, field_028) == 0x0028);
static_assert(offsetof(NaviMainWork, field_02c) == 0x002C);
static_assert(offsetof(NaviMainWork, field_034) == 0x0034);
static_assert(offsetof(NaviMainWork, field_038) == 0x0038);
static_assert(offsetof(NaviMainWork, field_03c) == 0x003C);
static_assert(offsetof(NaviMainWork, object_040) == 0x0040);
static_assert(offsetof(NaviMainWork, fade_task) == 0x12330);
static_assert(offsetof(NaviMainWork, fade) == 0x12334);
static_assert(sizeof(NaviMainWork) == 0x12344);

constexpr u32 kNaviMainWorkPtrAddr = 0x0044CDF0u;
constexpr u32 kNaviProcUserDataAddr = 0x001A959Cu;
constexpr u32 kNaviProcCallbackAddr = 0x001A95B8u;
constexpr u32 kNaviDownCallbackAddr = 0x001FC480u;
constexpr u32 kNaviFadeDrawCallbackAddr = 0x001FC454u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void engine_func_00399594(void* obj) {
    reinterpret_cast<void (*)(void*)>(0x00399594u)(obj);
}

inline void CommonBg_func_00289b4c() {
    reinterpret_cast<void (*)()>(0x00289B4Cu)();
}

inline u32 Flag_CheckEventBit(u32 bit) {
    return reinterpret_cast<u32 (*)(u32)>(0x002C0BA8u)(bit);
}

inline void ScriptVm_func_00289ae8() {
    reinterpret_cast<void (*)()>(0x00289AE8u)();
}

inline void ButtonHelp_Init() {
    reinterpret_cast<void (*)()>(0x0028D974u)();
}

inline void engine_func_00240e1c(u32 arg1) {
    reinterpret_cast<void (*)(u32)>(0x00240E1Cu)(arg1);
}

inline void* AsdTask_CreateCalc(
    const char* name,
    u32 priority,
    u32 a2,
    u32 a3,
    u32 callback,
    u32 user_word,
    void* work) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, void*)>(0x002C5978u)(
        name, priority, a2, a3, callback, user_word, work);
}

inline void* AsdTask_CreateDraw(
    const char* name,
    u32 tag,
    u32 priority,
    u32 a3,
    u32 callback,
    u32 a5,
    void* work,
    void* parent_task) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, void*, void*)>(0x002C4C00u)(
        name, tag, priority, a3, callback, a5, work, parent_task);
}

inline void engine_func_003c2c58(void* fade, u32 mode) {
    reinterpret_cast<void (*)(void*, u32)>(0x003C2C58u)(fade, mode);
}

inline void engine_func_003c2c20(void* fade, u32 duration, u32 mode) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x003C2C20u)(fade, duration, mode);
}

} // namespace

extern "C" void h18_00291cac_candidate(u32 arg0, u32 arg1) {
    (void)arg0;

    auto** const g_navi_main_work = reinterpret_cast<NaviMainWork**>(
        static_cast<std::uintptr_t>(kNaviMainWorkPtrAddr));

    auto* const work = static_cast<NaviMainWork*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(NaviMainWork), 1u));
    *g_navi_main_work = work;

    work->field_00a = 0u;
    work->field_009 = 0u;
    work->field_00c = 0u;
    work->field_010 = 0u;
    work->field_014 = 0u;
    work->field_018 = 0.0f;
    work->field_02c = 0u;
    work->field_028 = 1u;
    work->field_034 = 1.0f;
    work->field_038 = 0.0f;
    work->field_03c = 0.0f;
    work->field_008 = 0u;

    engine_func_00399594(work->object_040);
    CommonBg_func_00289b4c();
    if (Flag_CheckEventBit(0x16u) == 0u) {
        ScriptVm_func_00289ae8();
    }
    ButtonHelp_Init();
    engine_func_00240e1c(arg1);

    work->proc_task = AsdTask_CreateCalc(
        "NAVI PROC",
        2u,
        0u,
        0u,
        kNaviProcCallbackAddr,
        kNaviProcUserDataAddr,
        work);

    work->down_task = AsdTask_CreateDraw(
        "NAVI DOWN",
        0xE5u,
        1u,
        0u,
        kNaviDownCallbackAddr,
        0u,
        work,
        work->proc_task);

    work->fade_task = AsdTask_CreateDraw(
        "NAVI FADE DRAW",
        0xE6u,
        0u,
        0u,
        kNaviFadeDrawCallbackAddr,
        0u,
        nullptr,
        work->proc_task);

    engine_func_003c2c58(work->fade, 1u);

    NaviMainWork* const current = *g_navi_main_work;
    if (current != nullptr) {
        engine_func_003c2c20(current->fade, 0u, 0u);
    }
}
