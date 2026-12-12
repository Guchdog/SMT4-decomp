#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct LmapMainWork {
    void* calc_task;          // +0x000
    void* draw_task;          // +0x004
    u8 field_008;             // +0x008
    u8 field_009;             // +0x009
    u8 field_00a;             // +0x00A
    u8 field_00b;             // +0x00B
    u32 field_00c;            // +0x00C
    u32 field_010;            // +0x010
    u8 pad_014[0x2C];         // +0x014..+0x040
    u32 field_040;            // +0x040
    u8 pad_044[0x04];         // +0x044..+0x048
    u32 field_048;            // +0x048
    u16 field_04c;            // +0x04C
    u16 field_04e;            // +0x04E
    u8 pad_050[0x74];         // +0x050..+0x0C4
    f32 field_0c4;            // +0x0C4
    f32 field_0c8;            // +0x0C8
    u32 field_0cc;            // +0x0CC
    u32 field_0d0;            // +0x0D0
    u32 field_0d4;            // +0x0D4
    u8 pad_0d8[0x04];         // +0x0D8..+0x0DC
    f32 field_0dc;            // +0x0DC
    u8 field_0e0;             // +0x0E0
    u8 field_0e1;             // +0x0E1
    u8 pad_0e2[0x02];         // +0x0E2..+0x0E4
    u32 field_0e4;            // +0x0E4
    f32 field_0e8;            // +0x0E8
    u8 block_0ec[0x8A4];      // +0x0EC..+0x990
    u8 field_990;             // +0x990
    u8 pad_991[0x03];         // +0x991..+0x994
    u32 field_994;            // +0x994
    u8 pad_998[0x08];         // +0x998..+0x9A0
    u8 field_9a0;             // +0x9A0
    u8 pad_9a1[0x03];         // +0x9A1..+0x9A4
    u32 field_9a4;            // +0x9A4
    u32 field_9a8;            // +0x9A8
    u32 field_9ac;            // +0x9AC
    u32 field_9b0;            // +0x9B0
    u32 field_9b4;            // +0x9B4
    u32 field_9b8;            // +0x9B8
    u8 pad_9bc[0x28];         // +0x9BC..+0x9E4
    u32 field_9e4;            // +0x9E4
    u32 field_9e8;            // +0x9E8
    u32 field_9ec;            // +0x9EC
    u32 field_9f0;            // +0x9F0
    u8 pad_9f4[0x0C];         // +0x9F4..+0xA00
    f32 field_a00;            // +0xA00
    f32 field_a04;            // +0xA04
    f32 field_a08;            // +0xA08
    u32 field_a0c;            // +0xA0C
    u32 field_a10[0x20];      // +0xA10..+0xA90
    u8 field_a90;             // +0xA90
    u8 pad_a91[0x03];         // +0xA91..+0xA94
    u32 field_a94;            // +0xA94
    u32 field_a98;            // +0xA98
    u32 field_a9c;            // +0xA9C
    u8 pad_aa0[0x91];         // +0xAA0..+0xB31
    u8 actor_flags[0x437B];   // +0xB31..+0x4EAC (0x80 * 0x88 stride)
    u32 field_4eac;           // +0x4EAC
    f32 field_4eb0;           // +0x4EB0
    f32 field_4eb4;           // +0x4EB4
    f32 field_4eb8;           // +0x4EB8
    u8 pad_4ebc[0x44];        // +0x4EBC..+0x4F00
    u32 field_4f00;           // +0x4F00
};
static_assert(offsetof(LmapMainWork, calc_task) == 0x000);
static_assert(offsetof(LmapMainWork, draw_task) == 0x004);
static_assert(offsetof(LmapMainWork, field_0cc) == 0x0CC);
static_assert(offsetof(LmapMainWork, block_0ec) == 0x0EC);
static_assert(offsetof(LmapMainWork, field_a10) == 0xA10);
static_assert(offsetof(LmapMainWork, actor_flags) == 0xB31);
static_assert(offsetof(LmapMainWork, field_4eac) == 0x4EAC);
static_assert(offsetof(LmapMainWork, field_4f00) == 0x4F00);
static_assert(sizeof(LmapMainWork) == 0x4F04);

struct MapSceneView {
    u8 pad_000[0x1C];         // +0x000..+0x01C
    f32 field_01c;            // +0x01C
    f32 field_020;            // +0x020
    f32 field_024;            // +0x024
    f32 field_028;            // +0x028
    f32 field_02c;            // +0x02C
    f32 field_030;            // +0x030
    f32 field_034;            // +0x034
    f32 field_038;            // +0x038
    f32 field_03c;            // +0x03C
    u8 pad_040[0x0C];         // +0x040..+0x04C
    f32 field_04c;            // +0x04C
    f32 field_050;            // +0x050
    u8 pad_054[0x108];        // +0x054..+0x15C
    f32 field_15c;            // +0x15C
    f32 field_160;            // +0x160
};
static_assert(offsetof(MapSceneView, field_01c) == 0x01C);
static_assert(offsetof(MapSceneView, field_04c) == 0x04C);
static_assert(offsetof(MapSceneView, field_15c) == 0x15C);

constexpr u32 kLmapMainWorkPtrAddr = 0x00447060u;
constexpr u32 kMapSceneViewPtrAddr = 0x00447E88u;
constexpr u32 kMapRuntimeStateAddr = 0x0049F91Cu;

constexpr u32 kLmapCalcCallbackAddr = 0x001D3D40u;
constexpr u32 kLmapCalcUser0 = 0x0021EDD4u;
constexpr u32 kLmapDrawCallbackAddr = 0x001FD950u;
constexpr u32 kLmapDrawUser0 = 0x002D4FDCu;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void* UiEngine_GetContext() {
    return reinterpret_cast<void* (*)()>(0x002C2B1Cu)();
}

inline void FrameTex_func_00280d30(u32 alternate) {
    reinterpret_cast<void (*)(u32)>(0x00280D30u)(alternate);
}

inline void engine_func_00396534(void* block) {
    reinterpret_cast<void (*)(void*)>(0x00396534u)(block);
}

inline void engine_func_001b3ca0() {
    reinterpret_cast<void (*)()>(0x001B3CA0u)();
}

inline void* AsdTask_CreateCalc(
    const char* name, u32 prio, u32 a2, u32 a3, u32 fn, u32 user0, u32 user1) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, u32)>(0x002C5978u)(
        name, prio, a2, a3, fn, user0, user1);
}

inline void* AsdTask_CreateDraw(
    const char* name,
    u32 prio,
    u32 a2,
    u32 a3,
    u32 fn,
    u32 user0,
    u32 user1,
    void* parent) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, u32, void*)>(0x002C4C00u)(
        name, prio, a2, a3, fn, user0, user1, parent);
}

} // namespace

extern "C" void h18_001d2b14_candidate() {
    auto* const work = static_cast<LmapMainWork*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(LmapMainWork), 1u));
    *reinterpret_cast<LmapMainWork**>(
        static_cast<std::uintptr_t>(kLmapMainWorkPtrAddr)) = work;

    auto* const engine = static_cast<u8*>(UiEngine_GetContext());
    FrameTex_func_00280d30(1u);

    work->field_009 = 0u;
    work->field_00a = 0u;
    work->field_00b = 0u;
    work->field_00c = 0u;
    work->field_010 = 0u;

    if (work->field_0cc != 0u) {
        work->field_0cc = 0u;
        work->field_0d0 = 0u;
        work->field_0d4 = 0u;
    }

    work->field_0c8 = 1.0f;
    work->field_0c4 = 1.0f;
    work->field_040 = 0x65u;
    work->field_04c = 0u;
    work->field_04e = 0u;
    work->field_048 = 1u;

    auto* const scene_view = *reinterpret_cast<MapSceneView* const*>(
        static_cast<std::uintptr_t>(kMapSceneViewPtrAddr));
    scene_view->field_01c = -554.0f;
    scene_view->field_020 = 0.01f;
    scene_view->field_024 = -4780.0f;
    scene_view->field_028 = -554.0f;
    scene_view->field_02c = 0.01f;
    scene_view->field_030 = -4780.0f;
    scene_view->field_034 = -554.0f;
    scene_view->field_038 = 0.01f;
    scene_view->field_03c = -4780.0f;
    scene_view->field_04c = 180.0f;
    scene_view->field_050 = 180.0f;
    scene_view->field_15c = 1000.0f;
    scene_view->field_160 = 3000.0f;

    work->field_994 = 0u;
    engine_func_00396534(work->block_0ec);

    work->field_0dc = 0.0f;
    work->field_0e0 = 0u;
    work->field_a00 = 0.0f;
    work->field_a04 = 0.0f;
    work->field_a08 = 0.0f;
    work->field_4eac = 0u;
    work->field_4eb0 = 100.0f;
    work->field_4eb4 = 20000.0f;
    work->field_4eb8 = 10.0f;

    work->field_9a4 = 0u;
    work->field_9a8 = 0u;
    work->field_9ac = 0u;
    work->field_9b0 = 0u;
    work->field_9b4 = 0u;
    work->field_9b8 = 0u;
    work->field_9e4 = 0u;
    work->field_9e8 = 0u;
    work->field_9ec = 0u;
    work->field_9f0 = 0u;
    work->field_a0c = 0u;
    work->field_a94 = 0u;
    work->field_a98 = 0u;
    work->field_a9c = 0u;
    work->field_a90 = 0u;

    for (u32 i = 0; i < 0x20u; ++i) {
        work->field_a10[i] = 0u;
    }

    for (u32 i = 0; i < 0x80u; ++i) {
        work->actor_flags[i * 0x88u] = 0u;
        work->actor_flags[i * 0x88u + 1u] = 0u;
    }

    work->field_990 = 0u;
    work->field_9a0 = 0u;
    work->field_4f00 = 0u;
    work->field_0e1 = 0u;
    work->field_0e4 = 0x38u;
    work->field_0e8 = 40.0f;

    engine_func_001b3ca0();

    engine[0x790] = 0u;
    auto* const runtime_state = reinterpret_cast<u8*>(
        static_cast<std::uintptr_t>(kMapRuntimeStateAddr));
    runtime_state[0x22B] = 0u;
    work->field_008 = 0u;

    work->calc_task = AsdTask_CreateCalc(
        "LMAP C", 2u, 0u, 0u, kLmapCalcCallbackAddr, kLmapCalcUser0, 0u);
    work->draw_task = AsdTask_CreateDraw(
        "LMAP U",
        0x70u,
        0u,
        0u,
        kLmapDrawCallbackAddr,
        kLmapDrawUser0,
        0u,
        work->calc_task);
}
