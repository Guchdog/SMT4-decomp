#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct QcMainState {
    u32 field_00;   // +0x00
    void* work;     // +0x04
    s32 field_08;   // +0x08
    s32 field_0c;   // +0x0C
    s32 field_10;   // +0x10
};
static_assert(offsetof(QcMainState, work) == 0x04);
static_assert(offsetof(QcMainState, field_08) == 0x08);
static_assert(offsetof(QcMainState, field_0c) == 0x0C);
static_assert(offsetof(QcMainState, field_10) == 0x10);
static_assert(sizeof(QcMainState) == 0x14);

struct QcMainWork {
    void* calc_task;  // +0x00
    void* draw_up;    // +0x04
    u8 pad_08[0x04];  // +0x08..+0x0B
    void* draw_down;  // +0x0C
    u8 pad_10[0x08];  // +0x10..+0x17
    u8 flag_18;       // +0x18
    u8 flag_19;       // +0x19
    u8 pad_1a[0x02];  // +0x1A..+0x1B
    u32 field_1c;     // +0x1C
};
static_assert(offsetof(QcMainWork, calc_task) == 0x00);
static_assert(offsetof(QcMainWork, draw_up) == 0x04);
static_assert(offsetof(QcMainWork, draw_down) == 0x0C);
static_assert(offsetof(QcMainWork, flag_18) == 0x18);
static_assert(offsetof(QcMainWork, flag_19) == 0x19);
static_assert(offsetof(QcMainWork, field_1c) == 0x1C);
static_assert(sizeof(QcMainWork) == 0x20);

constexpr u32 kQcMainStateAddr = 0x0044DB88u;

constexpr u32 kCalcCallbackAddr = 0x001A9970u;
constexpr u32 kCalcDrawCallbackAddr = 0x001FE0B4u;
constexpr u32 kDrawUpLCallbackAddr = 0x001FE134u;
constexpr u32 kDrawUpSharedCallbackAddr = 0x001D9510u;
constexpr u32 kDrawDownCallbackAddr = 0x001FE0F8u;

inline void* AsdSound_GetTableEntry(u32 index) {
    return reinterpret_cast<void* (*)(u32)>(0x002C583Cu)(index);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void QcMain_SetTab(s32 value, s32 mode) {
    reinterpret_cast<void (*)(s32, s32)>(0x00343D94u)(value, mode);
}

inline void QcMain_SetFlag(u32 flag, u32 value, u32 mode) {
    reinterpret_cast<void (*)(u32, u32, u32)>(0x002899C4u)(flag, value, mode);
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

extern "C" void h18_001a969c_candidate(const u32* args, u32 mode) {
    (void)AsdSound_GetTableEntry(0u);

    auto* const work = static_cast<QcMainWork*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(QcMainWork), 1u));
    auto* const state = reinterpret_cast<QcMainState*>(
        static_cast<std::uintptr_t>(kQcMainStateAddr));

    state->work = work;
    work->flag_18 = 0u;
    work->field_1c = 0u;
    work->flag_19 = 0u;

    if (args != nullptr) {
        if (mode == 0x0Cu) {
            const s32 first = static_cast<s32>(args[0]);
            if (first != -1) {
                state->field_08 = first;
            }
            state->field_0c = static_cast<s32>(args[1]);
            state->field_10 = static_cast<s32>(args[2]);
        } else if (mode == 4u) {
            state->field_08 = static_cast<s32>(args[0]);
            state->field_0c = 0;
            state->field_10 = 0;
        }
        QcMain_SetTab(state->field_08, 1);
    } else {
        state->field_0c = 0;
        state->field_10 = 1;
        QcMain_SetFlag(0x50u, 1u, 1u);
        QcMain_SetFlag(0x20u, 1u, 1u);
        QcMain_SetFlag(0x5Fu, 1u, 1u);
        QcMain_SetFlag(0x143u, 1u, 1u);
        QcMain_SetFlag(0x157u, 1u, 1u);
    }

    work->calc_task = AsdTask_CreateCalc(
        "QuestCenterMainProc",
        2u,
        0u,
        0u,
        TaskCallback(kCalcCallbackAddr),
        kCalcDrawCallbackAddr,
        TaskUserData(state->work));
    work->draw_up = AsdTask_CreateDraw(
        "QuestCenterDrawUp L",
        0x6Fu,
        1u,
        0u,
        TaskCallback(kDrawUpLCallbackAddr),
        0u,
        TaskUserData(state->work),
        work->calc_task);
    AsdTask_CreateDraw(
        "QuestCenterDrawUp L",
        0x7Du,
        1u,
        0u,
        TaskCallback(kDrawUpSharedCallbackAddr),
        0u,
        TaskUserData(state->work),
        work->calc_task);
    AsdTask_CreateDraw(
        "QuestCenterDrawUp L",
        0xDBu,
        1u,
        0u,
        TaskCallback(kDrawUpSharedCallbackAddr),
        0u,
        TaskUserData(state->work),
        work->calc_task);
    work->draw_down = AsdTask_CreateDraw(
        "QuestCenterDrawDown",
        0xE7u,
        1u,
        0u,
        TaskCallback(kDrawDownCallbackAddr),
        0u,
        TaskUserData(state->work),
        work->calc_task);
}
