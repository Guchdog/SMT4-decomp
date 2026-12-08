#include "types.h"

namespace {

constexpr u32 kBtlUIManagerAddr = 0x00439C88u;
constexpr u32 kRenderManagerPtrAddr = 0x0044EA00u;
constexpr u32 kCameraMgrPtrAddr = 0x004342C8u;

constexpr f32 kPi = 3.1415927f;
constexpr f32 kHalfPi = 1.5707964f;
constexpr f32 kPhaseScale = 40.743664f;
constexpr f32 kShakeThreshold = 0.05f;

// Shift-JIS strings matching extracted/exefs/code.bin literal pools.
const char kStrUnusedData[] =
    "\x96\xA2\x8E\x67\x97\x70\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xC8\x82\xCC"
    "\x82\xC5\x95\x5C\x8E\xA6\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81\x42";
const char kStrContactStaff[] =
    "\x92\x53\x93\x96\x82\xC9\x8A\x6D\x94\x46\x82\xB5\x82\xC4\x89\xBA\x82\xB3"
    "\x82\xA2\x81\x42";
const char kStrTestMsg[] =
    "\x83\x65\x83\x58\x83\x67\x83\x81\x83\x62\x83\x5A\x81\x5B\x83\x57\x82\xC5"
    "\x82\xB7\x81\x42";
const char kStrCursorArrow[] = "\x81\x84";

struct BtlUIManagerView {
    u8 flag_00;        // +0x00
    u8 pad_01[3];      // +0x01
    s32 cursor_idx;    // +0x04
    u32 tex_idx;       // +0x08
    f32 bustup_depth;  // +0x0C
    f32 win_depth;     // +0x10
    u8 pad_14[0x0C];   // +0x14
    void* buffer;      // +0x20
    u8 pad_24[0x14];   // +0x24
    u16 tex_table[16]; // +0x38 (0x00439CC0)
};

static_assert(offsetof(BtlUIManagerView, cursor_idx) == 0x04);
static_assert(offsetof(BtlUIManagerView, tex_idx) == 0x08);
static_assert(offsetof(BtlUIManagerView, bustup_depth) == 0x0C);
static_assert(offsetof(BtlUIManagerView, win_depth) == 0x10);
static_assert(offsetof(BtlUIManagerView, buffer) == 0x20);
static_assert(offsetof(BtlUIManagerView, tex_table) == 0x38);

struct RenderStateStack {
    u32 index;          // +0x00
    u32 pad_04;         // +0x04
    u32 tokens[4];      // +0x08
    u8 dirty;           // +0x18
    u8 pad_19[3];       // +0x19
    void (*apply)(u32); // +0x1C
};

static_assert(offsetof(RenderStateStack, index) == 0x00);
static_assert(offsetof(RenderStateStack, tokens) == 0x08);
static_assert(offsetof(RenderStateStack, dirty) == 0x18);
static_assert(offsetof(RenderStateStack, apply) == 0x1C);

struct RenderManagerView {
    u8 pad_0000[0x124C];
    RenderStateStack stack_124c; // +0x124C
    u8 pad_126c[0x40];
    RenderStateStack stack_12ac; // +0x12AC
};

static_assert(offsetof(RenderManagerView, stack_124c) == 0x124C);
static_assert(offsetof(RenderManagerView, stack_12ac) == 0x12AC);

struct UiLayoutObj {
    u8 pad_00[0x08];
    s16 x;       // +0x08
    s16 y;       // +0x0A
    s16* bounds; // +0x0C
};

static_assert(offsetof(UiLayoutObj, x) == 0x08);
static_assert(offsetof(UiLayoutObj, y) == 0x0A);
static_assert(offsetof(UiLayoutObj, bounds) == 0x0C);

inline BtlUIManagerView* get_btl_ui_manager() {
    return reinterpret_cast<BtlUIManagerView*>(kBtlUIManagerAddr);
}

inline RenderManagerView* get_render_manager() {
    return *reinterpret_cast<RenderManagerView**>(kRenderManagerPtrAddr);
}

inline void* get_camera_manager() {
    return *reinterpret_cast<void**>(kCameraMgrPtrAddr);
}

// External callees for btlUI_DrawUp
inline s32 ui_func_002a63f8(u32 group, s32 idx) {
    return reinterpret_cast<s32 (*)(u32, s32)>(0x002A63F8u)(group, idx);
}
inline void ui_func_002c3ba8(RenderManagerView* mgr) {
    reinterpret_cast<void (*)(RenderManagerView*)>(0x002C3BA8u)(mgr);
}
inline u32 ui_func_002c5f7c(u32 a, u32 b) {
    return reinterpret_cast<u32 (*)(u32, u32)>(0x002C5F7Cu)(a, b);
}
inline void ui_func_00224e7c(void* buf, s32 pass) {
    reinterpret_cast<void (*)(void*, s32)>(0x00224E7Cu)(buf, pass);
}
inline f32 ui_func_002ba46c(RenderManagerView* mgr, f32 v) {
    return reinterpret_cast<f32 (*)(RenderManagerView*, f32)>(0x002BA46Cu)(mgr, v);
}
inline void script_vm_func_002b2808(void* obj, s32 x, s32 y) {
    reinterpret_cast<void (*)(void*, s32, s32)>(0x002B2808u)(obj, x, y);
}
inline void ui_func_002b9708(void* obj, f32 alpha) {
    reinterpret_cast<void (*)(void*, f32)>(0x002B9708u)(obj, alpha);
}
inline u32 battle_func_002c5fa4(u32 a, u32 b, u32 c) {
    return reinterpret_cast<u32 (*)(u32, u32, u32)>(0x002C5FA4u)(a, b, c);
}
inline void ui_func_002253fc(void* sub_buf) {
    reinterpret_cast<void (*)(void*)>(0x002253FCu)(sub_buf);
}
inline void ui_func_00218b54(void* sub_buf) {
    reinterpret_cast<void (*)(void*)>(0x00218B54u)(sub_buf);
}
inline void ui_func_0033ceb8(void* ptr) {
    reinterpret_cast<void (*)(void*)>(0x0033CEB8u)(ptr);
}
inline void ui_func_002bf710(f32 v) {
    reinterpret_cast<void (*)(f32)>(0x002BF710u)(v);
}
inline void ui_func_002bf460(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    reinterpret_cast<void (*)(s32, s32, s32, s32, s32, s32)>(0x002BF460u)(a0, a1, a2, a3, a4, a5);
}
inline void ui_func_002be77c(s32 a0, s32 a1, const char* text, f32 x, f32 y, f32 z, f32 w, f32 s) {
    reinterpret_cast<void (*)(s32, s32, const char*, f32, f32, f32, f32, f32)>(0x002BE77Cu)(
        a0, a1, text, x, y, z, w, s);
}
inline void ui_func_002c1d3c(RenderManagerView* mgr, s32 mode) {
    reinterpret_cast<void (*)(RenderManagerView*, s32)>(0x002C1D3Cu)(mgr, mode);
}
inline void ui_func_002b7978(
    const f32* c0, const f32* c1, const f32* c2, const f32* c3,
    f32 x, f32 y, f32 w, f32 h, f32 z) {
    reinterpret_cast<void (*)(const f32*, const f32*, const f32*, const f32*, f32, f32, f32, f32, f32)>(
        0x002B7978u)(c0, c1, c2, c3, x, y, w, h, z);
}
inline UiLayoutObj* ui_func_002bf6d0(s32 a0, s32 a1) {
    return reinterpret_cast<UiLayoutObj* (*)(s32, s32)>(0x002BF6D0u)(a0, a1);
}
inline s32 ui_func_002be7fc_i(char* dst, const char* fmt, u32 val) {
    return reinterpret_cast<s32 (*)(char*, const char*, ...)>(0x002BE7FDu)(dst, fmt, val);
}
inline s32 ui_func_002be7fc_d(char* dst, const char* fmt, double val) {
    return reinterpret_cast<s32 (*)(char*, const char*, ...)>(0x002BE7FDu)(dst, fmt, val);
}
inline void ui_func_002c1b64(RenderManagerView* mgr) {
    reinterpret_cast<void (*)(RenderManagerView*)>(0x002C1B64u)(mgr);
}
inline void ui_func_002c1abc(RenderManagerView* mgr) {
    reinterpret_cast<void (*)(RenderManagerView*)>(0x002C1ABCu)(mgr);
}

// External callees for btlUnit_Calc
inline void* ui_func_002c0ac8(void* task_ctx) {
    return reinterpret_cast<void* (*)(void*)>(0x002C0AC8u)(task_ctx);
}
inline f32* ui_func_0027dd78(s32 idx) {
    return reinterpret_cast<f32* (*)(s32)>(0x0027DD78u)(idx);
}
inline f32 ui_func_002820a4(f32 y, f32 x) {
    return reinterpret_cast<f32 (*)(f32, f32)>(0x002820A4u)(y, x);
}
inline s32 ui_func_0027dd20(void* work, void* unit) {
    return reinterpret_cast<s32 (*)(void*, void*)>(0x0027DD20u)(work, unit);
}
inline u8* ui_func_0027dca0(void* work, s32 unit_id) {
    return reinterpret_cast<u8* (*)(void*, s32)>(0x0027DCA0u)(work, unit_id);
}
inline void ui_func_00282b94(void* work, s32 unit_id) {
    reinterpret_cast<void (*)(void*, s32)>(0x00282B94u)(work, unit_id);
}
inline s32 ui_func_00297004(s32 min_v, s32 max_v) {
    return reinterpret_cast<s32 (*)(s32, s32)>(0x00297004u)(min_v, max_v);
}
inline void ui_func_0027dc58(void* work, void* param) {
    reinterpret_cast<void (*)(void*, void*)>(0x0027DC58u)(work, param);
}
inline f32 ui_func_00293ca8(void* work, s32 idx) {
    return reinterpret_cast<f32 (*)(void*, s32)>(0x00293CA8u)(work, idx);
}
inline u8* ui_func_00293c98() {
    return reinterpret_cast<u8* (*)()>(0x00293C98u)();
}
inline void ui_func_003c1974(void* work, void* unit) {
    reinterpret_cast<void (*)(void*, void*)>(0x003C1974u)(work, unit);
}
inline void ui_func_003c1710(void* work, void* unit) {
    reinterpret_cast<void (*)(void*, void*)>(0x003C1710u)(work, unit);
}
inline f32 ui_func_0027dc18() {
    return reinterpret_cast<f32 (*)()>(0x0027DC18u)();
}
inline f32 ui_func_002b740c(f32 x) {
    return reinterpret_cast<f32 (*)(f32)>(0x002B740Cu)(x);
}

inline void sync_render_state(RenderStateStack* stack, u32 prev_token, u32 next_token) {
    if (stack->dirty != 0 || prev_token != next_token) {
        stack->apply(next_token);
        stack->dirty = 0;
    }
}

inline void push_render_state(RenderStateStack* stack, u32 token) {
    u32 old_idx = stack->index;
    u32 new_idx = old_idx + 1u;
    u32 prev_token = stack->tokens[old_idx];
    stack->index = new_idx;
    stack->tokens[new_idx] = token;
    sync_render_state(stack, prev_token, token);
}

inline void set_render_state(RenderStateStack* stack, u32 token) {
    u32 cur_idx = stack->index;
    u32 prev_token = stack->tokens[cur_idx];
    stack->tokens[cur_idx] = token;
    sync_render_state(stack, prev_token, token);
}

inline void pop_render_state(RenderStateStack* stack) {
    u32 cur_idx = stack->index;
    u32 popped_token = stack->tokens[cur_idx];
    u32 new_idx = cur_idx - 1u;
    stack->index = new_idx;
    u32 restored_token = stack->tokens[new_idx];
    sync_render_state(stack, popped_token, restored_token);
}

inline u32 interp_masked_channel(u32 from_val, u32 to_val, u32 mask, f32 t) {
    u32 a = from_val & mask;
    u32 b = to_val & mask;
    if (b > a) {
        u32 delta = static_cast<u32>(static_cast<f32>(b - a) * (1.0f - t));
        return (a + delta) & mask;
    }
    u32 delta = static_cast<u32>(static_cast<f32>(a - b) * t);
    return (b + delta) & mask;
}

}  // namespace

extern "C" s32 h18_001b71e0_candidate(void* task_ctx) {
    (void)task_ctx;
    BtlUIManagerView* ui_mgr = get_btl_ui_manager();
    u8* buf = static_cast<u8*>(ui_mgr->buffer);
    if (buf == nullptr) {
        return 0;
    }

    s32 ready = 0;
    for (s32 i = 0; i < 5; ++i) {
        if (ui_func_002a63f8(0x14u, i) != 0) {
            ++ready;
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        if (ui_func_002a63f8(0x15u, i) != 0) {
            ++ready;
        }
    }
    if (ready < 9) {
        return 0;
    }

    ui_func_002c3ba8(get_render_manager());
    u32 tok = ui_func_002c5f7c(1u, 0u);
    push_render_state(&get_render_manager()->stack_124c, tok);

    ui_func_00224e7c(buf, 1);

    s32 alpha_i = static_cast<s32>(ui_func_002ba46c(get_render_manager(), 0.8f));
    for (s32 i = 0; i < 12; ++i) {
        u8* entry = buf + 0xE000 + i * 0x14C;
        if (*reinterpret_cast<u16*>(entry + 0x1C4) == 0u) {
            continue;
        }
        s16 x0 = static_cast<s16>(static_cast<s32>(*reinterpret_cast<f32*>(entry + 0x1D0)));
        s16 y0 = static_cast<s16>(static_cast<s32>(*reinterpret_cast<f32*>(entry + 0x1D4)));
        script_vm_func_002b2808(entry + 0xAC, x0, y0);
        ui_func_002b9708(entry + 0xAC, static_cast<f32>(alpha_i));

        if (entry[0x1BD] == 0u) {
            continue;
        }

        u32 tok_on = battle_func_002c5fa4(6u, 1u, 0u);
        set_render_state(&get_render_manager()->stack_12ac, tok_on);

        s16 x1 = static_cast<s16>(static_cast<s32>(*reinterpret_cast<f32*>(entry + 0x1D0)));
        s16 y1 = static_cast<s16>(static_cast<s32>(*reinterpret_cast<f32*>(entry + 0x1D4)));
        script_vm_func_002b2808(entry + 0x138, x1, y1);
        *reinterpret_cast<f32*>(entry + 0x168) = *reinterpret_cast<f32*>(entry + 0x1C8);
        ui_func_002b9708(entry + 0x138, static_cast<f32>(alpha_i));
        ui_func_002b9708(entry + 0x138, static_cast<f32>(alpha_i));

        u32 tok_off = battle_func_002c5fa4(6u, 7u, 0u);
        set_render_state(&get_render_manager()->stack_12ac, tok_off);
    }

    ui_func_002253fc(buf + 0x2200);
    ui_func_00218b54(buf + 0x0008);
    ui_func_0033ceb8(*reinterpret_cast<void**>(buf + 0x7E20));

    if (buf[0x7E4B] != 0u) {
        ui_func_002bf710(*reinterpret_cast<f32*>(buf + 0x7EE0));
        ui_func_002bf460(2, 0x0E, 0x106, 0, 0, 0x65);
        ui_func_002bf710(1.0f);
    }

    if (ui_mgr->flag_00 != 0u) {
        ui_func_002be77c(3, -1, kStrUnusedData, 0.0f, 100.0f, 0.0f, 0.0f, 1.0f);
        ui_func_002be77c(3, -1, kStrContactStaff, 0.0f, 124.0f, 0.0f, 0.0f, 1.0f);
    }

    if (*reinterpret_cast<u32*>(buf + 0x7E38) == 0x0Eu) {
        const f32 bg_color[4] = {0.0f, 0.0f, 0.0f, 1.0f / 3.0f};
        ui_func_002c1d3c(get_render_manager(), 0);
        ui_func_002b7978(bg_color, bg_color, bg_color, bg_color, 0.0f, 0.0f, 400.0f, 240.0f, 0.7f);

        s32 bust_i = static_cast<s32>(ui_func_002ba46c(get_render_manager(), ui_mgr->bustup_depth));
        u16 tex_val = ui_mgr->tex_table[ui_mgr->tex_idx];
        ui_func_002bf460(2, 0x0F, static_cast<s32>(tex_val) * 1000, bust_i, 0, 0x97);

        s32 win_i = static_cast<s32>(ui_func_002ba46c(get_render_manager(), ui_mgr->win_depth));

        UiLayoutObj* obj0 = ui_func_002bf6d0(0x0E, 0x43);
        s32 x0 = static_cast<s32>(obj0->x) + win_i + (static_cast<s32>(obj0->bounds[0]) / 2);
        s32 y0 = static_cast<s32>(obj0->y) + (static_cast<s32>(obj0->bounds[1]) / 2);
        ui_func_002bf460(2, 0x0E, 0, x0, y0, 0xC9);

        UiLayoutObj* obj1 = ui_func_002bf6d0(0x0E, 0x45);
        s32 x1 = static_cast<s32>(obj1->x) + win_i + (static_cast<s32>(obj1->bounds[0]) / 2);
        s32 y1 = static_cast<s32>(obj1->y) + static_cast<s32>(obj1->bounds[1]);
        ui_func_002bf460(2, 0x0E, 2, x1, y1, 0xD3);

        UiLayoutObj* obj2 = ui_func_002bf6d0(0x0E, 0x3D);
        f32 fx2 = static_cast<f32>(static_cast<s32>(obj2->x) + win_i);
        f32 fy2 = static_cast<f32>(static_cast<s32>(obj2->y));
        ui_func_002be77c(3, 0xFF, kStrTestMsg, fx2, fy2, 0.0f, 0.0f, 1.0f);

        char text_buf[64];
        ui_func_002be7fc_i(text_buf, "tex = %d", ui_mgr->tex_idx);
        ui_func_002be77c(2, -1, text_buf, 16.0f, 8.0f, 0.0f, 0.0f, 1.0f);

        ui_func_002be7fc_d(text_buf, "bustUp depth = %f", static_cast<double>(ui_mgr->bustup_depth));
        ui_func_002be77c(2, -1, text_buf, 16.0f, 20.0f, 0.0f, 0.0f, 1.0f);

        ui_func_002be7fc_d(text_buf, "win depth = %f", static_cast<double>(ui_mgr->win_depth));
        ui_func_002be77c(2, -1, text_buf, 16.0f, 32.0f, 0.0f, 0.0f, 1.0f);

        s32 cursor_y = 8 + ui_mgr->cursor_idx * 12;
        ui_func_002be77c(2, -1, kStrCursorArrow, 0.0f, static_cast<f32>(cursor_y), 0.0f, 0.0f, 1.0f);
    }

    pop_render_state(&get_render_manager()->stack_124c);
    u32 tok_end = battle_func_002c5fa4(6u, 7u, 0u);
    set_render_state(&get_render_manager()->stack_12ac, tok_end);

    ui_func_002c1b64(get_render_manager());
    ui_func_002c1abc(get_render_manager());
    return 0;
}

extern "C" s32 h18_001b790c_candidate(void* task_ctx) {
    void* work = ui_func_002c0ac8(task_ctx);

    f32 angle = 0.0f;
    if (get_camera_manager() != nullptr) {
        f32* cam = ui_func_0027dd78(0);
        f32 dx = cam[6] - cam[3];
        f32 dz = cam[4] - cam[1];
        f32 raw_angle = 0.0f;
        if (dz != 0.0f || dx != 0.0f) {
            raw_angle = ui_func_002820a4(dz, dx);
        }
        angle = raw_angle - kPi;
    }

    u8* units_base = *reinterpret_cast<u8**>(static_cast<u8*>(work) + 0x1E98);
    for (s32 i = 0; i < 0x6D; ++i) {
        u8* unit = units_base + i * 0x114;
        if (unit == nullptr) {
            continue;
        }
        if ((*reinterpret_cast<u32*>(unit + 0x50) & 1u) == 0u) {
            continue;
        }

        s32 slot_idx = ui_func_0027dd20(work, unit);
        if (slot_idx < 0) {
            slot_idx = 0;
        }

        u8* unit_data = ui_func_0027dca0(work, *reinterpret_cast<s16*>(unit + 0x62));
        if (unit_data != nullptr && (*reinterpret_cast<u16*>(unit_data + 0xFA) & 0x10u) != 0u) {
            u32 t = *reinterpret_cast<u32*>(unit + 0x98) + 1u;
            *reinterpret_cast<u32*>(unit + 0x98) = t;
            if ((*unit_data & 3u) != 0u && *reinterpret_cast<u32*>(unit + 0x9C) <= t) {
                ui_func_00282b94(work, *reinterpret_cast<s16*>(unit + 0x62));
                s32 rnd = ui_func_00297004(2, 6);
                *reinterpret_cast<u32*>(unit + 0x9C) = static_cast<u32>(rnd * 30);
                *reinterpret_cast<u32*>(unit + 0x98) = 0u;
            }
        }

        switch (*reinterpret_cast<u32*>(unit + 0x48)) {
        case 0:
            if ((*reinterpret_cast<u32*>(unit + 0x50) & 2u) != 0u) {
                *reinterpret_cast<u32*>(unit + 0xA0) = 0u;
                *reinterpret_cast<f32*>(unit + 0xA4) = 0.0f;
                void* param = *reinterpret_cast<void**>(unit_data + slot_idx * 4 + 0xC);
                ui_func_0027dc58(work, param);
                *reinterpret_cast<u16*>(unit + 0x5A) += 2u;
                f32 f = ui_func_00293ca8(work, 0);
                s32 div_v = static_cast<s32>(f);
                *reinterpret_cast<u16*>(unit + 0x5A) =
                    static_cast<u16>(static_cast<s32>(*reinterpret_cast<u16*>(unit + 0x5A)) % div_v);
            }
            break;

        case 1:
            if ((*reinterpret_cast<u32*>(unit + 0x50) & 2u) != 0u &&
                *reinterpret_cast<u32*>(unit + 0xA0) <= *reinterpret_cast<u32*>(unit + 0x4C)) {
                *reinterpret_cast<u32*>(unit + 0xA0) = 0u;
                *reinterpret_cast<u32*>(unit + 0x100) = 0u;
                *reinterpret_cast<u32*>(unit + 0x104) = 0u;
                *reinterpret_cast<u32*>(unit + 0x108) = 0u;
                *reinterpret_cast<u32*>(unit + 0x10C) = 0u;
                *reinterpret_cast<u32*>(unit + 0x110) = 0u;
                *reinterpret_cast<u32*>(unit + 0x4C) = 0u;

                u8* g = ui_func_00293c98();
                u8* ud = ui_func_0027dca0(g, *reinterpret_cast<s16*>(unit + 0x62));
                if (ud != nullptr) {
                    if ((*reinterpret_cast<u16*>(ud + 0xFA) & 0x180u) != 0u) {
                        ui_func_00293c98();
                        *reinterpret_cast<u32*>(unit + 0x48) = 3u;
                        *reinterpret_cast<u32*>(unit + 0x4C) = 0u;
                        *reinterpret_cast<u32*>(unit + 0xA0) = 0u;
                    } else if ((*reinterpret_cast<u32*>(unit + 0x50) & 0x80u) != 0u) {
                        *reinterpret_cast<u32*>(unit + 0x48) = 0u;
                        *reinterpret_cast<u32*>(unit + 0x4C) = 0u;
                        *reinterpret_cast<u32*>(unit + 0xA0) = 0u;
                        s16 idx60 = *reinterpret_cast<s16*>(unit + 0x60);
                        if (idx60 >= 0) {
                            u8* g2 = ui_func_00293c98();
                            u8* arr = *reinterpret_cast<u8**>(g2 + 0x1FC0);
                            u32* rec = reinterpret_cast<u32*>(arr + idx60 * 0x288);
                            *rec &= ~0x80000u;
                        }
                    }

                    s16 idx60 = *reinterpret_cast<s16*>(unit + 0x60);
                    if (idx60 >= 0) {
                        u8* g3 = ui_func_00293c98();
                        u8* arr = *reinterpret_cast<u8**>(g3 + 0x1FC0);
                        u32* rec = reinterpret_cast<u32*>(arr + idx60 * 0x288);
                        if (rec != nullptr) {
                            if ((*reinterpret_cast<u16*>(ud + 0xFA) & 0x3E8u) != 0u) {
                                *rec |= 0x80000u;
                            } else {
                                *rec &= ~0x80000u;
                            }
                        }
                    }
                }
            }
            break;

        case 2:
        case 3:
            break;

        case 4:
            ui_func_003c1974(work, unit);
            break;

        default:
            break;
        }

        *reinterpret_cast<f32*>(unit + 0x28) = angle;

        u32 flags = *reinterpret_cast<u32*>(unit + 0x50);
        if ((flags & 0x1000u) != 0u) {
            u32 dur = *reinterpret_cast<u32*>(unit + 0x70);
            u32 cur = *reinterpret_cast<u32*>(unit + 0x74);
            if (cur > dur) {
                *reinterpret_cast<u32*>(unit + 0x50) = flags & ~0x1000u;
            } else {
                f32 t = (dur == 0u)
                            ? 1.0f
                            : static_cast<f32>(static_cast<s32>(cur)) /
                                  static_cast<f32>(static_cast<s32>(dur));
                u32 c_from = *reinterpret_cast<u32*>(unit + 0x84);
                u32 c_to = *reinterpret_cast<u32*>(unit + 0x88);
                u32 r_ch = interp_masked_channel(c_from, c_to, 0xFF000000u, t);
                u32 g_ch = interp_masked_channel(c_from, c_to, 0x00FF0000u, t);
                u32 b_ch = interp_masked_channel(c_from, c_to, 0x0000FF00u, t);
                u32 old_c = *reinterpret_cast<u32*>(unit + 0x64) & 0xFFu;
                *reinterpret_cast<u32*>(unit + 0x64) = old_c | r_ch | g_ch | b_ch;
                *reinterpret_cast<u32*>(unit + 0x74) = cur + 1u;
            }
        }

        flags = *reinterpret_cast<u32*>(unit + 0x50);
        if ((flags & 0x2000u) != 0u) {
            u32 dur = *reinterpret_cast<u32*>(unit + 0x78);
            u32 cur = *reinterpret_cast<u32*>(unit + 0x7C);
            if (cur > dur) {
                *reinterpret_cast<u32*>(unit + 0x50) = flags & ~0x2000u;
            } else {
                f32 t = (dur == 0u)
                            ? 1.0f
                            : static_cast<f32>(static_cast<s32>(cur)) /
                                  static_cast<f32>(static_cast<s32>(dur));
                u32 c_from = *reinterpret_cast<u32*>(unit + 0x84);
                u32 c_to = *reinterpret_cast<u32*>(unit + 0x88);
                u32 a_ch = interp_masked_channel(c_from, c_to, 0x000000FFu, t);
                u32 old_c = *reinterpret_cast<u32*>(unit + 0x64) & ~0xFFu;
                *reinterpret_cast<u32*>(unit + 0x64) = old_c | a_ch;
                *reinterpret_cast<u32*>(unit + 0x7C) = cur + 1u;
            }
        }

        ui_func_003c1710(work, unit);

        f32 v = ui_func_0027dc18();
        f32 scale = *reinterpret_cast<f32*>(unit + 0xA4) * *reinterpret_cast<f32*>(unit + 0xB8) * v;
        if ((*reinterpret_cast<u32*>(unit + 0x4C) & 1u) != 0u) {
            scale = -scale;
        }
        *reinterpret_cast<f32*>(unit + 0xBC) = scale;

        u32 cur4c = *reinterpret_cast<u32*>(unit + 0x4C);
        u32 limA0 = *reinterpret_cast<u32*>(unit + 0xA0);
        if (limA0 > cur4c) {
            f32 phase =
                (static_cast<f32>(cur4c) * kHalfPi / static_cast<f32>(limA0)) * kPhaseScale;
            f32 c = ui_func_002b740c(phase);
            f32 next_a4 = (1.0f - c) * *reinterpret_cast<f32*>(unit + 0xDC);
            *reinterpret_cast<f32*>(unit + 0xA4) = next_a4;
            if (next_a4 < kShakeThreshold) {
                *reinterpret_cast<f32*>(unit + 0xA4) = 0.0f;
            }
        } else {
            *reinterpret_cast<f32*>(unit + 0xA4) = 0.0f;
        }

        if (*reinterpret_cast<u32*>(unit + 0x4C) < 0xFFFFu) {
            ++(*reinterpret_cast<u32*>(unit + 0x4C));
        }
    }

    return 0;
}
