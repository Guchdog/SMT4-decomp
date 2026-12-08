#include "types.h"

namespace {

struct Message {
    void* ui;            // +0x000
    void* text;          // +0x004
    u8 field_008;        // +0x008
    u8 pad_009[0x29];    // +0x009..+0x031
    u8 field_032;        // +0x032
    u8 field_033;        // +0x033
    u8 field_034;        // +0x034
    u8 field_035;        // +0x035
    u8 pad_036[0x47];    // +0x036..+0x07C
    u8 field_07d;        // +0x07D
    u8 field_07e;        // +0x07E
    u8 pad_07f[0x25];    // +0x07F..+0x0A3
    u8 layout[0x96D];    // +0x0A4..+0xA10
    u8 field_a11;        // +0xA11
    u8 pad_a12[0x14];    // +0xA12..+0xA25
    u8 field_a26;        // +0xA26
    u8 pad_a27[0x11];    // +0xA27..+0xA37
    s32 field_a38;       // +0xA38
};

static_assert(sizeof(Message) == 0xA3C, "Message must be 0xA3C bytes");

constexpr u32 kMessageSize = 0xA3Cu;
constexpr u32 kCalcCallbackAddr = 0x00114374u;
constexpr u32 kDrawCallbackAddr = 0x00116954u;

constexpr u32 kSpriteTable0Addr = 0x00403D8Cu;
constexpr u32 kSpriteTable1Addr = 0x00403E04u;
constexpr u32 kSpriteTable2Addr = 0x00403E4Cu;
constexpr u32 kSpriteTable3Addr = 0x00403EA0u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 a4) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, a4);
}

inline void AsdMem_Zero(void* dst, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(dst, size);
}

inline void AsdText_ResetGlobals() {
    reinterpret_cast<void (*)()>(0x002BC2C4u)();
}

inline void* AsdScriptText_Create(u32 a0) {
    return reinterpret_cast<void* (*)(u32)>(0x002BDA1Cu)(a0);
}

inline void AsdScriptText_SetColor(void* text, u32 rgba) {
    reinterpret_cast<void (*)(void*, u32)>(0x002BDA10u)(text, rgba);
}

inline void AsdScriptText_SetPlacement(void* text, s32 a1, s32 a2, f32 a3) {
    reinterpret_cast<void (*)(void*, s32, s32, f32)>(0x001182C0u)(text, a1, a2, a3);
}

inline void AsdScriptText_SetChannels(void* text, u32 a1, u32 rgba, f32 a3) {
    reinterpret_cast<void (*)(void*, u32, u32, f32)>(0x002BDA00u)(text, a1, rgba, a3);
}

inline void* AsdTask_CreateCalc(const char* name, u32 prio, u32 a2, u32 a3,
                                u32 callback, u32 a5, void* work) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*)>(
        0x002C5978u)(name, prio, a2, a3, callback, a5, work);
}

inline void* AsdTask_CreateDraw(const char* name, u32 prio, u32 a2, u32 a3,
                                u32 callback, u32 a5, void* work, void* parent) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*, void*)>(
        0x002C4C00u)(name, prio, a2, a3, callback, a5, work, parent);
}

inline void UiSpriteGroup_Init(void* group) {
    reinterpret_cast<void (*)(void*)>(0x002C3344u)(group);
}

inline void UiSpriteGroup_BindTable(void* group, const void* t0, u32 s0,
                                    const void* t1, u32 s1, const void* t2, u32 s2,
                                    u32 a7, u32 a8, const void* t3, u32 s3) {
    reinterpret_cast<void (*)(void*, const void*, u32, const void*, u32,
                              const void*, u32, u32, u32, const void*, u32)>(
        0x002C32F8u)(group, t0, s0, t1, s1, t2, s2, a7, a8, t3, s3);
}

}  // namespace

extern "C" void* h18_002c4c2c_candidate(void) {
    auto* msg = static_cast<Message*>(AsdMem_Alloc(0x100u, 0x100u, 0u, kMessageSize, 1u));
#ifndef MUTANT_SKIP_ZERO
    AsdMem_Zero(msg, kMessageSize);
#endif
    msg->field_a11 = 0x14u;

    AsdText_ResetGlobals();

    void* const text = AsdScriptText_Create(0u);
    msg->text = text;
    AsdScriptText_SetColor(text, 0x320202FFu);
    AsdScriptText_SetPlacement(msg->text, 3, -1, 0.0f);
    AsdScriptText_SetChannels(msg->text, 0u, 0x646464FFu, 0.0f);

    msg->field_008 = 0u;
    msg->field_034 = 0u;
    msg->field_035 = 0u;
    msg->field_a26 = 1u;
    msg->field_032 = 0u;
    msg->field_07d = 0u;
    msg->field_07e = 0u;
    msg->field_033 = 0u;
#ifdef MUTANT_WRONG_FIELD_A38
    msg->field_a38 = -1;
#else
    msg->field_a38 = -2;
#endif

    void* const ui_task = AsdTask_CreateCalc(
        "MESS_C", 2u, 0u, 0u, kCalcCallbackAddr, 0u, msg);
    msg->ui = ui_task;

    AsdTask_CreateDraw(
        "MESS_U LEFT", 0x81u, 0u, 0u, kDrawCallbackAddr, 0u, msg, ui_task);
#ifdef MUTANT_WRONG_RIGHT_PRIO
    AsdTask_CreateDraw(
        "MESS_U RIGHT", 0xDEu, 0u, 0u, kDrawCallbackAddr, 0u, msg, msg->ui);
#else
    AsdTask_CreateDraw(
        "MESS_U RIGHT", 0xDFu, 0u, 0u, kDrawCallbackAddr, 0u, msg, msg->ui);
#endif

    UiSpriteGroup_Init(msg->layout);
    UiSpriteGroup_BindTable(
        msg->layout,
        reinterpret_cast<const void*>(kSpriteTable0Addr), 0x78u,
        reinterpret_cast<const void*>(kSpriteTable1Addr), 0x48u,
        reinterpret_cast<const void*>(kSpriteTable2Addr), 0x54u,
        0u, 0u,
        reinterpret_cast<const void*>(kSpriteTable3Addr), 0x310u);

    return msg;
}
