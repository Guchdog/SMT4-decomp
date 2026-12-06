#include "types.h"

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
constexpr u32 kUiGroupId = 0x28u;
constexpr const char kEmptySlotStr[] = "\x81\x7C \x81\x7C \x81\x7C";

// Callee wrappers (25 direct callees)
inline s32 call_camp_0026a9fc(u16 demon_id) {
    return reinterpret_cast<s32 (*)(u16)>(0x0026A9FCu)(demon_id);
}
inline void call_0029a418(s32 x, s32 y, s32 w, s32 h, u32 a4) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, u32)>(0x0029A418u)(x, y, w, h, a4);
}
inline s32 call_battle_0029abc0(u16 demon_id) {
    return reinterpret_cast<s32 (*)(u16)>(0x0029ABC0u)(demon_id);
}
inline s32 call_ui_0029ad98() {
    return reinterpret_cast<s32 (*)()>(0x0029AD98u)();
}
inline s32 call_script_0029cb94(const void* party_ptr) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029CB94u)(party_ptr);
}
inline s32 call_camp_0029d080(const void* list, u32 filter, u16 demon_id) {
    return reinterpret_cast<s32 (*)(const void*, u32, u16)>(0x0029D080u)(list, filter, demon_id);
}
inline s32 call_ui_0029d8fc(s16 id) {
    return reinterpret_cast<s32 (*)(s16)>(0x0029D8FCu)(id);
}
inline s32 call_camp_0029f248(const void* cursor_work) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029F248u)(cursor_work);
}
inline u8* call_camp_002a89e4(s32 slot_id) {
    return reinterpret_cast<u8* (*)(s32)>(0x002A89E4u)(slot_id);
}
inline s32 call_script_002ae394(u16 demon_id) {
    return reinterpret_cast<s32 (*)(u16)>(0x002AE394u)(demon_id);
}
inline void call_camp_002b6f74(s16 demon_id, s32 x, s32 y, u32 layer, u32 a4, u32 a5) {
    reinterpret_cast<void (*)(s16, s32, s32, u32, u32, u32)>(0x002B6F74u)(
        demon_id, x, y, layer, a4, a5);
}
inline const char* call_engine_002bcff0(u16 demon_id) {
    return reinterpret_cast<const char* (*)(u16)>(0x002BCFF0u)(demon_id);
}
inline const char* call_camp_002bd258(u16 title_id) {
    return reinterpret_cast<const char* (*)(u16)>(0x002BD258u)(title_id);
}
inline const char* call_script_002bd3ec() {
    return reinterpret_cast<const char* (*)()>(0x002BD3ECu)();
}
inline void call_engine_002be16c(
    u32 a0, s32 x, s32 y, u32 a3, u32 a4, u32 layer, const char* fmt, s32 val) {
    reinterpret_cast<void (*)(u32, s32, s32, u32, u32, u32, const char*, s32)>(0x002BE16Cu)(
        a0, x, y, a3, a4, layer, fmt, val);
}
inline void call_ui_002be77c(
    u32 font_id, u32 rgba, const char* text, f32 x, f32 y, f32 scale_x, f32 scale_y, f32 alpha) {
    reinterpret_cast<void (*)(u32, u32, const char*, f32, f32, f32, f32, f32)>(0x002BE77Cu)(
        font_id, rgba, text, x, y, scale_x, scale_y, alpha);
}
inline void call_ui_002be7fc(char* dst, const char* fmt, const char* src) {
    reinterpret_cast<void (*)(char*, const char*, const char*)>(0x002BE7FCu)(dst, fmt, src);
}
inline void call_ui_002be7fc_raw(char* dst, const char* str) {
    reinterpret_cast<void (*)(char*, const char*)>(0x002BE7FCu)(dst, str);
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
inline void call_002bf558(u32 a0, u32 group, u32 sprite_id, s32 x, s32 y, u32 layer) {
    reinterpret_cast<void (*)(u32, u32, u32, s32, s32, u32)>(0x002BF558u)(
        a0, group, sprite_id, x, y, layer);
}
inline const LayoutNode* call_camp_002bf6d0(u32 group, u32 node_id) {
    return reinterpret_cast<const LayoutNode* (*)(u32, u32)>(0x002BF6D0u)(group, node_id);
}
inline void call_ui_002bf710(f32 alpha) {
    reinterpret_cast<void (*)(f32)>(0x002BF710u)(alpha);
}
inline u32 call_battle_002c5fa4(u32 a0, u32 a1, u32 a2) {
    return reinterpret_cast<u32 (*)(u32, u32, u32)>(0x002C5FA4u)(a0, a1, a2);
}
inline s32 call_battle_003340dc(u16 demon_id, s32 level) {
    return reinterpret_cast<s32 (*)(u16, s32)>(0x003340DCu)(demon_id, level);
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

inline void draw_text_node(
    const LayoutNode* base_node,
    s32 base_x,
    s32 base_y,
    const LayoutNode* sub,
    u32 font_id,
    u32 rgba,
    const char* fmt,
    const char* text,
    f32 scale_x,
    f32 alpha) {
    char buf[64];
    if (text != nullptr) {
        call_ui_002be7fc(buf, fmt, text);
    } else {
        call_ui_002be7fc_raw(buf, fmt);
    }
    const s32 px = base_x + (base_node != nullptr ? base_node->x : 0) + sub->x;
    const s32 py = base_y + (base_node != nullptr ? base_node->y : 0) + sub->y;
    call_ui_002be77c(font_id, rgba, buf, static_cast<f32>(px), static_cast<f32>(py), scale_x, 0.0f, alpha);
}

inline void draw_level_up_badge(const u8* work, u32 entry_offset, s32 x, s32 y, u32 layer) {
    const u32 rs_on = call_battle_002c5fa4(6, 1, 0);
    update_render_state(0x12ACu, rs_on);
    const f32 badge_alpha = *reinterpret_cast<const f32*>(work + entry_offset + 0x20);
    call_ui_002bf710(badge_alpha);
    call_ui_002bf460(2, kUiGroupId, 0xDAu, x, y, layer);
    call_ui_002bf710(1.0f);
    const u32 rs_off = call_battle_002c5fa4(6, 7, 0);
    update_render_state(0x12ACu, rs_off);
}

inline void draw_detail_gauge_and_frame(
    const u8* work,
    const LayoutNode* panel_node,
    s32 x_offset,
    s32 y_offset,
    s16 state_id,
    bool draw_fb_before_gauge) {
    const s32 px = x_offset + panel_node->x;
    const s32 py = y_offset + panel_node->y;

    const s32 status = call_ui_0029d8fc(state_id);
    const u32 bar_sprite = (status == 1 || status == 2 || status == 6) ? 0xF9u : 0xF8u;
    call_ui_002bf460(2, kUiGroupId, bar_sprite, px, py, 0xC4u);

    if (draw_fb_before_gauge) {
        call_ui_002bf460(2, kUiGroupId, 0xFBu, px, py, 0xC4u);
    }

    const LayoutNode* gauge_node = call_camp_002bf6d0(kUiGroupId, 0xF8u);
#ifdef H18_MUTANT_WRONG_RENDER_SLOT
    constexpr u32 kDetailSlot = 0x12ACu;
#else
    constexpr u32 kDetailSlot = 0x130Cu;
#endif
    update_render_state(kDetailSlot, 3u);
    call_0029a418(
        px + gauge_node->x,
        py + gauge_node->y,
        gauge_node->sub[0],
        gauge_node->sub[1],
        1u);

    const s32 anim_y = call_shop_002bef70(work + 0x480);
    const s32 anim_x = call_ui_002bef7c(work + 0x480);
    call_ui_002bf460(2, kUiGroupId, 0xFAu, px + anim_x, py + anim_y, 0xC9u);
    update_render_state(kDetailSlot, 0u);
}

}  // namespace

extern "C" void h18_003b4bc0_candidate(void* work_ptr, s32 x_offset, s32 y_offset) {
    const u8* work = static_cast<const u8*>(work_ptr);

    const s32 idx = *reinterpret_cast<const s32*>(work + 0xCF78);
    const s32 slot_id = *reinterpret_cast<const s8*>(work + idx * 0x620 + 0x3654);
    const u8* party_ptr = call_camp_002a89e4(slot_id);

    const s32 mode = *reinterpret_cast<const s32*>(work + 0x3534);
    const bool mode_2 = (mode == 2);
    const bool mode_3 = (mode == 3);
    const bool mode_4 = (mode == 4);
    const bool mode_5 = (mode == 5);
    const bool mode_10 = (mode == 10);

    // Header / protagonist section
    call_002bf558(2, kUiGroupId, 0x0Bu, x_offset, y_offset, 0x65u);
    call_ui_002bf460(2, kUiGroupId, 0xD1u, x_offset, y_offset, 0x65u);
    call_ui_002bf460(2, kUiGroupId, 0xD2u, x_offset, y_offset, 0x6Au);

    const LayoutNode* node_d3 = call_camp_002bf6d0(kUiGroupId, 0xD3u);
    draw_text_node(nullptr, x_offset, y_offset, node_d3, 3u, 0xFFu, "%s", call_script_002bd3ec(), 0.26f, 1.0f);

    call_ui_002bf460(2, kUiGroupId, 0xD4u, x_offset, y_offset, 0x65u);
    call_ui_002bf460(2, kUiGroupId, 0xD5u, x_offset, y_offset, 0x6Au);

    const LayoutNode* node_d6 = call_camp_002bf6d0(kUiGroupId, 0xD6u);
    const u16 title_id = *reinterpret_cast<const u16*>(party_ptr + 0x46);
    draw_text_node(
        nullptr, x_offset, y_offset, node_d6, 3u, 0xFFu, "%s", call_camp_002bd258(title_id), 0.26f, 1.0f);

    const LayoutNode* node_3ec = call_camp_002bf6d0(kUiGroupId, 0x3ECu);
    const u32 header_sprite = *reinterpret_cast<const u32*>(work + 0x628);
    call_ui_002bf460(2, kUiGroupId, header_sprite, x_offset + node_3ec->x, y_offset + node_3ec->y, 0x65u);

    const u8* filter_list = work + 0xD134;
    const u32 filter_val = *reinterpret_cast<const u32*>(work + 0xD2C4);
    const u8* active_cursor = work + 0xD04C;
    const u8* stock_cursor = work + 0xD0B0;

    // Active party loop (0..7)
    const s32 active_count = call_ui_0029ad98();
    for (s32 i = 0; i < 8; ++i) {
        if (mode_3 && call_camp_0029f248(active_cursor) == i) {
            continue;
        }

        const LayoutNode* slot_node = call_camp_002bf6d0(kUiGroupId, 0xE4u + static_cast<u32>(i));
        f32 alpha = 1.0f;
        s32 draw_x = x_offset;
        s32 draw_y = y_offset;

        if (mode_4 && call_camp_0029f248(active_cursor) == i) {
            const s32 anim_t = *reinterpret_cast<const s32*>(work + 0x3544);
            if (anim_t < 1) {
                alpha = static_cast<f32>(1 - anim_t);
            } else {
                draw_x += call_ui_002bef7c(work + 0x6B0);
                draw_y += call_shop_002bef70(work + 0x6B0);
                alpha = *reinterpret_cast<const f32*>(work + 0x6D0);
            }
        }

        if (mode_5 && work[0xD2D0 + i] != 0) {
            const s32 anim_t = *reinterpret_cast<const s32*>(work + 0x3544);
            if (anim_t <= 6) {
                alpha = static_cast<f32>(6 - anim_t) * (1.0f / 6.0f);
            }
        }

        call_ui_002bf710(alpha);
        const s32 px = draw_x + slot_node->x;
        const s32 py = draw_y + slot_node->y;
        call_002bf558(2, kUiGroupId, 9u, px, py, 0x65u);

        if (i >= active_count) {
            call_ui_002bf460(2, kUiGroupId, 0x118u, px, py, 0x6Fu);
            continue;
        } else {
            const u8* entry = work + 0xD100 + i * 2;
            const u16 demon_id = *reinterpret_cast<const u16*>(entry + 0x14);
            if (demon_id == 0) {
                const LayoutNode* node_df = call_camp_002bf6d0(kUiGroupId, 0xDFu);
                draw_text_node(
                    slot_node, draw_x, draw_y, node_df, 2u, 0xFFu, kEmptySlotStr, nullptr, 0.5f, alpha);
            } else {
                call_ui_002bf460(2, kUiGroupId, 0xDBu, px, py, 0x6Au);
                call_ui_002bf460(2, kUiGroupId, 0xDCu, px, py, 0x6Fu);
                call_ui_002bf460(2, kUiGroupId, 0xDDu, px, py, 0x74u);

                const u32 lv_delta = *reinterpret_cast<const u16*>(entry + 0x24) & 0xFFu;
                u32 name_color = 0xFFu;
                if (call_camp_0029d080(filter_list, filter_val, demon_id) != 0) {
                    name_color = 0x008400FFu;
                }

                const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0xDEu);
                call_camp_002b6f74(
                    static_cast<s16>(demon_id),
                    px + icon_node->x,
                    py + icon_node->y,
                    0x6Au,
                    1u,
                    lv_delta);

                const LayoutNode* node_df = call_camp_002bf6d0(kUiGroupId, 0xDFu);
                draw_text_node(
                    slot_node,
                    draw_x,
                    draw_y,
                    node_df,
                    2u,
                    name_color,
                    "%s",
                    call_engine_002bcff0(demon_id),
                    0.5f,
                    alpha);

                const s32 base_lv = call_script_002ae394(demon_id);
                const s32 exp_val = call_battle_003340dc(demon_id, base_lv + static_cast<s32>(lv_delta));
                const LayoutNode* num_node = call_camp_002bf6d0(kUiGroupId, 0xE3u);
                call_engine_002be16c(1u, px + num_node->x, py + num_node->y, 1u, 4u, 0x79u, "%d", exp_val);
            }

            if ((mode_4 || mode_10) &&
                *reinterpret_cast<const s16*>(work + 0x7C8 + i * 0x8C + 0x5C) != 0) {
                draw_level_up_badge(work, 0x7C8u + static_cast<u32>(i) * 0x8Cu, px, py, 0x97u);
            }
        }
        call_ui_002bf710(1.0f);
    }

    // Mode 3 expanded detail panel (active party)
    if (mode_3) {
        const s32 sel = call_camp_0029f248(active_cursor);
        const LayoutNode* panel_node = call_camp_002bf6d0(kUiGroupId, static_cast<u32>(sel) + 0x103u);
        const s32 px = x_offset + panel_node->x;
        const s32 py = y_offset + panel_node->y;

        call_ui_002bf710(1.0f);
        call_ui_002bf710(*reinterpret_cast<const f32*>(work + 0x414));
        call_002bf558(2, kUiGroupId, 0x0Au, px, py, 0xBFu);
        call_ui_002bf710(1.0f);
        call_ui_002bf460(2, kUiGroupId, 0xF7u, px, py, 0xC4u);

        const s32 sel_state_idx = call_camp_0029f248(active_cursor);
        const s16 state_id = *reinterpret_cast<const s16*>(work + 0x357E + sel_state_idx * 2);
        draw_detail_gauge_and_frame(work, panel_node, x_offset, y_offset, state_id, false);

        const u8* entry = work + 0xD100 + sel * 2;
        const u16 demon_id = *reinterpret_cast<const u16*>(entry + 0x14);
        if (demon_id == 0) {
            const LayoutNode* node_fe = call_camp_002bf6d0(kUiGroupId, 0xFEu);
            draw_text_node(
                panel_node,
                x_offset,
                y_offset,
                node_fe,
                2u,
                0xFFFFFFFFu,
                kEmptySlotStr,
                nullptr,
                0.2f,
                1.0f);
        } else {
            call_ui_002bf460(2, kUiGroupId, 0xFBu, px, py, 0xC4u);
            call_ui_002bf460(2, kUiGroupId, 0xFCu, px, py, 0xC9u);

            const u32 lv_delta = *reinterpret_cast<const u16*>(entry + 0x24) & 0xFFu;
            u32 name_color = 0xFFFFFFFFu;
            if (call_camp_0029d080(filter_list, filter_val, demon_id) != 0) {
                name_color = 0x008400FFu;
            }

            const LayoutNode* node_fe = call_camp_002bf6d0(kUiGroupId, 0xFEu);
            draw_text_node(
                panel_node,
                x_offset,
                y_offset,
                node_fe,
                3u,
                name_color,
                "%s",
                call_engine_002bcff0(demon_id),
                0.2f,
                1.0f);

            const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0xFDu);
            call_camp_002b6f74(
                static_cast<s16>(demon_id),
                px + icon_node->x,
                py + icon_node->y,
                0xC9u,
                1u,
                lv_delta);

            const s32 base_lv = call_script_002ae394(demon_id);
            const s32 exp_val = call_battle_003340dc(demon_id, base_lv + static_cast<s32>(lv_delta));
            const LayoutNode* num_node = call_camp_002bf6d0(kUiGroupId, 0x102u);
            call_engine_002be16c(1u, px + num_node->x, py + num_node->y, 1u, 4u, 0xC9u, "%d", exp_val);
        }
    }

    // Stock demon loop (0..7)
    const s32 stock_count = call_script_0029cb94(party_ptr);
#ifdef H18_MUTANT_SKIP_STOCK_LOOP
    for (s32 i = 0; i < 0; ++i) {
#else
    for (s32 i = 0; i < 8; ++i) {
#endif
        if (mode_2 && call_camp_0029f248(stock_cursor) == i) {
            continue;
        }

        const LayoutNode* slot_node = call_camp_002bf6d0(kUiGroupId, static_cast<u32>(i) + 0xECu);
        const s32 px = x_offset + slot_node->x;
        const s32 py = y_offset + slot_node->y;

        call_ui_002bf710(1.0f);
        call_002bf558(2, kUiGroupId, 9u, px, py, 0x97u);

        if (i >= stock_count) {
            call_ui_002bf460(2, kUiGroupId, 0x118u, px, py, 0x9Cu);
            continue;
        }

        if (mode_3 && call_camp_0029f248(stock_cursor) == i) {
            call_ui_002bf460(2, kUiGroupId, 0xDAu, px, py, 0x9Au);
        }

        const u16 demon_id = *reinterpret_cast<const u16*>(party_ptr + 0x34 + i * 2);
        if (demon_id == 0) {
            const LayoutNode* node_df = call_camp_002bf6d0(kUiGroupId, 0xDFu);
            draw_text_node(
                slot_node, x_offset, y_offset, node_df, 2u, 0xFFu, kEmptySlotStr, nullptr, 0.375f, 1.0f);
        } else {
            call_ui_002bf460(2, kUiGroupId, 0xDBu, px, py, 0x9Cu);
            call_ui_002bf460(2, kUiGroupId, 0xDCu, px, py, 0xA1u);
            call_ui_002bf460(2, kUiGroupId, 0xDDu, px, py, 0xA6u);

            const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0xDEu);
            call_camp_002b6f74(
                static_cast<s16>(demon_id),
                px + icon_node->x,
                py + icon_node->y,
                0x9Cu,
                0u,
                0u);

            u32 name_color = 0xFFu;
            if (call_camp_0026a9fc(demon_id) == 0) {
                name_color = 0x5A5A5AFFu;
            }
            if (call_camp_0029d080(filter_list, filter_val, demon_id) != 0) {
                name_color = 0x5A5A5AFFu;
            }
#ifndef H18_MUTANT_BAD_MODE3_COLOR
            if (mode_3 && call_camp_0029f248(stock_cursor) == i) {
                name_color = 0xFFu;
            }
#endif

            const LayoutNode* node_df = call_camp_002bf6d0(kUiGroupId, 0xDFu);
            draw_text_node(
                slot_node,
                x_offset,
                y_offset,
                node_df,
                2u,
                name_color,
                "%s",
                call_engine_002bcff0(demon_id),
                0.375f,
                1.0f);

            const s32 stat_val = call_battle_0029abc0(demon_id);
            const LayoutNode* num_node = call_camp_002bf6d0(kUiGroupId, 0xE3u);
            call_engine_002be16c(1u, px + num_node->x, py + num_node->y, 1u, 4u, 0xABu, "%d", stat_val);
        }

        if (mode_10 && *reinterpret_cast<const s16*>(work + 0xC28 + i * 0x8C + 0x5C) != 0) {
            draw_level_up_badge(work, 0xC28u + static_cast<u32>(i) * 0x8Cu, px, py, 0xABu);
        }
    }

    // Mode 2 / Mode 5 expanded detail panel (stock)
    if (mode_2 || mode_5) {
        const s32 sel = call_camp_0029f248(stock_cursor);
        const LayoutNode* panel_node = call_camp_002bf6d0(kUiGroupId, static_cast<u32>(sel) + 0x10Bu);
        const s32 px = x_offset + panel_node->x;
        const s32 py = y_offset + panel_node->y;

        call_ui_002bf710(1.0f);
        call_ui_002bf710(*reinterpret_cast<const f32*>(work + 0x414));
        call_002bf558(2, kUiGroupId, 0x0Au, px, py, 0xBFu);
        call_ui_002bf710(1.0f);
        call_ui_002bf460(2, kUiGroupId, 0xF7u, px, py, 0xC4u);

        const s32 sel_state_idx = call_camp_0029f248(stock_cursor);
        const s16 state_id = *reinterpret_cast<const s16*>(work + 0x358E + sel_state_idx * 2);
        draw_detail_gauge_and_frame(work, panel_node, x_offset, y_offset, state_id, true);

        call_ui_002bf460(2, kUiGroupId, 0xFCu, px, py, 0xC9u);

        const u16 demon_id = *reinterpret_cast<const u16*>(party_ptr + 0x34 + sel * 2);
        u32 name_color = 0xFFFFFFFFu;
        if (call_camp_0026a9fc(demon_id) == 0) {
            name_color = 0x5A5A5AFFu;
        }
        if (call_camp_0029d080(filter_list, filter_val, demon_id) != 0) {
            name_color = 0x5A5A5AFFu;
        }

        const LayoutNode* node_fe = call_camp_002bf6d0(kUiGroupId, 0xFEu);
        draw_text_node(
            panel_node,
            x_offset,
            y_offset,
            node_fe,
            3u,
            name_color,
            "%s",
            call_engine_002bcff0(demon_id),
            0.2f,
            1.0f);

        const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0xFDu);
        call_camp_002b6f74(
            static_cast<s16>(demon_id),
            px + icon_node->x,
            py + icon_node->y,
            0xC9u,
            0u,
            0u);

        const s32 stat_val = call_battle_0029abc0(demon_id);
        const LayoutNode* num_node = call_camp_002bf6d0(kUiGroupId, 0x102u);
        call_engine_002be16c(1u, px + num_node->x, py + num_node->y, 1u, 4u, 0xC9u, "%d", stat_val);
    }
}
