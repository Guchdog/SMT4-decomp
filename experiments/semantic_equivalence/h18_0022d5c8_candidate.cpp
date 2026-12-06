#include "camp/unite_extras.h"

#include <cstdint>

namespace {

using smt4::camp::UniteBibleRow;
using smt4::camp::UniteExtrasWork;
using smt4::camp::UniteGamedataRecord;
using smt4::camp::UnitePickEntry;
using smt4::camp::UnitePickList;
using smt4::camp::UniteResultRows;
using smt4::camp::UniteUiList;

inline u8* At(void* base, u32 offset) {
    return static_cast<u8*>(base) + offset;
}

inline void call_shop_002339e8(UniteUiList* list) {
    reinterpret_cast<void (*)(UniteUiList*)>(0x002339E8u)(list);
}

inline void call_shop_002339ac(UniteResultRows* rows) {
    reinterpret_cast<void (*)(UniteResultRows*)>(0x002339ACu)(rows);
}

inline void call_unite_0022e490(UnitePickList* list) {
    reinterpret_cast<void (*)(UnitePickList*)>(0x0022E490u)(list);
}

inline u8* call_camp_002a8a08() {
    return reinterpret_cast<u8* (*)()>(0x002A8A08u)();
}

inline u32 call_camp_002cd2cc(const UniteGamedataRecord* record) {
    return reinterpret_cast<u32 (*)(const UniteGamedataRecord*)>(0x002CD2CCu)(record);
}

inline const UniteBibleRow* call_Battle_GetTalkEntry(u16 demon_id) {
    return reinterpret_cast<const UniteBibleRow* (*)(u32)>(0x002B9364u)(demon_id);
}

inline void call_camp_0022e310(UnitePickEntry* out, u16 id, u32 mode) {
    reinterpret_cast<void (*)(UnitePickEntry*, u32, u32)>(0x0022E310u)(
        out, id, mode);
}

inline u32 call_camp_0029d100(u16 id, u32 mode, u32 a2, u32 a3, u32 a4) {
    return reinterpret_cast<u32 (*)(u32, u32, u32, u32, u32)>(0x0029D100u)(
        id, mode, a2, a3, a4);
}

inline void call_unite_0022e2ec(UnitePickList* list, const UnitePickEntry* entry) {
    reinterpret_cast<void (*)(UnitePickList*, const UnitePickEntry*)>(0x0022E2ECu)(
        list, entry);
}

inline void call_unite_002338c4(void* panel, u32 a1, s32 a2, u32 a3, u32 a4, u32 a5) {
    reinterpret_cast<void (*)(void*, u32, s32, u32, u32, u32)>(0x002338C4u)(
        panel, a1, a2, a3, a4, a5);
}

inline u32 call_camp_0029ed08(u16 demon_id) {
    return reinterpret_cast<u32 (*)(u32)>(0x0029ED08u)(demon_id);
}

inline s32 call_unite_003ad8c0(s32 available, s32 total) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x003AD8C0u)(available, total);
}

inline u8* call_camp_002a0fac() {
    return reinterpret_cast<u8* (*)()>(0x002A0FACu)();
}

inline void call_unite_0022e290(UnitePickList* list, s8 sort_mode) {
    reinterpret_cast<void (*)(UnitePickList*, s8)>(0x0022E290u)(list, sort_mode);
}

inline u8 call_unite_0022e244(UnitePickList* list) {
    return reinterpret_cast<u8 (*)(UnitePickList*)>(0x0022E244u)(list);
}

inline void call_unite_00233804(UniteResultRows* rows, u32 a1, u32 a2, s32 count) {
    reinterpret_cast<void (*)(UniteResultRows*, u32, u32, s32)>(0x00233804u)(
        rows, a1, a2, count);
}

inline void call_AsdSound_GetTableEntry(u32 id) {
    reinterpret_cast<void (*)(u32)>(0x002C583Cu)(id);
}

} // namespace

extern "C" void h18_0022d5c8_candidate(void* raw_work) {
    UniteExtrasWork* work = static_cast<UniteExtrasWork*>(raw_work);
    UniteUiList* ui = work->ui_list;
    call_shop_002339e8(ui);

    UniteResultRows* rows = &work->result_rows;
    call_shop_002339ac(rows);

    UnitePickList* list = &work->list;
    if (work->list_mode == 1) {
        call_unite_0022e490(list);
        const u8* base = call_camp_002a8a08();
        u32 roster_count = base[0x910B];
        for (u32 i = 0; i < roster_count; ++i) {
            s8 slot = static_cast<s8>(base[0x90F0 + i]);
            if (slot < 0) {
                continue;
            }
            const UniteGamedataRecord* record =
                reinterpret_cast<const UniteGamedataRecord*>(
                    base + 0x90 + static_cast<u32>(slot) * 0x604);
            if (call_camp_002cd2cc(record) != 0) {
                continue;
            }
            const UniteBibleRow* row = call_Battle_GetTalkEntry(record->demon_id);
            UnitePickEntry entry{};
            call_camp_0022e310(&entry, row->id, 1);
            entry.field_08 = call_camp_0029d100(
                row->id, work->sort_mode, 0,
                work->completion >= 0x64 ? 1u : 0u, 0);
            call_unite_0022e2ec(list, &entry);
        }

#ifdef MUTANT_WRONG_LIST_CAPACITY
        list->capacity = 0x10;
#else
        list->capacity = 0x18;
#endif
        call_unite_002338c4(At(work, 0x20), 0xA,
                            static_cast<s16>(list->count), 0, 1, 1);
        work->result_field_02d = 1;

        s32 available = 0;
        s32 total = 0;
        for (u32 i = 0; i < 0x4FF; ++i) {
            const UniteBibleRow* row =
                call_Battle_GetTalkEntry(static_cast<u16>(i + 1));
            if (row == nullptr) {
                continue;
            }
            if ((row->flags & 1) == 0) {
                continue;
            }
            ++total;
            if (call_camp_0029ed08(row->id) != 0) {
                ++available;
            }
        }
        work->completion = static_cast<s8>(call_unite_003ad8c0(available, total));
        call_AsdSound_GetTableEntry(0);
    } else {
        call_unite_0022e490(list);
        u32 available = 0;
        for (u32 i = 0; i < 0x4FF; ++i) {
            const UniteBibleRow* row =
                call_Battle_GetTalkEntry(static_cast<u16>(i + 1));
            if (row == nullptr) {
                continue;
            }
            if ((row->flags & 1) == 0) {
                continue;
            }
            ++available;
            if (call_camp_0029ed08(row->id) == 0) {
                continue;
            }
            UnitePickEntry entry{};
            call_camp_0022e310(&entry, row->id, 0);
            entry.field_08 = call_camp_0029d100(
                row->id, work->sort_mode, 0,
                work->completion >= 0x64 ? 1u : 0u, 0);
            call_unite_0022e2ec(list, &entry);
        }

        list->capacity = static_cast<s16>(available);
        if (list->count != 0) {
            u8* selector = call_camp_002a0fac() + 0xF;
            u8 raw = *selector;
            s8 sort_mode;
            switch (raw & 0x7F) {
                case 1:  sort_mode = 6;    break;
                case 2:  sort_mode = 4;    break;
                case 3:  sort_mode = 0x16; break;
                case 7:  sort_mode = 0x18; break;
                default:
                    *selector = static_cast<u8>((raw & 0x80) | 1);
                    sort_mode = 6;
                    break;
            }
            raw = *selector;
#ifndef MUTANT_SKIP_HIGH_BIT_SORT
            if ((raw & 0x80) != 0) {
                sort_mode = static_cast<s8>(sort_mode + 1);
            }
#endif
            call_unite_0022e290(list, sort_mode);
        }
        call_unite_002338c4(At(work, 0x20), 0xA,
                            static_cast<s16>(list->count), 0, 1, 1);
        work->result_field_02d = 1;
        work->completion = static_cast<s8>(call_unite_0022e244(list));
        call_AsdSound_GetTableEntry(0);
    }

    void** vtable = ui->vtable;
    reinterpret_cast<void (*)(UniteUiList*, void*)>(
        reinterpret_cast<std::uintptr_t>(vtable[2]))(ui, At(work, 0x20));
    u16* flags = reinterpret_cast<u16*>(At(ui, 4));
    *flags = static_cast<u16>(*flags | 0x1000);
    s32 rows_count = work->result_count;
#ifndef MUTANT_NO_CLAMP_ROWS
    if (rows_count >= 0xA) {
        rows_count = 0xA;
    }
#endif
    call_unite_00233804(rows, 0x1D, 0x40E, rows_count);
    rows->enabled = 1;
    call_AsdSound_GetTableEntry(0);
}
