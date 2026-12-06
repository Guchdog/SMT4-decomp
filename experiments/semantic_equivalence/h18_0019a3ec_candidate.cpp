#include "types.h"

namespace {

template <typename T>
inline T read_mem(const u8* base, u32 off) {
    return *reinterpret_cast<const T*>(base + off);
}

template <typename T>
inline void write_mem(u8* base, u32 off, T val) {
    *reinterpret_cast<T*>(base + off) = val;
}

using FnRetS32_0 = s32 (*)();
using FnRetU8Ptr_0 = u8* (*)();
using FnRetS32_Ptr = s32 (*)(void*);
using FnRetS32_U32 = s32 (*)(u32);
using FnRetS32_S32 = s32 (*)(s32);
using FnRetU8Ptr_S32 = u8* (*)(s32);
using FnRetU8Ptr_U32 = u8* (*)(u32);
using FnRetU8Ptr_U32_U32 = u8* (*)(u32, u32);
using FnRetS32_U32_U32 = s32 (*)(u32, u32);
using FnRetS32_S32_U32 = s32 (*)(s32, u32);
using FnRetS32_Ptr_U32 = s32 (*)(void*, u32);
using FnRetS32_Ptr_S32 = s32 (*)(void*, s32);
using FnVoid_0 = void (*)();
using FnVoid_U32 = void (*)(u32);
using FnVoid_S32 = void (*)(s32);
using FnVoid_U32_U32 = void (*)(u32, u32);
using FnVoid_Ptr = void (*)(void*);
using FnVoid_Ptr_S32 = void (*)(void*, s32);
using FnVoid_Ptr_U32 = void (*)(void*, u32);
using FnVoid_Ptr_U32_U32 = void (*)(void*, u32, u32);
using FnVoid_Ptr_U32_S32 = void (*)(void*, u32, s32);
using FnVoid_Ptr_S32_S32 = void (*)(void*, s32, s32);
using FnVoid_Ptr_S32_U32 = void (*)(void*, s32, u32);
using FnVoid_S32_U32 = void (*)(s32, u32);
using FnVoid_S32_S32_Ptr_Ptr = void (*)(s32, s32, void*, void*);
using FnVoid_Ptr_Ptr_Ptr = void (*)(void*, void*, void*);
using FnVoid_Ptr_U32_U32_U32_U32_U32 = void (*)(void*, u32, u32, u32, u32, u32);
using FnRetS32_Ptr_U32_Ptr_S32_S32_S32_U32_Ptr_U32 = s32 (*)(void*, u32, void*, s32, s32, s32, u32, void*, u32);
using FnDivMod = u64 (*)(s32, s32);

inline u8* ui_get_context() {
    return reinterpret_cast<FnRetU8Ptr_0>(0x00293C98u)();
}

inline u8* script_vm_get_data() {
    return reinterpret_cast<FnRetU8Ptr_0>(0x002B66ECu)();
}

inline s32 script_vm_check_flag(u32 flag) {
    return reinterpret_cast<FnRetS32_U32>(0x002C0BA8u)(flag);
}

inline u8* camp_get_party_table() {
    return reinterpret_cast<FnRetU8Ptr_0>(0x002A8A08u)();
}

inline u8* camp_get_demon(s32 idx) {
    return reinterpret_cast<FnRetU8Ptr_S32>(0x002A89E4u)(idx);
}

inline s32 ui_panel_active(void* panel) {
    return reinterpret_cast<FnRetS32_Ptr>(0x002BF9F0u)(panel);
}

inline void camp_panel_set_state(void* panel, u32 state) {
    reinterpret_cast<FnVoid_Ptr_U32>(0x002BF030u)(panel, state);
}

inline void camp_panel_update(void* panel, u32 count, u32 max_v, u32 a, u32 b, u32 c) {
    reinterpret_cast<FnVoid_Ptr_U32_U32_U32_U32_U32>(0x0029FAE8u)(panel, count, max_v, a, b, c);
}

inline void camp_panel_set_index(void* panel, s32 idx) {
    reinterpret_cast<FnVoid_Ptr_S32>(0x0029EDFCu)(panel, idx);
}

inline s32 engine_list_get_cursor(void* list) {
    return reinterpret_cast<FnRetS32_Ptr>(0x0029EBA8u)(list);
}

inline s32 engine_list_get_count(void* list) {
    return reinterpret_cast<FnRetS32_Ptr>(0x0029EBF8u)(list);
}

inline void camp_list_set_cursor(void* list, s32 pos) {
    reinterpret_cast<FnVoid_Ptr_S32>(0x0029EB58u)(list, pos);
}

inline s32 camp_list_update(void* list, u32 a, void* b, s32 c, s32 d, s32 e, u32 f, void* g, u32 h) {
    return reinterpret_cast<FnRetS32_Ptr_U32_Ptr_S32_S32_S32_U32_Ptr_U32>(0x0029F878u)(
        list, a, b, c, d, e, f, g, h);
}

inline s32 camp_list_get_page_start(void* list) {
    return reinterpret_cast<FnRetS32_Ptr>(0x0029F260u)(list);
}

inline s32 camp_list_get_page_offset(void* list) {
    return reinterpret_cast<FnRetS32_Ptr>(0x0029F248u)(list);
}

inline s32 camp_list_check_input(void* list, u32 a) {
    return reinterpret_cast<FnRetS32_Ptr_U32>(0x0029F278u)(list, a);
}

inline s32 camp_check_input(u32 btn, u32 repeat) {
    return reinterpret_cast<FnRetS32_U32_U32>(0x002C1830u)(btn, repeat);
}

inline s32 camp_get_substate(u8* obj, u32 a) {
    return reinterpret_cast<FnRetS32_Ptr_U32>(0x00297F40u)(obj, a);
}

inline void camp_update_substate(u8* obj, s32 state, u32 slot) {
    reinterpret_cast<FnVoid_Ptr_S32_U32>(0x00297E30u)(obj, state, slot);
}

inline void camp_set_state(u8* obj, s32 state, u32 flag) {
    reinterpret_cast<FnVoid_Ptr_S32_U32>(0x002983DCu)(obj, state, flag);
}

inline void camp_play_se(u32 se) {
    reinterpret_cast<FnVoid_U32>(0x002BC200u)(se);
}

inline void camp_refresh_views(u8* obj) {
    reinterpret_cast<FnVoid_Ptr>(0x002931F0u)(obj);
}

inline s32 camp_is_ready() {
    return reinterpret_cast<FnRetS32_0>(0x0028D838u)();
}

inline s32 battle_is_flag_set(u32 flag) {
    return reinterpret_cast<FnRetS32_U32>(0x002931CCu)(flag);
}

inline u8* camp_get_tbb_entry(u32 a, u32 b) {
    return reinterpret_cast<FnRetU8Ptr_U32_U32>(0x002BF6D0u)(a, b);
}

inline s32 camp_subpanel_set_state(void* panel, u32 state) {
    return reinterpret_cast<FnRetS32_Ptr_U32>(0x002B9220u)(panel, state);
}

inline void battle_subpanel_set(void* panel, u32 a, u32 b) {
    reinterpret_cast<FnVoid_Ptr_U32_U32>(0x002AF854u)(panel, a, b);
}

inline u8* battle_get_skill_data(u32 skill_id) {
    return reinterpret_cast<FnRetU8Ptr_U32>(0x002AE3F0u)(skill_id);
}

inline s32 camp_check_skill_target(s32 a, u32 skill_id) {
    return reinterpret_cast<FnRetS32_S32_U32>(0x00298A74u)(a, skill_id);
}

inline s32 camp_is_skill_usable(u32 skill_id) {
    return reinterpret_cast<FnRetS32_U32>(0x0028D5C4u)(skill_id);
}

inline s32 camp_get_skill_cost_type() {
    return reinterpret_cast<FnRetS32_0>(0x0028D5B4u)();
}

inline s32 battle_get_skill_cost_a(u32 skill_id, u32 flag) {
    return reinterpret_cast<FnRetS32_U32_U32>(0x0029AC70u)(skill_id, flag);
}

inline s32 battle_get_skill_cost_b(u32 skill_id) {
    return reinterpret_cast<FnRetS32_U32>(0x0029ABC0u)(skill_id);
}

inline s32 ui_get_button_action(s32 btn) {
    return reinterpret_cast<FnRetS32_S32>(0x0029D8FCu)(btn);
}

inline u8* slot_list(u8* obj, u32 slot) {
    return obj + 0x3088 + slot * 0x64;
}

inline u8* panel_8c(u8* obj, u32 base_off, s32 idx) {
    return obj + base_off + idx * 0x8C;
}

inline bool has_vm_410_data() {
    if (script_vm_check_flag(0x410u) == 0) {
        return false;
    }
    u8* vm = script_vm_get_data();
    return read_mem<u16>(vm, 2) != 0 && read_mem<u16>(vm, 4) != 0;
}

inline u32 count_slot_skills(const u8* obj, u32 slot) {
    const u8* base = obj + slot * 0x10 + 0x341Cu;
    u32 count = 1;
    for (u32 i = 0; i < 8; ++i) {
        if (read_mem<u16>(base, i * 2) != 0) {
            ++count;
        }
    }
    return count;
}

inline u32 count_slot0_skills(const u8* obj) {
    u32 count = has_vm_410_data() ? 2u : 1u;
    const u8* base = obj + 0x341Cu;
    for (u32 i = 0; i < 8; ++i) {
        if (read_mem<u16>(base, i * 2) != 0) {
            ++count;
        }
    }
    return count;
}

inline void clear_3460_half1(u8* obj) {
    write_mem<u32>(obj, 0x3460u, 0);
    write_mem<u32>(obj, 0x3464u, 0);
    write_mem<u32>(obj, 0x3468u, 0);
    write_mem<u32>(obj, 0x346Cu, 0);
}

inline void clear_3460_all(u8* obj) {
    clear_3460_half1(obj);
    write_mem<u32>(obj, 0x3470u, 0);
    write_mem<u32>(obj, 0x3474u, 0);
    write_mem<u32>(obj, 0x3478u, 0);
    write_mem<u32>(obj, 0x347Cu, 0);
}

__attribute__((always_inline)) inline void apply_skill_cost_and_flags(u8* obj, u8* skill_data, u32 skill_id, s32 party_idx, u32* out_cost, u32* out_alt, bool fetch_demon) {
    u8* demon = (fetch_demon && party_idx >= 0) ? camp_get_demon(party_idx) : nullptr;
    const u32 flags = read_mem<u32>(skill_data, 0x38);
    if ((flags & 0x200u) != 0) {
        s32 v = (party_idx < 0)
                    ? -camp_get_skill_cost_type()
                    : -static_cast<s32>(read_mem<s16>(demon, 0x2A));
        *out_cost = static_cast<u32>(v);
        if (out_alt != nullptr) {
            *out_alt = static_cast<u32>(v);
        }
    }
    if ((flags & 0x400u) != 0) {
        s32 v = (party_idx < 0)
                    ? -(camp_get_skill_cost_type() - 1)
                    : -(static_cast<s32>(read_mem<s16>(demon, 0x2A)) - 1);
        *out_cost = static_cast<u32>(v);
        if (out_alt != nullptr) {
            *out_alt = static_cast<u32>(v);
        }
    }
    (void)obj;
    (void)skill_id;
}

inline bool check_skill_0x28_bits(u8* skill_data, u8& flag_out) {
    if (skill_data == nullptr) {
        return false;
    }
    u32 bits = read_mem<u32>(skill_data, 0x28);
    bool match = false;
    if ((bits & 0x1E0u) == 0u) {
        match = true;
    } else {
        u32 nib = (bits << 23) >> 28;
        if (nib == 1u || nib == 6u) {
            match = true;
        }
    }
    if ((bits & 0x1E0u) == 0xA0u) {
        flag_out = 1u;
    }
    return match;
}

__attribute__((always_inline)) inline void handle_skill_confirm_or_branch(u8* obj, u8* skill_data, u32 usable, u8 flag_18, bool is_slot0_branch, u32 skill_id) {
    u32 bit_match = 0;
    if (check_skill_0x28_bits(skill_data, flag_18)) {
        bit_match = 1;
    }
    (void)is_slot0_branch;
    (void)skill_id;
    if (usable == 0) {
        camp_play_se(0x0100016Eu);
        return;
    }
    if (bit_match != 0) {
        camp_panel_set_state(obj + 0x11A0u, 0);
        camp_set_state(obj, 0x12, 1u);
        camp_play_se(0x0100016Du);
        return;
    }
    if (flag_18 != 0) {
        write_mem<u32>(obj, 0x345Cu, 0x01010101u);
        u8* pt = camp_get_party_table();
        for (s32 i = 0; i < 3; ++i) {
            if (read_mem<s8>(pt, 0x9108u + static_cast<u32>(i)) < 0) {
                write_mem<u8>(obj, 0x345Du + static_cast<u32>(i), 0);
            }
        }
        camp_set_state(obj, 0x16, 1u);
        reinterpret_cast<FnVoid_U32>(0x002B8B78u)(0x38u);
        camp_play_se(0x0100016Du);
        return;
    }
    camp_set_state(obj, 0x14, 1u);
    camp_play_se(0x0100016Du);
}

__attribute__((always_inline)) inline void handle_case_1_skill_select(u8* obj, u8* base_3000, u32 slot) {
    void* list = slot_list(obj, slot);
    s32 page = camp_list_get_page_start(list) + camp_list_get_page_offset(list);
    s32 sub_mode = camp_get_substate(obj, 1u);
    if (sub_mode == 1) {
        u32 skill_id = 0;
        u32 usable = 0;
        if (slot != 0) {
            if (page == 0) {
                write_mem<u32>(base_3000, 0x68, 0);
                camp_panel_set_state(obj + 0x11A0u, 0);
                camp_set_state(obj, 0x12, 1u);
                camp_play_se(0x0100016Du);
                return;
            }
            u8* ui = ui_get_context();
            if ((read_mem<u32>(ui, 0x44A8u) & 0x40u) != 0) {
                write_mem<u32>(base_3000, 0x68, static_cast<u32>(page));
                write_mem<s32>(reinterpret_cast<u8*>(0x00435DE0u), 8, page - 1);
                skill_id = static_cast<u32>(page);
            } else {
                skill_id = read_mem<u16>(obj, 0x341Au + slot * 0x10u + static_cast<u32>(page) * 2u);
                write_mem<u32>(base_3000, 0x68, skill_id);
            }
            u8* skill_data = battle_get_skill_data(skill_id);
            s8 pid = read_mem<s8>(camp_get_party_table(), 0x9107u + slot);
            if (pid >= 0) {
                s8 pid2 = read_mem<s8>(camp_get_party_table(), 0x9107u + slot);
                if (camp_check_skill_target(pid2, skill_id) != 0 && camp_is_skill_usable(skill_id) == 0) {
                    usable = 1;
                }
            }
            write_mem<u32>(obj, 0x3504u, 0);
            s32 cost = -battle_get_skill_cost_b(skill_id);
            write_mem<s32>(obj, 0x3470u + slot * 4u, cost);
            s8 pid3 = read_mem<s8>(camp_get_party_table(), 0x9107u + slot);
            u32* out_cost = reinterpret_cast<u32*>(obj + 0x3504u);
            apply_skill_cost_and_flags(obj, skill_data, skill_id, pid3, out_cost, nullptr, true);
            handle_skill_confirm_or_branch(obj, skill_data, usable, 0, false, skill_id);
            return;
        } else {
            if (page == 0) {
                write_mem<u32>(base_3000, 0x68, 1u);
                camp_panel_set_state(obj + 0x11A0u, 0);
                camp_set_state(obj, 0x12, 1u);
                camp_play_se(0x0100016Du);
                return;
            }
            if (page == 1 && has_vm_410_data()) {
                write_mem<u32>(base_3000, 0x68, 2u);
                camp_panel_set_state(obj + 0x11A0u, 0);
                camp_set_state(obj, 0x12, 1u);
                camp_play_se(0x0100016Du);
                return;
            }
            s32 sub = has_vm_410_data() ? 2 : 1;
            u8* ui = ui_get_context();
            if ((read_mem<u32>(ui, 0x44A8u) & 0x40u) != 0) {
                s32 val = (page - sub) + 1;
                write_mem<s32>(base_3000, 0x68, val);
                write_mem<s32>(reinterpret_cast<u8*>(0x00435DE0u), 8, page - sub);
                skill_id = static_cast<u32>(val);
            } else {
                skill_id = read_mem<u16>(obj, 0x341Cu + slot * 0x10u + static_cast<u32>(page - sub) * 2u);
                write_mem<u32>(base_3000, 0x68, skill_id);
            }
        }
        u8* skill_data = battle_get_skill_data(skill_id);
        if (camp_check_skill_target(-1, skill_id) != 0 && camp_is_skill_usable(skill_id) == 0) {
            usable = 1;
        }
        write_mem<u32>(obj, 0x3504u, 0);
        s32 cost = -battle_get_skill_cost_a(skill_id, 1u);
        write_mem<s32>(obj, 0x3470u + slot * 4u, cost);
        u32* out_cost = reinterpret_cast<u32*>(obj + 0x3504u);
        apply_skill_cost_and_flags(obj, skill_data, skill_id, -1, out_cost, nullptr, false);
        handle_skill_confirm_or_branch(obj, skill_data, usable, 0, true, skill_id);
        return;
    }

    if (sub_mode != 2) {
        camp_play_se(0x0100016Eu);
        return;
    }

    // sub_mode == 2
    u32 skill_id = 0;
    u8* ui = ui_get_context();
    u8* skill_data = nullptr;
    if ((read_mem<u32>(ui, 0x44A8u) & 0x40u) != 0) {
        skill_id = static_cast<u32>(reinterpret_cast<FnRetS32_Ptr_S32>(0x0028D58Cu)(ui, page));
        write_mem<u32>(base_3000, 0x68, skill_id);
        write_mem<s32>(obj, 0x3510u, page);
    } else {
        skill_id = static_cast<u32>(reinterpret_cast<FnRetS32_Ptr>(0x0028D4F0u)(ui));
        write_mem<u32>(base_3000, 0x68, skill_id);
    }
    skill_data = battle_get_skill_data(skill_id);
    u32 usable = 1;
    if ((read_mem<u32>(ui_get_context(), 0x44A8u) & 0x40u) == 0) {
        s32 mp_avail = read_mem<s32>(camp_get_party_table(), 0);
        s32 need = reinterpret_cast<FnRetS32_U32>(0x0028D498u)(read_mem<u16>(skill_data, 0x20));
        if (mp_avail >= need && camp_is_skill_usable(skill_id) != 0) {
            usable = 0;
        }
    } else {
        if (camp_is_skill_usable(skill_id) != 0) {
            usable = 0;
        }
    }
    handle_skill_confirm_or_branch(obj, skill_data, usable, 0, false, skill_id);
}

__attribute__((always_inline)) inline void handle_case_8_9_cursor(u8* obj, u8* base_3000, u32 flag_18, s32 check_09) {
    u32 btn_cancel = flag_18;
    if (camp_check_input(0u, 1u) != 0) {
        write_mem<u8>(base_3000, 0x60, 0);
        btn_cancel = 1;
    } else if (btn_cancel != 0) {
        write_mem<u8>(base_3000, 0x60, 0);
    }
    if (btn_cancel != 0) {
        if (reinterpret_cast<FnRetS32_Ptr>(0x001909B0u)(obj) != 0) {
            camp_play_se(0x0100016Du);
        } else {
            camp_play_se(0x0100016Eu);
        }
        return;
    }

    if (camp_check_input(1u, 1u) != 0) {
        write_mem<u8>(base_3000, 0x60, 1u);
        if (read_mem<u8>(base_3000, 0x82) != 0) {
            write_mem<u8>(base_3000, 0x83, 1u);
            camp_set_state(obj, 0x2D, 1u);
            camp_play_se(0x0100016Eu);
            return;
        }
        u32 slot = read_mem<u32>(base_3000, 0x5C);
        void* list = slot_list(obj, slot);
        if (engine_list_get_cursor(list) > 0) {
            camp_list_set_cursor(list, 0);
            s32 sub = camp_get_substate(obj, 1u);
            camp_update_substate(obj, sub, slot);
            reinterpret_cast<FnVoid_U32>(0x00293074u)(1u);
            camp_play_se(0x0100016Eu);
        }
        return;
    }

    if (camp_check_input(9u, 1u) != 0) {
        write_mem<u8>(base_3000, 0x60, 9u);
        camp_set_state(obj, 2, 1u);
        camp_play_se(0x0100016Du);
        return;
    }

    if (battle_is_flag_set(0x7Fu) != 0 && camp_check_input(0xAu, 1u) != 0) {
        write_mem<u8>(base_3000, 0x60, 0xAu);
        camp_set_state(obj, 3, 1u);
        camp_play_se(0x0100016Du);
        return;
    }

    (void)check_09;
    u32 slot = read_mem<u32>(base_3000, 0x5C);
    void* list = slot_list(obj, slot);
    s32 old_cur = engine_list_get_cursor(list);
    u8 tmp_flag = 0;
    s32 moved = camp_list_update(list, 0u, &tmp_flag, -1, -1, 1, 1u, obj + 0x5716u, slot);
    bool changed = (moved != 0) ? (engine_list_get_cursor(list) != old_cur) : (camp_list_check_input(list, 1u) != 0);
    if (changed) {
        write_mem<u32>(obj, 0x3470u + slot * 4u, 0);
        write_mem<u32>(obj, 0x3460u + slot * 4u, 0);
        write_mem<u32>(obj, 0x3504u, 0);
        camp_set_state(obj, 2, 1u);
        s32 sub = camp_get_substate(obj, 1u);
        camp_update_substate(obj, sub, slot);
        s32 s2 = camp_get_substate(obj, 1u);
        if (s2 == 1 || s2 == 2 || s2 == 3 || s2 == 7) {
            reinterpret_cast<FnRetS32_Ptr>(0x001909B0u)(obj);
        }
    }
}

} // namespace

extern "C" void h18_0019a3ec_candidate(void* obj_ptr) {
    u8* obj = static_cast<u8*>(obj_ptr);
    u8* base_3000 = obj + 0x3000u;
    u8* global_435de0 = reinterpret_cast<u8*>(0x00435DE0u);
    u8 flag_18 = 0;
    u8 flag_1c = 0;

    // Preamble 1: panel 0x3218
    {
        u32 ui_flags = read_mem<u32>(ui_get_context(), 0x44A8u);
        void* panel_3218 = obj + 0x3218u;
        if ((ui_flags & 0x40u) != 0) {
            if (global_435de0[0] == 0) {
                if (read_mem<u32>(base_3000, 0x5C) == 0 && has_vm_410_data()) {
                    camp_panel_update(panel_3218, 0x191u, 6u, 1u, 1u, 1u);
                    camp_panel_set_index(panel_3218, read_mem<s32>(global_435de0, 8) + 2);
                } else {
                    camp_panel_update(panel_3218, 0x190u, 6u, 1u, 1u, 1u);
                    camp_panel_set_index(panel_3218, read_mem<s32>(global_435de0, 8) + 1);
                }
                global_435de0[0] = 1;
            }
        } else if (global_435de0[0] != 0) {
            u32 slot = read_mem<u32>(base_3000, 0x5C);
            u32 count = (slot != 0) ? count_slot_skills(obj, slot) : count_slot0_skills(obj);
            camp_panel_update(panel_3218, count, 6u, 1u, 0u, 1u);
            global_435de0[0] = 0;
        }
    }

    // Preamble 2: panel 0x3344
    {
        u32 ui_flags = read_mem<u32>(ui_get_context(), 0x44A8u);
        void* panel_3344 = obj + 0x3344u;
        if ((ui_flags & 0x1000u) != 0) {
            if (global_435de0[1] == 0) {
                camp_panel_update(panel_3344, 6u, 6u, 1u, 0u, 1u);
                global_435de0[1] = 1;
            }
        } else if (global_435de0[1] != 0) {
            u32 cnt = 0;
            for (u32 i = 0; i < 6; ++i) {
                if (battle_is_flag_set(0x2Eu + i) != 0) {
                    ++cnt;
                }
            }
            camp_panel_update(panel_3344, cnt, 6u, 1u, 0u, 1u);
            global_435de0[1] = 0;
        }
    }

    // Preamble 3: update fixed panels, find slot index, update 6 slot panels
    ui_panel_active(obj + 0xACu);
    ui_panel_active(obj + 0x598u);
    ui_panel_active(obj + 0x624u);
    ui_panel_active(obj + 0x6B0u);
    ui_panel_active(obj + 0x122Cu);

    u8* party_table = camp_get_party_table();
    s32 found_idx = -1;
    for (s32 i = 0; i < 0x20; ++i) {
        s32 v = reinterpret_cast<FnRetS32_0>(0x002B90A8u)();
        if (v == read_mem<s16>(obj, 0x5716u + static_cast<u32>(i) * 2u)) {
            found_idx = i;
            break;
        }
    }

    write_mem<u8>(base_3000, 0x60, 0x20u);
    for (s32 i = 0; i < 6; ++i) {
        if (read_mem<s32>(base_3000, 0x44) >= i) {
            ui_panel_active(panel_8c(obj, 0xE58u, i));
        }
    }

    // 46-state machine
    const u32 state = read_mem<u32>(base_3000, 0x48);
    switch (state) {
    case 0x01: {
        if (read_mem<u32>(obj, 0x59BCu) == 0 || read_mem<u8>(base_3000, 0x7C) != 0) {
            break;
        }
        u32 slot = read_mem<u32>(base_3000, 0x5C);
        void* list = slot_list(obj, slot);
        s32 old_cur = engine_list_get_cursor(list);
        s32 moved = camp_list_update(list, 0u, &flag_1c, -1, -1, 1, 1u, obj + 0x5716u, slot);
        if (moved != 0) {
            s32 sub = camp_get_substate(obj, 1u);
            camp_update_substate(obj, sub, read_mem<u32>(base_3000, 0x5C));
            s32 new_cur = engine_list_get_cursor(slot_list(obj, read_mem<u32>(base_3000, 0x5C)));
            if (old_cur != 0) {
                if (new_cur == 0) {
                    reinterpret_cast<FnVoid_U32>(0x00293074u)(1u);
                }
            } else if (new_cur != 0) {
                reinterpret_cast<FnVoid_U32>(0x00293074u)(0u);
            }
            break;
        }
        if (camp_list_check_input(list, 1u) != 0) {
            s32 sub = camp_get_substate(obj, 1u);
            camp_update_substate(obj, sub, read_mem<u32>(base_3000, 0x5C));
            s32 new_cur = engine_list_get_cursor(slot_list(obj, read_mem<u32>(base_3000, 0x5C)));
            if (old_cur != 0) {
                if (new_cur == 0) {
                    reinterpret_cast<FnVoid_U32>(0x00293074u)(1u);
                }
            } else if (new_cur != 0) {
                reinterpret_cast<FnVoid_U32>(0x00293074u)(0u);
            }
            break;
        }
        s32 btn0 = camp_check_input(0u, 1u);
        if (btn0 != 0) {
            write_mem<u8>(base_3000, 0x60, 0);
        }
        if (btn0 != 0 || flag_1c != 0) {
            if (reinterpret_cast<FnRetS32_Ptr>(0x001909B0u)(obj) != 0) {
                camp_play_se(0x0100016Du);
            } else {
                camp_play_se(0x0100016Eu);
            }
            break;
        }
        if (camp_check_input(1u, 1u) != 0) {
            write_mem<u8>(base_3000, 0x60, 1u);
            if (read_mem<u8>(base_3000, 0x82) != 0) {
                write_mem<u8>(base_3000, 0x83, 1u);
                camp_set_state(obj, 0x2D, 1u);
                camp_play_se(0x0100016Eu);
                break;
            }
            if (engine_list_get_cursor(list) > 0) {
                camp_list_set_cursor(list, 0);
                s32 sub = camp_get_substate(obj, 1u);
                camp_update_substate(obj, sub, read_mem<u32>(base_3000, 0x5C));
                reinterpret_cast<FnVoid_U32>(0x00293074u)(1u);
                camp_play_se(0x0100016Eu);
            }
            break;
        }
        if (camp_check_input(9u, 1u) != 0) {
            write_mem<u8>(base_3000, 0x60, 9u);
            camp_set_state(obj, 2, 1u);
            camp_play_se(0x0100016Du);
            break;
        }
        if (battle_is_flag_set(0x7Fu) != 0 && camp_check_input(0xAu, 1u) != 0) {
            write_mem<u8>(base_3000, 0x60, 0xAu);
            camp_set_state(obj, 3, 1u);
            camp_play_se(0x0100016Du);
        }
        break;
    }
    case 0x03: {
        camp_set_state(obj, 4, 0u);
        reinterpret_cast<FnVoid_S32_U32>(0x0029E63Cu)(-1, 1u); // SortMenu_Init
        reinterpret_cast<FnVoid_U32>(0x0029E5C8u)(0xAu);
        reinterpret_cast<FnVoid_U32>(0x0029E5C8u)(9u);
        reinterpret_cast<FnVoid_0>(0x0029E48Cu)();
        break;
    }
    case 0x04: {
        if (reinterpret_cast<FnRetS32_0>(0x0029E468u)() != 0) {
            reinterpret_cast<FnVoid_0>(0x0029E41Cu)();
            u32 v = read_mem<u32>(base_3000, 0x4C) - 8u;
            if (v <= 5u) {
                camp_refresh_views(obj);
            } else {
                s32 sub = camp_get_substate(obj, 0u);
                camp_update_substate(obj, sub, read_mem<u32>(base_3000, 0x5C));
            }
            camp_set_state(obj, read_mem<s32>(base_3000, 0x4C), 0u);
        } else {
            s32 r = reinterpret_cast<FnRetS32_0>(0x0029E3D0u)();
            if (r == 9) {
                write_mem<u32>(base_3000, 0x50, read_mem<u32>(base_3000, 0x4C));
                camp_set_state(obj, 7, 0u);
                reinterpret_cast<FnVoid_0>(0x0028D850u)();
                reinterpret_cast<FnVoid_0>(0x0029E41Cu)();
            } else if (r == 0xA) {
                reinterpret_cast<FnVoid_0>(0x0028D850u)();
                reinterpret_cast<FnVoid_0>(0x0029E41Cu)();
                camp_set_state(obj, 5, 0u);
            }
        }
        break;
    }
    case 0x05: {
        camp_panel_set_state(obj + 0x11A0u, 0);
        write_mem<u32>(obj, 0x5918u, 1u);
        camp_set_state(obj, 6, 0u);
        reinterpret_cast<FnVoid_U32>(0x002B8B78u)(0x33u);
        break;
    }
    case 0x09: {
        camp_set_state(obj, 8, 1u);
        camp_refresh_views(obj);
        // fallthrough to 0x08
    }
    case 0x08: {
        if (camp_is_ready() == 0) {
            camp_refresh_views(obj);
        }
        if (read_mem<u8>(base_3000, 0x7C) != 0) {
            break;
        }
        s32 vm_res = script_vm_check_flag(0x525u);
        camp_get_substate(obj, 1u);
        if (vm_res != 0) {
            if (ui_get_button_action(read_mem<s16>(obj, 0x572Cu)) == 6) {
                flag_18 = 1;
            }
        } else {
            u8* tbb = camp_get_tbb_entry(0x15u, 0xC8u);
            void* list = reinterpret_cast<void*>(read_mem<u32>(obj, 0x340Cu));
            if (camp_list_update(list, reinterpret_cast<u32>(tbb), obj + 0x572Cu,
                                 read_mem<s16>(obj, 0x5726u), read_mem<s16>(obj, 0x5728u),
                                 read_mem<s16>(obj, 0x572Au), 1u, &flag_18, 1u) != 0 ||
                camp_list_check_input(list, 1u) != 0) {
                camp_refresh_views(obj);
                break;
            }
        }
        s32 btn0 = camp_check_input(0u, 1u);
        if (btn0 != 0) {
            write_mem<u8>(base_3000, 0x60, 0);
        }
        if (btn0 != 0 || flag_18 != 0) {
            handle_case_1_skill_select(obj, base_3000, read_mem<u32>(base_3000, 0x5C));
        } else {
            handle_case_8_9_cursor(obj, base_3000, 0u, 1);
        }
        break;
    }
    case 0x0B: {
        camp_set_state(obj, 0xA, 1u);
        camp_refresh_views(obj);
        // fallthrough to 0x0A
    }
    case 0x0A: {
        if (camp_is_ready() == 0) {
            camp_refresh_views(obj);
        }
        if (read_mem<u8>(base_3000, 0x7C) != 0) {
            break;
        }
        u8* tbb = camp_get_tbb_entry(0x15u, 0xC8u);
        void* list = reinterpret_cast<void*>(read_mem<u32>(obj, 0x340Cu));
        if (camp_list_update(list, reinterpret_cast<u32>(tbb), obj + 0x572Cu,
                             read_mem<s16>(obj, 0x5726u), read_mem<s16>(obj, 0x5728u),
                             read_mem<s16>(obj, 0x572Au), 1u, &flag_18, 1u) != 0 ||
            camp_list_check_input(list, 1u) != 0) {
            camp_refresh_views(obj);
            break;
        }
        if (camp_check_input(0u, 1u) != 0 || flag_18 != 0) {
            if (camp_check_input(0u, 1u) != 0) {
                write_mem<u8>(base_3000, 0x60, 0);
            }
            s32 valid_cnt = 0;
            for (u32 i = 1; i <= 0x3Cu; ++i) {
                if (reinterpret_cast<FnRetS32_U32>(0x0028EC78u)(i) != 0 &&
                    reinterpret_cast<FnRetS32_U32>(0x0028EC44u)(i) != 0) {
                    ++valid_cnt;
                }
            }
            if (valid_cnt > 0) {
                s32 idx = camp_list_get_page_start(list) + camp_list_get_page_offset(list);
                u16 item_id = read_mem<u16>(obj, 0x3480u + static_cast<u32>(idx) * 2u);
                if (reinterpret_cast<FnRetS32_U32>(0x0028D27Cu)(item_id) != 0) {
                    camp_play_se(0x0100016Eu);
                } else {
                    u8* item_data = reinterpret_cast<FnRetU8Ptr_U32>(0x002B4854u)(item_id);
                    if (read_mem<u16>(item_data, 0x62) != 0 &&
                        !check_skill_0x28_bits(battle_get_skill_data(0u), flag_18)) {
                        camp_panel_set_state(obj + 0x11A0u, 0);
                        camp_set_state(obj, 0x12, 1u);
                        camp_play_se(0x0100016Du);
                    } else {
                        camp_set_state(obj, 0x15, 1u);
                        camp_play_se(0x0100016Du);
                    }
                }
            } else {
                camp_set_state(obj, 2, 1u);
                camp_play_se(0x0100016Du);
            }
        } else {
            handle_case_8_9_cursor(obj, base_3000, 0u, 0);
        }
        break;
    }
    case 0x0D: {
        camp_set_state(obj, 0xC, 1u);
        camp_refresh_views(obj);
        // fallthrough to 0x0C
    }
    case 0x0C: {
        if (read_mem<u8>(base_3000, 0x7C) != 0) {
            break;
        }
        u8* tbb = camp_get_tbb_entry(0x15u, 0xC8u);
        void* list = reinterpret_cast<void*>(read_mem<u32>(obj, 0x340Cu));
        if (camp_list_update(list, reinterpret_cast<u32>(tbb), obj + 0x572Cu,
                             read_mem<s16>(obj, 0x5726u), read_mem<s16>(obj, 0x5728u),
                             read_mem<s16>(obj, 0x572Au), 1u, &flag_18, 1u) != 0 ||
            camp_list_check_input(list, 1u) != 0) {
            camp_refresh_views(obj);
            break;
        }
        if (camp_check_input(0u, 1u) != 0 || flag_18 != 0) {
            if (camp_check_input(0u, 1u) != 0) {
                write_mem<u8>(base_3000, 0x60, 0);
            }
            camp_panel_set_state(obj + 0x11A0u, 0);
            camp_set_state(obj, 0x12, 1u);
            camp_play_se(0x0100016Du);
        } else if (camp_check_input(1u, 1u) != 0) {
            write_mem<u8>(base_3000, 0x60, 1u);
            s32 sub = camp_get_substate(obj, 1u);
            camp_update_substate(obj, sub, read_mem<u32>(base_3000, 0x5C));
            camp_set_state(obj, 2, 1u);
            camp_play_se(0x0100016Eu);
        } else {
            handle_case_8_9_cursor(obj, base_3000, 0u, 0);
        }
        break;
    }
    case 0x0E: {
        u32 idx_40 = read_mem<u32>(base_3000, 0x40);
        s32 res = reinterpret_cast<FnRetS32_U32>(0x0028DE4Cu)(idx_40);
        u8 flag_e = 0;
        if (res != 0 && reinterpret_cast<FnRetS32_0>(0x002B6E10u)() != 0) {
            if (read_mem<s32>(base_3000, 0x44) >= 0x18) {
                flag_e = static_cast<u8>(ui_panel_active(obj + 0x96Cu));
                if (read_mem<s32>(base_3000, 0x44) == 0x18) {
                    if ((read_mem<u32>(obj, 0x44A0u + idx_40) & 0x02000000u) == 0) {
                        reinterpret_cast<FnVoid_0>(0x00338E6Cu)();
                    }
                }
            }
        } else {
            flag_e = 1;
        }
        for (s32 i = 0; i < 4; ++i) {
            if (i * 3 <= read_mem<s32>(base_3000, 0x44)) {
                camp_subpanel_set_state(panel_8c(obj, 0x73Cu, i), 0);
            }
            if (i == 3) {
                if (read_mem<s8>(obj, 0x96Au) != 0 && flag_e != 0) {
                    camp_set_state(obj, 0xF, 1u);
                    u32* p = reinterpret_cast<u32*>(obj + idx_40 + 0x44A0u);
                    *p &= ~0x02000000u;
                }
                break;
            }
        }
        break;
    }
    case 0x0F: {
        if (read_mem<u8>(base_3000, 0x7F) == 0) {
            camp_set_state(obj, 0x1E, 1u);
        }
        break;
    }
    case 0x10: {
        camp_subpanel_set_state(obj + 0x20u, 0);
        u32 slot = read_mem<u32>(base_3000, 0x5C);
        s32 a = reinterpret_cast<FnRetS32_Ptr>(0x0028D260u)(slot_list(obj, slot));
        s32 b = reinterpret_cast<FnRetS32_Ptr>(0x0029D8E4u)(obj + 0x3218u);
        for (s32 i = 0; i < 8; ++i) {
            if (i >= a || i <= read_mem<s32>(base_3000, 0x44) - 1) {
                camp_subpanel_set_state(panel_8c(obj, 0x138u, i), 0);
            }
        }
        s32 n44 = read_mem<s32>(base_3000, 0x44);
        if (n44 > 5 && a <= n44 - 1 && read_mem<s8>(panel_8c(obj, 0xACu, a), 0x8Au) != 0 &&
            b <= n44 - 1 && read_mem<s8>(panel_8c(obj, 0xDC8u, b), 0x8Au) != 0) {
            camp_set_state(obj, read_mem<s32>(base_3000, 0x54), 0);
        }
        break;
    }
    case 0x11: {
        if (read_mem<u8>(base_3000, 0x7D) != 0) {
            reinterpret_cast<FnVoid_Ptr_U32_S32>(0x0028D1D4u)(
                obj, read_mem<u32>(base_3000, 0x5C), read_mem<s8>(base_3000, 0x7E));
        }
        break;
    }
    case 0x12: {
        reinterpret_cast<FnVoid_Ptr>(0x00198FCCu)(obj);
        if (camp_subpanel_set_state(obj + 0x11A0u, 0) != 0) {
            camp_set_state(obj, 0x13, 0);
            reinterpret_cast<FnVoid_U32>(0x002B8B78u)(0x38u);
        }
        break;
    }
    case 0x13: {
        write_mem<u8>(obj, 0x575Du, 0);
        if (read_mem<u8>(base_3000, 0x7C) != 0) {
            break;
        }
        if (found_idx >= 0) {
            s32 s = reinterpret_cast<FnRetS32_0>(0x002B9094u)();
            if (s == 1 || s == 2) {
                if (found_idx == 0x11) {
                    write_mem<u8>(base_3000, 0x60, 1u);
                } else if (read_mem<u8>(obj, 0x575Cu) == 0) {
                    s32 cnt = read_mem<s32>(obj, 0x5758u);
                    for (s32 i = 0; i < cnt; ++i) {
                        write_mem<u8>(obj, 0x5788u + static_cast<u32>(i) * 0x2Cu, 0);
                    }
                    u32 off = static_cast<u32>(found_idx) * 0x2Cu;
                    if (read_mem<u8>(obj, 0x5460u + off) != 0) {
                        write_mem<u8>(obj, 0x5470u + off, 1u);
                        write_mem<u8>(obj, 0x575Du, 1u);
                    }
                }
                break;
            }
            if (s == 6) {
                if (found_idx != 0x11) {
                    write_mem<u8>(base_3000, 0x60, 0);
                }
                break;
            }
        }
        if (camp_check_input(0u, 1u) != 0 || camp_check_input(1u, 1u) != 0) {
            write_mem<u8>(base_3000, 0x60, 1u);
        }
        break;
    }
    case 0x16: {
        if (camp_check_input(0u, 1u) != 0) {
            write_mem<u8>(base_3000, 0x60, 0);
        } else if (camp_check_input(1u, 1u) != 0) {
            write_mem<u8>(base_3000, 0x60, 1u);
        }
        break;
    }
    case 0x18: {
        if (read_mem<s32>(base_3000, 0x44) > 8) {
            camp_set_state(obj, read_mem<s32>(base_3000, 0x54), 1u);
        }
        break;
    }
    case 0x1C: {
        if (read_mem<s32>(base_3000, 0x44) > 8) {
            reinterpret_cast<FnVoid_U32_U32>(0x0029F10Cu)(0u, 0x323232FFu);
            camp_set_state(obj, 0x1D, 0u);
        }
        break;
    }
    case 0x1F: {
        if (read_mem<u8>(base_3000, 0x81) != 0) {
            camp_set_state(obj, 0x20, 1u);
            break;
        }
        s32 n44 = read_mem<s32>(base_3000, 0x44);
        if (n44 < 0x26) {
            camp_subpanel_set_state(obj + 0x1344u, 0);
        } else if (n44 == 0x26) {
            camp_panel_set_state(obj + 0x1344u, 0xAu);
        } else if (ui_panel_active(obj + 0x1344u) != 0) {
            camp_set_state(obj, 0x20, 1u);
        }
        break;
    }
    case 0x22: {
        u8* ui = ui_get_context();
        if (ui != nullptr && read_mem<s16>(ui, 0x1FC4u) < 4) {
            u8* arr = reinterpret_cast<u8*>(read_mem<u32>(ui, 0x1FC0u));
            u32 best = 0xFFFFFFFFu;
            for (u32 i = 0; i < 4; ++i) {
                u32 v = read_mem<u32>(arr, i * 0x288u);
                if ((v & 1u) != 0 && (v & 0x40u) == 0) {
                    best = i;
                }
            }
            if (best < 3u) {
                write_mem<u32>(base_3000, 0x3F8u, best + 1u);
                write_mem<u32>(base_3000, 0x3ECu, best + 1u);
            }
        }
        void* list = obj + 0x33A8u;
        s32 old_cur = engine_list_get_cursor(list);
        s32 moved = camp_list_update(list, 0u, &flag_18, -1, -1, 1, 1u, obj + 0x574Eu, 0u);
        if (moved != 0) {
            if (engine_list_get_cursor(list) == old_cur) {
                break;
            }
            camp_panel_set_state(obj + 0xACu, 1u);
            s32 sub = camp_get_substate(obj, 1u);
            clear_3460_half1(obj);
            if (sub != 7) {
                reinterpret_cast<FnVoid_Ptr>(0x0028D090u)(obj);
            } else {
                clear_3460_all(obj);
                s16 d_a = 0;
                s16 d_b = 0;
                reinterpret_cast<FnVoid_Ptr_Ptr_Ptr>(0x0028CDE4u)(obj, &d_a, &d_b);
                s32 cur = engine_list_get_cursor(list);
                s8 pid = (cur != 0) ? read_mem<s8>(camp_get_party_table(), 0x9107u + static_cast<u32>(cur)) : -1;
                reinterpret_cast<FnVoid_S32_S32_Ptr_Ptr>(0x0028CD9Cu)(
                    pid, d_b, obj + 0x3460u + static_cast<u32>(cur) * 4u,
                    obj + 0x3470u + static_cast<u32>(cur) * 4u);
                if (cur != 0 && pid < 0) {
                    reinterpret_cast<FnVoid_S32>(0x002B4854u)(d_b);
                }
            }
            break;
        }
        s32 btn0 = camp_check_input(0u, 1u);
        if (btn0 != 0) {
            write_mem<u8>(base_3000, 0x60, 0);
        }
        if (btn0 != 0 || flag_18 != 0) {
            if (read_mem<u8>(obj, 0x345Cu + static_cast<u32>(engine_list_get_cursor(list))) != 0) {
                write_mem<s32>(base_3000, 0x64, engine_list_get_cursor(list));
                s32 next_s = (camp_get_substate(obj, 1u) == 2) ? 0x25 : 0x26;
                camp_set_state(obj, next_s, 1u);
                clear_3460_all(obj);
                camp_play_se(0x0100016Du);
            }
            break;
        }
        if (camp_check_input(1u, 1u) != 0) {
            write_mem<u8>(base_3000, 0x60, 1u);
            clear_3460_all(obj);
            camp_set_state(obj, read_mem<s32>(base_3000, 0x4C), 1u);
            camp_play_se(0x0100016Eu);
            break;
        }
        if (camp_list_check_input(list, 1u) != 0) {
            camp_panel_set_state(obj + 0xACu, 1u);
            s32 sub = camp_get_substate(obj, 1u);
            clear_3460_half1(obj);
            if (sub != 7) {
                if (reinterpret_cast<FnRetS32_Ptr>(0x0028D090u)(obj) == 0) {
                    camp_list_check_input(list, 0u);
                }
            } else {
                clear_3460_all(obj);
                s16 d_a = 0;
                s16 d_b = 0;
                reinterpret_cast<FnVoid_Ptr_Ptr_Ptr>(0x0028CDE4u)(obj, &d_a, &d_b);
                s32 cur = engine_list_get_cursor(list);
                s8 pid = (cur != 0) ? read_mem<s8>(camp_get_party_table(), 0x9107u + static_cast<u32>(cur)) : -1;
                reinterpret_cast<FnVoid_S32_S32_Ptr_Ptr>(0x0028CD9Cu)(
                    pid, d_b, obj + 0x3460u + static_cast<u32>(cur) * 4u,
                    obj + 0x3470u + static_cast<u32>(cur) * 4u);
                if (cur != 0 && pid < 0) {
                    u8* item_d = reinterpret_cast<FnRetU8Ptr_S32>(0x002B4854u)(d_b);
                    if (item_d != nullptr && (read_mem<u8>(item_d, 0x6A) & 0x80u) == 0 &&
                        read_mem<u16>(item_d, 0x62) == 0 && (read_mem<u8>(item_d, 0x6A) & 0x7Fu) != 1u) {
                        camp_list_check_input(list, 0u);
                    }
                }
            }
        }
        break;
    }
    case 0x23: {
        void* list = obj + 0x33A8u;
        s32 cnt = engine_list_get_count(list);
        for (s32 i = 0; i < cnt; ++i) {
            if (ui_get_button_action(read_mem<s16>(obj, 0x574Eu + static_cast<u32>(i) * 2u)) == 6) {
                flag_18 = 1;
                break;
            }
        }
        if (camp_check_input(0u, 1u) != 0 || flag_18 != 0) {
            if (camp_check_input(0u, 1u) != 0) {
                write_mem<u8>(base_3000, 0x60, 0);
            }
            write_mem<u32>(base_3000, 0x64, 0x270Fu);
            s32 next_s = (camp_get_substate(obj, 1u) == 2) ? 0x25 : 0x26;
            camp_set_state(obj, next_s, 1u);
            clear_3460_all(obj);
            camp_play_se(0x0100016Du);
        } else if (camp_check_input(1u, 1u) != 0) {
            write_mem<u8>(base_3000, 0x60, 1u);
            clear_3460_all(obj);
            camp_set_state(obj, read_mem<s32>(base_3000, 0x4C), 1u);
            camp_play_se(0x0100016Eu);
        }
        break;
    }
    case 0x24: {
        u32 slot = read_mem<u32>(base_3000, 0x5C);
        if (ui_get_button_action(read_mem<s16>(obj, 0x574Eu + slot * 2u)) == 6) {
            flag_18 = 1;
        }
        if (camp_check_input(0u, 1u) != 0 || flag_18 != 0) {
            if (camp_check_input(0u, 1u) != 0) {
                write_mem<u8>(base_3000, 0x60, 0);
            }
            write_mem<s32>(base_3000, 0x64, engine_list_get_cursor(obj + 0x33A8u));
            s32 next_s = (camp_get_substate(obj, 1u) == 2) ? 0x25 : 0x26;
            camp_set_state(obj, next_s, 1u);
            camp_play_se(0x0100016Du);
        } else if (camp_check_input(1u, 1u) != 0) {
            write_mem<u8>(base_3000, 0x60, 1u);
            clear_3460_all(obj);
            camp_set_state(obj, read_mem<s32>(base_3000, 0x4C), 1u);
            camp_play_se(0x0100016Eu);
        }
        break;
    }
    case 0x25: {
        if (reinterpret_cast<FnRetS32_0>(0x0029C68Cu)() == 1) {
            reinterpret_cast<FnVoid_U32>(0x0029CEE4u)(1u);
            camp_set_state(obj, 0x26, 0);
        }
        break;
    }
    case 0x27: {
        if (ui_panel_active(obj + 0x12B8u) != 0) {
            camp_set_state(obj, read_mem<s32>(base_3000, 0x4C), 0);
        }
        break;
    }
    case 0x2A: {
        if (read_mem<u8>(base_3000, 0x80) != 0) {
            break;
        }
        camp_panel_set_state(obj + 0x20u, 0);
        for (s32 i = 0; i < 8; ++i) {
            camp_panel_set_state(panel_8c(obj, 0x138u, i), 0);
        }
        for (s32 i = 0; i < 6; ++i) {
            battle_subpanel_set(panel_8c(obj, 0xE58u, i), 0, 0);
        }
        write_mem<u32>(base_3000, 0x54, 0x11u);
        camp_set_state(obj, 0x10, 1u);
        break;
    }
    case 0x2B: {
        ui_panel_active(obj + 0x12B8u);
        if (reinterpret_cast<FnRetS32_0>(0x0028CD78u)() != 0) {
            s32 f = reinterpret_cast<FnRetS32_0>(0x0028CD5Cu)();
            if (f != 0) {
                reinterpret_cast<FnVoid_U32>(0x0028CD04u)(static_cast<u16>(f));
            }
            u32 cnt = read_mem<u32>(obj, 0x340Cu + 4u); // wait: r8 in 0x2B is from...
            // Check 0x2B: r8 is NOT initialized in 0x2B! It relies on 0x0019AF90 or 0x0019BE68? No, r8 = obj + 0x3504?
            // Let's check: 0x0019CB10..0x0019CB34 uses [r8, #4], which in 0x2B is only reached if r8 was set? No, r8 was set in preamble to 0x00435DE0!
            u32 g4 = read_mem<u32>(global_435de0, 4);
            reinterpret_cast<FnVoid_U32>(0x0028CCB0u)(static_cast<u16>(g4));
            write_mem<u32>(global_435de0, 4, g4 + 1u);
            reinterpret_cast<FnVoid_0>(0x0029CCF8u)();
            camp_set_state(obj, 0x2C, 1u);
        }
        break;
    }
    case 0x2C: {
        if (reinterpret_cast<FnRetS32_0>(0x002958BCu)() != 0) {
            reinterpret_cast<FnVoid_0>(0x00292EB0u)();
            reinterpret_cast<FnVoid_Ptr_U32_U32>(0x002BDAC0u)(obj + 0x12B8u, 0, 0);
            camp_set_state(obj, 1, 1u);
        }
        break;
    }
    case 0x2D: {
        void* list = obj + 0x33A8u;
        s32 old_cur = engine_list_get_cursor(list);
        s32 moved = camp_list_update(list, 0u, &flag_18, -1, -1, 1, 1u, obj + 0x574Eu, 0u);
        bool enter_slot = false;
        s32 chosen = 0;
        if (moved != 0) {
            if (engine_list_get_cursor(list) != old_cur) {
                camp_panel_set_state(obj + 0xACu, 1u);
                write_mem<u32>(base_3000, 0x5C, static_cast<u32>(engine_list_get_cursor(list)));
                reinterpret_cast<FnVoid_Ptr>(0x0028EC90u)(obj);
            }
        } else if (camp_list_check_input(list, 1u) != 0) {
            camp_panel_set_state(obj + 0xACu, 1u);
            write_mem<u32>(base_3000, 0x5C, static_cast<u32>(engine_list_get_cursor(list)));
            reinterpret_cast<FnVoid_Ptr>(0x0028EC90u)(obj);
        } else {
            s32 btn0 = camp_check_input(0u, 1u);
            if (btn0 != 0) {
                write_mem<u8>(base_3000, 0x60, 0);
            }
            if (btn0 != 0 || flag_18 != 0) {
                chosen = engine_list_get_cursor(list);
                if (chosen != 0) {
                    if (read_mem<s8>(camp_get_party_table(), 0x9108u + static_cast<u32>(chosen)) >= 0 &&
                        read_mem<u8>(obj, 0x38CCu + static_cast<u32>(chosen)) == 0) {
                        enter_slot = true;
                    }
                } else if (read_mem<u8>(obj, 0x38CCu) == 0) {
                    enter_slot = true;
                }
            }
        }
        if (enter_slot) {
            write_mem<s32>(base_3000, 0x5C, chosen);
            write_mem<u8>(base_3000, 0x83, 0);
            reinterpret_cast<FnVoid_Ptr>(0x0019931Cu)(obj);
            for (s32 i = 0; i < 6; ++i) {
                battle_subpanel_set(panel_8c(obj, 0xE58u, i), 0, 0);
            }
            reinterpret_cast<FnVoid_Ptr_U32_S32>(0x0028D1D4u)(obj, read_mem<u32>(base_3000, 0x5C), 1);
            camp_play_se(0x0100016Du);
        }
        break;
    }
    default:
        break;
    }

    // Common post-switch loop over slots 0..4
    const float pi_div_20 = 0.15707963705062866f;
    const float one_f = 1.0f;
    const float tenth_f = 0.10000000149011612f;

    for (s32 i = 0; i < 5; ++i) {
        const u32 ui_off = static_cast<u32>(i);
        const u32 u4_off = static_cast<u32>(i) * 4u;
        const u32 u2_off = static_cast<u32>(i) * 2u;

        if (read_mem<u8>(obj, 0x37BCu + ui_off) != 0) {
            s32 t = read_mem<s32>(obj, 0x37F0u + u4_off);
            if (t < 0x14) {
                write_mem<s32>(obj, 0x37F0u + u4_off, t + 1);
            } else {
                write_mem<u8>(obj, 0x37BCu + ui_off, 0);
                write_mem<u32>(obj, 0x37C8u + u4_off, 0);
                write_mem<u32>(obj, 0x37DCu + u4_off, 0);
                write_mem<u32>(obj, 0x37F0u + u4_off, 0);
            }
        }

        if (read_mem<u8>(obj, 0x37BCu + ui_off) == 0 &&
            read_mem<u8>(obj, 0x38CCu + ui_off) == 0 &&
            read_mem<u8>(obj, 0x38D1u + ui_off) == 0) {
            if (i == 0) {
                u16 f72 = read_mem<u16>(script_vm_get_data(), 0x72u);
                if ((f72 & 2u) != 0) {
                    write_mem<u8>(obj, 0x38CCu + ui_off, 1u);
                }
            } else if (i != 4) {
                s8 pid = read_mem<s8>(party_table, 0x9107u + ui_off);
                u8* demon = (pid >= 0) ? camp_get_demon(pid) : nullptr;
                if (pid < 0 || demon == nullptr || (read_mem<u16>(demon, 0x44u) & 2u) != 0) {
                    write_mem<u8>(obj, 0x38CCu + ui_off, 1u);
                    reinterpret_cast<FnVoid_U32>(0x002BF9E8u)(0x01000188u);
                }
            }
            if (read_mem<u8>(obj, 0x38CCu + ui_off) != 0) {
                if (i == 0) {
                    battle_subpanel_set(obj + 0x9F8u, 9u, 0);
                } else {
                    battle_subpanel_set(panel_8c(obj, 0x9F8u, i), 8u, 0);
                    camp_panel_set_state(panel_8c(obj, 0xC28u, i), 6u);
                }
                reinterpret_cast<FnVoid_Ptr_S32_U32>(0x0028DCE4u)(obj, i, 0);
            }
        }

        s32 timer_5c = read_mem<s32>(obj, 0x385Cu + u4_off);
        if (timer_5c > 0) {
            write_mem<s32>(obj, 0x385Cu + u4_off, timer_5c - 1);
        }
        if (read_mem<u8>(obj, 0x389Cu + ui_off) != 0) {
            s32 t = read_mem<s32>(obj, 0x38A4u + u4_off) + 1;
            write_mem<s32>(obj, 0x38A4u + u4_off, t);
            if (t > 0x14) {
                write_mem<u8>(obj, 0x389Cu + ui_off, 0);
            }
        }

        u16 sub_state = read_mem<u16>(obj, 0x5950u + u2_off);
        switch (sub_state) {
        case 1:
            if (ui_panel_active(panel_8c(obj, 0x13D0u, i)) != 0) {
                write_mem<u16>(obj, 0x5950u + u2_off, 2u);
            }
            break;
        case 2:
            if (ui_panel_active(panel_8c(obj, 0x1600u, i)) != 0) {
                write_mem<u16>(obj, 0x5950u + u2_off, 3u);
            }
            break;
        case 3: {
            float ph = read_mem<float>(obj, 0x5964u + u4_off) + pi_div_20;
            write_mem<float>(obj, 0x5964u + u4_off, ph);
            u8* p_1830 = panel_8c(obj, 0x1830u, i);
            if (read_mem<s8>(p_1830, 0x8Au) != 0) {
                u16 step = static_cast<u16>(read_mem<u16>(obj, 0x595Au + u2_off) + 1u);
                write_mem<u16>(obj, 0x595Au + u2_off, step);
                if (step >= 2u) {
                    write_mem<u16>(obj, 0x595Au + u2_off, 0);
                    u8* p_1600 = panel_8c(obj, 0x1600u, i);
                    s32 x0 = reinterpret_cast<FnRetS32_Ptr>(0x002BEF7Cu)(p_1600);
                    write_mem<u16>(obj, 0x597Eu + u2_off, static_cast<u16>(read_mem<s16>(p_1600, 0x18) + x0));
                    s32 y0 = reinterpret_cast<FnRetS32_Ptr>(0x002BEF70u)(p_1600);
                    write_mem<u16>(obj, 0x5988u + u2_off, static_cast<u16>(read_mem<s16>(p_1600, 0x1A) + y0));
                    write_mem<u16>(obj, 0x5950u + u2_off, 4u);
                    camp_panel_set_state(panel_8c(obj, 0x13D0u, i), 0xCu);
                    camp_panel_set_state(p_1600, 0xFu);
                }
            } else {
                ui_panel_active(p_1830);
            }
            break;
        }
        case 4: {
            u16 step = read_mem<u16>(obj, 0x595Au + u2_off);
            if (step < 6u) {
                u8* res = camp_get_tbb_entry(0x15u, 0xBBAu);
                u32 w = (read_mem<u16>(res, 4) & ~0x8000u) >> 1;
                u32 h = (read_mem<u16>(res, 6) & ~0x8000u) >> 1;
                float f2 = one_f - read_mem<float>(obj, 0x1628u + static_cast<u32>(i) * 0x8Cu);
                float f5 = one_f - read_mem<float>(obj, 0x162Cu + static_cast<u32>(i) * 0x8Cu);
                step = static_cast<u16>(step + 1u);
                write_mem<u16>(obj, 0x595Au + u2_off, step);
                s32 dx = static_cast<s16>(static_cast<s32>(static_cast<float>(w) * f2)) +
                         (read_mem<s16>(obj, 0x5992u + u2_off) - read_mem<s16>(obj, 0x597Eu + u2_off));
                s32 dy = static_cast<s16>(static_cast<s32>(static_cast<float>(h) * f5));
                write_mem<u16>(obj, 0x59A6u + u2_off,
                               static_cast<u16>(static_cast<s32>(static_cast<float>(dx) * static_cast<float>(step) * tenth_f)));
                write_mem<u16>(obj, 0x59B0u + u2_off,
                               static_cast<u16>(static_cast<s32>(
                                   static_cast<float>(read_mem<s16>(obj, 0x599Cu + u2_off) - read_mem<s16>(obj, 0x5988u + u2_off) - dy) *
                                   static_cast<float>(step) * tenth_f)));
                if (step >= 4u) {
                    write_mem<u8>(obj, 0x5978u + ui_off, 1u);
                }
            }
            u8* p_13d0 = panel_8c(obj, 0x13D0u, i);
            u8* p_1600 = panel_8c(obj, 0x1600u, i);
            ui_panel_active(p_13d0);
            ui_panel_active(p_1600);
            if (read_mem<s8>(p_13d0, 0x8Au) != 0 && read_mem<s8>(p_1600, 0x8Au) != 0) {
                write_mem<u16>(obj, 0x595Au + u2_off, 0);
                write_mem<u16>(obj, 0x5950u + u2_off, 5u);
            }
            break;
        }
        case 5:
            write_mem<u16>(obj, 0x595Au + u2_off, static_cast<u16>(read_mem<u16>(obj, 0x595Au + u2_off) + 1u));
            break;
        default:
            break;
        }

        if (read_mem<u8>(obj, 0x38CCu + ui_off) != 0) {
            if (i == 0) {
                if (ui_panel_active(obj + 0x9F8u) != 0) {
                    write_mem<u8>(obj, 0x38CCu + ui_off, 0);
                    write_mem<u8>(obj, 0x38D1u + ui_off, 1u);
                }
            } else {
                if (ui_panel_active(panel_8c(obj, 0x9F8u, i)) != 0 &&
                    ui_panel_active(panel_8c(obj, 0xC28u, i)) != 0) {
                    s32 cur_id = read_mem<s32>(obj, 0x340Cu + u4_off);
                    if (cur_id > 0) {
                        reinterpret_cast<FnVoid_S32_U32>(0x00295B9Cu)(static_cast<s16>(cur_id), 1u);
                        write_mem<s32>(obj, 0x340Cu + u4_off, 0);
                    }
                    write_mem<u8>(obj, 0x38CCu + ui_off, 0);
                    write_mem<u8>(obj, 0x38D1u + ui_off, 1u);
                }
            }
        }

        if (i > 0 && read_mem<u8>(obj, 0x5925u + ui_off) != 0) {
            s32 t = read_mem<s32>(obj, 0x592Cu + u4_off) + 1;
            write_mem<s32>(obj, 0x592Cu + u4_off, t);
            s16 slot_id = read_mem<s16>(obj, 0x5940u + u2_off);
            if (slot_id >= 0) {
                u8* demon = camp_get_demon(slot_id);
                if (t == 8) {
                    s32 cur_id = read_mem<s32>(obj, 0x340Cu + u4_off);
                    u16 demon_id = read_mem<u16>(demon, 0x46u);
                    if (cur_id != demon_id) {
                        if (cur_id > 0) {
                            reinterpret_cast<FnVoid_S32_U32>(0x00295B9Cu)(static_cast<s16>(cur_id), 1u);
                        }
                        reinterpret_cast<FnVoid_S32_U32>(0x00294568u)(read_mem<s16>(demon, 0x46u), 1u);
                        write_mem<u32>(obj, 0x340Cu + u4_off, demon_id);
                        write_mem<u16>(obj, 0x38F4u + u2_off, read_mem<u16>(obj, 0x5940u + u2_off));
                        write_mem<u16>(obj, 0x38D6u + u2_off, read_mem<u16>(demon, 0x2Au));
                        write_mem<u16>(obj, 0x38E0u + u2_off, read_mem<u16>(demon, 0x2Cu));
                        write_mem<u16>(obj, 0x38EAu + u2_off, read_mem<u8>(demon, 0x48u));
                        write_mem<u8>(obj, 0x38D1u + ui_off, 0);
                    }
                }
                if (t == 0x14 && read_mem<u8>(obj, 0x594Au + ui_off) != 0) {
                    reinterpret_cast<FnVoid_Ptr_S32>(0x00338E08u)(ui_get_context(), static_cast<s16>(i));
                }
                if (t >= 0x2A) {
                    write_mem<u8>(obj, 0x5925u + ui_off, 0);
                    write_mem<s32>(obj, 0x592Cu + u4_off, 0);
                    if (reinterpret_cast<FnRetS32_Ptr_U32>(0x0029EE4Cu)(demon, 4u) != 0) {
                        write_mem<u8>(obj, 0x5978u + ui_off, 1u);
                        write_mem<u16>(obj, 0x595Au + u2_off, 0);
                        write_mem<u16>(obj, 0x5950u + u2_off, 5u);
                    }
                }
            } else if (slot_id >= 8) {
                s32 cur_id = read_mem<s32>(obj, 0x340Cu + u4_off);
                if (cur_id > 0) {
                    reinterpret_cast<FnVoid_S32_U32>(0x00295B9Cu)(static_cast<s16>(cur_id), 1u);
                    write_mem<s32>(obj, 0x340Cu + u4_off, 0);
                }
                write_mem<u8>(obj, 0x5925u + ui_off, 0);
                write_mem<s32>(obj, 0x592Cu + u4_off, 0);
                write_mem<u16>(obj, 0x38F4u + u2_off, 0xFFFFu);
                write_mem<u8>(obj, 0x38D1u + ui_off, 1u);
            }
        }

        if (read_mem<u8>(obj, 0x37BCu + ui_off) == 0 &&
            read_mem<u8>(obj, 0x3530u + ui_off) == 0 &&
            read_mem<u8>(obj, 0x3535u + ui_off) == 0 &&
            read_mem<u8>(obj, 0x38CCu + ui_off) == 0 &&
            read_mem<u8>(obj, 0x5925u + ui_off) == 0) {
            reinterpret_cast<FnVoid_Ptr_S32_U32>(0x0028DCE4u)(obj, i, 1u);
        }

        u16 status_bits = 0;
        if (i == 0) {
            status_bits = read_mem<u16>(script_vm_get_data(), 0x72u);
        } else if (i != 4) {
            s8 pid = read_mem<s8>(camp_get_party_table(), 0x9107u + ui_off);
            if (pid >= 0) {
                s8 pid2 = read_mem<s8>(camp_get_party_table(), 0x9107u + ui_off);
                status_bits = read_mem<u16>(camp_get_demon(pid2), 0x44u);
            }
        }
        s32 total_bits = 0;
        for (u32 b = 1; b <= 10u; ++b) {
            if ((status_bits & (1u << b)) != 0) {
                ++total_bits;
            }
        }
        if (total_bits > 0) {
            s32 anim = read_mem<s32>(obj, 0x3508u + u4_off) + 1;
            write_mem<s32>(obj, 0x3508u + u4_off, anim);
            if (anim >= 0x18) {
                s32 cur_icon = read_mem<s32>(obj, 0x351Cu + u4_off);
                u64 dm = reinterpret_cast<FnDivMod>(0x002C615Cu)(cur_icon + 1, total_bits);
                write_mem<s32>(obj, 0x351Cu + u4_off, static_cast<s32>(dm >> 32));
                write_mem<s32>(obj, 0x3508u + u4_off, 0);
            }
        }
    }

    write_mem<s32>(base_3000, 0x44, read_mem<s32>(base_3000, 0x44) + 1);
}
