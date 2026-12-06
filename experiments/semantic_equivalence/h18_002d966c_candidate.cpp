#include "types.h"

namespace {

struct LayoutNode {
    u8 pad[8];
    s16 x;
    s16 y;
    const s16* bounds;
};

constexpr u32 kGlobalRenderStatePtr = 0x0044EA00u;

inline void set_render_cache(u32 offset, u32 value) {
    u8* g = *reinterpret_cast<u8* volatile*>(kGlobalRenderStatePtr) + offset;
    u32 idx = *reinterpret_cast<const u32*>(g);
    u32* slot = reinterpret_cast<u32*>(g + 8u + idx * 4u);
    u32 prev = *slot;
    *slot = value;
    if (g[0x18] != 0u || prev != value) {
        reinterpret_cast<void (*)(u32)>(*reinterpret_cast<const u32*>(g + 0x1Cu))(value);
        g[0x18] = 0u;
    }
}

inline u8* call_00262a44() {
    return reinterpret_cast<u8* (*)()>(0x00262A44u)();
}
inline u8* call_002a0fac() {
    return reinterpret_cast<u8* (*)()>(0x002A0FACu)();
}
inline const u8* call_002b9364(u32 id) {
    return reinterpret_cast<const u8* (*)(u32)>(0x002B9364u)(id);
}
inline const u8* call_0029fa74(u32 id) {
    return reinterpret_cast<const u8* (*)(u32)>(0x0029FA74u)(id);
}
inline s32 call_0029ba58(u32 a0, u32 a1, u8* out) {
    return reinterpret_cast<s32 (*)(u32, u32, u8*)>(0x0029BA58u)(a0, a1, out);
}
inline s32 call_0029ed08(u32 id) {
    return reinterpret_cast<s32 (*)(u32)>(0x0029ED08u)(id);
}
inline s32 call_002b0824(u32 id) {
    return reinterpret_cast<s32 (*)(u32)>(0x002B0824u)(id);
}
inline s32 call_0029e080() {
    return reinterpret_cast<s32 (*)()>(0x0029E080u)();
}
inline const char* call_002bd020(u32 id, u32 flag) {
    return reinterpret_cast<const char* (*)(u32, u32)>(0x002BD020u)(id, flag);
}
inline const char* call_002bd258(u32 id) {
    return reinterpret_cast<const char* (*)(u32)>(0x002BD258u)(id);
}
inline s32 call_0029d8fc(s32 val) {
    return reinterpret_cast<s32 (*)(s32)>(0x0029D8FCu)(val);
}
inline s32 call_0029f260(const u8* list) {
    return reinterpret_cast<s32 (*)(const u8*)>(0x0029F260u)(list);
}
inline s32 call_0029f248(const u8* list) {
    return reinterpret_cast<s32 (*)(const u8*)>(0x0029F248u)(list);
}
inline s32 call_0029d8e4(const u8* list) {
    return reinterpret_cast<s32 (*)(const u8*)>(0x0029D8E4u)(list);
}
inline s32 call_0029ebdc(const u8* list) {
    return reinterpret_cast<s32 (*)(const u8*)>(0x0029EBDCu)(list);
}
inline s32 call_0028d260(const u8* list) {
    return reinterpret_cast<s32 (*)(const u8*)>(0x0028D260u)(list);
}
inline s32 call_0029eba8(const u8* list) {
    return reinterpret_cast<s32 (*)(const u8*)>(0x0029EBA8u)(list);
}
inline const LayoutNode* call_002bf6d0(u32 group, u32 id) {
    return reinterpret_cast<const LayoutNode* (*)(u32, u32)>(0x002BF6D0u)(group, id);
}
inline void call_002bf460(u32 layer, u32 group, u32 spr, s32 x, s32 y, u32 depth) {
    reinterpret_cast<void (*)(u32, u32, u32, s32, s32, u32)>(0x002BF460u)(layer, group, spr, x, y, depth);
}
inline void call_002bf558(u32 layer, u32 group, u32 icon, s32 x, s32 y, u32 depth) {
    reinterpret_cast<void (*)(u32, u32, u32, s32, s32, u32)>(0x002BF558u)(layer, group, icon, x, y, depth);
}
inline void call_002be7fc_lit(char* dst, const char* str) {
    reinterpret_cast<void (*)(char*, const char*)>(0x002BE7FDu)(dst, str);
}
inline void call_002be7fc_str(char* dst, const char* fmt, const char* arg) {
    reinterpret_cast<void (*)(char*, const char*, const char*)>(0x002BE7FDu)(dst, fmt, arg);
}
inline void call_002be77c(u32 layer, u32 color, const char* buf, f32 fx, f32 fy, f32 scale, f32 rot, f32 alpha) {
    reinterpret_cast<void (*)(u32, u32, const char*, f32, f32, f32, f32, f32)>(0x002BE77Cu)(
        layer, color, buf, fx, fy, scale, rot, alpha
    );
}
inline s32 call_002b7118(const char* buf, u32 style) {
    return reinterpret_cast<s32 (*)(const char*, u32)>(0x002B7118u)(buf, style);
}
inline void call_002be16c(u32 a0, s32 x, s32 y, u32 a3, u32 flags, u32 depth, const char* fmt, s32 val) {
    reinterpret_cast<void (*)(u32, s32, s32, u32, u32, u32, const char*, s32)>(0x002BE16Cu)(
        a0, x, y, a3, flags, depth, fmt, val
    );
}
inline void call_002bf710(f32 alpha) {
    reinterpret_cast<void (*)(f32)>(0x002BF710u)(alpha);
}
inline void call_0029a418(s32 x, s32 y, s32 w, s32 h, u32 mode) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, u32)>(0x0029A418u)(x, y, w, h, mode);
}
inline void call_002b6a98(s32 id, s32 x, s32 y, u32 depth, u32 a4) {
    reinterpret_cast<void (*)(s32, s32, s32, u32, u32)>(0x002B6A98u)(id, x, y, depth, a4);
}
inline void call_00258308(u32 id, s32 x, s32 y, u32 depth) {
    reinterpret_cast<void (*)(u32, s32, s32, u32)>(0x00258308u)(id, x, y, depth);
}
inline void call_0028f2ec(s32 id, s32 x, s32 y, u32 depth, u32 a4) {
    reinterpret_cast<void (*)(s32, s32, s32, u32, u32)>(0x0028F2ECu)(id, x, y, depth, a4);
}
inline void call_002be4dc(u32 color) {
    reinterpret_cast<void (*)(u32)>(0x002BE4DCu)(color);
}
inline void call_002bef14() {
    reinterpret_cast<void (*)()>(0x002BEF14u)();
}
inline s32 call_002bef70(const u8* p) {
    return reinterpret_cast<s32 (*)(const u8*)>(0x002BEF70u)(p);
}
inline s32 call_002bef7c(const u8* p) {
    return reinterpret_cast<s32 (*)(const u8*)>(0x002BEF7Cu)(p);
}
inline u32 call_002c5fa4(u32 a0, u32 a1, u32 a2) {
    return reinterpret_cast<u32 (*)(u32, u32, u32)>(0x002C5FA4u)(a0, a1, a2);
}
inline void call_00290c38(
    const u8* list, s32 x, s32 y, u32 group,
    u32 s0, u32 s1, u32 s2, u32 s3,
    u32 s4, u32 s5, u32 s6, u32 s7,
    s32 s8, s32 s9, u32 s10, u32 s11
) {
    reinterpret_cast<void (*)(
        const u8*, s32, s32, u32,
        u32, u32, u32, u32,
        u32, u32, u32, u32,
        s32, s32, u32, u32
    )>(0x00290C38u)(list, x, y, group, s0, s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11);
}

inline u32 resolve_unknown_flag(const u8* work, u32 list_mode, u16 demon_id, u32& matched_id, u8* out_buf) {
    if (list_mode == 0u) {
        return 0u;
    }
    const s32 n = *reinterpret_cast<const u16*>(work + 0x9338u);
    for (s32 i = 0; i < n; ++i) {
        const u16 k = *reinterpret_cast<const u16*>(work + 0x933Cu + i * 2);
        const u8* info = call_0029fa74(k);
        if (*reinterpret_cast<const u16*>(info + 0x1Au) == demon_id) {
            matched_id = k;
            break;
        }
    }
    return (call_0029ba58(*reinterpret_cast<const u32*>(work), matched_id, out_buf) == 0) ? 1u : 0u;
}

inline void resolve_row_colors(u16 demon_id, u8 level, u32& name_color, u32& lv_color) {
    if (static_cast<u32>(level) > static_cast<u32>(call_0029e080())) {
        name_color = 0x5A5A5AFFu;
        lv_color = 0xDC0F14FFu;
    } else if (call_002b0824(demon_id) != 0) {
        name_color = 0x5A5A5AFFu;
    }
}

} // namespace

extern "C" void h18_002d966c_candidate(s32 x, s32 y, u32 list_mode, u32 hide_selected) {
    u8* work = call_00262a44();
    if (work == nullptr) {
        return;
    }

    u8* ui_state = call_002a0fac();
    const u8* r5 = ui_state + 0x1Cu;
    u32 matched_id = 0u;

    const u8* list_a = (list_mode == 0u) ? (work + 0x61B0u) : (work + 0x9270u);
    const u8* list_b = (list_mode == 0u) ? (work + 0x6214u) : (work + 0x92D4u);

    if (r5[0x18] != 0u) {
        call_002bf558(2u, 0x24u, 2u, x, y, 0x65u);
        call_002bf460(2u, 0x24u, 0xF0u, x, y, 0x65u);
        call_002bf460(2u, 0x24u, 0xF1u, x, y, 0x65u);
        call_002bf460(2u, 0x24u, 0xF2u, x, y, 0x65u);
    } else {
        call_002bf558(2u, 0x24u, 0u, x, y, 0x65u);
    }

    call_002bf460(2u, 0x24u, 0xD0u, x, y, 0x65u);
    call_002bf460(2u, 0x24u, 0x4Au, x, y, 0x65u);

    char buf[64];
    u8 out_buf[24];

    const LayoutNode* l49 = call_002bf6d0(0x24u, 0x49u);
    call_002be7fc_lit(
        buf,
        "\x82\x65\x82\x95\x82\x93\x82\x89\x82\x8f\x82\x8e\x81\x40\x82\x6f"
        "\x82\x8f\x82\x93\x82\x93\x82\x89\x82\x82\x82\x8c\x82\x85\x81\x46"
    );
    call_002be77c(
        2u, 0xFFFFFFFFu, buf,
        static_cast<f32>(x + l49->x),
        static_cast<f32>(y + l49->y),
        0.55f, 0.0f, 1.0f
    );

    const LayoutNode* l4c = call_002bf6d0(0x24u, 0x4Cu);
    s32 player_lv = call_0029e080();
    call_002be16c(0u, x + l4c->x, y + l4c->y, 1u, 2u, 0x65u, "%d", player_lv);

    if (r5[0x18] != 0u) {
        const s32 base_a = call_0029f260(list_a);
        for (s32 sb = 0; sb < call_0029d8e4(list_a); ++sb) {
            if (hide_selected != 0u && call_0029f248(list_a) == sb) {
                continue;
            }
            const u16 id = *reinterpret_cast<const u16*>(work + 0x6278u + (base_a + sb) * 2);
            const u8* entry = call_002b9364(id);
            const u32 is_unknown = resolve_unknown_flag(work, list_mode, id, matched_id, out_buf);
            const LayoutNode* l_row = call_002bf6d0(0x24u, static_cast<u32>(sb + 0x2E));

            u32 name_color = 0xFFu;
            u32 lv_color = 0xFFFFFFFFu;
            const u16 entry_id = *reinterpret_cast<const u16*>(entry);
            resolve_row_colors(entry_id, entry[3], name_color, lv_color);

            const LayoutNode* l_f9 = call_002bf6d0(0x24u, 0xF9u);
            call_002be7fc_str(buf, "%s", call_002bd020(entry_id, 0u));
            const s32 w_race = call_002b7118(buf, 2u);
            call_002be77c(
                2u, 0x7A4C00FFu, buf,
                static_cast<f32>(x + l_row->x + l_f9->x + (l_f9->bounds[0] - w_race) / 2),
                static_cast<f32>(y + l_row->y + l_f9->y),
                0.0f, 0.0f, 1.0f
            );

            const LayoutNode* l_f8 = call_002bf6d0(0x24u, 0xF8u);
            if (is_unknown != 0u) {
                call_002be7fc_lit(buf, "???");
            } else {
                call_002be7fc_str(buf, "%s", call_002bd258(entry_id));
            }
            call_002be77c(
                2u, name_color, buf,
                static_cast<f32>(x + l_row->x + l_f8->x),
                static_cast<f32>(y + l_row->y + l_f8->y),
                0.0f, 0.0f, 1.0f
            );

            const LayoutNode* l_f7 = call_002bf6d0(0x24u, 0xF7u);
            call_002be4dc(lv_color);
            call_002be16c(0u, x + l_row->x + l_f7->x, y + l_row->y + l_f7->y, 1u, 2u, 0x6Fu, "%d", entry[3]);
            call_002bef14();

            const LayoutNode* l_f5 = call_002bf6d0(0x24u, 0xF5u);
            if (is_unknown != 0u) {
                call_002b6a98(0, x + l_row->x + l_f5->x, y + l_row->y + l_f5->y, 0x6Fu, 0u);
            } else {
                call_002b6a98(*reinterpret_cast<const s16*>(entry), x + l_row->x + l_f5->x, y + l_row->y + l_f5->y, 0x6Fu, 0u);
                call_00258308(entry_id, x + l_row->x + l_f5->x, y + l_row->y + l_f5->y, 0x74u);
            }

            const LayoutNode* l_fa = call_002bf6d0(0x24u, 0xFAu);
            if (call_0029ed08(entry_id) == 0) {
                call_002bf558(2u, 0x24u, 8u, x + l_row->x + l_fa->x, y + l_row->y + l_fa->y, 0x6Fu);
            }
        }

        const s32 sel_idx = call_0029f248(list_a);
        const LayoutNode* l_sel = call_002bf6d0(0x24u, static_cast<u32>(sel_idx + 0x3F));
        const s32 sel_base = call_0029f260(list_a);
        const s32 sel_cur = call_0029f248(list_a);
        const u16 sel_id = *reinterpret_cast<const u16*>(work + 0x6278u + (sel_base + sel_cur) * 2);
        const u8* sel_entry = call_002b9364(sel_id);

        if (hide_selected != 0u) {
            const u32 is_unknown = resolve_unknown_flag(work, list_mode, sel_id, matched_id, out_buf);

            call_002bf710(*reinterpret_cast<const f32*>(work + 0x44u));
            call_002bf460(2u, 0x24u, 0x38u, x + l_sel->x, y + l_sel->y, 0x79u);
            call_002bf460(2u, 0x24u, 0x39u, x + l_sel->x, y + l_sel->y, 0x79u);
            call_002bf460(2u, 0x24u, 0x3Au, x + l_sel->x, y + l_sel->y, 0x79u);
            call_002bf710(1.0f);
            call_002bf460(2u, 0x24u, 0x3Bu, x + l_sel->x, y + l_sel->y, 0x7Eu);

            const s32 cur2 = call_0029f248(list_a);
            const s32 kind = call_0029d8fc(*reinterpret_cast<const s16*>(work + 0x438u + cur2 * 2));
            const u32 spr = (kind == 1 || kind == 2 || kind == 6) ? 0x3Du : 0x3Cu;
            call_002bf460(2u, 0x24u, spr, x + l_sel->x, y + l_sel->y, 0x7Eu);

            const LayoutNode* l_3c = call_002bf6d0(0x24u, 0x3Cu);
            set_render_cache(0x130Cu, 3u);
            call_0029a418(
                x + l_sel->x + l_3c->x,
                y + l_sel->y + l_3c->y,
                l_3c->bounds[0], l_3c->bounds[1], 1u
            );
            const s32 off_y = call_002bef70(work + 0xB0u);
            const s32 off_x = call_002bef7c(work + 0xB0u);
            call_002bf460(2u, 0x24u, 0x3Eu, x + l_sel->x + off_x, y + l_sel->y + off_y, 0x83u);
            set_render_cache(0x130Cu, 0u);

            u32 sel_name_color = 0xFFFFFFFFu;
            u32 sel_lv_color = 0xFFFFFFFFu;
            const u16 sel_entry_id = *reinterpret_cast<const u16*>(sel_entry);
            resolve_row_colors(sel_entry_id, sel_entry[3], sel_name_color, sel_lv_color);

            const LayoutNode* l_ff = call_002bf6d0(0x24u, 0xFFu);
            call_002be7fc_str(buf, "%s", call_002bd020(sel_entry_id, 0u));
            const s32 w_sel_race = call_002b7118(buf, 3u);
            call_002be77c(
                3u, 0xFFFFFFFFu, buf,
                static_cast<f32>(x + l_sel->x + l_ff->x + (l_ff->bounds[0] - w_sel_race) / 2),
                static_cast<f32>(y + l_sel->y + l_ff->y),
                0.0f, 0.0f, 1.0f
            );

            const LayoutNode* l_fe = call_002bf6d0(0x24u, 0xFEu);
            if (is_unknown != 0u) {
                call_002be7fc_lit(buf, "???");
            } else {
                call_002be7fc_str(buf, "%s", call_002bd258(sel_entry_id));
            }
            call_002be77c(
                3u, sel_name_color, buf,
                static_cast<f32>(x + l_sel->x + l_fe->x),
                static_cast<f32>(y + l_sel->y + l_fe->y),
                0.0f, 0.0f, 1.0f
            );

            const LayoutNode* l_fd = call_002bf6d0(0x24u, 0xFDu);
            call_002be4dc(sel_lv_color);
            call_002be16c(0u, x + l_sel->x + l_fd->x, y + l_sel->y + l_fd->y, 1u, 2u, 0x83u, "%d", sel_entry[3]);
            call_002bef14();

            const LayoutNode* l_fb = call_002bf6d0(0x24u, 0xFBu);
            if (is_unknown != 0u) {
                call_002b6a98(0, x + l_sel->x + l_fb->x, y + l_sel->y + l_fb->y, 0x83u, 0u);
            } else {
                call_002b6a98(*reinterpret_cast<const s16*>(sel_entry), x + l_sel->x + l_fb->x, y + l_sel->y + l_fb->y, 0x83u, 0u);
                call_00258308(sel_entry_id, x + l_sel->x + l_fb->x, y + l_sel->y + l_fb->y, 0x88u);
            }

            const LayoutNode* l_100 = call_002bf6d0(0x24u, 0x100u);
            if (call_0029ed08(sel_entry_id) == 0) {
                call_002bf558(2u, 0x24u, 8u, x + l_sel->x + l_100->x, y + l_sel->y + l_100->y, 0x83u);
            }
        }

        call_00290c38(
            list_a, x, y, 0x24u,
            0x23u, 0x24u, 0x25u, 0x1Fu,
            0x21u, 0x20u, 0x22u,
            static_cast<u32>(*reinterpret_cast<const s16*>(work + 0x476u)),
            *reinterpret_cast<const s16*>(work + 0x472u),
            *reinterpret_cast<const s16*>(work + 0x474u),
            0x97u, 0u
        );
    } else {
        const s32 base_b = call_0029ebdc(list_b);
        for (s32 sl = 0; sl < call_0028d260(list_b); ++sl) {
            const s16 raw_id = *reinterpret_cast<const s16*>(work + 0x6278u + (base_b + sl) * 2);
            const u16 id = static_cast<u16>(raw_id);
            const u8* entry = call_002b9364(id);
            const u32 is_unknown = resolve_unknown_flag(work, list_mode, id, matched_id, out_buf);
            const LayoutNode* l_row = call_002bf6d0(0x24u, static_cast<u32>(sl + 0xE3));

            set_render_cache(0x12ACu, call_002c5fa4(6u, 1u, 0u));
            call_002bf460(2u, 0x24u, 0xD2u, x + l_row->x, y + l_row->y, 0x65u);
            set_render_cache(0x12ACu, call_002c5fa4(6u, 7u, 0u));

            call_002be4dc(0xFFFFFFFFu);
            if (is_unknown != 0u) {
                call_002be4dc(0xFFu);
                call_002bf710(0.3f);
            } else if (static_cast<u32>(call_0029e080()) < static_cast<u32>(entry[3])) {
                call_002be4dc(0x5A5A5AFFu);
                call_002bf710(0.8f);
            }

            const LayoutNode* l_d2 = call_002bf6d0(0x24u, 0xD2u);
            set_render_cache(0x130Cu, 3u);
            call_0029a418(
                x + l_row->x + l_d2->x,
                y + l_row->y + l_d2->y,
                l_d2->bounds[0], l_d2->bounds[1], 1u
            );
            const LayoutNode* l_da = call_002bf6d0(0x24u, 0xDAu);
            call_0028f2ec(raw_id, x + l_row->x + l_da->x, y + l_row->y + l_da->y, 0x68u, 1u);
            set_render_cache(0x130Cu, 0u);
            call_002bef14();

            call_002bf710(1.0f);
            call_002bf558(2u, 0x24u, 0xCu, x + l_row->x, y + l_row->y, 0x6Au);
            if (is_unknown != 0u) {
                call_002bf460(2u, 0x24u, 0xD9u, x + l_row->x, y + l_row->y, 0x6Fu);
            }
            call_002bf460(2u, 0x24u, 0xD8u, x + l_row->x, y + l_row->y, 0x6Au);

            u32 name_color = 0xFFFFFFFFu;
            u32 lv_color = 0xFFFFFFFFu;
            if (is_unknown != 0u) {
                call_002be7fc_lit(buf, "???");
            } else {
                call_002be7fc_str(buf, "%s", call_002bd258(*reinterpret_cast<const u16*>(entry)));
            }
            const u16 entry_id = *reinterpret_cast<const u16*>(entry);
            resolve_row_colors(entry_id, entry[3], name_color, lv_color);

            const LayoutNode* l_dc = call_002bf6d0(0x24u, 0xDCu);
            const s32 w1 = call_002b7118(buf, 1u);
            call_002be77c(
                1u, name_color, buf,
                static_cast<f32>(x + l_row->x + l_dc->x + (l_dc->bounds[0] - w1) / 2),
                static_cast<f32>(y + l_row->y + l_dc->y),
                0.0f, 0.0f, 1.0f
            );

            const LayoutNode* l_dd = call_002bf6d0(0x24u, 0xDDu);
            call_002be7fc_str(buf, "%s", call_002bd020(entry_id, 0u));
            const s32 w2 = call_002b7118(buf, 2u);
            call_002be77c(
                2u, 0xFFFFFFFFu, buf,
                static_cast<f32>(x + l_row->x + l_dd->x + (l_dd->bounds[0] - w2)),
                static_cast<f32>(y + l_row->y + l_dd->y),
                0.0f, 0.0f, 1.0f
            );

            const LayoutNode* l_df = call_002bf6d0(0x24u, 0xDFu);
            call_002be4dc(lv_color);
            call_002be16c(0u, x + l_row->x + l_df->x, y + l_row->y + l_df->y, 1u, 2u, 0x6Fu, "%d", entry[3]);
            call_002bef14();
        }

        if (hide_selected != 0u) {
            const s32 sel_off = call_0029eba8(list_b);
            const LayoutNode* l_sel = call_002bf6d0(0x24u, static_cast<u32>(sel_off + 0xE3));
            set_render_cache(0x12ACu, call_002c5fa4(6u, 1u, 0u));
            call_002bf558(2u, 0x24u, 0xDu, x + l_sel->x, y + l_sel->y, 0x79u);
            set_render_cache(0x12ACu, call_002c5fa4(6u, 7u, 0u));
        }

        for (s32 i = 0; i < call_0028d260(list_b); ++i) {
            const u16 id = *reinterpret_cast<const u16*>(work + 0x6278u + (base_b + i) * 2);
            const u8* entry = call_002b9364(id);
            const LayoutNode* l_row = call_002bf6d0(0x24u, static_cast<u32>(i + 0xE3));
            const LayoutNode* l_db = call_002bf6d0(0x24u, 0xDBu);
            if (call_0029ed08(*reinterpret_cast<const u16*>(entry)) == 0) {
                call_002bf558(2u, 0x24u, 8u, x + l_row->x + l_db->x, y + l_row->y + l_db->y, 0x83u);
            }
        }

        call_002bf460(2u, 0x24u, 0xE7u, x, y, 0x8Du);
        call_002bf460(2u, 0x24u, 0xE8u, x, y, 0x8Du);
        call_00290c38(
            list_b, x, y, 0x24u,
            0xEDu, 0xEEu, 0xEFu, 0xEAu,
            0xECu, 0xE9u, 0xEBu,
            static_cast<u32>(*reinterpret_cast<const s16*>(work + 0x476u)),
            *reinterpret_cast<const s16*>(work + 0x472u),
            *reinterpret_cast<const s16*>(work + 0x474u),
            0x97u, 1u
        );
    }
}
