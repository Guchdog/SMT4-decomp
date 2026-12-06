#include "camp/unite_extras.h"

namespace {

using smt4::camp::BibleDevilManager;
using smt4::camp::UniteExtrasWork;
using smt4::camp::UnitePickList;
using smt4::camp::UniteResultRows;
using smt4::camp::UniteUiList;

constexpr u32 kBibleDevilManagerAddr = 0x0043D9C8u;
constexpr u32 kCalcCallbackAddr = 0x003AAF08u;
constexpr u32 kCalcDestroyAddr = 0x003AAF30u;
constexpr u32 kDrawUpCallbackAddr = 0x003AC958u;
constexpr u32 kDrawDownCallbackAddr = 0x003ACC74u;
constexpr u32 kUiListVtableAddr = 0x0042207Cu;

inline u8* At(void* base, u32 offset) {
    return static_cast<u8*>(base) + offset;
}

inline void call_unite_0022e490(UnitePickList* list) {
    reinterpret_cast<void (*)(UnitePickList*)>(0x0022E490u)(list);
}

inline void call_camp_0029e01c(u32 mode) {
    reinterpret_cast<void (*)(u32)>(0x0029E01Cu)(mode);
}

inline void* call_AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002C4B84u)(
        a0, a1, a2, size, flag);
}

inline void* call_AsdTask_CreateCalc(const char* name, u32 prio, u32 a2, u32 a3,
                                     u32 calc_cb, u32 destroy_cb, void* user_ctx) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*)>(
        0x002C5978u)(name, prio, a2, a3, calc_cb, destroy_cb, user_ctx);
}

inline void* call_AsdTask_CreateDraw(const char* name, u32 prio, u32 a2, u32 a3,
                                     u32 draw_cb, u32 a5, void* user_ctx, void* parent) {
    return reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*, void*)>(
        0x002C4C00u)(name, prio, a2, a3, draw_cb, a5, user_ctx, parent);
}

inline void call_unite_00232800(void* rect, s32 x, s32 y, u32 id) {
    reinterpret_cast<void (*)(void*, s32, s32, u32)>(0x00232800u)(rect, x, y, id);
}

inline void* call_AsdMemory_002c23f8(u32 size) {
    return reinterpret_cast<void* (*)(u32)>(0x002C23F8u)(size);
}

inline void call_unite_002333bc(void* object) {
    reinterpret_cast<void (*)(void*)>(0x002333BCu)(object);
}

inline void call_unite_0022d5c8(UniteExtrasWork* work) {
    reinterpret_cast<void (*)(UniteExtrasWork*)>(0x0022D5C8u)(work);
}

inline void call_unite_003aad60(u16* selected_ids) {
    reinterpret_cast<void (*)(u16*)>(0x003AAD60u)(selected_ids);
}

inline void call_unite_0022df7c(u16* selected_ids, u16 demon_id) {
    reinterpret_cast<void (*)(u16*, u16)>(0x0022DF7Cu)(selected_ids, demon_id);
}

inline s32 call_unite_002338ac(const void* panel) {
    return reinterpret_cast<s32 (*)(const void*)>(0x002338ACu)(panel);
}

inline void call_unite_00233600(void* sprite_group) {
    reinterpret_cast<void (*)(void*)>(0x00233600u)(sprite_group);
}

inline void call_unite_00233804(UniteResultRows* rows, u32 a1, u32 a2, s32 count) {
    reinterpret_cast<void (*)(UniteResultRows*, u32, u32, s32)>(0x00233804u)(
        rows, a1, a2, count);
}

inline void call_camp_0029f10c(u32 mode, u32 color) {
    reinterpret_cast<void (*)(u32, u32)>(0x0029F10Cu)(mode, color);
}

inline void call_unite_002e32c8() {
    reinterpret_cast<void (*)()>(0x002E32C8u)();
}

inline void call_camp_0022d33c(UniteExtrasWork* work) {
    reinterpret_cast<void (*)(UniteExtrasWork*)>(0x0022D33Cu)(work);
}

} // namespace

extern "C" void h18_003a7ad8_candidate(void* raw_work) {
    UniteExtrasWork* work = static_cast<UniteExtrasWork*>(raw_work);
    BibleDevilManager* mgr = reinterpret_cast<BibleDevilManager*>(kBibleDevilManagerAddr);

#ifdef MUTANT_WRONG_SORT_MODE
    work->sort_mode = 2;
#else
    work->sort_mode = 1;
#endif
    work->completion = 0;
    work->field_a5b2 = -1;
    work->field_a5b0 = 0;

    call_unite_0022e490(&work->list);

    void** vtable = work->vtable;
    reinterpret_cast<void (*)(void*)>(
        reinterpret_cast<std::uintptr_t>(vtable[8]))(work);

    call_camp_0029e01c(2);

    void** handle = static_cast<void**>(call_AsdMem_Alloc(0x100, 0x100, 0, 4, 1));
    mgr->work_handle = handle;
    handle[0] = work;

    work->calc_task = call_AsdTask_CreateCalc(
        "BIBLE DEVIL CALC", 2, 0, 0, kCalcCallbackAddr, kCalcDestroyAddr, handle);
    work->draw_up_task = call_AsdTask_CreateDraw(
        "BIBLE DEVIL UP", 0x6F, 1, 0, kDrawUpCallbackAddr, 0, handle, work->calc_task);
    work->draw_down_task = call_AsdTask_CreateDraw(
        "BIBLE DEVIL DOWN", 0xE6, 1, 0, kDrawDownCallbackAddr, 0, handle, work->calc_task);

    call_unite_00232800(At(work, 0xC8), 0x140, 0, 0x1D);

    void* ui = call_AsdMemory_002c23f8(0x68);
    if (ui != nullptr) {
        call_unite_002333bc(ui);
        *static_cast<void**>(ui) = reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(kUiListVtableAddr));
    }
    work->ui_list = static_cast<UniteUiList*>(ui);
    *reinterpret_cast<void**>(At(ui, 0x64)) = At(work, 0xC8);

    call_unite_0022d5c8(work);

    call_unite_003aad60(work->selected_ids);
    call_unite_0022df7c(work->selected_ids, 0);

    s32 visible = call_unite_002338ac(At(work, 0x20));
    for (s32 i = 0; i < visible; ++i) {
        s16 demon_id = static_cast<s16>(work->list.entries[i].demon_id);
#ifdef MUTANT_SKIP_LOOP_MARK
        if (demon_id == 0) {
            call_unite_0022df7c(work->selected_ids, static_cast<u16>(demon_id));
        }
#else
        if (demon_id != 0) {
            call_unite_0022df7c(work->selected_ids, static_cast<u16>(demon_id));
        }
#endif
    }

    call_unite_00233600(At(work, 0xDC));

    s32 rows_count = work->result_count;
#ifndef MUTANT_NO_CLAMP_ROWS
    if (rows_count >= 0xA) {
        rows_count = 0xA;
    }
#endif
    call_unite_00233804(&work->result_rows, 0x1D, 0x40E, rows_count);

    work->result_rows.enabled = 1;
    call_camp_0029f10c(0, 0x323232FF);
    work->field_014 = 0;
    work->field_018 = 0;
    call_unite_002e32c8();
    mgr->field_04 = -1;

    call_camp_0022d33c(work);
}
