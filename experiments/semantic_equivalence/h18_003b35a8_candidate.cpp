#include "types.h"
#include <cstddef>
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
constexpr u32 kUiGroupId = 0x28u;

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

inline u8* g_render_state() {
    return *reinterpret_cast<u8* const*>(static_cast<std::uintptr_t>(kRenderStateGlobalPtrAddr));
}

// External callee wrappers (pinned code.bin VAs)
inline s32 call_func_0025b920(u32 item_id) {
    return reinterpret_cast<s32 (*)(u32)>(0x0025B920u)(item_id);
}

inline void call_002889f8(s16 skill_id, s32 x, s32 y, u32 a3) {
    reinterpret_cast<void (*)(s16, s32, s32, u32)>(0x002889F8u)(skill_id, x, y, a3);
}

inline void call_00288aac(s32 x, s32 y, u32 a2) {
    reinterpret_cast<void (*)(s32, s32, u32)>(0x00288AACu)(x, y, a2);
}

inline s32 call_func_00295f04(u16 demon_id, s32 level) {
    return reinterpret_cast<s32 (*)(u16, s32)>(0x00295F04u)(demon_id, level);
}

inline s32 call_func_002961cc(s32 level) {
    return reinterpret_cast<s32 (*)(s32)>(0x002961CCu)(level);
}

inline u8* call_camp_002a89e4(s32 member_idx) {
    return reinterpret_cast<u8* (*)(s32)>(0x002A89E4u)(member_idx);
}

inline u8* call_camp_002a8a08() {
    return reinterpret_cast<u8* (*)()>(0x002A8A08u)();
}

inline s32 call_ui_002b0788(s16 skill_id) {
    return reinterpret_cast<s32 (*)(s16)>(0x002B0788u)(skill_id);
}

inline void call_ui_002b0908(
    u32 a0, u32 group, u32 sprite_id, s32 x, s32 y, s32 w, s32 h, u32 layer) {
    reinterpret_cast<void (*)(u32, u32, u32, s32, s32, s32, s32, u32)>(0x002B0908u)(
        a0, group, sprite_id, x, y, w, h, layer);
}

inline void call_script_002b2808(void* obj, s16 x, s16 y) {
    reinterpret_cast<void (*)(void*, s16, s16)>(0x002B2808u)(obj, x, y);
}

inline u8* call_script_002b66ec() {
    return reinterpret_cast<u8* (*)()>(0x002B66ECu)();
}

inline s32 call_engine_002b7118(const char* text, u32 style) {
    return reinterpret_cast<s32 (*)(const char*, u32)>(0x002B7118u)(text, style);
}

inline void call_ui_002b9708(void* obj, f32 x_offset) {
    reinterpret_cast<void (*)(void*, f32)>(0x002B9708u)(obj, x_offset);
}

inline f32 call_ui_002ba46c(void* render_state, f32 v) {
    return reinterpret_cast<f32 (*)(void*, f32)>(0x002BA46Cu)(render_state, v);
}

inline const char* call_camp_002bd258(u16 demon_id) {
    return reinterpret_cast<const char* (*)(u16)>(0x002BD258u)(demon_id);
}

inline const char* call_script_002bd3ec() {
    return reinterpret_cast<const char* (*)()>(0x002BD3ECu)();
}

inline void call_engine_002be16c(
    u32 a0, s32 x, s32 y, u32 a3, u32 a4, u32 layer, const char* fmt, s32 val) {
    reinterpret_cast<void (*)(u32, s32, s32, u32, u32, u32, const char*, s32)>(0x002BE16Cu)(
        a0, x, y, a3, a4, layer, fmt, val);
}

inline void call_ui_002be4dc(u32 color) {
    reinterpret_cast<void (*)(u32)>(0x002BE4DCu)(color);
}

inline void call_ui_002be548(s16 item_id, s32 x, s32 y, u32 layer, u32 a4) {
    reinterpret_cast<void (*)(s16, s32, s32, u32, u32)>(0x002BE548u)(item_id, x, y, layer, a4);
}

inline void call_ui_002be77c(
    u32 font_id, u32 rgba, const char* text, f32 x, f32 y, f32 scale_x, f32 scale_y, f32 alpha) {
    reinterpret_cast<void (*)(u32, u32, const char*, f32, f32, f32, f32, f32)>(0x002BE77Cu)(
        font_id, rgba, text, x, y, scale_x, scale_y, alpha);
}

inline void call_ui_002be7fc(char* dst, const char* fmt, const char* src) {
    reinterpret_cast<void (*)(char*, const char*, const char*)>(0x002BE7FCu)(dst, fmt, src);
}

inline const char* call_ui_002be828(u32 item_id, u32 a1) {
    return reinterpret_cast<const char* (*)(u32, u32)>(0x002BE828u)(item_id, a1);
}

inline void call_ui_002bef14() {
    reinterpret_cast<void (*)()>(0x002BEF14u)();
}

inline s32 call_ui_002bef7c(const void* anim_work) {
    return reinterpret_cast<s32 (*)(const void*)>(0x002BEF7Cu)(anim_work);
}

inline void call_ui_002bf460(u32 a0, u32 group, u32 sprite_id, s32 x, s32 y, u32 layer) {
    reinterpret_cast<void (*)(u32, u32, u32, s32, s32, u32)>(0x002BF460u)(
        a0, group, sprite_id, x, y, layer);
}

inline void call_ui_002bf558(u32 a0, u32 group, u32 sprite_id, s32 x, s32 y, u32 layer) {
    reinterpret_cast<void (*)(u32, u32, u32, s32, s32, u32)>(0x002BF558u)(
        a0, group, sprite_id, x, y, layer);
}

inline const LayoutNode* call_ui_002bf6d0(u32 group, u32 node_id) {
    return reinterpret_cast<const LayoutNode* (*)(u32, u32)>(0x002BF6D0u)(group, node_id);
}

inline void call_ui_002bf710(f32 alpha) {
    reinterpret_cast<void (*)(f32)>(0x002BF710u)(alpha);
}

inline u32 call_battle_002c5fa4(u32 a0, u32 a1, u32 a2) {
    return reinterpret_cast<u32 (*)(u32, u32, u32)>(0x002C5FA4u)(a0, a1, a2);
}

inline s32 call_ui_002c615c_rem(s32 numerator, s32 denominator) {
    const u64 res = reinterpret_cast<u64 (*)(s32, s32)>(0x002C615Cu)(numerator, denominator);
    return static_cast<s32>(res >> 32);
}

inline void call_camp_0031ed1c(
    s16 demon_id, s32 x1, s32 y1, u32 layer, u32 a4, s32 x0, s32 y0, s32 w, s32 h) {
    reinterpret_cast<void (*)(s16, s32, s32, u32, u32, s32, s32, s32, s32)>(0x0031ED1Cu)(
        demon_id, x1, y1, layer, a4, x0, y0, w, h);
}

inline void update_render_state(u32 slot_offset, u32 value) {
    u8* base = g_render_state();
    auto* slot = reinterpret_cast<RenderStateSlot*>(base + slot_offset);
    const u32 prev = slot->entries[slot->index];
    slot->entries[slot->index] = value;
    if (slot->dirty_flag != 0 || prev != value) {
        slot->callback(value);
        slot->dirty_flag = 0;
    }
}

inline u16 get_slot_skill_mask(s32 member_idx) {
    if (member_idx < 0) {
        return read_at<u16>(call_script_002b66ec(), 0x72);
    }
    return read_at<u16>(call_camp_002a89e4(member_idx), 0x44);
}

inline u8 get_slot_level(s32 slot_i, s32 member_idx) {
    if (slot_i == 0) {
        return read_at<u8>(call_script_002b66ec(), 0x76);
    }
    return read_at<u8>(call_camp_002a89e4(member_idx), 0x48);
}

inline bool has_level_up(const void* work, s32 unit_slot, u8 level) {
    if (read_at<s16>(work, 0xD49A + static_cast<std::size_t>(unit_slot) * 2) > 0) {
        return true;
    }
    return static_cast<s32>(level) >
           static_cast<s32>(read_at<s8>(work, 0xD530 + static_cast<std::size_t>(unit_slot)));
}

}  // namespace

// Note: contract names r1 as `y_offset`, though it offsets screen X in this renderer.
extern "C" __attribute__((used)) s32 h18_003b35a8_candidate(
    void* work_raw, s32 y_offset, s32 param2) {
    u8* work = static_cast<u8*>(work_raw);

    const s32 x_base = static_cast<s32>(call_ui_002ba46c(g_render_state(), 0.32f)) + y_offset;
    u8* party_ptr = call_camp_002a8a08();

    call_ui_002bf558(2u, kUiGroupId, 0u, x_base, param2, 0x65u);
    const u8 mode = read_at<u8>(work, 0x3560);
    if (mode == 0) {
        call_ui_002bf558(2u, kUiGroupId, 1u, x_base, param2, 0x65u);
        call_ui_002bf460(2u, kUiGroupId, 0x3Cu, x_base, param2, 0x6Au);
        call_ui_002bf460(2u, kUiGroupId, 4u, x_base, param2, 0x6Au);
    }
    if (mode == 1) {
        call_ui_002bf558(2u, kUiGroupId, 1u, x_base, param2, 0x65u);
        call_ui_002bf460(2u, kUiGroupId, 0x3Du, x_base, param2, 0x6Au);
        call_ui_002bf460(2u, kUiGroupId, 5u, x_base, param2, 0x6Au);
    }
    if (mode == 2) {
        call_ui_002bf558(2u, kUiGroupId, 1u, x_base, param2, 0x65u);
        call_ui_002bf460(2u, kUiGroupId, 6u, x_base, param2, 0x6Au);
    }

    update_render_state(0x12ACu, call_battle_002c5fa4(6u, 1u, 0u));

    u8 slot_active[4] = {};
    s32 slot_x_off[4] = {};
    s32 slot_y_off[4] = {};
    s32 slot_node_x[4] = {};
    s32 slot_node_y[4] = {};
    s32 slot_member[4] = {};
    s32 slot_demon_id[4] = {};

    for (s32 i = 0; i < 4; ++i) {
        slot_active[i] = 0;
        const LayoutNode* node = call_ui_002bf6d0(kUiGroupId, static_cast<u32>(i + 0x30));
        s32 member_idx = -1;
        s32 demon_id = -1;
        if (i != 0) {
            const s8 member = read_at<s8>(party_ptr, 0x9107 + i);
            if (member < 0) {
                continue;
            }
            u8* unit = call_camp_002a89e4(member);
            demon_id = static_cast<s32>(read_at<u16>(unit, 0x46));
            member_idx = member;
        }

        s32 x_off = static_cast<s32>(call_ui_002ba46c(g_render_state(), 0.31f)) + y_offset;
        if (read_at<s16>(work, 0xD49A) > 0 || read_at<s8>(work, 0xD530) < 0) {
            x_off = static_cast<s32>(call_ui_002ba46c(g_render_state(), 0.30f)) + y_offset;
        }

        slot_active[i] = 1;
        slot_x_off[i] = x_off;
        slot_y_off[i] = param2;
        slot_node_x[i] = node->x;
        slot_node_y[i] = node->y;
        slot_member[i] = member_idx;
        slot_demon_id[i] = demon_id;

        call_ui_002bf460(
            2u, kUiGroupId, 7u, node->x + x_off, node->y + param2, 0x6Au);
    }

    update_render_state(0x12ACu, call_battle_002c5fa4(6u, 7u, 0u));

    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        const s32 px = slot_node_x[i] + slot_x_off[i];
        const s32 py = slot_node_y[i] + slot_y_off[i];
        call_ui_002bf460(2u, kUiGroupId, 8u, px, py, 0x6Au);
        call_ui_002bf460(2u, kUiGroupId, 9u, px, py, 0x6Au);
    }

    s32 last_color = 0;
    const LayoutNode* node_7 = call_ui_002bf6d0(kUiGroupId, 7u);
    const LayoutNode* node_1d = call_ui_002bf6d0(kUiGroupId, 0x1Du);
    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        const s32 cur_skill_idx = read_at<s32>(work, 0xD570 + static_cast<std::size_t>(i) * 4);
        const u16 skill_mask = get_slot_skill_mask(slot_member[i]);
        s32 color = -1;
        s32 found = 0;
        for (s32 bit = 1; bit < 11; ++bit) {
            if ((skill_mask & (1u << bit)) != 0) {
                if (found == cur_skill_idx) {
                    color = call_ui_002b0788(static_cast<s16>(bit));
                    break;
                }
                ++found;
            }
        }
        if (last_color != color) {
            last_color = color;
            call_ui_002be4dc(static_cast<u32>(color));
        }
        const s32 x0 = slot_node_x[i] + slot_x_off[i];
        const s32 y0 = slot_node_y[i] + slot_y_off[i];
        call_camp_0031ed1c(
            static_cast<s16>(slot_demon_id[i]),
            x0 + node_1d->x,
            y0 + node_1d->y,
            0x6Du,
            1u,
            x0,
            y0,
            node_7->sub[0],
            node_7->sub[1]);
    }
    call_ui_002bef14();

    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        const s32 badge_x_base =
            static_cast<s32>(call_ui_002ba46c(g_render_state(), 0.29f)) + y_offset + slot_node_x[i];
        const s32 badge_y_base = slot_node_y[i] + slot_y_off[i];
        u16 icon_count = 0;
        for (s32 bit = 1; bit < 11; ++bit) {
            const u16 skill_mask = get_slot_skill_mask(slot_member[i]);
            if ((skill_mask & (1u << bit)) != 0) {
                const LayoutNode* n_bg =
                    call_ui_002bf6d0(kUiGroupId, 0x11Eu + static_cast<u32>(icon_count) * 2u);
                call_00288aac(badge_x_base + n_bg->x, badge_y_base + n_bg->y, 0x24u);
                const LayoutNode* n_ic =
                    call_ui_002bf6d0(kUiGroupId, 0x11Du + static_cast<u32>(icon_count) * 2u);
                call_002889f8(
                    static_cast<s16>(bit), badge_x_base + n_ic->x, badge_y_base + n_ic->y, 0x24u);
                icon_count = static_cast<u16>(icon_count + 1);
                if (icon_count >= 6) {
                    break;
                }
            }
        }
        if (icon_count > 1) {
            const std::size_t off_timer = 0xD560 + static_cast<std::size_t>(i) * 4;
            const s32 timer = read_at<s32>(work, off_timer) + 1;
            write_at<s32>(work, off_timer, timer);
            if (timer >= 0x30) {
                const std::size_t off_idx = 0xD570 + static_cast<std::size_t>(i) * 4;
                const s32 cur = read_at<s32>(work, off_idx);
                const s32 next = call_ui_002c615c_rem(cur + 1, icon_count);
                write_at<s32>(work, off_idx, next);
                write_at<s32>(work, off_timer, 0);
            }
        }
    }

    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        call_ui_002bf558(
            2u,
            kUiGroupId,
            2u,
            slot_node_x[i] + slot_x_off[i],
            slot_node_y[i] + slot_y_off[i],
            0x6Fu);
    }

    const LayoutNode* node_1e = call_ui_002bf6d0(kUiGroupId, 0x1Eu);
    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        char buf[64];
        if (i == 0) {
            call_ui_002be7fc(buf, "%s", call_script_002bd3ec());
        } else {
            const u16 demon_id = read_at<u16>(call_camp_002a89e4(slot_member[i]), 0x46);
            call_ui_002be7fc(buf, "%s", call_camp_002bd258(demon_id));
        }
        const s32 w = call_engine_002b7118(buf, 1u);
        const s32 dx = node_1e->sub[0] - w;
        const s32 px = slot_x_off[i] + slot_node_x[i] + node_1e->x + (dx / 2);
        const s32 py = slot_node_y[i] + node_1e->y + slot_y_off[i];
        call_ui_002be77c(
            1u,
            0xFFFFFFFFu,
            buf,
            static_cast<f32>(px),
            static_cast<f32>(py),
            0.55f,
            0.0f,
            1.0f);
    }

    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        const s32 unit_slot = (i == 0) ? 0 : (slot_member[i] + 1);
        const u8 lv = get_slot_level(i, slot_member[i]);
        const s32 px = slot_node_x[i] + slot_x_off[i];
        const s32 py = slot_node_y[i] + slot_y_off[i];
        call_ui_002bf460(2u, kUiGroupId, 0x10u, px, py, 0x74u);
        call_ui_002bf460(2u, kUiGroupId, 0x0Fu, px, py, 0x74u);
        if (has_level_up(work, unit_slot, lv)) {
            call_ui_002bf460(2u, kUiGroupId, 0x18u, px, py, 0x74u);
            call_ui_002bf460(2u, kUiGroupId, 0x19u, px, py, 0x74u);
        } else {
            call_ui_002bf460(2u, kUiGroupId, 0x16u, px, py, 0x74u);
            call_ui_002bf460(2u, kUiGroupId, 0x17u, px, py, 0x74u);
        }
    }

    const LayoutNode* node_27 = call_ui_002bf6d0(kUiGroupId, 0x27u);
    call_ui_002be4dc(0xFFu);
    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        const s32 unit_slot = (i == 0) ? 0 : (slot_member[i] + 1);
        const u8 lv = get_slot_level(i, slot_member[i]);
        const s32 lv_gain = read_at<s16>(work, 0xD49A + static_cast<std::size_t>(unit_slot) * 2);
        call_engine_002be16c(
            6u,
            slot_x_off[i] + node_27->x + slot_node_x[i],
            slot_node_y[i] + node_27->y + slot_y_off[i],
            1u,
            2u,
            0x79u,
            "%d",
            static_cast<s32>(lv) + lv_gain);
    }
    call_ui_002bef14();

    const LayoutNode* node_25 = call_ui_002bf6d0(kUiGroupId, 0x25u);
    call_ui_002be4dc(0x72E027FFu);
    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        s32 rem_exp = 0;
        if (i == 0) {
            const u8 lv = read_at<u8>(call_script_002b66ec(), 0x76);
            if (read_at<u8>(work, 0xD4FE) == 0) {
                const s32 next_exp =
                    call_func_002961cc(static_cast<s32>(lv) + read_at<s16>(work, 0xD49A));
                const s32 cur_exp = static_cast<s32>(read_at<u64>(work, 0xD3A0) >> 12);
                rem_exp = next_exp - cur_exp;
            }
        } else {
            u8* unit = call_camp_002a89e4(slot_member[i]);
            const s32 unit_slot = slot_member[i] + 1;
            if (read_at<u8>(work, 0xD4FE + static_cast<std::size_t>(unit_slot)) == 0) {
                const s32 lv_gain =
                    read_at<s16>(work, 0xD49A + static_cast<std::size_t>(unit_slot) * 2);
                const s32 next_exp = call_func_00295f04(
                    read_at<u16>(unit, 0x46), static_cast<s32>(read_at<u8>(unit, 0x48)) + lv_gain);
                const s32 cur_exp = static_cast<s32>(
                    read_at<u64>(work, 0xD3A0 + static_cast<std::size_t>(unit_slot) * 8) >> 12);
                rem_exp = next_exp - cur_exp;
            }
        }
        call_engine_002be16c(
            0u,
            slot_x_off[i] + slot_node_x[i] + node_25->x,
            slot_node_y[i] + node_25->y + slot_y_off[i],
            1u,
            7u,
            0x79u,
            "%d",
            rem_exp);
    }
    call_ui_002bef14();

    const LayoutNode* node_11 = call_ui_002bf6d0(kUiGroupId, 0x11u);
    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        const s32 unit_slot = (i == 0) ? 0 : (slot_member[i] + 1);
        const s32 px = slot_node_x[i] + slot_x_off[i];
        const s32 py = slot_node_y[i] + slot_y_off[i];
        if (read_at<u8>(work, 0xD4FE + static_cast<std::size_t>(unit_slot)) != 0) {
            call_ui_002bf460(2u, kUiGroupId, 0x14u, px, py, 0x79u);
            const s16 flash =
                read_at<s16>(work, 0xD4CC + static_cast<std::size_t>(unit_slot) * 2);
            if (flash < 8) {
                call_ui_002bf710(static_cast<f32>(flash) * 0.125f);
            }
            call_ui_002bf460(2u, kUiGroupId, 0x15u, px, py, 0x7Eu);
            call_ui_002bf710(1.0f);
        } else {
            const s16 bar_w =
                read_at<s16>(work, 0xD468 + static_cast<std::size_t>(unit_slot) * 2);
            call_ui_002b0908(
                2u, kUiGroupId, 0x11u, px, py, bar_w, node_11->sub[1], 0x79u);
            call_ui_002bf558(2u, kUiGroupId, 3u, px + bar_w, py, 0x7Eu);
        }
    }
    call_ui_002bf6d0(kUiGroupId, 0x11u);

    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        const s32 unit_slot = (i == 0) ? 0 : (slot_member[i] + 1);
        const u32 val = read_at<u32>(work, 0x35B4 + static_cast<std::size_t>(unit_slot) * 4);
        u32 threshold = 1;
        for (s32 k = 0; threshold < 1000000u; ++k, threshold *= 10u) {
            if (val >= threshold) {
                const std::size_t obj_idx = static_cast<std::size_t>(i * 7 + k + 0x1E);
                call_ui_002b9708(
                    ptr_at(work, 0x20 + obj_idx * 0x8C), static_cast<f32>(slot_x_off[i]));
            }
        }
    }

    s32 lvl_up_count = 0;
    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        const s32 unit_slot = (i == 0) ? 0 : (slot_member[i] + 1);
        if (read_at<u8>(work, 0xD4FE + static_cast<std::size_t>(unit_slot)) != 0) {
            if (lvl_up_count == 0) {
                update_render_state(0x12ACu, call_battle_002c5fa4(6u, 1u, 0u));
            }
            call_ui_002b9708(
                ptr_at(work, 0x1FD8 + static_cast<std::size_t>(unit_slot) * 0x8C),
                static_cast<f32>(slot_x_off[i]));
            ++lvl_up_count;
        }
    }
    if (lvl_up_count != 0) {
        update_render_state(0x12ACu, call_battle_002c5fa4(6u, 7u, 0u));
    }

    f32 last_banner_alpha = 1.0f;
    for (s32 i = 0; i < 4; ++i) {
        if (slot_active[i] == 0) {
            continue;
        }
        const LayoutNode* node_slot = call_ui_002bf6d0(kUiGroupId, static_cast<u32>(i + 0x30));
        const s32 unit_slot = (i == 0) ? 0 : (slot_member[i] + 1);
        const u8 lv = get_slot_level(i, slot_member[i]);
        if (has_level_up(work, unit_slot, lv)) {
            const s16 timer =
                read_at<s16>(work, 0xD4CC + static_cast<std::size_t>(unit_slot) * 2);
            s32 dy = 0;
            f32 alpha_sprite = 1.0f;
            bool use_work_alpha = true;
            if (timer > 0) {
                if (timer < 8) {
                    dy = 20 - timer * 2;
                    if (dy < 0) {
                        dy = 0;
                    }
                    alpha_sprite = static_cast<f32>(timer) * 0.125f;
                    use_work_alpha = false;
                }
            } else if (read_at<u8>(work, 0xD4FE + static_cast<std::size_t>(unit_slot)) != 0) {
                alpha_sprite = 0.0f;
                use_work_alpha = false;
            }
            last_banner_alpha = alpha_sprite;
            const f32 alpha_pre = use_work_alpha ? read_at<f32>(work, 0x414) : alpha_sprite;
            call_ui_002bf710(alpha_pre);
            const s32 px = node_slot->x +
                           static_cast<s32>(call_ui_002ba46c(g_render_state(), 0.29f)) + y_offset;
            const s32 py = node_slot->y + dy + slot_y_off[i];
            call_ui_002bf460(2u, kUiGroupId, 0x1Bu, px, py, 0xCEu);
            call_ui_002bf710(alpha_sprite);
            call_ui_002bf460(2u, kUiGroupId, 0x1Cu, px, py, 0xCEu);
            call_ui_002bf710(1.0f);
        }
    }

    const s32 drop_x_base = static_cast<s32>(call_ui_002ba46c(g_render_state(), 0.32f)) + y_offset;
    s32 drawn_items = 0;
    const s32 phase = read_at<s32>(work, 0x352C);
    const s32 vis_count = read_at<s32>(work, 0x3544);
    for (s32 d = 0; d < 6; ++d) {
        if (phase < 3) {
            break;
        }
        if (phase == 3 && vis_count <= d) {
            continue;
        }
        const u32 item_id = read_at<u32>(work, 0x3618 + static_cast<std::size_t>(d) * 4);
        if (item_id == 0) {
            continue;
        }
        u8* anim_a = ptr_at(work, 0x2D84 + static_cast<std::size_t>(d) * 0x8C);
        const s32 x_anim = call_ui_002bef7c(anim_a);
        const f32 alpha = read_at<f32>(anim_a, 0x20);
        call_ui_002bf710(alpha);

        const LayoutNode* node_d = call_ui_002bf6d0(kUiGroupId, static_cast<u32>(d + 0x47));
        const s32 px = node_d->x + drop_x_base + x_anim;
        const s32 py = node_d->y + param2;
        call_ui_002bf460(2u, kUiGroupId, 0x3Eu, px, py, 0x6Au);

        char item_buf[64];
        call_ui_002be7fc(item_buf, "%s", call_ui_002be828(item_id, 0u));
        const LayoutNode* node_43 = call_ui_002bf6d0(kUiGroupId, 0x43u);
        call_ui_002be77c(
            2u,
            0x323232FFu,
            item_buf,
            static_cast<f32>(px + node_43->x),
            static_cast<f32>(py + node_43->y),
            0.0f,
            0.0f,
            alpha);

        const LayoutNode* node_42 = call_ui_002bf6d0(kUiGroupId, 0x42u);
        call_ui_002be548(static_cast<s16>(item_id), px + node_42->x, py + node_42->y, 0x6Fu, 0u);

        const LayoutNode* node_46 = call_ui_002bf6d0(kUiGroupId, 0x46u);
        call_engine_002be16c(
            0u,
            px + node_46->x,
            py + node_46->y,
            1u,
            3u,
            0x6Fu,
            "*%d",
            read_at<s32>(work, 0x3630 + static_cast<std::size_t>(d) * 4));

        if (call_func_0025b920(item_id) == 0 &&
            read_at<s16>(work, 0x31B6 + static_cast<std::size_t>(d) * 0x8C) >= 0xE) {
            const LayoutNode* node_blink =
                call_ui_002bf6d0(kUiGroupId, static_cast<u32>(d + 0x4D));
            const s32 t = read_at<s32>(work, 0x3548 + static_cast<std::size_t>(d) * 4) % 32;
            const f32 blink_alpha = (t <= 16)
                                        ? (static_cast<f32>(t) * 0.0625f)
                                        : (1.0f - static_cast<f32>(t - 16) * 0.0625f);
            call_ui_002bf710(blink_alpha);
            call_ui_002bf460(
                2u,
                kUiGroupId,
                0x3Fu,
                drop_x_base + x_anim + node_blink->x,
                param2 + node_blink->y,
                0x74u);
            call_ui_002bf460(
                2u,
                kUiGroupId,
                0x40u,
                drop_x_base + x_anim + node_blink->x,
                param2 + node_blink->y,
                0x79u);
            call_ui_002bf710(last_banner_alpha);
        }
        ++drawn_items;
    }

    if (drawn_items > 0) {
        update_render_state(0x12ACu, call_battle_002c5fa4(6u, 1u, 0u));
        const LayoutNode* node_119 = call_ui_002bf6d0(kUiGroupId, 0x119u);
        for (s32 d = 0; d < 6; ++d) {
            if (phase < 3) {
                break;
            }
            if (phase == 3 && vis_count <= d) {
                continue;
            }
            if (read_at<u32>(work, 0x3618 + static_cast<std::size_t>(d) * 4) == 0) {
                continue;
            }
            const s32 x_anim =
                call_ui_002bef7c(ptr_at(work, 0x2D84 + static_cast<std::size_t>(d) * 0x8C));
            u8* anim_b = ptr_at(work, 0x3158 + static_cast<std::size_t>(d) * 0x8C);
            const f32 alpha_b = read_at<f32>(anim_b, 0x20);
            const LayoutNode* node_d = call_ui_002bf6d0(kUiGroupId, static_cast<u32>(d + 0x47));
            const f32 scale = 1.0f - read_at<f32>(work, 0x317C + static_cast<std::size_t>(d) * 0x8C);
            const s32 bx = static_cast<s32>(static_cast<u16>(node_d->x)) + drop_x_base + x_anim;
            const s32 by = static_cast<s32>(static_cast<f32>(node_119->sub[1]) * scale) +
                           param2 + static_cast<s32>(static_cast<u16>(node_d->y));
            call_script_002b2808(anim_b, static_cast<s16>(bx), static_cast<s16>(by));
            call_ui_002bf710(alpha_b);
            call_ui_002b9708(anim_b, 0.0f);
        }
        call_ui_002bf710(1.0f);
        update_render_state(0x12ACu, call_battle_002c5fa4(6u, 7u, 0u));
    }

    return 0;
}
