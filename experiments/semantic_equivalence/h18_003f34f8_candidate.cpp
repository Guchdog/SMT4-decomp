#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct BattleMsgBuffer {
    u32 vtable;      // +0x00
    u32 field_04;    // +0x04
    u32 field_08;    // +0x08
    u32 field_0c;    // +0x0C
    u32 field_10;    // +0x10
    u32 field_14;    // +0x14
    u8 pad_18[0x0C]; // +0x18..+0x23 (preserved)
    u32 field_24;    // +0x24
    u8 pad_28[0x08]; // +0x28..+0x2F (preserved)
    u32 field_30;    // +0x30
    u32 field_34;    // +0x34
    s32 field_38;    // +0x38
};
static_assert(offsetof(BattleMsgBuffer, vtable) == 0x00);
static_assert(offsetof(BattleMsgBuffer, field_24) == 0x24);
static_assert(offsetof(BattleMsgBuffer, field_30) == 0x30);
static_assert(offsetof(BattleMsgBuffer, field_38) == 0x38);
static_assert(sizeof(BattleMsgBuffer) == 0x3C);

constexpr u32 kMsgArrayAddr = 0x004D43E0u;
constexpr u32 kMsgElemCtorAddr = 0x0035619Cu;
constexpr u32 kGlobalFlagAddr = 0x0044E660u;
constexpr u32 kGlobalObjAddr = 0x004D43D0u;

constexpr u32 kObj1Addr = 0x004D431Cu;
constexpr u32 kObj2Addr = 0x004D4358u;
constexpr u32 kObj3Addr = 0x004D4394u;

constexpr u32 kBuf1Addr = 0x004306C0u;
constexpr u32 kBuf2Addr = 0x004307C0u;
constexpr u32 kBuf3Addr = 0x004308C0u;

constexpr u32 kVtableAddr = 0x00420B9Cu;
constexpr u32 kDtorAddr = 0x0014DBD0u;
constexpr u32 kDsoHandleAddr = 0x00100000u;

inline void* Ui_VecCtorNoCookieNoDtor(
    void* ptr, const void* ctor, u32 stride, u32 count) {
    // 0x002C5F58 is Thumb; bit 0 must be set for ARMv6K blx interworking.
    return reinterpret_cast<void* (*)(void*, const void*, u32, u32)>(
        0x002C5F58u | 1u)(ptr, ctor, stride, count);
}

inline void Ui_InitSubObj(void* dst) {
    reinterpret_cast<void (*)(void*)>(0x002C3B00u)(dst);
}

inline void Ui_InitMsgBuffer(
    BattleMsgBuffer* dst, u32 count, const void* backing, u32 stride, u32 a4, u32 a5) {
    reinterpret_cast<void (*)(BattleMsgBuffer*, u32, const void*, u32, u32, u32)>(
        0x002A4E50u)(dst, count, backing, stride, a4, a5);
}

inline void Engine_AeabiAtexit(void* obj, u32 dtor, u32 dso_handle) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x00225E4Cu)(obj, dtor, dso_handle);
}

void init_battle_msg_buffer(
    BattleMsgBuffer* obj, u32 count, u32 backing_addr, u32 stride) {
    obj->field_04 = 0u;
    obj->field_08 = 0u;
    obj->field_0c = 0u;
    obj->field_10 = 0u;
    obj->field_14 = 0u;
    obj->field_24 = 0u;
    obj->field_30 = 0u;
    obj->field_34 = 0u;
    obj->field_38 = -1;
    obj->vtable = kVtableAddr;
    Ui_InitMsgBuffer(
        obj,
        count,
        reinterpret_cast<const void*>(static_cast<std::uintptr_t>(backing_addr)),
        stride,
        4u,
        0u);
    Ui_InitSubObj(&obj->field_30);
}

} // namespace

extern "C" void h18_003f34f8_candidate() {
    Ui_VecCtorNoCookieNoDtor(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(kMsgArrayAddr)),
        reinterpret_cast<const void*>(static_cast<std::uintptr_t>(kMsgElemCtorAddr)),
        0x10u,
        0x20u);

    *reinterpret_cast<u32*>(static_cast<std::uintptr_t>(kGlobalFlagAddr)) = 0u;
    *reinterpret_cast<u32*>(static_cast<std::uintptr_t>(kGlobalObjAddr)) = 0u;
    Ui_InitSubObj(reinterpret_cast<void*>(static_cast<std::uintptr_t>(kGlobalObjAddr)));

    init_battle_msg_buffer(
        reinterpret_cast<BattleMsgBuffer*>(static_cast<std::uintptr_t>(kObj1Addr)),
        0x10u,
        kBuf1Addr,
        0x100u);
    init_battle_msg_buffer(
        reinterpret_cast<BattleMsgBuffer*>(static_cast<std::uintptr_t>(kObj2Addr)),
        8u,
        kBuf2Addr,
        0x100u);
    init_battle_msg_buffer(
        reinterpret_cast<BattleMsgBuffer*>(static_cast<std::uintptr_t>(kObj3Addr)),
        8u,
        kBuf3Addr,
        0x80u);

    Engine_AeabiAtexit(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(kObj3Addr)),
        kDtorAddr,
        kDsoHandleAddr);
}
