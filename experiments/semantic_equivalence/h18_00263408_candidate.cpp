#include "types.h"

namespace {

struct AsdListBoxWidget {
    u8 pad_000[0x0C];     // +0x000..+0x00B
    u8 layout[0x28];      // +0x00C..+0x033
    u32 field_34;         // +0x034
    u32 field_38;         // +0x038
    u8 field_3c;          // +0x03C
    u8 pad_03d[0x0B];     // +0x03D..+0x047
    f32 field_48;         // +0x048
    f32 field_4c;         // +0x04C
    f32 field_50;         // +0x050
    f32 field_54;         // +0x054
    u32 field_58;         // +0x058
    u32 field_5c;         // +0x05C
    u8 pad_060[0x08];     // +0x060..+0x067
    u32 field_68;         // +0x068
    u8 pad_06c[0x120];    // +0x06C..+0x18B
};

static_assert(sizeof(AsdListBoxWidget) == 0x18C, "AsdListBoxWidget must be 0x18C bytes");
static_assert(offsetof(AsdListBoxWidget, layout) == 0x0C, "layout offset");
static_assert(offsetof(AsdListBoxWidget, field_34) == 0x34, "field_34 offset");
static_assert(offsetof(AsdListBoxWidget, field_38) == 0x38, "field_38 offset");
static_assert(offsetof(AsdListBoxWidget, field_3c) == 0x3C, "field_3c offset");
static_assert(offsetof(AsdListBoxWidget, field_48) == 0x48, "field_48 offset");
static_assert(offsetof(AsdListBoxWidget, field_4c) == 0x4C, "field_4c offset");
static_assert(offsetof(AsdListBoxWidget, field_50) == 0x50, "field_50 offset");
static_assert(offsetof(AsdListBoxWidget, field_54) == 0x54, "field_54 offset");
static_assert(offsetof(AsdListBoxWidget, field_58) == 0x58, "field_58 offset");
static_assert(offsetof(AsdListBoxWidget, field_5c) == 0x5C, "field_5c offset");
static_assert(offsetof(AsdListBoxWidget, field_68) == 0x68, "field_68 offset");

constexpr u32 kWidgetSize = 0x18Cu;
constexpr u32 kTaskCallback0Addr = 0x001FE590u;
constexpr u32 kTaskCallback1Addr = 0x001FF3A8u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 a4) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, a4);
}

inline void* AsdTask_CreateCalc(const char* kind, const char* name, u32 a2, u32 a3,
                                u32 cb0, u32 cb1, void* work) {
    return reinterpret_cast<void* (*)(const char*, const char*, u32, u32, u32, u32, void*)>(
        0x002C5978u)(kind, name, a2, a3, cb0, cb1, work);
}

inline s32 AsdUi_IsRegistered(void* a) {
    return reinterpret_cast<s32 (*)(void*)>(0x002BF41Cu)(a);
}

inline void AsdProc_Attach(void* a, void* task) {
    reinterpret_cast<void (*)(void*, void*)>(0x002C4460u)(a, task);
}

inline void AsdLayout_Setup(void* layout, s32 a1, s32 a2) {
    reinterpret_cast<void (*)(void*, s32, s32)>(0x00296F18u)(layout, a1, a2);
}

inline void AsdLayout_SetupSlots(void* layout, s32 a1, s32 a2, s32 a3, s32 a4) {
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32)>(0x00296EF8u)(
        layout, a1, a2, a3, a4);
}

}  // namespace

extern "C" void* h18_00263408_candidate(void* a, const char* name, s32 x, s32 y, u32 flags) {
    auto* widget = static_cast<AsdListBoxWidget*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, kWidgetSize, 1u));
#ifndef MUTANT_SKIP_NULL_CHECK
    if (widget == nullptr) {
        return nullptr;
    }
#endif

    void* const task = AsdTask_CreateCalc(
        "AsdListBox", name, 0u, 0u, kTaskCallback0Addr, kTaskCallback1Addr, widget);

#ifndef MUTANT_SKIP_ATTACH
    if (AsdUi_IsRegistered(a) != 0) {
        AsdProc_Attach(a, task);
    }
#endif

    widget->field_3c = static_cast<u8>(flags);
    widget->field_50 = 128.0f;
    widget->field_54 = 128.0f;
    widget->field_48 = static_cast<f32>(x);
    widget->field_4c = static_cast<f32>(y);
#ifdef MUTANT_WRONG_FIELD_38
    widget->field_38 |= 2u;
#else
    widget->field_38 |= 4u;
#endif
    widget->field_5c = 0xDu;
    widget->field_58 = 0xAu;
    widget->field_68 = 0xAu;

    AsdLayout_Setup(widget->layout, 10, 0);
    AsdLayout_SetupSlots(widget->layout, 6, 5, 0x20, 0x20);

    widget->field_34 = 0u;
    return task;
}
