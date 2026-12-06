#include "types.h"

namespace {

using FnVoidPtr = void (*)(void*);
using FnSleep = void (*)(u64);
using FnZero = void (*)(void*, u32);
using FnAlloc = void* (*)(u32, u32, u32, u32, u32);
using FnFree = void (*)(void*);
using FnQSort = void (*)(void*, u32, u32, u32);

using FnGetCfg = u8* (*)();
using FnGetPartyCount = s32 (*)();
using FnGetPartyTable = u8* (*)();
using FnGetDemonBySlot = u8* (*)(s32);
using FnHasFlag = s32 (*)(u8*, u32);
using FnGetPlayerMaxLv = s32 (*)();
using FnIsValidCompendium = s32 (*)(u32);
using FnGetStockDemon = u8* (*)(u32);
using FnGetCompendiumStats = void (*)(u32, void*);
using FnGetTalkEntry = u8* (*)(u32);
using FnGetPlayerData = u8* (*)();
using FnGetUiBase = u8* (*)();
using FnScriptNotify = void (*)(u32, u32, u32);

using FnCalcReset = void (*)(void*);
using FnCalcSetDemon = void (*)(void*, u32, s32, s32);
using FnCalcSetU16 = void (*)(void*, u32, u32);
using FnCalcSetPtr = void (*)(void*, u32, void*);
using FnCalcSetPtr4 = void (*)(void*, u32, u32, void*);
using FnCalcQuery = s32 (*)(void*, u16*);
using FnCalcPrep = void (*)(void*);
using FnCalcSetSlot = void (*)(void*, u32, void*);
using FnCalcEval = s32 (*)(void*, u32, u32, void*);

using FnPanelUpdate = void (*)(void*, u32, u32, u32, u32, u32);
using FnSetSelectedDemon = void (*)(s32, u32);
using FnRefreshUi = void (*)(u32);

inline u16 extract_result_id(const u32* entry) {
    return static_cast<u16>((entry[1] & 0x1FFFFu) >> 2);
}

inline void compute_level_window(s32 max_lv_cap, s32& out_min_lv, s32& out_max_lv) {
    const auto get_player_max_lv = reinterpret_cast<FnGetPlayerMaxLv>(0x0029E080u);
    s32 max_lv = get_player_max_lv();
    if (max_lv_cap < max_lv) {
        max_lv = max_lv_cap;
    }
    s32 min_lv = max_lv - 10;
    if (min_lv > 0x4C) {
        min_lv = 0x4C;
    } else if (min_lv < 1) {
        min_lv = 1;
        max_lv = 0xB;
    }
    out_min_lv = min_lv;
    out_max_lv = max_lv;
}

inline void sleep_10ms() {
    const auto thread_sleep = reinterpret_cast<FnSleep>(0x002BB490u);
    thread_sleep(0x00989680ULL);
}

inline u32 compact_by_talk_level(u8* work, u32 count) {
    const auto mem_alloc = reinterpret_cast<FnAlloc>(0x002C54F0u);
    const auto mem_free = reinterpret_cast<FnFree>(0x002C4360u);
    const auto get_talk_entry = reinterpret_cast<FnGetTalkEntry>(0x002B9364u);
    const auto get_player_data = reinterpret_cast<FnGetPlayerData>(0x002B66ECu);

    u64* temp = static_cast<u64*>(mem_alloc(0x100u, 0x100u, 0u, count * 8u, 1u));
    u64* results = reinterpret_cast<u64*>(work + 0x1390);
    u32 kept = 0;

    for (u32 i = 0; i < count; ++i) {
        const u32* entry = reinterpret_cast<const u32*>(&results[i]);
        const u16 result_id = extract_result_id(entry);
        const u8* talk = get_talk_entry(result_id);
        const u8* player = get_player_data();
        if (static_cast<s32>(talk[3]) > static_cast<s32>(player[0x76]) - 10) {
            temp[kept++] = results[i];
        }
    }

    *reinterpret_cast<u32*>(work + 0x5B4) = kept;
    for (u32 i = 0; i < kept; ++i) {
        results[i] = temp[i];
    }
    mem_free(temp);
    return kept;
}

inline void configure_filters(u8* work, u8* calc, const u8* filter, u32 mode) {
    const auto calc_set_slot0 = reinterpret_cast<FnCalcSetDemon>(0x003C8FC8u);
    const auto calc_set_slot1 = reinterpret_cast<FnCalcSetDemon>(0x003C9314u);
    const auto calc_set_race = reinterpret_cast<FnCalcSetU16>(0x003C91DCu);
    const auto calc_set_u16_a = reinterpret_cast<FnCalcSetU16>(0x003C8DE0u);
    const auto calc_set_elem = reinterpret_cast<FnCalcSetU16>(0x003C996Cu);
    const auto calc_set_flag_e = reinterpret_cast<FnCalcSetPtr>(0x003C9328u);
    const auto calc_set_skill = reinterpret_cast<FnCalcSetPtr4>(0x003C91F0u);

    if (mode == 5u) {
        const s16 d0 = *reinterpret_cast<const s16*>(filter + 0x00);
        calc_set_slot0(calc, d0 >= 0 ? 1u : 0u, d0 >= 0 ? static_cast<s32>(d0) : -1, -1);

        const s16 d1 = *reinterpret_cast<const s16*>(filter + 0x02);
        calc_set_slot1(calc, d1 >= 0 ? 1u : 0u, d1 >= 0 ? static_cast<s32>(d1) : -1, -1);

        const s16 v8 = *reinterpret_cast<const s16*>(filter + 0x08);
        calc_set_race(calc, v8 > 0 ? 1u : 0u, v8 > 0 ? static_cast<u32>(static_cast<u16>(v8)) : 0u);

        const u16 va = *reinterpret_cast<const u16*>(filter + 0x0A);
        calc_set_u16_a(calc, va != 0 ? 1u : 0u, static_cast<u32>(va));

        const s8 v15 = *reinterpret_cast<const s8*>(filter + 0x15);
        if (v15 >= 0) {
            const u32* elem_table = reinterpret_cast<const u32*>(0x0040333Cu);
            const u16 val = static_cast<u16>(elem_table[static_cast<u32>(v15)]);
            calc_set_elem(calc, 1u, val);
        } else {
            calc_set_elem(calc, 0u, 0u);
        }

        const s8 v14 = *reinterpret_cast<const s8*>(filter + 0x14);
        calc[0x142] = (v14 > 0) ? 0u : 1u;

        const s8 v16 = *reinterpret_cast<const s8*>(filter + 0x16);
        calc[0x17C] = (v16 > 0) ? 1u : 0u;

        const s8 v17 = *reinterpret_cast<const s8*>(filter + 0x17);
        calc[0x17D] = (v17 > 0) ? 1u : 0u;

        const s16 ve = *reinterpret_cast<const s16*>(filter + 0x0E);
        if (ve >= 0) {
            u16 packed = static_cast<u16>((static_cast<u16>(ve) & 0x03FFu) | 0x1400u);
            calc_set_flag_e(calc, 1u, &packed);
        } else {
            calc_set_flag_e(calc, 0u, nullptr);
        }

        const u16 vc = *reinterpret_cast<const u16*>(filter + 0x0C);
        if (vc != 0) {
            u32 buf4[4] = {0u, 0u, 0u, 0u};
            *reinterpret_cast<u16*>(buf4) = vc;
            calc_set_skill(calc, 1u, 0u, buf4);
        } else {
            calc_set_skill(calc, 0u, 0u, nullptr);
        }
    } else if (mode == 2u) {
        calc[0x17D] = 1u;
        calc[0x142] = 1u;
        calc_set_slot0(calc, 0u, -1, -1);
        calc_set_slot1(calc, 0u, -1, -1);
        calc_set_race(calc, 0u, 0u);
        calc_set_u16_a(calc, 0u, 0u);
        calc_set_elem(calc, 0u, 0u);
        calc[0x17C] = 0u;
        calc_set_flag_e(calc, 0u, nullptr);
        calc_set_skill(calc, 0u, 0u, nullptr);
        *reinterpret_cast<u32*>(work + 0x5B0) = 0x7D0u;
    }
}

inline void enumerate_branch_a(u8* work) {
    const auto get_party_count = reinterpret_cast<FnGetPartyCount>(0x002A8A1Cu);
    const auto get_party_table = reinterpret_cast<FnGetPartyTable>(0x002A8A08u);
    const auto get_demon = reinterpret_cast<FnGetDemonBySlot>(0x002A89E4u);
    const auto has_flag = reinterpret_cast<FnHasFlag>(0x0029EE4Cu);
    const auto calc_prep = reinterpret_cast<FnCalcPrep>(0x00269E28u);
    const auto calc_set_slot = reinterpret_cast<FnCalcSetSlot>(0x002629A8u);
    const auto calc_eval = reinterpret_cast<FnCalcEval>(0x002626FCu);

    for (s32 i = 0; i < get_party_count(); ++i) {
        if (*reinterpret_cast<u32*>(work + 0x5B4) >= *reinterpret_cast<u32*>(work + 0x5B0)) {
            break;
        }
        for (s32 j = i + 1; j < get_party_count(); ++j) {
            if (*reinterpret_cast<u32*>(work + 0x5B4) >= *reinterpret_cast<u32*>(work + 0x5B0)) {
                break;
            }
            const s8 slot_i = *reinterpret_cast<const s8*>(get_party_table() + i + 0x90F0);
            u8* d1 = get_demon(slot_i);
            const s8 slot_j = *reinterpret_cast<const s8*>(get_party_table() + j + 0x90F0);
            u8* d2 = get_demon(slot_j);
            if (d1 == nullptr || d2 == nullptr) {
                break;
            }
            if (has_flag(d1, 0xAu) != 0 || has_flag(d2, 0xAu) != 0 ||
                has_flag(d1, 2u) != 0 || has_flag(d2, 2u) != 0) {
                continue;
            }

            void* calc = *reinterpret_cast<void**>(work);
            calc_prep(calc);
            calc_set_slot(calc, 0u, d1 + 0x34);
            calc_set_slot(calc, 1u, d2 + 0x34);

            u32* entry = reinterpret_cast<u32*>(work + 0x1390 + (*reinterpret_cast<u32*>(work + 0x5B4) * 8u));
            entry[0] = (entry[0] & ~0xC0000000u) | 0x40000000u;
            entry[1] = (entry[1] & ~0x00000003u) | 0x00000001u;

            const u16 id1 = *reinterpret_cast<const u16*>(d1 + 0x46);
            const u16 id2 = *reinterpret_cast<const u16*>(d2 + 0x46);
            if (calc_eval(calc, id1, id2, entry) != 0) {
                *reinterpret_cast<u32*>(work + 0x5B4) += 1u;
            }
        }
    }
}

inline void enumerate_branch_b(u8* work, const u8* filter) {
    const auto get_demon = reinterpret_cast<FnGetDemonBySlot>(0x002A89E4u);
    const auto has_flag = reinterpret_cast<FnHasFlag>(0x0029EE4Cu);
    const auto is_valid_comp = reinterpret_cast<FnIsValidCompendium>(0x0029ED08u);
    const auto get_stock_demon = reinterpret_cast<FnGetStockDemon>(0x002B0824u);
    const auto get_comp_stats = reinterpret_cast<FnGetCompendiumStats>(0x002883BCu);
    const auto calc_prep = reinterpret_cast<FnCalcPrep>(0x00269E28u);
    const auto calc_set_slot = reinterpret_cast<FnCalcSetSlot>(0x002629A8u);
    const auto calc_eval = reinterpret_cast<FnCalcEval>(0x002626FCu);

    s32 min_lv = 1;
    s32 max_lv = 0xB;
    compute_level_window(*reinterpret_cast<const s32*>(work + 0x9464), min_lv, max_lv);

    u8* d1 = get_demon(*reinterpret_cast<const s16*>(filter + 0x00));
    if (has_flag(d1, 0xAu) == 0 && has_flag(d1, 2u) == 0) {
        u8 d2_buf[0x40];
        u16 d2_id = 0;
        do {
            if (*reinterpret_cast<u32*>(work + 0x5B4) >= *reinterpret_cast<u32*>(work + 0x5B0)) {
                break;
            }
            if (is_valid_comp(d2_id) != 0) {
                void* calc = *reinterpret_cast<void**>(work);
                calc_prep(calc);
                calc_set_slot(calc, 0u, d1 + 0x34);

                u32* entry = reinterpret_cast<u32*>(work + 0x1390 + (*reinterpret_cast<u32*>(work + 0x5B4) * 8u));
                entry[0] = (entry[0] & ~0xC0000000u) | 0x40000000u;

                u8* stock_d2 = get_stock_demon(d2_id);
                if (stock_d2 != nullptr && has_flag(stock_d2, 0xAu) == 0 && has_flag(stock_d2, 2u) == 0) {
                    entry[1] = (entry[1] & ~0x3u) | 1u;
                    calc_set_slot(calc, 1u, stock_d2 + 0x34);
                } else {
                    get_comp_stats(d2_id, d2_buf);
                    if (*reinterpret_cast<const s8*>(filter + 0x17) > 0) {
                        const u16 lv = *reinterpret_cast<const u16*>(d2_buf);
                        if (static_cast<s32>(lv) < min_lv || static_cast<s32>(lv) > max_lv) {
                            d2_id = static_cast<u16>(d2_id + 1u);
                            continue;
                        }
                    }
                    entry[1] |= 3u;
                    calc_set_slot(calc, 1u, d2_buf + 0x1C);
                }

                const u16 id1 = *reinterpret_cast<const u16*>(d1 + 0x46);
                if (calc_eval(calc, id1, d2_id, entry) != 0) {
                    *reinterpret_cast<u32*>(work + 0x5B4) += 1u;
                }
            }
            d2_id = static_cast<u16>(d2_id + 1u);
        } while (d2_id <= 0x4B0u);
    }

    while (*reinterpret_cast<volatile u32*>(work + 0x5BC) < 0x1Eu) {
        sleep_10ms();
    }
}

inline void enumerate_branch_c(u8* work, const u8* filter) {
    const auto get_cfg = reinterpret_cast<FnGetCfg>(0x002A0FACu);
    const auto mem_alloc = reinterpret_cast<FnAlloc>(0x002C54F0u);
    const auto mem_free = reinterpret_cast<FnFree>(0x002C4360u);
    const auto calc_query = reinterpret_cast<FnCalcQuery>(0x003C97B8u);
    const auto get_stock_demon = reinterpret_cast<FnGetStockDemon>(0x002B0824u);
    const auto has_flag = reinterpret_cast<FnHasFlag>(0x0029EE4Cu);
    const auto get_ui_base = reinterpret_cast<FnGetUiBase>(0x002C0B94u);
    const auto calc_prep = reinterpret_cast<FnCalcPrep>(0x00269E28u);
    const auto calc_set_slot = reinterpret_cast<FnCalcSetSlot>(0x002629A8u);
    const auto calc_eval = reinterpret_cast<FnCalcEval>(0x002626FCu);

    const u8* calc_bytes = *reinterpret_cast<const u8* const*>(work);
    if (calc_bytes[0x118] != 0 || *reinterpret_cast<const s8*>(filter + 0x17) > 0) {
        *reinterpret_cast<u32*>(work + 0x5B0) = 0x7D0u;
    }

    u8* gwork = *reinterpret_cast<u8* volatile*>(0x0043DD68u);
    const u8* filter2 = get_cfg() + 0x1C;
    u16* buf = static_cast<u16*>(mem_alloc(0x100u, 0x100u, 0u, 0xA00u, 1u));
    const s32 count = calc_query(*reinterpret_cast<void**>(gwork), buf);

    s32 min_lv = 1;
    s32 max_lv = 0xB;
    compute_level_window(*reinterpret_cast<const s32*>(gwork + 0x9464), min_lv, max_lv);

    for (s32 i = 0; i < count; ++i) {
        if (*reinterpret_cast<u32*>(gwork + 0x5B4) >= *reinterpret_cast<u32*>(gwork + 0x5B0)) {
            break;
        }
        if (*reinterpret_cast<volatile u8*>(gwork + 0x9450) == 0) {
            break;
        }
        const u16 id1 = buf[i];
        u8* stock1 = get_stock_demon(id1);

        for (s32 j = i + 1; j < count; ++j) {
            if (*reinterpret_cast<u32*>(gwork + 0x5B4) >= *reinterpret_cast<u32*>(gwork + 0x5B0)) {
                break;
            }
            if (*reinterpret_cast<volatile u8*>(gwork + 0x9450) == 0) {
                break;
            }

            void* calc = *reinterpret_cast<void**>(gwork);
            calc_prep(calc);

            u32* entry = reinterpret_cast<u32*>(gwork + 0x1390 + (*reinterpret_cast<u32*>(gwork + 0x5B4) * 8u));
            if (stock1 != nullptr && has_flag(stock1, 0xAu) == 0 && has_flag(stock1, 2u) == 0) {
                calc_set_slot(calc, 0u, stock1 + 0x34);
                entry[0] = (entry[0] & ~0xC0000000u) | 0x40000000u;
            } else {
                u8* comp1 = get_ui_base() + 0xC170 + static_cast<u32>(id1) * 0x34u;
                if (*reinterpret_cast<const s8*>(filter2 + 0x17) > 0) {
                    const u16 lv1 = *reinterpret_cast<const u16*>(comp1);
                    if (static_cast<s32>(lv1) < min_lv || static_cast<s32>(lv1) > max_lv) {
                        continue;
                    }
                }
                calc_set_slot(calc, 0u, comp1 + 0x1C);
                entry[0] |= 0xC0000000u;
            }

            const u16 id2 = buf[j];
            u8* stock2 = get_stock_demon(id2);
            if (stock2 != nullptr && has_flag(stock2, 0xAu) == 0 && has_flag(stock2, 2u) == 0) {
                calc_set_slot(calc, 1u, stock2 + 0x34);
                entry[1] = (entry[1] & ~0x3u) | 1u;
            } else {
                u8* comp2 = get_ui_base() + 0xC170 + static_cast<u32>(id2) * 0x34u;
                if (*reinterpret_cast<const s8*>(filter2 + 0x17) > 0) {
                    const u16 lv2 = *reinterpret_cast<const u16*>(comp2);
                    if (static_cast<s32>(lv2) < min_lv || static_cast<s32>(lv2) > max_lv) {
                        continue;
                    }
                }
                calc_set_slot(calc, 1u, comp2 + 0x1C);
                entry[1] |= 3u;
            }

            if (calc_eval(calc, id1, id2, entry) != 0) {
                *reinterpret_cast<u32*>(gwork + 0x5B4) += 1u;
            }
        }

        *reinterpret_cast<u32*>(gwork + 0x5B8) += 1u;
    }

    mem_free(buf);
    while (*reinterpret_cast<volatile u32*>(work + 0x5BC) < 0x1Eu) {
        sleep_10ms();
    }
}

inline u32 secondary_comparator(u8 sort_key, bool asc) {
    switch (sort_key) {
    case 1:
        return asc ? 0x00207280u : 0x002E4ABCu;
    case 2:
        return asc ? 0x001D1C78u : 0x002C6E04u;
    case 0x31:
        return asc ? 0x00219624u : 0x002F2878u;
    case 3:
        return asc ? 0x001F643Cu : 0x002DCEACu;
    default:
        return 0u;
    }
}

} // namespace

extern "C" void h18_001de238_candidate(void* work_ptr) {
    u8* const work = static_cast<u8*>(work_ptr);

    const auto get_cfg = reinterpret_cast<FnGetCfg>(0x002A0FACu);
    const auto mem_zero = reinterpret_cast<FnZero>(0x002C4B30u);
    const auto qsort_fn = reinterpret_cast<FnQSort>(0x002B7F0Bu);
    const auto calc_reset = reinterpret_cast<FnCalcReset>(0x003C9180u);
    const auto script_notify = reinterpret_cast<FnScriptNotify>(0x002899C4u);
    const auto panel_update = reinterpret_cast<FnPanelUpdate>(0x0029FAE8u);
    const auto set_selected_demon = reinterpret_cast<FnSetSelectedDemon>(0x0029E19Cu);
    const auto refresh_ui = reinterpret_cast<FnRefreshUi>(0x0029D924u);

    while (*reinterpret_cast<volatile u8*>(work + 0x95E0) == 0) {
        const u8* const filter = get_cfg() + 0x1C;
        const u32 mode = *reinterpret_cast<const u32*>(work + 0x400);

        if ((mode != 5u && mode != 6u && mode != 2u) ||
            *reinterpret_cast<volatile u8*>(work + 0x9450) == 0) {
            sleep_10ms();
            continue;
        }

        u8* const calc = *reinterpret_cast<u8**>(work);
        calc_reset(calc);
        *reinterpret_cast<u32*>(work + 0x5B0) = 0x12Cu;

        configure_filters(work, calc, filter, mode);

        *reinterpret_cast<u32*>(work + 0x5B4) = 0u;
        *reinterpret_cast<u32*>(work + 0x6670) = 0u;
        mem_zero(work + 0x1390, 0x3E80u);
        *reinterpret_cast<u32*>(work + 0x5B8) = 0u;

        if (filter[0x13] == 0 || mode == 2u) {
            enumerate_branch_a(work);
        } else if (*reinterpret_cast<const s16*>(filter + 0x00) >= 0) {
            enumerate_branch_b(work, filter);
        } else {
            enumerate_branch_c(work, filter);
        }

        if (*reinterpret_cast<volatile u8*>(work + 0x9450) == 0) {
            sleep_10ms();
            continue;
        }

        u32 res_cnt = *reinterpret_cast<u32*>(work + 0x5B4);
        const u32 max_res = *reinterpret_cast<u32*>(work + 0x5B0);
        if (res_cnt > 0u && res_cnt < max_res) {
            if (mode == 2u) {
                res_cnt = compact_by_talk_level(work, res_cnt);
            }
            if (res_cnt > 0u && res_cnt < max_res) {
                if (mode == 2u) {
                    script_notify(0x461u, 0u, 1u);
                    qsort_fn(work + 0x1390, res_cnt, 8u, 0x002DCF34u);

                    u64* const results = reinterpret_cast<u64*>(work + 0x1390);
                    u64* const top3 = reinterpret_cast<u64*>(work + 0x9438);
                    u32 top_cnt = 0u;
                    for (u32 i = 0u; i < res_cnt; ++i) {
                        const u32* entry = reinterpret_cast<const u32*>(&results[i]);
                        if ((entry[1] & 0x0001FFFCu) == 0u && top_cnt == 0u) {
                            continue;
                        }
                        const u16 rid = extract_result_id(entry);
                        bool dup = false;
                        for (u32 k = 0u; k < top_cnt; ++k) {
                            if (extract_result_id(reinterpret_cast<const u32*>(&top3[k])) == rid) {
                                dup = true;
                                break;
                            }
                        }
                        if (!dup) {
                            script_notify(0x461u, 1u, 1u);
                            top3[top_cnt++] = results[i];
                            if (top_cnt >= 3u) {
                                break;
                            }
                        }
                    }
                } else if (*reinterpret_cast<const s8*>(filter + 0x17) > 0) {
                    res_cnt = compact_by_talk_level(work, res_cnt);
                    qsort_fn(work + 0x1390, res_cnt, 8u, 0x002DCF34u);
                } else {
                    qsort_fn(work + 0x1390, res_cnt, 8u, 0x002D0498u);
                }
            }
        }

        const u32 final_cnt = *reinterpret_cast<u32*>(work + 0x5B4);
        u16* const uniq = reinterpret_cast<u16*>(work + 0x6278);
        u32* const uniq_cnt_ptr = reinterpret_cast<u32*>(work + 0x6670);
        for (u32 i = 0u; i < final_cnt; ++i) {
            const u32* entry = reinterpret_cast<const u32*>(work + 0x1390 + i * 8u);
            const u16 rid = extract_result_id(entry);
            const u32 cur_ucnt = *uniq_cnt_ptr;
            bool found = false;
            for (u32 k = 0u; k < cur_ucnt; ++k) {
                if (uniq[k] == rid) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                uniq[cur_ucnt] = rid;
                *uniq_cnt_ptr = cur_ucnt + 1u;
            }
        }

        if (*reinterpret_cast<const s8*>(filter + 0x17) > 0 && *uniq_cnt_ptr > 0xAu) {
            *uniq_cnt_ptr = 0xAu;
        }

        const u32 ucnt = *uniq_cnt_ptr;
        panel_update(work + 0x61B0, ucnt, 0xAu, 1u, 1u, 1u);
        panel_update(work + 0x6214, ucnt, 1u, 4u, 1u, 1u);

        if (*reinterpret_cast<const u32*>(work + 0x400) != 2u) {
            set_selected_demon(*reinterpret_cast<const s16*>(work + 0x6278), 0u);
            refresh_ui(1u);
        }

        u8* const gwork = *reinterpret_cast<u8* volatile*>(0x0043DD68u);
        const u8* const cfg_s = get_cfg();
        const u8 sort_byte = (gwork[0x420] == 1u) ? cfg_s[0x12] : cfg_s[0x11];
        const bool asc = ((sort_byte >> 7) == 0u);
        const u32 cmp = secondary_comparator(static_cast<u8>(sort_byte & 0x7Fu), asc);
        if (cmp != 0u) {
            qsort_fn(gwork + 0x6278, *reinterpret_cast<const u32*>(gwork + 0x6670), 2u, cmp);
        }

        if (*reinterpret_cast<const u32*>(work + 0x400) == 5u &&
            *reinterpret_cast<volatile u8*>(work + 0x9450) != 0) {
            *reinterpret_cast<u32*>(work + 0x9460) =
                (*reinterpret_cast<const u32*>(work + 0x5B4) >= *reinterpret_cast<const u32*>(work + 0x5B0))
                    ? 0xCu
                    : 2u;
        }

        *reinterpret_cast<volatile u8*>(work + 0x9450) = 0u;
        sleep_10ms();
    }
}
