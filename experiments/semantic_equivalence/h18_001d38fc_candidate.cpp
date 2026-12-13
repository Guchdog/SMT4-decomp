#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct OnesRoomWork {
    void* calc_task;    // +0x00
    void* bf_data;      // +0x04
    void* script_proc;  // +0x08
    void* mbm_data;     // +0x0C
    u8 flag_10;         // +0x10
    u8 flag_11;         // +0x11
    u8 pad_12[2];       // +0x12..+0x14
};
static_assert(offsetof(OnesRoomWork, calc_task) == 0x00);
static_assert(offsetof(OnesRoomWork, bf_data) == 0x04);
static_assert(offsetof(OnesRoomWork, script_proc) == 0x08);
static_assert(offsetof(OnesRoomWork, mbm_data) == 0x0C);
static_assert(offsetof(OnesRoomWork, flag_10) == 0x10);
static_assert(offsetof(OnesRoomWork, flag_11) == 0x11);
static_assert(sizeof(OnesRoomWork) == 0x14);

struct OnesRoomManager {
    OnesRoomWork* work;  // +0x00
};
static_assert(sizeof(OnesRoomManager) == 0x04);

constexpr u32 kOnesRoomManagerAddr = 0x0044D1C8u;
constexpr u32 kOnesRoomCalcInitAddr = 0x001A95F4u;
constexpr u32 kOnesRoomCalcProcAddr = 0x001FC4BCu;

inline void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        a0, a1, a2, size, flag);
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

inline void script_vm_func_002b8b78(u32 val) {
    reinterpret_cast<void (*)(u32)>(0x002B8B78u)(val);
}

inline void* script_vm_func_002c5e2c(const char* path) {
    return reinterpret_cast<void* (*)(const char*)>(0x002C5E2Cu)(path);
}

inline u8* scrScriptProcess_func_002972f8(void* bf_data, void* mbm_data) {
    return reinterpret_cast<u8* (*)(void*, void*)>(0x002972F8u)(bf_data, mbm_data);
}

inline void scrScriptProcess_func_002971e4(void* script_proc, u32 mode) {
    reinterpret_cast<void (*)(void*, u32)>(0x002971E4u)(script_proc, mode);
}

inline void AocMode_Set_00282e6c(u32 screen, u32 value) {
    reinterpret_cast<void (*)(u32, u32)>(0x00282E6Cu)(screen, value);
}

inline void* AsdTask_CreateCalc(
    const char* name,
    u32 tag,
    u32 a2,
    u32 a3,
    u32 fn0,
    u32 fn1,
    OnesRoomWork* work) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, OnesRoomWork*)>(0x002C5978u)(
        name, tag, a2, a3, fn0, fn1, work);
}

} // namespace

extern "C" void h18_001d38fc_candidate(void* arg0, s32 arg1) {
    (void)arg1;

    auto* const mgr = reinterpret_cast<OnesRoomManager*>(
        static_cast<std::uintptr_t>(kOnesRoomManagerAddr));
    auto* const work = static_cast<OnesRoomWork*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(OnesRoomWork), 1u));
    mgr->work = work;

    work->calc_task = nullptr;
    work->bf_data = nullptr;
    work->script_proc = nullptr;
    work->mbm_data = nullptr;
    work->flag_10 = (arg0 == nullptr) ? 1u : 0u;
    work->flag_11 = 0u;
    work->pad_12[0] = 0u;
    work->pad_12[1] = 0u;

    CommonBg_func_00289b4c();
    ButtonHelp_Init();
    ScriptVm_func_00289ae8();
    script_vm_func_002b8b78(0xA2u);

    work->bf_data = script_vm_func_002c5e2c("ones_room/onesRoom.bf");
    work->mbm_data = script_vm_func_002c5e2c("ones_room/onesRoom.mbm");

    u8* const proc = scrScriptProcess_func_002972f8(work->bf_data, work->mbm_data);
    work->script_proc = proc;
    *reinterpret_cast<u32*>(proc + 0x108) = 2u;

    scrScriptProcess_func_002971e4(work->script_proc, 0u);

    const u8 flag = work->flag_10;
    work->flag_11 = 0u;
    if (flag != 0u) {
        AocMode_Set_00282e6c(0u, 0xFFu);
        AocMode_Set_00282e6c(1u, 0xFFu);
    }

    void* const task = AsdTask_CreateCalc(
        "onesRoom C",
        2u,
        0u,
        0u,
        kOnesRoomCalcInitAddr,
        kOnesRoomCalcProcAddr,
        mgr->work);
    mgr->work->calc_task = task;
}
