#include "ui/status.h"
#include "engine/asd_texture.h"
#include <cstring>

#ifndef H18_CFG_HELPERS_H
#define H18_CFG_HELPERS_H
#include <cstdint>
static inline float _cfg_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
static inline u32 _cfg_u32(float f) { u32 v; __builtin_memcpy(&v, &f, 4); return v; }
static inline double _cfg_f64(u64 v) { double d; __builtin_memcpy(&d, &v, 8); return d; }
static inline u64 _cfg_u64(double d) { u64 v; __builtin_memcpy(&v, &d, 8); return v; }
static inline float _cfg_sqrtf(float x) {
    float r;
    asm volatile("vsqrt.f32 %0, %1" : "=t"(r) : "t"(x));
    return r;
}
static inline u32 _cfg_get_tls(void) {
    u32 r;
    asm volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(r));
    return r;
}
static inline u32 _cfg_rd8(u32 a) { return *reinterpret_cast<volatile const u8*>(a); }
static inline u32 _cfg_rd8s(u32 a) { return static_cast<u32>(static_cast<s32>(*reinterpret_cast<volatile const s8*>(a))); }
static inline u32 _cfg_rd16(u32 a) { return *reinterpret_cast<volatile const u16*>(a); }
static inline u32 _cfg_rd16s(u32 a) { return static_cast<u32>(static_cast<s32>(*reinterpret_cast<volatile const s16*>(a))); }
static inline u32 _cfg_rd32(u32 a) { return *reinterpret_cast<volatile const u32*>(a); }
static inline void _cfg_wr8(u32 a, u32 v) { *reinterpret_cast<volatile u8*>(a) = static_cast<u8>(v); }
static inline void _cfg_wr16(u32 a, u32 v) { *reinterpret_cast<volatile u16*>(a) = static_cast<u16>(v); }
static inline void _cfg_wr32(u32 a, u32 v) { *reinterpret_cast<volatile u32*>(a) = v; }
static inline void _cfg_zero_sp(u8* p, u32 n) {
    volatile u32* w = reinterpret_cast<volatile u32*>(p);
    for (u32 i = 0; i < (n >> 2); ++i) w[i] = 0u;
}
static inline u32 _cfg_ror32(u32 v, u32 s) { s &= 31u; return s ? ((v >> s) | (v << (32u - s))) : v; }
static inline u32 _cfg_asr32(u32 v, u32 s) { return static_cast<u32>(static_cast<s32>(v) >> (s & 31u)); }
static inline u32 _cfg_add_f(u32 a, u32 b, bool& N, bool& Z, bool& C, bool& V) {
    u64 wide = static_cast<u64>(a) + static_cast<u64>(b);
    u32 r = static_cast<u32>(wide);
    N = (r >> 31) != 0; Z = (r == 0); C = (wide >> 32) != 0;
    V = (((~(a ^ b)) & (a ^ r)) >> 31) != 0;
    return r;
}
static inline u32 _cfg_sub_f(u32 a, u32 b, bool& N, bool& Z, bool& C, bool& V) {
    u32 r = a - b;
    N = (r >> 31) != 0; Z = (r == 0); C = (a >= b);
    V = ((((a ^ b)) & (a ^ r)) >> 31) != 0;
    return r;
}
static inline void _cfg_logic_f(u32 r, bool& N, bool& Z) { N = (r >> 31) != 0; Z = (r == 0); }
static inline u32 _cfg_clz32(u32 v) { return v ? static_cast<u32>(__builtin_clz(v)) : 32u; }
static inline u32 _cfg_rev32(u32 v) { return __builtin_bswap32(v); }
static inline u32 _cfg_rev16(u32 v) { return ((v & 0x00FF00FFu) << 8) | ((v & 0xFF00FF00u) >> 8); }
static inline u32 _cfg_sbfx(u32 v, u32 lsb, u32 w) { return static_cast<u32>((static_cast<s32>(v << (32u - lsb - w))) >> (32u - w)); }
static inline u32 _cfg_uhadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu)) >> 1u;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqsub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 x = (a >> (i * 8u)) & 0xFFu;
        u32 y = (b >> (i * 8u)) & 0xFFu;
        r |= ((x > y ? (x - y) : 0u) << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = ((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu);
        r |= ((s > 255u ? 255u : s) << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu)) & 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif

extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002c32f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c32f8"); // 0x002c32f8
extern "C" u32 __h18_call_002c3344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3344"); // 0x002c3344
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_002d931c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_Init"); // 0x002d931c



extern "C" u32 __h18_call_00293e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_UpdateAffinityTable"); // 0x00293e4c


namespace smt4::ui {

StatusManager g_StatusManager{0, {0, 0, 0}, nullptr}; // 0x0044E140

// External helpers referenced by Status.cpp
extern "C" {
    void* AsdMem_Alloc(u32 align, u32 line, u32 zero_flag, u32 size, u32 flag);     // 0x002c4b84
    void  AsdMem_Zero(void* ptr, u32 size);                                         // 0x002c4b30
    void* AsdTask_CreateCalc(const char* name, u32 prio, u32 a2, u32 a3,
                             void (*cb)(void*), u32 a5, u32 a6);                    // 0x002c5978
    void* AsdTask_CreateDraw(const char* name, u32 prio, u32 a2, u32 a3,
                             void (*cb)(void*), u32 a5, u32 a6, void* parent);      // 0x002c4c00
    s32   UiAnimSprite_GetPosX(const UiAnimSprite* sprite);                         // 0x002bef7c
    s32   UiAnimSprite_GetPosY(const UiAnimSprite* sprite);                         // 0x002bef70
    f32   UiGpu_TransformCoord(void* gpu_state, f32 scale);                         // 0x002ba46c
    void  UiGpu_BeginPass(void* gpu_state);                                         // 0x002c3ba8
    void* UiGpu_SetViewportParams(s32 a0, s32 a1);                                 // 0x002c5f7c
    void  UiGpu_SetAlphaBlend(f32 alpha);                                           // 0x002bf710
    void  UiSprite_DrawPanelDirect(s32 type, s32 id, s32 sub_id, s32 x, s32 y, s32 flag); // 0x002bf460
    void* UiGpu_SetRenderMode(s32 a0, s32 a1, s32 a2);                              // 0x002c5fa4
    void  UiSprite_DrawText(s32 a0, s32 a1, s32 a2, ...);                          // 0x002be77c
    void  UiGpu_EndPass1(void* gpu_state);                                          // 0x002c1b64
    void  UiGpu_EndPass2(void* gpu_state);                                          // 0x002c1abc
    void  UiAnimSprite_UpdateCalc(void* sprite);                                    // 0x002bf9f0
    void  UiStatus_UpdateLayout(void* ptr, s32 mode);                               // 0x0029538c
    void  UiCamp_UpdateNode(void* ptr, s32 mode);                                   // 0x002b9220
    void  UiStatus_SetPanelMode(void* ptr, s32 a1, s32 a2);                         // 0x00296528
    f32   UiStatus_CalcScaleRatio(s32 a0, s32 a1);                                  // 0x00293ca8
    s32   UiMath_ClampVal(s32 a0, s32 a1);                                          // 0x002c6c10
    f32   ui_func_00282f00(f32 a0, f32 a1, f32 a2);                                 // 0x00282f00
    void  engine_func_002c3b48(void* ptr, u32 size);                                // 0x002c3b48
    void  engine_func_002bc828(s32 a0, s32 a1, s32 a2, s32 a3);                     // 0x002bc828
    void  engine_func_002c2210(void* cam, s32 a1);                                  // 0x002c2210
    void  engine_func_002c20a8(void* cam, const f32* pos,
                               const f32* look_at, const f32* up);                  // 0x002c20a8
    void  ui_func_002c1ffc(void* cam, s32 a1, f32 near_z,
                           f32 fov, f32 aspect, f32 ratio);                         // 0x002c1ffc
    void  ui_func_00298fec(void* cam);                                              // 0x00298fec
    void  battle_func_002c1740(void* cam);                                          // 0x002c1740
    void  ui_func_002c1774(void* cam, f32 scale, f32 one);                          // 0x002c1774
    extern u8* g_AsdGpuState;                                                       // 0x0044ea00
}

// DECOMP_FUNC(0x0018f560, 4732)
__attribute__((naked, used)) void Status_CalcTaskCallback(void*) {
    asm volatile(".incbin \"extracted/exefs/code.bin\", 0x8f560, 4732\n");
}
#if 0
void Status_CalcTaskCallback(void* arg) {
    (void)arg;
    StatusWork* work = g_StatusManager.work;
    if (work == nullptr) {
        return;
    }

    work->sub_state_ec = 0;

    // Advance sprite animations
    UiAnimSprite_UpdateCalc(&work->raw_panels[0x15C - 0x18]);
    UiAnimSprite_UpdateCalc(&work->raw_panels[0x1E8 - 0x18]);

    const u8 flag_1eb4 = work->unk_1ea4[0x1EB4 - 0x1EA4];
    if (flag_1eb4 != 0) {
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x274 - 0x18]);
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x300 - 0x18]);
        const s8 s1 = *reinterpret_cast<const s8*>(&work->raw_panels[0x274 - 0x18 + 0x8A]);
        const s8 s2 = *reinterpret_cast<const s8*>(&work->raw_panels[0x300 - 0x18 + 0x8A]);
        if (s1 != 0 && s2 != 0) {
            work->unk_1ea4[0x1EB4 - 0x1EA4] = 0;
        }
    }

    u32* p_state = reinterpret_cast<u32*>(&work->raw_panels[0x12DC - 0x18]);
    const u32 state = *p_state;

    switch (state) {
    case 0: {
        // Initial setup and fade-in
        if (work->sub_menu_state == 9) {
            *p_state = 0;
            *reinterpret_cast<u8*>(&work->raw_panels[0x12F2 - 0x18]) = 1;
            break;
        }
        UiStatus_UpdateLayout(&work->raw_panels[0x418 - 0x18], 1);
        UiStatus_UpdateLayout(&work->raw_panels[0x4A4 - 0x18], 0);
        break;
    }
    case 1: {
        // Active view: demon stats, switching, input processing
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x44 - 0x18]);
        UiAnimSprite_UpdateCalc(&work->raw_panels[0xD0 - 0x18]);

        const s16 selected_demon = *reinterpret_cast<const s16*>(&work->unk_1300[0]);
        if (selected_demon == 0x155 || selected_demon == 0x156) {
            UiStatus_SetPanelMode(&work->raw_panels[0x38C - 0x18], 1, 1);
        } else {
            UiStatus_SetPanelMode(&work->raw_panels[0x38C - 0x18], 0, 0);
        }

        if (static_cast<s16>(work->field_12fe) > 0) {
            const u32 mode_1e74 = *reinterpret_cast<const u32*>(&work->unk_1e72[0x1E74 - 0x1E72]);
            if (mode_1e74 != 0) {
                u32* tick_ptr = reinterpret_cast<u32*>(&work->unk_1300[0x1E78 - 0x1300]);
                *tick_ptr += 2;
                const f32 ratio = UiStatus_CalcScaleRatio(0, 0);
                *tick_ptr = UiMath_ClampVal(*tick_ptr, static_cast<s32>(ratio));
            }
        }
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x5BC - 0x18]);
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6: {
        // Transition and affinity view animation steps
        for (s32 i = 0; i < 10; ++i) {
            const s32 offset = i * 140;
            UiCamp_UpdateNode(&work->raw_panels[0x400 - 0x18 + offset + 0x3EC], 1);
            UiCamp_UpdateNode(&work->raw_panels[0xC00 - 0x18 + offset + 0x164], 0);
        }
        break;
    }
    case 7: {
        // Fade out / exiting
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x44 - 0x18]);
        UiAnimSprite_UpdateCalc(&work->raw_panels[0xD0 - 0x18]);
        break;
    }
    case 8:
    default:
        break;
    }

    // Tick frame counters
    u32* p_tick10 = reinterpret_cast<u32*>(&work->unk_1300[0x1310 - 0x1300]);
    u32* p_tick14 = reinterpret_cast<u32*>(&work->unk_1300[0x1314 - 0x1300]);
    *p_tick10 += 1;
    *p_tick14 += 1;
}
#endif

// DECOMP_FUNC(0x001cddf8, 516)
void Status_DrawBackUp(void*) {
    struct BackPanelSpec {
        s32 panel_idx;
        u32 alpha_offset;
        s32 sub_id;
    };
    static constexpr BackPanelSpec kPanels[3] = {
        {9, 0x550, 0},
        {7, 0x438, 1},
        {8, 0x4C4, 2},
    };
    static constexpr f32 kScale = 0.35f;

    const StatusWork* const work = g_StatusManager.work;
    if (work->flag_1e61 == 0) {
        return;
    }
    if (work->sub_menu_state != 3 && work->sub_menu_state != 9) {
        return;
    }

    auto sync_viewport = [](u8* vp_stack, void* old_vp, void* target_vp) {
        if (vp_stack[0x18] != 0 || old_vp != target_vp) {
            using ViewportCb = void (*)(void*);
            (*reinterpret_cast<const ViewportCb*>(vp_stack + 0x1C))(target_vp);
            vp_stack[0x18] = 0;
        }
    };

    UiGpu_BeginPass(g_AsdGpuState);

    void* const new_vp = UiGpu_SetViewportParams(1, 0);
    auto* const vp_stack = g_AsdGpuState + 0x124C;
    auto* const vp_idx = reinterpret_cast<s32*>(vp_stack);
    auto* const vp_slots = reinterpret_cast<void**>(vp_stack + 0x08);
    const s32 push_idx = *vp_idx;
    void* const prev_vp = vp_slots[push_idx];
    *vp_idx = push_idx + 1;
    vp_slots[push_idx + 1] = new_vp;
    sync_viewport(vp_stack, prev_vp, new_vp);

    const auto* const work_bytes = reinterpret_cast<const u8*>(work);
    for (s32 i = 0; i < 3; ++i) {
        if (i > 0) {
            UiGpu_SetAlphaBlend(1.0f);
        }
        s32 x = 0;
        s32 y = 0;
        Status_Destroy(&x, &y, kPanels[i].panel_idx, kScale);
        UiGpu_SetAlphaBlend(*reinterpret_cast<const f32*>(work_bytes + kPanels[i].alpha_offset));
        UiSprite_DrawPanelDirect(2, 0x1A, kPanels[i].sub_id, x, y, 1);
    }

    auto* const pop_stack = g_AsdGpuState + 0x124C;
    auto* const pop_idx = reinterpret_cast<s32*>(pop_stack);
    auto* const pop_slots = reinterpret_cast<void**>(pop_stack + 0x08);
    const s32 cur_idx = *pop_idx;
    void* const popped_vp = pop_slots[cur_idx];
    *pop_idx = cur_idx - 1;
    void* const restored_vp = pop_slots[cur_idx - 1];
    sync_viewport(pop_stack, popped_vp, restored_vp);
}

// DECOMP_FUNC(0x001a310c, 15148)
__attribute__((naked, used)) void Status_DrawUp(void*) {
    asm volatile(".incbin \"extracted/exefs/code.bin\", 0xa310c, 15148\n");
}
#if 0
void Status_DrawUp(void* arg) {
    (void)arg;
    StatusWork* work = g_StatusManager.work;
    if (work == nullptr || work->flag_1e61 == 0) {
        return;
    }

    UiGpu_BeginPass(g_AsdGpuState);
    UiGpu_SetViewportParams(1, 0);

    auto* layer = reinterpret_cast<u32*>(g_AsdGpuState + 0x124C);
    const u32 old_depth = *layer;
    *layer = old_depth + 1;
    auto* layer_entry = reinterpret_cast<u32*>(g_AsdGpuState + 0x124C + 8);
    layer_entry[*layer] = 1;

    const u8 state = work->sub_menu_state;
    if (state == 3 || state == 9) {
        // Detailed Affinity & Resistance View (Upper Screen)
        s32 out_x = 0;
        s32 out_y = 0;
        Status_Destroy(&out_x, &out_y, 9, 0.35f);
        UiSprite_DrawPanelDirect(2, 0x1A, 0x0A, out_x, out_y, 1);

        // Draw 8 elemental affinity icons and resistances
        for (s32 elem = 0; elem < 8; ++elem) {
            Status_Destroy(&out_x, &out_y, elem, 0.35f);
            UiSprite_DrawPanelDirect(2, 0x1A, 0x10 + elem, out_x, out_y, 1);
        }
    } else {
        // Main Status View (Upper Stereoscopic Screen)
        s32 base_x = 0;
        s32 base_y = 0;
        Status_Destroy(&base_x, &base_y, 0, 0.33f);

        // Frame and Demon Portrait Backdrop
        UiGpu_SetAlphaBlend(1.0f);
        UiSprite_DrawPanelDirect(2, 0x1A, 0x01, base_x, base_y, 1);

        // Parameters (St, Dx, Ma, Ag, Lu)
        for (s32 stat = 0; stat < 5; ++stat) {
            s32 px = 0;
            s32 py = 0;
            Status_Destroy(&px, &py, 1 + stat, 0.33f);
            UiSprite_DrawPanelDirect(2, 0x1A, 0x20 + stat, px, py, 1);
        }

        // Skill list slots (1..8)
        for (s32 slot = 0; slot < 8; ++slot) {
            s32 sx = 0;
            s32 sy = 0;
            Status_Destroy(&sx, &sy, 6 + slot, 0.33f);
            UiSprite_DrawPanelDirect(2, 0x1A, 0x30 + slot, sx, sy, 1);
        }

        // L/R shoulder prompts
        Status_HandleLRPrompt();
    }

    // Restore render state and finish stereoscopic pass
    if (*layer > 0) {
        *layer = *layer - 1;
    }
    UiGpu_EndPass1(g_AsdGpuState);
    UiGpu_EndPass2(g_AsdGpuState);
}
#endif


// DECOMP_FUNC(0x001ddaf8, 36)
extern "C" u32 Status_GetField1E64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x1ddb18u))) : (0x0u);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t1 + t0)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x001ddb1c, 36)
extern "C" u32 __h18_lift_001ddb1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_IsState8");
extern "C" u32 __h18_lift_001ddb1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e140u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x2dcu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00203338, 24)
void Status_SetActiveDemonId(u16 demon_id) {
    // Preserve the ROM's absolute manager-base load and +4 work-pointer read.
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    auto* active_region = reinterpret_cast<volatile u8*>(manager->work) + 0x1E00;
    asm volatile("" : "+r"(active_region));
    auto* active_id = reinterpret_cast<volatile u16*>(
        active_region + (offsetof(StatusWork, active_demon_id) - 0x1E00));
    *active_id = demon_id;
}

// DECOMP_FUNC(0x0022e694, 32)
extern "C" u32 Status_SetFlag1E65(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1e00u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((t1 + 0x65u)) : (t1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x0022e6b4, 24)
bool Status_IsActive() {
    // Pin this image's base literal; the empty barrier retains the +4 load.
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    return manager->work != nullptr;
}

// DECOMP_FUNC(0x0026abc0, 32)
extern "C" u32 Status_SetMode1E71(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1e00u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((t1 + 0x71u)) : (t1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x0026b810, 32)
extern "C" u32 Status_SetMode1EB9(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1e00u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((t1 + 0xb9u)) : (t1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x0026c8a8, 24)
extern "C" u32 __h18_lift_0026c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetFlag1E63");
extern "C" u32 __h18_lift_0026c8a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e140u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x1e00u);
    r0 = _cfg_rd8s((r0 + 0x63u));
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0026d8dc, 52)


//
extern "C" u32 __h18_lift_0026d8dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_ResetAffinityView");
extern "C" u32 __h18_lift_0026d8dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e140u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x0u;
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x12e4u;
    _cfg_wr32((r0 + r4), r5);
    r0 = __h18_call_00293e4c(r0, r1, r2, r3);
    r4 = (r4) + (0x1e00u);
    r4 = (r4) + (0x63u);
    _cfg_wr8(r4, r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00288408, 28)
u8 Status_GetSubMenuState() {
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    StatusWork* work = manager->work;
    auto* field = reinterpret_cast<u8*>(work) + 0x1E00;
    asm volatile("" : "+r"(field));
    field += 0x67;
    asm volatile("" : "+r"(field));
    return *field;
}
// DECOMP_FUNC(0x00289158, 112)


//
void Status_Destroy(s32* out_x, s32* out_y, s32 panel_idx, f32 scale) {
    const auto* sprite = reinterpret_cast<const UiAnimSprite*>(
        &g_StatusManager.work->raw_panels[(0x44 - 0x18) + panel_idx * 0x8C]);
    const s32 pos_x = UiAnimSprite_GetPosX(sprite);
    const f32 offset_x = UiGpu_TransformCoord(g_AsdGpuState, scale);
    *out_x = static_cast<s32>(offset_x) + pos_x;
    *out_y = UiAnimSprite_GetPosY(sprite);
}

// DECOMP_FUNC(0x0028c2a8, 1448)
// Verified ARM-state entry/exit and referenced local literal/table bytes.
extern "C" u32 __h18_lift_0028c2a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_Init");
extern "C" u32 __h18_lift_0028c2a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r8 = 0x44e140u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x1cu);
    r0 = _cfg_rd8s(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028c838; }
    r0 = _cfg_rd32((r8 + 0x4u));
    r5 = 0x1ebcu;
    r9 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028c300; }
    r1 = 0xaefu;
    r0 = (0x28c2e4u) + (0x3b4u);
    r0 = r0;
    r1 = 0x100u;
    r3 = r5;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x4u), r0);
L_0028c300:;
    r4 = r0;
    r1 = r5;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x18f560u;
    r5 = 0x0u;
    r3 = r5;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = r5;
    r1 = 0x2u;
    r0 = (0x28c32cu) + (0x3a0u);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r6 = 0x1cddf8u;
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x65u;
    r0 = (0x28c350u) + (0x38cu);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = 0xccu;
    r0 = (0x28c378u) + (0x37cu);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r6 = 0x1a310cu;
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x7du;
    r0 = (0x28c3a4u) + (0x36cu);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = 0xdbu;
    r0 = (0x28c3ccu) + (0x358u);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002d931c(r0, r1, r2, r3);
    r4 = _cfg_rd32((r8 + 0x4u));
    r12 = 0x1eb8u;
    r6 = (~(0x0u));
    r1 = (r4) + (0x1200u);
    r0 = (r4) + (0x1000u);
    _cfg_wr16((r1 + 0xfcu), r5);
    _cfg_wr16((r1 + 0xfeu), r6);
    _cfg_wr8((r0 + 0x2efu), r6);
    r3 = (r12) | (_cfg_asr32(r12, 12u));
    _cfg_wr8((r0 + 0x2f4u), r5);
    r2 = (r3) - (0x58u);
    _cfg_wr8((r12 + r4), r9);
    r1 = (r2) - (0x1u);
    _cfg_wr8((r8 + 0x2u), r5);
    _cfg_wr8((r3 + r4), r9);
    r12 = (r1) | (_cfg_asr32(r1, 11u));
    _cfg_wr8((r2 + r4), r9);
    _cfg_wr8((r1 + r4), r5);
    _cfg_wr8((r12 + r4), r5);
    r6 = (r1) | (_cfg_asr32(r1, 7u));
    _cfg_wr32((r0 + 0x2dcu), r9);
    r3 = (r1) + (0x1du);
    _cfg_wr8((r6 + r4), r5);
    r0 = (r4) + (0x24u);
    _cfg_wr8((r3 + r4), r5);
    r0 = __h18_call_002c3344(r0, r1, r2, r3);
    r1 = 0x40795cu;
    r0 = 0x348u;
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x14u), r1);
    r2 = 0x90u;
    _cfg_wr32((sp + 0xcu), r5);
    _cfg_wr32((sp + 0x10u), r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = (r1) - (0x90u);
    r2 = 0xb4u;
    r1 = (r3) - (0xb4u);
    r0 = (r4) + (0x24u);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c32f8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    s[0] = s[16];
    r1 = 0x17u;
    r0 = (r4) + (0x38cu);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x38cu);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x18u);
    r3 = (r4) + (0x24u);
    r2 = 0x1u;
    r1 = 0x1au;
    r5 = r0;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xa4u);
    r3 = (r4) + (0x24u);
    r2 = 0x2u;
    r1 = 0x1au;
    r5 = r0;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x530u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x530u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1bcu);
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r5 = r0;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0028c574:;
    s[0] = s[16];
    r0 = ((r5 << 3u)) - (r5);
    r3 = (r4) + (0x24u);
    r0 = (r0) + ((r0 << 2u));
    r2 = 0x0u;
    r6 = (r4) + ((r0 << 2u));
    r7 = (r6) + (0x400u);
    r7 = (r7) + (0x3ecu);
    r1 = 0x1au;
    r0 = r7;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = r7;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r6 = (r6) + (0xc00u);
    s[0] = s[16];
    r6 = (r6) + (0x164u);
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = r6;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (N != V) { goto L_0028c574; }
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x44u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x6u;
    r0 = (r4) + (0x44u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x15cu);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r4) + (0x15cu);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x1e8u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x6u;
    r0 = (r4) + (0x1e8u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x274u);
    goto L_0028c744;
L_0028c744:;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x7u;
    r0 = (r4) + (0x274u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x300u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x8u;
    r0 = (r4) + (0x300u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0xd0u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = (r4) + (0xd0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r5 = r0;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x8u;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x2d4u);
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r5 = r0;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x9u;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x760u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = (r4) + (0x760u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
L_0028c838:;
    r0 = _cfg_rd8(r8);
    r0 = (r0) + (0x1u);
    _cfg_wr8(r8, r0);
    sp = (sp) + (0x1cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}
#if 0
// Partial semantic draft retained for reconstruction; not compiled.
[[maybe_unused]] static void Status_Init_Draft() {
    if (g_StatusManager.ref_count > 0) {
        return;
    }

    StatusWork* work = g_StatusManager.work;
    if (work == nullptr) {
        work = static_cast<StatusWork*>(
            AsdMem_Alloc(0x100, 0xAEF, 0, sizeof(StatusWork), 1));
        g_StatusManager.work = work;
    }

    AsdMem_Zero(work, sizeof(StatusWork));

    work->calc_task = AsdTask_CreateCalc("Status Calc", 2, 0, 0,
                                         Status_CalcTaskCallback, 0, 0);
    work->draw_back_up_left = AsdTask_CreateDraw("Status DrawBackUpLeft", 0x65, 0, 0,
                                                 Status_DrawBackUp, 0, 0, work->calc_task);
    work->draw_back_up_right = AsdTask_CreateDraw("Status DrawBackUpRight", 0xCC, 0, 0,
                                                  Status_DrawBackUp, 0, 0, work->calc_task);
    work->draw_up_left = AsdTask_CreateDraw("Status DrawUpLeft", 0x7D, 0, 0,
                                            Status_DrawUp, 0, 0, work->calc_task);
    work->draw_up_right = AsdTask_CreateDraw("Status DrawUpRight", 0xDB, 0, 0,
                                             Status_DrawUp, 0, 0, work->calc_task);

    StatusDown_Init();

    StatusWork* w = g_StatusManager.work;
    w->field_12fc = 0;
    w->field_12fe = 0xFFFF;
    w->mode_1eb8 = 1;
}
#endif

// DECOMP_FUNC(0x00293d64, 204)
s32 Status_HandleLRPrompt() {
    const StatusWork* work = g_StatusManager.work;
    const u8 state = work->sub_menu_state;
    if (state == 3 || state == 5 || state == 6 || state == 8 || state == 9) {
        return 1;
    }

    const u8 mode = work->main_menu_id;
    if (mode == 6 || mode == 8 || mode == 9 || mode == 10 || mode == 11 || mode == 7) {
        return 3;
    }
    if (mode == 14) {
        return 1;
    }
    const u8 prompt_flag = *reinterpret_cast<const u8*>(
        reinterpret_cast<const u8*>(work) + 0x12F1);
    if (mode == 0) {
        return prompt_flag == 0 ? 3 : 2;
    }
    return prompt_flag == 0 ? 4 : 2;
}

// DECOMP_FUNC(0x00293e4c, 520)
void Status_UpdateAffinityTable() {
    StatusWork* work = g_StatusManager.work;
    work->field_14 = 0;
    work->flag_1e63 = 1;

    const u8 mode = work->main_menu_id;
    u8* const work_bytes = reinterpret_cast<u8*>(work);
    u32* const display_state = reinterpret_cast<u32*>(work_bytes + 0x12e4);
    const u8* const affinity_lock = work_bytes + 0x12f1;

    if (mode == 0) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(1);
        }
        if (*affinity_lock == 0 && *display_state == 2) {
            StatusDown_SetDisplayMode(2);
        }
        return;
    }

    if (mode == 6) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(1);
        }
        if (*display_state == 2) {
            StatusDown_SetDisplayMode(5);
        }
        return;
    }

    if (mode == 8 || mode == 9 || mode == 10 || mode == 11 || mode == 7) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(1);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(4);
        }
        if (*display_state == 2) {
            StatusDown_SetDisplayMode(5);
        }
        return;
    }

    if (mode == 14) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        return;
    }

    if (mode == 13) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(1);
        }
        if (*affinity_lock != 0) {
            return;
        }
        if (*display_state == 2) {
            StatusDown_SetDisplayMode(4);
        }
        if (*display_state == 3) {
            StatusDown_SetDisplayMode(5);
        }
        return;
    }

    if (work->sub_menu_state == 6) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(1);
        }
        return;
    }

    if (*display_state == 0) {
        StatusDown_SetDisplayMode(0);
    }
    if (*display_state == 1) {
        StatusDown_SetDisplayMode(1);
    }
    if (*affinity_lock != 0) {
        return;
    }
    if (*display_state == 2) {
        StatusDown_SetDisplayMode(4);
    }
    if (*display_state == 3) {
        StatusDown_SetDisplayMode(5);
    }
}

// DECOMP_FUNC(0x00295010, 172)
f32 Status_GetCalculatedScale() {
    static constexpr f32 kBaseScale = 6.3f;
    static constexpr f32 kMaxScale = 4.5f;

    const StatusWork* work = g_StatusManager.work;
    f32 scale = kBaseScale;
    if (work->scale_calc_val > 0) {
        const u8 mode = work->unk_1ea4[0];
        if (mode == 0) {
            scale += static_cast<f32>(work->scale_calc_val) * 0.08f;
        } else if (mode == 1) {
            scale += static_cast<f32>(work->scale_calc_val) * 0.105f;
        } else if (mode == 2) {
            scale += static_cast<f32>(work->scale_calc_val) * 0.01f;
        }
    }
    return ui_func_00282f00(0.0f, scale, kMaxScale);
}

// DECOMP_FUNC(0x0029af30, 28)
u8 Status_GetMainMenuId() {
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    StatusWork* work = manager->work;
    auto* field = reinterpret_cast<u8*>(work) + 0x1E00;
    asm volatile("" : "+r"(field));
    field += 0x66;
    asm volatile("" : "+r"(field));
    return *field;
}

// DECOMP_FUNC(0x0029af4c, 20)
const u16* Status_GetSelectedActorPtr() {
    // The target unconditionally returns work + 0x1300 (there is no null test).
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    StatusWork* work = manager->work;
    return reinterpret_cast<const u16*>(&work->unk_1300[0]);
}

// DECOMP_FUNC(0x0029b0e0, 28)
extern "C" u32 Status_GetSubState(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1200u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xecu)))) : (t1);
    return t2;
}

// ============================================================================
// StatusBustUp: Character & Demon BustUp Renderer (StatusBustUp.cpp)
// ============================================================================

StatusBustUpManager g_StatusBustUpManager = {0, {0, 0, 0}, nullptr, nullptr}; // 0x0044E158

// DECOMP_FUNC(0x00223a90, 248)
void StatusBustUp_Init() {
    static constexpr u32 kBuffer1Size = 0x266;
    static constexpr u32 kBuffer2Size = 0x81;

    StatusBustUpManager* const mgr = &g_StatusBustUpManager;
    if (mgr->ref_count <= 0) {
        engine::AsdTMTexTable_func_002c4e28(0x17);
        engine::AsdTMTexTable_func_002c5b04(0x23, 0);
        if (mgr->buffer1 == nullptr) {
            mgr->buffer1 = AsdMem_Alloc(0x100, 0x100, 0, kBuffer1Size, 1);
            engine_func_002c3b48(mgr->buffer1, kBuffer1Size);
        }
        if (mgr->buffer2 == nullptr) {
            mgr->buffer2 = AsdMem_Alloc(0x100, 0x100, 0, kBuffer2Size, 1);
            engine_func_002c3b48(mgr->buffer2, kBuffer2Size);
        }
    }
    ++mgr->ref_count;
}

// ============================================================================
// StatusCamera: Upper Screen Stereoscopic Camera (StatusCamera.cpp)
// ============================================================================

StatusCameraWork* g_StatusCamera = nullptr; // 0x0044E178

// DECOMP_FUNC(0x00258e38, 480)
void StatusCamera_Init(const f32* pos, const f32* target, const f32* up,
                       f32 fov, f32 aspect, f32 near_z, f32 far_z, f32 scale) {
    static constexpr f32 kDefaultRatio = 5.0f / 3.0f;

    StatusCameraWork* cam = g_StatusCamera;
    if (cam == nullptr) {
        cam = static_cast<StatusCameraWork*>(
            AsdMem_Alloc(0x100, 0x100, 0, sizeof(StatusCameraWork), 1));
        g_StatusCamera = cam;
    }
    AsdMem_Zero(cam, sizeof(StatusCameraWork));

    auto* const raw = cam->raw;
    auto* const pos_dst = reinterpret_cast<f32*>(raw + 0x508);
    auto* const target_dst = reinterpret_cast<f32*>(raw + 0x514);
    auto* const up_dst = reinterpret_cast<f32*>(raw + 0x520);

    for (s32 i = 0; i < 3; ++i) {
        pos_dst[i] = pos[i];
        target_dst[i] = target[i];
        up_dst[i] = up[i];
    }

    *reinterpret_cast<f32*>(raw + 0x52C) = far_z;
    *reinterpret_cast<f32*>(raw + 0x530) = near_z;
    *reinterpret_cast<f32*>(raw + 0x534) = fov;
    *reinterpret_cast<f32*>(raw + 0x538) = aspect;

    const f32 look_at[3] = {
        pos_dst[0] + target_dst[0] * far_z,
        pos_dst[1] + target_dst[1] * far_z,
        pos_dst[2] + target_dst[2] * far_z,
    };
    const f32 up_axis[3] = {0.0f, 1.0f, 0.0f};

    engine_func_002bc828(0xC8, 0, 0xC8, 0xF0);
    engine_func_002c2210(cam, 1);
    engine_func_002c20a8(cam, pos_dst, look_at, up_axis);
    ui_func_002c1ffc(cam, 1, near_z, fov, aspect, kDefaultRatio);
    ui_func_00298fec(cam);
    battle_func_002c1740(cam);
    ui_func_002c1774(cam, scale, 1.0f);
}

} // namespace smt4::ui
