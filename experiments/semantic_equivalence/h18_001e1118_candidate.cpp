#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct ScrScriptProcess {
    u8 pad_00[0x108];
    u32 state;  // +0x108
};
static_assert(offsetof(ScrScriptProcess, state) == 0x108);
static_assert(sizeof(ScrScriptProcess) == 0x10C);

struct ClearSaveWork {
    void* calc_task;                // +0x00
    u8 pad_04[0x04];                // +0x04..+0x07
    u8 flag_08;                     // +0x08
    u8 pad_09[0x7F];                // +0x09..+0x87
    u32 script_bf;                  // +0x88
    ScrScriptProcess* script_proc;  // +0x8C
    u32 msg_mbm;                    // +0x90
};
static_assert(offsetof(ClearSaveWork, calc_task) == 0x00);
static_assert(offsetof(ClearSaveWork, flag_08) == 0x08);
static_assert(offsetof(ClearSaveWork, script_bf) == 0x88);
static_assert(offsetof(ClearSaveWork, script_proc) == 0x8C);
static_assert(offsetof(ClearSaveWork, msg_mbm) == 0x90);
static_assert(sizeof(ClearSaveWork) == 0x94);

constexpr u32 kClearSaveWorkPtrAddr = 0x0043DE80u;

constexpr u32 kCalcCallbackAddr = 0x001B0FE0u;
constexpr u32 kCalcUserParam = 0x00206B40u;
constexpr u32 kDrawCallbackAddr = 0x001E1318u;

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
}

inline void AsdMem_Zero(void* dst, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(dst, size);
}

inline void Tbb_EnsureSlotLoaded(u32 slot) {
    reinterpret_cast<void (*)(u32)>(0x002976ACu)(slot);
}

inline void CommonBg_func_00289b4c() {
    reinterpret_cast<void (*)()>(0x00289B4Cu)();
}

inline void ButtonHelp_Init() {
    reinterpret_cast<void (*)()>(0x0028D974u)();
}

inline void ScriptVm_func_00289ae8() {
    reinterpret_cast<void (*)()>(0x00289AE8u)();
}

inline void* ScriptRes_Load(const char* path) {
    return reinterpret_cast<void* (*)(const char*)>(0x002C5E2Cu)(path);
}

inline ScrScriptProcess* scrScriptProcess_func_002972f8(void* script, void* msg) {
    return reinterpret_cast<ScrScriptProcess* (*)(void*, void*)>(0x002972F8u)(script, msg);
}

inline void AsdRow_LoadNow(u32 a0, u32 a1) {
    reinterpret_cast<void (*)(u32, u32)>(0x002C5AB8u)(a0, a1);
}

inline void ClearSave_SetFade(u32 row, u32 alpha) {
    reinterpret_cast<void (*)(u32, u32)>(0x00282E6Cu)(row, alpha);
}

inline void* AsdTask_CreateCalc(
    const char* name,
    u32 prio,
    u32 a2,
    u32 a3,
    void (*calc_cb)(void*),
    u32 a5,
    u32 a6) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, void (*)(void*), u32, u32)>(0x002C5978u)(
        name, prio, a2, a3, calc_cb, a5, a6);
}

inline void* AsdTask_CreateDraw(
    const char* name,
    u32 prio,
    u32 a2,
    u32 a3,
    void (*draw_cb)(void*),
    u32 a5,
    u32 a6,
    void* parent) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, void (*)(void*), u32, u32, void*)>(0x002C4C00u)(
        name, prio, a2, a3, draw_cb, a5, a6, parent);
}

inline void (*TaskCallback(u32 address))(void*) {
    return reinterpret_cast<void (*)(void*)>(static_cast<std::uintptr_t>(address));
}

inline u32 TaskUserData(const void* pointer) {
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(pointer));
}

} // namespace

extern "C" void h18_001e1118_candidate(u32 arg) {
    auto** const g_work = reinterpret_cast<ClearSaveWork**>(
        static_cast<std::uintptr_t>(kClearSaveWorkPtrAddr));

    auto* work = static_cast<ClearSaveWork*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(ClearSaveWork), 1u));
    *g_work = work;
    AsdMem_Zero(work, sizeof(ClearSaveWork));

    if (arg == 0u) {
        (*g_work)->flag_08 = 1u;
    }
    work = *g_work;

    Tbb_EnsureSlotLoaded(0x3Cu);
    CommonBg_func_00289b4c();
    ButtonHelp_Init();
    ScriptVm_func_00289ae8();

    work->script_bf = static_cast<u32>(
        reinterpret_cast<std::uintptr_t>(ScriptRes_Load("clear_save/clearSave.bf")));
    work->msg_mbm = static_cast<u32>(
        reinterpret_cast<std::uintptr_t>(ScriptRes_Load("clear_save/clearSave.mbm")));
    work->script_proc = scrScriptProcess_func_002972f8(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(work->script_bf)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(work->msg_mbm)));
    work->script_proc->state = 2u;
    AsdRow_LoadNow(2u, 0x83u);

    if (work->flag_08 != 0u) {
        ClearSave_SetFade(0u, 0xFFu);
        ClearSave_SetFade(1u, 0xFFu);
    }

    void* const calc_task = AsdTask_CreateCalc(
        "clearSave C",
        2u,
        0u,
        0u,
        TaskCallback(kCalcCallbackAddr),
        kCalcUserParam,
        TaskUserData(*g_work));
    (*g_work)->calc_task = calc_task;

    AsdTask_CreateDraw(
        "clearSave L",
        0x65u,
        0u,
        0u,
        TaskCallback(kDrawCallbackAddr),
        0u,
        TaskUserData(*g_work),
        calc_task);
    AsdTask_CreateDraw(
        "clearSave R",
        0xCCu,
        0u,
        0u,
        TaskCallback(kDrawCallbackAddr),
        0u,
        TaskUserData(*g_work),
        calc_task);
}
