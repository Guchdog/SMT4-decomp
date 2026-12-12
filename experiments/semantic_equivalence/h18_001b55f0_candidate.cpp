#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

constexpr u32 kG_BtlMainWorkAddr = 0x00435D90u;
constexpr u32 kG_432FC8Addr = 0x00432FC8u;
constexpr u32 kG_434260Addr = 0x00434260u;
constexpr u32 kG_43427CAddr = 0x0043427Cu;
constexpr u32 kG_434290Addr = 0x00434290u;
constexpr u32 kG_4342C8Addr = 0x004342C8u;
constexpr u32 kG_435D18Addr = 0x00435D18u;
constexpr u32 kG_435D48Addr = 0x00435D48u;
constexpr u32 kG_4398D4Addr = 0x004398D4u;
constexpr u32 kG_439CA8Addr = 0x00439CA8u;
constexpr u32 kG_49F91CAddr = 0x0049F91Cu;

template <typename T>
inline T& global_ref(u32 addr) {
    return *reinterpret_cast<T*>(static_cast<std::uintptr_t>(addr));
}

struct BtlMainManager {
    u8* work;   // +0x00
    void* f4;   // +0x04
    void* f8;   // +0x08
};
static_assert(sizeof(BtlMainManager) == 0x0C);

struct BtlUnitEntry {
    u32 flags;          // +0x00
    u8 pad_04[0x04];
    s16 idx_08;         // +0x08
    u8 pad_0a[0xC4];
    u16 id_ce;          // +0xCE
    u8 pad_d0[0xE6];
    s16 val_1b6;        // +0x1B6
    u8 pad_1b8[0xD0];
};
static_assert(offsetof(BtlUnitEntry, id_ce) == 0xCE);
static_assert(offsetof(BtlUnitEntry, val_1b6) == 0x1B6);
static_assert(sizeof(BtlUnitEntry) == 0x288);

struct BtlSlot1E98 {
    u8 pad_00[0x50];
    u32 flags;          // +0x50
    u8 pad_54[0xC0];
};
static_assert(offsetof(BtlSlot1E98, flags) == 0x50);
static_assert(sizeof(BtlSlot1E98) == 0x114);

struct BtlEntry1FBC {
    s16 f0;
    s16 f2;
    u16 f4;
    u16 pad_06;
    s32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
};
static_assert(sizeof(BtlEntry1FBC) == 0x18);

struct BtlEntry1FE4 {
    u32 f0;
    s32 f4;
};
static_assert(sizeof(BtlEntry1FE4) == 0x08);

struct BtlEntry2318 {
    s32 f0;
    s32 f4;
    u8 pad_08[0x10];
    s32 f18;
};
static_assert(offsetof(BtlEntry2318, f18) == 0x18);
static_assert(sizeof(BtlEntry2318) == 0x1C);

struct BtlSubC8 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    u8 pad_18[0x18];
    f32 f30;
    f32 f34;
    u8 pad_38[0x3C];
};
static_assert(offsetof(BtlSubC8, f30) == 0x30);
static_assert(offsetof(BtlSubC8, f34) == 0x34);
static_assert(sizeof(BtlSubC8) == 0x74);

inline void set_next_state_if_work(s32 state) {
    auto* const work = global_ref<u8*>(kG_BtlMainWorkAddr);
    if (work != nullptr) {
        *reinterpret_cast<s32*>(work + 0x68) = state;
    }
}

inline s32 call_battle_002bf41c(void* p) {
    return reinterpret_cast<s32 (*)(void*)>(0x002BF41Cu)(p);
}

inline s32 call_engine_0027e964(void* work, s32 a1) {
    return reinterpret_cast<s32 (*)(void*, s32)>(0x0027E964u)(work, a1);
}

inline s32 call_script_0027e628(void* p) {
    return reinterpret_cast<s32 (*)(void*)>(0x0027E628u)(p);
}

inline s32 call_script_0027e668(void* p, s32 a1, s32 a2, s32 a3) {
    return reinterpret_cast<s32 (*)(void*, s32, s32, s32)>(0x0027E668u)(p, a1, a2, a3);
}

inline void* call_script_0027eb98(void* p) {
    return reinterpret_cast<void* (*)(void*)>(0x0027EB98u)(p);
}

inline void call_script_002b8b78(s32 id) {
    reinterpret_cast<void (*)(s32)>(0x002B8B78u)(id);
}

inline s32 call_battle_002931cc(s32 id) {
    return reinterpret_cast<s32 (*)(s32)>(0x002931CCu)(id);
}

inline void call_engine_002c4b30(void* dst, u32 size) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(dst, size);
}

inline void call_script_002971e4(void* p, s32 a1) {
    reinterpret_cast<void (*)(void*, s32)>(0x002971E4u)(p, a1);
}

inline s32 call_script_0019dfbc(void* p) {
    return reinterpret_cast<s32 (*)(void*)>(0x0019DFBCu)(p);
}

inline void call_script_0027de00() {
    reinterpret_cast<void (*)()>(0x0027DE00u)();
}

inline void call_asd_seq_002c59b8(s32 a0, void* a1, s32 a2) {
    reinterpret_cast<void (*)(s32, void*, s32)>(0x002C59B8u)(a0, a1, a2);
}

inline void call_engine_0033631c(void* work, s32 a1) {
    reinterpret_cast<void (*)(void*, s32)>(0x0033631Cu)(work, a1);
}

inline void call_flow_branch_condition(s32 cond) {
    reinterpret_cast<void (*)(s32)>(0x001FC644u)(cond);
}

__attribute__((always_inline)) inline bool check_439ca8_ready() {
    void* const p = global_ref<void*>(kG_439CA8Addr);
    if (reinterpret_cast<s32 (*)(void*)>(0x003AEC7Cu)(p) == 0) {
        return false;
    }
    if (reinterpret_cast<s32 (*)(void*)>(0x0027E5C0u)(p) == 0) {
        return false;
    }
    if (reinterpret_cast<s32 (*)(void*)>(0x003AED28u)(p) == 0) {
        return false;
    }
    if (reinterpret_cast<s32 (*)(void*)>(0x0027E584u)(p) == 0) {
        return false;
    }
    if (reinterpret_cast<s32 (*)(void*)>(0x003AF25Cu)(p) == 0) {
        return false;
    }
    return true;
}

__attribute__((always_inline)) inline void transition_by_tbb_or_fallback(u8* work) {
    if (call_engine_0027e964(work, 1) >= 0 &&
        (*reinterpret_cast<u32*>(work + 0x44A0) & 2u) == 0) {
        const s32 idx = call_engine_0027e964(work, 1);
        const auto* const units = *reinterpret_cast<const BtlUnitEntry* const*>(work + 0x1FC0);
        const u16 id_ce = units[idx].id_ce;
        void* const tbb = *reinterpret_cast<void**>(work + 0x224C);
        if (tbb != nullptr) {
            void* const sub = reinterpret_cast<void* (*)(void*, s32)>(0x002AC2F4u)(tbb, 0);
            const u8* const payload = reinterpret_cast<const u8* (*)(void*)>(0x002C0E9Cu)(sub);
            const s32 rows = reinterpret_cast<s32 (*)(void*)>(0x002C0E4Cu)(sub);
            for (s32 i = 0; i < rows; ++i) {
                const u8* const row = payload + i * 12;
                if (*reinterpret_cast<const u16*>(row) == id_ce) {
                    if (row != nullptr) {
                        set_next_state_if_work(6);
                        return;
                    }
                }
            }
        }
    }
    set_next_state_if_work(7);
}

__attribute__((always_inline)) inline void cleanup_manager_handles() {
    auto& mgr = global_ref<BtlMainManager>(kG_BtlMainWorkAddr);
    if (mgr.f4 != nullptr) {
        void* const r = reinterpret_cast<void* (*)(void*)>(0x002A8A08u)(mgr.f4);
        reinterpret_cast<void (*)(void*, void*, u32)>(0x002BCF58u)(r, mgr.f4, 0x97E8u);
    }
    if (mgr.f8 != nullptr) {
        void* const r = reinterpret_cast<void* (*)(void*)>(0x00282E54u)(mgr.f8);
        reinterpret_cast<void (*)(void*, void*, u32)>(0x002C5FF4u)(r, mgr.f8, 0x104Au);
    }
}

inline s32 finish_exit_sequence() {
    reinterpret_cast<void (*)()>(0x002C5834u)();
    return -1;
}

__attribute__((always_inline)) inline s32 handle_exit_state(u8* work) {
    const u8 sub_f7 = work[0xF7];
    bool skip_289924 = false;
    if (sub_f7 == 1) {
        if (*reinterpret_cast<s32*>(work + 0x88) == 1) {
            auto* const p_4a4c = reinterpret_cast<s32*>(work + 0x4A4C);
            const s32 v = *p_4a4c;
            if (v == 1) {
                void* const p_4a44 = *reinterpret_cast<void**>(work + 0x4A44);
                if (p_4a44 == nullptr) {
                    return 0;
                }
                u8* const proc = reinterpret_cast<u8* (*)(void*, s32)>(0x002972F8u)(p_4a44, 0);
                *reinterpret_cast<u8**>(work + 0x4A48) = proc;
                *reinterpret_cast<u32*>(proc + 0x108) = 1u;
                call_script_002971e4(*reinterpret_cast<void**>(work + 0x4A48), 0);
                *p_4a4c = v + 1;
                return 0;
            } else if (v == 2) {
                if (call_script_0019dfbc(*reinterpret_cast<void**>(work + 0x4A48)) != 2) {
                    return 0;
                }
                skip_289924 = true;
            } else {
                return 0;
            }
        }
    } else if (sub_f7 == 4) {
        if (*reinterpret_cast<s32*>(work + 0x88) != 2) {
            skip_289924 = true;
        }
    }

    if (!skip_289924) {
        if (reinterpret_cast<s32 (*)()>(0x00289924u)() == 0) {
            return 0;
        }
    }

    reinterpret_cast<void (*)()>(0x0027DE14u)();
    if ((*reinterpret_cast<u32*>(work + 0xE4) & 2u) == 0) {
        reinterpret_cast<void (*)(s32)>(0x0029C650u)(0xF);
    }

    auto* const p_44a0 = reinterpret_cast<u32*>(work + 0x44A0);
    auto* const p_44a4 = reinterpret_cast<u32*>(work + 0x44A4);
    auto* const p_44a8 = reinterpret_cast<u32*>(work + 0x44A8);

    if ((*p_44a0 & 0x40000u) != 0) {
        cleanup_manager_handles();
    }
    if ((*p_44a4 & 4u) != 0 && *reinterpret_cast<s32*>(work + 0x88) == 2) {
        cleanup_manager_handles();
    }

    reinterpret_cast<void (*)(void*)>(0x003389C4u)(work);

    if ((*p_44a0 & 0x40000u) != 0 &&
        (*reinterpret_cast<s32*>(work + 0x88) == 2 || *reinterpret_cast<s32*>(work + 0x88) == 4)) {
        *reinterpret_cast<s32*>(work + 0x88) = 0xD;
    } else if (*reinterpret_cast<s32*>(work + 0x88) == 3) {
        call_script_0027de00();
    }

    if ((*p_44a4 & 4u) != 0 && *reinterpret_cast<s32*>(work + 0x88) == 2) {
        *reinterpret_cast<s32*>(work + 0x88) = 0xE;
    } else if (*reinterpret_cast<s32*>(work + 0x88) == 4) {
        call_script_0027de00();
    }

    if ((*p_44a8 & 2u) == 0) {
        const s32 s88 = *reinterpret_cast<s32*>(work + 0x88);
        bool call_dd94 = true;
        s32 arg_dd94 = 0;
        if (s88 == 2) {
            arg_dd94 = ((*p_44a0 & 0x80000000u) != 0 || (*p_44a4 & 1u) != 0) ? 5 : 1;
        } else if (s88 == 4) {
            arg_dd94 = 2;
        } else if (s88 == 5) {
            arg_dd94 = 3;
        } else if (s88 == 0xD) {
            arg_dd94 = 4;
        } else if (s88 == 0xE) {
            arg_dd94 = 6;
        } else {
            call_dd94 = false;
        }
        if (call_dd94) {
            reinterpret_cast<void (*)(s32)>(0x0027DD94u)(arg_dd94);
        }
    }

    if ((*p_44a8 & 2u) != 0) {
        if (*reinterpret_cast<s32*>(work + 0x88) == 2 &&
            *reinterpret_cast<s32*>(work + 0x4978) == 1) {
            cleanup_manager_handles();
        }
        reinterpret_cast<void (*)(s32, s32)>(0x002A0678u)(0, 0xA);
        reinterpret_cast<void (*)(s32, s32)>(0x002A0678u)(1, 0xA);
        return finish_exit_sequence();
    }

    reinterpret_cast<void (*)()>(0x00208A84u)();
    const s32 s88 = *reinterpret_cast<s32*>(work + 0x88);
    if (s88 == 2) {
        const s32 v = *reinterpret_cast<s32*>(work + 0x4978);
        if (v == 1) {
            call_script_0027de00();
            reinterpret_cast<void (*)()>(0x002FAF4Cu)();
        } else if (v == 0) {
            call_script_0027de00();
            reinterpret_cast<void (*)()>(0x002C59A8u)();
        }
        return finish_exit_sequence();
    }
    if (s88 == 0xE) {
        u8* const p = global_ref<u8*>(kG_432FC8Addr);
        if (reinterpret_cast<s32 (*)(void*)>(0x00394628u)(p + 0xA8) == 0) {
            reinterpret_cast<void (*)(void*)>(0x00394724u)(p + 0xA8);
        }
        return finish_exit_sequence();
    }

    if (reinterpret_cast<s32 (*)()>(0x002F3470u)() != 0) {
        reinterpret_cast<void (*)()>(0x0027DDB0u)();
    } else if (reinterpret_cast<s32 (*)()>(0x0028753Cu)() != 0) {
        u32 tmp = *reinterpret_cast<u32*>(
            static_cast<std::uintptr_t>(kG_49F91CAddr) + 0x2FCu) - 0xC8u;
        call_asd_seq_002c59b8(0xE, &tmp, 4);
    } else if (reinterpret_cast<s32 (*)()>(0x00207F84u)() != 0) {
        if (reinterpret_cast<s32 (*)()>(0x00287A68u)() != 0) {
            reinterpret_cast<void (*)()>(0x002FAF4Cu)();
        } else {
            call_asd_seq_002c59b8(8, nullptr, 0);
        }
    } else if (reinterpret_cast<s32 (*)()>(0x0028756Cu)() != 0) {
        if (reinterpret_cast<s32 (*)()>(0x00287A68u)() != 0) {
            reinterpret_cast<void (*)()>(0x002FAF4Cu)();
        } else {
            call_asd_seq_002c59b8(6, nullptr, 0);
        }
    } else if (reinterpret_cast<s32 (*)()>(0x001C05F4u)() != 0) {
        reinterpret_cast<void (*)()>(0x0021F410u)();
    }
    return finish_exit_sequence();
}

} // namespace

extern "C" s32 h18_001b55f0_candidate(void* task_ctx) {
    (void)task_ctx;
    u8* const work = global_ref<u8*>(kG_BtlMainWorkAddr);
    const u32 state = *reinterpret_cast<const u32*>(work + 0x64);

    switch (state) {
    case 0: {
        const u16 flags = *reinterpret_cast<const u16*>(work + 0x49FC);
        if ((flags & 1u) != 0 && work != nullptr) {
            *reinterpret_cast<s32*>(work + 0x68) = 2;
        }
        break;
    }
    case 1: {
        const u16 flags = *reinterpret_cast<const u16*>(work + 0x49FC);
        if ((flags & 1u) != 0 &&
            call_battle_002bf41c(*reinterpret_cast<void**>(work + 0x5C)) == 0) {
            set_next_state_if_work(2);
        }
        break;
    }
    case 2: {
        const s32 sub = *reinterpret_cast<const s32*>(work + 0x78);
        if (sub == 0) {
            if (reinterpret_cast<s32 (*)(void*)>(0x003AF4C4u)(
                    global_ref<void*>(kG_439CA8Addr)) != 0 &&
                reinterpret_cast<s32 (*)()>(0x0039493Cu)() != 0 &&
                *reinterpret_cast<const s32*>(work + 0x2250) != 0) {
                reinterpret_cast<void (*)(void*)>(0x0027E9D0u)(
                    global_ref<void*>(kG_4398D4Addr));
                *reinterpret_cast<s32*>(work + 0x78) = 1;
            }
        } else if (sub == 1) {
            const u8* const p = global_ref<const u8*>(kG_4398D4Addr);
            if (*reinterpret_cast<const s32*>(p + 0x80) == 4 && work != nullptr) {
                *reinterpret_cast<s32*>(work + 0x68) = 4;
            }
        }
        break;
    }
    case 3: {
        const u8* const p = global_ref<const u8*>(kG_4398D4Addr);
        if (*reinterpret_cast<const s32*>(p + 0x80) == 4 && work != nullptr) {
            *reinterpret_cast<s32*>(work + 0x68) = 4;
        }
        break;
    }
    case 4: {
        if (reinterpret_cast<s32 (*)(void*)>(0x002C854Cu)(work) != 0) {
            if (work[0x14C] == 1) {
                set_next_state_if_work(5);
            } else {
                transition_by_tbb_or_fallback(work);
            }
        }
        break;
    }
    case 5: {
        if (reinterpret_cast<s32 (*)(void*, s32)>(0x0027E92Cu)(
                global_ref<void*>(kG_434290Addr), 0) == 0) {
            auto* const arr = *reinterpret_cast<BtlSlot1E98**>(work + 0x1E98);
            for (s32 i = 4; i < 0x36; ++i) {
                BtlSlot1E98* const elem = arr + i;
                if (elem != nullptr) {
                    const u32 f = elem->flags;
                    if ((f & 1u) != 0 && (f & 2u) != 0) {
                        reinterpret_cast<void (*)(void*, u32)>(0x0027E854u)(elem, f);
                    }
                }
            }
        }
        transition_by_tbb_or_fallback(work);
        break;
    }
    case 6: {
        if (*reinterpret_cast<const s32*>(work + 0x70) == 0x1E &&
            call_engine_0027e964(work, 1) >= 0 &&
            (*reinterpret_cast<const u32*>(work + 0x44A0) & 2u) == 0) {
            const s32 arg1 = (work[0x14C] == 1) ? 3 : 0;
            call_script_002971e4(*reinterpret_cast<void**>(work + 0x2254), arg1);
            call_script_002b8b78(0x90);
        }
        if (*reinterpret_cast<const s32*>(work + 0x70) > 0x1E &&
            call_engine_0027e964(work, 1) >= 0 &&
            (*reinterpret_cast<const u32*>(work + 0x44A0) & 2u) == 0 &&
            call_script_0019dfbc(*reinterpret_cast<void**>(work + 0x2254)) == 2) {
            if (call_script_0027e668(global_ref<void*>(kG_435D48Addr), 0, -1, 0) == 0) {
                const u8* const w = global_ref<const u8*>(kG_BtlMainWorkAddr);
                const u32 flags = *reinterpret_cast<const u32*>(w + 0x44A0);
                const s32 r = reinterpret_cast<s32 (*)(s32)>(0x002C0BA8u)(0x525);
                if ((flags & 0x1004u) != 0) {
                    if (r != 0) {
                        call_script_002b8b78(0xE4);
                    } else {
                        call_script_002b8b78(call_battle_002931cc(0x10) != 0 ? 0xB3 : 0xB4);
                    }
                } else {
                    if (r != 0) {
                        call_script_002b8b78(0xE5);
                    } else if (call_battle_002931cc(0x10) != 0) {
                        call_script_002b8b78(call_battle_002931cc(0x7F) != 0 ? 0x35 : 0xAC);
                    } else {
                        call_script_002b8b78(call_battle_002931cc(0x7F) != 0 ? 0x37 : 0xAD);
                    }
                }
            }
            set_next_state_if_work(7);
        }
        break;
    }
    case 7: {
        void* const p = global_ref<void*>(kG_435D48Addr);
        if (call_script_0027e628(p) == 0) {
            if (call_script_0027e668(p, 0, -1, 0) != 0) {
                reinterpret_cast<void (*)(void*)>(0x0027E5FCu)(p);
            }
            set_next_state_if_work(8);
        }
        break;
    }
    case 8: {
        if (call_script_0027e628(global_ref<void*>(kG_435D48Addr)) == 0 &&
            check_439ca8_ready()) {
            const u32 sub = *reinterpret_cast<const u32*>(work + 0x88);
            if (sub == 8) {
                set_next_state_if_work(0x0C);
            } else if (sub == 1 || sub == 3 || (sub >= 9 && sub <= 14)) {
                set_next_state_if_work(0x13);
            } else if ((*reinterpret_cast<const u32*>(work + 0x7C) & 1u) != 0) {
                set_next_state_if_work(9);
            } else {
                set_next_state_if_work(0x0A);
            }
        }
        break;
    }
    case 9: {
        if (work != nullptr) {
            *reinterpret_cast<s32*>(work + 0x68) = 0x0A;
        }
        break;
    }
    case 10: {
        auto* const p_44a0 = reinterpret_cast<u32*>(work + 0x44A0);
        if ((*p_44a0 & 4u) == 0) {
            if (reinterpret_cast<s32 (*)(void*)>(0x003AED5Cu)(
                    global_ref<void*>(kG_439CA8Addr)) == 0) {
                break;
            }
        } else if ((*p_44a0 & 0x10u) != 0) {
            if (*reinterpret_cast<const s32*>(work + 0x70) < 2) {
                break;
            }
        }
        set_next_state_if_work(0x0B);
        const u32 updated = (*p_44a0) & ~0x10000u;
        *p_44a0 = updated;
        if ((updated & 0x8000u) != 0) {
            const auto* const units =
                *reinterpret_cast<const BtlUnitEntry* const*>(work + 0x1FC0);
            auto* const arr_1e98 = *reinterpret_cast<BtlSlot1E98**>(work + 0x1E98);
            for (s32 i = 0; i < 4; ++i) {
                const BtlUnitEntry& u = units[i];
                if ((u.flags & 1u) != 0 && (u.flags & 0x40u) == 0 && u.idx_08 >= 0) {
                    const s32 sp0 = (u.val_1b6 == 0) ? -1 : static_cast<s32>(u.val_1b6);
                    const s32 i5 = i * 5;
                    BtlSlot1E98* const target = arr_1e98 + u.idx_08;
                    reinterpret_cast<void (*)(
                        s32, s32, void*, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32)>(
                        0x0027E1A0u)(0, 0, target, 0, sp0, -1, -1, 0, i5, i5, 9, 1, 0);
                }
            }
        }
        break;
    }
    case 11: {
        if (call_script_0027e628(global_ref<void*>(kG_435D48Addr)) == 0) {
            set_next_state_if_work(0x0C);
        }
        break;
    }
    case 12: {
        if (work != nullptr) {
            *reinterpret_cast<s32*>(work + 0x68) = 0x0D;
        }
        break;
    }
    case 13: {
        if (*reinterpret_cast<const s32*>(work + 0x88) == 8) {
            const u32 idx = *reinterpret_cast<const u32*>(work + 0x84);
            void* const ptr = *reinterpret_cast<void* const*>(work + idx * 4 + 0x0C);
            if (call_battle_002bf41c(ptr) == 0) {
                set_next_state_if_work(8);
                break;
            }
        }
        {
            const u32 idx = *reinterpret_cast<const u32*>(work + 0x84);
            void* const ptr = *reinterpret_cast<void* const*>(work + idx * 4 + 0x0C);
            if (call_battle_002bf41c(ptr) == 0) {
                set_next_state_if_work(0x0F);
                break;
            }
        }
        const s8 val = *reinterpret_cast<const s8*>(
            static_cast<const u8*>(
                call_script_0027eb98(global_ref<void*>(kG_43427CAddr))) +
            4);
        if (val > 0x20 && val != 0x21) {
            set_next_state_if_work(0x0F);
        }
        if (val == 1) {
            const auto* const p = static_cast<const u32*>(
                call_script_0027eb98(global_ref<void*>(kG_43427CAddr)));
            if (p == nullptr || ((*p & 0x80u) == 0 && (*p & 0x1000u) == 0)) {
                break;
            }
        }
        {
            const auto* const p2 = static_cast<const u32*>(
                call_script_0027eb98(global_ref<void*>(kG_43427CAddr)));
            if (p2 != nullptr && ((*p2 & 0x80u) != 0 || (*p2 & 0x1000u) != 0)) {
                break;
            }
        }
        if (val == 2) {
            reinterpret_cast<void (*)(void*)>(0x003358E0u)(global_ref<void*>(kG_434260Addr));
        }
        break;
    }
    case 15: {
        if (*reinterpret_cast<const s32*>(work + 0x70) >= 0 && check_439ca8_ready()) {
            if (reinterpret_cast<s32 (*)(void*)>(0x0027E108u)(work) != 0) {
                set_next_state_if_work(0x10);
                break;
            }
            const u32 sub = *reinterpret_cast<const u32*>(work + 0x88);
            if (sub == 0) {
                set_next_state_if_work(0x10);
            } else if (sub == 6) {
                set_next_state_if_work(0x12);
            } else if (sub != 8) {
                set_next_state_if_work(0x13);
            }
        }
        break;
    }
    case 17: {
        if (reinterpret_cast<s32 (*)(void*)>(0x003AF15Cu)(
                global_ref<void*>(kG_439CA8Addr)) != 0) {
            set_next_state_if_work(8);
        }
        break;
    }
    case 18: {
        auto* const p_44a0 = reinterpret_cast<u32*>(work + 0x44A0);
        if ((*p_44a0 & 0x800000u) != 0) {
            bool use_state_3 = false;
            if (*reinterpret_cast<const s32*>(work + 0xC0) < 0) {
                const s8 e7 = *reinterpret_cast<const s8*>(work + 0xE7);
                if (e7 > 0) {
                    const s8 e8 = *reinterpret_cast<const s8*>(work + 0xE8);
                    if (e8 > 0) {
                        const u8* const p = global_ref<const u8*>(kG_4398D4Addr);
                        if (*reinterpret_cast<const s32*>(p + 0x84) != static_cast<s32>(e7) ||
                            *reinterpret_cast<const s32*>(p + 0x88) != static_cast<s32>(e8)) {
                            use_state_3 = true;
                        }
                    }
                }
            }
            if (work != nullptr) {
                *reinterpret_cast<s32*>(work + 0x68) = use_state_3 ? 3 : 4;
            }
            *p_44a0 &= ~0x800000u;
            break;
        }

        for (s32 i = 0; i < 4; ++i) {
            if (call_battle_002bf41c(*reinterpret_cast<void* const*>(work + i * 4 + 0x0C)) != 0) {
                goto epilogue;
            }
        }

        {
            void* const p_ca8 = global_ref<void*>(kG_439CA8Addr);
            reinterpret_cast<void (*)(void*)>(0x003AF3E4u)(p_ca8);
            reinterpret_cast<void (*)(void*)>(0x003AE5ECu)(p_ca8);

            auto** const p_1e88 = reinterpret_cast<void**>(work + 0x1E88);
            if (*p_1e88 != nullptr) {
                reinterpret_cast<void (*)(void*)>(0x002C4360u)(*p_1e88);
                *p_1e88 = nullptr;
            }

            auto* const arr_1fbc = *reinterpret_cast<BtlEntry1FBC**>(work + 0x1FBC);
            if (arr_1fbc != nullptr) {
                for (s32 i = 0; i < 0x32; ++i) {
                    arr_1fbc[i].f0 = -1;
                    arr_1fbc[i].f2 = -1;
                    arr_1fbc[i].f4 = 0u;
                    arr_1fbc[i].f8 = -1;
                    arr_1fbc[i].fC = 0.0f;
                    arr_1fbc[i].f10 = 0.0f;
                    arr_1fbc[i].f14 = 0.0f;
                }
            }

            auto* const arr_1fe4 = reinterpret_cast<BtlEntry1FE4*>(work + 0x1FE4);
            for (s32 i = 0; i < 0x2A; ++i) {
                arr_1fe4[i].f0 = 0u;
                arr_1fe4[i].f4 = -1;
            }

            call_engine_002c4b30(work + 0x21DC, 0x54u);
            call_engine_002c4b30(work + 0x1074, 0xE10u);
            reinterpret_cast<void (*)(void*)>(0x002A84BCu)(work + 0x1E8C);

            auto* const arr_2318 = reinterpret_cast<BtlEntry2318*>(work + 0x2318);
            for (s32 i = 0; i < 0x6D; ++i) {
                arr_2318[i].f0 = -1;
                arr_2318[i].f4 = -1;
                arr_2318[i].f18 = -1;
            }

            auto** const arr_2134 = reinterpret_cast<void**>(work + 0x2134);
            for (s32 i = 0; i < 0x2A; ++i) {
                if (arr_2134[i] != nullptr) {
                    reinterpret_cast<void (*)(void*)>(0x00295208u)(arr_2134[i]);
                    arr_2134[i] = nullptr;
                }
            }

            void* const p_d18 = global_ref<void*>(kG_435D18Addr);
            reinterpret_cast<void (*)(void*)>(0x003DD14Cu)(p_d18);
            reinterpret_cast<void (*)(void*)>(0x0027E094u)(p_d18);
            reinterpret_cast<void (*)(void*)>(0x0027E00Cu)(p_d18);
            reinterpret_cast<void (*)(void*)>(0x003DAA74u)(p_d18);

            void* const p_2c8 = global_ref<void*>(kG_4342C8Addr);
            reinterpret_cast<void (*)(void*)>(0x003D6120u)(p_2c8);
            reinterpret_cast<void (*)(void*)>(0x003D6610u)(p_2c8);

            *p_44a0 &= ~(0x1000u | 0x158u | 0x4000000u);
            if (reinterpret_cast<s32 (*)()>(0x00295E74u)() != 0) {
                reinterpret_cast<void (*)(s32)>(0x00295E48u)(1);
            }

            work[0x1E9D] = 0;
            work[0x14C] = 0;
            auto* const sub_c8 = reinterpret_cast<BtlSubC8*>(work + 0xC8);
            call_engine_002c4b30(sub_c8, sizeof(BtlSubC8));
            sub_c8->f0 = 0u;
            sub_c8->f4 = 0u;
            sub_c8->f8 = 0u;
            sub_c8->fC = 0u;
            sub_c8->f10 = 0u;
            sub_c8->f14 = 0u;
            sub_c8->f30 = 1.0f;
            sub_c8->f34 = 1.0f;

            reinterpret_cast<void (*)(void*, void*, s32)>(0x0027DE94u)(work, sub_c8, 0);
            reinterpret_cast<void (*)(void*, s32)>(0x00338F30u)(work, 1);
            if ((*reinterpret_cast<const u32*>(work + 0xE4) & 8u) == 0) {
                reinterpret_cast<void (*)(s32, s32)>(0x0027DE38u)(3, 1);
            }

            u8* const vm = static_cast<u8*>(
                call_script_0027eb98(global_ref<void*>(kG_43427CAddr)));
            if (vm != nullptr) {
                u8* const p28 = *reinterpret_cast<u8**>(vm + 0x28);
                if (p28 != nullptr) {
                    *reinterpret_cast<u16*>(p28 + 0x14C) = 0u;
                    *reinterpret_cast<u16*>(p28 + 0x14E) = 0u;
                    u8* const p20 = *reinterpret_cast<u8**>(vm + 0x20);
                    *reinterpret_cast<u32*>(p20 + 0xC0) = 0u;
                    *reinterpret_cast<u32*>(vm + 0xF18) = 0u;
                }
            }

            reinterpret_cast<void (*)(void*)>(0x00219718u)(work);
            *p_44a0 |= 0x800000u;
        }
        break;
    }
    case 19: {
        if (call_script_0027e628(global_ref<void*>(kG_435D48Addr)) == 0) {
            if (*reinterpret_cast<const s32*>(work + 0x88) != 3 ||
                reinterpret_cast<s32 (*)()>(0x002A0F88u)() != 0) {
                set_next_state_if_work(0x14);
            }
        }
        break;
    }
    case 20: {
        if (call_battle_002bf41c(*reinterpret_cast<void**>(work + 0x2C)) == 0) {
            set_next_state_if_work(0x15);
        }
        break;
    }
    case 21: {
        if (reinterpret_cast<s32 (*)()>(0x002D1C34u)() != 0 &&
            call_battle_002bf41c(*reinterpret_cast<void**>(work + 0x04)) == 0) {
            set_next_state_if_work(0x16);
        }
        break;
    }
    case 22: {
        if (handle_exit_state(work) < 0) {
            return -1;
        }
        break;
    }
    case 23: {
        if (call_battle_002bf41c(*reinterpret_cast<void**>(work + 0x5C)) == 0) {
            set_next_state_if_work(0x0C);
        }
        break;
    }
    case 24: {
        if (call_battle_002bf41c(*reinterpret_cast<void**>(work + 0x58)) == 0) {
            set_next_state_if_work(0x0C);
        }
        break;
    }
    default:
        break;
    }

epilogue:
    s32 t70 = *reinterpret_cast<s32*>(work + 0x70);
    if (t70 < 0xFFFF) {
        *reinterpret_cast<s32*>(work + 0x70) = t70 + 1;
    }
    *reinterpret_cast<s32*>(work + 0x74) += 1;
    const s32 next_state = *reinterpret_cast<const s32*>(work + 0x68);
    if (next_state >= 0) {
        call_flow_branch_condition(next_state);
    }
    call_engine_0033631c(work, 0);
    call_engine_0033631c(work, 1);
    return 0;
}
