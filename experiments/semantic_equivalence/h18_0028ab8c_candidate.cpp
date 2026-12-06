#include "types.h"

extern "C" {
extern u8* g_PartyPanelWork;

void* camp_func_002a8a08(void);
void camp_func_002c4450(void* dst, u32 size, s32 val);
void script_vm_func_00292e88(void* slot, u32 a1, u32 a2);
void ui_func_0029eb14(u32 arg);
u8* camp_func_002a89e4(s32 id);
void camp_func_002eff60(u32 arg);
void camp_func_001d12b0(void);
void script_vm_func_0026cc2c(void);
void camp_func_002e3684(void);
void script_vm_func_002b8b78(u32 arg);
u8* camp_func_002b4854(s32 id);
u8* battle_func_002ae3f0(u32 id);
void camp_func_0026ba2c(void);
u32 script_vm_func_0026c8c0(s32 a0, s32 a1, u32 a2, u32 a3);
u8* ui_func_00293c98(void);
void script_vm_func_0025452c(s32 idx);
void camp_func_0026d3b0(void* panel, u32 arg1);
u32 script_vm_func_0026c97c(s32 a0, s32 a1, u32 a2);
void camp_func_0020592c(void);
void camp_func_0026d64c(void* panel, u32 arg1);
u32 engine_func_0029eba8(void* panel);
u32 camp_func_0029f248(void* panel);
u32 func_001a7c38(u32 a0, u32 a1, u32 a2, u32 a3);
void camp_func_0029eb58(void* panel, u32 col);
void camp_func_0029edfc(void* panel, u32 row);
void camp_func_002bdac0(void* sprite, u32 anim_id, u32 sub_id);
void script_vm_func_00293a30(void* slot, u32 page);
void script_vm_func_0026cad4(void);
void script_vm_func_002935ec(u32 arg0, u32 arg1);
}

static inline u16* stock_flag_ptr(u8* work, s32 idx) {
    return reinterpret_cast<u16*>(work + 0x73C + idx * 8);
}

static inline s32 stock_id(u8* work, s32 idx) {
    return *reinterpret_cast<s32*>(work + 0x738 + idx * 8);
}

static inline void toggle_page_and_sync_sprites(u8* work, u32 anim_id) {
    u32 page = *reinterpret_cast<u32*>(work + 0x2C) ^ 1U;
    *reinterpret_cast<u32*>(work + 0x2C) = page;
    camp_func_002bdac0(work + 0x180, anim_id, 0);
    for (s32 k = 0; k < 4; ++k) {
        void* slot = *reinterpret_cast<void**>(work + 0x6C8 + k * 4);
        script_vm_func_00293a30(slot, *reinterpret_cast<u32*>(work + 0x2C));
    }
    for (s32 k = 0; k < 24; ++k) {
        void* slot = *reinterpret_cast<void**>(work + 0x6D8 + k * 4);
        script_vm_func_00293a30(slot, *reinterpret_cast<u32*>(work + 0x2C));
    }
}

static inline void camp_calc_post_update(u8* work) {
    if (*reinterpret_cast<u32*>(work + 0x20) != 8) {
        return;
    }

    if (work[0x42] != 0) {
        void* panel = work + 0xA6C;
        u32 a1 = engine_func_0029eba8(panel);
        u32 a2 = camp_func_0029f248(panel);
        if (func_001a7c38(0, a1, a2, *reinterpret_cast<u32*>(work + 0x2C)) != 0) {
            return;
        }

        if (work[0x66C] == 4) {
            for (s32 i = 0; i < 24; ++i) {
                if (*stock_flag_ptr(work, i) != 0) {
                    camp_func_0029eb58(panel, static_cast<u32>(i & 3));
                    camp_func_0029edfc(panel, static_cast<u32>(1 + (i >> 2)));
                    return;
                }
            }
            for (s32 j = 0; j < 4; ++j) {
                if (work[0x678 + j] != 0) {
                    camp_func_0029eb58(panel, static_cast<u32>(j));
                    camp_func_0029edfc(panel, 0);
                    return;
                }
            }
        } else {
            for (s32 j = 0; j < 4; ++j) {
                if (work[0x678 + j] != 0) {
                    camp_func_0029eb58(panel, static_cast<u32>(j));
                    camp_func_0029edfc(panel, 0);
                    return;
                }
            }
            for (s32 i = 0; i < 24; ++i) {
                if (*stock_flag_ptr(work, i) != 0) {
                    camp_func_0029eb58(panel, static_cast<u32>(i & 3));
                    camp_func_0029edfc(panel, static_cast<u32>(1 + (i >> 2)));
                    return;
                }
            }
        }
        return;
    }

    void* panel = work + 0xA08;
    u32 a1 = engine_func_0029eba8(panel);
    u32 a2 = camp_func_0029f248(panel);
    if (func_001a7c38(0, a1, a2, *reinterpret_cast<u32*>(work + 0x2C)) != 0) {
        return;
    }

    if (work[0x66C] == 4) {
        s32 page = *reinterpret_cast<s32*>(work + 0x2C);
        for (s32 i = 0; i < 24; ++i) {
            s32 idx = i + page * 12;
            if (*stock_flag_ptr(work, idx) != 0) {
                if (idx < 12) {
                    *reinterpret_cast<u32*>(work + 0x2C) = 0;
                    camp_func_0029eb58(panel, static_cast<u32>(i & 3));
                    camp_func_0029edfc(panel, static_cast<u32>(1 + (i >> 2)));
                } else {
                    s32 adj = idx - 12;
                    *reinterpret_cast<u32*>(work + 0x2C) = 1;
                    camp_func_0029eb58(panel, static_cast<u32>(adj & 3));
                    camp_func_0029edfc(panel, static_cast<u32>(1 + (adj >> 2)));
                }
                return;
            }
        }
        for (s32 j = 0; j < 4; ++j) {
            if (work[0x678 + j] != 0) {
                camp_func_0029eb58(panel, static_cast<u32>(j));
                camp_func_0029edfc(panel, 0);
                return;
            }
        }
    } else {
        for (s32 j = 0; j < 4; ++j) {
            if (work[0x678 + j] != 0) {
                camp_func_0029eb58(panel, static_cast<u32>(j));
                camp_func_0029edfc(panel, 0);
                return;
            }
        }
        for (s32 i = 0; i < 24; ++i) {
            if (*stock_flag_ptr(work, i) != 0) {
                u32 page = *reinterpret_cast<u32*>(work + 0x2C);
                if (i < 12) {
                    if (page != 1) {
                        *reinterpret_cast<u32*>(work + 0x2C) = static_cast<u32>(i);
                    } else {
                        toggle_page_and_sync_sprites(work, 5);
                    }
                    camp_func_0029eb58(panel, static_cast<u32>(i & 3));
                    camp_func_0029edfc(panel, static_cast<u32>(1 + (i >> 2)));
                } else {
                    if (page != 0) {
                        *reinterpret_cast<u32*>(work + 0x2C) = 1;
                    } else {
                        toggle_page_and_sync_sprites(work, 4);
                    }
                    s32 adj = i - 12;
                    camp_func_0029eb58(panel, static_cast<u32>(adj & 3));
                    camp_func_0029edfc(panel, static_cast<u32>(1 + (adj >> 2)));
                }
                return;
            }
        }
    }
}

static __attribute__((always_inline)) inline void camp_calc_body(
    u32 mode,
    s32 param1,
    s32 param2,
    bool wrong_case15_flag,
    bool wrong_mode11_id
) {
    u8* work = g_PartyPanelWork;
    u8* party = static_cast<u8*>(camp_func_002a8a08());

    work[0x66C] = static_cast<u8>(mode);
    camp_func_002c4450(work + 0x678, 4, 1);

    for (s32 i = 0; i < 24; ++i) {
        *stock_flag_ptr(work, i) = 1;
    }

    for (s32 i = 0; i < 4; ++i) {
        u8* slot = *reinterpret_cast<u8**>(work + 0x6C8 + i * 4);
        slot[0x25] = 0;
        slot[0x27] = 0;
        slot[0x26] = 0;
        script_vm_func_00292e88(slot, 0, 0);
    }

    for (s32 i = 0; i < 24; ++i) {
        u8* slot = *reinterpret_cast<u8**>(work + 0x6D8 + i * 4);
        slot[0x25] = 0;
        slot[0x27] = 0;
        slot[0x26] = 0;
        script_vm_func_00292e88(slot, 0, 0);
    }

    bool skip_post_update = false;

    switch (mode) {
    case 1:
        *reinterpret_cast<u32*>(work + 0x678) = 0;
        for (s32 i = 0; i < 24; ++i) {
            *stock_flag_ptr(work, i) = 0;
        }
        [[fallthrough]];
    case 0:
        *reinterpret_cast<u32*>(work + 0x20) = 1;
        ui_func_0029eb14(0);
        break;

    case 2:
    case 4:
    case 15:
        *reinterpret_cast<s16*>(work + 0x38) = -1;
        work[0x678] = 0;
        for (s32 i = 0; i < 24; ++i) {
            s32 sid = stock_id(work, i);
            if (sid < 0) {
                *stock_flag_ptr(work, i) = 0;
                continue;
            }
            u8* info = camp_func_002a89e4(sid);
            u16 flags = *reinterpret_cast<u16*>(info + 0x44);
            if ((mode != 15 || wrong_case15_flag) && (flags & 2U) != 0) {
                *stock_flag_ptr(work, i) = 0;
                continue;
            }
            if ((flags & 0x0404U) != 0) {
                *stock_flag_ptr(work, i) = 0;
            }
        }
        for (s32 j = 0; j < 3; ++j) {
            s32 pid = static_cast<s8>(party[0x9108 + j]);
            for (s32 i = 0; i < 24; ++i) {
                if (stock_id(work, i) == pid) {
                    *stock_flag_ptr(work, i) = 0;
                }
            }
        }
        *reinterpret_cast<u32*>(work + 0x20) = 8;
        break;

    case 12:
    case 13:
    case 14:
        *reinterpret_cast<u32*>(work + 0x20) = 8;
        break;

    case 3: {
        *reinterpret_cast<s32*>(work + 0x670) = param1;
        *reinterpret_cast<s16*>(work + 0x38) = static_cast<s16>(param2);
        for (s32 i = 0; i < 24; ++i) {
            s32 sid = stock_id(work, i);
            if (sid < 0) {
                *stock_flag_ptr(work, i) = 0;
                continue;
            }
            u8* info = camp_func_002a89e4(sid);
            u16 flags = *reinterpret_cast<u16*>(info + 0x44);
            if ((flags & 0x0406U) != 0) {
                *stock_flag_ptr(work, i) = 0;
            }
        }
        for (s32 j = 0; j < 3; ++j) {
            if (*reinterpret_cast<s32*>(work + 0x670) - 1 == j) {
                continue;
            }
            s32 pid = static_cast<s8>(party[0x9108 + j]);
            if (pid < 0) {
                continue;
            }
            u8* pinfo = camp_func_002a89e4(pid);
            u16 pgroup = *reinterpret_cast<u16*>(pinfo + 0x46);
            for (s32 i = 0; i < 24; ++i) {
                s32 sid = stock_id(work, i);
                if (sid < 0) {
                    continue;
                }
                u8* sinfo = camp_func_002a89e4(sid);
                if (*reinterpret_cast<u16*>(sinfo + 0x46) == pgroup) {
                    *stock_flag_ptr(work, i) = 0;
                    break;
                }
            }
        }
        camp_func_002eff60(1);
        camp_func_001d12b0();
        *reinterpret_cast<u32*>(work + 0x20) = 6;
        skip_post_update = true;
        break;
    }

    case 10:
        *reinterpret_cast<s16*>(work + 0x38) = -1;
        *reinterpret_cast<s32*>(work + 0xB34) = -1;
        *reinterpret_cast<s32*>(work + 0xB38) = -1;
        work[0xB40] = 0xFF;
        work[0xB41] = 0xFF;
        *reinterpret_cast<u32*>(work + 0xB3C) = 0;
        script_vm_func_0026cc2c();
        *reinterpret_cast<u32*>(work + 0x20) = 8;
        break;

    case 11:
        *reinterpret_cast<s16*>(work + 0x36) = static_cast<s16>(param1);
        *reinterpret_cast<s16*>(work + 0x38) = -1;
        camp_func_002e3684();
        *reinterpret_cast<u32*>(work + 0x20) = 8;
        if (wrong_mode11_id) {
            script_vm_func_002b8b78(0xC4);
        } else {
            script_vm_func_002b8b78(work[0x42] != 0 ? 0xC5 : 0xC4);
        }
        break;

    case 5:
    case 6:
    case 7:
    case 8:
    case 9: {
        *reinterpret_cast<s16*>(work + 0x36) = static_cast<s16>(param1);
        *reinterpret_cast<s16*>(work + 0x38) = static_cast<s16>(param2);

        for (s32 j = 0; j < 3; ++j) {
            s32 pid = static_cast<s8>(party[0x9108 + j]);
            for (s32 i = 0; i < 24; ++i) {
                if (stock_id(work, i) == pid) {
                    *stock_flag_ptr(work, i) = 0;
                }
            }
        }
        for (s32 i = 0; i < 24; ++i) {
            s32 sid = stock_id(work, i);
            if (sid < 0) {
                *stock_flag_ptr(work, i) = 0;
                continue;
            }
            u8* info = camp_func_002a89e4(sid);
            if ((*reinterpret_cast<u16*>(info + 0x44) & 0x0404U) != 0) {
                *stock_flag_ptr(work, i) = 0;
            }
        }

        u32 skill_id = 0;
        bool use_item_fallback = false;
        if (mode == 8 || mode == 9) {
            u8* item = camp_func_002b4854(param1);
            if (item != nullptr && *reinterpret_cast<u16*>(item + 0x62) != 0) {
                skill_id = *reinterpret_cast<u16*>(item + 0x62);
                *reinterpret_cast<u16*>(work + 0x36) = static_cast<u16>(skill_id);
                work[0x66C] = (mode == 8) ? 5 : 6;
            } else {
                use_item_fallback = true;
            }
        } else {
            skill_id = static_cast<u16>(param1);
        }

        if (use_item_fallback) {
            for (s32 j = 0; j < 3; ++j) {
                if (static_cast<s8>(party[0x9108 + j]) < 0) {
                    work[0x679 + j] = 0;
                }
            }
            u8* item = camp_func_002b4854(param1);
            if ((item[0x6A] & 0x80U) != 0) {
                *reinterpret_cast<u32*>(work + 0x20) = 0xA;
                if (script_vm_func_0026c97c(-1, param1, 1) == 1) {
                    work[0x678] = 0;
                }
                for (s32 j = 0; j < 3; ++j) {
                    if (script_vm_func_0026c97c(static_cast<s8>(party[0x9108 + j]), param1, 1) == 1) {
                        work[0x679 + j] = 0;
                    }
                }
                for (s32 i = 0; i < 24; ++i) {
                    if (script_vm_func_0026c97c(stock_id(work, i), param1, 1) == 1) {
                        *stock_flag_ptr(work, i) = 0;
                    }
                }
                camp_func_0020592c();
            } else {
                if (script_vm_func_0026c97c(-1, param1, 1) == 1) {
                    work[0x678] = 0;
                }
                for (s32 j = 0; j < 3; ++j) {
                    if (script_vm_func_0026c97c(static_cast<s8>(party[0x9108 + j]), param1, 1) == 1) {
                        work[0x679 + j] = 0;
                    }
                }
                for (s32 i = 0; i < 24; ++i) {
                    if (script_vm_func_0026c97c(stock_id(work, i), param1, 1) == 1) {
                        *stock_flag_ptr(work, i) = 0;
                    }
                }
                *reinterpret_cast<u32*>(work + 0x20) = 8;
                void* panel = (work[0x42] != 0) ? (work + 0xA6C) : (work + 0xA08);
                camp_func_0026d64c(panel, 0);
            }
            break;
        }

        u8* skill = battle_func_002ae3f0(skill_id);
        if ((skill[0x35] & 8U) != 0) {
            work[0x35] = 1;
            *reinterpret_cast<u32*>(work + 0x20) = 0xA;
            camp_func_0026ba2c();
            break;
        }

        u32 bf = (*reinterpret_cast<u32*>(skill + 0x28) << 0x17) >> 28;
        *reinterpret_cast<u32*>(work + 0x20) = (bf == 3 || bf == 8) ? 0xA : 8;

        if (skill[0x23] == 7) {
            work[0x66C] = 2;
            work[0x678] = 0;
            s32 p2 = *reinterpret_cast<s16*>(work + 0x38);
            if (p2 >= 0 && (skill_id == 0x7C || skill_id == 0x7D)) {
                s32 found = -1;
                for (s32 j = 0; j < 3; ++j) {
                    u8* p2_party = static_cast<u8*>(camp_func_002a8a08());
                    if (static_cast<s8>(p2_party[0x9108 + j]) == p2) {
                        found = j;
                    }
                }
                if (found >= 0) {
                    work[0x679 + found] = 0;
                    script_vm_func_0025452c(found);
                }
                camp_func_002a89e4(p2);
            }
            if ((*reinterpret_cast<u32*>(skill + 0x38) & 0x7FU) != 1) {
                for (s32 i = 0; i < 24; ++i) {
                    s32 sid = stock_id(work, i);
                    if (sid >= 0) {
                        u8* sinfo = camp_func_002a89e4(sid);
                        if ((*reinterpret_cast<u16*>(sinfo + 0x44) & 2U) != 0) {
                            *stock_flag_ptr(work, i) = 0;
                        }
                    }
                }
            }
        } else {
            for (s32 j = 0; j < 3; ++j) {
                if (static_cast<s8>(party[0x9108 + j]) < 0) {
                    work[0x679 + j] = 0;
                }
            }
            if (script_vm_func_0026c8c0(*reinterpret_cast<s16*>(work + 0x38), -1, skill_id, 1) == 1) {
                work[0x678] = 0;
                if (ui_func_00293c98() != nullptr) {
                    u8* ui_obj = ui_func_00293c98();
                    if ((*reinterpret_cast<u32*>(ui_obj + 0x44A8) & 0x02000000U) != 0) {
                        work[0x678] = 1;
                    }
                }
            }
            for (s32 j = 0; j < 3; ++j) {
                s32 pid = static_cast<s8>(party[0x9108 + j]);
                if (script_vm_func_0026c8c0(*reinterpret_cast<s16*>(work + 0x38), pid, skill_id, 1) == 1) {
                    work[0x679 + j] = 0;
                }
            }
            for (s32 i = 0; i < 24; ++i) {
                s32 sid = stock_id(work, i);
                if (script_vm_func_0026c8c0(*reinterpret_cast<s16*>(work + 0x38), sid, skill_id, 1) == 1) {
                    *stock_flag_ptr(work, i) = 0;
                }
            }
        }

        if (bf == 3 || bf == 8) {
            camp_func_0026ba2c();
        } else {
            void* panel = (work[0x42] != 0) ? (work + 0xA6C) : (work + 0xA08);
            camp_func_0026d3b0(panel, 0);
        }
        break;
    }

    case 16:
        work[0x678] = 0;
        *reinterpret_cast<u32*>(work + 0x20) = 8;
        for (s32 j = 0; j < 3; ++j) {
            s32 pid = static_cast<s8>(party[0x9108 + j]);
            if (pid < 0) {
                work[0x679 + j] = 0;
                continue;
            }
            u8* pinfo = camp_func_002a89e4(pid);
            if ((*reinterpret_cast<u16*>(pinfo + 0x44) & 0x400U) != 0) {
                work[0x679 + j] = 0;
                continue;
            }
            u8* pinfo2 = camp_func_002a89e4(pid);
            if ((*reinterpret_cast<u16*>(pinfo2 + 0x44) & 2U) != 0) {
                work[0x679 + j] = 0;
            }
        }
        for (s32 i = 0; i < 24; ++i) {
            s32 sid = stock_id(work, i);
            if (sid < 0) {
                *stock_flag_ptr(work, i) = 0;
                continue;
            }
            u8* sinfo = camp_func_002a89e4(sid);
            if ((*reinterpret_cast<u16*>(sinfo + 0x44) & 0x0402U) != 0) {
                *stock_flag_ptr(work, i) = 0;
            }
        }
        break;

    default:
        break;
    }

    if (!skip_post_update) {
        camp_calc_post_update(work);
    }

    script_vm_func_0026cad4();
}

extern "C" void h18_0028ab8c_candidate(u32 mode, s32 param1, s32 param2) {
    camp_calc_body(mode, param1, param2, false, false);
    u8* work = g_PartyPanelWork;
    if (*reinterpret_cast<u32*>(work + 0x1C) == 0x17) {
        script_vm_func_002935ec(*reinterpret_cast<u32*>(work + 0x20), 1);
    }
}

extern "C" void h18_0028ab8c_mutant_skip_tail_call(u32 mode, s32 param1, s32 param2) {
    camp_calc_body(mode, param1, param2, false, false);
}

extern "C" void h18_0028ab8c_mutant_wrong_case15_flag(u32 mode, s32 param1, s32 param2) {
    camp_calc_body(mode, param1, param2, true, false);
    u8* work = g_PartyPanelWork;
    if (*reinterpret_cast<u32*>(work + 0x1C) == 0x17) {
        script_vm_func_002935ec(*reinterpret_cast<u32*>(work + 0x20), 1);
    }
}

extern "C" void h18_0028ab8c_mutant_wrong_mode11_id(u32 mode, s32 param1, s32 param2) {
    camp_calc_body(mode, param1, param2, false, true);
    u8* work = g_PartyPanelWork;
    if (*reinterpret_cast<u32*>(work + 0x1C) == 0x17) {
        script_vm_func_002935ec(*reinterpret_cast<u32*>(work + 0x20), 1);
    }
}
