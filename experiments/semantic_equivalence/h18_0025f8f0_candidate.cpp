#include "types.h"
#include <cstddef>
#include <cstdint>

struct UiMiniMapWork;

namespace {

constexpr u32 kGlobal00435E00Addr = 0x00435E00u;
constexpr u32 kGlobal0044EA00PtrAddr = 0x0044EA00u;

constexpr u32 kColorHighlight = 0xDC0F14FFu;
constexpr u32 kColorCyan = 0x6EF0FFFFu;

constexpr f32 kOneSeventh = 0.1428571492433548f;   // 0x3E124925
constexpr f32 kOneEighth = 0.125f;                 // 0x3E000000
constexpr f32 kOneTwelfth = 0.0833333358168602f;   // 0x3DAAAAAB
constexpr f32 kScale09 = 0.8999999761581421f;      // 0x3F666666
constexpr f32 kHalfPi = 1.5707963705062866f;       // 0x3FC90FDB
constexpr f32 kOneFifteenth = 0.06666667014360428f;// 0x3D888889
constexpr f32 kRadToTable = 40.7436637878418f;     // 0x4222F983
constexpr f32 kHudTextScale = 0.72265625f;         // 0x3F390000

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

inline u8* read_global_ptr(u32 addr) {
    return *reinterpret_cast<u8* const*>(static_cast<std::uintptr_t>(addr));
}

// External callee wrappers (pinned VAs)
inline u32 func_00257890(s32 a0, s32 a1) {
    return reinterpret_cast<u32 (*)(s32, s32)>(0x00257890u)(a0, a1);
}

inline s32 func_00262664(const u8* a0) {
    return reinterpret_cast<s32 (*)(const u8*)>(0x00262664u)(a0);
}

inline s32 func_00269e54(const u8* a0) {
    return reinterpret_cast<s32 (*)(const u8*)>(0x00269E54u)(a0);
}

inline s32 func_0026e910(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    return reinterpret_cast<s32 (*)(s32, s32, s32, s32, s32)>(0x0026E910u)(
        a0, a1, a2, a3, a4);
}

inline void func_002889f8(s32 a0, s32 a1, s32 a2, s32 a3) {
    reinterpret_cast<void (*)(s32, s32, s32, s32)>(0x002889F8u)(a0, a1, a2, a3);
}

inline void func_00288aac(s32 a0, s32 a1, s32 a2) {
    reinterpret_cast<void (*)(s32, s32, s32)>(0x00288AACu)(a0, a1, a2);
}

inline void func_00288b10(
    s32 a0, s32 a1, s32 a2, s32 a3,
    s32 s0, s32 s1, s32 s2, s32 s3, s32 s4, s32 s5, s32 s6, s32 s7) {
    reinterpret_cast<void (*)(
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32)>(0x00288B10u)(
        a0, a1, a2, a3, s0, s1, s2, s3, s4, s5, s6, s7);
}

inline s32 func_00289010(s32 a0, s32 a1) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x00289010u)(a0, a1);
}

inline s32 func_00289044(s32 a0, s32 a1) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x00289044u)(a0, a1);
}

inline s32 func_0028de4c(s32 a0) {
    return reinterpret_cast<s32 (*)(s32)>(0x0028DE4Cu)(a0);
}

inline void func_0028f2ec(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, s32)>(0x0028F2ECu)(
        a0, a1, a2, a3, a4);
}

inline u8* func_00293c98() {
    return reinterpret_cast<u8* (*)()>(0x00293C98u)();
}

inline s32 func_002941b4(s32 a0, s32 a1) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x002941B4u)(a0, a1);
}

inline void ui_scissor_set_rect(s32 x, s32 y, s32 w, s32 h, s32 flag) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, s32)>(0x0029A418u)(
        x, y, w, h, flag);
}

inline void func_0029a504(void* obj) {
    reinterpret_cast<void (*)(void*)>(0x0029A504u)(obj);
}

inline const u8* func_002a89e4(s32 idx) {
    return reinterpret_cast<const u8* (*)(s32)>(0x002A89E4u)(idx);
}

inline u32 func_002b0788(s32 a0) {
    return reinterpret_cast<u32 (*)(s32)>(0x002B0788u)(a0);
}

inline void func_002b2808(void* obj, s16 x, s16 y) {
    reinterpret_cast<void (*)(void*, s16, s16)>(0x002B2808u)(obj, x, y);
}

inline const u8* func_002b66ec() {
    return reinterpret_cast<const u8* (*)()>(0x002B66ECu)();
}

inline void func_002b6a98(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, s32)>(0x002B6A98u)(
        a0, a1, a2, a3, a4);
}

inline void func_002b6c80(s32 a0, s32 a1, s32 a2, s32 a3) {
    reinterpret_cast<void (*)(s32, s32, s32, s32)>(0x002B6C80u)(a0, a1, a2, a3);
}

inline const u8* func_002b6d94(s32 a0, u32 a1) {
    return reinterpret_cast<const u8* (*)(s32, u32)>(0x002B6D94u)(a0, a1);
}

inline s32 func_002b6e10() {
    return reinterpret_cast<s32 (*)()>(0x002B6E10u)();
}

inline const u8* func_002b6e60() {
    return reinterpret_cast<const u8* (*)()>(0x002B6E60u)();
}

inline s32 func_002b7118(const char* s, s32 a1) {
    return reinterpret_cast<s32 (*)(const char*, s32)>(0x002B7118u)(s, a1);
}

inline f32 func_002b740c(f32 x) {
    return reinterpret_cast<f32 (*)(f32)>(0x002B740Cu)(x);
}

inline const char* func_002bd13c(u32 a0) {
    return reinterpret_cast<const char* (*)(u32)>(0x002BD13Cu)(a0);
}

inline const char* func_002bd258(u32 a0) {
    return reinterpret_cast<const char* (*)(u32)>(0x002BD258u)(a0);
}

inline const char* func_002bd3ec() {
    return reinterpret_cast<const char* (*)()>(0x002BD3ECu)();
}

inline void func_002be16c(
    s32 a0, s32 a1, s32 a2, s32 a3, s32 s0, s32 s1, const char* s2) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, s32, s32, const char*)>(0x002BE16Cu)(
        a0, a1, a2, a3, s0, s1, s2);
}

inline void func_002be4dc(u32 color) {
    reinterpret_cast<void (*)(u32)>(0x002BE4DCu)(color);
}

inline void func_002be77c(
    s32 a0, s32 a1, const char* fmt, f32 s0, f32 s1, f32 s2, f32 s3, f32 s4) {
    reinterpret_cast<void (*)(s32, s32, const char*, f32, f32, f32, f32, f32)>(
        0x002BE77Cu)(a0, a1, fmt, s0, s1, s2, s3, s4);
}

// Thumb variadic sprintf at 0x002BE7FC (+1 for Thumb interworking)
inline void func_002be7fc_int(char* buf, const char* fmt, s32 val) {
    reinterpret_cast<void (*)(char*, const char*, s32)>(0x002BE7FDu)(buf, fmt, val);
}

inline void func_002be7fc_str(char* buf, const char* fmt, const char* val) {
    reinterpret_cast<void (*)(char*, const char*, const char*)>(0x002BE7FDu)(
        buf, fmt, val);
}

inline void func_002be7fc_raw(char* buf, const char* str) {
    reinterpret_cast<void (*)(char*, const char*)>(0x002BE7FDu)(buf, str);
}

inline void func_002beae4(
    s32 a0, s32 a1, s32 a2, s32 a3,
    s32 s0, s32 s1, s32 s2, s32 s3, s32 s4, s32 s5, s32 s6, s32 s7, s32 s8) {
    reinterpret_cast<void (*)(
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32)>(0x002BEAE4u)(
        a0, a1, a2, a3, s0, s1, s2, s3, s4, s5, s6, s7, s8);
}

inline void func_002bef14() {
    reinterpret_cast<void (*)()>(0x002BEF14u)();
}

inline s32 func_002bef70(const void* obj) {
    return reinterpret_cast<s32 (*)(const void*)>(0x002BEF70u)(obj);
}

inline s32 func_002bef7c(const void* obj) {
    return reinterpret_cast<s32 (*)(const void*)>(0x002BEF7Cu)(obj);
}

inline void ui_sprite_draw_panel_direct(
    s32 type, s32 group, s32 id, s32 x, s32 y, s32 flag) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, s32, s32)>(0x002BF460u)(
        type, group, id, x, y, flag);
}

inline void func_002bf558(s32 a0, s32 a1, s32 a2, s32 a3, s32 s0, s32 s1) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, s32, s32)>(0x002BF558u)(
        a0, a1, a2, a3, s0, s1);
}

inline const u8* camp_func_002bf6d0(s32 group, s32 id) {
    return reinterpret_cast<const u8* (*)(s32, s32)>(0x002BF6D0u)(group, id);
}

inline void ui_sprite_set_global_alpha(f32 alpha) {
    reinterpret_cast<void (*)(f32)>(0x002BF710u)(alpha);
}

inline u32 battle_func_002c5fa4(s32 a0, s32 a1, s32 a2) {
    return reinterpret_cast<u32 (*)(s32, s32, s32)>(0x002C5FA4u)(a0, a1, a2);
}

// Shared helper for updating cached GPU state blocks at g_render+0x12AC and g_render+0x130C
inline void update_gpu_state_slot(std::size_t block_offset, u32 value) {
    u8* const g_render = read_global_ptr(kGlobal0044EA00PtrAddr);
    u8* const block = g_render + block_offset;
    const s32 idx = read_at<s32>(block, 0x00);
    u32* const slot_ptr = reinterpret_cast<u32*>(block + 0x08 + (idx << 2));
    const u32 prev = *slot_ptr;
    *slot_ptr = value;
    const u8 dirty = read_at<u8>(block, 0x18);
    if (dirty != 0 || prev != value) {
        using CallbackFn = void (*)(u32);
        const CallbackFn fn = read_at<CallbackFn>(block, 0x1C);
        fn(value);
        write_at<u8>(block, 0x18, 0);
    }
}

inline void set_render_mode(u32 mode) {
    update_gpu_state_slot(0x130Cu, mode);
}

inline void set_render_color(u32 color) {
    update_gpu_state_slot(0x12ACu, color);
}

inline void set_scissor_from_layout(const u8* layout, s32 x_off, s32 y_off, s32 shrink_y) {
    const u8* const dim = read_at<const u8*>(layout, 0x0C);
    const s32 lx = read_at<s16>(layout, 0x08) + x_off;
    const s32 ly = read_at<s16>(layout, 0x0A) + y_off;
    const s32 lw = read_at<s16>(dim, 0x00);
    const s32 lh = read_at<s16>(dim, 0x02) - shrink_y;
    ui_scissor_set_rect(lx, ly, lw, lh, 1);
}

inline u16 get_slot_status_mask(const u8* w, s32 slot, const u8* w_slot2) {
    if (slot == 0) {
        return read_at<u16>(func_002b66ec(), 0x72);
    }
    const s16 demon_idx = read_at<s16>(w_slot2, 0x38F4);
    if (demon_idx >= 0) {
        return read_at<u16>(func_002a89e4(demon_idx), 0x44);
    }
    (void)w;
    return 0;
}

inline f32 compute_shake_step(s32 count, f32* cur_shake, s32* out_val, f32 scale_factor) {
    const f32 angle = static_cast<f32>(0x0F - count) * kHalfPi * kOneFifteenth * kRadToTable;
    const f32 sin_val = func_002b740c(angle);
    f32 cur = *cur_shake * scale_factor;
    if ((count & 1) != 0) {
        cur = -cur;
    }
    *out_val = static_cast<s32>(cur);
    const f32 next = (1.0f - sin_val) * 8.0f;
    *cur_shake = next;
    return next;
}

} // namespace

namespace smt4::ui {

void Ui_MiniMapRender(UiMiniMapWork* work, s32 a1, s32 a2, s32 a3, s32 a4) {
    u8* const w = reinterpret_cast<u8*>(work);
    u8* const w3000 = w + 0x3000;
    if (read_at<u8>(w3000, 0x84) != 0) {
        a2 = 1;
    }

    s32 shrink_y = a3 << 3;
    if (shrink_y > 0x28) {
        shrink_y = 0x28;
    }

    const s32 base_x = read_at<s32>(w, 0x3884);
    s32 max_hp = 0;
    const s32 base_y = read_at<s32>(w, 0x3888);
    s32 max_mp = 0;

    u8* const w3800 = w + 0x3800;
    u8* const w9f8 = w + 0x9F8;
    u8* const w12b8 = w + 0x12B8;
    const s32 half_shrink_y = shrink_y / 2;

    f32 cur_alpha = 1.0f;

    for (s32 slot = 0; slot < 4; ++slot) {
        cur_alpha = 1.0f;
        if (a2 == 0 && read_at<s32>(w3000, 0x5C) != slot) {
            cur_alpha = 0.5f;
        }
        ui_sprite_set_global_alpha(cur_alpha);

        const u8* const l_slot = camp_func_002bf6d0(0x15, slot + 0x36);
        u8* const slot_base = w + slot * 0x8C;
        u8* const pos_obj = slot_base + 0x73C;

        const s32 pos_x = func_002bef7c(pos_obj);
        const s32 pos_y = func_002bef70(pos_obj);
        const s32 base_ox = func_002bef7c(w12b8);
        const s32 base_oy = func_002bef70(w12b8);
        s32 sx = pos_x + read_at<s16>(l_slot, 0x08) + base_ox + base_x;
        s32 sy = pos_y + read_at<s16>(l_slot, 0x0A) + base_oy + base_y;

        u8* const slot_5900 = w + slot + 0x5900;
        if (read_at<u8>(slot_5900, 0x25) != 0) {
            const u8* const l_anim = camp_func_002bf6d0(0x15, slot + 0x46);
            const s32 anim_val = read_at<s32>(w, slot * 4 + 0x592C);
            const u8* const anim_dim = read_at<const u8*>(l_anim, 0x0C);
            if (anim_val < 7) {
                const u16 h = read_at<u16>(anim_dim, 0x02);
                const s32 step = static_cast<s32>(h) / 7;
                cur_alpha = 1.0f - static_cast<f32>(anim_val) * kOneSeventh;
                sy += step * anim_val;
            } else if (anim_val < 0x16) {
                cur_alpha = 0.0f;
                sy += read_at<s16>(anim_dim, 0x02);
            } else if (anim_val < 0x1E) {
                const s32 h = read_at<s16>(anim_dim, 0x02);
                const s32 delta = h + (h / 8) * (0x16 - anim_val);
                if (read_at<u8>(slot_5900, 0x4A) != 0) {
                    sy += delta;
                } else {
                    sy -= delta;
                }
                cur_alpha = static_cast<f32>(anim_val - 0x16) * kOneEighth;
            }
            ui_sprite_set_global_alpha(cur_alpha);
            set_render_mode(3);
            set_scissor_from_layout(l_anim, 0, 0, shrink_y);
        }

        const bool hide_empty = (read_at<u8>(w, slot + 0x38D1) != 0 && slot > 0);
        if (hide_empty) {
            if (a1 != 0) {
                const u8* const l_3a = camp_func_002bf6d0(0x15, 0x3A);
                set_render_mode(3);
                set_scissor_from_layout(l_3a, sx, sy, shrink_y);
                set_render_color(battle_func_002c5fa4(6, 1, 0));
                ui_sprite_draw_panel_direct(2, 0x15, 0x3A, sx, sy, 6);
                set_render_color(battle_func_002c5fa4(6, 7, 0));

                const u8* const l_45 = camp_func_002bf6d0(0x15, 0x45);
                const u8* const dim_45 = read_at<const u8*>(l_45, 0x0C);
                const s32 px = sx + read_at<s16>(l_45, 0x08) + read_at<s16>(dim_45, 0x00) / 2;
                const s32 py = sy + read_at<s16>(l_45, 0x0A) + read_at<s16>(dim_45, 0x02) / 2 - half_shrink_y;
                ui_sprite_draw_panel_direct(2, 0x15, 0x1B, px, py, 0x0B);
                set_render_mode(0);
            } else {
                set_render_color(battle_func_002c5fa4(6, 1, 0));
                ui_sprite_draw_panel_direct(2, 0x15, 0x00, sx, sy, 6);
                set_render_color(battle_func_002c5fa4(6, 7, 0));

                const u8* const l_35 = camp_func_002bf6d0(0x15, 0x35);
                const s32 px = sx + read_at<s16>(l_35, 0x08) + ((read_at<u16>(l_35, 0x04) & 0x7FFFu) >> 1);
                const s32 py = sy + read_at<s16>(l_35, 0x0A) + ((read_at<u16>(l_35, 0x06) & 0x7FFFu) >> 1);
                ui_sprite_draw_panel_direct(2, 0x15, 0x1B, px, py, 0x0B);
            }
        } else {
            if (a1 != 0) {
                const u8* const l_3a = camp_func_002bf6d0(0x15, 0x3A);
                if (read_at<u8>(slot_5900, 0x25) == 0) {
                    set_render_mode(3);
                    set_scissor_from_layout(l_3a, sx, sy, shrink_y);
                }
                set_render_color(battle_func_002c5fa4(6, 1, 0));
                ui_sprite_draw_panel_direct(2, 0x15, 0x3A, sx, sy, 6);
                set_render_color(battle_func_002c5fa4(6, 7, 0));

                if (read_at<u8>(w, slot + 0x38CC) != 0) {
                    if (slot != 0) {
                        u8* const obj_9f8 = slot_base + 0x9F8;
                        if (read_at<s8>(obj_9f8, 0x8A) != 0) {
                            const u8* const l_45 = camp_func_002bf6d0(0x15, 0x45);
                            u8* const obj_c28 = slot_base + 0xC28;
                            const s32 cx = func_002bef7c(obj_c28);
                            const s32 cy = func_002bef70(obj_c28);
                            ui_sprite_set_global_alpha(read_at<f32>(obj_c28, 0x20));
                            const u8* const dim_45 = read_at<const u8*>(l_45, 0x0C);
                            const s32 px = sx + read_at<s16>(l_45, 0x08) + cx + read_at<s16>(dim_45, 0x00) / 2;
                            const s32 py = sy + read_at<s16>(l_45, 0x0A) + cy + read_at<s16>(dim_45, 0x02) / 2;
                            ui_sprite_draw_panel_direct(2, 0x15, 0x1B, px, py, 0x1F);
                            ui_sprite_set_global_alpha(1.0f);
                        }
                        cur_alpha = read_at<f32>(obj_9f8, 0x20);
                        ui_sprite_set_global_alpha(cur_alpha);
                    } else {
                        cur_alpha = read_at<f32>(w9f8, 0x20);
                        ui_sprite_set_global_alpha(cur_alpha);
                        if (read_at<u8>(w3800, 0xD1) != 0) {
                            cur_alpha = read_at<f32>(w9f8, 0x20);
                            ui_sprite_set_global_alpha(cur_alpha);
                        }
                    }
                } else if (slot == 0 && read_at<u8>(w3800, 0xD1) != 0) {
                    cur_alpha = read_at<f32>(w9f8, 0x20);
                    ui_sprite_set_global_alpha(cur_alpha);
                }

                ui_sprite_draw_panel_direct(2, 0x15, 0x3B, sx, sy, 0x0B);
                ui_sprite_draw_panel_direct(2, 0x15, 0x3C, sx, sy, 0x0B);
                ui_sprite_draw_panel_direct(2, 0x15, 0x3D, sx, sy, 0x0B);
                ui_sprite_draw_panel_direct(2, 0x15, 0x3E, sx, sy - shrink_y, 0x0B);
                if (read_at<u8>(slot_5900, 0x25) == 0) {
                    set_render_mode(0);
                }
            } else {
                set_render_color(battle_func_002c5fa4(6, 1, 0));
                ui_sprite_draw_panel_direct(2, 0x15, 0x00, sx, sy, 6);
                set_render_color(battle_func_002c5fa4(6, 7, 0));

                if (read_at<u8>(w, slot + 0x38CC) != 0) {
                    if (slot != 0) {
                        u8* const obj_9f8 = slot_base + 0x9F8;
                        if (read_at<s8>(obj_9f8, 0x8A) != 0) {
                            const u8* const l_35 = camp_func_002bf6d0(0x15, 0x35);
                            u8* const obj_c28 = slot_base + 0xC28;
                            const s32 cx = func_002bef7c(obj_c28);
                            const s32 cy = func_002bef70(obj_c28);
                            ui_sprite_set_global_alpha(read_at<f32>(obj_c28, 0x20));
                            const u8* const dim_35 = read_at<const u8*>(l_35, 0x0C);
                            const s32 px = sx + read_at<s16>(l_35, 0x08) + cx + read_at<s16>(dim_35, 0x00) / 2;
                            const s32 py = sy + read_at<s16>(l_35, 0x0A) + cy + read_at<s16>(dim_35, 0x02) / 2;
                            ui_sprite_draw_panel_direct(2, 0x15, 0x1B, px, py, 0x1F);
                            ui_sprite_set_global_alpha(1.0f);
                        }
                        cur_alpha = read_at<f32>(obj_9f8, 0x20);
                        ui_sprite_set_global_alpha(cur_alpha);
                    } else {
                        cur_alpha = read_at<f32>(w9f8, 0x20);
                        ui_sprite_set_global_alpha(cur_alpha);
                    }
                }
                if (read_at<u8>(w3800, 0xD1) != 0 && slot == 0) {
                    cur_alpha = read_at<f32>(w9f8, 0x20);
                    ui_sprite_set_global_alpha(cur_alpha);
                }

                ui_sprite_draw_panel_direct(2, 0x15, 0x01, sx, sy, 0x0B);
                ui_sprite_draw_panel_direct(2, 0x15, 0x02, sx, sy, 0x0B);
                ui_sprite_draw_panel_direct(2, 0x15, 0x03, sx, sy, 0x0B);
                ui_sprite_draw_panel_direct(2, 0x15, 0x04, sx, sy, 0x0B);
            }

            ui_sprite_draw_panel_direct(2, 0x15, 0x06, sx, sy, 0x0E);
            ui_sprite_draw_panel_direct(2, 0x15, 0x07, sx, sy, 0x0E);
            ui_sprite_draw_panel_direct(2, 0x15, 0x08, sx, sy, 0x0E);
            ui_sprite_draw_panel_direct(2, 0x15, 0x09, sx, sy, 0x0E);

            u8* const w_slot2 = w + slot * 2;
            u8* const sb = w_slot2 + 0x3800;

            s32 hp_off = 0;
            s32 mp_off = 0;
            if (read_at<u8>(w, slot + 0x37BC) != 0) {
                hp_off = static_cast<s16>(read_at<s32>(w, slot * 4 + 0x37C8));
                mp_off = static_cast<s16>(read_at<s32>(w, slot * 4 + 0x37DC));
                if (read_at<u8>(w, slot + 0x3804) == 0) {
                    hp_off = static_cast<s16>(-hp_off);
                    mp_off = static_cast<s16>(-mp_off);
                }
            }

            char lv_buf[16];
            func_002be7fc_int(lv_buf, "%d", read_at<s16>(sb, 0xEA));

            char name_buf[40];
            s32 var_d4 = 0;
            if (slot == 0) {
                const u8* const p = func_002b66ec();
                max_hp = static_cast<s16>(func_00262664(p));
                max_mp = read_at<s16>(p, 0x1E);
                func_002be7fc_str(name_buf, "%s", func_002bd3ec());
                var_d4 = func_00289044(max_hp, -1);
            } else {
                if (read_at<s16>(sb, 0xF4) >= 0) {
                    const u8* const slot_604 = w + slot * 0x604;
                    const u8* unit = nullptr;
                    if (read_at<u16>(slot_604, 0x3946) == 0) {
                        unit = func_002a89e4(read_at<s16>(sb, 0xF4));
                    } else {
                        unit = slot_604 + 0x3900;
                        write_at<u16>(sb, 0xD6, read_at<u16>(unit, 0x2A));
                        write_at<u16>(sb, 0xE0, read_at<u16>(unit, 0x2C));
                    }
                    max_hp = static_cast<s16>(func_00269e54(unit));
                    max_mp = read_at<s16>(unit, 0x10);
                    func_002be7fc_str(name_buf, "%s", func_002bd258(read_at<u16>(unit, 0x46)));
                    var_d4 = func_00289044(max_hp, read_at<u16>(unit, 0x46));
                }
            }

            u8* const w_slot4 = w + slot * 4;
            const s32 hp_delta = read_at<s32>(w_slot4, 0x3460);
            const s32 hp_cur = read_at<s16>(sb, 0xD6);
            const s32 hp_target = read_at<s32>(w_slot4, 0x37F0);
            if (hp_delta > 0) {
                func_002beae4(
                    hp_cur, max_hp, hp_delta, 0,
                    0x15, 0x0A, 0x0D, 0x0C, 0x0B, sx, sy, 0x15, 0);
            } else if (hp_delta < 0) {
                func_002beae4(
                    hp_cur, max_hp, hp_delta, 0,
                    0x15, 0x0A, 0x0D, 0x0C, 0x0B, sx, sy, 0x15, 0);
            } else {
                func_002beae4(
                    hp_cur, max_hp, hp_off, hp_target,
                    0x15, 0x0A, 0x0D, 0x0C, 0x0B, sx, sy, 0x15, 0);
            }

            const s32 mp_delta = read_at<s32>(w_slot4, 0x3470);
            const s32 mp_cur = read_at<s16>(sb, 0xE0);
            const s32 mp_target = read_at<s32>(w_slot4, 0x37F0);
            if (mp_delta != 0) {
                func_00288b10(
                    mp_cur, max_mp, mp_delta, 0,
                    0x15, 0x0E, 0x10, 0x0F, sx, sy, 0x15, 0);
            } else {
                func_00288b10(
                    mp_cur, max_mp, mp_off, mp_target,
                    0x15, 0x0E, 0x10, 0x0F, sx, sy, 0x15, 0);
            }

            s32 hp_disp = static_cast<s16>(read_at<u16>(sb, 0xD6) + hp_off);
            if (hp_disp > max_hp) {
                hp_disp = max_hp;
            }
            if (hp_disp < 0) {
                hp_disp = 0;
            }
            char hp_buf[16];
            func_002be7fc_int(hp_buf, "%d", hp_disp);

            s32 mp_disp = static_cast<s16>(read_at<u16>(sb, 0xE0) + mp_off);
            if (mp_disp > max_mp) {
                mp_disp = max_mp;
            }
            if (mp_disp < 0) {
                mp_disp = 0;
            }
            char mp_buf[16];
            func_002be7fc_int(mp_buf, "%d", mp_disp);

            const u8* const l_1c = camp_func_002bf6d0(0x15, 0x1C);
            const s32 name_w = func_002b7118(name_buf, 1);
            const u8* const dim_1c = read_at<const u8*>(l_1c, 0x0C);
            const s32 name_x = sx + (read_at<s16>(dim_1c, 0x00) - name_w) / 2 + read_at<s16>(l_1c, 0x08);
            const s32 name_y = sy + read_at<s16>(l_1c, 0x0A);
            func_002be77c(
                1, -1, name_buf,
                static_cast<f32>(name_x), static_cast<f32>(name_y),
                kScale09, 0.0f, cur_alpha);

            if (func_00289010(hp_disp, max_hp) != 0) {
                func_002be4dc(kColorHighlight);
            } else if (var_d4 != 0) {
                func_002be4dc(kColorCyan);
            }

            ui_sprite_set_global_alpha(cur_alpha);
            const u8* const l_20 = camp_func_002bf6d0(0x15, 0x20);
            func_002be16c(
                0,
                sx + read_at<s16>(l_20, 0x08),
                sy + read_at<s16>(l_20, 0x0A),
                1, 4, 0x10, hp_buf);
            func_002bef14();

            const u8* const l_24 = camp_func_002bf6d0(0x15, 0x24);
            func_002be16c(
                0,
                sx + read_at<s16>(l_24, 0x08),
                sy + read_at<s16>(l_24, 0x0A),
                1, 4, 0x10, mp_buf);

            const u8* const l_bar = camp_func_002bf6d0(0x15, a1 != 0 ? 0x43 : 0x33);
            if (read_at<u8>(slot_5900, 0x25) != 0) {
                const u8* const l_46 = camp_func_002bf6d0(0x15, slot + 0x46);
                const s32 y_46 = read_at<s16>(l_46, 0x0A) + read_at<s16>(read_at<const u8*>(l_46, 0x0C), 0x02);
                const s32 y_bar = read_at<s16>(l_bar, 0x0A) + sy;
                if (y_46 > y_bar) {
                    s32 h_bar = read_at<s16>(read_at<const u8*>(l_bar, 0x0C), 0x02);
                    if (y_bar + h_bar > y_46) {
                        h_bar = y_46 - y_bar;
                    }
                    set_render_mode(0);
                    set_render_mode(3);
                    ui_scissor_set_rect(
                        read_at<s16>(l_bar, 0x08) + sx,
                        y_bar,
                        read_at<s16>(read_at<const u8*>(l_bar, 0x0C), 0x00),
                        h_bar - shrink_y,
                        1);
                }
            } else {
                set_render_mode(3);
                set_scissor_from_layout(l_bar, sx, sy, shrink_y);
            }

            s32 shake_x = 0;
            s32 shake_y = 0;
            const s32 shake_cnt = read_at<s32>(w_slot4, 0x385C);
            if (shake_cnt > 0) {
                f32 cur_s = read_at<f32>(w_slot4, 0x3870);
                compute_shake_step(shake_cnt, &cur_s, &shake_x, 1.0f);
                shake_y = shake_x;
                write_at<f32>(w_slot4, 0x3870, cur_s);
            }

            const s32 badge_target = read_at<s32>(w_slot4, 0x351C);
            s32 badge_idx = 0;
            for (s32 bit = 1; bit < 0x0B; ++bit) {
                const u16 mask = get_slot_status_mask(w, slot, w_slot2);
                if ((mask & (1u << bit)) != 0) {
                    if (badge_target == badge_idx) {
                        func_002be4dc(func_002b0788(static_cast<s16>(bit)));
                        break;
                    }
                    badge_idx = static_cast<u16>(badge_idx + 1);
                }
            }

            const u8* const l_44 = camp_func_002bf6d0(0x15, 0x44);
            if (slot == 0) {
                func_0028f2ec(
                    -1,
                    sx + shake_x + read_at<s16>(l_44, 0x08),
                    sy + shake_y + read_at<s16>(l_44, 0x0A),
                    0x15,
                    1);
            } else {
                const s32 icon_id = read_at<s32>(w_slot4, 0x340C);
                if (icon_id > 0 && func_002941b4(static_cast<s16>(icon_id), 1) != 0) {
                    func_0028f2ec(
                        static_cast<s16>(icon_id),
                        sx + shake_x + read_at<s16>(l_44, 0x08),
                        sy + shake_y + read_at<s16>(l_44, 0x0A),
                        0x15,
                        1);
                }
            }

            u8* const st_5900 = w_slot2 + 0x5900;
            const u16 st_50 = read_at<u16>(st_5900, 0x50);
            if (st_50 != 0) {
                if (st_50 == 5) {
                    const u16 mask = get_slot_status_mask(w, slot, w_slot2);
                    if ((mask & 0x10u) != 0) {
                        ui_sprite_set_global_alpha(1.0f);
                        set_render_color(battle_func_002c5fa4(6, 1, 0));

                        const u8* const g_col = reinterpret_cast<const u8*>(static_cast<std::uintptr_t>(kGlobal00435E00Addr));
                        const u8 r_in = read_at<u8>(g_col, 0);
                        const u8 g_in = read_at<u8>(g_col, 1);
                        const u8 b_in = read_at<u8>(g_col, 2);
                        const f32 mul = read_at<f32>(g_col, 8);
                        const u8 r_dst = static_cast<u8>(static_cast<u32>(static_cast<f32>(r_in) * mul) & 0xFFu);
                        const u8 g_dst = static_cast<u8>(static_cast<u32>(static_cast<f32>(g_in) * mul) & 0xFFu);
                        const u8 b_dst = static_cast<u8>(static_cast<u32>(static_cast<f32>(b_in) * mul) & 0xFFu);
                        const s32 denom = read_at<s32>(g_col, 4);
                        const u16 phase = read_at<u16>(st_5900, 0x5A);

                        const u32 r_out = static_cast<u32>(func_0026e910(r_dst, r_in, denom, phase, 0)) & 0xFFu;
                        const u32 g_out = static_cast<u32>(func_0026e910(g_dst, g_in, denom, phase, 0)) & 0xFFu;
                        const u32 b_out = static_cast<u32>(func_0026e910(b_dst, b_in, denom, phase, 0)) & 0xFFu;
                        const u32 a_out = read_at<u8>(g_col, 3);
                        func_002be4dc((r_out << 24) | (g_out << 16) | (b_out << 8) | a_out);

                        const u8* const l_43 = camp_func_002bf6d0(0x15, 0x43);
                        ui_sprite_draw_panel_direct(
                            2, 0x15, 0x7D0,
                            sx + shake_x + read_at<s16>(l_43, 0x08),
                            sy + shake_y + read_at<s16>(l_43, 0x0A),
                            0x1F);
                        func_002bef14();
                        set_render_color(battle_func_002c5fa4(6, 7, 0));
                        ui_sprite_set_global_alpha(cur_alpha);
                    } else {
                        write_at<u16>(st_5900, 0x50, 0);
                    }
                }

                ui_sprite_set_global_alpha(read_at<f32>(slot_base, 0x13F0));
                ui_sprite_draw_panel_direct(
                    2, 0x15, a1 != 0 ? 0x1C8 : 0x1C7,
                    sx + shake_x, sy + shake_y, 0x1A);
                ui_sprite_set_global_alpha(cur_alpha);
                set_render_mode(0);

                const u8* const l_over = camp_func_002bf6d0(0x15, a1 != 0 ? 0x1CA : 0x1C9);
                const s16 ox = static_cast<s16>(read_at<u16>(l_over, 0x08) + read_at<u16>(st_5900, 0xA6) + sx + shake_x);
                const s16 oy = static_cast<s16>(read_at<u16>(l_over, 0x0A) + read_at<u16>(st_5900, 0xB0) + sy + shake_y);
                u8* const obj_1600 = slot_base + 0x1600;
                func_002b2808(obj_1600, ox, oy);
                func_0029a504(obj_1600);

                if (read_at<u8>(slot_base, 0x18B5) != 0) {
                    set_render_color(battle_func_002c5fa4(6, 1, 0));
                    u8* const obj_1830 = slot_base + 0x1830;
                    const s16 ox2 = static_cast<s16>(read_at<u16>(l_over, 0x08) + sx + shake_x);
                    const s16 oy2 = static_cast<s16>(read_at<u16>(l_over, 0x0A) + sy + shake_y);
                    func_002b2808(obj_1830, ox2, oy2);
                    write_at<f32>(obj_1830, 0x30, read_at<f32>(w_slot4, 0x5964));
                    func_0029a504(obj_1830);
                    func_0029a504(obj_1830);
                    set_render_color(battle_func_002c5fa4(6, 7, 0));
                }
            }

            func_002bef14();
            if (a1 != 0) {
                ui_sprite_draw_panel_direct(2, 0x15, 0x3F, sx, sy - shrink_y, 0x1F);
                const u8* const l_42 = camp_func_002bf6d0(0x15, 0x42);
                func_002be16c(
                    0,
                    sx + read_at<s16>(l_42, 0x08),
                    sy + read_at<s16>(l_42, 0x0A) - shrink_y,
                    1, 2, 0x24, lv_buf);
            } else {
                ui_sprite_draw_panel_direct(2, 0x15, 0x05, sx, sy, 0x1F);
                const u8* const l_26 = camp_func_002bf6d0(0x15, 0x26);
                func_002be16c(
                    0,
                    sx + read_at<s16>(l_26, 0x08),
                    sy + read_at<s16>(l_26, 0x0A),
                    1, 2, 0x24, lv_buf);
            }

            s32 icon_count = 0;
            for (s32 bit = 1; bit < 0x0B; ++bit) {
                const u16 mask = get_slot_status_mask(w, slot, w_slot2);
                if ((mask & (1u << bit)) != 0) {
                    bool draw_icon = true;
                    if (bit == 4) {
                        const s32 lay_id = 0x27 + icon_count * 2;
                        draw_icon = (read_at<u8>(slot_5900, 0x78) != 0);
                        const u8* const l_pos = camp_func_002bf6d0(0x15, lay_id);
                        write_at<u16>(st_5900, 0x92, static_cast<u16>(read_at<u16>(l_pos, 0x08) + sx));
                        write_at<u16>(st_5900, 0x9C, static_cast<u16>(read_at<u16>(l_pos, 0x0A) + sy));
                    }
                    if (draw_icon) {
                        const u8* const l_bg = camp_func_002bf6d0(0x15, 0x28 + icon_count * 2);
                        func_00288aac(
                            sx + read_at<s16>(l_bg, 0x08),
                            sy + read_at<s16>(l_bg, 0x0A),
                            0x24);
                        const u8* const l_fg = camp_func_002bf6d0(0x15, 0x27 + icon_count * 2);
                        func_002889f8(
                            static_cast<s16>(bit),
                            sx + read_at<s16>(l_fg, 0x08),
                            sy + read_at<s16>(l_fg, 0x0A),
                            0x24);
                    }
                    icon_count = static_cast<u16>(icon_count + 1);
                    if (icon_count >= 6) {
                        break;
                    }
                }
            }

            set_render_mode(0);
            func_002bef14();
        }

        if (read_at<u8>(slot_5900, 0x25) != 0) {
            const u32 fade_idx = static_cast<u32>(read_at<s32>(w, slot * 4 + 0x592C) - 0x1D);
            if (fade_idx < 0x0Cu) {
                cur_alpha = static_cast<f32>(static_cast<s32>(fade_idx)) * kOneTwelfth;
                ui_sprite_set_global_alpha(cur_alpha);
                const u8* const l_52 = camp_func_002bf6d0(0x15, slot + 0x52);
                const s32 lx = read_at<s16>(l_52, 0x08);
                const s32 ly = read_at<s16>(l_52, 0x0A);

                set_render_color(battle_func_002c5fa4(6, 1, 0));
                ui_sprite_draw_panel_direct(2, 0x15, 0x4F, lx, ly, 0x2E);
                ui_sprite_draw_panel_direct(2, 0x15, 0x4E, lx, ly - shrink_y, 0x2E);

                set_render_mode(3);
                set_scissor_from_layout(l_52, 0, 0, shrink_y);
                set_render_color(battle_func_002c5fa4(6, 1, 0));
                ui_sprite_draw_panel_direct(2, 0x15, 0x50, lx, ly, 0x2E);
                ui_sprite_draw_panel_direct(2, 0x15, 0x51, lx, ly, 0x2E);
                set_render_mode(0);
                set_render_color(battle_func_002c5fa4(6, 7, 0));
            }
        }
        ui_sprite_set_global_alpha(1.0f);
    }

    u8* const w1344 = w + 0x1344;
    if (read_at<s32>(w3000, 0x48) == 0x1F || read_at<s32>(w3000, 0x4C) == 0x1F) {
        ui_sprite_set_global_alpha(read_at<f32>(w1344, 0x20));
        ui_sprite_draw_panel_direct(2, 0x0E, 0x106, 0, 0, 0x33);
        ui_sprite_set_global_alpha(cur_alpha);
    }

    const u8* const g_b6e60 = func_002b6e60();
    if (read_at<u16>(g_b6e60, 0x46) != 0) {
        const u8* const g_93c98 = func_00293c98();
        if ((read_at<u32>(g_93c98, 0x44A0) & 0x40000u) == 0) {
            s32 hud_sx = 0;
            s32 hud_sy = 0;
            const s32 hud_cnt = read_at<s32>(w, 0x386C);
            if (hud_cnt > 0) {
                f32 cur_s = read_at<f32>(w3800, 0x80);
                compute_shake_step(hud_cnt, &cur_s, &hud_sx, 0.5f);
                hud_sy = hud_sx;
                write_at<f32>(w3800, 0x80, cur_s);
            }

            f32 hud_alpha = 1.0f;
            if (a2 == 0 && read_at<s32>(w3000, 0x5C) != 4) {
                hud_alpha = 0.5f;
            }
            if (a4 != 0) {
                hud_alpha = 0.5f;
            }
            ui_sprite_set_global_alpha(hud_alpha);

            const u8* const l_70 = camp_func_002bf6d0(0x15, a1 != 0 ? 0x71 : 0x70);
            const u8* const pos_src =
                (func_0028de4c(read_at<s32>(w3000, 0x40)) != 0 && func_002b6e10() != 0)
                    ? (w + 0x96C)
                    : (w + 0x7C8);
            const s32 hpos_x = func_002bef7c(pos_src);
            const s32 hpos_y = func_002bef70(pos_src);
            const s32 hbase_ox = func_002bef7c(w12b8);
            const s32 hbase_oy = func_002bef70(w12b8);
            const s32 hx = hpos_x + hud_sx + read_at<s16>(l_70, 0x08) + hbase_ox;
            const s32 hy = hpos_y + hud_sy + read_at<s16>(l_70, 0x0A) + hbase_oy;

            set_render_color(battle_func_002c5fa4(6, 1, 0));
            ui_sprite_draw_panel_direct(2, 0x15, 0x5E, hx, hy - shrink_y, 0x38);
            if (read_at<s32>(w3000, 0x48) == 0x1F || read_at<s32>(w3000, 0x4C) == 0x1F) {
                ui_sprite_set_global_alpha(read_at<f32>(w1344, 0x20));
                ui_sprite_draw_panel_direct(2, 0x15, 0x5E, hx, hy - shrink_y, 0x38);
                ui_sprite_set_global_alpha(hud_alpha);
            }

            set_render_color(battle_func_002c5fa4(6, 7, 0));
            ui_sprite_draw_panel_direct(2, 0x15, 0x5F, hx, hy - shrink_y, 0x3D);
            ui_sprite_draw_panel_direct(2, 0x15, 0x60, hx, hy - shrink_y, 0x3D);
            ui_sprite_draw_panel_direct(2, 0x15, 0x61, hx, hy - shrink_y, 0x3D);
            ui_sprite_draw_panel_direct(2, 0x15, 0x62, hx, hy - shrink_y, 0x3D);
            ui_sprite_draw_panel_direct(2, 0x15, 0x63, hx, hy - shrink_y, 0x3D);
            ui_sprite_draw_panel_direct(2, 0x15, 0x64, hx, hy - shrink_y, 0x42);
            ui_sprite_draw_panel_direct(2, 0x15, 0x65, hx, hy - shrink_y, 0x42);

            s32 hud_bar_val = 0;
            if (read_at<u8>(w, 0x37C0) != 0) {
                if (read_at<u8>(w, 0x380D) == 0) {
                    hud_bar_val = static_cast<s16>(read_at<s32>(w, 0x37D8));
                }
                if (read_at<u8>(w, 0x3808) == 0) {
                    hud_bar_val = static_cast<s16>(-hud_bar_val);
                }
            }
            func_002beae4(
                read_at<s16>(w3800, 0xDE),
                read_at<s16>(g_b6e60, 0x0E),
                hud_bar_val,
                read_at<s32>(w3800, 0x00),
                0x15, 0x66, 0x69, 0x68, 0x67, hx, hy - shrink_y, 0x47, 0);

            const u8* const l_6f = camp_func_002bf6d0(0x15, 0x6F);
            const s32 b_ret = func_002b6e10();
            const u16 b_flags = read_at<u16>(g_b6e60, 0x44);
            char hud_buf[40];
            if (b_ret != 0) {
                if ((b_flags & 2u) != 0) {
                    func_002be4dc(func_002b0788(1));
                }
                const u8* const item = func_002b6d94(
                    read_at<s16>(g_b6e60, 0x604),
                    read_at<u16>(g_b6e60, 0x606));
                func_002b6c80(
                    read_at<u16>(item, 0x5A),
                    hx + read_at<s16>(l_6f, 0x08),
                    hy + read_at<s16>(l_6f, 0x0A) - shrink_y,
                    0x42);
                func_002bef14();
                const u8* const g2 = func_002b6e60();
                func_002be7fc_raw(hud_buf, func_002bd13c(read_at<u16>(g2, 0x604)));
            } else {
                if ((b_flags & 2u) != 0) {
                    func_002be4dc(func_002b0788(1));
                }
                func_002b6a98(
                    read_at<s16>(g_b6e60, 0x46),
                    hx + read_at<s16>(l_6f, 0x08),
                    hy + read_at<s16>(l_6f, 0x0A) - shrink_y,
                    0x42,
                    0);
                func_002bef14();
                func_002be7fc_raw(hud_buf, func_002bd258(read_at<u16>(g_b6e60, 0x46)));
            }

            const u8* const l_6e = camp_func_002bf6d0(0x15, 0x6E);
            func_002be77c(
                2, 0xFF, hud_buf,
                static_cast<f32>(hx + read_at<s16>(l_6e, 0x08)),
                static_cast<f32>(hy + read_at<s16>(l_6e, 0x0A) - shrink_y),
                kHudTextScale, 0.0f, hud_alpha);

            if (func_002b6e10() != 0 &&
                (read_at<s32>(w3000, 0x48) == 0x1F || read_at<s32>(w3000, 0x4C) == 0x1F)) {
                if (read_at<u8>(w3000, 0x81) != 0) {
                    if (hud_alpha >= 1.0f) {
                        ui_sprite_set_global_alpha(read_at<f32>(w, 0xAC + 0x20));
                    }
                    set_render_color(battle_func_002c5fa4(6, 1, 0));
                    func_002bf558(2, 0x15, 0x0C, 0, 0, 0x5B);
                    set_render_color(battle_func_002c5fa4(6, 7, 0));
                } else {
                    const f32 sub_alpha = read_at<f32>(w1344, 0x20);
                    if (sub_alpha > kOneSeventh) {
                        ui_sprite_set_global_alpha(sub_alpha);
                        const s32 x_1344 = func_002bef7c(w1344);
                        set_render_color(battle_func_002c5fa4(6, 1, 0));
                        ui_sprite_draw_panel_direct(2, 0x15, 0x1B4, x_1344, 0, 0x51);
                        ui_sprite_draw_panel_direct(2, 0x15, 0x1B4, x_1344, 0, 0x51);
                        set_render_color(battle_func_002c5fa4(6, 7, 0));

                        const u8* const l_1b9 = camp_func_002bf6d0(0x15, 0x1B9);
                        set_render_mode(3);
                        set_scissor_from_layout(l_1b9, x_1344, 0, 0);

                        const u8* const l_1ba = camp_func_002bf6d0(0x15, 0x1BA);
                        const u16 param_606 = read_at<u16>(func_002b6e60(), 0x606);
                        const s16 param_604 = read_at<s16>(func_002b6e60(), 0x604);
                        const u8* const item = func_002b6d94(param_604, param_606);
                        func_0028f2ec(
                            static_cast<s16>(read_at<u16>(item, 0x5A) + 1),
                            x_1344 + read_at<s16>(l_1ba, 0x08),
                            read_at<s16>(l_1ba, 0x0A),
                            0x54,
                            0);
                        set_render_mode(0);
                        func_002bf558(2, 0x15, 0x0A, x_1344, 0, 0x56);

                        if (sub_alpha >= 1.0f) {
                            ui_sprite_set_global_alpha(read_at<f32>(w, 0xAC + 0x20));
                        }
                        set_render_color(battle_func_002c5fa4(6, 1, 0));
                        func_002bf558(2, 0x15, 0x0C, 0, 0, 0x5B);
                        func_002bf558(2, 0x15, 0x0B, x_1344, 0, 0x5B);
                        set_render_color(battle_func_002c5fa4(6, 7, 0));
                    }
                }
                ui_sprite_set_global_alpha(1.0f);
            }
            ui_sprite_set_global_alpha(1.0f);
        }
    }

    static const u32 kOverlayLayoutIds[5] = {0x46u, 0x47u, 0x48u, 0x49u, 0x71u};
    for (s32 i = 0; i < 5; ++i) {
        if (read_at<u8>(w, i + 0x389C) != 0) {
            const u8* const l_ov = camp_func_002bf6d0(0x15, static_cast<s32>(kOverlayLayoutIds[i]));
            set_render_color(battle_func_002c5fa4(6, 1, 0));
            const u32 col = func_00257890(
                read_at<s32>(w, i * 4 + 0x38B8),
                read_at<s32>(w, i * 4 + 0x38A4));
            func_002be4dc(col);
            set_render_mode(3);
            set_scissor_from_layout(l_ov, 0, 0, a1 != 0 ? shrink_y : 0x28);
            ui_sprite_draw_panel_direct(
                2, 0x15, i == 4 ? 0x7D1 : 0x7D0,
                read_at<s16>(l_ov, 0x08),
                read_at<s16>(l_ov, 0x0A),
                0xE7);
            set_render_mode(0);
            func_002bef14();
            set_render_color(battle_func_002c5fa4(6, 7, 0));
        }
    }
}

} // namespace smt4::ui
