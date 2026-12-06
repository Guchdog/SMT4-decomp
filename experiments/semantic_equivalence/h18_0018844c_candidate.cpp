#include "engine/asd_runtime.h"

using smt4::engine::CampSlotCommandWork;

namespace {

constexpr u32 ADDR_CAMP_WORK_PTR = 0x0043DA90u;

constexpr u32 ADDR_SCRIPT_VM_002B66EC = 0x002B66ECu;
constexpr u32 ADDR_ENGINE_0029A400    = 0x0029A400u;
constexpr u32 ADDR_CAMP_0029E248      = 0x0029E248u;
constexpr u32 ADDR_SCRIPT_VM_0029E398 = 0x0029E398u;
constexpr u32 ADDR_SCRIPT_VM_0029A3C4 = 0x0029A3C4u;
constexpr u32 ADDR_SCRIPT_VM_0029C768 = 0x0029C768u;
constexpr u32 ADDR_SCRIPT_VM_0029CCF8 = 0x0029CCF8u;
constexpr u32 ADDR_ENGINE_0029A384    = 0x0029A384u;
constexpr u32 ADDR_ENGINE_0029A368    = 0x0029A368u;
constexpr u32 ADDR_CAMP_0029D924      = 0x0029D924u;
constexpr u32 ADDR_CAMP_0029F260      = 0x0029F260u;
constexpr u32 ADDR_CAMP_0029F248      = 0x0029F248u;
constexpr u32 ADDR_CAMP_0029F278      = 0x0029F278u;
constexpr u32 ADDR_ENGINE_0029A320    = 0x0029A320u;
constexpr u32 ADDR_ENGINE_0029A2D0    = 0x0029A2D0u;
constexpr u32 ADDR_ENGINE_002AE16C    = 0x002AE16Cu;
constexpr u32 ADDR_ENGINE_002A06C8    = 0x002A06C8u;
constexpr u32 ADDR_ENGINE_0029A2B0    = 0x0029A2B0u;
constexpr u32 ADDR_UI_0029A25C        = 0x0029A25Cu;
constexpr u32 ADDR_ENGINE_0029A03C    = 0x0029A03Cu;
constexpr u32 ADDR_ENGINE_0029A020    = 0x0029A020u;
constexpr u32 ADDR_ENGINE_00299E60    = 0x00299E60u;
constexpr u32 ADDR_ENGINE_00299B9C    = 0x00299B9Cu;
constexpr u32 ADDR_ENGINE_002999E8    = 0x002999E8u;
constexpr u32 ADDR_UI_00299974        = 0x00299974u;
constexpr u32 ADDR_CAMP_002BF6D0      = 0x002BF6D0u;
constexpr u32 ADDR_CAMP_0029F878      = 0x0029F878u;
constexpr u32 ADDR_CAMP_002C1830      = 0x002C1830u;
constexpr u32 ADDR_ENGINE_00299874    = 0x00299874u;
constexpr u32 ADDR_ENGINE_0029960C    = 0x0029960Cu;
constexpr u32 ADDR_CAMP_002BC200      = 0x002BC200u;
constexpr u32 ADDR_SCRIPT_VM_002BF9E8 = 0x002BF9E8u;
constexpr u32 ADDR_ENGINE_0029957C    = 0x0029957Cu;
constexpr u32 ADDR_UI_0029D8FC        = 0x0029D8FCu;
constexpr u32 ADDR_ENGINE_00299558    = 0x00299558u;
constexpr u32 ADDR_ENGINE_0029EBA8    = 0x0029EBA8u;
constexpr u32 ADDR_ENGINE_0029EBF8    = 0x0029EBF8u;
constexpr u32 ADDR_ENGINE_002994B4    = 0x002994B4u;
constexpr u32 ADDR_SCRIPT_VM_002B8B78 = 0x002B8B78u;
constexpr u32 ADDR_SORTMENU_INIT      = 0x0029E63Cu;
constexpr u32 ADDR_ENGINE_0029E5C8    = 0x0029E5C8u;
constexpr u32 ADDR_CAMP_0029F10C      = 0x0029F10Cu;
constexpr u32 ADDR_CAMP_002B8CCC      = 0x002B8CCCu;
constexpr u32 ADDR_CAMP_002BDAC0      = 0x002BDAC0u;
constexpr u32 ADDR_SCRIPT_VM_002A7AA0 = 0x002A7AA0u;
constexpr u32 ADDR_ENGINE_00299410    = 0x00299410u;
constexpr u32 ADDR_ENGINE_002993D4    = 0x002993D4u;
constexpr u32 ADDR_CAMP_0029E8E8      = 0x0029E8E8u;
constexpr u32 ADDR_UI_002998D8        = 0x002998D8u;
constexpr u32 ADDR_FLAG_CHECK_EVENT   = 0x002C0BA8u;
constexpr u32 ADDR_CAMP_0029933C      = 0x0029933Cu;

inline u8* work_bytes(CampSlotCommandWork* w) {
    return reinterpret_cast<u8*>(w);
}

template <typename T>
inline T& work_field(CampSlotCommandWork* w, u32 offset) {
    return *reinterpret_cast<T*>(work_bytes(w) + offset);
}

inline u16* script_vm_002b66ec() {
    return reinterpret_cast<u16* (*)()>(ADDR_SCRIPT_VM_002B66EC)();
}
inline void engine_0029a400(s32 arg) {
    reinterpret_cast<void (*)(s32)>(ADDR_ENGINE_0029A400)(arg);
}
inline s32 camp_0029e248() {
    return reinterpret_cast<s32 (*)()>(ADDR_CAMP_0029E248)();
}
inline s32 script_vm_0029e398() {
    return reinterpret_cast<s32 (*)()>(ADDR_SCRIPT_VM_0029E398)();
}
inline void script_vm_0029a3c4(s32 arg) {
    reinterpret_cast<void (*)(s32)>(ADDR_SCRIPT_VM_0029A3C4)(arg);
}
inline void script_vm_0029c768(s32 arg) {
    reinterpret_cast<void (*)(s32)>(ADDR_SCRIPT_VM_0029C768)(arg);
}
inline void script_vm_0029ccf8() {
    reinterpret_cast<void (*)()>(ADDR_SCRIPT_VM_0029CCF8)();
}
inline void engine_0029a384(u16* table) {
    reinterpret_cast<void (*)(u16*)>(ADDR_ENGINE_0029A384)(table);
}
inline void engine_0029a368(u16* table) {
    reinterpret_cast<void (*)(u16*)>(ADDR_ENGINE_0029A368)(table);
}
inline void camp_0029d924(s32 arg) {
    reinterpret_cast<void (*)(s32)>(ADDR_CAMP_0029D924)(arg);
}
inline s32 camp_0029f260(const void* slot) {
    return reinterpret_cast<s32 (*)(const void*)>(ADDR_CAMP_0029F260)(slot);
}
inline s32 camp_0029f248(const void* slot) {
    return reinterpret_cast<s32 (*)(const void*)>(ADDR_CAMP_0029F248)(slot);
}
inline s32 camp_0029f278(void* slot, s32 arg) {
    return reinterpret_cast<s32 (*)(void*, s32)>(ADDR_CAMP_0029F278)(slot, arg);
}
inline void engine_0029a320(s32 idx, u32 id) {
    reinterpret_cast<void (*)(s32, u32)>(ADDR_ENGINE_0029A320)(idx, id);
}
inline void* engine_0029a2d0(const char* path, s32 arg) {
    return reinterpret_cast<void* (*)(const char*, s32)>(ADDR_ENGINE_0029A2D0)(path, arg);
}
inline s32 engine_002ae16c(void* model) {
    return reinterpret_cast<s32 (*)(void*)>(ADDR_ENGINE_002AE16C)(model);
}
inline void engine_002a06c8(void* model, s32 arg) {
    reinterpret_cast<void (*)(void*, s32)>(ADDR_ENGINE_002A06C8)(model, arg);
}
inline void engine_0029a2b0(void* part, s32 arg, f32 x, f32 y, f32 z) {
    reinterpret_cast<void (*)(void*, s32, f32, f32, f32)>(ADDR_ENGINE_0029A2B0)(part, arg, x, y, z);
}
inline s32 ui_0029a25c() {
    return reinterpret_cast<s32 (*)()>(ADDR_UI_0029A25C)();
}
inline void engine_0029a03c(u32 cmd) {
    reinterpret_cast<void (*)(u32)>(ADDR_ENGINE_0029A03C)(cmd);
}
inline void engine_0029a020(s32 arg) {
    reinterpret_cast<void (*)(s32)>(ADDR_ENGINE_0029A020)(arg);
}
inline void engine_00299e60(void* slot, s32 arg) {
    reinterpret_cast<void (*)(void*, s32)>(ADDR_ENGINE_00299E60)(slot, arg);
}
inline void engine_00299b9c(u32 cmd) {
    reinterpret_cast<void (*)(u32)>(ADDR_ENGINE_00299B9C)(cmd);
}
inline void engine_002999e8(u32 cmd) {
    reinterpret_cast<void (*)(u32)>(ADDR_ENGINE_002999E8)(cmd);
}
inline void ui_00299974(s32 arg) {
    reinterpret_cast<void (*)(s32)>(ADDR_UI_00299974)(arg);
}
inline void* camp_002bf6d0(s32 a, s32 b) {
    return reinterpret_cast<void* (*)(s32, s32)>(ADDR_CAMP_002BF6D0)(a, b);
}
inline s32 camp_0029f878(void* slot, void* node, void* buf, s32 a3, s32 a4, s32 a5, u8* flag, s32 a7, s32 a8) {
    return reinterpret_cast<s32 (*)(void*, void*, void*, s32, s32, s32, u8*, s32, s32)>(ADDR_CAMP_0029F878)(
        slot, node, buf, a3, a4, a5, flag, a7, a8);
}
inline s32 camp_002c1830(s32 a, s32 b) {
    return reinterpret_cast<s32 (*)(s32, s32)>(ADDR_CAMP_002C1830)(a, b);
}
inline s32 engine_00299874(u32 id) {
    return reinterpret_cast<s32 (*)(u32)>(ADDR_ENGINE_00299874)(id);
}
inline void engine_0029960c(s32 arg) {
    reinterpret_cast<void (*)(s32)>(ADDR_ENGINE_0029960C)(arg);
}
inline void camp_002bc200(u32 id) {
    reinterpret_cast<void (*)(u32)>(ADDR_CAMP_002BC200)(id);
}
inline void script_vm_002bf9e8(u32 id) {
    reinterpret_cast<void (*)(u32)>(ADDR_SCRIPT_VM_002BF9E8)(id);
}
inline void engine_0029957c(s32 idx) {
    reinterpret_cast<void (*)(s32)>(ADDR_ENGINE_0029957C)(idx);
}
inline s32 ui_0029d8fc(s32 val) {
    return reinterpret_cast<s32 (*)(s32)>(ADDR_UI_0029D8FC)(val);
}
inline void engine_00299558(void* list, s32 row) {
    reinterpret_cast<void (*)(void*, s32)>(ADDR_ENGINE_00299558)(list, row);
}
inline s32 engine_0029eba8(const void* list) {
    return reinterpret_cast<s32 (*)(const void*)>(ADDR_ENGINE_0029EBA8)(list);
}
inline s32 engine_0029ebf8(const void* list) {
    return reinterpret_cast<s32 (*)(const void*)>(ADDR_ENGINE_0029EBF8)(list);
}
inline u32 engine_002994b4(s32 field98, s32 current) {
    return reinterpret_cast<u32 (*)(s32, s32)>(ADDR_ENGINE_002994B4)(field98, current);
}
inline void script_vm_002b8b78(s32 arg) {
    reinterpret_cast<void (*)(s32)>(ADDR_SCRIPT_VM_002B8B78)(arg);
}
inline void sort_menu_init(s32 a, s32 b) {
    reinterpret_cast<void (*)(s32, s32)>(ADDR_SORTMENU_INIT)(a, b);
}
inline void engine_0029e5c8(s32 arg) {
    reinterpret_cast<void (*)(s32)>(ADDR_ENGINE_0029E5C8)(arg);
}
inline void camp_0029f10c(s32 a, u32 b) {
    reinterpret_cast<void (*)(s32, u32)>(ADDR_CAMP_0029F10C)(a, b);
}
inline u8 camp_002b8ccc() {
    return reinterpret_cast<u8 (*)()>(ADDR_CAMP_002B8CCC)();
}
inline void camp_002bdac0(void* obj, s32 a, s32 b) {
    reinterpret_cast<void (*)(void*, s32, s32)>(ADDR_CAMP_002BDAC0)(obj, a, b);
}
inline void script_vm_002a7aa0(void* model) {
    reinterpret_cast<void (*)(void*)>(ADDR_SCRIPT_VM_002A7AA0)(model);
}
inline void engine_00299410(void* slot, s32 arg) {
    reinterpret_cast<void (*)(void*, s32)>(ADDR_ENGINE_00299410)(slot, arg);
}
inline void engine_002993d4() {
    reinterpret_cast<void (*)()>(ADDR_ENGINE_002993D4)();
}
inline void camp_0029e8e8(s32 a, s32 b) {
    reinterpret_cast<void (*)(s32, s32)>(ADDR_CAMP_0029E8E8)(a, b);
}
inline void ui_002998d8(s32 idx, u32 id) {
    reinterpret_cast<void (*)(s32, u32)>(ADDR_UI_002998D8)(idx, id);
}
inline s32 flag_check_event_bit(s32 bit) {
    return reinterpret_cast<s32 (*)(s32)>(ADDR_FLAG_CHECK_EVENT)(bit);
}
inline void camp_0029933c() {
    reinterpret_cast<void (*)()>(ADDR_CAMP_0029933C)();
}

__attribute__((always_inline)) inline void notify_slot_script_event(u32 command) {
    switch (command) {
    case 0x11:
        script_vm_002b8b78(flag_check_event_bit(0x410) ? 14 : 21);
        break;
    case 0x12:
        script_vm_002b8b78(15);
        break;
    case 0x13:
        script_vm_002b8b78(16);
        break;
    case 0x14:
        script_vm_002b8b78(flag_check_event_bit(0x410) ? 17 : 22);
        break;
    case 0x15:
        script_vm_002b8b78(18);
        break;
    case 0x16:
        script_vm_002b8b78(19);
        break;
    case 0x17:
        script_vm_002b8b78(20);
        break;
    default:
        break;
    }
}

__attribute__((always_inline)) inline void scan_records(CampSlotCommandWork* work, u8* slot, const u16* ids, u16* table, u32 command, bool upward) {
    const s32 index = camp_0029f260(slot) + camp_0029f248(slot);
    const u32 id = ids[index];

    if (command == 0x14) {
        if (table[3] != static_cast<u16>(id)) {
            if (!upward) {
                engine_0029957c(0);
            }
            ui_00299974(0);
            work->field_032 = 1;
        }
    } else if (command == 0x15) {
        if (table[4] != static_cast<u16>(id)) {
            engine_0029957c(1);
            ui_00299974(0);
            work->field_032 = 1;
        }
    } else if (command == 0x16) {
        if (table[5] != static_cast<u16>(id)) {
            if (upward) {
                engine_0029957c(2);
            }
            ui_00299974(0);
            work->field_032 = 1;
        }
    }

    s32 row = engine_0029eba8(work_bytes(work) + 0x34);
    const s32 count = engine_0029ebf8(work_bytes(work) + 0x34);

    s32 i = 0;
    if (count > 0) {
        for (;;) {
            if (upward) {
                ++row;
                if (row >= engine_0029ebf8(work_bytes(work) + 0x34)) {
                    row = 0;
                }
            } else {
                if (--row < 0) {
                    row = engine_0029ebf8(work_bytes(work) + 0x34) - 1;
                }
            }
            u8* const record = work_bytes(work) + row * 0x64;
            s32 sub = engine_0029ebf8(record + 0x2A4);
            if (!flag_check_event_bit(0x410) && row > 0) {
                sub = engine_0029ebf8(record + 0x36C);
            }
            if (sub > 0) {
                engine_00299558(work_bytes(work) + 0x34, row);
                const s32 current = engine_0029eba8(work_bytes(work) + 0x34);
                command = engine_002994b4(work->field_098, current);
                engine_00299b9c(command);
                break;
            }
            ++i;
            if (engine_0029ebf8(work_bytes(work) + 0x34) <= i) {
                break;
            }
        }
    }

    engine_00299410(slot, 0);
    work->state = 2;
    notify_slot_script_event(command);
    camp_002bc200(0x0100016Fu);
}

}  // namespace

extern "C" void h18_0018844c_candidate(u32 command) {
    CampSlotCommandWork* const work =
        *reinterpret_cast<CampSlotCommandWork* const*>(ADDR_CAMP_WORK_PTR);
    u16* const table = script_vm_002b66ec();

    u8* slot = nullptr;
    const u16* ids = nullptr;
    s32 uses_slot = 0;
    switch (command) {
    case 0x11:
        slot = work_bytes(work) + 0x2A4;
        ids = reinterpret_cast<const u16*>(work_bytes(work) + 0x1E7C);
        break;
    case 0x12:
        slot = work_bytes(work) + 0x308;
        ids = reinterpret_cast<const u16*>(work_bytes(work) + 0x1F6C);
        break;
    case 0x13:
        slot = work_bytes(work) + 0x36C;
        ids = reinterpret_cast<const u16*>(work_bytes(work) + 0x205C);
        break;
    case 0x14:
        slot = work_bytes(work) + 0x3D0;
        ids = reinterpret_cast<const u16*>(work_bytes(work) + 0x20C0);
        uses_slot = 1;
        break;
    case 0x15:
        slot = work_bytes(work) + 0x434;
        ids = reinterpret_cast<const u16*>(work_bytes(work) + 0x21B0);
        uses_slot = 1;
        break;
    case 0x16:
        slot = work_bytes(work) + 0x498;
        ids = reinterpret_cast<const u16*>(work_bytes(work) + 0x22A0);
        uses_slot = 1;
        break;
    case 0x17:
        slot = work_bytes(work) + 0x4FC;
        ids = reinterpret_cast<const u16*>(work_bytes(work) + 0x2390);
        uses_slot = 1;
        break;
    default:
        break;
    }

    engine_0029a400(static_cast<s32>(command) - 0x11);

    switch (work->state) {
    case 0: {
        if (camp_0029e248() != 0) {
            return;
        }
        if (script_vm_0029e398() == 0) {
            return;
        }
        script_vm_0029a3c4(3);
        script_vm_0029c768(1);
        engine_0029a384(table);
        engine_0029a368(table);
        camp_0029d924(1);

        const s32 index = camp_0029f260(slot) + camp_0029f248(slot);
        const u32 selected = ids[index];

        if (command == 0x14) {
            engine_0029a320(1, table[4]);
            engine_0029a320(2, table[5]);
            engine_0029a320(0, selected);
        } else if (command == 0x15) {
            engine_0029a320(0, table[3]);
            engine_0029a320(2, table[5]);
            engine_0029a320(1, selected);
        } else if (command == 0x16) {
            engine_0029a320(0, table[3]);
            engine_0029a320(1, table[4]);
            engine_0029a320(2, selected);
        } else {
            engine_0029a320(0, table[3]);
            engine_0029a320(1, table[4]);
            engine_0029a320(2, table[5]);
        }

        void* const model = engine_0029a2d0("player/pl_dammy.bam", 7);
        work_field<void*>(work, 0x25C0) = model;
        ++work->state;
        return;
    }

    case 1: {
        void* const model = work_field<void*>(work, 0x25C0);
        if (engine_002ae16c(model) != 0) {
            u8* const part = *reinterpret_cast<u8**>(static_cast<u8*>(model) + 8);
            if (*reinterpret_cast<s32*>(part + 0x0C) < 0) {
                engine_002a06c8(model, 1);
                engine_0029a2b0(part, 0, 0.0f, -10000.0f, 0.0f);
            }
        }
        if (ui_0029a25c() == 0) {
            return;
        }
        if (engine_002ae16c(model) == 0) {
            return;
        }
        if (uses_slot != 0) {
            work->field_032 = 1;
        }
        ++work->state;
        return;
    }

    case 2: {
        switch (command) {
        case 0x11:
            engine_0029a03c(0x11);
            engine_0029a020(0);
            break;
        case 0x12:
            engine_0029a03c(0x12);
            engine_0029a020(0);
            break;
        case 0x13:
            engine_0029a03c(0x13);
            engine_0029a020(0);
            break;
        case 0x14:
            engine_0029a03c(0x14);
            engine_0029a020(1);
            break;
        case 0x15:
            engine_0029a03c(0x15);
            engine_0029a020(0);
            break;
        case 0x16:
            engine_0029a03c(0x16);
            engine_0029a020(2);
            break;
        case 0x17:
            engine_0029a03c(0x17);
            engine_0029a020(0);
            break;
        default:
            break;
        }

        work->field_033 = 0;
        engine_00299e60(slot, 0);
        engine_00299b9c(command);
        if (uses_slot == 0) {
            engine_002999e8(command);
        }
        ++work->state;
        return;
    }

    case 3: {
        const s8 slot_61 = reinterpret_cast<const s8*>(slot)[0x61];
        const s8 slot_60 = reinterpret_cast<const s8*>(slot)[0x60];

        if (work->field_024 == 0x29) {
            work->field_024 = 0x1A;
            if (uses_slot == 0) {
                engine_002999e8(command);
                goto state3_buttons;
            }
            ui_00299974(0);
            work->field_032 = 1;
            goto state3_buttons;
        }

    state3_buttons:
        if (slot_61 != 0 || slot_60 != 0) {
            if (uses_slot == 0) {
                goto state3_active;
            }
            ui_00299974(0);
            work->field_032 = 1;
            goto state3_active;
        }

        if (work->field_032 != 0) {
            const s32 index = camp_0029f260(slot) + camp_0029f248(slot);
            const u32 id = ids[index];
            if (command == 0x14) {
                ui_002998d8(0, id);
            } else if (command == 0x15) {
                ui_002998d8(1, id);
            } else if (command == 0x16) {
                ui_002998d8(2, id);
            }
            if (uses_slot != 0) {
                engine_002999e8(command);
            }
            work->field_032 = 0;
        } else {
            if (ui_0029a25c() != 0) {
                ui_00299974(1);
            }
        }

    state3_active:
        if (ui_0029a25c() == 0) {
            return;
        }

        void* const node = camp_002bf6d0(0x1D, 0x572);
        u8 flag14 = 0;
        const s32 a3 = *reinterpret_cast<const s16*>(work_bytes(work) + 0xE02);
        const s32 a4 = *reinterpret_cast<const s16*>(work_bytes(work) + 0xE04);
        const s32 a5 = *reinterpret_cast<const s16*>(work_bytes(work) + 0xE06);

        if (camp_0029f878(slot, node, work_bytes(work) + 0xE0C, a3, a4, a5, &flag14, 0, 1) != 0 ||
            camp_0029f278(slot, 1) != 0) {
            engine_00299b9c(command);
            engine_002999e8(command);
            return;
        }

        if (camp_002c1830(0, 1) != 0 || flag14 != 0) {
            const s32 index = camp_0029f260(slot) + camp_0029f248(slot);
            const u32 id = ids[index];
            if (engine_00299874(id) == 0) {
                camp_002bc200(0x0100016Eu);
                return;
            }

            s32 changed = 1;
            const u32 tbl_idx = command - 0x11;
            if (tbl_idx <= 6) {
                const u16 old = table[tbl_idx];
                table[tbl_idx] = static_cast<u16>(id);
                if (old == static_cast<u16>(id)) {
                    changed = 0;
                }
            }

            engine_0029960c(0);
            if (changed == 0) {
                return;
            }
            engine_0029a384(table);
            engine_0029a368(table);
            camp_002bc200(0x0100016Du);
            script_vm_002bf9e8(0x0100025Fu);
            return;
        }

        if (camp_002c1830(1, 1) != 0) {
            ui_00299974(0);
            engine_0029957c(0);
            engine_0029957c(1);
            engine_0029957c(2);
            ++work->state;
            camp_002bc200(0x0100016Eu);
            return;
        }

        const u8 touch_a = *reinterpret_cast<const u8*>(work_bytes(work) + 0xE08);
        const u8 touch_b = *reinterpret_cast<const u8*>(work_bytes(work) + 0xE0A);
        if (camp_002c1830(8, 0) != 0 || ui_0029d8fc(touch_a) == 6) {
            scan_records(work, slot, ids, table, command, false);
            return;
        }

        if (camp_002c1830(7, 0) != 0 || ui_0029d8fc(touch_b) == 6) {
            scan_records(work, slot, ids, table, command, true);
            return;
        }

        if (camp_002c1830(9, 1) == 0) {
            return;
        }

        switch (command) {
        case 0x11:
            sort_menu_init(5, 0);
            engine_0029e5c8(6);
            engine_0029e5c8(0x11);
            engine_0029e5c8(0x12);
            engine_0029e5c8(3);
            break;
        case 0x12:
            sort_menu_init(6, 0);
            engine_0029e5c8(6);
            engine_0029e5c8(0x11);
            engine_0029e5c8(0x12);
            engine_0029e5c8(3);
            break;
        case 0x13:
            sort_menu_init(7, 0);
            engine_0029e5c8(6);
            engine_0029e5c8(0x1F);
            engine_0029e5c8(0x13);
            engine_0029e5c8(3);
            break;
        case 0x14:
            sort_menu_init(8, 0);
            engine_0029e5c8(4);
            engine_0029e5c8(0x24);
            engine_0029e5c8(0x25);
            engine_0029e5c8(0x26);
            engine_0029e5c8(0x27);
            engine_0029e5c8(0x28);
            engine_0029e5c8(3);
            break;
        case 0x16:
            sort_menu_init(0xA, 0);
            engine_0029e5c8(4);
            engine_0029e5c8(0x24);
            engine_0029e5c8(0x25);
            engine_0029e5c8(0x26);
            engine_0029e5c8(0x27);
            engine_0029e5c8(0x28);
            engine_0029e5c8(3);
            break;
        case 0x15:
            sort_menu_init(9, 0);
            engine_0029e5c8(4);
            engine_0029e5c8(0x32);
            engine_0029e5c8(3);
            break;
        case 0x17:
            sort_menu_init(0xB, 0);
            engine_0029e5c8(0x33);
            engine_0029e5c8(3);
            break;
        default:
            break;
        }

        camp_0029f10c(0, 0x323232FFu);
        work->field_033 = 1;
        work->field_031 = camp_002b8ccc();
        work_field<u32>(work, 0x24) = work_field<u32>(work, 0x18);
        work_field<u32>(work, 0x18) = 0x28;
        work_field<u32>(work, 0x1C) = 0;
        work_field<u32>(work, 0x14) = 0;
        camp_002bc200(0x0100016Du);
        return;
    }

    case 4: {
        if (ui_0029a25c() == 0) {
            return;
        }
        engine_0029a400(-1);
        script_vm_0029c768(0);
        script_vm_0029ccf8();
        script_vm_0029a3c4(0);
        engine_00299b9c(0);
        camp_002bdac0(work_bytes(work) + 0x6D4, 3, 0);
        work->field_020 = 6;

        work_field<u32>(work, 0x24) = work_field<u32>(work, 0x18);
        work_field<u32>(work, 0x18) = 5;
        work_field<u32>(work, 0x1C) = 0;
        work_field<u32>(work, 0x14) = 0;

        void* const model = work_field<void*>(work, 0x25C0);
        script_vm_002a7aa0(model);
        work_field<void*>(work, 0x25C0) = nullptr;
        engine_00299410(slot, 0);
        engine_002993d4();
        camp_0029e8e8(1, 0);
        camp_0029933c();
        return;
    }

    default:
        return;
    }
}
