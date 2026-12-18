#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct Tbl1Header;

struct NpcRoomRow {
    u16 room_id;                        // +0x00
    u8  pad_02[0x6A];
};
static_assert(offsetof(NpcRoomRow, room_id) == 0x00);
static_assert(sizeof(NpcRoomRow) == 0x6C);

struct NpcRoomEntry {
    u16 room_id;                        // +0x00
    u16 sprite_id;                      // +0x02
    u16 variant;                        // +0x04
    s16 offset_x;                       // +0x06
    s16 offset_y;                       // +0x08
    u16 group_type;                     // +0x0A
    u8  pad_0c;
    u8  pose;                           // +0x0D
    u16 flag_a;                         // +0x0E
    u16 flag_b;                         // +0x10
    u16 flag_c;                         // +0x12
    u16 flag_d;                         // +0x14
    u8  pad_16[0x0C];                   // +0x16..+0x22
    u16 payload_index;                  // +0x22
    u8  pad_24[0xB0];                   // +0x24..+0xD4
};
static_assert(offsetof(NpcRoomEntry, sprite_id) == 0x02);
static_assert(offsetof(NpcRoomEntry, variant) == 0x04);
static_assert(offsetof(NpcRoomEntry, offset_x) == 0x06);
static_assert(offsetof(NpcRoomEntry, offset_y) == 0x08);
static_assert(offsetof(NpcRoomEntry, group_type) == 0x0A);
static_assert(offsetof(NpcRoomEntry, pose) == 0x0D);
static_assert(offsetof(NpcRoomEntry, flag_a) == 0x0E);
static_assert(offsetof(NpcRoomEntry, flag_d) == 0x14);
static_assert(offsetof(NpcRoomEntry, payload_index) == 0x22);
static_assert(sizeof(NpcRoomEntry) == 0xD4);

struct NpcRoomVisible {
    u16 entries[8];                     // +0x00..+0x10
};
static_assert(sizeof(NpcRoomVisible) == 0x10);

struct NpcRoomWork {
    void* calc_task;                    // +0x000
    void* sprites[8];                   // +0x004..+0x024
    const NpcRoomEntry* current;        // +0x024
    const NpcRoomEntry* entries[8];     // +0x028..+0x048
    u32 msg_mbm;                        // +0x048
    u32 script_bf;                      // +0x04C
    void* script_process_a;             // +0x050
    void* script_process_b;             // +0x054
    u8  pad_058[0x0C];                  // +0x058..+0x064
    NpcRoomVisible visible[8];          // +0x064..+0x0E4
    u32 visible_count;                  // +0x0E4
    u8  pad_0e8[0x0C];                  // +0x0E8..+0x0F4
    u32 entry_count;                    // +0x0F4
    u8  pad_0f8[0x08];                  // +0x0F8..+0x100
    u16 room_id;                        // +0x100
    u16 payload_row;                    // +0x102
    u8  pad_104[0x04];                  // +0x104..+0x108
};
static_assert(offsetof(NpcRoomWork, sprites) == 0x004);
static_assert(offsetof(NpcRoomWork, current) == 0x024);
static_assert(offsetof(NpcRoomWork, entries) == 0x028);
static_assert(offsetof(NpcRoomWork, msg_mbm) == 0x048);
static_assert(offsetof(NpcRoomWork, script_process_b) == 0x054);
static_assert(offsetof(NpcRoomWork, visible) == 0x064);
static_assert(offsetof(NpcRoomWork, visible_count) == 0x0E4);
static_assert(offsetof(NpcRoomWork, entry_count) == 0x0F4);
static_assert(offsetof(NpcRoomWork, room_id) == 0x100);
static_assert(offsetof(NpcRoomWork, payload_row) == 0x102);
static_assert(sizeof(NpcRoomWork) == 0x108);

struct ScrScriptProcess {
    u8  pad_000[0x108];                 // +0x000..+0x108
    u32 state;                          // +0x108
};
static_assert(offsetof(ScrScriptProcess, state) == 0x108);
static_assert(sizeof(ScrScriptProcess) == 0x10C);

constexpr u32 kNpcRoomWorkPtrAddr = 0x0044D198u;
constexpr u32 kCalcCallbackAddr = 0x0019416Cu;
constexpr u32 kUpDrawCallbackAddr = 0x001AB940u;
constexpr u32 kDownDrawCallbackAddr = 0x001DD7E0u;

inline void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void AsdMem_Zero(void* ptr, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(ptr, size);
}

inline void AsdMem_FillBytes(void* dst, u32 size, u32 value) {
    reinterpret_cast<void (*)(void*, u32, u32)>(0x002C4450u)(dst, size, value);
}

inline void* AsdTask_CreateCalc(
    const char* name, u32 prio, u32 a2, u32 a3, u32 calc_cb, u32 a5, u32 a6) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, u32)>(
        0x002C5978u)(name, prio, a2, a3, calc_cb, a5, a6);
}

inline void* AsdTask_CreateDraw(
    const char* name, u32 prio, u32 a2, u32 a3, u32 draw_cb, u32 a5, u32 a6, void* parent) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, u32, void*)>(
        0x002C4C00u)(name, prio, a2, a3, draw_cb, a5, a6, parent);
}

inline u32 Tbb_EnsureSlotLoaded(u32 slot_id) {
    return reinterpret_cast<u32 (*)(u32)>(0x002976ACu)(slot_id);
}

inline const Tbl1Header* Tbb_GetGlobalSubTable(u32 slot_id, u32 table_index) {
    return reinterpret_cast<const Tbl1Header* (*)(u32, u32)>(0x002C0EC4u)(
        slot_id, table_index);
}

inline const void* Tbb_GetPayloadData(const Tbl1Header* tbl) {
    return reinterpret_cast<const void* (*)(const Tbl1Header*)>(0x002C0E9Cu)(tbl);
}

inline u32 Tbb_GetRowCount(const Tbl1Header* tbl) {
    return reinterpret_cast<u32 (*)(const Tbl1Header*)>(0x002C0E4Cu)(tbl);
}

inline bool Flag_CheckEventBit(u32 flag_id) {
    return reinterpret_cast<bool (*)(u32)>(0x002C0BA8u)(flag_id);
}

inline void* ScriptRes_Load(const char* name) {
    return reinterpret_cast<void* (*)(const char*)>(0x002C5E2Cu)(name);
}

inline ScrScriptProcess* scrScriptProcess_func_002972f8(void* script, void* msg) {
    return reinterpret_cast<ScrScriptProcess* (*)(void*, void*)>(0x002972F8u)(
        script, msg);
}

inline void* Npc2d_func_002523d0(u32 id, u32 arg1, s32 pose_arg) {
    return reinterpret_cast<void* (*)(u32, u32, s32)>(0x002523D0u)(
        id, arg1, pose_arg);
}

inline void* Npc2d_func_002860b4(u32 id, u32 arg1, s32 pose_arg) {
    return reinterpret_cast<void* (*)(u32, u32, s32)>(0x002860B4u)(
        id, arg1, pose_arg);
}

inline void AsdProc_Attach(void* parent, void* child) {
    reinterpret_cast<void (*)(void*, void*)>(0x002C4460u)(parent, child);
}

inline void Npc2d_SetPose(void* sprite, s32 pose) {
    reinterpret_cast<void (*)(void*, s32)>(0x002FDFA4u)(sprite, pose);
}

inline void* AsdRow_LoadNow(u32 key, u32 sub) {
    return reinterpret_cast<void* (*)(u32, u32)>(0x002C5AB8u)(key, sub);
}

inline void CommonBg_func_00289b4c() {
    reinterpret_cast<void (*)()>(0x00289B4Cu)();
}

inline void ScriptVm_func_00289ae8() {
    reinterpret_cast<void (*)()>(0x00289AE8u)();
}

inline void ButtonHelp_Init() {
    reinterpret_cast<void (*)()>(0x0028D974u)();
}

inline void ScriptVm_func_00291000(u32 value) {
    reinterpret_cast<void (*)(u32)>(0x00291000u)(value);
}

}  // namespace

extern "C" void h18_0026df40_candidate(u32 room_id) {
    auto** const work_slot = reinterpret_cast<NpcRoomWork**>(
        static_cast<std::uintptr_t>(kNpcRoomWorkPtrAddr));

    if (*work_slot == nullptr) {
        *work_slot = static_cast<NpcRoomWork*>(
            AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(NpcRoomWork), 1u));
    }
    NpcRoomWork* const work = *work_slot;
    AsdMem_Zero(work, sizeof(NpcRoomWork));

    work->calc_task = AsdTask_CreateCalc(
        "NpcRoom Calc", 2u, 0u, 0u, kCalcCallbackAddr, 0u, 0u);
    void* const parent = work->calc_task;

    AsdTask_CreateDraw(
        "NpcRoom UDrawLeft", 0x7Au, 0u, 0u, kUpDrawCallbackAddr, 0u, 0u, parent);
    AsdTask_CreateDraw(
        "NpcRoom UDrawRight", 0xD8u, 0u, 0u, kUpDrawCallbackAddr, 0u, 0u, parent);
    AsdTask_CreateDraw(
        "NpcRoom DDraw", 0xE6u, 0u, 0u, kDownDrawCallbackAddr, 0u, 0u, parent);

    Tbb_EnsureSlotLoaded(0x35u);
    Tbb_EnsureSlotLoaded(0x1Au);

    work->room_id = static_cast<u16>(room_id);
    work->current = nullptr;

    {
        const Tbl1Header* const table = Tbb_GetGlobalSubTable(0x35u, 0u);
        const u8* row = static_cast<const u8*>(Tbb_GetPayloadData(table));
        const u32 count = Tbb_GetRowCount(table);
        for (u32 i = 0; i < count; ++i, row += sizeof(NpcRoomRow)) {
            if (reinterpret_cast<const NpcRoomRow*>(row)->room_id == room_id) {
                work->current = reinterpret_cast<const NpcRoomEntry*>(row);
                break;
            }
        }
    }

    work->entries[0] = nullptr;
    work->entries[1] = nullptr;
    work->entries[2] = nullptr;
    work->entries[3] = nullptr;
    work->entry_count = 0u;
    {
        const Tbl1Header* const table = Tbb_GetGlobalSubTable(0x35u, 1u);
        const u8* row = static_cast<const u8*>(Tbb_GetPayloadData(table));
        const u32 count = Tbb_GetRowCount(table);
        for (u32 i = 0; i < count; ++i, row += sizeof(NpcRoomEntry)) {
            const NpcRoomEntry* const entry =
                reinterpret_cast<const NpcRoomEntry*>(row);
            if (entry->room_id != room_id) {
                continue;
            }
            if (entry->flag_a != 0u && !Flag_CheckEventBit(entry->flag_a)) {
                continue;
            }
            if (entry->flag_b != 0u && !Flag_CheckEventBit(entry->flag_b)) {
                continue;
            }
            if (entry->flag_c != 0u && Flag_CheckEventBit(entry->flag_c)) {
                continue;
            }
            if (entry->flag_d != 0u && Flag_CheckEventBit(entry->flag_d)) {
                continue;
            }
            work->entries[work->entry_count] = entry;
            ++work->entry_count;
            if (work->entry_count >= 8u) {
                break;
            }
        }
    }

    for (s32 i = 0; i < 8; ++i) {
        AsdMem_FillBytes(&work->visible[i], sizeof(NpcRoomVisible), 0xFFu);
    }

    u16 group_types[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    work->visible_count = 0u;
    for (s32 i = 0; i < 8; ++i) {
        const NpcRoomEntry* const entry = work->entries[i];
        if (entry == nullptr) {
            continue;
        }
        const u16 type = entry->group_type;
        if (type == 0u) {
            work->visible[work->visible_count].entries[0] = static_cast<u16>(i);
            ++work->visible_count;
            continue;
        }

        bool seen = false;
        for (s32 j = 0; j < i; ++j) {
            if (group_types[j] == type) {
                seen = true;
                break;
            }
        }
        if (seen) {
            continue;
        }

        NpcRoomVisible* const record = &work->visible[work->visible_count];
        record->entries[0] = static_cast<u16>(i);
        s32 slot = 1;
        for (u32 k = static_cast<u32>(i + 1); k < work->entry_count; ++k) {
            if (work->entries[k]->group_type == type) {
                record->entries[slot++] = static_cast<u16>(k);
            }
        }
        group_types[i] = type;
        ++work->visible_count;
    }

    work->msg_mbm = static_cast<u32>(
        reinterpret_cast<std::uintptr_t>(ScriptRes_Load("npc_room/npcMsg.mbm")));
    work->script_bf = static_cast<u32>(
        reinterpret_cast<std::uintptr_t>(ScriptRes_Load("npc_room/npc.bf")));
    work->script_process_a = scrScriptProcess_func_002972f8(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(work->script_bf)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(work->msg_mbm)));
    static_cast<ScrScriptProcess*>(work->script_process_a)->state = 2u;
    work->script_process_b = scrScriptProcess_func_002972f8(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(work->script_bf)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(work->msg_mbm)));
    static_cast<ScrScriptProcess*>(work->script_process_b)->state = 2u;

    for (s32 i = 0; i < 8; ++i) {
        const NpcRoomEntry* const entry = work->entries[i];
        if (entry == nullptr) {
            continue;
        }
        const s32 y = entry->offset_y + entry->offset_x;
        void* sprite;
        if (entry->variant != 0u) {
            sprite = Npc2d_func_002523d0(entry->sprite_id, 0u, y);
        } else {
            sprite = Npc2d_func_002860b4(entry->sprite_id, 0u, y);
        }
        work->sprites[i] = sprite;
        AsdProc_Attach(work->calc_task, sprite);
        Npc2d_SetPose(sprite, entry->pose + 3);
    }

    {
        const Tbl1Header* const table = Tbb_GetGlobalSubTable(0x1Au, 0u);
        const u8* const payload =
            static_cast<const u8*>(Tbb_GetPayloadData(table));
        (void)Tbb_GetRowCount(table);
        const u16 index = work->current->payload_index;
        const u16 row = *reinterpret_cast<const u16*>(
            payload + static_cast<std::uintptr_t>(index) * 2u - 2u);
        work->payload_row = row;
        AsdRow_LoadNow(2u, row);
    }

    CommonBg_func_00289b4c();
    ScriptVm_func_00289ae8();
    ButtonHelp_Init();
    ScriptVm_func_00291000(0xA0u);
}
