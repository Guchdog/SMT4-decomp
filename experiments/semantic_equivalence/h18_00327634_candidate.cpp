#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct Npc2dRow {
    u8 pad_00[0x24]; // +0x00..+0x24
    u16 field_24;    // +0x24
};
static_assert(offsetof(Npc2dRow, field_24) == 0x24);

struct Npc2dLayoutNode {
    u8 pad_00[0x08];  // +0x00..+0x08
    s16 x;            // +0x08
    s16 y;            // +0x0A
    const s16* extra; // +0x0C
};
static_assert(offsetof(Npc2dLayoutNode, x) == 0x08);
static_assert(offsetof(Npc2dLayoutNode, y) == 0x0A);
static_assert(offsetof(Npc2dLayoutNode, extra) == 0x0C);

struct Npc2dWork {
    u32 id;             // +0x00
    u32 field_04;       // +0x04
    u8 pad_08[0x04];    // +0x08..+0x0C
    u32 field_0c;       // +0x0C
    u32 field_10;       // +0x10
    s32 field_14;       // +0x14
    f32 field_18;       // +0x18
    f32 field_1c;       // +0x1C
    f32 field_20;       // +0x20
    f32 field_24;       // +0x24
    f32 field_28;       // +0x28
    u8 pad_2c[0x0C];    // +0x2C..+0x38
    u32 field_38;       // +0x38
    u32 field_3c;       // +0x3C
    u32 field_40;       // +0x40
    s32 field_44;       // +0x44
    u8 pad_48[0x0C];    // +0x48..+0x54
    const Npc2dRow* row;// +0x54
    u8 pad_58[0x0C];    // +0x58..+0x64
    u8 field_64;        // +0x64
    u8 pad_65[0x03];    // +0x65..+0x68
    u32 field_68;       // +0x68
    u32 field_6c;       // +0x6C
    u8 field_70;        // +0x70
    u8 field_71;        // +0x71
    u8 pad_72[0x02];    // +0x72..+0x74
    f32 slots[3][2];    // +0x74..+0x8C
    f32 field_8c;       // +0x8C
    f32 field_90;       // +0x90
    u8 pad_94[0x04];    // +0x94..+0x98
};
static_assert(offsetof(Npc2dWork, id) == 0x00);
static_assert(offsetof(Npc2dWork, field_04) == 0x04);
static_assert(offsetof(Npc2dWork, field_0c) == 0x0C);
static_assert(offsetof(Npc2dWork, field_10) == 0x10);
static_assert(offsetof(Npc2dWork, field_14) == 0x14);
static_assert(offsetof(Npc2dWork, field_18) == 0x18);
static_assert(offsetof(Npc2dWork, field_1c) == 0x1C);
static_assert(offsetof(Npc2dWork, field_20) == 0x20);
static_assert(offsetof(Npc2dWork, field_24) == 0x24);
static_assert(offsetof(Npc2dWork, field_28) == 0x28);
static_assert(offsetof(Npc2dWork, field_38) == 0x38);
static_assert(offsetof(Npc2dWork, field_3c) == 0x3C);
static_assert(offsetof(Npc2dWork, field_40) == 0x40);
static_assert(offsetof(Npc2dWork, field_44) == 0x44);
static_assert(offsetof(Npc2dWork, row) == 0x54);
static_assert(offsetof(Npc2dWork, field_64) == 0x64);
static_assert(offsetof(Npc2dWork, field_68) == 0x68);
static_assert(offsetof(Npc2dWork, field_6c) == 0x6C);
static_assert(offsetof(Npc2dWork, field_70) == 0x70);
static_assert(offsetof(Npc2dWork, field_71) == 0x71);
static_assert(offsetof(Npc2dWork, slots) == 0x74);
static_assert(offsetof(Npc2dWork, field_8c) == 0x8C);
static_assert(offsetof(Npc2dWork, field_90) == 0x90);
static_assert(sizeof(Npc2dWork) == 0x98);

constexpr u32 kNpc2dNodeIdsAddr = 0x004035C0u;
constexpr u32 kNpc2dCalcCb = 0x001DFB60u;
constexpr u32 kNpc2dDrawCb = 0x002DB8C4u;
constexpr u32 kNpc2dGroupId = 0x32u;
constexpr u32 kNpc2dRowKey = 0x26u;
constexpr f32 kDefaultSlot1X = 72.0f;
constexpr f32 kDefaultField28 = 0.265f; // ROM literal 0x3E87AE14
constexpr f32 kDefaultField18 = 0.3f;   // ROM literal 0x3E99999A

inline void* AsdMem_Alloc(u32 align0, u32 align1, u32 flag0, u32 size, u32 flag1) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        align0, align1, flag0, size, flag1);
}

inline void AsdMem_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(ptr, size);
}

inline const Npc2dRow* AsdTable_FindNpcRow(u32 id) {
    return reinterpret_cast<const Npc2dRow* (*)(u32)>(0x00245B44u)(id);
}

inline const Npc2dLayoutNode* UiLayout_GetNode(u32 group, u32 node_id) {
    return reinterpret_cast<const Npc2dLayoutNode* (*)(u32, u32)>(0x002BF6D0u)(
        group, node_id);
}

inline s32 AsdScene_LoadMode() {
    return reinterpret_cast<s32 (*)()>(0x002C1F28u)();
}

inline void* AsdRow_LoadNow(u32 key, u32 sub) {
    return reinterpret_cast<void* (*)(u32, u32)>(0x002C5AB8u)(key, sub);
}

inline void* AsdTask_CreateCalc(
    const char* name,
    u32 prio,
    u32 a2,
    u32 a3,
    u32 calc_cb,
    u32 draw_cb,
    Npc2dWork* work) {
    return reinterpret_cast<void* (*)(
        const char*, u32, u32, u32, u32, u32, Npc2dWork*)>(0x002C5978u)(
        name, prio, a2, a3, calc_cb, draw_cb, work);
}

} // namespace

extern "C" void h18_00327634_candidate(u32 id) {
    auto* const work = static_cast<Npc2dWork*>(
        AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(Npc2dWork), 1u));
    AsdMem_Zero(work, sizeof(Npc2dWork));

    work->field_20 = 1.0f;
    work->field_24 = 1.0f;
    work->field_28 = 0.0f;
    work->field_04 = 0x41u;
    work->field_3c = kNpc2dRowKey;
    work->field_44 = -1;
    work->id = id;
    work->field_64 = 1u;
    work->field_68 = 0u;
    work->field_6c = 0u;
    work->field_70 = 0u;
    work->field_71 = 0u;

    const Npc2dRow* const row = AsdTable_FindNpcRow(id);
    work->row = row;
    work->field_40 = static_cast<u32>(row->field_24);

    const auto* const node_ids = reinterpret_cast<const u8*>(
        static_cast<std::uintptr_t>(kNpc2dNodeIdsAddr));
    for (u32 i = 0; i < 3u; ++i) {
        const Npc2dLayoutNode* const node =
            UiLayout_GetNode(kNpc2dGroupId, static_cast<u32>(node_ids[i]));
        work->slots[i][0] = static_cast<f32>(node->x);
        work->slots[i][1] = static_cast<f32>(node->y);

        if (i == 0u && node->extra != nullptr) {
            work->field_8c = static_cast<f32>(node->extra[0]);
            work->field_90 = static_cast<f32>(node->extra[1]);
        }
    }

    const s32 truncated = static_cast<s32>(work->slots[1][1]);
    work->slots[1][0] = kDefaultSlot1X;
    work->field_10 = 0x48u;
    work->field_28 = kDefaultField28;
    work->field_1c = 0.0f;
    work->field_24 = 0.0f;
    work->field_38 = 5u;
    work->field_14 = truncated;

    if (AsdScene_LoadMode() != 0) {
        work->field_0c = 1u;
    } else {
        work->field_0c = 0u;
        AsdRow_LoadNow(work->field_3c, work->field_40);
        AsdRow_LoadNow(kNpc2dGroupId, 0u);
    }

    work->field_18 = kDefaultField18;
    AsdTask_CreateCalc(
        "EVE_2dTex", 2u, 0u, 0u, kNpc2dCalcCb, kNpc2dDrawCb, work);
}
