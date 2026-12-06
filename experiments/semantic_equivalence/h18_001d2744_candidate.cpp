#include "types.h"

namespace {

struct HeaderNode {
    u32 vtable;
    void* work;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
};
static_assert(sizeof(HeaderNode) == 0x14, "HeaderNode must be 0x14 bytes");

struct UnitListNode {
    u32 vtable;
    void* unit_obj;
    HeaderNode* header;
};
static_assert(sizeof(UnitListNode) == 0x0C, "UnitListNode must be 0x0C bytes");

struct UnitRecord {
    u8* unit_obj;
    UnitListNode* list_node;
};
static_assert(sizeof(UnitRecord) == 0x08, "UnitRecord must be 0x08 bytes");

struct UnitCreateDesc {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[2];
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 pad_13;
    u32 unk_14;
};
static_assert(sizeof(UnitCreateDesc) == 0x18, "UnitCreateDesc must be 0x18 bytes");

constexpr u32 kFnBtlUnitCalcAddr = 0x001B790Cu;
constexpr u32 kFnBtlUnitDtorAddr = 0x0020F484u;
constexpr u32 kFnBtlUnitDrawUpAddr = 0x001E4C4Cu;

constexpr u32 kHeaderVtableAddr = 0x00420628u;
constexpr u32 kListNodeVtables[2] = {
#ifdef MUTANT_SWAP_LIST_NODE_VTABLES
    0x00420534u,
    0x004203BCu,
#else
    0x004203BCu,
    0x00420534u,
#endif
};

constexpr u32 kGlobal439ce0Addr = 0x00439CE0u;
constexpr u32 kGlobal49356cAddr = 0x0049356Cu;

inline void* camp_func_002c4c00(const char* name,
                                s32 tag,
                                u32 unk2,
                                u32 unk3,
                                const void* calc_fn,
                                const void* dtor_fn,
                                void* work,
                                void* parent_work) {
    return reinterpret_cast<void* (*)(
        const char*, s32, u32, u32, const void*, const void*, void*, void*)>(0x002C4C00u)(
        name, tag, unk2, unk3, calc_fn, dtor_fn, work, parent_work);
}

inline void* AsdMemory_func_002c23f8(u32 size) {
    return reinterpret_cast<void* (*)(u32)>(0x002C23F8u)(size);
}

inline void* engine_func_002c54f0(u32 arg0, u32 arg1, u32 arg2, u32 size, u32 priority) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C54F0u)(
        arg0, arg1, arg2, size, priority);
}

inline void* engine_func_002c31d8() {
    return reinterpret_cast<void* (*)()>(0x002C31D8u)();
}

inline u8* battle_func_0036773c(const UnitCreateDesc* desc, void* ctx) {
    return reinterpret_cast<u8* (*)(const UnitCreateDesc*, void*)>(0x0036773Cu)(desc, ctx);
}

inline void battle_func_001c0898(void* unit_obj, s32 arg1) {
    reinterpret_cast<void (*)(void*, s32)>(0x001C0898u)(unit_obj, arg1);
}

}  // namespace

extern "C" void h18_001d2744_candidate(void* work) {
    void** const work_ptrs = static_cast<void**>(work);
    void* const parent_work = work_ptrs[0];

    void* const unit_task = camp_func_002c4c00(
        "btlUnit Calc",
        2,
        0,
        0,
        reinterpret_cast<const void*>(kFnBtlUnitCalcAddr),
        reinterpret_cast<const void*>(kFnBtlUnitDtorAddr),
        work,
        parent_work);
    work_ptrs[0x34 / sizeof(void*)] = unit_task;

#ifndef MUTANT_SKIP_DRAWUP_TASK
    camp_func_002c4c00(
        "btlUnit DrawUp",
        0x6F,
        0,
        0,
        reinterpret_cast<const void*>(kFnBtlUnitDrawUpAddr),
        nullptr,
        work,
        unit_task);
#endif

    HeaderNode* const header = static_cast<HeaderNode*>(AsdMemory_func_002c23f8(sizeof(HeaderNode)));
    if (header != nullptr) {
        header->vtable = kHeaderVtableAddr;
        header->work = work;
    }
    HeaderNode** const global_header_slot =
        reinterpret_cast<HeaderNode**>(kGlobal439ce0Addr + 4u);
    *global_header_slot = header;

    UnitRecord* const records = reinterpret_cast<UnitRecord*>(kGlobal49356cAddr);
    for (s32 i = 0; i < 2; ++i) {
        UnitListNode* const list_node = static_cast<UnitListNode*>(
            engine_func_002c54f0(0x10000u, 0x100u, 0u, sizeof(UnitListNode), 1u));
        if (list_node != nullptr) {
            list_node->vtable = kListNodeVtables[i];
            list_node->header = *global_header_slot;
        }
        records[i].list_node = list_node;

        void* const ctx = engine_func_002c31d8();
        const UnitCreateDesc desc = {
            0u, 1u, {0u, 0u}, 4u, 8u, 1u, 0u, 0u, 0u, 0u, 0u,
        };
        u8* const unit_obj = battle_func_0036773c(&desc, ctx);
        records[i].unit_obj = unit_obj;

        u8* const old_head = *reinterpret_cast<u8**>(unit_obj + 0x14Cu);
        UnitListNode* const node = records[i].list_node;
        if (old_head != nullptr) {
            *reinterpret_cast<void**>(old_head + 4u) = nullptr;
        }
        *reinterpret_cast<UnitListNode**>(unit_obj + 0x14Cu) = node;
        node->unit_obj = unit_obj;

        battle_func_001c0898(unit_obj, 1);

        u8* const rec_unit = records[i].unit_obj;
#ifdef MUTANT_WRONG_UNIT_TYPE_TAG
        rec_unit[0x14Au] = 2u;
#else
        rec_unit[0x14Au] = static_cast<u8>(2 + i);
#endif
        rec_unit[0x148u] = 0u;
        rec_unit[0x149u] = 0x0Bu;
    }
}
