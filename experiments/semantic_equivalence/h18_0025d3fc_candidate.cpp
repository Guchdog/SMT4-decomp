#include "types.h"
#include <cstring>

namespace {

struct LayoutNode {
    u8 pad[8];
    s16 x;            // +0x08
    s16 y;            // +0x0A
    const s16* sub;   // +0x0C
};

struct RenderStateSlot {
    u32 index;                    // +0x00
    u32 pad_04;                   // +0x04
    u32 entries[4];               // +0x08..+0x17
    u8 dirty_flag;                // +0x18
    u8 pad_19[3];                 // +0x19..+0x1B
    void (*callback)(u32 value);  // +0x1C
};

constexpr u32 kRenderStateGlobalPtrAddr = 0x0044EA00u;
constexpr u32 kUiGroupId = 0x15u;
constexpr u32 kColorNormal = 0x000000FFu;
constexpr u32 kColorDetail = 0xFFFFFFFFu;
constexpr u32 kColorDisabled = 0x787878FFu;
constexpr u32 kColorHighlight = 0x72E027FFu;

// Callee wrappers (40 direct callees)
inline u32 call_battle_0023de14() {
    return reinterpret_cast<u32 (*)()>(0x0023DE14u)();
}
inline s32 call_camp_0024504c(u16 val) {
    return reinterpret_cast<s32 (*)(u16)>(0x0024504Cu)(val);
}
inline const char* call_camp_0025cdf8(u8 idx) {
    return reinterpret_cast<const char* (*)(u8)>(0x0025CDF8u)(idx);
}
inline s32 call_0025ce3c(s32 a0, s32 a1) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x0025CE3Cu)(a0, a1);
}
inline s32 call_script_0025ce6c() {
    return reinterpret_cast<s32 (*)()>(0x0025CE6Cu)();
}
inline s32 call_script_0025ce8c() {
    return reinterpret_cast<s32 (*)()>(0x0025CE8Cu)();
}
inline s32 call_script_0025cec4() {
    return reinterpret_cast<s32 (*)()>(0x0025CEC4u)();
}
inline s32 call_camp_0028d27c(s32 item_id) {
    return reinterpret_cast<s32 (*)(s32)>(0x0028D27Cu)(item_id);
}
inline s32 call_camp_0028d4f0(void* ui_state) {
    return reinterpret_cast<s32 (*)(void*)>(0x0028D4F0u)(ui_state);
}
inline s32 call_camp_0028d58c(void* ui_state, s32 row) {
    return reinterpret_cast<s32 (*)(void*, s32)>(0x0028D58Cu)(ui_state, row);
}
inline s32 call_camp_0028fde4(s32 item_id) {
    return reinterpret_cast<s32 (*)(s32)>(0x0028FDE4u)(item_id);
}
inline void call_camp_00290c38(
    const void* cursor, s32 x, s32 y, u32 group,
    u32 s0, u32 s1, u32 s2, u32 s3,
    u32 s4, u32 s5, u32 s6, s32 s7,
    s32 s8, s32 s9, u32 s10, u32 s11) {
    reinterpret_cast<void (*)(
        const void*, s32, s32, u32,
        u32, u32, u32, u32,
        u32, u32, u32, s32,
        s32, s32, u32, u32)>(0x00290C38u)(
        cursor, x, y, group, s0, s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11);
}
inline s32 call_battle_002931cc(s32 idx) {
    return reinterpret_cast<s32 (*)(s32)>(0x002931CCu)(idx);
}
inline u8* call_ui_00293c98() {
    return reinterpret_cast<u8* (*)()>(0x00293C98u)();
}
inline s32 call_camp_00297f40(const void* work, s32 a1) {
    return reinterpret_cast<s32 (*)(const void*, s32)>(0x00297F40u)(work, a1);
}
inline void call_0029a418(s32 x, s32 y, s32 w, s32 h, u32 enable) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, u32)>(0x0029A418u)(x, y, w, h, enable);
}
inline s32 call_battle_0029abc0(s32 skill_id) {
    return reinterpret_cast<s32 (*)(s32)>(0x0029ABC0u)(skill_id);
}
inline s32 call_battle_0029ac70(s32 skill_id, s32 a1) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x0029AC70u)(skill_id, a1);
}
inline s32 call_camp_0029d8e4(const void* cursor) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029D8E4u)(cursor);
}
inline s32 call_ui_0029d8fc(s32 id) {
    return reinterpret_cast<s32 (*)(s32)>(0x0029D8FCu)(id);
}
inline s32 call_camp_0029f0f4(const void* cursor) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029F0F4u)(cursor);
}
inline s32 call_camp_0029f248(const void* cursor) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029F248u)(cursor);
}
inline s32 call_camp_0029f260(const void* cursor) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029F260u)(cursor);
}
inline u8* call_camp_002a89e4(s32 slot_id) {
    return reinterpret_cast<u8* (*)(s32)>(0x002A89E4u)(slot_id);
}
inline s32 call_camp_002a8a08() {
    return reinterpret_cast<s32 (*)()>(0x002A8A08u)();
}
inline void call_camp_002b6f74(s32 id, s32 x, s32 y, u32 layer, u32 a4, u32 a5) {
    reinterpret_cast<void (*)(s32, s32, s32, u32, u32, u32)>(0x002B6F74u)(id, x, y, layer, a4, a5);
}
inline void call_002b70f0(s32 id, s32 x, s32 y, u32 layer) {
    reinterpret_cast<void (*)(s32, s32, s32, u32)>(0x002B70F0u)(id, x, y, layer);
}
inline const u8* call_camp_002b9364(u16 val) {
    return reinterpret_cast<const u8* (*)(u16)>(0x002B9364u)(val);
}
inline const char* call_engine_002bcff0(s32 id) {
    return reinterpret_cast<const char* (*)(s32)>(0x002BCFF0u)(id);
}
inline void call_engine_002be16c(
    u32 a0, s32 x, s32 y, u32 a3, u32 a4, u32 layer, const char* fmt, s32 val) {
    reinterpret_cast<void (*)(u32, s32, s32, u32, u32, u32, const char*, s32)>(0x002BE16Cu)(
        a0, x, y, a3, a4, layer, fmt, val);
}
inline void call_script_002be548(s32 item_id, s32 x, s32 y, u32 layer, u32 a4) {
    reinterpret_cast<void (*)(s32, s32, s32, u32, u32)>(0x002BE548u)(item_id, x, y, layer, a4);
}
inline void call_ui_002be77c(
    u32 font_id, u32 rgba, const char* text, f32 x, f32 y, f32 scale_x, f32 rot, f32 alpha) {
    reinterpret_cast<void (*)(u32, u32, const char*, f32, f32, f32, f32, f32)>(0x002BE77Cu)(
        font_id, rgba, text, x, y, scale_x, rot, alpha);
}
inline void call_ui_002be7fc(char* dst, const char* fmt, const char* src) {
    reinterpret_cast<void (*)(char*, const char*, const char*)>(0x002BE7FCu)(dst, fmt, src);
}
inline const char* call_script_002be828(s32 item_id, u32 a1) {
    return reinterpret_cast<const char* (*)(s32, u32)>(0x002BE828u)(item_id, a1);
}
inline s32 call_shop_002bef70(const void* anim_work) {
    return reinterpret_cast<s32 (*)(const void*)>(0x002BEF70u)(anim_work);
}
inline s32 call_ui_002bef7c(const void* anim_work) {
    return reinterpret_cast<s32 (*)(const void*)>(0x002BEF7Cu)(anim_work);
}
inline void call_ui_002bf460(u32 a0, u32 group, u32 sprite_id, s32 x, s32 y, u32 layer) {
    reinterpret_cast<void (*)(u32, u32, u32, s32, s32, u32)>(0x002BF460u)(
        a0, group, sprite_id, x, y, layer);
}
inline const LayoutNode* call_camp_002bf6d0(u32 group, u32 node_id) {
    return reinterpret_cast<const LayoutNode* (*)(u32, u32)>(0x002BF6D0u)(group, node_id);
}
inline void call_ui_002bf710(f32 alpha) {
    reinterpret_cast<void (*)(f32)>(0x002BF710u)(alpha);
}
inline s32 call_script_002c0ba8(u32 flag_id) {
    return reinterpret_cast<s32 (*)(u32)>(0x002C0BA8u)(flag_id);
}

inline void update_render_state(u32 slot_offset, u32 value) {
    u8* base = *reinterpret_cast<u8**>(kRenderStateGlobalPtrAddr);
    auto* slot = reinterpret_cast<RenderStateSlot*>(base + slot_offset);
    u32 prev = slot->entries[slot->index];
    slot->entries[slot->index] = value;
    if (slot->dirty_flag != 0 || prev != value) {
        slot->callback(value);
        slot->dirty_flag = 0;
    }
}

struct Mode1ResolveResult {
    s32 id;
    s32 cost;
    s32 enabled;
    s32 use_bars;
    u32 bars_arg4;
};

__attribute__((always_inline)) inline Mode1ResolveResult resolve_mode1_entry(
    const u8* work, s32 mode_305c, s32 row_idx, bool check_0525, char* text_buf) {
    Mode1ResolveResult res{};
    res.enabled = 0;

    if (mode_305c != 0) {
        res.bars_arg4 = 0u;
        res.use_bars = 1;
        const s32 base_idx = call_camp_002a8a08();
        const s32 slot_id = *reinterpret_cast<const s8*>(mode_305c + base_idx + 0x9107);
        const u8* party_ptr = call_camp_002a89e4(slot_id);
        if (row_idx == 0) {
            const u16 val = *reinterpret_cast<const u16*>(party_ptr + 0x46);
            const u8* info = call_camp_002b9364(val);
            call_ui_002be7fc(text_buf, "%s", (info[0x0A] == 1) ? "Shoot" : "Attack");
            res.enabled = 1;
            res.cost = 0;
            if (party_ptr != nullptr) {
                res.id = static_cast<s16>(call_camp_0024504c(*reinterpret_cast<const u16*>(party_ptr + 0x46)));
                res.use_bars = 0;
            }
            return res;
        }
        const u8* ui_state = call_ui_00293c98();
        if ((*reinterpret_cast<const u32*>(ui_state + 0x44A8) & 0x40u) != 0u) {
            res.id = static_cast<s16>(row_idx);
        } else {
            res.id = *reinterpret_cast<const s16*>(work + mode_305c * 16 + row_idx * 2 + 0x341A);
        }
        call_ui_002be7fc(text_buf, "%s", call_engine_002bcff0(res.id));
        res.cost = call_battle_0029abc0(res.id);
        const s16 gate = *reinterpret_cast<const s16*>(work + mode_305c * 2 + 0x38F4);
        if (gate >= 0) {
            res.enabled = call_0025ce3c(gate, res.id);
        }
        return res;
    }

    res.bars_arg4 = 1u;
    res.use_bars = 1;
    res.cost = 1;
    if (row_idx == 0) {
        call_ui_002be7fc(text_buf, "%s", "Attack");
        res.enabled = 1;
        res.id = static_cast<s16>(call_script_0025cec4());
        res.cost = 0;
        res.use_bars = 0;
    } else if (row_idx == 1 && call_script_0025ce8c() != 0) {
        call_ui_002be7fc(text_buf, "%s", "Shoot");
        res.enabled = 1;
        res.id = static_cast<s16>(call_script_0025ce6c());
        res.cost = 0;
        res.use_bars = 0;
    } else {
        const s32 sub_idx = (call_script_0025ce8c() == 0) ? (row_idx - 1) : (row_idx - 2);
        const u8* ui_state = call_ui_00293c98();
        if ((*reinterpret_cast<const u32*>(ui_state + 0x44A8) & 0x40u) != 0u) {
            res.id = static_cast<s16>(sub_idx + 1);
        } else {
            res.id = *reinterpret_cast<const s16*>(work + sub_idx * 2 + 0x341C);
        }
        call_ui_002be7fc(text_buf, "%s", call_engine_002bcff0(res.id));
        res.cost = call_battle_0029ac70(res.id, 1);
        res.enabled = call_0025ce3c(-1, res.id);
    }

    if (check_0525 && call_script_002c0ba8(0x525u) != 0) {
        res.enabled = (row_idx == 0) ? 1 : 0;
    }
    return res;
}

}  // namespace

extern "C" void h18_0025d3fc_candidate(void* work_ptr) {
    const u8* work = static_cast<const u8*>(work_ptr);
    const s32 mode_305c = *reinterpret_cast<const s32*>(work + 0x305C);

#ifndef H18_MUTANT_SKIP_GATE
    if (mode_305c == 0 && call_battle_0023de14() != 0u) {
        return;
    }
#endif

#ifdef H18_MUTANT_WRONG_BASE_NODE
    const u32 base_node_id = 0xB3u;
#else
    const u32 base_node_id = (mode_305c == 1) ? 0xC2u : ((mode_305c == 2) ? 0xBBu : 0xB3u);
#endif

    const void* cursor_ptr = *reinterpret_cast<void* const*>(work + 0x340C);
    s32 limit = call_camp_0029d8e4(cursor_ptr);
    const s32 state_3048 = *reinterpret_cast<const s32*>(work + 0x3048);
    if (state_3048 == 0x10 || state_3048 == 0x29) {
        if (work[0x307E] == 0u) {
            return;
        }
        limit = *reinterpret_cast<const s32*>(work + 0x3044) + 1;
        const s32 max_limit = call_camp_0029d8e4(cursor_ptr);
        if (limit > max_limit) {
            limit = max_limit;
        }
    }
    if (work[0x307E] == 0u) {
        return;
    }

    s32 draw_detail = 0;
    if (state_3048 == 8 || state_3048 == 0x0A || state_3048 == 0x0C) {
        if (limit >= call_camp_0029d8e4(cursor_ptr)) {
            const s32 scale_bits = *reinterpret_cast<const s32*>(work + limit * 0x8C + 0xDEC);
            if (scale_bits >= 0x3F800000) {
                draw_detail = 1;
            }
        }
    }

    const s32 highlight_flag =
        (state_3048 == 0x12 || state_3048 == 0x13 || state_3048 == 0x14 || state_3048 == 0x15) ? 1 : 0;

    const s32 disp_mode = call_camp_00297f40(work, 0);
    const s32 anim_pos_x = call_ui_002bef7c(work + 0x12B8);
    const s32 anim_pos_y = call_shop_002bef70(work + 0x12B8);
    const s32 scroll_off = call_camp_0029f260(cursor_ptr);

    char text_buf[80];
    for (s32 i = 0; i < limit; ++i) {
        if (draw_detail != 0 && call_camp_0029f248(cursor_ptr) == i) {
            continue;
        }

        const f32 row_alpha = *reinterpret_cast<const f32*>(work + i * 0x8C + 0xE78);
#ifdef H18_MUTANT_WRONG_ALPHA
        call_ui_002bf710(1.0f);
#else
        call_ui_002bf710(row_alpha);
#endif
        const LayoutNode* row_node = call_camp_002bf6d0(kUiGroupId, base_node_id + static_cast<u32>(i));
        const s32 px = anim_pos_x + row_node->x;
        const s32 py = anim_pos_y + row_node->y;

        call_ui_002bf460(2, kUiGroupId, 0x72u, px, py, 0x3Du);
        call_ui_002bf460(2, kUiGroupId, 0x73u, px, py, 0x3Du);
        call_ui_002bf460(2, kUiGroupId, 0x74u, px, py, 0x3Du);

        if (disp_mode == 1) {
            call_ui_002bf460(2, kUiGroupId, 0x76u, px, py, 0x3Du);
            call_ui_002bf460(2, kUiGroupId, 0x75u, px, py, 0x3Eu);
            call_ui_002bf460(2, kUiGroupId, 0x77u, px, py, 0x48u);

            const Mode1ResolveResult m1 = resolve_mode1_entry(work, mode_305c, scroll_off + i, true, text_buf);
            const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0x8Cu);
            if (m1.use_bars != 0) {
                call_camp_002b6f74(m1.id, px + icon_node->x, py + icon_node->y, 0x49u, m1.bars_arg4, 0u);
            } else {
                call_002b70f0(m1.id, px + icon_node->x, py + icon_node->y, 0x49u);
            }

            const LayoutNode* text_node = call_camp_002bf6d0(kUiGroupId, 0x8Bu);
            const u32 rgba = (m1.enabled != 0) ? kColorNormal : kColorDisabled;
            call_ui_002be77c(
                2u, rgba, text_buf,
                static_cast<f32>(px + text_node->x),
                static_cast<f32>(py + text_node->y),
                0.7f, 0.0f, row_alpha);

            const LayoutNode* num_node = call_camp_002bf6d0(kUiGroupId, 0x86u);
            call_engine_002be16c(2u, px + num_node->x, py + num_node->y, 1u, 4u, 0x49u, "%d", m1.cost);
        } else if (disp_mode == 2) {
            call_ui_002bf460(2, kUiGroupId, 0x76u, px, py, 0x3Du);
            call_ui_002bf460(2, kUiGroupId, 0x75u, px, py, 0x3Eu);
            call_ui_002bf460(2, kUiGroupId, 0x77u, px, py, 0x48u);

            const u8* ui_state = call_ui_00293c98();
            s32 id = 0;
            if ((*reinterpret_cast<const u32*>(ui_state + 0x44A8) & 0x40u) != 0u) {
                id = static_cast<s16>(call_camp_0028d58c(call_ui_00293c98(), scroll_off + i));
            } else {
                id = static_cast<s16>(call_camp_0028d4f0(call_ui_00293c98()));
            }
            const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0x8Cu);
            call_camp_002b6f74(id, px + icon_node->x, py + icon_node->y, 0x49u, 0u, 0u);
            call_ui_002be7fc(text_buf, "%s", call_engine_002bcff0(id));

            const LayoutNode* text_node = call_camp_002bf6d0(kUiGroupId, 0x8Bu);
            call_ui_002be77c(
                2u, kColorNormal, text_buf,
                static_cast<f32>(px + text_node->x),
                static_cast<f32>(py + text_node->y),
                0.7f, 0.0f, row_alpha);

            const LayoutNode* num_node = call_camp_002bf6d0(kUiGroupId, 0x86u);
            call_engine_002be16c(2u, px + num_node->x, py + num_node->y, 1u, 4u, 0x49u, "%d", 0);
        } else if (disp_mode == 7) {
            call_ui_002bf460(2, kUiGroupId, 0x76u, px, py, 0x3Du);
            call_ui_002bf460(2, kUiGroupId, 0x75u, px, py, 0x3Eu);

            const s16 item_id = *reinterpret_cast<const s16*>(work + (scroll_off + i) * 2 + 0x3480);
            call_ui_002be7fc(text_buf, "%s", call_script_002be828(item_id, 0u));
            const s32 count = call_camp_0028fde4(item_id);
            const s32 enabled = (call_camp_0028d27c(item_id) == 0) ? 1 : 0;

            const LayoutNode* text_node = call_camp_002bf6d0(kUiGroupId, 0x8Bu);
            const u32 rgba = (enabled != 0) ? kColorNormal : kColorDisabled;
            call_ui_002be77c(
                2u, rgba, text_buf,
                static_cast<f32>(px + text_node->x),
                static_cast<f32>(py + text_node->y),
                0.7f, 0.0f, row_alpha);

            const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0x8Cu);
            call_script_002be548(item_id, px + icon_node->x, py + icon_node->y, 0x49u, 0u);

            const LayoutNode* num_node = call_camp_002bf6d0(kUiGroupId, 0x8Au);
            call_engine_002be16c(
                2u, px + num_node->x, py + num_node->y, 1u, 1u, 0x74u, "*", 0);

            const LayoutNode* num_node2 = call_camp_002bf6d0(kUiGroupId, 0x8Au);
            call_engine_002be16c(
                2u, px + num_node2->x, py + num_node2->y, 1u, 4u, 0x49u, "%d", count);
        } else if (disp_mode == 3) {
            s32 enabled = 0;
            const u8* ui_state = call_ui_00293c98();
            if ((*reinterpret_cast<const u32*>(ui_state + 0x44A8) & 0x1000u) != 0u) {
                enabled = 1;
                const char* str = call_camp_0025cdf8(static_cast<u8>(scroll_off + i));
                call_ui_002be7fc(text_buf, "%s", str);
            } else {
                s32 match_idx = 0;
                const s32 target = scroll_off + i;
                for (s32 slot = 0; slot < 6; ++slot) {
                    if (call_battle_002931cc(slot + 0x2E) != 0) {
                        if (target == match_idx) {
                            enabled = 1;
                            const char* str = call_camp_0025cdf8(static_cast<u8>(slot));
                            call_ui_002be7fc(text_buf, "%s", str);
                            break;
                        }
                        ++match_idx;
                    }
                }
            }

            const LayoutNode* text_node = call_camp_002bf6d0(kUiGroupId, 0x8Bu);
            const u32 rgba = (enabled != 0) ? kColorNormal : kColorDisabled;
            call_ui_002be77c(
                2u, rgba, text_buf,
                static_cast<f32>(px + text_node->x),
                static_cast<f32>(py + text_node->y),
                0.7f, 0.0f, row_alpha);

            const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0x8Cu);
            call_camp_002b6f74(-3, px + icon_node->x, py + icon_node->y, 0x49u, 0u, 0u);
        }

        call_ui_002bf710(1.0f);
    }

    if (draw_detail == 0) {
        return;
    }

    const s32 detail_scroll = call_camp_0029f260(cursor_ptr);
    const s32 sel_row = call_camp_0029f248(cursor_ptr);
    const s32 combined_idx = detail_scroll + sel_row;
    const u32 sel_base = (mode_305c == 1) ? 0xD5u : ((mode_305c == 2) ? 0xCFu : 0xC9u);
    const LayoutNode* sel_node = call_camp_002bf6d0(
        kUiGroupId, static_cast<u32>(call_camp_0029f248(cursor_ptr)) + sel_base);

    call_ui_002bf710(*reinterpret_cast<const f32*>(work + 0x644));
    const s32 spx = anim_pos_x + sel_node->x;
    const s32 spy = anim_pos_y + sel_node->y;
    call_ui_002bf460(2, kUiGroupId, 0x96u, spx, spy, 0x3Du);
    call_ui_002bf460(2, kUiGroupId, 0x97u, spx, spy, 0x3Du);
    call_ui_002bf460(2, kUiGroupId, 0x98u, spx, spy, 0x3Du);
    call_ui_002bf710(1.0f);
    call_ui_002bf460(2, kUiGroupId, 0x99u, spx, spy, 0x5Bu);

    bool show_pressed = (highlight_flag != 0);
    if (!show_pressed) {
        const s32 touch_row = call_camp_0029f248(cursor_ptr);
        const s16 touch_id = *reinterpret_cast<const s16*>(work + touch_row * 2 + 0x572C);
        const s32 ts = call_ui_0029d8fc(touch_id);
        if (ts == 1 || ts == 2 || ts == 6) {
            show_pressed = true;
        }
    }
    call_ui_002bf460(2, kUiGroupId, show_pressed ? 0x9Bu : 0x9Au, spx, spy, 0x65u);

    const LayoutNode* desc_node = call_camp_002bf6d0(kUiGroupId, 0x9Au);
#ifdef H18_MUTANT_WRONG_RENDER_SLOT
    constexpr u32 kDetailSlot = 0x12ACu;
#else
    constexpr u32 kDetailSlot = 0x130Cu;
#endif
    update_render_state(kDetailSlot, 3u);
    call_0029a418(
        spx + desc_node->x,
        spy + desc_node->y,
        desc_node->sub[0],
        desc_node->sub[1],
        1u);

    const s32 desc_y = call_shop_002bef70(work + 0x6B0);
    const s32 desc_x = call_ui_002bef7c(work + 0x6B0);
    call_ui_002bf460(2, kUiGroupId, 0x9Cu, spx + desc_x, spy + desc_y, 0x6Fu);
    update_render_state(kDetailSlot, 0u);

    if (disp_mode == 1) {
        call_ui_002bf460(2, kUiGroupId, 0x9Eu, spx, spy, 0x6Fu);
        call_ui_002bf460(2, kUiGroupId, 0x9Du, spx, spy, 0x6Fu);

        const Mode1ResolveResult m1 = resolve_mode1_entry(work, mode_305c, combined_idx, false, text_buf);
        const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0xA9u);
        if (m1.use_bars != 0) {
            call_camp_002b6f74(m1.id, spx + icon_node->x, spy + icon_node->y, 0x74u, m1.bars_arg4, 0u);
        } else {
            call_002b70f0(m1.id, spx + icon_node->x, spy + icon_node->y, 0x74u);
        }

        const LayoutNode* text_node = call_camp_002bf6d0(kUiGroupId, 0xA8u);
        const u32 rgba = (highlight_flag != 0)
            ? kColorHighlight
            : ((m1.enabled != 0) ? kColorDetail : kColorDisabled);
        call_ui_002be77c(
            3u, rgba, text_buf,
            static_cast<f32>(spx + text_node->x),
            static_cast<f32>(spy + text_node->y),
            0.55f, 0.0f, 1.0f);

        const LayoutNode* num_node = call_camp_002bf6d0(kUiGroupId, 0xA3u);
        call_engine_002be16c(2u, spx + num_node->x, spy + num_node->y, 1u, 4u, 0x74u, "%d", m1.cost);
    } else if (disp_mode == 2) {
        call_ui_002bf460(2, kUiGroupId, 0x9Eu, spx, spy, 0x6Fu);
        call_ui_002bf460(2, kUiGroupId, 0x9Du, spx, spy, 0x6Fu);

        const u8* ui_state = call_ui_00293c98();
        s32 id = 0;
        if ((*reinterpret_cast<const u32*>(ui_state + 0x44A8) & 0x40u) != 0u) {
            id = static_cast<s16>(call_camp_0028d58c(call_ui_00293c98(), combined_idx));
        } else {
            id = static_cast<s16>(call_camp_0028d4f0(call_ui_00293c98()));
        }
        call_ui_002be7fc(text_buf, "%s", call_engine_002bcff0(id));

        const LayoutNode* text_node = call_camp_002bf6d0(kUiGroupId, 0xA8u);
        const u32 rgba = (highlight_flag != 0) ? kColorHighlight : kColorDetail;
        call_ui_002be77c(
            3u, rgba, text_buf,
            static_cast<f32>(spx + text_node->x),
            static_cast<f32>(spy + text_node->y),
            0.55f, 0.0f, 1.0f);

        const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0xA9u);
        call_camp_002b6f74(id, spx + icon_node->x, spy + icon_node->y, 0x74u, 0u, 0u);

        const LayoutNode* num_node = call_camp_002bf6d0(kUiGroupId, 0xA3u);
        call_engine_002be16c(2u, spx + num_node->x, spy + num_node->y, 1u, 4u, 0x74u, "%d", 0);
    } else if (disp_mode == 7) {
        const s16 item_id = *reinterpret_cast<const s16*>(work + combined_idx * 2 + 0x3480);
        const s32 enabled = (call_camp_0028d27c(item_id) == 0) ? 1 : 0;
        call_ui_002be7fc(text_buf, "%s", call_script_002be828(item_id, 0u));
        const s32 count = call_camp_0028fde4(item_id);

        call_ui_002bf460(2, kUiGroupId, 0x9Du, spx, spy, 0x6Fu);

        const LayoutNode* text_node = call_camp_002bf6d0(kUiGroupId, 0xA8u);
        const u32 rgba = (highlight_flag != 0)
            ? kColorHighlight
            : ((enabled != 0) ? kColorDetail : kColorDisabled);
        call_ui_002be77c(
            3u, rgba, text_buf,
            static_cast<f32>(spx + text_node->x),
            static_cast<f32>(spy + text_node->y),
            0.55f, 0.0f, 1.0f);

        const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0xA9u);
        call_script_002be548(item_id, spx + icon_node->x, spy + icon_node->y, 0x74u, 0u);

        const LayoutNode* num_node = call_camp_002bf6d0(kUiGroupId, 0xA7u);
        call_engine_002be16c(
            2u, spx + num_node->x, spy + num_node->y, 1u, 1u, 0x74u, "*", 0);

        const LayoutNode* num_node2 = call_camp_002bf6d0(kUiGroupId, 0xA7u);
        call_engine_002be16c(
            2u, spx + num_node2->x, spy + num_node2->y, 1u, 4u, 0x74u, "%d", count);
    } else if (disp_mode == 3) {
        call_ui_002bf460(2, kUiGroupId, 0x9Du, spx, spy, 0x6Fu);

        s32 enabled = 0;
        const u8* ui_state = call_ui_00293c98();
        if ((*reinterpret_cast<const u32*>(ui_state + 0x44A8) & 0x1000u) != 0u) {
            enabled = 1;
            const char* str = call_camp_0025cdf8(static_cast<u8>(combined_idx));
            call_ui_002be7fc(text_buf, "%s", str);
        } else {
            s32 match_idx = 0;
            for (s32 slot = 0; slot < 6; ++slot) {
                if (call_battle_002931cc(slot + 0x2E) != 0) {
                    if (match_idx == combined_idx) {
                        enabled = 1;
                        const char* str = call_camp_0025cdf8(static_cast<u8>(slot));
                        call_ui_002be7fc(text_buf, "%s", str);
                        break;
                    }
                    ++match_idx;
                }
            }
        }

        const LayoutNode* text_node = call_camp_002bf6d0(kUiGroupId, 0xA8u);
        const u32 rgba = (highlight_flag != 0)
            ? kColorHighlight
            : ((enabled != 0) ? kColorDetail : kColorDisabled);
        call_ui_002be77c(
            3u, rgba, text_buf,
            static_cast<f32>(spx + text_node->x),
            static_cast<f32>(spy + text_node->y),
            0.55f, 0.0f, 1.0f);

        const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0xA9u);
        call_camp_002b6f74(-3, spx + icon_node->x, spy + icon_node->y, 0x74u, 0u, 0u);
    }

#ifdef H18_MUTANT_WRONG_SCROLLBAR_THRESH
    constexpr s32 kScrollbarThreshold = 7;
#else
    constexpr s32 kScrollbarThreshold = 6;
#endif
    if (call_camp_0029f0f4(cursor_ptr) > kScrollbarThreshold) {
        const u32 sb_node_id = (mode_305c == 1) ? 0xC8u : ((mode_305c == 2) ? 0xC1u : 0xB9u);
        const LayoutNode* sb_node = call_camp_002bf6d0(kUiGroupId, sb_node_id);
        const s16 s7 = *reinterpret_cast<const s16*>(work + 0x5726);
        const s16 s8 = *reinterpret_cast<const s16*>(work + 0x5728);
        const s16 s9 = *reinterpret_cast<const s16*>(work + 0x572A);
        call_camp_00290c38(
            cursor_ptr,
            anim_pos_x + sb_node->x,
            anim_pos_y + sb_node->y,
            kUiGroupId,
            0x7Fu, 0x80u, 0x81u, 0x7Bu,
            0x7Du, 0x7Cu, 0x7Eu, s7,
            s8, s9, 0x65u, 0u);
    }
}
