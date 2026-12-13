#include "types.h"

namespace {

struct LayoutNode {
    u8 pad[8];
    s16 x;  // +0x08
    s16 y;  // +0x0A
};

struct RenderStateSlot {
    u32 index;                    // +0x00
    u32 pad_04;                   // +0x04
    u32 entries[4];               // +0x08..+0x17
    u8 dirty_flag;                // +0x18
    u8 pad_19[3];                 // +0x19..+0x1B
    void (*callback)(u32 value);  // +0x1C
};

constexpr u32 kQuestCenterWorkPtrAddr = 0x0043DCF0u;
constexpr u32 kRenderStateGlobalPtrAddr = 0x0044EA00u;
constexpr u32 kUiGroupId = 0x19u;
constexpr u32 kMaxVisibleQuests = 24u;
constexpr u32 kQuestsPerPage = 12u;

// Callee wrappers (28 direct callees)
inline s32 call_001c35b8() {
    return reinterpret_cast<s32 (*)()>(0x001C35B8u)();
}
inline void call_ui_002513bc(s32 slot, s32 x, s32 y, u32 layer, u32 flag) {
    reinterpret_cast<void (*)(s32, s32, s32, u32, u32)>(0x002513BCu)(slot, x, y, layer, flag);
}
inline void call_ui_00251504(s32 slot, s32 x, s32 y, u32 layer, u32 flag) {
    reinterpret_cast<void (*)(s32, s32, s32, u32, u32)>(0x00251504u)(slot, x, y, layer, flag);
}
inline void call_ui_0025165c(u32 obj, s32 x, s32 y, f32 alpha) {
    reinterpret_cast<void (*)(u32, s32, s32, f32)>(0x0025165Cu)(obj, x, y, alpha);
}
inline void call_ui_00251fd8(u32 obj, s32 layer, s32 x, s32 y, f32 alpha) {
    reinterpret_cast<void (*)(u32, s32, s32, s32, f32)>(0x00251FD8u)(obj, layer, x, y, alpha);
}
inline u32 call_002523c0(u32 obj) {
    return reinterpret_cast<u32 (*)(u32)>(0x002523C0u)(obj);
}
inline void call_0029a504(const void* work_sub) {
    reinterpret_cast<void (*)(const void*)>(0x0029A504u)(work_sub);
}
inline s32 call_ui_0029d8fc(s16 id) {
    return reinterpret_cast<s32 (*)(s16)>(0x0029D8FCu)(id);
}
inline s32 call_engine_0029eba8(const void* cursor_work) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029EBA8u)(cursor_work);
}
inline s32 call_camp_0029f248(const void* cursor_work) {
    return reinterpret_cast<s32 (*)(const void*)>(0x0029F248u)(cursor_work);
}
inline u8* call_camp_002a8a08() {
    return reinterpret_cast<u8* (*)()>(0x002A8A08u)();
}
inline void call_engine_002be16c(
    u32 a0, s32 x, s32 y, u32 align, u32 a4, u32 layer, const char* text) {
    reinterpret_cast<void (*)(u32, s32, s32, u32, u32, u32, const char*)>(0x002BE16Cu)(
        a0, x, y, align, a4, layer, text);
}
inline void call_002be4dc(u32 rgba) {
    reinterpret_cast<void (*)(u32)>(0x002BE4DCu)(rgba);
}
inline void call_ui_002be7fc(char* dst, const char* fmt, s32 val) {
    reinterpret_cast<void (*)(char*, const char*, s32)>(0x002BE7FDu)(dst, fmt, val);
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
inline void call_ui_002c0b1c(
    u32 r, u32 g, u32 b, u32 a, f32 x, f32 y, f32 w, f32 h, f32 z) {
    reinterpret_cast<void (*)(u32, u32, u32, u32, f32, f32, f32, f32, f32)>(0x002C0B1Cu)(
        r, g, b, a, x, y, w, h, z);
}
inline void call_ui_002c1abc(void* gpu_state) {
    reinterpret_cast<void (*)(void*)>(0x002C1ABCu)(gpu_state);
}
inline void call_ui_002c1b64(void* gpu_state) {
    reinterpret_cast<void (*)(void*)>(0x002C1B64u)(gpu_state);
}
inline void call_ui_002c1d3c(void* gpu_state, u32 mode) {
    reinterpret_cast<void (*)(void*, u32)>(0x002C1D3Cu)(gpu_state, mode);
}
inline void call_ui_002c3ba8(void* gpu_state) {
    reinterpret_cast<void (*)(void*)>(0x002C3BA8u)(gpu_state);
}
inline u32 call_ui_002c5f7c(u32 a0, u32 a1) {
    return reinterpret_cast<u32 (*)(u32, u32)>(0x002C5F7Cu)(a0, a1);
}
inline u32 call_battle_002c5fa4(u32 a0, u32 a1, u32 a2) {
    return reinterpret_cast<u32 (*)(u32, u32, u32)>(0x002C5FA4u)(a0, a1, a2);
}

template <typename T>
inline T read_at(const u8* base, u32 offset) {
    return *reinterpret_cast<const T*>(base + offset);
}

inline RenderStateSlot* render_slot(u32 slot_offset) {
    u8* base = *reinterpret_cast<u8**>(kRenderStateGlobalPtrAddr);
    return reinterpret_cast<RenderStateSlot*>(base + slot_offset);
}

inline void push_render_state(u32 slot_offset, u32 value) {
    RenderStateSlot* slot = render_slot(slot_offset);
    u32 idx = slot->index;
    u32 next_idx = idx + 1u;
    u32 prev = slot->entries[idx];
    slot->index = next_idx;
    slot->entries[next_idx] = value;
    if (slot->dirty_flag != 0 || prev != value) {
        slot->callback(value);
        slot->dirty_flag = 0;
    }
}

inline void pop_render_state(u32 slot_offset) {
    RenderStateSlot* slot = render_slot(slot_offset);
    u32 idx = slot->index;
    u32 prev = slot->entries[idx];
    u32 next_idx = idx - 1u;
    slot->index = next_idx;
    u32 cur = slot->entries[next_idx];
    if (slot->dirty_flag != 0 || prev != cur) {
        slot->callback(cur);
        slot->dirty_flag = 0;
    }
}

inline void update_render_state(u32 slot_offset, u32 value) {
    RenderStateSlot* slot = render_slot(slot_offset);
    u32 prev = slot->entries[slot->index];
    slot->entries[slot->index] = value;
    if (slot->dirty_flag != 0 || prev != value) {
        slot->callback(value);
        slot->dirty_flag = 0;
    }
}

inline bool is_entry_selected(const u8* obj, s16 quest_id) {
    return read_at<s8>(obj, 0x20) == 0 && read_at<s32>(obj, 0x34) == static_cast<s32>(quest_id);
}

inline bool is_entry_active(const u8* obj) {
    return read_at<s8>(obj, 0x20) == 0 && read_at<s8>(obj, 0x23) == 0;
}

void draw_header_layered(const u8* work, const s32* xs, const s32* ys) {
    f32 cur_alpha = 1.0f;
    call_ui_002bf710(cur_alpha);
    update_render_state(0x12ACu, call_battle_002c5fa4(6u, 1u, 0u));

    for (s32 layer = 0; layer < 5; ++layer) {
        if (layer == 1) {
            update_render_state(0x12ACu, call_battle_002c5fa4(6u, 7u, 0u));
            cur_alpha = 1.0f;
            call_ui_002bf710(cur_alpha);
        } else if (layer == 2) {
            cur_alpha = 1.0f;
            call_ui_002bf710(cur_alpha);
        } else if (layer == 3) {
            call_script_002bef14();
            cur_alpha = 1.0f;
            call_ui_002bf710(cur_alpha);
        } else if (layer == 4) {
            cur_alpha = 1.0f;
            call_ui_002bf710(cur_alpha);
        }

        for (s32 i = 0; i < 4; ++i) {
            f32 alpha = (read_at<u8>(work, 0x678u + static_cast<u32>(i)) != 0) ? 1.0f : 0.5f;
            if (cur_alpha != alpha) {
                cur_alpha = alpha;
                call_ui_002bf710(cur_alpha);
            }
            u32 obj = read_at<u32>(work, 0x6C8u + static_cast<u32>(i) * 4u);
            call_ui_00251fd8(obj, layer, xs[i], ys[i], cur_alpha);
        }
    }

    for (s32 i = 0; i < 4; ++i) {
        f32 alpha = (read_at<u8>(work, 0x678u + static_cast<u32>(i)) != 0) ? 1.0f : 0.5f;
        u32 obj = read_at<u32>(work, 0x6C8u + static_cast<u32>(i) * 4u);
        call_ui_0025165c(obj, xs[i], ys[i], alpha);
    }
}

void draw_list_layered(const u8* work, s32 start_idx, s32 end_idx, const s32* xs, const s32* ys) {
    f32 cur_alpha = 1.0f;
    call_ui_002bf710(cur_alpha);
    update_render_state(0x12ACu, call_battle_002c5fa4(6u, 1u, 0u));

    for (s32 layer = 0; layer < 5; ++layer) {
        if (layer == 1) {
            update_render_state(0x12ACu, call_battle_002c5fa4(6u, 7u, 0u));
            cur_alpha = 1.0f;
            call_ui_002bf710(cur_alpha);
        } else if (layer == 2) {
            cur_alpha = 1.0f;
            call_ui_002bf710(cur_alpha);
        } else if (layer == 3) {
            call_script_002bef14();
            cur_alpha = 1.0f;
            call_ui_002bf710(cur_alpha);
        } else if (layer == 4) {
            cur_alpha = 1.0f;
            call_ui_002bf710(cur_alpha);
        }

        for (s32 k = start_idx; k < end_idx; ++k) {
            u16 flag = read_at<u16>(work, 0x73Cu + static_cast<u32>(k) * 8u);
            f32 alpha = (flag != 0) ? 1.0f : 0.5f;
            if (cur_alpha != alpha) {
                cur_alpha = alpha;
                call_ui_002bf710(cur_alpha);
            }
            u32 obj = read_at<u32>(work, 0x6D8u + static_cast<u32>(k) * 4u);
            call_ui_00251fd8(obj, layer, xs[k], ys[k], cur_alpha);
        }
    }

    for (s32 k = start_idx; k < end_idx; ++k) {
        u16 flag = read_at<u16>(work, 0x73Cu + static_cast<u32>(k) * 8u);
        f32 alpha = (flag != 0) ? 1.0f : 0.5f;
        u32 obj = read_at<u32>(work, 0x6D8u + static_cast<u32>(k) * 4u);
        call_ui_0025165c(obj, xs[k], ys[k], alpha);
    }
}

void draw_selection_markers_indirect(const u8* work, s32 state, s32 start_idx, s32 end_idx) {
    u8 b66c = read_at<u8>(work, 0x66Cu);
    s16 quest_id = read_at<s16>(work, 0x38u);

    auto scan_header = [&](bool include_3) {
        if (b66c == 0xAu || b66c == 0xBu || b66c == 2u || (include_3 && b66c == 3u)) {
            for (s32 i = 0; i < 4; ++i) {
                const u8* obj = reinterpret_cast<const u8*>(
                    read_at<u32>(work, 0x6C8u + static_cast<u32>(i) * 4u));
                if (is_entry_selected(obj, quest_id)) {
                    call_ui_00251504(i, 0, 0, 0x79u, 0u);
                }
            }
        }
    };

    auto scan_5_6 = [&]() {
        if (b66c == 5u || b66c == 6u) {
            bool found = false;
            for (s32 i = 0; i < 4; ++i) {
                const u8* obj = reinterpret_cast<const u8*>(
                    read_at<u32>(work, 0x6C8u + static_cast<u32>(i) * 4u));
                if (is_entry_selected(obj, quest_id)) {
                    call_ui_00251504(i, 0, 0, 0x79u, 0u);
                    found = true;
                }
            }
            if (!found) {
                for (s32 k = start_idx; k < end_idx; ++k) {
                    const u8* obj = reinterpret_cast<const u8*>(
                        read_at<u32>(work, 0x6D8u + static_cast<u32>(k) * 4u));
                    if (is_entry_selected(obj, quest_id)) {
                        call_ui_00251504((k - start_idx) + 4, 0, 0, 0x79u, 0u);
                    }
                }
            }
        }
    };

    switch (state) {
        case 4: {
            scan_header(false);
            s32 slot = call_engine_0029eba8(work + 0x8DCu);
            call_ui_00251504(slot, 0, 0, 0xABu, 1u);
            break;
        }
        case 6: {
            scan_header(true);
            s32 base = call_engine_0029eba8(work + 0x940u);
            s32 cur = call_camp_0029f248(work + 0x940u);
            call_ui_00251504(base + cur * 4 + 4, 0, 0, 0xABu, 1u);
            break;
        }
        case 8:
        case 13: {
            scan_5_6();
            scan_header(false);
            s32 base = call_engine_0029eba8(work + 0xA08u);
            s32 cur = call_camp_0029f248(work + 0xA08u);
            call_ui_00251504(base + cur * 4, 0, 0, 0xABu, 1u);
            break;
        }
        case 10: {
            for (s32 i = 0; i < 4; ++i) {
                const u8* obj = reinterpret_cast<const u8*>(
                    read_at<u32>(work, 0x6C8u + static_cast<u32>(i) * 4u));
                if (is_entry_active(obj)) {
                    call_ui_00251504(i, 0, 0, 0xABu, 1u);
                }
            }
            for (s32 i = 0; i < 12; ++i) {
                const u8* obj = reinterpret_cast<const u8*>(
                    read_at<u32>(work, 0x6D8u + static_cast<u32>(start_idx + i) * 4u));
                if (is_entry_active(obj)) {
                    call_ui_00251504(i + 4, 0, 0, 0xABu, 1u);
                }
            }
            break;
        }
        case 19:
            scan_5_6();
            break;
        default:
            break;
    }
}

void draw_selection_markers_direct(const u8* work, s32 state, s32 rx, s32 ry) {
    u8 b66c = read_at<u8>(work, 0x66Cu);
    s16 quest_id = read_at<s16>(work, 0x38u);

    auto scan_header = [&](bool include_3) {
        if (b66c == 0xAu || b66c == 0xBu || b66c == 2u || (include_3 && b66c == 3u)) {
            for (s32 i = 0; i < 4; ++i) {
                const u8* obj = reinterpret_cast<const u8*>(
                    read_at<u32>(work, 0x6C8u + static_cast<u32>(i) * 4u));
                if (is_entry_selected(obj, quest_id)) {
                    call_ui_002513bc(i, rx, ry, 0x79u, 0u);
                }
            }
        }
    };

    auto scan_5_6 = [&]() {
        if (b66c == 5u || b66c == 6u) {
            bool found = false;
            for (s32 i = 0; i < 4; ++i) {
                const u8* obj = reinterpret_cast<const u8*>(
                    read_at<u32>(work, 0x6C8u + static_cast<u32>(i) * 4u));
                if (is_entry_selected(obj, quest_id)) {
                    call_ui_002513bc(i, rx, ry, 0x79u, 0u);
                    found = true;
                }
            }
            if (!found) {
                for (s32 i = 0; i < 3; ++i) {
                    const u8* obj = reinterpret_cast<const u8*>(
                        read_at<u32>(work, 0x6D8u + static_cast<u32>(i) * 4u));
                    if (is_entry_selected(obj, quest_id)) {
                        call_ui_002513bc(i + 4, rx, ry, 0x79u, 0u);
                    }
                }
            }
        }
    };

    switch (state) {
        case 4: {
            scan_header(false);
            s32 slot = call_engine_0029eba8(work + 0x8DCu);
            call_ui_002513bc(slot, rx, ry, 0x79u, 1u);
            break;
        }
        case 6: {
            scan_header(true);
            s32 base = call_engine_0029eba8(work + 0x9A4u);
            s32 cur = call_camp_0029f248(work + 0x9A4u);
            call_ui_002513bc(base + cur * 4 + 4, rx, ry, 0x79u, 1u);
            break;
        }
        case 8:
        case 13: {
            scan_5_6();
            scan_header(false);
            s32 base = call_engine_0029eba8(work + 0xA6Cu);
            s32 cur = call_camp_0029f248(work + 0xA6Cu);
            call_ui_002513bc(base + cur * 4, rx, ry, 0x79u, 1u);
            break;
        }
        case 10: {
            for (s32 i = 0; i < 4; ++i) {
                const u8* obj = reinterpret_cast<const u8*>(
                    read_at<u32>(work, 0x6C8u + static_cast<u32>(i) * 4u));
                if (is_entry_active(obj)) {
                    call_ui_002513bc(i, rx, ry, 0x79u, 1u);
                }
            }
            for (s32 i = 0; i < 24; ++i) {
                const u8* obj = reinterpret_cast<const u8*>(
                    read_at<u32>(work, 0x6D8u + static_cast<u32>(i) * 4u));
                if (is_entry_active(obj)) {
                    call_ui_002513bc(i + 4, rx, ry, 0x79u, 1u);
                }
            }
            break;
        }
        case 19:
            scan_5_6();
            break;
        default:
            break;
    }
}

}  // namespace

extern "C" s32 h18_0021243c_candidate() {
    const u8* work = *reinterpret_cast<const u8* const*>(kQuestCenterWorkPtrAddr);
    if (work == nullptr) {
        return 0;
    }

    s32 state_1c = read_at<s32>(work, 0x1Cu);
    if (state_1c == 0x17) {
        if (read_at<s32>(work, 0x18u) > 4) {
            return 0;
        }
    } else if (state_1c == 0x0B) {
        return 0;
    } else if (state_1c == 0x0D) {
        if (read_at<s32>(work, 0x24u) != 8) {
            return 0;
        }
    }

    s16 val_2e8 = read_at<s16>(work, 0x2E8u);
    if ((val_2e8 == 8 || val_2e8 == 7) && read_at<s8>(work, 0x322u) != 0) {
        return 0;
    }

    call_ui_002c3ba8(*reinterpret_cast<void**>(kRenderStateGlobalPtrAddr));
    push_render_state(0x124Cu, call_ui_002c5f7c(1u, 0u));

    if (read_at<u8>(work, 0x42u) != 0) {
        s32 bx = call_ui_002bef7c(work + 0x4C8u);
        s32 by = call_shop_002bef70(work + 0x4C8u);
        call_002bf558(2u, kUiGroupId, 3u, bx, by, 0x5Bu);

        s32 rx = 0;
        s32 ry = 0;
        for (s32 i = 0; i < 4; ++i) {
            f32 alpha = (read_at<u8>(work, 0x678u + static_cast<u32>(i)) != 0) ? 1.0f : 0.5f;
            u32 obj = read_at<u32>(work, 0x6C8u + static_cast<u32>(i) * 4u);
            if (call_002523c0(read_at<u32>(work, 0x6C8u)) != 0) {
                rx = 0;
                ry = 0;
            } else {
                rx = call_ui_002bef7c(work + 0x4C8u);
                ry = call_shop_002bef70(work + 0x4C8u);
            }
            call_ui_0025165c(obj, rx, ry, alpha);
        }

        for (s32 i = 0; i < static_cast<s32>(read_at<u8>(call_camp_002a8a08(), 0x910Bu)); ++i) {
            u16 flag = read_at<u16>(work, 0x73Cu + static_cast<u32>(i) * 8u);
            f32 alpha = (flag != 0) ? 1.0f : 0.5f;
            s32 mod = i & 3;
            const u8* anim = work + 0x298u + static_cast<u32>(mod) * 0x8Cu;
            rx = call_ui_002bef7c(anim);
            ry = call_shop_002bef70(anim);
            u32 obj = read_at<u32>(work, 0x6D8u + static_cast<u32>(i) * 4u);
            call_ui_0025165c(obj, rx, ry, alpha);
        }

        if (call_002523c0(read_at<u32>(work, 0x6C8u)) == 0) {
            draw_selection_markers_direct(work, state_1c, rx, ry);
        }
    } else {
        s32 xs[kMaxVisibleQuests];
        s32 ys[kMaxVisibleQuests];
        for (s32 i = 0; i < 4; ++i) {
            const u8* anim = work + 0x298u + static_cast<u32>(i) * 0x8Cu;
            xs[i] = call_ui_002bef7c(anim);
            ys[i] = call_shop_002bef70(anim);
        }

        draw_header_layered(work, xs, ys);

        s32 start_idx = read_at<s32>(work, 0x2Cu) * static_cast<s32>(kQuestsPerPage);
        s32 end_idx = start_idx + static_cast<s32>(kQuestsPerPage);
        if (end_idx > static_cast<s32>(kMaxVisibleQuests)) {
            end_idx = static_cast<s32>(kMaxVisibleQuests);
        }
        s32 quest_total = static_cast<s32>(read_at<u8>(call_camp_002a8a08(), 0x910Bu));
        if (quest_total < end_idx) {
            end_idx = static_cast<s32>(read_at<u8>(call_camp_002a8a08(), 0x910Bu));
        }

        for (s32 k = start_idx; k < end_idx; ++k) {
            if (state_1c == 3) {
                xs[k] = call_ui_002bef7c(work + 0x180u);
                ys[k] = call_shop_002bef70(work + 0x180u);
            } else {
                s32 mod = k % 4;
                const u8* anim = work + 0x298u + static_cast<u32>(mod) * 0x8Cu;
                xs[k] = call_ui_002bef7c(anim);
                ys[k] = call_shop_002bef70(anim);
            }
            if (state_1c == 2) {
                xs[k] += call_001c35b8();
            }
        }

        draw_list_layered(work, start_idx, end_idx, xs, ys);

        u8 b66c = read_at<u8>(work, 0x66Cu);
        if (b66c == 0u || b66c == 1u) {
            call_ui_002bf710(0.5f);
        }

        s32 bx = call_ui_002bef7c(work + 0x4C8u);
        s32 by = call_shop_002bef70(work + 0x4C8u);
        for (u32 spr = 0x1Eu; spr <= 0x23u; ++spr) {
            call_ui_002bf460(2u, kUiGroupId, spr, bx, by, 0x97u);
        }
        call_ui_002bf460(2u, kUiGroupId, 0x28u, bx, by, 0x9Cu);

        call_002be4dc(0xF49800FFu);

        char text_buf[44];
        s32 total_pages = static_cast<s32>(read_at<u8>(call_camp_002a8a08(), 0x910Bu));
        call_ui_002be7fc(text_buf, "%d", total_pages);
        const LayoutNode* node_2a = call_camp_002bf6d0(kUiGroupId, 0x2Au);
        call_engine_002be16c(2u, node_2a->x + bx, node_2a->y + by, 0u, 2u, 0x9Cu, text_buf);

        call_ui_002be7fc(text_buf, "%d", read_at<s32>(work, 0x28u));
        const LayoutNode* node_2c = call_camp_002bf6d0(kUiGroupId, 0x2Cu);
        call_engine_002be16c(2u, node_2c->x + bx, node_2c->y + by, 1u, 2u, 0x9Cu, text_buf);

        call_script_002bef14();

        if (read_at<s32>(work, 0x30u) > 1) {
            s32 r1 = call_ui_0029d8fc(read_at<s16>(work, 0x6B4u));
            u32 spr1 = (r1 == 1 || r1 == 2) ? 0x26u : 0x24u;
            s32 ax1 = call_ui_002bef7c(work + 0x68u);
            s32 ay1 = call_shop_002bef70(work + 0x68u);
            call_ui_002bf460(2u, kUiGroupId, spr1, bx + ax1, by + ay1, 0xA6u);

            s32 r2 = call_ui_0029d8fc(read_at<s16>(work, 0x6B6u));
            u32 spr2 = (r2 == 1 || r2 == 2) ? 0x27u : 0x25u;
            s32 ax2 = call_ui_002bef7c(work + 0xF4u);
            s32 ay2 = call_shop_002bef70(work + 0xF4u);
            call_ui_002bf460(2u, kUiGroupId, spr2, bx + ax2, by + ay2, 0xA6u);
        }

        call_ui_002bf710(1.0f);
        if (call_002523c0(read_at<u32>(work, 0x6C8u)) == 0) {
            draw_selection_markers_indirect(work, state_1c, start_idx, end_idx);
        }
    }

    if (read_at<s32>(work, 0x1Cu) == 0x0E) {
        s32 t = read_at<s32>(work, 0x18u);
        f32 alpha;
        if (t < 8) {
            alpha = static_cast<f32>(t) * 0.075f;
        } else {
            alpha = 0.6f;
            if (t >= 0x20) {
                alpha -= static_cast<f32>(t - 0x20) * 0.075f;
                if (alpha < 0.0f) {
                    alpha = 0.0f;
                }
            }
        }

        call_ui_002c1d3c(*reinterpret_cast<void**>(kRenderStateGlobalPtrAddr), 0u);
        u32 col = static_cast<u32>(alpha * 255.0f);
        call_ui_002c0b1c(col, col, col, col, 0.0f, 0.0f, 320.0f, 240.0f, 0.0f);

        if (t > 8) {
            update_render_state(0x12ACu, call_battle_002c5fa4(6u, 1u, 0u));
            call_0029a504(work + 0x554u);
            call_0029a504(work + 0x5E0u);
            update_render_state(0x12ACu, call_battle_002c5fa4(6u, 7u, 0u));
        }
    }

    pop_render_state(0x124Cu);
    call_ui_002c1b64(*reinterpret_cast<void**>(kRenderStateGlobalPtrAddr));
    call_ui_002c1abc(*reinterpret_cast<void**>(kRenderStateGlobalPtrAddr));
    return 0;
}
