#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct NameMainWork {
    void* proc_task;          // +0x00: "NameMainProc" task handle
    u8 pad_04[0x04];          // +0x04..+0x08
    void* draw_down_task;     // +0x08: "NameDrawDown" task handle
    u8 pad_0c[0x04];          // +0x0C..+0x10
    u8 text_input_buf[0x100]; // +0x10..+0x110
    u8 raw[0x960 - 0x110];    // +0x110..+0x960
};
static_assert(offsetof(NameMainWork, proc_task) == 0x00);
static_assert(offsetof(NameMainWork, draw_down_task) == 0x08);
static_assert(offsetof(NameMainWork, text_input_buf) == 0x10);
static_assert(sizeof(NameMainWork) == 0x960);

struct NameMainManager {
    void* unk_00;       // +0x00
    NameMainWork* work; // +0x04
};
static_assert(offsetof(NameMainManager, unk_00) == 0x00);
static_assert(offsetof(NameMainManager, work) == 0x04);

constexpr u32 kNameMainManagerAddr = 0x0044D180u;
constexpr u32 kNameMainProcCalcCb = 0x001D947Cu;
constexpr u32 kNameMainProcDrawCb = 0x0021F1ACu;
constexpr u32 kNameDrawUpCb = 0x001FE08Cu;
constexpr u32 kNameDrawDownCb = 0x0021F1C4u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void TextInput_InitDefault(u8* buf) {
    reinterpret_cast<void (*)(u8*)>(0x003986C0u)(buf);
}

inline void TextInput_InitWithMode(u8* buf, s32 mode) {
    reinterpret_cast<void (*)(u8*, s32)>(0x003986C8u)(buf, mode);
}

inline void* AsdTask_CreateCalc(
    const char* name,
    u32 prio,
    u32 a2,
    u32 a3,
    u32 calc_cb,
    u32 draw_cb,
    NameMainWork* work) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, NameMainWork*)>(0x002C5978u)(
        name, prio, a2, a3, calc_cb, draw_cb, work);
}

inline void* AsdTask_CreateDraw(
    const char* name,
    u32 prio,
    u32 a2,
    u32 a3,
    u32 draw_cb,
    u32 a5,
    NameMainWork* work,
    void* parent) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, NameMainWork*, void*)>(0x002C4C00u)(
        name, prio, a2, a3, draw_cb, a5, work, parent);
}

} // namespace

extern "C" void h18_001d374c_candidate(const s32* mode_ptr, s32 /*unused*/) {
    auto* const mgr = reinterpret_cast<NameMainManager*>(
        static_cast<std::uintptr_t>(kNameMainManagerAddr));

    auto* const work = static_cast<NameMainWork*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(NameMainWork), 1u));
    mgr->work = work;

    if (mode_ptr != nullptr) {
        TextInput_InitWithMode(
            work->text_input_buf, static_cast<s32>(static_cast<s8>(*mode_ptr)));
    } else {
        TextInput_InitDefault(work->text_input_buf);
    }

    work->proc_task = AsdTask_CreateCalc(
        "NameMainProc", 2u, 0u, 0u, kNameMainProcCalcCb, kNameMainProcDrawCb, mgr->work);

    if (mode_ptr != nullptr && *mode_ptr == 1) {
        AsdTask_CreateDraw(
            "NameDrawUp", 0x80u, 1u, 0u, kNameDrawUpCb, 0u, mgr->work, work->proc_task);
        AsdTask_CreateDraw(
            "NameDrawUp", 0xDEu, 1u, 0u, kNameDrawUpCb, 0u, mgr->work, work->proc_task);
    } else {
        AsdTask_CreateDraw(
            "NameDrawUp", 0x7Au, 1u, 0u, kNameDrawUpCb, 0u, mgr->work, work->proc_task);
        AsdTask_CreateDraw(
            "NameDrawUp", 0xD8u, 1u, 0u, kNameDrawUpCb, 0u, mgr->work, work->proc_task);
    }

    work->draw_down_task = AsdTask_CreateDraw(
        "NameDrawDown", 0xE6u, 1u, 0u, kNameDrawDownCb, 0u, mgr->work, work->proc_task);
}
