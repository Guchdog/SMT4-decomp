#include "types.h"

#include <cstdint>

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
constexpr u32 kUiGroupId = 0x24u;

inline u8* call_00262a44(void* arg0) {
    return reinterpret_cast<u8* (*)(void*)>(0x00262A44u)(arg0);
}
inline void call_camp_00258308(u16 item_id, s32 x, s32 y, u32 layer) {
    reinterpret_cast<void (*)(u16, s32, s32, u32)>(0x00258308u)(item_id, x, y, layer);
}
inline void call_camp_002883bc(u16 item_id, u16* out_count) {
    reinterpret_cast<void (*)(u16, u16*)>(0x002883BCu)(item_id, out_count);
}
inline void call_camp_00290c38(void* cursor, s32 a1, s32 a2) {
    reinterpret_cast<void (*)(void*, s32, s32)>(0x00290C38u)(cursor, a1, a2);
}
inline void call_0029a418(s32 x, s32 y, s32 w, s32 h, u32 a4) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, u32)>(0x0029A418u)(x, y, w, h, a4);
}
inline s32 call_camp_0029d8e4(const void* cursor) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029D8E4u)(cursor);
}
inline s32 call_ui_0029d8fc(s16 id) {
    return reinterpret_cast<s32 (*)(s16)>(0x0029D8FCu)(id);
}
inline u32 call_camp_0029e080() {
    return reinterpret_cast<u32 (*)()>(0x0029E080u)();
}
inline s32 call_camp_0029e990(const void* entry) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029E990u)(entry);
}
inline s32 call_camp_0029f248(const void* cursor) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029F248u)(cursor);
}
inline s32 call_camp_0029f260(const void* cursor) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029F260u)(cursor);
}
inline const s32* call_camp_002a8a08() {
    return reinterpret_cast<const s32* (*)()>(0x002A8A08u)();
}
inline const u8* call_camp_002b0824(u16 item_id) {
    return reinterpret_cast<const u8* (*)(u16)>(0x002B0824u)(item_id);
}
inline void call_ui_002b6a98(s16 item_id, s32 x, s32 y, u32 layer, u32 a4) {
    reinterpret_cast<void (*)(s16, s32, s32, u32, u32)>(0x002B6A98u)(
        item_id, x, y, layer, a4);
}
inline s32 call_engine_002b7118(const char* text, u32 font_id) {
    return reinterpret_cast<s32 (*)(const char*, u32)>(0x002B7118u)(text, font_id);
}
inline const u8* call_camp_002b9364(u32 item_id) {
    return reinterpret_cast<const u8* (*)(u32)>(0x002B9364u)(item_id);
}
inline const char* call_script_002bd020(u16 item_id, u32 a1) {
    return reinterpret_cast<const char* (*)(u16, u32)>(0x002BD020u)(item_id, a1);
}
inline const char* call_camp_002bd258(u16 item_id) {
    return reinterpret_cast<const char* (*)(u16)>(0x002BD258u)(item_id);
}
inline void call_engine_002be16c(
    u32 a0, s32 x, s32 y, u32 a3, u32 a4, u32 layer, const char* fmt, s32 val) {
    reinterpret_cast<void (*)(u32, s32, s32, u32, u32, u32, const char*, s32)>(0x002BE16Cu)(
        a0, x, y, a3, a4, layer, fmt, val);
}
inline void call_002be4dc(u32 rgba) {
    reinterpret_cast<void (*)(u32)>(0x002BE4DCu)(rgba);
}
inline void call_ui_002be77c(
    u32 font_id, u32 rgba, const char* text, f32 x, f32 y, f32 scale_x, f32 rot, f32 alpha) {
    reinterpret_cast<void (*)(u32, u32, const char*, f32, f32, f32, f32, f32)>(0x002BE77Cu)(
        font_id, rgba, text, x, y, scale_x, rot, alpha);
}
inline void call_ui_002be7fc(char* dst, const char* fmt, const char* src) {
    // 0x002BE7FC is a Thumb varargs formatter; bit 0 selects Thumb state.
    reinterpret_cast<void (*)(char*, const char*, const char*)>(0x002BE7FCu | 1u)(
        dst, fmt, src);
}
inline void call_script_002bef14() {
    reinterpret_cast<void (*)()>(0x002BEF14u)();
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

void update_render_state_slot(u32 slot_offset, u32 value) {
    u8* base = *reinterpret_cast<u8* const*>(kRenderStateGlobalPtrAddr);
    auto* slot = reinterpret_cast<RenderStateSlot*>(base + slot_offset);
    u32 prev = slot->entries[slot->index];
    slot->entries[slot->index] = value;
    if (slot->dirty_flag != 0 || prev != value) {
        slot->callback(value);
        slot->dirty_flag = 0;
    }
}

s32 read_item_count(u16 item_id, bool use_special) {
    if (use_special) {
        u16 count = 0;
        call_camp_002883bc(item_id, &count);
        return static_cast<s32>(count);
    }
    const u8* info = call_camp_002b0824(item_id);
    return static_cast<s32>(info[0x48]);
}

void draw_list_item_card(
    const u8* item, bool use_special, s32 item_x, s32 item_y, u32 container_node_id,
    u32 icon_layer, u32 icon_bg_layer, char* text_buf) {
    const LayoutNode* box = call_camp_002bf6d0(kUiGroupId, container_node_id);
    const s32 bx = item_x + box->x;
    const s32 by = item_y + box->y;

    call_ui_002bf460(2u, kUiGroupId, 0x113u, bx, by, 0x6Au);
    call_ui_002bf460(2u, kUiGroupId, 0x114u, bx, by, 0x6Fu);

    const u16 item_id = *reinterpret_cast<const u16*>(item);
    const LayoutNode* name_node = call_camp_002bf6d0(kUiGroupId, 0x118u);
    call_ui_002be7fc(text_buf, "%s", call_camp_002bd258(item_id));
    const s32 name_w = call_engine_002b7118(text_buf, 1u);
    call_ui_002be77c(
        1u,
        0xFFu,
        text_buf,
        static_cast<f32>(bx + name_node->x + (*name_node->sub - name_w) / 2),
        static_cast<f32>(by + name_node->y),
        0.0f,
        0.0f,
        1.0f);

    const LayoutNode* sub_node = call_camp_002bf6d0(kUiGroupId, 0x119u);
    call_ui_002be7fc(text_buf, "%s", call_script_002bd020(item_id, 0u));
    const s32 sub_w = call_engine_002b7118(text_buf, 2u);
    call_ui_002be77c(
        2u,
        0x7A4C00FFu,
        text_buf,
        static_cast<f32>(bx + sub_node->x + (*sub_node->sub - sub_w) / 2),
        static_cast<f32>(by + sub_node->y),
        0.0f,
        0.0f,
        1.0f);

    const LayoutNode* cnt_node = call_camp_002bf6d0(kUiGroupId, 0x117u);
    const s32 cnt = read_item_count(item_id, use_special);
    call_002be4dc(0xFFu);
    call_engine_002be16c(0u, bx + cnt_node->x, by + cnt_node->y, 1u, 2u, 0x79u, "%d", cnt);
    call_script_002bef14();

    const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0x115u);
    const s32 ix = bx + icon_node->x;
    const s32 iy = by + icon_node->y;
    call_ui_002b6a98(*reinterpret_cast<const s16*>(item), ix, iy, icon_layer, 1u);
    call_camp_00258308(item_id, ix, iy, icon_bg_layer);
}

void draw_detail_item_card(
    const u8* item, bool use_special, s32 px, s32 py, u32 box_node_id, u32 bg_sprite_id,
    u32 bg_layer1, u32 bg_layer2, u32 name_color, bool draw_highlight,
    f32 highlight_alpha, char* text_buf) {
    const LayoutNode* box = call_camp_002bf6d0(kUiGroupId, box_node_id);
    const s32 bx = px + box->x;
    const s32 by = py + box->y;

    call_ui_002bf460(2u, kUiGroupId, bg_sprite_id, bx, by, bg_layer1);
    call_ui_002bf460(2u, kUiGroupId, 0x135u, bx, by, bg_layer2);

    const u16 item_id = *reinterpret_cast<const u16*>(item);
    const LayoutNode* name_node = call_camp_002bf6d0(kUiGroupId, 0x139u);
    call_ui_002be7fc(text_buf, "%s", call_camp_002bd258(item_id));
    call_ui_002be77c(
        2u,
        name_color,
        text_buf,
        static_cast<f32>(bx + name_node->x),
        static_cast<f32>(by + name_node->y),
        0.0f,
        0.0f,
        1.0f);

    const LayoutNode* sub_node = call_camp_002bf6d0(kUiGroupId, 0x13Au);
    call_ui_002be7fc(text_buf, "%s", call_script_002bd020(item_id, 0u));
    const s32 sub_w = call_engine_002b7118(text_buf, 2u);
    call_ui_002be77c(
        2u,
        0xF49800FFu,
        text_buf,
        static_cast<f32>(bx + sub_node->x + (*sub_node->sub - sub_w) / 2),
        static_cast<f32>(by + sub_node->y),
        0.0f,
        0.0f,
        1.0f);

    const LayoutNode* cnt_node = call_camp_002bf6d0(kUiGroupId, 0x138u);
    const s32 cnt = read_item_count(item_id, use_special);
    call_engine_002be16c(0u, bx + cnt_node->x, by + cnt_node->y, 1u, 2u, 0x8Du, "%d", cnt);

    const LayoutNode* icon_node = call_camp_002bf6d0(kUiGroupId, 0x136u);
    const s32 ix = bx + icon_node->x;
    const s32 iy = by + icon_node->y;
    call_ui_002b6a98(*reinterpret_cast<const s16*>(item), ix, iy, 0x8Du, 1u);

    if (draw_highlight) {
        update_render_state_slot(0x12ACu, call_battle_002c5fa4(6u, 1u, 0u));
        call_ui_002bf460(2u, kUiGroupId, 0x58u, ix, iy, 0x97u);
        call_ui_002bf710(highlight_alpha);
        call_ui_002bf460(2u, kUiGroupId, 0x59u, ix, iy, 0x97u);
        call_ui_002bf710(1.0f);
        update_render_state_slot(0x12ACu, call_battle_002c5fa4(6u, 7u, 0u));
    }

    call_camp_00258308(item_id, ix, iy, 0x9Cu);
}

void draw_pulse_overlay(s32 base_x, s32 base_y, f32 pulse_alpha) {
    call_ui_002bf710(pulse_alpha);
    update_render_state_slot(0x12ACu, call_battle_002c5fa4(6u, 1u, 0u));
    call_ui_002bf460(2u, kUiGroupId, 0x1EAu, base_x, base_y, 0x79u);
    update_render_state_slot(0x12ACu, call_battle_002c5fa4(6u, 7u, 0u));
    call_ui_002bf710(1.0f);
}

}  // namespace

extern "C" void Ui_MikadoCastleScene(void* arg0, void* arg1, s32 flag) {
    u8* const work = call_00262a44(arg0);
    if (work == nullptr) {
        return;
    }

    const s32 base_x = static_cast<s32>(reinterpret_cast<std::uintptr_t>(arg0));
    const s32 base_y = static_cast<s32>(reinterpret_cast<std::uintptr_t>(arg1));
    char text_buf[64];

    call_002bf558(2u, kUiGroupId, 3u, base_x, base_y, 0x65u);
    call_ui_002bf460(2u, kUiGroupId, 0x10Eu, base_x, base_y, 0x6Au);
    call_ui_002bf460(2u, kUiGroupId, 0x10Fu, base_x, base_y, 0x6Au);
    call_ui_002bf460(2u, kUiGroupId, 0x110u, base_x, base_y, 0x6Au);
    call_ui_002bf460(2u, kUiGroupId, 0x111u, base_x, base_y, 0x6Au);
    call_ui_002bf460(2u, kUiGroupId, 0x4Fu, base_x, base_y, 0x6Au);

    u8* const work_6c00 = work + 0x6C00u;
    const u16 top_row_idx = *reinterpret_cast<const u16*>(work_6c00 + 0xE2u);
    const u64 top_entry64 =
        *reinterpret_cast<const u64*>(work + 0x1390u + static_cast<u32>(top_row_idx) * 8u);
    const u32 top_item_id = static_cast<u32>((top_entry64 >> 34) & 0x7FFFu);
    const u8* const top_item = call_camp_002b9364(top_item_id);

    const LayoutNode* title_node = call_camp_002bf6d0(kUiGroupId, 0x4Du);
    u32 title_color = 0xFFFFFFFFu;
    u32 req_color = 0xFFFFFFFFu;
    const u32 party_flag = call_camp_0029e080();
    const u16 top_item_id16 = *reinterpret_cast<const u16*>(top_item);

    if (top_item[3] > party_flag) {
        req_color = 0xDC0F14FFu;
        title_color = 0x5A5A5AFFu;
    } else if (call_camp_002b0824(top_item_id16) != 0) {
        title_color = 0x5A5A5AFFu;
    } else if (work_6c00[0xE0] == 0) {
        title_color = 0x72E027FFu;
    }

    call_ui_002be7fc(text_buf, "%s", call_camp_002bd258(top_item_id16));
    call_ui_002be77c(
        2u,
        title_color,
        text_buf,
        static_cast<f32>(base_x + title_node->x),
        static_cast<f32>(base_y + title_node->y),
        0.0f,
        0.0f,
        1.0f);

    const LayoutNode* desc_node = call_camp_002bf6d0(kUiGroupId, 0x4Eu);
    call_ui_002be7fc(text_buf, "%s", call_script_002bd020(top_item_id16, 0u));
    call_ui_002be77c(
        2u,
        0xF49800FFu,
        text_buf,
        static_cast<f32>(base_x + desc_node->x),
        static_cast<f32>(base_y + desc_node->y),
        0.0f,
        0.0f,
        1.0f);

    const LayoutNode* req_node = call_camp_002bf6d0(kUiGroupId, 0x51u);
    call_002be4dc(req_color);
    call_engine_002be16c(
        0u,
        base_x + req_node->x,
        base_y + req_node->y,
        1u,
        2u,
        0x6Fu,
        "%d",
        static_cast<s32>(top_item[3]));
    call_script_002bef14();

    if (work_6c00[0xE0] == 0) {
        const s32 timer = *reinterpret_cast<const s32*>(work + 0x3FCu);
        const s32 anim_off = (timer / 4) % 3;
        call_ui_002bf460(2u, kUiGroupId, 0x1E9u, base_x + anim_off, base_y, 0x79u);
        draw_pulse_overlay(base_x, base_y, *reinterpret_cast<const f32*>(work + 0x44u));
    }

    void* const cursor = work + 0x6C7Cu;
    const s32 scroll = call_camp_0029f260(cursor);
    for (s32 i = 0; i < call_camp_0029d8e4(cursor); ++i) {
        const u32 row_slot = static_cast<u32>(scroll + i);
        const u16 row_idx = *reinterpret_cast<const u16*>(work_6c00 + 0xE2u + row_slot * 2u);
        const LayoutNode* row_node = call_camp_002bf6d0(kUiGroupId, static_cast<u32>(i + 0x125));
        const s32 item_x = base_x + row_node->x;
        const s32 item_y = base_y + row_node->y;

        const u8* const entry = work + static_cast<u32>(row_idx) * 8u + 0x1390u;
        const u32 raw0 = *reinterpret_cast<const u32*>(entry);
        const u32 raw1 = *reinterpret_cast<const u32*>(entry + 4);

        const u8* const item1 = call_camp_002b9364(raw0 & 0x7FFFu);
        draw_list_item_card(
            item1, (raw0 >> 30) == 3u, item_x, item_y, 0x11Au, 0x79u, 0x7Eu, text_buf);

        const u8* const item2 = call_camp_002b9364((raw0 >> 15) & 0x7FFFu);
        draw_list_item_card(
            item2, (raw1 & 3u) == 3u, item_x, item_y, 0x11Bu, 0x6Fu, 0x74u, text_buf);

        const LayoutNode* price_node = call_camp_002bf6d0(kUiGroupId, 0x123u);
        const s32 price = call_camp_0029e990(entry);
        const s32 money = *call_camp_002a8a08();
        call_002be4dc(money < price ? 0xDC0F14FFu : 0xFFu);
        call_engine_002be16c(
            0u, item_x + price_node->x, item_y + price_node->y, 1u, 8u, 0x79u, "%d", price);
        call_script_002bef14();
    }

    const s32 scroll2 = call_camp_0029f260(cursor);
    const s32 rel = call_camp_0029f248(cursor);
    const s32 sel_slot = scroll2 + rel;

    if (flag != 0) {
        const u16 sel_row_idx =
            *reinterpret_cast<const u16*>(work_6c00 + 0xE2u + static_cast<u32>(sel_slot) * 2u);
        const s32 rel_panel = call_camp_0029f248(cursor);
        const LayoutNode* sel_node =
            call_camp_002bf6d0(kUiGroupId, static_cast<u32>(rel_panel + 0x146));
        const s32 px = base_x + sel_node->x;
        const s32 py = base_y + sel_node->y;

        call_ui_002bf710(*reinterpret_cast<const f32*>(work + 0x44u));
        call_ui_002bf460(2u, kUiGroupId, 0x12Au, px, py, 0x79u);
        call_ui_002bf460(2u, kUiGroupId, 0x12Bu, px, py, 0x79u);
        call_ui_002bf460(2u, kUiGroupId, 0x12Cu, px, py, 0x79u);
        call_ui_002bf710(1.0f);
        call_ui_002bf460(2u, kUiGroupId, 0x12Du, px, py, 0x7Eu);

        const s32 rel_kind = call_camp_0029f248(cursor);
        const s16 kind_arg = *reinterpret_cast<const s16*>(work + 0x438u + rel_kind * 2);
        const s32 kind = call_ui_0029d8fc(kind_arg);
        if (kind == 1 || kind == 2 || kind == 6) {
            call_ui_002bf460(2u, kUiGroupId, 0x130u, px, py, 0x7Eu);
        } else {
            call_ui_002bf460(2u, kUiGroupId, 0x12Fu, px, py, 0x7Eu);
        }

        const LayoutNode* clip_node = call_camp_002bf6d0(kUiGroupId, 0x12Fu);
        update_render_state_slot(0x130Cu, 3u);
        call_0029a418(
            px + clip_node->x, py + clip_node->y, clip_node->sub[0], clip_node->sub[1], 1u);

        const s32 anim_y = call_shop_002bef70(work + 0xB0u);
        const s32 anim_x = call_ui_002bef7c(work + 0xB0u);
        call_ui_002bf460(2u, kUiGroupId, 0x131u, px + anim_x, py + anim_y, 0x83u);
        update_render_state_slot(0x130Cu, 0u);

        const u8* const sel_entry = work + static_cast<u32>(sel_row_idx) * 8u + 0x1390u;
        const u32 sel_raw0 = *reinterpret_cast<const u32*>(sel_entry);
        const u32 sel_raw1 = *reinterpret_cast<const u32*>(sel_entry + 4);
        const f32 hl_alpha = *reinterpret_cast<const f32*>(work + 0x15Cu);

        const u8* const detail_item_a = call_camp_002b9364(sel_raw0 & 0x7FFFu);
        draw_detail_item_card(
            detail_item_a,
            (sel_raw0 >> 30) == 3u,
            px,
            py,
            0x13Bu,
            0x133u,
            0x83u,
            0x88u,
            work_6c00[0xE0] == 1 ? 0x72E027FFu : 0xFFFFFFFFu,
            work_6c00[0xE0] == 1,
            hl_alpha,
            text_buf);

        const u8* const detail_item_b = call_camp_002b9364((sel_raw0 >> 15) & 0x7FFFu);
        draw_detail_item_card(
            detail_item_b,
            (sel_raw1 & 3u) == 3u,
            px,
            py,
            0x13Cu,
            0x134u,
            0x6Au,
            0x6Fu,
            work_6c00[0xE0] == 2 ? 0x72E027FFu : 0xFFFFFFFFu,
            work_6c00[0xE0] == 2,
            hl_alpha,
            text_buf);

        const s32 sel_price = call_camp_0029e990(sel_entry);
        const s32 money = *call_camp_002a8a08();
        call_002be4dc(money < sel_price ? 0xDC0F14FFu : 0xFFFFFFFFu);
        const LayoutNode* sel_price_node = call_camp_002bf6d0(kUiGroupId, 0x144u);
        call_engine_002be16c(
            0u,
            px + sel_price_node->x,
            py + sel_price_node->y,
            1u,
            8u,
            0x8Du,
            "%d",
            sel_price);
        call_script_002bef14();
    }

    call_camp_00290c38(cursor, base_x, base_x);
}
