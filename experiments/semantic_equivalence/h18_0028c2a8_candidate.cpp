#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

static constexpr u32 kStatusManagerAddr = 0x0044E140u;
static constexpr u32 kStatusWorkSize = 0x1EBCu;
static constexpr u32 kCalcCb = 0x0018F560u;
static constexpr u32 kDrawBackUpCb = 0x001CDDF8u;
static constexpr u32 kDrawUpCb = 0x001A310Cu;
static constexpr u32 kWidgetTable1 = 0x00407818u;
static constexpr u32 kWidgetTable2 = 0x004078CCu;
static constexpr u32 kWidgetTable3 = 0x0040795Cu;
static constexpr u32 kWidgetStride = 0x8Cu;

struct StatusManager {
    s8 ref_count; // +0x00
    u8 pad_01;    // +0x01
    u8 flag_02;   // +0x02
    u8 pad_03;    // +0x03
    u8* work;     // +0x04
};
static_assert(offsetof(StatusManager, ref_count) == 0x00);
static_assert(offsetof(StatusManager, flag_02) == 0x02);
static_assert(offsetof(StatusManager, work) == 0x04);

inline StatusManager& GlobalStatusManager() {
    return *reinterpret_cast<StatusManager*>(kStatusManagerAddr);
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void AsdMem_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(ptr, size);
}

inline void* AsdTask_CreateCalc(
    const char* name, u32 prio, u32 a2, u32 a3, u32 cb, u32 ctx, void* user) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*)>(
        0x002C5978u)(name, prio, a2, a3, cb, ctx, user);
}

inline void* AsdTask_CreateDraw(
    const char* name, u32 prio, u32 a2, u32 a3, u32 cb, u32 a5, void* user, void* parent) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*, void*)>(
        0x002C4C00u)(name, prio, a2, a3, cb, a5, user, parent);
}

inline void StatusDown_Init() {
    reinterpret_cast<void (*)()>(0x002D931Cu)();
}

inline void StatusOwner_Init0(void* owner) {
    reinterpret_cast<void (*)(void*)>(0x002C3344u)(owner);
}

inline void StatusOwner_Init1(
    void* owner,
    u32 t1,
    u32 c1,
    u32 t2,
    u32 c2,
    u32 z0,
    u32 z1,
    u32 z2,
    u32 z3,
    u32 t3,
    u32 c3) {
    reinterpret_cast<void (*)(
        void*, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32)>(0x002C32F8u)(
        owner, t1, c1, t2, c2, z0, z1, z2, z3, t3, c3);
}

inline void Widget_Setup(
    void* widget, u32 group, u32 index, void* owner, f32 scale, u32 flag) {
    reinterpret_cast<void (*)(void*, u32, u32, void*, f32, u32)>(0x002BDB2Cu)(
        widget, group, index, owner, scale, flag);
}

inline void Widget_BindA(void* widget, u32 kind, u32 extra) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x002BDAC0u)(widget, kind, extra);
}

inline void Widget_BindB(void* widget, u32 kind) {
    reinterpret_cast<void (*)(void*, u32)>(0x002BF030u)(widget, kind);
}

inline void Widget_BindC(void* widget, u32 kind, u32 extra) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x002AF854u)(widget, kind, extra);
}

template <typename T>
inline T& FieldAt(u8* base, u32 offset) {
    return *reinterpret_cast<T*>(base + offset);
}

} // namespace

extern "C" void h18_0028c2a8_candidate() {
    StatusManager& mgr = GlobalStatusManager();
    if (mgr.ref_count > 0) {
        mgr.ref_count = static_cast<s8>(static_cast<u8>(mgr.ref_count) + 1u);
        return;
    }

    u8* work = mgr.work;
    if (work == nullptr) {
        work = static_cast<u8*>(AsdMem_Alloc(0x100u, 0x100u, 0u, kStatusWorkSize, 1u));
        mgr.work = work;
    }

    AsdMem_Zero(work, kStatusWorkSize);

    void* const calc_task = AsdTask_CreateCalc(
        "Status Calc", 2u, 0u, 0u, kCalcCb, 0u, nullptr);
    FieldAt<void*>(work, 0x00u) = calc_task;

    AsdTask_CreateDraw(
        "Status DrawBackUpLeft", 0x65u, 0u, 0u, kDrawBackUpCb, 0u, nullptr, FieldAt<void*>(work, 0x00u));
    AsdTask_CreateDraw(
        "Status DrawBackUpRight", 0xCCu, 0u, 0u, kDrawBackUpCb, 0u, nullptr, FieldAt<void*>(work, 0x00u));
    AsdTask_CreateDraw(
        "Status DrawUpLeft", 0x7Du, 0u, 0u, kDrawUpCb, 0u, nullptr, FieldAt<void*>(work, 0x00u));
    AsdTask_CreateDraw(
        "Status DrawUpRight", 0xDBu, 0u, 0u, kDrawUpCb, 0u, nullptr, FieldAt<void*>(work, 0x00u));

    StatusDown_Init();

    work = mgr.work;
    FieldAt<u16>(work, 0x12FCu) = 0u;
    FieldAt<u16>(work, 0x12FEu) = 0xFFFFu;
    FieldAt<u8>(work, 0x12EFu) = 0xFFu;
    FieldAt<u8>(work, 0x12F4u) = 0u;
    FieldAt<u8>(work, 0x1EB8u) = 1u;
    mgr.flag_02 = 0u;
    FieldAt<u8>(work, 0x1EB9u) = 1u;
    FieldAt<u8>(work, 0x1E61u) = 1u;
    FieldAt<u8>(work, 0x1E60u) = 0u;
    FieldAt<u8>(work, 0x1E63u) = 0u;
    FieldAt<u32>(work, 0x12DCu) = 1u;
    FieldAt<u8>(work, 0x1E7Cu) = 0u;
    FieldAt<u8>(work, 0x1E7Du) = 0u;

    u8* const owner = work + 0x24u;
    StatusOwner_Init0(owner);
    StatusOwner_Init1(
        owner,
        kWidgetTable1,
        0xB4u,
        kWidgetTable2,
        0x90u,
        0u,
        0u,
        0u,
        0u,
        kWidgetTable3,
        0x348u);

    Widget_Setup(work + 0x38Cu, 0x17u, 0u, owner, 1.0f, 1u);
    Widget_BindA(work + 0x38Cu, 1u, 0u);

    Widget_Setup(work + 0x418u, 0x1Au, 1u, owner, 1.0f, 1u);
    Widget_BindB(work + 0x418u, 0u);

    Widget_Setup(work + 0x4A4u, 0x1Au, 2u, owner, 1.0f, 1u);
    Widget_BindB(work + 0x4A4u, 1u);

    Widget_Setup(work + 0x530u, 0x1Au, 0u, owner, 1.0f, 1u);
    Widget_BindB(work + 0x530u, 2u);

    Widget_Setup(work + 0x5BCu, 0x1Au, 0u, owner, 1.0f, 1u);
    Widget_BindA(work + 0x5BCu, 7u, 0u);

    for (u32 i = 0; i < 10u; ++i) {
        u8* const w0 = work + 0x7ECu + i * kWidgetStride;
        Widget_Setup(w0, 0x1Au, 0u, owner, 1.0f, 1u);
        Widget_BindA(w0, 4u, 0u);

        u8* const w1 = work + 0xD64u + i * kWidgetStride;
        Widget_Setup(w1, 0x1Au, 0u, owner, 1.0f, 1u);
        Widget_BindA(w1, 1u, 0u);
    }

    Widget_Setup(work + 0x044u, 0x1Au, 0u, owner, 1.0f, 1u);
    Widget_BindA(work + 0x044u, 6u, 0u);

    Widget_Setup(work + 0x15Cu, 0x1Au, 0u, owner, 1.0f, 1u);
    Widget_BindC(work + 0x15Cu, 4u, 0u);

    Widget_Setup(work + 0x1E8u, 0x1Au, 0u, owner, 1.0f, 1u);
    Widget_BindB(work + 0x1E8u, 6u);

    Widget_Setup(work + 0x274u, 0x1Au, 0u, owner, 1.0f, 1u);
    Widget_BindB(work + 0x274u, 7u);

    Widget_Setup(work + 0x300u, 0x1Au, 0u, owner, 1.0f, 1u);
    Widget_BindB(work + 0x300u, 8u);

    Widget_Setup(work + 0x0D0u, 0x1Au, 0u, owner, 1.0f, 1u);
    Widget_BindB(work + 0x0D0u, 4u);

    Widget_Setup(work + 0x648u, 0x1Au, 0u, owner, 1.0f, 1u);
    Widget_BindA(work + 0x648u, 8u, 0u);

    Widget_Setup(work + 0x6D4u, 0x1Au, 0u, owner, 1.0f, 1u);
    Widget_BindA(work + 0x6D4u, 9u, 0u);

    Widget_Setup(work + 0x760u, 0x1Au, 0u, owner, 1.0f, 1u);
    Widget_BindB(work + 0x760u, 5u);

    mgr.ref_count = static_cast<s8>(static_cast<u8>(mgr.ref_count) + 1u);
}
