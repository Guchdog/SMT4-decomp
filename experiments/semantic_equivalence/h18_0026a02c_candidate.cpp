#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct UIQuestWork {
    void* calc_task;       // +0x000
    void* draw_up_left;    // +0x004
    void* draw_up_right;   // +0x008
    u32 field_00c;         // +0x00C
    u32 field_010;         // +0x010
    u8 layout[0x20];       // +0x014
    u8 sprites[10 * 0x8C]; // +0x034..+0x5AC
    u32 msg_mbm;           // +0x5AC
    u32 script_bf;         // +0x5B0
    void* script_process;  // +0x5B4
    u8 pad_5b8[0x3CA];     // +0x5B8..+0x982
    u16 field_982;         // +0x982
    u16 field_984;         // +0x984
    u8 pad_986[0x76];      // +0x986..+0x9FC
};
static_assert(offsetof(UIQuestWork, calc_task) == 0x000);
static_assert(offsetof(UIQuestWork, draw_up_left) == 0x004);
static_assert(offsetof(UIQuestWork, draw_up_right) == 0x008);
static_assert(offsetof(UIQuestWork, field_010) == 0x010);
static_assert(offsetof(UIQuestWork, layout) == 0x014);
static_assert(offsetof(UIQuestWork, sprites) == 0x034);
static_assert(offsetof(UIQuestWork, msg_mbm) == 0x5AC);
static_assert(offsetof(UIQuestWork, script_bf) == 0x5B0);
static_assert(offsetof(UIQuestWork, script_process) == 0x5B4);
static_assert(offsetof(UIQuestWork, field_982) == 0x982);
static_assert(offsetof(UIQuestWork, field_984) == 0x984);
static_assert(sizeof(UIQuestWork) == 0x9FC);

constexpr u32 kUIQuestWorkPtrAddr = 0x0043DD50u;
constexpr u32 kTaskCalcCbAddr = 0x001955BCu;
constexpr u32 kTaskDrawUpCbAddr = 0x001AD8ECu;
constexpr u32 kTaskDrawDownCbAddr = 0x001DDB74u;

constexpr u32 kLayoutTable0Addr = 0x00402E54u;
constexpr u32 kLayoutTable1Addr = 0x00402E90u;
constexpr u32 kLayoutTable2Addr = 0x00402EF0u;
constexpr u32 kLayoutTable3Addr = 0x00402F2Cu;

inline void* UiQuest_Sprite(UIQuestWork* work, u32 index) {
    return work->sprites + static_cast<std::uintptr_t>(index) * 0x8Cu;
}

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void AsdMem_Zero(void* dst, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(dst, size);
}

inline void* AsdTask_CreateCalc(
    const char* name, u32 a1, u32 a2, u32 a3, u32 cb, u32 a5, u32 a6) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, u32)>(
        0x002C5978u)(name, a1, a2, a3, cb, a5, a6);
}

inline void* AsdTask_CreateDraw(
    const char* name, u32 a1, u32 a2, u32 a3, u32 cb, u32 a5, u32 a6, void* parent) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, u32, void*)>(0x002C4C00u)(
        name, a1, a2, a3, cb, a5, a6, parent);
}

inline void QuestUi_SetVisible(u32 visible) {
    reinterpret_cast<void (*)(u32)>(0x001AD8D4u)(visible);
}

inline void* ScriptRes_Load(const char* path) {
    return reinterpret_cast<void* (*)(const char*)>(0x002C5E2Cu)(path);
}

inline void* scrScriptProcess_func_002972f8(void* script, void* msg) {
    return reinterpret_cast<void* (*)(void*, void*)>(0x002972F8u)(script, msg);
}

inline void AsdTMTexTable_func_002c4e28(u32 group) {
    reinterpret_cast<void (*)(u32)>(0x002C4E28u)(group);
}

inline void AsdRow_LoadNow(u32 group, u32 row) {
    reinterpret_cast<void (*)(u32, u32)>(0x002C5AB8u)(group, row);
}

inline void Tbb_EnsureSlotLoaded(u32 slot) {
    reinterpret_cast<void (*)(u32)>(0x002976ACu)(slot);
}

inline void QuestUi_Reset() {
    reinterpret_cast<void (*)()>(0x00189B24u)();
}

inline u32 QuestStatus_Get(u16 quest_id, u32 mode) {
    return reinterpret_cast<u32 (*)(u16, u32)>(0x0029923Cu)(quest_id, mode);
}

inline u32 QuestFlag_Get7(u16 quest_id) {
    return reinterpret_cast<u32 (*)(u16)>(0x00299224u)(quest_id);
}

inline u32 QuestFlag_Get20(u16 quest_id) {
    return reinterpret_cast<u32 (*)(u16)>(0x00288930u)(quest_id);
}

inline u32 QuestFlag_Get40(u16 quest_id) {
    return reinterpret_cast<u32 (*)(u16)>(0x00288918u)(quest_id);
}

inline void QuestFlags_Clear60(u16 quest_id) {
    reinterpret_cast<void (*)(u16)>(0x002543D8u)(quest_id);
}

inline void UiSpriteGroup_Init(void* layout) {
    reinterpret_cast<void (*)(void*)>(0x002C3344u)(layout);
}

inline void UiSpriteGroup_BindTable(
    void* layout,
    u32 t0,
    u32 s0,
    u32 t1,
    u32 s1,
    u32 t2,
    u32 s2,
    u32 a7,
    u32 a8,
    u32 t3,
    u32 s3) {
    reinterpret_cast<void (*)(
        void*, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32)>(0x002C32F8u)(
        layout, t0, s0, t1, s1, t2, s2, a7, a8, t3, s3);
}

inline void UiAnimSprite_Setup(
    void* sprite, u32 group, u32 id, void* layout, u32 flags, f32 scale) {
    reinterpret_cast<void (*)(void*, u32, u32, void*, u32, f32)>(0x002BDB2Cu)(
        sprite, group, id, layout, flags, scale);
}

inline void UiAnimSprite_SetAnim(void* sprite, u32 anim, u32 arg2) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x002BDAC0u)(sprite, anim, arg2);
}

inline void UiAnimSprite_SetLayer(void* sprite, u32 layer) {
    reinterpret_cast<void (*)(void*, u32)>(0x002BF030u)(sprite, layer);
}

inline void UiAnimSprite_SetText(void* sprite, u32 group, u32 msg_id) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x00296154u)(sprite, group, msg_id);
}

inline void UiAnimSprite_SetupEx(
    void* sprite, u32 group, s32 id, u32 mode, void* layout, u32 flags, f32 scale) {
    reinterpret_cast<void (*)(void*, u32, s32, u32, void*, u32, f32)>(0x002BF0A8u)(
        sprite, group, id, mode, layout, flags, scale);
}

inline void UiAnimSprite_SetPos(void* sprite, u32 x, u32 y) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x002B2808u)(sprite, x, y);
}

inline void QuestUi_SetTextPair(void* sprite, u32 group, u32 msg0, u32 msg1) {
    reinterpret_cast<void (*)(void*, u32, u32, u32)>(0x00262448u)(
        sprite, group, msg0, msg1);
}

} // namespace

extern "C" void h18_0026a02c_candidate() {
    auto** const g_work = reinterpret_cast<UIQuestWork**>(
        static_cast<std::uintptr_t>(kUIQuestWorkPtrAddr));
    if (*g_work == nullptr) {
        *g_work = static_cast<UIQuestWork*>(
            AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(UIQuestWork), 1u));
    }

    UIQuestWork* work = *g_work;
    AsdMem_Zero(work, sizeof(UIQuestWork));

    work->calc_task = AsdTask_CreateCalc(
        "UIQuest Calc", 2u, 0u, 0u, kTaskCalcCbAddr, 0u, 0u);
    void* const parent = work->calc_task;
    AsdTask_CreateDraw(
        "UIQuest UDrawLeft", 0x7Du, 0u, 0u, kTaskDrawUpCbAddr, 0u, 0u, parent);
    AsdTask_CreateDraw(
        "UIQuest UDrawRight", 0xDBu, 0u, 0u, kTaskDrawUpCbAddr, 0u, 0u, parent);
    AsdTask_CreateDraw(
        "UIQuest DDraw", 0xE6u, 0u, 0u, kTaskDrawDownCbAddr, 0u, 0u, parent);

    work = *g_work;
    QuestUi_SetVisible(0u);
    work->msg_mbm = static_cast<u32>(
        reinterpret_cast<std::uintptr_t>(ScriptRes_Load("event/quest/QuestSys.mbm")));
    work->script_bf = static_cast<u32>(
        reinterpret_cast<std::uintptr_t>(ScriptRes_Load("event/quest/QuestScr.bf")));
    work->script_process = scrScriptProcess_func_002972f8(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(work->script_bf)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(work->msg_mbm)));
    work->field_982 = 0u;
    work->field_984 = 0u;

    AsdTMTexTable_func_002c4e28(0x29u);
    AsdRow_LoadNow(0x29u, 0u);
    Tbb_EnsureSlotLoaded(0x34u);
    QuestUi_Reset();

    for (u16 i = 0u; i < 0x190u; ++i) {
        if (QuestStatus_Get(i, 2u) == 0u || QuestFlag_Get7(i) == 0u) {
            continue;
        }
        if (QuestFlag_Get20(i) != 0u || QuestFlag_Get40(i) != 0u) {
            QuestFlags_Clear60(i);
        }
    }
    for (u16 i = 0u; i < 0x190u; ++i) {
        if (QuestStatus_Get(i, 2u) == 0u || QuestFlag_Get7(i) != 0u) {
            continue;
        }
        if (QuestFlag_Get20(i) != 0u || QuestFlag_Get40(i) != 0u) {
            QuestFlags_Clear60(i);
        }
    }

    UiSpriteGroup_Init(work->layout);
    UiSpriteGroup_BindTable(
        work->layout,
        kLayoutTable0Addr,
        0x3Cu,
        kLayoutTable1Addr,
        0x60u,
        kLayoutTable2Addr,
        0x3Cu,
        0u,
        0u,
        kLayoutTable3Addr,
        0x214u);

    UiAnimSprite_Setup(UiQuest_Sprite(work, 0u), 0x29u, 0u, work->layout, 0xC9u, 1.0f);
    UiAnimSprite_SetAnim(UiQuest_Sprite(work, 0u), 0u, 0u);

    UiAnimSprite_Setup(UiQuest_Sprite(work, 1u), 0x29u, 0u, work->layout, 0xC9u, 1.0f);
    UiAnimSprite_SetLayer(UiQuest_Sprite(work, 1u), 0u);

    UiAnimSprite_Setup(UiQuest_Sprite(work, 2u), 0x29u, 0u, work->layout, 0xC9u, 1.0f);
    UiAnimSprite_SetAnim(UiQuest_Sprite(work, 2u), 4u, 0u);

    UiAnimSprite_Setup(UiQuest_Sprite(work, 3u), 0x29u, 0u, work->layout, 0xC9u, 1.0f);

    UiAnimSprite_Setup(UiQuest_Sprite(work, 4u), 0x29u, 0x61u, work->layout, 0x68u, 1.0f);
    UiAnimSprite_SetLayer(UiQuest_Sprite(work, 4u), 2u);
    UiAnimSprite_SetText(UiQuest_Sprite(work, 4u), 0x29u, 0x2Au);

    UiAnimSprite_Setup(UiQuest_Sprite(work, 5u), 0x29u, 0x5Du, work->layout, 0xA1u, 1.0f);
    UiAnimSprite_SetLayer(UiQuest_Sprite(work, 5u), 2u);
    UiAnimSprite_SetText(UiQuest_Sprite(work, 5u), 0x29u, 0x53u);

    UiAnimSprite_SetupEx(
        UiQuest_Sprite(work, 6u), 0x29u, -1, 0x12u, work->layout, 0xC9u, 1.0f);
    UiAnimSprite_SetLayer(UiQuest_Sprite(work, 6u), 3u);
    *reinterpret_cast<u16*>(
        static_cast<u8*>(UiQuest_Sprite(work, 6u)) + 0x3A) = 2u;
    UiAnimSprite_SetPos(UiQuest_Sprite(work, 6u), 0u, 0x78u);

    UiAnimSprite_Setup(UiQuest_Sprite(work, 7u), 0x29u, 0x5Cu, work->layout, 0xA1u, 1.0f);
    UiAnimSprite_SetAnim(UiQuest_Sprite(work, 7u), 0u, 0u);
    QuestUi_SetTextPair(UiQuest_Sprite(work, 7u), 0x29u, 0x5Au, 0x5Cu);

    UiAnimSprite_Setup(UiQuest_Sprite(work, 8u), 0x29u, 0u, work->layout, 0xC9u, 1.0f);
    UiAnimSprite_SetAnim(UiQuest_Sprite(work, 8u), 2u, 0u);

    UiAnimSprite_Setup(UiQuest_Sprite(work, 9u), 0x29u, 0u, work->layout, 0xC9u, 1.0f);
    UiAnimSprite_SetLayer(UiQuest_Sprite(work, 9u), 5u);

    work = *g_work;
    void* const old_left = work->draw_up_left;
    work->draw_up_left = nullptr;
    work->draw_up_right = old_left;
    work->field_010 = 0u;
}
