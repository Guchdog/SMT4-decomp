#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct EventEffectWork {
    void* calc_task;      // +0x00
    void* draw_up_left;   // +0x04
    void* draw_up_right;  // +0x08
    u32 field_0c;         // +0x0C
    u32 field_10;         // +0x10
    f32 field_14;         // +0x14
    u8 flag_18;           // +0x18
    u8 pad_19[0x03];      // +0x19..+0x1C
};
static_assert(offsetof(EventEffectWork, field_0c) == 0x0C);
static_assert(offsetof(EventEffectWork, field_10) == 0x10);
static_assert(offsetof(EventEffectWork, field_14) == 0x14);
static_assert(offsetof(EventEffectWork, flag_18) == 0x18);
static_assert(sizeof(EventEffectWork) == 0x1C);

struct BlinkFadeTexture {
    u32 key;          // +0x00
    u32 row;          // +0x04
    u8 res_loaded;    // +0x08
    u8 table_loaded;  // +0x09
    u8 pad_0a[0x02];  // +0x0A..+0x0C
};
static_assert(offsetof(BlinkFadeTexture, row) == 0x04);
static_assert(offsetof(BlinkFadeTexture, res_loaded) == 0x08);
static_assert(offsetof(BlinkFadeTexture, table_loaded) == 0x09);
static_assert(sizeof(BlinkFadeTexture) == 0x0C);

constexpr u32 kEventEffectWorkPtrAddr = 0x0043DEE8u;
constexpr u32 kBlinkFadeTexturesAddr = 0x0043DF00u;
constexpr u32 kBlinkFadeCalcCbAddr = 0x00222428u;
constexpr u32 kBlinkFadeDrawCbAddr = 0x002221F0u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void* AsdTask_CreateCalc(
    const char* name, u32 a1, u32 a2, u32 a3, u32 cb, u32 s1, u32 s2) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, u32)>(0x002C5978u)(
        name, a1, a2, a3, cb, s1, s2);
}

inline void* AsdTask_CreateDraw(
    const char* name, u32 a1, u32 a2, u32 a3, u32 cb, u32 s1, u32 s2, void* parent) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, u32, void*)>(0x002C4C00u)(
        name, a1, a2, a3, cb, s1, s2, parent);
}

inline u32 AsdTMTexTable_IsGroupLoaded(u32 key) {
    return reinterpret_cast<u32 (*)(u32)>(0x0024BD24u)(key);
}

inline void AsdTMTexTable_LoadGroup(u32 key, u32 arg1) {
    reinterpret_cast<void (*)(u32, u32)>(0x002C5B04u)(key, arg1);
}

inline u32 AsdRes_IsLoaded(u32 key, u32 row) {
    return reinterpret_cast<u32 (*)(u32, u32)>(0x002A63F8u)(key, row);
}

inline void AsdRes_Request(u32 key, u32 row) {
    reinterpret_cast<void (*)(u32, u32)>(0x002A6214u)(key, row);
}

} // namespace

extern "C" void h18_0030a4fc_candidate() {
    auto** const g_work = reinterpret_cast<EventEffectWork**>(
        static_cast<std::uintptr_t>(kEventEffectWorkPtrAddr));
    auto* const textures = reinterpret_cast<BlinkFadeTexture*>(
        static_cast<std::uintptr_t>(kBlinkFadeTexturesAddr));

    if (*g_work == nullptr) {
        *g_work = static_cast<EventEffectWork*>(
            AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(EventEffectWork), 1u));
    }
    EventEffectWork* const work = *g_work;

    work->calc_task = nullptr;
    work->draw_up_left = nullptr;
    work->draw_up_right = nullptr;
    work->field_0c = 0u;
    work->field_10 = 0u;
    work->field_14 = 0.0f;
    work->flag_18 = 0u;
    work->pad_19[0] = 0u;
    work->pad_19[1] = 0u;
    work->pad_19[2] = 0u;

    work->calc_task = AsdTask_CreateCalc(
        "BlinkFade Calc", 1u, 0u, 0u, kBlinkFadeCalcCbAddr, 0u, 0u);
    AsdTask_CreateDraw(
        "BlinkFade DrawUpLeft", 0x81u, 0u, 0u, kBlinkFadeDrawCbAddr, 0u, 0u, work->calc_task);
    AsdTask_CreateDraw(
        "BlinkFade DrawUpRight", 0xDFu, 0u, 0u, kBlinkFadeDrawCbAddr, 0u, 0u, work->calc_task);

    work->field_10 = 0u;
    work->draw_up_right = nullptr;
    work->flag_18 = 0u;
    work->field_14 = 1.0f;
    work->field_0c = 0x28u;

    for (s32 i = 0; i < 2; ++i) {
        BlinkFadeTexture* const texture = &textures[i];
        if (AsdTMTexTable_IsGroupLoaded(texture->key) == 0u) {
            AsdTMTexTable_LoadGroup(texture->key, 0u);
            texture->table_loaded = 1u;
        }
        if (AsdRes_IsLoaded(texture->key, texture->row) == 0u) {
            AsdRes_Request(texture->key, texture->row);
            texture->res_loaded = 1u;
        }
    }
}
