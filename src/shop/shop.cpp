#include "shop/shop.h"
#include "ui/status_down.h"
#include "engine/asd_symbols.h"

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
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif


extern "C" u32 __h18_call_0025503c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025503c"); // 0x0025503c
extern "C" u32 __h18_call_00263e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263e60"); // 0x00263e60
extern "C" u32 __h18_call_0028757c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028757c"); // 0x0028757c
extern "C" u32 __h18_call_002a7b7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7b7c"); // 0x002a7b7c
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_003b8378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003b8378"); // 0x003b8378
extern "C" u32 __h18_call_003ba954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003ba954"); // 0x003ba954
extern "C" u32 __h18_call_003bb61c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bb61c"); // 0x003bb61c


namespace smt4::shop {

extern "C" {
    void engine_func_002c583c(s32);                                             // 0x002c583c
    void func_0021f1ec(void*);                                                  // 0x0021f1ec
    void func_001fe15c(void*);                                                  // 0x001fe15c
    void func_0021f204(void*);                                                  // 0x0021f204
    s32  battle_func_003a6528();                                                // 0x003a6528
    s32  engine_func_00343d28();                                                // 0x00343d28
    void engine_func_00343d80();                                                // 0x00343d80
    void camp_func_003a65e4(void*);                                             // 0x003a65e4
    void* AsdMemory_func_002c23f8(u32 size);                                    // 0x002c23f8
    void* engine_func_003a604c(u32 a0, s32 type, s32 flag, s32 mode);           // 0x003a604c
    void engine_func_003a0bb0(void*);                                           // 0x003a0bb0
    void script_vm_func_003a16c8(void*);                                        // 0x003a16c8
    void script_vm_func_003a3b30(void*);                                        // 0x003a3b30
    void* engine_func_00263e60(void*);                                          // 0x00263e60
    void engine_func_002b2520(void*);                                           // 0x002b2520
    void engine_func_003a6614(void*);                                           // 0x003a6614
    void ui_func_002be7fc(char* dst, const char* fmt, s32 a2, s32 a3,
                          s32 a4, s32 a5);                                      // 0x002be7fc
    void AsdSequence_func_002c59b8(s32 cmd, void* buf, u32 size);               // 0x002c59b8
    s32  engine_func_0028756c();                                                // 0x0028756c
    s32  engine_func_0028753c();                                                // 0x0028753c
    void ui_func_002a0678(s32 a0, s32 a1);                                      // 0x002a0678
    void script_vm_func_0029c650(s32 a0);                                       // 0x0029c650
}

ShopMainManager g_ShopMainManager = {nullptr};

// DECOMP_FUNC(0x001d3b10, 364)
void shopMain_Init(void* arg0, s32 arg1) {
    engine_func_002c583c(0);
    auto* const work = static_cast<ShopMainWork*>(
        ::AsdMem_Alloc(0x100, 0x100, 0, sizeof(ShopMainWork), 1));
    g_ShopMainManager.work = work;
    work->flag_05 = 0;
    work->flag_04 = 0;
    work->shop_type = 0;
    work->shop_data = nullptr;
    work->flag_14 = 0;
    work->flag_0c = 0;

    if (arg0 != nullptr && arg1 == 8) {
        const auto* const params = static_cast<const s32*>(arg0);
        work->shop_type = static_cast<u8>(params[0]);
        work->shop_mode = params[1];
    } else if (arg0 != nullptr && arg1 == 4) {
        work->shop_mode = *static_cast<const s32*>(arg0);
    } else {
        work->shop_mode = 1;
    }

    work->proc_task = ::AsdTask_CreateCalc(
        "ShopMainProc", 2, 0, 0,
        reinterpret_cast<void (*)(void*)>(shopMain_Proc),
        reinterpret_cast<void*>(func_0021f1ec),
        static_cast<u32>(reinterpret_cast<std::uintptr_t>(work)));

    const u32 mgr_word =
        static_cast<u32>(reinterpret_cast<std::uintptr_t>(g_ShopMainManager.work));
    ::AsdTask_CreateDraw(
        "ShopMainDrawUp", 0x65, 1, 0, func_001fe15c, 0, mgr_word, work->proc_task);
    ::AsdTask_CreateDraw(
        "ShopMainDrawUp", 0xCC, 1, 0, func_001fe15c, 0, mgr_word, work->proc_task);
    ::AsdTask_CreateDraw(
        "ShopMainDrawDown", 0xE7, 1, 0, func_0021f204, 0, mgr_word, work->proc_task);
}


// DECOMP_FUNC(0x001d9538, 908)
s32 shopMain_Proc(void* task_ctx) {
    (void)task_ctx;
    u8 stack_buf[0x20];
    ShopMainWork* const work = g_ShopMainManager.work;

    switch (work->flag_05) {
    case 0: {
        if (battle_func_003a6528() != 0 && engine_func_00343d28() == 0) {
            const s32 mode = work->shop_mode;
            if (mode != 6 && mode != 7 && mode != 9 &&
                mode != 10 && mode != 11 && mode != 12 &&
                mode != 0x69 && mode != 0x6E && mode != 0x6F &&
                mode != 0x70 && mode != 0x71) {
                work->flag_14 = 1;
                engine_func_00343d80();
                work->flag_05 = 3;
                return 0;
            }
        }
        camp_func_003a65e4(stack_buf);
        s32 mode = work->shop_mode;
        s32 flag = 0;
        if (mode >= 0x64) {
            flag = 1;
            mode -= 0x64;
        }
        if (work->shop_type == 0) {
            void* data = AsdMemory_func_002c23f8(0x15D6C);
            if (data != nullptr) {
                data = engine_func_003a604c(reinterpret_cast<u32>(data), 0, flag, mode);
            }
            work->shop_data = data;
        } else if (work->shop_type == 1) {
            void* data = AsdMemory_func_002c23f8(0x15D6C);
            if (data != nullptr) {
                data = engine_func_003a604c(reinterpret_cast<u32>(data), 1, flag, mode);
            }
            work->shop_data = data;
            *reinterpret_cast<u32*>(static_cast<u8*>(data) + 0x860) =
                *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(work) + 0x10);
        }
        engine_func_003a0bb0(work->shop_data);
        work->flag_05 = 1;
        return 0;
    }
    case 1:
        if (work != nullptr && work->shop_data != nullptr) {
            script_vm_func_003a16c8(work->shop_data);
            if ((*static_cast<const u32*>(work->shop_data) & 1) != 0) {
                work->flag_05 = 2;
            }
        }
        return 0;
    case 2:
        if (work->shop_data != nullptr) {
            script_vm_func_003a3b30(work->shop_data);
            if (work->shop_data != nullptr) {
                engine_func_002b2520(
                    static_cast<u8*>(engine_func_00263e60(
                        static_cast<u8*>(work->shop_data) + 0x828)) - 0x828);
            }
            engine_func_003a6614(stack_buf);
        }
        work->flag_05 = 3;
        return 0;
    case 3: {
        if (work->flag_14 != 0) {
            const s32 m = work->shop_mode;
            const s32 mode_val = (m >= 0x64) ? ((m == 0x6D) ? 2 : 4)
                                             : ((m == 8) ? 1 : 3);
            auto** const g_slot = reinterpret_cast<u8**>(0x0044DF80);
            u8* ptr = *g_slot;
            if (ptr == nullptr) {
                ptr = static_cast<u8*>(AsdMemory_func_002c23f8(8));
                if (ptr != nullptr) {
                    ptr[0] = 0;
                    *reinterpret_cast<u32*>(ptr + 4) = 0;
                }
                *g_slot = ptr;
            }
            *reinterpret_cast<s32*>(ptr + 4) = work->shop_mode;
            if (ptr == nullptr) {
                ptr = static_cast<u8*>(AsdMemory_func_002c23f8(8));
                if (ptr != nullptr) {
                    ptr[0] = 0;
                    *reinterpret_cast<u32*>(ptr + 4) = 0;
                }
                *g_slot = ptr;
            }
            ptr[0] = 1;
            ui_func_002be7fc(reinterpret_cast<char*>(stack_buf + 8),
                             "e%03d_%02d", 0x4B, mode_val, 0x4B, -1);
            AsdSequence_func_002c59b8(4, stack_buf, 0x20);
        } else if (engine_func_0028756c() != 0) {
            if (engine_func_0028753c() != 0) {
                const u32 val = *reinterpret_cast<const u32*>(0x0049F91C + 0x2FC) - 0xC8;
                *reinterpret_cast<u32*>(stack_buf) = val;
                AsdSequence_func_002c59b8(0x0E, stack_buf, 4);
            } else {
                AsdSequence_func_002c59b8(6, nullptr, 0);
            }
        } else {
            ui_func_002a0678(0, 1);
            ui_func_002a0678(1, 1);
            if (work->flag_0c == 0) {
                script_vm_func_0029c650(0x0F);
            }
        }
        return -1;
    }
    default:
        return 0;
    }
}

// DECOMP_FUNC(0x001fdf4c, 1132)
extern "C" u32 __h18_lift_001fdf4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shopMain_DrawUp");
extern "C" u32 __h18_lift_001fdf4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0xcu);
    r5 = 0x0u;
    r6 = 0x44cfd0u;
    r7 = 0x1u;
    r4 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd8((r4 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fdf90; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001fe018; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001fe038; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_001fe07c; }
    goto L_001fe078;
L_001fdf90:;
    r0 = 0xeb0u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001fdfdc; }
    _cfg_wr8(r0, r5);
    _cfg_wr8((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0x20u), r5);
    r0 = (r0 + 0x20u);
    r0 = (r0) + (0x1cu);
    r0 = __h18_call_0025503c(r0, r1, r2, r3);
    r0 = (r0) + (0x6u);
    /* nop/hint */
    r0 = __h18_call_0025503c(r0, r1, r2, r3);
    r0 = (r0) + (0x5au);
    /* nop/hint */
    r0 = __h18_call_0028757c(r0, r1, r2, r3);
    r2 = 0x4221d8u;
    _cfg_wr32((r0 + 0x74u), r2);
    r0 = (r0) - (0x9cu);
L_001fdfdc:;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = __h18_call_003b8378(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_0025503c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = sp;
    _cfg_wr16(sp, r0);
    r0 = _cfg_rd32((r6 + 0xcu));
    _cfg_wr16((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_003ba954(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x5u), r7);
    /* nop/hint */
    goto L_001fe078;
L_001fe018:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_003bb61c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8((r0 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr8((r4 + 0x5u), r0); }
    goto L_001fe078;
L_001fe038:;
    r0 = 0x3u;
    _cfg_wr8((r4 + 0x5u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr8((r4 + 0x4u), r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fe078; }
    r0 = __h18_call_002a7b7c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fe074; }
    r0 = (r0) + (0x110u);
    r0 = __h18_call_00263e60(r0, r1, r2, r3);
    r0 = (r0) - (0x110u);
    /* nop/hint */
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_001fe074:;
    _cfg_wr32((r4 + 0x8u), r5);
L_001fe078:;
    r0 = 0x0u;
L_001fe07c:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}


[[maybe_unused]] static void shopMain_DrawDown_Decompiled(void* task_ctx) {
    (void)task_ctx;
    // Lower touch screen inventory listbox, Buy/Sell/Appraise category tabs,
    // Macca balance display, and quantity selector.
}

extern "C" {
    u32  shop_draw_func_002c5f7c(s32 a0, s32 a1);                              // 0x002c5f7c
    void shop_draw_func_002c3ba8(void* ctx);                                   // 0x002c3ba8
    void shop_draw_func_002c1d3c(void* ctx, s32 mode);                         // 0x002c1d3c
    void shop_draw_func_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3,
                                 f32 s0, f32 s1, f32 s2, f32 s3, f32 s4);      // 0x002c0b1c
    void shop_draw_func_0025b988();                                            // 0x0025b988
    u8*  shop_draw_func_002bf6d0(s32 group, s32 id);                           // 0x002bf6d0
    s32  shop_draw_func_0024f7e8();                                            // 0x0024f7e8
    u8*  shop_draw_func_0024f7a8(s32 idx);                                     // 0x0024f7a8
    s32  shop_draw_func_002f46e4(s32 a0, s32 a1);                              // 0x002f46e4
    void shop_draw_func_002bf460(s32 a0, s32 group, s32 id, s32 x,
                                 s32 y, s32 mode);                             // 0x002bf460
    void shop_draw_func_00250b4c(s32 a0, s32 a1, s32 a2, void* out_buf);       // 0x00250b4c
    void shop_draw_func_002be77c(s32 a0, s32 a1, const void* text,
                                 f32 x, f32 y, f32 z, f32 sx, f32 sy);         // 0x002be77c
}

static inline void shop_push_gfx_state(u8* gfx_ctx, u32 state) {
    u8* stk = gfx_ctx + 0x124C;
    u32 count = *reinterpret_cast<u32*>(stk);
    u32 next = count + 1;
    u32 prev = *reinterpret_cast<u32*>(stk + 8 + count * 4);
    *reinterpret_cast<u32*>(stk) = next;
    *reinterpret_cast<u32*>(stk + 8 + next * 4) = state;
    if (stk[0x18] != 0 || prev != state) {
        auto apply = *reinterpret_cast<void (**)(u32)>(stk + 0x1C);
        apply(state);
        stk[0x18] = 0;
    }
}

static inline void shop_pop_gfx_state(u8* gfx_ctx) {
    u8* stk = gfx_ctx + 0x124C;
    u32 count = *reinterpret_cast<u32*>(stk);
    u32 prev = *reinterpret_cast<u32*>(stk + 8 + count * 4);
    u32 next = count - 1;
    *reinterpret_cast<u32*>(stk) = next;
    u32 state = *reinterpret_cast<u32*>(stk + 8 + next * 4);
    if (stk[0x18] != 0 || prev != state) {
        auto apply = *reinterpret_cast<void (**)(u32)>(stk + 0x1C);
        apply(state);
        stk[0x18] = 0;
    }
}

// Reconstructed from 0x0021ee14..0x0021f184 (884 B).
// Note: DECOMP_FUNC(0x0021ee14, 1416) also encompassed 6 tiny trailing
// task callbacks at 0x0021f1ac..0x0021f398 (referenced externally by addr).
// DECOMP_FUNC(0x0021ee14, 1416)
void shopMain_DrawDown(void* task_ctx) {
    (void)task_ctx;
    u8** const g_shop_mgr = reinterpret_cast<u8**>(0x00447A78u);
    u8** const g_gfx_ctx = reinterpret_cast<u8**>(0x0044EA00u);

    u8* mgr = *g_shop_mgr;
    if (*reinterpret_cast<u32*>(mgr + 0x30) != 0) {
        u32 p34 = *reinterpret_cast<u32*>(mgr + 0x34);
        u32 tok = shop_draw_func_002c5f7c(5, 1);
        shop_push_gfx_state(*g_gfx_ctx, tok);
        shop_draw_func_002c3ba8(*g_gfx_ctx);
        shop_draw_func_002c1d3c(*g_gfx_ctx, 0);
        shop_draw_func_002c0b1c(p34, p34, p34, p34,
                                0.0f, 0.0f, 400.0f, 240.0f, 0.0f);
        shop_draw_func_0025b988();
        shop_pop_gfx_state(*g_gfx_ctx);
    }

    mgr = *g_shop_mgr;
    u8* entry = shop_draw_func_002bf6d0(0x0E, 0x10B);
    u8* st = mgr + 0xCC00;
    f32 x_off = 0.0f;

    switch (*reinterpret_cast<s16*>(st + 0xB8)) {
    case 0:
        return;
    case 1: {
        s16 t = static_cast<s16>(*reinterpret_cast<s16*>(st + 0xBA) + 1);
        *reinterpret_cast<s16*>(st + 0xBA) = t;
        x_off = static_cast<f32>(t * 40) - 400.0f;
        if (t >= 10) {
            *reinterpret_cast<s16*>(st + 0xB8) = 2;
            *reinterpret_cast<s16*>(st + 0xBA) = 0;
        }
        break;
    }
    case 2:
        *reinterpret_cast<s16*>(st + 0xBA) =
            static_cast<s16>(*reinterpret_cast<s16*>(st + 0xBA) + 1);
        break;
    case 3: {
        s16 t = static_cast<s16>(*reinterpret_cast<s16*>(st + 0xBA) + 1);
        *reinterpret_cast<s16*>(st + 0xBA) = t;
        if (t >= 50) {
            x_off = -static_cast<f32>((t - 50) * 40);
        }
        if (t > 60) {
            *reinterpret_cast<s16*>(st + 0xB8) = 0;
            *reinterpret_cast<s16*>(st + 0xBA) = 0;
            return;
        }
        break;
    }
    default:
        break;
    }

    s32 count = shop_draw_func_0024f7e8();
    for (s32 i = 0; i < count; ++i) {
        s16 val = *reinterpret_cast<s16*>(shop_draw_func_0024f7a8(i) + 0x20);
        if (val == -1) {
            return;
        }
        if (val == *reinterpret_cast<s16*>(st + 0xBC)) {
            break;
        }
    }

    s16 key_bc = *reinterpret_cast<s16*>(st + 0xBC);
    s16 key_be = *reinterpret_cast<s16*>(st + 0xBE);
    if (key_bc != 0x18 && shop_draw_func_002f46e4(key_bc, key_be) == 0) {
        return;
    }

    u32 tok = shop_draw_func_002c5f7c(1, 0);
    shop_push_gfx_state(*g_gfx_ctx, tok);

    s32 x_int = static_cast<s32>(x_off);
    for (s32 id = 0x107; id <= 0x10A; ++id) {
        shop_draw_func_002bf460(2, 0x0E, id, x_int, 0, 11);
    }

    u8 local_buf[0x80];
    shop_draw_func_00250b4c(key_bc, key_be, 0, local_buf);
    s16 ex = *reinterpret_cast<s16*>(entry + 0x08);
    s16 ey = *reinterpret_cast<s16*>(entry + 0x0A);
    shop_draw_func_002be77c(3, -1, local_buf,
                            static_cast<f32>(ex) + x_off,
                            static_cast<f32>(ey),
                            0.0f, 1.0f, 1.0f);

    shop_pop_gfx_state(*g_gfx_ctx);
}

} // namespace smt4::shop
