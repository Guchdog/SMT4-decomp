#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct MapMainWork {
    void* calc_task;       // +0x00
    void* draw_task;       // +0x04
    u8 pad_08[0x04];       // +0x08..+0x0B
    u8 field_00c;          // +0x0C
    u8 field_00d;          // +0x0D
    u8 field_00e;          // +0x0E
    u8 field_00f;          // +0x0F
    u8 field_010;          // +0x10
    u8 field_011;          // +0x11
    u8 field_012;          // +0x12
    u8 field_013;          // +0x13
    u8 field_014;          // +0x14
    u8 pad_15[0x03];       // +0x15..+0x17
    u32 field_018;         // +0x18
    u8 field_01c;          // +0x1C
    u8 field_01d;          // +0x1D
    u8 field_01e;          // +0x1E
    u8 field_01f;          // +0x1F
    u8 field_020;          // +0x20
    u8 pad_21[0x03];       // +0x21..+0x23
    u32 field_024;         // +0x24
    u32 field_028;         // +0x28
    u32 field_02c;         // +0x2C
    u32 field_030;         // +0x30
    u32 field_034;         // +0x34
    u8 pad_38[0x04];       // +0x38..+0x3B
    u8 field_03c;          // +0x3C
    u8 field_03d;          // +0x3D
    u8 pad_3e[0x02];       // +0x3E..+0x3F
    u32 field_040;         // +0x40
    u8 pad_44[0x02];       // +0x44..+0x45
    u8 field_046;          // +0x46
    u8 field_047;          // +0x47
    u8 field_048;          // +0x48
    u8 pad_49[0x5F];       // +0x49..+0xA7
    u32 field_0a8;         // +0xA8
    u32 field_0ac;         // +0xAC
    u8 pad_b0[0x04];       // +0xB0..+0xB3
    u32 field_0b4;         // +0xB4
    u8 field_0b8;          // +0xB8
    u8 field_0b9;          // +0xB9
    u8 pad_ba[0x0A];       // +0xBA..+0xC3
    u32 field_0c4;         // +0xC4
};

static_assert(offsetof(MapMainWork, calc_task) == 0x00);
static_assert(offsetof(MapMainWork, draw_task) == 0x04);
static_assert(offsetof(MapMainWork, field_00c) == 0x0C);
static_assert(offsetof(MapMainWork, field_00d) == 0x0D);
static_assert(offsetof(MapMainWork, field_014) == 0x14);
static_assert(offsetof(MapMainWork, field_018) == 0x18);
static_assert(offsetof(MapMainWork, field_01c) == 0x1C);
static_assert(offsetof(MapMainWork, field_020) == 0x20);
static_assert(offsetof(MapMainWork, field_024) == 0x24);
static_assert(offsetof(MapMainWork, field_028) == 0x28);
static_assert(offsetof(MapMainWork, field_02c) == 0x2C);
static_assert(offsetof(MapMainWork, field_030) == 0x30);
static_assert(offsetof(MapMainWork, field_034) == 0x34);
static_assert(offsetof(MapMainWork, field_03c) == 0x3C);
static_assert(offsetof(MapMainWork, field_03d) == 0x3D);
static_assert(offsetof(MapMainWork, field_040) == 0x40);
static_assert(offsetof(MapMainWork, field_046) == 0x46);
static_assert(offsetof(MapMainWork, field_047) == 0x47);
static_assert(offsetof(MapMainWork, field_048) == 0x48);
static_assert(offsetof(MapMainWork, field_0a8) == 0xA8);
static_assert(offsetof(MapMainWork, field_0ac) == 0xAC);
static_assert(offsetof(MapMainWork, field_0b4) == 0xB4);
static_assert(offsetof(MapMainWork, field_0b8) == 0xB8);
static_assert(offsetof(MapMainWork, field_0b9) == 0xB9);
static_assert(offsetof(MapMainWork, field_0c4) == 0xC4);
static_assert(sizeof(MapMainWork) == 0xC8);

constexpr u32 kMapMainWorkPtrAddr = 0x00447E28u;
constexpr u32 kMapRuntimeStateAddr = 0x0049F91Cu;
constexpr u32 kMapCalcCallbackAddr = 0x001B7E78u;
constexpr u32 kMapCalcUserData = 0x0020FD2Cu;
constexpr u32 kMapDrawCallbackAddr = 0x001E9414u;
constexpr u32 kMapDrawUserData = 0x002CA688u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline u8* UiEngine_GetContext() {
    return reinterpret_cast<u8* (*)()>(0x002C2B1Cu)();
}

inline void FrameTex_func_00280d30(u32 arg0) {
    reinterpret_cast<void (*)(u32)>(0x00280D30u)(arg0);
}

inline void mapEpl_func_00192298() {
    reinterpret_cast<void (*)()>(0x00192298u)();
}

inline void engine_func_001b4664() {
    reinterpret_cast<void (*)()>(0x001B4664u)();
}

inline void engine_func_001b3ca0() {
    reinterpret_cast<void (*)()>(0x001B3CA0u)();
}

inline void engine_func_00192320() {
    reinterpret_cast<void (*)()>(0x00192320u)();
}

inline void engine_func_0018ab7c() {
    reinterpret_cast<void (*)()>(0x0018AB7Cu)();
}

inline void engine_func_001923d0() {
    reinterpret_cast<void (*)()>(0x001923D0u)();
}

inline void engine_func_001a8b64() {
    reinterpret_cast<void (*)()>(0x001A8B64u)();
}

inline void* AsdTask_CreateCalc(
    const char* name, u32 a1, u32 a2, u32 a3, u32 callback, u32 user0, u32 user1) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, u32)>(
        0x002C5978u)(name, a1, a2, a3, callback, user0, user1);
}

inline void* AsdTask_CreateDraw(
    const char* name, u32 tag, u32 a2, u32 a3, u32 callback, u32 user0, u32 user1, void* parent) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, u32, void*)>(
        0x002C4C00u)(name, tag, a2, a3, callback, user0, user1, parent);
}

} // namespace

extern "C" void h18_001b4410_candidate() {
    auto* const work = static_cast<MapMainWork*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapMainWork), 1u));
    *reinterpret_cast<MapMainWork**>(static_cast<std::uintptr_t>(kMapMainWorkPtrAddr)) = work;

    u8* const engine = UiEngine_GetContext();
    FrameTex_func_00280d30(1u);

    work->field_00d = 0u;
    work->field_00e = 0u;
    work->field_00f = 0u;
    work->field_010 = 0u;
    work->field_011 = 0u;
    work->field_012 = 0u;
    work->field_013 = 0u;
    work->field_014 = 0u;
    work->field_018 = 0u;
    work->field_01c = 0u;
    work->field_01d = 0u;
    work->field_01e = 0u;
    work->field_01f = 0u;
    work->field_020 = 0u;
    work->field_03d = 0u;
    work->field_040 = 0u;
    work->field_024 = 0u;
    work->field_028 = 0u;
    work->field_02c = 1u;
    work->field_034 = 0u;
    work->field_030 = 1u;
    work->field_03c = 0u;
    work->field_047 = 1u;
    work->field_048 = 0u;
    work->field_046 = 0u;

    mapEpl_func_00192298();
    engine_func_001b4664();
    engine_func_001b3ca0();
    engine_func_00192320();
    engine_func_0018ab7c();
    engine_func_001923d0();
    engine_func_001a8b64();

    work->field_0a8 = 0x1C2u;
    work->field_0ac = 0u;
    work->field_0b4 = 0u;
    work->field_0b8 = 0u;
    work->field_0b9 = 0u;

    auto* const runtime_state = reinterpret_cast<u8*>(
        static_cast<std::uintptr_t>(kMapRuntimeStateAddr));
    runtime_state[0x22B] = 0u;
    engine[0x790] = 0u;

    work->field_0c4 = 0u;
    work->field_00c = 0u;

    work->calc_task = AsdTask_CreateCalc(
        "MAP C", 2u, 0u, 0u, kMapCalcCallbackAddr, kMapCalcUserData, 0u);
    work->draw_task = AsdTask_CreateDraw(
        "MAP U", 0x6Fu, 0u, 0u, kMapDrawCallbackAddr, kMapDrawUserData, 0u, work->calc_task);
}
