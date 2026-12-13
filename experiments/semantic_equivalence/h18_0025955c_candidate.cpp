#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct EventCommandWork {
    void* calc_task;  // +0x00
    u32 owner;        // +0x04
    f32 value;        // +0x08
    f32 step;         // +0x0C
    u32 field_10;     // +0x10
    u32 frames;       // +0x14
};
static_assert(offsetof(EventCommandWork, calc_task) == 0x00);
static_assert(offsetof(EventCommandWork, owner) == 0x04);
static_assert(offsetof(EventCommandWork, value) == 0x08);
static_assert(offsetof(EventCommandWork, step) == 0x0C);
static_assert(offsetof(EventCommandWork, field_10) == 0x10);
static_assert(offsetof(EventCommandWork, frames) == 0x14);
static_assert(sizeof(EventCommandWork) == 0x18);

constexpr u32 kEventCommandWorkPtrAddr = 0x0043E088u;
constexpr u32 kAsdMemAllocAddr = 0x002C4B84u;
constexpr u32 kAsdTaskCreateCalcAddr = 0x002C5978u;
constexpr u32 kAsdTaskCreateDrawAddr = 0x002C4C00u;
constexpr u32 kEventMessUnderFadeProcAddr = 0x002E21DCu;
constexpr u32 kEventMessUnderFadeProcArgAddr = 0x00317EB8u;
constexpr u32 kEventMessUnderFadeDrawAddr = 0x002E2074u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(kAsdMemAllocAddr)(
        a0, a1, a2, size, flag);
}

inline void* AsdTask_CreateCalc(
    const char* name,
    u32 prio,
    u32 a2,
    u32 a3,
    u32 cb,
    u32 a5,
    void* user_data) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, void*)>(kAsdTaskCreateCalcAddr)(
        name, prio, a2, a3, cb, a5, user_data);
}

inline void* AsdTask_CreateDraw(
    const char* name,
    u32 prio,
    u32 a2,
    u32 a3,
    u32 cb,
    u32 a5,
    void* user_data,
    void* parent) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, void*, void*)>(kAsdTaskCreateDrawAddr)(
        name, prio, a2, a3, cb, a5, user_data, parent);
}

} // namespace

extern "C" void h18_0025955c_candidate(u32 owner, s32 frames, u32 mode, f32 target_val) {
    auto** const work_slot = reinterpret_cast<EventCommandWork**>(
        static_cast<std::uintptr_t>(kEventCommandWorkPtrAddr));
    EventCommandWork* work = *work_slot;
    if (work == nullptr) {
        work = static_cast<EventCommandWork*>(
            AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(EventCommandWork), 1u));
        *work_slot = work;
        work->value = 0.0f;
        work->frames = 0u;
        work->field_10 = 0u;

        void* const calc_task = AsdTask_CreateCalc(
            "EventMessUnderFade_Proc",
            2u,
            0u,
            0u,
            kEventMessUnderFadeProcAddr,
            kEventMessUnderFadeProcArgAddr,
            work);
        work->calc_task = calc_task;
        AsdTask_CreateDraw(
            "EventMessUnderFade_Draw",
            0x80u,
            0u,
            0u,
            kEventMessUnderFadeDrawAddr,
            0u,
            work,
            calc_task);
        AsdTask_CreateDraw(
            "EventMessUnderFade_Draw",
            0xDEu,
            0u,
            0u,
            kEventMessUnderFadeDrawAddr,
            0u,
            work,
            calc_task);
    }

    work->frames = static_cast<u32>(frames);
    work->field_10 = 0u;

    if (mode != 0u) {
        work->owner = owner;
        if (frames == 0) {
            work->value = target_val;
            work->step = 0.0f;
        } else {
            work->value = 0.0f;
            work->step = target_val / static_cast<f32>(frames);
        }
        return;
    }

    if (frames == 0) {
        work->owner = owner;
        work->value = 0.0f;
        work->step = 0.0f;
        return;
    }

    if (work->value == 0.0f) {
        work->owner = owner;
    }
    work->value = target_val;
    work->step = -(target_val / static_cast<f32>(frames));
}
