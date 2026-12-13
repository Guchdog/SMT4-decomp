#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

constexpr u32 kGlobalMapEnemyWorkPtrAddr = 0x00447600u;
constexpr u32 kGlobalViewPlayerPtrAddr = 0x00447E88u;
constexpr u32 kGlobalFieldState91CAddr = 0x0049F91Cu;
constexpr u32 kGlobalFieldStateB1CAddr = 0x0049FB1Cu;
constexpr u32 kGlobalSpawnParamTableAddr = 0x00448CA8u;
constexpr u32 kGlobalEnemySpawnMapAddr = 0x00447620u;

struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
};
static_assert(sizeof(Vec3f) == 12);

template <typename T>
inline T read_at(const void* base, std::size_t offset) {
    return *reinterpret_cast<const T*>(static_cast<const u8*>(base) + offset);
}

template <typename T>
inline void write_at(void* base, std::size_t offset, T value) {
    *reinterpret_cast<T*>(static_cast<u8*>(base) + offset) = value;
}

inline u8* ptr_at(void* base, std::size_t offset) {
    return static_cast<u8*>(base) + offset;
}

inline const u8* cptr_at(const void* base, std::size_t offset) {
    return static_cast<const u8*>(base) + offset;
}

inline u8* read_global_ptr(u32 addr) {
    return *reinterpret_cast<u8* const*>(static_cast<std::uintptr_t>(addr));
}

template <typename T>
inline T read_global_at(u32 base_addr, std::size_t offset) {
    return *reinterpret_cast<const T*>(static_cast<std::uintptr_t>(base_addr) + offset);
}

inline Vec3f read_vec3(const void* base, std::size_t offset) {
    return read_at<Vec3f>(base, offset);
}

inline void write_vec3(void* base, std::size_t offset, const Vec3f& v) {
    write_at<Vec3f>(base, offset, v);
}

// External callee wrappers (pinned VAs, all ARM)
inline void script_vm_func_00152af8(void* obj) {
    reinterpret_cast<void (*)(void*)>(0x00152AF8u)(obj);
}

inline u32 camp_func_00253634(s32 a0, s32 a1, u32 a2) {
    return reinterpret_cast<u32 (*)(s32, s32, u32)>(0x00253634u)(a0, a1, a2);
}

inline void engine_func_00253814(Vec3f pos) {
    reinterpret_cast<void (*)(Vec3f)>(0x00253814u)(pos);
}

inline f32 engine_func_0025382c(f32 cur, f32 target, f32 step) {
    return reinterpret_cast<f32 (*)(f32, f32, f32)>(0x0025382Cu)(cur, target, step);
}

inline s32 engine_func_0025387c(const Vec3f* in_pos, Vec3f* out_pos, u32 flag) {
    return reinterpret_cast<s32 (*)(const Vec3f*, Vec3f*, u32)>(0x0025387Cu)(
        in_pos, out_pos, flag);
}

inline void engine_func_00253aa0(u8* entry, u32 mode) {
    reinterpret_cast<void (*)(u8*, u32)>(0x00253AA0u)(entry, mode);
}

inline s32 engine_func_00253ba8(u8* entry) {
    return reinterpret_cast<s32 (*)(u8*)>(0x00253BA8u)(entry);
}

inline s32 engine_func_00253de0(u8* entry) {
    return reinterpret_cast<s32 (*)(u8*)>(0x00253DE0u)(entry);
}

inline void engine_func_00253eb0(const u8* entry) {
    reinterpret_cast<void (*)(const u8*)>(0x00253EB0u)(entry);
}

inline s32 engine_func_00256790(u32 spawn_idx) {
    return reinterpret_cast<s32 (*)(u32)>(0x00256790u)(spawn_idx);
}

inline s32 engine_func_0025b6e8(const Vec3f* p0, const Vec3f* p1, Vec3f* out) {
    return reinterpret_cast<s32 (*)(const Vec3f*, const Vec3f*, Vec3f*)>(0x0025B6E8u)(
        p0, p1, out);
}

inline void engine_func_0025c064(void* obj, Vec3f pos) {
    reinterpret_cast<void (*)(void*, Vec3f)>(0x0025C064u)(obj, pos);
}

inline u32 camp_func_0025c294() {
    return reinterpret_cast<u32 (*)()>(0x0025C294u)();
}

inline f32 script_vm_func_0027f150(f32 a, f32 b) {
    return reinterpret_cast<f32 (*)(f32, f32)>(0x0027F150u)(a, b);
}

inline f32 ui_func_002820a4(f32 y, f32 x) {
    return reinterpret_cast<f32 (*)(f32, f32)>(0x002820A4u)(y, x);
}

inline f32 script_vm_func_00282600(f32 radians) {
    return reinterpret_cast<f32 (*)(f32)>(0x00282600u)(radians);
}

inline f32 script_vm_func_0028277c(f32 radians) {
    return reinterpret_cast<f32 (*)(f32)>(0x0028277Cu)(radians);
}

inline void* engine_func_0028549c(void* obj, u32 a1) {
    return reinterpret_cast<void* (*)(void*, u32)>(0x0028549Cu)(obj, a1);
}

inline void script_vm_func_00287c44(s32 a, s32 b, s32 c) {
    reinterpret_cast<void (*)(s32, s32, s32)>(0x00287C44u)(a, b, c);
}

inline f32 script_vm_func_00287ce0(
    Vec3f a, f32 heading, Vec3f b) {
    return reinterpret_cast<f32 (*)(Vec3f, f32, Vec3f)>(0x00287CE0u)(a, heading, b);
}

inline f32 engine_func_00287d54(Vec3f a, Vec3f b) {
    return reinterpret_cast<f32 (*)(Vec3f, Vec3f)>(0x00287D54u)(a, b);
}

inline f32 script_vm_func_00287d74(f32 a, f32 b) {
    return reinterpret_cast<f32 (*)(f32, f32)>(0x00287D74u)(a, b);
}

inline f32 script_vm_func_00287e4c(Vec3f a, Vec3f b) {
    return reinterpret_cast<f32 (*)(Vec3f, Vec3f)>(0x00287E4Cu)(a, b);
}

inline void engine_func_002a06c8(void* model, u32 mode) {
    reinterpret_cast<void (*)(void*, u32)>(0x002A06C8u)(model, mode);
}

inline void script_vm_func_002a7aa0(void* model) {
    reinterpret_cast<void (*)(void*)>(0x002A7AA0u)(model);
}

inline const u8* battle_func_002b087c(u32 id) {
    return reinterpret_cast<const u8* (*)(u32)>(0x002B087Cu)(id);
}

inline s32 script_vm_func_002c0ba8(u32 flag_id) {
    return reinterpret_cast<s32 (*)(u32)>(0x002C0BA8u)(flag_id);
}

inline u32 engine_func_002c0bcc(u32 max_val) {
    return reinterpret_cast<u32 (*)(u32)>(0x002C0BCCu)(max_val);
}

inline u8* UiEngine_GetContext() {
    return reinterpret_cast<u8* (*)()>(0x002C2B1Cu)();
}

inline void engine_func_002df8d4(Vec3f pos) {
    reinterpret_cast<void (*)(Vec3f)>(0x002DF8D4u)(pos);
}

inline u32 engine_func_002dfad4(u8* entry) {
    return reinterpret_cast<u32 (*)(u8*)>(0x002DFAD4u)(entry);
}

inline void maybe_reset_effect(const u8* entry) {
    if (read_at<s16>(entry, 0x13A) != -1) {
        engine_func_00253eb0(entry);
    }
}

inline bool check_and_clear_dispatch_flag(u8* dispatch_ctx, const u8* entry) {
    if (read_at<u8>(entry, 0x7C) == 0u) {
        return false;
    }
    const u32 slot = read_at<u32>(entry, 0x54);
    u8* const rec = ptr_at(dispatch_ctx, 0xF20u + slot * 0x14u);
    const u8 flags = read_at<u8>(rec, 0);
    if ((flags & 0x20u) == 0u) {
        return false;
    }
    write_at<u8>(rec, 0, static_cast<u8>(flags & ~0x20u));
    return true;
}

__attribute__((always_inline)) inline void apply_repulsion(
    u8* work, s32 self_idx, const Vec3f& base_pos, Vec3f& pos) {
    for (s32 j = 0; j < 32; ++j) {
        if (j == self_idx) {
            continue;
        }
        const u8* const other = cptr_at(work, 0x34u + static_cast<std::size_t>(j) * 0x180u);
        if (read_at<u8>(other, 0x00) == 0u) {
            break;
        }
        const Vec3f other_pos = read_vec3(other, 0x20);
        f32 d = engine_func_00287d54(base_pos, other_pos);
        if (d < 1.0f) {
            d = 1.0f;
        } else if (d >= 50.0f) {
            continue;
        }
        const f32 inv_d = 1.0f / d;
        pos.x -= ((other_pos.x - base_pos.x) * inv_d) * 5.0f;
        pos.y -= ((other_pos.y - base_pos.y) * inv_d) * 5.0f;
        pos.z -= ((other_pos.z - base_pos.z) * inv_d) * 5.0f;
        break;
    }
}

__attribute__((always_inline)) inline void step_chase_or_investigate_motion(
    u8* work, u8* entry, s32 self_idx, Vec3f& pos, const Vec3f& base_pos) {
    Vec3f tmp_pos = pos;
    apply_repulsion(work, self_idx, base_pos, tmp_pos);
    tmp_pos.y -= 5.0f;
    Vec3f snapped{};
    engine_func_0025387c(&tmp_pos, &snapped, 0u);
    write_vec3(entry, 0x20, snapped);

    s16 timer = static_cast<s16>(read_at<s16>(entry, 0x138) - 1);
    write_at<s16>(entry, 0x138, timer);
    if (timer <= 0) {
        engine_func_00253814(read_vec3(entry, 0x20));
        const u32 r = engine_func_002c0bcc(2u);
        write_at<s16>(entry, 0x138, static_cast<s16>(r + 9u));
    }
    if (read_at<s32>(entry, 0x88) < 0x1E) {
        Vec3f eff = read_vec3(entry, 0x20);
        eff.y += 100.0f;
        engine_func_0025c064(read_at<void*>(entry, 0x168), eff);
    }
}

__attribute__((always_inline)) inline void enter_state6(u8* work, u8* entry) {
    write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) + 1);
    write_at<s32>(entry, 0xA0, 0);
    write_at<u32>(entry, 0x84, 6u);
    write_at<s32>(entry, 0x88, 0);
    write_at<s32>(entry, 0x90, 0);
    write_at<s32>(entry, 0x16C, 0);
    write_at<s32>(entry, 0x140, 0);
}

__attribute__((always_inline)) inline void enter_state_7_13_or_15(u8* entry, const Vec3f& cur_pos) {
    const u32 idx = read_at<u32>(entry, 0x174);
    const std::size_t tbl_off = static_cast<std::size_t>(idx) * 16u;
    const u16 p4_u = read_global_at<u16>(kGlobalSpawnParamTableAddr, tbl_off + 4u);
    const u16 p8_u = read_global_at<u16>(kGlobalSpawnParamTableAddr, tbl_off + 8u);
    const u16 pc_u = read_global_at<u16>(kGlobalSpawnParamTableAddr, tbl_off + 12u);
    const u32 total = static_cast<u16>(static_cast<u32>(p4_u) + static_cast<u32>(p8_u) + static_cast<u32>(pc_u) - 1u);
    const s32 roll = static_cast<s32>(engine_func_002c0bcc(total));

    const s16 p4_s = read_global_at<s16>(kGlobalSpawnParamTableAddr, tbl_off + 4u);
    const s16 p6_s = read_global_at<s16>(kGlobalSpawnParamTableAddr, tbl_off + 6u);
    const u8 flag_7d = read_at<u8>(entry, 0x7D);
    const u8 flag_13d = read_at<u8>(entry, 0x13D);

    if (roll < p4_s || flag_7d != 0u) {
        write_at<u32>(entry, 0x84, 7u);
        write_at<s32>(entry, 0x88, 0);
        f32 spd_b8 = static_cast<f32>(p6_s);
        if (flag_13d != 0u) {
            write_at<f32>(entry, 0xB4, spd_b8);
            const u32 r = engine_func_002c0bcc(3u);
            spd_b8 = static_cast<f32>(r) + (spd_b8 + 1.0f);
        } else {
            write_at<f32>(entry, 0xB4, 6.0f);
        }
        write_at<f32>(entry, 0xB8, spd_b8);
        write_at<s32>(entry, 0xBC, 0);
        write_at<s32>(entry, 0xCC, 0xB4);
        write_at<u16>(entry, 0x138, 0u);
        return;
    }

    const s16 p8_s = read_global_at<s16>(kGlobalSpawnParamTableAddr, tbl_off + 8u);
    if (roll < static_cast<s32>(p4_s) + static_cast<s32>(p8_s)) {
        const s16 pa_s = read_global_at<s16>(kGlobalSpawnParamTableAddr, tbl_off + 10u);
        write_at<u32>(entry, 0x84, 13u);
        write_at<s32>(entry, 0x88, 0);
        f32 spd_d8 = static_cast<f32>(pa_s);
        if (flag_13d != 0u) {
            write_at<f32>(entry, 0xB4, static_cast<f32>(p6_s));
            const u32 r = engine_func_002c0bcc(3u);
            spd_d8 = static_cast<f32>(r) + (spd_d8 + 1.0f);
        } else {
            write_at<f32>(entry, 0xB4, 6.0f);
        }
        write_at<f32>(entry, 0xD8, spd_d8);
        write_at<f32>(entry, 0xF4, read_at<f32>(entry, 0x2C));
        write_at<s32>(entry, 0xFC, 0);
        write_at<s32>(entry, 0x100, 0xF0);
        write_at<u16>(entry, 0x138, 0u);
        return;
    }

    const s16 pe_s = read_global_at<s16>(kGlobalSpawnParamTableAddr, tbl_off + 14u);
    write_at<u32>(entry, 0x84, 15u);
    write_at<s32>(entry, 0x88, 0);
    f32 spd = static_cast<f32>(pe_s);
    if (flag_13d != 0u) {
        const u32 r = engine_func_002c0bcc(3u);
        spd = static_cast<f32>(r) + (spd + 1.0f);
    }
    write_at<f32>(entry, 0xB4, spd);
    write_at<f32>(entry, 0xB8, spd);
    write_at<s32>(entry, 0xBC, 0);
    write_at<s32>(entry, 0xCC, 0x82);
    write_at<u16>(entry, 0x138, 0u);
    (void)cur_pos;
}

__attribute__((always_inline)) inline void spawn_enemy_model(u8* work, u8* entry, u32 spawn_idx) {
    u8* const spawn = ptr_at(work, 0x304Cu + static_cast<std::size_t>(spawn_idx) * 8u);
    if (read_at<u8>(spawn, 5) != 0u) {
        void* const cloned = engine_func_0028549c(read_at<void*>(spawn, 0), 0u);
        write_at<void*>(entry, 0x178, cloned);
        engine_func_002a06c8(cloned, 1u);
        write_at<u8>(entry, 0x17D, 1u);
    } else {
        write_at<void*>(entry, 0x178, read_at<void*>(spawn, 0));
        write_at<u8>(spawn, 5, 1u);
        write_at<u8>(entry, 0x17D, 0u);
    }
    write_at<u8>(entry, 0x17C, 1u);
}

inline bool check_los_and_step_forward(
    const Vec3f& cur_pos, const Vec3f& player_pos) {
    Vec3f p0 = player_pos;
    Vec3f p1 = cur_pos;
    p1.y += 35.0f;
    p0.y += 35.0f;
    return engine_func_0025b6e8(&p0, &p1, nullptr) == -1;
}

}  // namespace

extern "C" void h18_00208ce8_candidate() {
    u8* const work = read_global_ptr(kGlobalMapEnemyWorkPtrAddr);
    u8* const dispatch_ctx = UiEngine_GetContext();
    u8* const flags_ctx = UiEngine_GetContext();
    for (u32 idx = 0; idx < 16u; ++idx) {
        u8* const rec = ptr_at(flags_ctx, 0xF20u + idx * 0x14u);
        write_at<u8>(rec, 0, static_cast<u8>(read_at<u8>(rec, 0) & ~0x10u));
    }

    const s32 countdown = read_at<s32>(work, 0x3040);
    if (countdown > 0) {
        write_at<s32>(work, 0x3040, countdown - 1);
    }

    for (s32 i = 0; i < 32; ++i) {
        u8* const entry = ptr_at(work, 0x34u + static_cast<std::size_t>(i) * 0x180u);
        if (read_at<u8>(entry, 0x00) == 0u) {
            continue;
        }
        const u32 state = read_at<u32>(entry, 0x84);
        switch (state) {
        case 0: {
            maybe_reset_effect(entry);
            if (check_and_clear_dispatch_flag(dispatch_ctx, entry)) {
                write_at<u32>(entry, 0x84, 18u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            if (read_at<u8>(entry, 0x7D) != 0u && engine_func_00253de0(entry) == 0) {
                write_at<u32>(entry, 0x84, 9u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            const Vec3f cur_pos = read_vec3(entry, 0x20);
            write_at<s32>(entry, 0x88, read_at<s32>(entry, 0x88) + 1);
            write_at<s32>(entry, 0x90, read_at<s32>(entry, 0x90) + 1);
            write_at<s32>(entry, 0x16C, read_at<s32>(entry, 0x16C) + 1);
            write_at<u32>(entry, 0x30, 1u);
            write_at<u32>(entry, 0x38, 1u);
            if (engine_func_00253ba8(entry) != 0) {
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }

            s32 event_suppress = 0;
            if (read_global_at<s32>(kGlobalFieldState91CAddr, 0) == 10 &&
                script_vm_func_002c0ba8(0x17u) == 0) {
                event_suppress = 1;
            }
            if (read_at<u8>(entry, 0x7D) == 0u &&
                read_at<s32>(entry, 0x90) > 0x168 &&
                event_suppress == 0 &&
                read_at<u8>(entry, 0x7C) == 0u) {
                write_at<u32>(entry, 0x84, 9u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }

            const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
            const Vec3f player_pos = read_vec3(view_ptr, 0x1C);
            const f32 dy_player = player_pos.y - cur_pos.y;
            const f32 sight_range = (read_at<s32>(entry, 0x8C) >= 0x270F)
                ? 35.0f
                : static_cast<f32>(read_global_at<s16>(
                      kGlobalSpawnParamTableAddr,
                      static_cast<std::size_t>(read_at<u32>(entry, 0x174)) * 16u + 2u));

            s32 alert_other = 0;
            if (read_at<u8>(entry, 0x7D) == 0u &&
                read_at<u8>(entry, 0x13D) == 0u &&
                read_at<s32>(work, 0x3040) == 0 &&
                event_suppress == 0 &&
                read_at<u8>(entry, 0x7C) == 0u &&
                read_at<s32>(work, 0x303C) > 0) {
                for (s32 j = 0; j < 32; ++j) {
                    u8* const other = ptr_at(work, 0x34u + static_cast<std::size_t>(j) * 0x180u);
                    if (read_at<u8>(other, 0x00) == 0u) {
                        continue;
                    }
                    const u32 ost = read_at<u32>(other, 0x84);
                    if (ost == 7u || ost == 8u || ost == 13u || ost == 14u || ost == 15u) {
                        if (read_at<u8>(other, 0x13D) == 0u) {
                            const f32 d_other = engine_func_00287d54(
                                player_pos, read_vec3(other, 0x20));
                            const f32 d_self = engine_func_00287d54(player_pos, cur_pos);
                            if (d_other - d_self < 500.0f &&
                                (d_self < 500.0f - 200.0f || d_other <= 500.0f - 200.0f + 100.0f)) {
                                // Note: 0x43fa0000 - 0x640000 = 0x43960000 (300.0f), + 0x320000 = 0x43c80000 (400.0f)
                            }
                            if ((d_other - d_self) < 500.0f ||
                                (d_self < 300.0f && d_other > 400.0f)) {
                                alert_other = 1;
                            }
                            break;
                        }
                        break;
                    }
                }
            }

            s32 block_los = 0;
            if (read_at<u8>(entry, 0x7D) == 0u) {
                if (alert_other == 0 && read_at<s32>(work, 0x303C) > 0) {
                    block_los = 1;
                } else if (read_at<u8>(entry, 0x7E) == 0u) {
                    block_los = 1;
                } else {
                    const u32 f38 = read_global_at<u32>(kGlobalFieldState91CAddr, 0x38);
                    if (f38 == 0x18u || f38 == 0x19u || f38 == 0x1Au || f38 == 5u ||
                        f38 == 0x1Fu || f38 == 0x20u || f38 == 0x21u || f38 == 0x22u ||
                        f38 == 0x23u || f38 == 0x24u) {
                        block_los = 1;
                    } else if (read_at<u8>(view_ptr, 0x180) != 0u &&
                               (read_at<s32>(entry, 0x88) % 15) == 0 &&
                               engine_func_002c0bcc(100u) < 80u) {
                        block_los = 1;
                    }
                }
            }

            if (read_global_at<s32>(kGlobalFieldState91CAddr, 0x1C0) == 0 &&
                block_los == 0 &&
                event_suppress == 0) {
                const f32 abs_dy = (dy_player < 0.0f) ? -dy_player : dy_player;
                if (abs_dy < 120.0f) {
                    const f32 dist = engine_func_00287d54(player_pos, cur_pos);
                    if (dist < sight_range && check_los_and_step_forward(cur_pos, player_pos)) {
                        if (alert_other != 0) {
                            for (s32 j = 0; j < 32; ++j) {
                                u8* const other = ptr_at(
                                    work, 0x34u + static_cast<std::size_t>(j) * 0x180u);
                                if (read_at<u8>(other, 0x00) == 0u) {
                                    continue;
                                }
                                const u32 ost = read_at<u32>(other, 0x84);
                                if (ost == 7u || ost == 8u || ost == 13u || ost == 14u ||
                                    ost == 15u) {
                                    write_at<u8>(other, 0x13C, 1u);
                                    break;
                                }
                            }
                            write_at<s32>(work, 0x3040, 0x5A);
                        }
                        enter_state6(work, entry);
                        break;
                    }
                }
            }

            if (read_at<s32>(entry, 0x8C) < 0x270F &&
                event_suppress == 0 &&
                read_at<u8>(entry, 0x7C) == 0u) {
                const f32 home_dist = engine_func_00287d54(read_vec3(entry, 0x08), cur_pos);
                if (home_dist <= sight_range - 200.0f) {
                    if (read_at<s32>(entry, 0x88) > read_at<s32>(entry, 0x8C)) {
                        write_at<u32>(entry, 0x84, 4u);
                        write_at<s32>(entry, 0x88, 0);
                    }
                } else {
                    write_at<u32>(entry, 0x84, 9u);
                    write_at<s32>(entry, 0x88, 0);
                    break;
                }
            }

            if (read_at<s32>(entry, 0x16C) == 0x1E && event_suppress == 0) {
                if (engine_func_002c0bcc(100u) < 15u) {
                    engine_func_00253aa0(entry, 0u);
                }
                write_at<s32>(entry, 0x16C, 0);
            }
            break;
        }
        case 1: {
            maybe_reset_effect(entry);
            write_at<s32>(entry, 0x88, read_at<s32>(entry, 0x88) + 1);
            const Vec3f cur_pos = read_vec3(entry, 0x20);
            write_at<u32>(entry, 0x30, 1u);
            write_at<u32>(entry, 0x38, 1u);
            const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
            const Vec3f player_pos = read_vec3(view_ptr, 0x1C);
            const f32 dy = player_pos.y - cur_pos.y;
            const f32 sight_range = static_cast<f32>(read_global_at<s16>(
                kGlobalSpawnParamTableAddr,
                static_cast<std::size_t>(read_at<u32>(entry, 0x174)) * 16u + 2u));
            if (engine_func_002c0bcc(100u) < 70u) {
                const f32 abs_dy = (dy < 0.0f) ? -dy : dy;
                if (abs_dy < 120.0f) {
                    const f32 dist = engine_func_00287d54(player_pos, cur_pos);
                    if (dist < sight_range && check_los_and_step_forward(cur_pos, player_pos)) {
                        enter_state6(work, entry);
                        break;
                    }
                }
            }
            write_at<u32>(entry, 0x84, 0u);
            write_at<s32>(entry, 0x88, 0);
            write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(100u) + 0x1Eu));
            write_at<s32>(entry, 0x90, 0);
            write_at<s32>(entry, 0x16C, 0);
            break;
        }
        case 2: {
            if (read_at<s32>(work, 0x3038) >=
                read_global_at<s32>(kGlobalFieldState91CAddr, 0x1C4)) {
                break;
            }
            if (read_at<u8>(entry, 0x7D) != 0u) {
                if (read_at<u8>(work, 0x3049) == 0u) {
                    const f32 d = engine_func_00287d54(
                        read_vec3(work, 0x14), read_vec3(entry, 0x20));
                    if (d < 150.0f) {
                        break;
                    }
                }
                bool all_ready = true;
                for (s32 j = 0; j < 32; ++j) {
                    const u8* const other = cptr_at(
                        work, 0x34u + static_cast<std::size_t>(j) * 0x180u);
                    if (read_at<u8>(other, 0x00) == 0u ||
                        read_at<u8>(other, 0x7D) == 0u ||
                        read_at<u32>(other, 0x84) != 2u) {
                        all_ready = false;
                        break;
                    }
                }
                if (!all_ready || engine_func_00253de0(entry) == 0) {
                    break;
                }
                write_at<s32>(entry, 0xA4, 0);
            } else {
                const f32 d = engine_func_00287d54(
                    read_vec3(work, 0x14), read_vec3(entry, 0x20));
                if (d >= read_global_at<f32>(kGlobalFieldState91CAddr, 0x268)) {
                    const u32 r = engine_func_002c0bcc(100u);
                    if (r < 80u) {
                        break;
                    }
                } else if (read_at<u8>(entry, 0x7E) != 0u &&
                           read_at<s32>(work, 0x3038) <
                               read_global_at<s32>(kGlobalFieldState91CAddr, 0x1C4) / 2) {
                    if (engine_func_002c0bcc(100u) < 30u) {
                        break;
                    }
                } else {
                    if (engine_func_002c0bcc(100u) < 80u) {
                        break;
                    }
                }
                if (d > read_global_at<f32>(kGlobalFieldState91CAddr, 0x274) &&
                    read_at<u8>(entry, 0x7E) == 0u) {
                    const s32 roll = static_cast<s32>(engine_func_002c0bcc(99u));
                    const s32 thresh = 100 - static_cast<s32>(
                        read_global_at<s16>(kGlobalFieldStateB1CAddr, 0x78));
                    if (roll < thresh) {
                        break;
                    }
                }
                if (d < read_global_at<f32>(kGlobalFieldState91CAddr, 0x270)) {
                    break;
                }
                const f32 y_diff = read_at<f32>(work, 0x18) - read_at<f32>(entry, 0x24);
                const f32 y_lim = read_global_at<f32>(kGlobalFieldState91CAddr, 0x26C);
                if (y_diff < -y_lim || y_diff > y_lim) {
                    break;
                }
                const s32 t = read_at<s32>(entry, 0xA4) - 1;
                write_at<s32>(entry, 0xA4, t);
                if (t > 0) {
                    break;
                }
            }

            write_at<s32>(work, 0x3038, read_at<s32>(work, 0x3038) + 1);
            write_at<u32>(entry, 0x84, 3u);
            write_at<s32>(entry, 0x88, 0);
            write_vec3(entry, 0x20, read_vec3(entry, 0x08));
            write_at<u32>(entry, 0x30, 0u);
            write_at<u32>(entry, 0x38, 1u);
            if (read_at<u8>(entry, 0x7D) != 0u) {
                write_at<u8>(work, 0x3049, 1u);
            }
            spawn_enemy_model(work, entry, read_at<u32>(entry, 0x174));
            break;
        }
        case 3: {
            maybe_reset_effect(entry);
            if (read_at<s32>(entry, 0x88) > 0x14 && engine_func_00253ba8(entry) != 0) {
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            write_at<u32>(entry, 0x30, 0u);
            write_at<u32>(entry, 0x38, 1u);
            const s32 cnt = read_at<s32>(entry, 0x88) + 1;
            write_at<s32>(entry, 0x88, cnt);
            write_vec3(entry, 0x20, read_vec3(entry, 0x08));
            if (cnt == 1) {
                engine_func_00253aa0(entry, 0u);
            }
            if (read_at<s32>(entry, 0x88) <= 0x3C) {
                break;
            }
            if (read_at<s32>(entry, 0x78) != 0) {
                write_at<u32>(entry, 0x84, 0u);
                write_at<s32>(entry, 0x88, 0);
                write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(100u) + 10u));
                write_at<s32>(entry, 0x90, 0);
                write_at<s32>(entry, 0x16C, 0);
            } else {
                write_at<u32>(entry, 0x84, 17u);
                write_at<s32>(entry, 0x88, 0);
                write_at<s32>(entry, 0x8C, 0);
                write_at<s32>(entry, 0x90, 0);
                write_at<s32>(entry, 0x16C, 0);
            }
            break;
        }
        case 4: {
            maybe_reset_effect(entry);
            if (check_and_clear_dispatch_flag(dispatch_ctx, entry)) {
                write_at<u32>(entry, 0x84, 18u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            if (read_at<u8>(entry, 0x7D) != 0u && engine_func_00253de0(entry) == 0) {
                write_at<u32>(entry, 0x84, 9u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            write_at<s32>(entry, 0x88, read_at<s32>(entry, 0x88) + 1);
            write_at<s32>(entry, 0x90, read_at<s32>(entry, 0x90) + 1);
            write_at<s32>(entry, 0x16C, read_at<s32>(entry, 0x16C) + 1);
            if (engine_func_00253ba8(entry) != 0) {
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            const Vec3f cur_pos = read_vec3(entry, 0x20);
            write_at<u32>(entry, 0x30, 2u);
            write_at<u32>(entry, 0x38, 1u);

            bool found_target = false;
            Vec3f cand{};
            for (s32 attempt = 0; attempt < 3; ++attempt) {
                const u32 rx = engine_func_002c0bcc(500u);
                cand.x = static_cast<f32>(rx) + read_at<f32>(entry, 0x08);
                cand.y = read_at<f32>(entry, 0x0C);
                const u32 rz = engine_func_002c0bcc(500u);
                cand.z = static_cast<f32>(rz) + read_at<f32>(entry, 0x10);
                write_vec3(entry, 0x94, cand);
                Vec3f p0 = cand;
                Vec3f p1 = cur_pos;
                p1.y += 35.0f;
                p0.y += 35.0f;
                if (engine_func_0025b6e8(&p0, &p1, nullptr) == -1) {
                    found_target = true;
                    break;
                }
            }
            if (found_target) {
                Vec3f probe = read_vec3(entry, 0x94);
                Vec3f snapped = probe;
                for (s32 k = 0; k < 4; ++k) {
                    if (k != 0) {
                        probe.y -= 15.0f;
                    } else {
                        probe.y += 1.0f;
                    }
                    if (engine_func_0025387c(&probe, &snapped, 1u) != 0) {
                        break;
                    }
                }
                write_at<u32>(entry, 0x84, 5u);
                write_at<s32>(entry, 0x88, 0);
                write_vec3(entry, 0x94, snapped);
                break;
            }
            write_at<u32>(entry, 0x84, 0u);
            write_at<s32>(entry, 0x88, 0);
            write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(30u) + 30u));
            break;
        }
        case 5: {
            maybe_reset_effect(entry);
            if (check_and_clear_dispatch_flag(dispatch_ctx, entry)) {
                write_at<u32>(entry, 0x84, 18u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            if (read_at<u8>(entry, 0x7D) != 0u && engine_func_00253de0(entry) == 0) {
                write_at<u32>(entry, 0x84, 0u);
                write_at<s32>(entry, 0x88, 0);
                write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(30u) + 30u));
                break;
            }
            write_at<s32>(entry, 0x88, read_at<s32>(entry, 0x88) + 1);
            write_at<s32>(entry, 0x90, read_at<s32>(entry, 0x90) + 1);
            write_at<s32>(entry, 0x16C, read_at<s32>(entry, 0x16C) + 1);
            if (engine_func_00253ba8(entry) != 0) {
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            if (read_at<s32>(entry, 0x88) > 5 && engine_func_002c0bcc(100u) < 5u) {
                const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
                const Vec3f player_pos = read_vec3(view_ptr, 0x1C);
                const Vec3f cur_pos = read_vec3(entry, 0x20);
                if (engine_func_00287d54(player_pos, cur_pos) < 1200.0f) {
                    write_at<u32>(entry, 0x84, 0u);
                    write_at<s32>(entry, 0x88, 0);
                    write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(100u) + 30u));
                    break;
                }
            }
            Vec3f cur_pos = read_vec3(entry, 0x20);
            write_at<u32>(entry, 0x38, 1u);
            write_at<u32>(entry, 0x30, 2u);
            const Vec3f target_pos = read_vec3(entry, 0x94);
            const f32 dist = engine_func_00287d54(target_pos, cur_pos);
            if (dist < 30.0f) {
                write_at<u32>(entry, 0x84, 0u);
                write_at<s32>(entry, 0x88, 0);
                write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(100u) + 30u));
                break;
            }
            const f32 inv_d = 1.0f / dist;
            const f32 dx = (target_pos.x - cur_pos.x) * inv_d;
            const f32 dy = (target_pos.y - cur_pos.y) * inv_d;
            const f32 dz = (target_pos.z - cur_pos.z) * inv_d;
            const f32 yaw = ui_func_002820a4(dx, dz) * 57.3248405456543f;
            write_at<f32>(entry, 0x2C, engine_func_0025382c(read_at<f32>(entry, 0x2C), yaw, 8.0f));
            Vec3f next_pos{
                cur_pos.x + dx * 5.0f,
                cur_pos.y + dy * 5.0f,
                cur_pos.z + dz * 5.0f,
            };
            const f32 rem_y = target_pos.y - next_pos.y;
            const f32 abs_rem_y = (rem_y < 0.0f) ? -rem_y : rem_y;
            if ((read_at<u32>(entry, 0x88) & 3u) == 0u || abs_rem_y > 5.0f) {
                next_pos.y -= 5.0f;
                Vec3f snapped{};
                if (engine_func_0025387c(&next_pos, &snapped, 0u) != 0) {
                    write_at<u32>(entry, 0x84, 0u);
                    write_at<s32>(entry, 0x88, 0);
                    write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(100u) + 30u));
                    break;
                }
                next_pos = snapped;
            }
            if (engine_func_00287d54(cur_pos, next_pos) < 1.0f) {
                write_at<u32>(entry, 0x84, 0u);
                write_at<s32>(entry, 0x88, 0);
                write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(30u) + 30u));
                break;
            }
            write_vec3(entry, 0x20, next_pos);
            if (read_at<s32>(entry, 0x16C) == 0x1E) {
                if (engine_func_002c0bcc(100u) < 15u) {
                    engine_func_00253aa0(entry, 0u);
                }
                write_at<s32>(entry, 0x16C, 0);
            }
            break;
        }
        case 6: {
            maybe_reset_effect(entry);
            write_at<s32>(entry, 0x88, read_at<s32>(entry, 0x88) + 1);
            if (engine_func_00253ba8(entry) != 0) {
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            const Vec3f cur_pos = read_vec3(entry, 0x20);
            write_at<u32>(entry, 0x30, 2u);
            write_at<u32>(entry, 0x38, 1u);
            const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
            const Vec3f player_pos = read_vec3(view_ptr, 0x1C);
            const f32 dist = engine_func_00287d54(player_pos, cur_pos);
            const f32 inv_d = 1.0f / dist;
            const f32 tgt_yaw =
                ui_func_002820a4((player_pos.x - cur_pos.x) * inv_d,
                                 (player_pos.z - cur_pos.z) * inv_d) *
                57.3248405456543f;
            const f32 new_yaw = engine_func_0025382c(read_at<f32>(entry, 0x2C), tgt_yaw, 15.0f);
            write_at<f32>(entry, 0x2C, new_yaw);
            const f32 diff = script_vm_func_00287d74(new_yaw, tgt_yaw);
            const f32 abs_diff = (diff < 0.0f) ? -diff : diff;
            if (read_at<s32>(entry, 0x88) == 1) {
                engine_func_00253aa0(entry, 1u);
            }
            if (read_at<s32>(entry, 0x88) > 6 && abs_diff < 40.0f) {
                write_at<u32>(entry, 0x30, 4u);
                write_at<s32>(entry, 0x34, -1);
                write_at<u32>(entry, 0x38, 1u);
                enter_state_7_13_or_15(entry, cur_pos);
            }
            break;
        }
        case 7:
        case 8: {
            maybe_reset_effect(entry);
            if (check_and_clear_dispatch_flag(dispatch_ctx, entry)) {
                write_at<u32>(entry, 0x84, 18u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            const s32 t88 = read_at<s32>(entry, 0x88) + 1;
            write_at<s32>(entry, 0x88, t88);
            if (state == 7u && read_at<u8>(entry, 0x7D) != 0u &&
                engine_func_00253de0(entry) == 0) {
                write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                write_at<u32>(entry, 0x84, 9u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            if (engine_func_00253ba8(entry) != 0) {
                write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }

            Vec3f cur_pos = read_vec3(entry, 0x20);
            const Vec3f base_pos = cur_pos;
            write_at<u32>(entry, 0x30, 4u);
            write_at<u32>(entry, 0x38, 1u);
            const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);

            if (state == 7u) {
                const s32 bc = read_at<s32>(entry, 0xBC) - 1;
                write_at<s32>(entry, 0xBC, bc);
                if (bc <= 0) {
                    if ((read_at<s32>(entry, 0xCC) >= 0 &&
                         read_at<u8>(entry, 0x13C) == 0u) ||
                        read_at<u8>(entry, 0x7D) != 0u) {
                        const u32 r = engine_func_002c0bcc(300u);
                        f32 spd = read_at<f32>(entry, 0xB4) +
                                  (3.0f + static_cast<f32>(r) * 0.01f);
                        const f32 max_spd = read_at<f32>(entry, 0xB8);
                        if (spd > max_spd) {
                            spd = max_spd;
                        }
                        write_at<f32>(entry, 0xB4, spd);
                    } else {
                        const f32 spd = read_at<f32>(entry, 0xB4);
                        if (spd <= 5.0f) {
                            write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                            write_at<u32>(entry, 0x84, 9u);
                            write_at<s32>(entry, 0x88, 0);
                            break;
                        }
                        write_at<f32>(entry, 0xB4, spd - 1.0f);
                    }
                    if (read_at<u8>(entry, 0x13D) == 0u) {
                        const f32 home_d = engine_func_00287d54(
                            read_vec3(entry, 0x08), cur_pos);
                        if (home_d > 2500.0f) {
                            write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                            write_at<u32>(entry, 0x84, 9u);
                            write_at<s32>(entry, 0x88, 0);
                            break;
                        }
                    }
                    const Vec3f player_pos = read_vec3(view_ptr, 0x1C);
                    if (read_at<u8>(entry, 0x7D) == 0u) {
                        const f32 pd = engine_func_00287d54(player_pos, cur_pos);
                        if (pd > 3000.0f || read_at<s32>(entry, 0xA0) > 0x5A) {
                            write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                            write_at<u32>(entry, 0x84, 9u);
                            write_at<s32>(entry, 0x88, 0);
                            break;
                        }
                    }
                    Vec3f p0 = player_pos;
                    Vec3f p1 = cur_pos;
                    p0.y += 25.0f;
                    p1.y += 25.0f;
                    if (engine_func_0025b6e8(&p0, &p1, nullptr) == -1) {
                        write_at<s32>(entry, 0xA0, 0);
                        write_at<s32>(entry, 0xBC, static_cast<s32>(engine_func_002c0bcc(2u) + 2u));
                        write_vec3(entry, 0xC0, player_pos);
                    } else if (read_at<u8>(entry, 0x13D) == 0u &&
                               (cur_pos.y - player_pos.y) < 10.0f &&
                               (cur_pos.y - player_pos.y) > -10.0f) {
                        Vec3f probe{player_pos.x, player_pos.y + 25.0f, cur_pos.z};
                        Vec3f p1_chk = cur_pos;
                        p1_chk.y += 25.0f;
                        if (engine_func_0025b6e8(&probe, &p1_chk, nullptr) == -1) {
                            Vec3f p0_chk = player_pos;
                            p0_chk.y += 25.0f;
                            if (engine_func_0025b6e8(&probe, &p0_chk, nullptr) == -1) {
                                write_at<u32>(entry, 0x84, 8u);
                                write_at<s32>(entry, 0x88, 0);
                                write_vec3(entry, 0xA8, Vec3f{player_pos.x, player_pos.y, cur_pos.z});
                                break;
                            }
                        }
                        probe = Vec3f{cur_pos.x, player_pos.y + 25.0f, player_pos.z};
                        if (engine_func_0025b6e8(&probe, &p1_chk, nullptr) == -1) {
                            Vec3f p0_chk = player_pos;
                            p0_chk.y += 25.0f;
                            if (engine_func_0025b6e8(&probe, &p0_chk, nullptr) == -1) {
                                write_at<u32>(entry, 0x84, 8u);
                                write_at<s32>(entry, 0x88, 0);
                                write_vec3(entry, 0xA8, Vec3f{cur_pos.x, player_pos.y, player_pos.z});
                                break;
                            }
                        }
                        write_at<s32>(entry, 0xA0, read_at<s32>(entry, 0xA0) + 1);
                        write_at<s32>(entry, 0xBC, 0);
                    } else {
                        write_at<s32>(entry, 0xA0, read_at<s32>(entry, 0xA0) + 1);
                        write_at<s32>(entry, 0xBC, 0);
                    }
                }
            } else {
                // state == 8
                const s32 bc = read_at<s32>(entry, 0xBC) - 1;
                write_at<s32>(entry, 0xBC, bc);
                if (bc <= 0) {
                    if ((read_at<s32>(entry, 0xCC) >= 0 &&
                         read_at<u8>(entry, 0x13C) == 0u) ||
                        read_at<u8>(entry, 0x7D) != 0u) {
                        const u32 r = engine_func_002c0bcc(300u);
                        f32 spd = read_at<f32>(entry, 0xB4) +
                                  (3.0f + static_cast<f32>(r) * 0.01f);
                        const f32 max_spd = read_at<f32>(entry, 0xB8);
                        if (spd > max_spd) {
                            spd = max_spd;
                        }
                        write_at<f32>(entry, 0xB4, spd);
                    } else {
                        const f32 spd = read_at<f32>(entry, 0xB4);
                        if (spd <= 5.0f) {
                            write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                            write_at<u32>(entry, 0x84, 9u);
                            write_at<s32>(entry, 0x88, 0);
                            break;
                        }
                        write_at<f32>(entry, 0xB4, spd - 1.0f);
                    }
                    if (read_at<u8>(entry, 0x13D) == 0u) {
                        const f32 home_d = engine_func_00287d54(
                            read_vec3(entry, 0x08), cur_pos);
                        if (home_d > 2500.0f) {
                            write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                            write_at<u32>(entry, 0x84, 9u);
                            write_at<s32>(entry, 0x88, 0);
                            break;
                        }
                    }
                    const Vec3f player_pos = read_vec3(view_ptr, 0x1C);
                    bool try_los = (read_at<u8>(entry, 0x7D) != 0u);
                    if (!try_los) {
                        const f32 pd = engine_func_00287d54(player_pos, cur_pos);
                        if (pd <= 3000.0f && read_at<s32>(entry, 0xA0) <= 0x5A) {
                            try_los = true;
                        } else {
                            write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                            write_at<u32>(entry, 0x84, 9u);
                            write_at<s32>(entry, 0x88, 0);
                            break;
                        }
                    }
                    if (try_los) {
                        Vec3f p0 = player_pos;
                        Vec3f p1 = cur_pos;
                        p0.y += 25.0f;
                        p1.y += 25.0f;
                        if (engine_func_0025b6e8(&p0, &p1, nullptr) == -1) {
                            write_at<s32>(entry, 0xA0, 0);
                            write_at<u32>(entry, 0x84, 7u);
                            write_at<s32>(entry, 0x88, 0);
                            write_at<s32>(entry, 0xBC, 0);
                            break;
                        }
                        write_at<s32>(entry, 0xA0, 0);
                        write_at<s32>(entry, 0xBC, static_cast<s32>(engine_func_002c0bcc(2u) + 2u));
                    }
                }
                if (state == 8u &&
                    engine_func_00287d54(read_vec3(entry, 0xA8), cur_pos) <
                        read_at<f32>(entry, 0xB4)) {
                    write_at<s32>(entry, 0xA0, 0);
                    write_at<u32>(entry, 0x84, 7u);
                    write_at<s32>(entry, 0x88, 0);
                    write_at<s32>(entry, 0xBC, 0);
                    break;
                }
            }

            if (read_at<u8>(entry, 0x7D) == 0u) {
                const s32 cc = read_at<s32>(entry, 0xCC) - 1;
                write_at<s32>(entry, 0xCC, cc);
                if (cc < 0) {
                    const f32 spd = read_at<f32>(entry, 0xB4);
                    if (spd > 5.0f) {
                        write_at<f32>(entry, 0xB4, spd - 1.0f);
                    }
                }
            }
            if (read_at<s32>(entry, 0xA0) < 15) {
                const Vec3f chase_tgt = read_vec3(entry, 0xC0);
                const f32 d = engine_func_00287d54(chase_tgt, cur_pos);
                const f32 inv_d = 1.0f / d;
                const f32 yaw = ui_func_002820a4(
                                    (chase_tgt.x - cur_pos.x) * inv_d,
                                    (chase_tgt.z - cur_pos.z) * inv_d) *
                                57.3248405456543f;
                const f32 new_yaw = engine_func_0025382c(
                    read_at<f32>(entry, 0x2C), yaw, 10.0f);
                write_at<f32>(entry, 0x2C, new_yaw);
                const f32 rad = new_yaw * 0.01745329238474369f;
                cur_pos.x += script_vm_func_0028277c(rad) * read_at<f32>(entry, 0xB4);
                cur_pos.z += script_vm_func_00282600(rad) * read_at<f32>(entry, 0xB4);
            } else {
                write_at<u32>(entry, 0x30, 1u);
                write_at<u32>(entry, 0x38, 1u);
            }
            step_chase_or_investigate_motion(work, entry, i, cur_pos, base_pos);
            break;
        }
        case 9: {
            maybe_reset_effect(entry);
            write_at<s32>(entry, 0x88, read_at<s32>(entry, 0x88) + 1);
            if (engine_func_00253ba8(entry) != 0) {
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            write_at<u32>(entry, 0x30, 1u);
            write_at<u32>(entry, 0x38, 1u);
            if (read_at<u8>(entry, 0x7D) != 0u) {
                write_at<u32>(entry, 0x84, 10u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            if (read_at<s32>(entry, 0x88) > 0x1E) {
                if (read_at<u8>(entry, 0x7C) != 0u) {
                    write_at<u32>(entry, 0x84, 18u);
                    write_at<s32>(entry, 0x88, 0);
                } else {
                    write_at<u32>(entry, 0x84, 10u);
                    write_at<s32>(entry, 0x88, 0);
                }
            }
            break;
        }
        case 10:
        case 11: {
            maybe_reset_effect(entry);
            const s32 t88 = read_at<s32>(entry, 0x88) + 1;
            write_at<s32>(entry, 0x88, t88);
            if (state == 10u && engine_func_00253ba8(entry) != 0) {
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            s32 limit = 15;
            if (state == 10u && read_at<u8>(entry, 0x7D) == 0u) {
                write_at<u32>(entry, 0x38, 1u);
                limit = 30;
            } else {
                write_at<u32>(entry, 0x38, 2u);
            }
            write_at<u32>(entry, 0x30, 6u);
            if (t88 <= limit) {
                break;
            }
            u8* const model = read_at<u8*>(entry, 0x178);
            if (model != nullptr && read_at<u8>(entry, 0x17C) != 0u) {
                if (read_at<u8>(entry, 0x17D) != 0u) {
                    script_vm_func_00152af8(model);
                    write_at<u8>(entry, 0x17C, 0u);
                } else {
                    write_at<u32>(model, 0x00, read_at<u32>(model, 0x00) | 2u);
                    u8* const inner = read_at<u8*>(read_at<u8*>(model, 0x08), 0x2C);
                    write_at<u8>(inner, 0x1F6, 0u);
                    write_at<u8>(entry, 0x17C, 0u);
                    const u32 spawn_idx = read_at<u32>(entry, 0x174);
                    write_at<u8>(work, 0x3051u + static_cast<std::size_t>(spawn_idx) * 8u, 0u);
                }
            }
            write_at<u32>(entry, 0x84, 12u);
            write_at<s32>(entry, 0x88, 0);
            break;
        }
        case 12: {
            const s32 t88 = read_at<s32>(entry, 0x88) + 1;
            write_at<s32>(entry, 0x88, t88);
            if (t88 <= 2) {
                break;
            }
            void* const model = read_at<void*>(entry, 0x178);
            if (model != nullptr) {
                if (read_at<u8>(entry, 0x17D) != 0u) {
                    script_vm_func_002a7aa0(model);
                }
                write_at<void*>(entry, 0x178, nullptr);
                write_at<u8>(entry, 0x00, 0u);
                write_at<u32>(entry, 0x30, 0u);
                write_at<s32>(entry, 0x34, -1);
                write_at<u32>(entry, 0x38, 1u);
                write_at<u8>(entry, 0x13C, 0u);
                write_at<u8>(entry, 0x13D, 0u);
                write_at<s32>(work, 0x3038, read_at<s32>(work, 0x3038) - 1);
            }
            write_at<u32>(entry, 0x84, 0u);
            write_at<s32>(entry, 0x88, 0);
            write_at<u8>(entry, 0x13C, 0u);
            write_at<u8>(entry, 0x13D, 0u);
            write_at<u8>(entry, 0x00, 1u);

            if (read_at<u8>(entry, 0x50) != 0u || read_at<u8>(entry, 0x7D) != 0u) {
                const Vec3f spawn_pos = read_vec3(entry, 0x14);
                write_vec3(entry, 0x08, spawn_pos);
                write_vec3(entry, 0x20, spawn_pos);
                write_at<f32>(entry, 0x2C, static_cast<f32>(engine_func_002c0bcc(360u)));
                write_at<u32>(entry, 0x30, 1u);
                write_at<u32>(entry, 0x38, 1u);
                write_at<f32>(entry, 0x3C, 0.0f);
                write_at<u8>(entry, 0x144, 0u);
                write_at<u32>(entry, 0x84, 2u);
                write_at<s32>(entry, 0x88, 0);
                write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(100u) + 30u));
                write_at<s32>(entry, 0x90, 0);
                write_at<s32>(entry, 0x16C, 0);
                write_at<s32>(entry, 0xA4, static_cast<s32>(engine_func_002c0bcc(120u) + 30u));
                write_at<u8>(entry, 0x13C, 0u);
                write_at<u8>(entry, 0x13D, 0u);
                const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
                const f32 d = engine_func_00287d54(
                    read_vec3(view_ptr, 0x1C), read_vec3(entry, 0x08));
                if (d < 500.0f) {
                    write_at<s32>(entry, 0xA4, read_at<s32>(entry, 0xA4) + 300);
                } else if (d < 800.0f) {
                    write_at<s32>(entry, 0xA4, read_at<s32>(entry, 0xA4) + 210);
                } else if (d >= 1000.0f && d < 1200.0f) {
                    write_at<s32>(entry, 0xA4, read_at<s32>(entry, 0xA4) + 150);
                }
                write_at<s32>(entry, 0xA4, 0xF0);
                break;
            }

            const u8* const ui_ctx = UiEngine_GetContext();
            s32 a0 = 0;
            s32 a1 = 0;
            if (read_global_at<u8>(kGlobalFieldState91CAddr, 0x26) != 0u) {
                a0 = read_at<s8>(ui_ctx, 0x3A);
                a1 = read_at<s8>(ui_ctx, 0x3B);
            } else {
                a0 = read_at<s32>(work, 0x0C);
                a1 = read_at<s32>(work, 0x10);
            }
            do {
                const u32 p70 = camp_func_00253634(a0, a1, 0u);
                write_at<u32>(entry, 0x70, p70);
                const u32 p74 = camp_func_0025c294();
                write_at<u32>(entry, 0x74, p74);
                const u8* const btl_row = battle_func_002b087c(p74);
                write_at<u32>(entry, 0x170, read_at<u8>(btl_row, 2));
                u32 spawn_idx = 1u;
                if (static_cast<s32>(p74) <= 1000 && script_vm_func_002c0ba8(0x52Au) != 0) {
                    spawn_idx = read_global_at<u8>(kGlobalEnemySpawnMapAddr, p74);
                }
                write_at<u32>(entry, 0x174, spawn_idx);
                if (engine_func_00256790(spawn_idx) != 0) {
                    break;
                }
            } while (true);

            const Vec3f spawn_pos = read_vec3(entry, 0x14);
            write_vec3(entry, 0x08, spawn_pos);
            write_vec3(entry, 0x20, spawn_pos);
            write_at<f32>(entry, 0x2C, static_cast<f32>(engine_func_002c0bcc(360u)));
            write_at<u32>(entry, 0x30, 1u);
            write_at<u32>(entry, 0x38, 1u);
            write_at<f32>(entry, 0x3C, 0.0f);
            write_at<u8>(entry, 0x144, 0u);
            write_at<u32>(entry, 0x84, 2u);
            write_at<s32>(entry, 0x88, 0);
            write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(100u) + 30u));
            write_at<s32>(entry, 0x90, 0);
            write_at<s32>(entry, 0x16C, 0);
            s32 a4 = static_cast<s32>(engine_func_002c0bcc(120u) + 30u);
            write_at<s32>(entry, 0xA4, a4);
            write_at<u8>(entry, 0x13C, 0u);
            write_at<u8>(entry, 0x13D, 0u);
            const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
            const f32 d = engine_func_00287d54(
                read_vec3(view_ptr, 0x1C), read_vec3(entry, 0x08));
            if (d < 500.0f) {
                write_at<s32>(entry, 0xA4, a4 + 300);
            } else if (d < 800.0f) {
                write_at<s32>(entry, 0xA4, a4 + 210);
            } else if (d >= 1000.0f && d < 1200.0f) {
                write_at<s32>(entry, 0xA4, a4 + 150);
            }
            break;
        }
        case 13:
        case 14: {
            maybe_reset_effect(entry);
            if (check_and_clear_dispatch_flag(dispatch_ctx, entry)) {
                write_at<u32>(entry, 0x84, 18u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            write_at<s32>(entry, 0x88, read_at<s32>(entry, 0x88) + 1);
            if (engine_func_00253ba8(entry) != 0) {
                write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }

            Vec3f cur_pos = read_vec3(entry, 0x20);
            const Vec3f base_pos = cur_pos;
            write_at<u32>(entry, 0x30, 4u);
            write_at<u32>(entry, 0x38, 1u);
            const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);

            if (read_at<u8>(entry, 0x13D) == 0u) {
                const f32 home_d = engine_func_00287d54(read_vec3(entry, 0x08), cur_pos);
                if (home_d > 1800.0f) {
                    write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                    write_at<u32>(entry, 0x84, 9u);
                    write_at<s32>(entry, 0x88, 0);
                    break;
                }
            }

            const s32 fc = read_at<s32>(entry, 0xFC) - 1;
            write_at<s32>(entry, 0xFC, fc);
            if (fc <= 0) {
                if (read_at<s32>(entry, 0xCC) >= 0 && read_at<u8>(entry, 0x13C) == 0u) {
                    const u32 r = engine_func_002c0bcc(300u);
                    f32 d4 = read_at<f32>(entry, 0xD4) + (3.0f + static_cast<f32>(r) * 0.01f);
                    const f32 d8 = read_at<f32>(entry, 0xD8);
                    if (d4 > d8) {
                        d4 = d8;
                    }
                    write_at<f32>(entry, 0xD4, d4);
                } else {
                    const f32 d4 = read_at<f32>(entry, 0xD4);
                    if (d4 <= 5.0f) {
                        write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                        write_at<u32>(entry, 0x84, 9u);
                        write_at<s32>(entry, 0x88, 0);
                        break;
                    }
                    write_at<f32>(entry, 0xD4, d4 - 1.0f);
                }

                const Vec3f work14 = read_vec3(work, 0x14);
                const f32 work24 = read_at<f32>(work, 0x24);
                const f32 f8 = script_vm_func_00287ce0(work14, work24, cur_pos);
                write_at<f32>(entry, 0xF8, f8);
                f32 dc = read_at<f32>(work, 0x20) - read_at<f32>(entry, 0xD4);
                if (dc < 0.0f) {
                    dc = -dc;
                }
                if (dc <= 1.0f) {
                    dc = 1.0f;
                }
                write_at<f32>(entry, 0xDC, dc);
                const f32 e0 = engine_func_00287d54(work14, cur_pos);
                write_at<f32>(entry, 0xE0, e0);
                f32 e4 = e0 / dc;
                if (e4 > 40.0f) {
                    e4 = 40.0f;
                }
                write_at<f32>(entry, 0xE4, e4);

                if (state == 13u) {
                    const Vec3f vel = read_vec3(work, 0x28);
                    Vec3f pred{
                        work14.x + vel.x * e4,
                        work14.y + vel.y * e4,
                        work14.z + vel.z * e4,
                    };
                    Vec3f p0 = pred;
                    Vec3f p1 = work14;
                    p0.y += 25.0f;
                    p1.y += 25.0f;
                    Vec3f hit{};
                    if (engine_func_0025b6e8(&p0, &p1, &hit) != -1) {
                        pred = hit;
                    }
                    write_vec3(entry, 0xE8, pred);
                    if (e0 <= 1200.0f) {
                        if (e0 >= 500.0f) {
                            if (read_at<f32>(entry, 0xD4) > 15.0f &&
                                engine_func_00287d54(pred, cur_pos) < e0) {
                                write_vec3(entry, 0xE8, work14);
                            }
                        } else if (f8 < 80.0f) {
                            write_vec3(entry, 0xE8, work14);
                        }
                    } else {
                        write_vec3(entry, 0xE8, work14);
                    }
                    if (e0 > 3000.0f || read_at<s32>(entry, 0xA0) > 0x5A) {
                        write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                        write_at<u32>(entry, 0x84, 9u);
                        write_at<s32>(entry, 0x88, 0);
                        break;
                    }
                    Vec3f pe8 = read_vec3(entry, 0xE8);
                    Vec3f pcur = cur_pos;
                    pe8.y += 25.0f;
                    pcur.y += 25.0f;
                    if (engine_func_0025b6e8(&pe8, &pcur, nullptr) == -1) {
                        write_at<s32>(entry, 0xA0, 0);
                        write_at<s32>(entry, 0xFC, static_cast<s32>(engine_func_002c0bcc(2u) + 2u));
                    } else {
                        write_at<s32>(entry, 0xA0, read_at<s32>(entry, 0xA0) + 1);
                        write_at<s32>(entry, 0xFC, 0);
                        const f32 ang = script_vm_func_00287e4c(cur_pos, work14) *
                                        0.01745329238474369f;
                        Vec3f side = cur_pos;
                        side.x += script_vm_func_0028277c(ang) * 100.0f;
                        side.z += script_vm_func_00282600(ang) * 100.0f;
                        side.y += 25.0f;
                        Vec3f pcur2 = cur_pos;
                        pcur2.y += 25.0f;
                        if (engine_func_0025b6e8(&side, &pcur2, nullptr) != -1) {
                            if (read_at<u8>(entry, 0x13D) == 0u &&
                                (cur_pos.y - work14.y) < 10.0f &&
                                (cur_pos.y - work14.y) > -10.0f) {
                                const Vec3f player_pos = read_vec3(view_ptr, 0x1C);
                                Vec3f probe{player_pos.x, player_pos.y + 25.0f, cur_pos.z};
                                Vec3f pcur_chk = cur_pos;
                                pcur_chk.y += 25.0f;
                                Vec3f w14_chk = work14;
                                w14_chk.y += 25.0f;
                                if (engine_func_0025b6e8(&probe, &pcur_chk, nullptr) == -1 &&
                                    engine_func_0025b6e8(&probe, &w14_chk, nullptr) == -1) {
                                    write_at<u32>(entry, 0x84, 14u);
                                    write_at<s32>(entry, 0x88, 0);
                                    write_vec3(entry, 0xA8, Vec3f{player_pos.x, player_pos.y, cur_pos.z});
                                    break;
                                }
                                probe = Vec3f{cur_pos.x, player_pos.y + 25.0f, player_pos.z};
                                if (engine_func_0025b6e8(&probe, &pcur_chk, nullptr) == -1 &&
                                    engine_func_0025b6e8(&probe, &w14_chk, nullptr) == -1) {
                                    write_at<u32>(entry, 0x84, 14u);
                                    write_at<s32>(entry, 0x88, 0);
                                    write_vec3(entry, 0xA8, Vec3f{cur_pos.x, player_pos.y, player_pos.z});
                                    break;
                                }
                            }
                            write_at<u32>(entry, 0x30, 1u);
                            write_at<u32>(entry, 0x38, 1u);
                            break;
                        }
                        write_vec3(entry, 0xE8, side);
                        write_at<f32>(entry, 0xEC, work14.y);
                    }
                } else {
                    // state == 14
                    write_vec3(entry, 0xE8, read_vec3(entry, 0xA8));
                    if (e0 > 3000.0f || read_at<s32>(entry, 0xA0) > 0x5A) {
                        write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                        write_at<u32>(entry, 0x84, 9u);
                        write_at<s32>(entry, 0x88, 0);
                        break;
                    }
                    Vec3f p0 = work14;
                    Vec3f p1 = cur_pos;
                    p0.y += 25.0f;
                    p1.y += 25.0f;
                    if (engine_func_0025b6e8(&p0, &p1, nullptr) == -1) {
                        write_at<s32>(entry, 0xA0, 0);
                        write_at<u32>(entry, 0x84, 13u);
                        write_at<s32>(entry, 0x88, 0);
                        write_at<s32>(entry, 0xBC, 0);
                        break;
                    }
                    write_at<s32>(entry, 0xA0, 0);
                    write_at<s32>(entry, 0xBC, static_cast<s32>(engine_func_002c0bcc(2u) + 2u));
                }
            }

            if (state == 14u &&
                engine_func_00287d54(read_vec3(entry, 0xA8), cur_pos) <
                    read_at<f32>(entry, 0xD4)) {
                write_at<s32>(entry, 0xA0, 0);
                write_at<u32>(entry, 0x84, 13u);
                write_at<s32>(entry, 0x88, 0);
                write_at<s32>(entry, 0xBC, 0);
                break;
            }

            const s32 t100 = read_at<s32>(entry, 0x100) - 1;
            write_at<s32>(entry, 0x100, t100);
            if (t100 < 0) {
                const f32 d4 = read_at<f32>(entry, 0xD4);
                if (d4 > 5.0f) {
                    write_at<f32>(entry, 0xD4, d4 - 1.0f);
                }
            }
            const Vec3f chase_tgt = read_vec3(entry, 0xE8);
            const f32 d_tgt = engine_func_00287d54(chase_tgt, cur_pos);
            if (d_tgt > 1.0f) {
                const f32 inv_d = 1.0f / d_tgt;
                const f32 yaw = ui_func_002820a4(
                                    (chase_tgt.x - cur_pos.x) * inv_d,
                                    (chase_tgt.z - cur_pos.z) * inv_d) *
                                57.3248405456543f;
                write_at<f32>(
                    entry, 0xF4, engine_func_0025382c(read_at<f32>(entry, 0xF4), yaw, 10.0f));
            }
            if (read_at<f32>(entry, 0xE0) < 400.0f || read_at<s32>(entry, 0xA0) > 15) {
                const Vec3f work14 = read_vec3(work, 0x14);
                const f32 d_p = engine_func_00287d54(work14, cur_pos);
                const f32 inv_d = 1.0f / d_p;
                const f32 yaw = ui_func_002820a4(
                                    (work14.x - cur_pos.x) * inv_d,
                                    (work14.z - cur_pos.z) * inv_d) *
                                57.3248405456543f;
                write_at<f32>(
                    entry, 0x2C, engine_func_0025382c(read_at<f32>(entry, 0x2C), yaw, 5.0f));
            } else {
                const f32 f4 = read_at<f32>(entry, 0xF4);
                const f32 new_yaw = engine_func_0025382c(read_at<f32>(entry, 0x2C), f4, 5.0f);
                write_at<f32>(entry, 0x2C, new_yaw);
                if (script_vm_func_0027f150(new_yaw, f4) > 10.0f) {
                    const f32 d4 = read_at<f32>(entry, 0xD4);
                    if (d4 > 5.0f) {
                        write_at<f32>(entry, 0xD4, d4 - 1.0f);
                    }
                }
            }
            const f32 rad = read_at<f32>(entry, 0xF4) * 0.01745329238474369f;
            cur_pos.x += script_vm_func_0028277c(rad) * read_at<f32>(entry, 0xD4);
            cur_pos.z += script_vm_func_00282600(rad) * read_at<f32>(entry, 0xD4);
            step_chase_or_investigate_motion(work, entry, i, cur_pos, base_pos);
            break;
        }
        case 15: {
            maybe_reset_effect(entry);
            if (check_and_clear_dispatch_flag(dispatch_ctx, entry)) {
                write_at<u32>(entry, 0x84, 18u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            write_at<s32>(entry, 0x88, read_at<s32>(entry, 0x88) + 1);
            if (engine_func_00253ba8(entry) != 0) {
                write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            Vec3f cur_pos = read_vec3(entry, 0x20);
            const Vec3f base_pos = cur_pos;
            write_at<u32>(entry, 0x30, 4u);
            write_at<u32>(entry, 0x38, 1u);
            if (read_at<s32>(entry, 0xBC) < 8) {
                const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
                const Vec3f player_pos = read_vec3(view_ptr, 0x1C);
                write_vec3(entry, 0xC0, player_pos);
                write_at<f32>(entry, 0xD0, script_vm_func_00287e4c(cur_pos, player_pos));
                write_at<s32>(entry, 0xBC, read_at<s32>(entry, 0xBC) + 1);
            }
            const s32 cc = read_at<s32>(entry, 0xCC) - 1;
            write_at<s32>(entry, 0xCC, cc);
            if (cc < 0 || read_at<u8>(entry, 0x13C) != 0u) {
                write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                write_at<u32>(entry, 0x84, 9u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            const f32 d0 = read_at<f32>(entry, 0xD0);
            write_at<f32>(
                entry, 0x2C, engine_func_0025382c(read_at<f32>(entry, 0x2C), d0, 15.0f));
            const f32 rad_d0 = d0 * 0.01745329238474369f;
            Vec3f look_pt = cur_pos;
            look_pt.x += script_vm_func_0028277c(rad_d0) * 100.0f;
            look_pt.z += script_vm_func_00282600(rad_d0) * 100.0f;
            look_pt.y += 25.0f;
            Vec3f p_base = base_pos;
            p_base.y += 25.0f;
            if (engine_func_0025b6e8(&p_base, &look_pt, nullptr) != -1) {
                write_at<s32>(work, 0x303C, read_at<s32>(work, 0x303C) - 1);
                write_at<u32>(entry, 0x84, 9u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            const f32 rad = read_at<f32>(entry, 0x2C) * 0.01745329238474369f;
            const f32 spd = read_at<f32>(entry, 0xB4);
            cur_pos.x += script_vm_func_0028277c(rad) * spd;
            cur_pos.z += script_vm_func_00282600(rad) * spd;
            cur_pos.y -= 5.0f;
            Vec3f snapped{};
            engine_func_0025387c(&cur_pos, &snapped, 0u);
            write_vec3(entry, 0x20, snapped);

            s16 timer = static_cast<s16>(read_at<s16>(entry, 0x138) - 1);
            write_at<s16>(entry, 0x138, timer);
            if (timer <= 0) {
                engine_func_00253814(read_vec3(entry, 0x20));
                const u32 r = engine_func_002c0bcc(2u);
                write_at<s16>(entry, 0x138, static_cast<s16>(r + 5u));
            }
            if (read_at<s32>(entry, 0x88) < 0x1E) {
                Vec3f eff = read_vec3(entry, 0x20);
                eff.y += 100.0f;
                engine_func_0025c064(read_at<void*>(entry, 0x168), eff);
            }
            break;
        }
        case 16: {
            maybe_reset_effect(entry);
            if (read_at<s32>(entry, 0x88) == 0) {
                write_vec3(entry, 0x40, read_vec3(entry, 0x20));
                write_at<s32>(entry, 0x4C, 10);
                engine_func_00253aa0(entry, 2u);
            }
            const s32 cnt = read_at<s32>(entry, 0x88) + 1;
            write_at<s32>(entry, 0x88, cnt);
            write_at<u32>(entry, 0x38, 1u);
            write_at<u32>(entry, 0x30, 5u);
            Vec3f pos = read_vec3(entry, 0x40);
            const s32 shake = read_at<s32>(entry, 0x4C);
            if (shake > 0) {
                const f32 delta = static_cast<f32>(shake);
                if ((cnt & 1) != 0) {
                    pos.x += delta;
                    pos.z += delta;
                } else {
                    pos.x -= delta;
                    pos.z -= delta;
                }
                write_at<s32>(entry, 0x4C, shake - 1);
            }
            write_vec3(entry, 0x20, pos);
            break;
        }
        case 17: {
            maybe_reset_effect(entry);
            if (check_and_clear_dispatch_flag(dispatch_ctx, entry)) {
                write_at<u32>(entry, 0x84, 18u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            if (engine_func_00253ba8(entry) != 0) {
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            break;
        }
        case 18: {
            maybe_reset_effect(entry);
            const s32 cnt = read_at<s32>(entry, 0x88) + 1;
            write_at<s32>(entry, 0x88, cnt);
            write_at<u32>(entry, 0x38, 1u);
            write_at<u32>(entry, 0x30, 6u);
            if (cnt <= 0x1E) {
                break;
            }
            u8* const clear_rec = ptr_at(
                dispatch_ctx, 0xF20u + static_cast<std::size_t>(i) * 0x14u);
            write_at<u8>(clear_rec, 0, static_cast<u8>(read_at<u8>(clear_rec, 0) & ~0x20u));
            const u32 slot = read_at<u32>(entry, 0x54);
            const u8* const slot_rec = cptr_at(dispatch_ctx, 0xF00u + slot * 0x14u);
            const Vec3f new_pos{
                static_cast<f32>(read_at<s16>(slot_rec, 0x2C)),
                static_cast<f32>(read_at<s16>(slot_rec, 0x2E)),
                static_cast<f32>(read_at<s16>(slot_rec, 0x30)),
            };
            const f32 new_yaw = static_cast<f32>(read_at<s16>(slot_rec, 0x32));
            if (read_at<s8>(slot_rec, 0x21) == read_at<s32>(work, 0x0C) &&
                read_at<s8>(slot_rec, 0x22) == read_at<s32>(work, 0x10)) {
                write_at<f32>(entry, 0x2C, new_yaw);
                write_at<s32>(entry, 0x88, 0);
                write_at<u32>(entry, 0x84, 3u);
                write_vec3(entry, 0x08, new_pos);
                write_vec3(entry, 0x14, new_pos);
                write_vec3(entry, 0x20, new_pos);
            } else {
                write_at<u32>(entry, 0x84, 19u);
                write_at<s32>(entry, 0x88, 0);
                write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(100u) + 30u));
                write_at<s32>(entry, 0x90, 0);
                write_at<s32>(entry, 0x16C, 0);
                write_at<s32>(entry, 0xA4, static_cast<s32>(engine_func_002c0bcc(150u) + 1u));
                write_at<u8>(entry, 0x13C, 0u);
                write_at<u8>(entry, 0x13D, 0u);
            }
            break;
        }
        case 19: {
            maybe_reset_effect(entry);
            const u32 slot = read_at<u32>(entry, 0x54);
            u8* const slot_rec = ptr_at(dispatch_ctx, 0xF00u + slot * 0x14u);
            const u8 flags = read_at<u8>(slot_rec, 0x20);
            if ((flags & 0x20u) == 0u) {
                break;
            }
            write_at<u8>(slot_rec, 0x20, static_cast<u8>(flags & ~0x20u));
            const Vec3f new_pos{
                static_cast<f32>(read_at<s16>(slot_rec, 0x2C)),
                static_cast<f32>(read_at<s16>(slot_rec, 0x2E)),
                static_cast<f32>(read_at<s16>(slot_rec, 0x30)),
            };
            const f32 new_yaw = static_cast<f32>(read_at<s16>(slot_rec, 0x32));
            if (read_at<s8>(slot_rec, 0x21) == read_at<s32>(work, 0x0C) &&
                read_at<s8>(slot_rec, 0x22) == read_at<s32>(work, 0x10)) {
                write_at<f32>(entry, 0x2C, new_yaw);
                write_at<s32>(entry, 0x88, 0);
                write_at<u32>(entry, 0x84, 3u);
                write_vec3(entry, 0x08, new_pos);
                write_vec3(entry, 0x14, new_pos);
                write_vec3(entry, 0x20, new_pos);
            }
            break;
        }
        case 20: {
            maybe_reset_effect(entry);
            write_at<s32>(entry, 0x88, read_at<s32>(entry, 0x88) + 1);
            const Vec3f cur_pos = read_vec3(entry, 0x20);
            write_at<u32>(entry, 0x30, 1u);
            write_at<u32>(entry, 0x38, 1u);
            write_at<u8>(entry, 0x13D, 1u);
            if (engine_func_00253ba8(entry) != 0) {
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
            const Vec3f player_pos = read_vec3(view_ptr, 0x1C);
            const f32 abs_dy = ((player_pos.y - cur_pos.y) < 0.0f)
                ? -(player_pos.y - cur_pos.y)
                : (player_pos.y - cur_pos.y);
            if (abs_dy < 120.0f &&
                engine_func_00287d54(player_pos, cur_pos) < 1500.0f &&
                check_los_and_step_forward(cur_pos, player_pos)) {
                enter_state6(work, entry);
            } else {
                write_at<u32>(entry, 0x84, 21u);
                write_at<s32>(entry, 0x88, 0);
            }
            break;
        }
        case 21: {
            maybe_reset_effect(entry);
            if (read_at<s32>(entry, 0x88) > 0x14 && engine_func_00253ba8(entry) != 0) {
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            write_at<u32>(entry, 0x38, 3u);
            write_at<u32>(entry, 0x30, 0u);
            if (read_at<s32>(entry, 0x88) == 0) {
                if (engine_func_002dfad4(entry) == 0u) {
                    write_at<u32>(entry, 0x84, 0u);
                    write_at<s32>(entry, 0x88, 0);
                    write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(30u) + 30u));
                    return;
                }
                write_at<u8>(entry, 0x13D, 1u);
            }
            if (read_at<s32>(entry, 0x88) == 1) {
                engine_func_00253aa0(entry, 0u);
            }
            const s32 cnt = read_at<s32>(entry, 0x88) + 1;
            write_at<s32>(entry, 0x88, cnt);
            if (cnt <= 0x14 + i * 2) {
                break;
            }
            const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
            if (check_los_and_step_forward(read_vec3(entry, 0x20), read_vec3(view_ptr, 0x1C))) {
                enter_state6(work, entry);
            } else {
                write_at<u32>(entry, 0x84, 0u);
                write_at<s32>(entry, 0x88, 0);
                write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(30u) + 30u));
            }
            break;
        }
        case 22: {
            if (read_at<s32>(work, 0x3038) >=
                read_global_at<s32>(kGlobalFieldState91CAddr, 0x1C4)) {
                write_at<u32>(entry, 0x84, 0u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            const f32 d = engine_func_00287d54(
                read_vec3(work, 0x14), read_vec3(entry, 0x20));
            if (d >= 1500.0f) {
                if (engine_func_002dfad4(entry) == 0u) {
                    write_at<u32>(entry, 0x84, 0u);
                    write_at<s32>(entry, 0x88, 0);
                    break;
                }
                write_at<s32>(entry, 0xA4, 0);
                write_at<s32>(work, 0x3038, read_at<s32>(work, 0x3038) + 1);
                write_at<u32>(entry, 0x30, 0u);
                write_at<u32>(entry, 0x84, 21u);
                write_at<s32>(entry, 0x88, 1);
                write_at<u32>(entry, 0x38, 3u);
                write_at<u8>(entry, 0x13D, 1u);
                spawn_enemy_model(work, entry, read_at<u32>(entry, 0x174));
            } else {
                write_at<s32>(entry, 0xA4, 0);
                write_at<s32>(work, 0x3038, read_at<s32>(work, 0x3038) + 1);
                write_at<u32>(entry, 0x84, 21u);
                write_at<s32>(entry, 0x88, 1);
                write_vec3(entry, 0x20, read_vec3(entry, 0x08));
                write_at<u32>(entry, 0x30, 0u);
                write_at<u32>(entry, 0x38, 3u);
                write_at<u8>(entry, 0x13D, 1u);
                spawn_enemy_model(work, entry, read_at<u32>(entry, 0x174));
            }
            break;
        }
        case 23:
        default:
            break;
        case 24: {
            maybe_reset_effect(entry);
            if (read_at<s32>(entry, 0x88) == 0) {
                if (read_at<s32>(work, 0x3038) >=
                    read_global_at<s32>(kGlobalFieldState91CAddr, 0x1C4)) {
                    break;
                }
                write_at<s32>(work, 0x3038, read_at<s32>(work, 0x3038) + 1);
                const u32 spawn_idx = read_at<u32>(entry, 0x174);
                u8* const spawn = ptr_at(
                    work, 0x304Cu + static_cast<std::size_t>(spawn_idx) * 8u);
                if (read_at<u8>(spawn, 5) != 0u) {
                    void* const cloned = engine_func_0028549c(read_at<void*>(spawn, 0), 0u);
                    write_at<void*>(entry, 0x178, cloned);
                    engine_func_002a06c8(cloned, 1u);
                    write_at<u8>(entry, 0x17D, 1u);
                } else {
                    write_at<void*>(entry, 0x178, read_at<void*>(spawn, 0));
                    write_at<u8>(spawn, 5, 1u);
                    write_at<u8>(entry, 0x17D, 0u);
                }
                write_at<u8>(entry, 0x17C, 1u);
                write_at<u32>(entry, 0x38, 3u);
                write_at<u32>(entry, 0x30, 0u);
                engine_func_00253aa0(entry, 0u);
            }
            const s32 cnt = read_at<s32>(entry, 0x88) + 1;
            write_at<s32>(entry, 0x88, cnt);
            if (cnt <= 10) {
                break;
            }
            if (engine_func_00253ba8(entry) != 0) {
                write_at<u32>(entry, 0x84, 16u);
                write_at<s32>(entry, 0x88, 0);
                break;
            }
            if (cnt > 20) {
                write_at<u32>(entry, 0x84, 0u);
                write_at<s32>(entry, 0x88, 0);
                write_at<s32>(entry, 0x8C, 0x270F);
                write_at<s32>(entry, 0x90, 0);
                write_at<u32>(entry, 0x38, 1u);
                write_at<s32>(entry, 0x16C, 0);
            }
            break;
        }
        case 25: {
            maybe_reset_effect(entry);
            if (read_at<s32>(entry, 0x88) == 0) {
                if (read_at<s32>(work, 0x3038) >=
                    read_global_at<s32>(kGlobalFieldState91CAddr, 0x1C4)) {
                    break;
                }
                write_at<s32>(work, 0x3038, read_at<s32>(work, 0x3038) + 1);
                const u32 spawn_idx = read_at<u32>(entry, 0x174);
                u8* const spawn = ptr_at(
                    work, 0x304Cu + static_cast<std::size_t>(spawn_idx) * 8u);
                if (read_at<u8>(spawn, 5) != 0u) {
                    void* const cloned = engine_func_0028549c(read_at<void*>(spawn, 0), 0u);
                    write_at<void*>(entry, 0x178, cloned);
                    engine_func_002a06c8(cloned, 1u);
                    write_at<u8>(entry, 0x17D, 1u);
                } else {
                    write_at<void*>(entry, 0x178, read_at<void*>(spawn, 0));
                    write_at<u8>(spawn, 5, 1u);
                    write_at<u8>(entry, 0x17D, 0u);
                }
                write_at<u8>(entry, 0x17C, 1u);
            }
            const s32 cnt = read_at<s32>(entry, 0x88) + 1;
            write_at<s32>(entry, 0x88, cnt);
            write_at<u32>(entry, 0x30, 3u);
            write_at<u32>(entry, 0x38, 1u);
            const s32 dur = static_cast<s32>(read_at<f32>(entry, 0x124));
            if (cnt <= dur) {
                const Vec3f step = read_vec3(entry, 0x128);
                const Vec3f orig = read_vec3(entry, 0x104);
                const f32 t = static_cast<f32>(cnt);
                Vec3f pos{
                    orig.x + step.x * t,
                    orig.y + step.y * t,
                    orig.z + step.z * t,
                };
                const f32 arc_ang = (180.0f / read_at<f32>(entry, 0x124)) * t *
                                    0.01745329238474369f;
                pos.y += script_vm_func_0028277c(arc_ang) * read_at<f32>(entry, 0x134);
                write_vec3(entry, 0x20, pos);
            } else {
                write_vec3(entry, 0x20, read_vec3(entry, 0x114));
            }

            const s32 land_t = dur - 4;
            if (cnt >= land_t) {
                const Vec3f cur_pos = read_vec3(entry, 0x20);
                const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
                const Vec3f player_pos = read_vec3(view_ptr, 0x1C);
                const f32 d = engine_func_00287d54(player_pos, cur_pos);
                const f32 inv_d = 1.0f / d;
                const f32 yaw = ui_func_002820a4(
                                    (player_pos.x - cur_pos.x) * inv_d,
                                    (player_pos.z - cur_pos.z) * inv_d) *
                                57.3248405456543f;
                write_at<f32>(
                    entry, 0x2C, engine_func_0025382c(read_at<f32>(entry, 0x2C), yaw, 10.0f));
            } else {
                write_at<f32>(
                    entry, 0x2C,
                    engine_func_0025382c(
                        read_at<f32>(entry, 0x2C), read_at<f32>(entry, 0x120), 2.0f));
            }
            if (cnt == land_t) {
                engine_func_002df8d4(read_vec3(entry, 0x114));
            }
            if (cnt == dur) {
                script_vm_func_00287c44(15, 30, 0);
            }
            if (cnt == 4) {
                engine_func_00253aa0(entry, 1u);
            }
            if (cnt > dur) {
                const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
                if (check_los_and_step_forward(read_vec3(entry, 0x20), read_vec3(view_ptr, 0x1C))) {
                    enter_state6(work, entry);
                } else {
                    write_at<u32>(entry, 0x84, 0u);
                    write_at<s32>(entry, 0x88, 0);
                    write_at<s32>(entry, 0x8C, 10);
                }
            }
            break;
        }
        }
    }

    const u8* const view_ptr = read_global_ptr(kGlobalViewPlayerPtrAddr);
    const Vec3f player_pos = read_vec3(view_ptr, 0x1C);
    for (s32 i = 0; i < 32; ++i) {
        u8* const entry = ptr_at(work, 0x34u + static_cast<std::size_t>(i) * 0x180u);
        if (read_at<u8>(entry, 0x00) != 0u) {
            const f32 dist = engine_func_00287d54(player_pos, read_vec3(entry, 0x20));
            write_at<f32>(entry, 0x3C, dist);
        }
    }
}
