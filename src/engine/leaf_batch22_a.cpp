#include <stdarg.h>
#include "types.h"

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

extern "C" u32 __h18_call_00160e90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00160e90"); // 0x00160e90
extern "C" u32 __h18_call_00164c08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00164c08"); // 0x00164c08
extern "C" u32 __h18_call_00168980(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00168980"); // 0x00168980


extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8


extern "C" u32 __h18_call_002a8190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8190"); // 0x002a8190
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48


extern "C" u32 __h18_call_001244b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001244b8"); // 0x001244b8
extern "C" u32 __h18_call_0013912c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013912c"); // 0x0013912c
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60



extern "C" u32 __h18_call_001238f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001238f8"); // 0x001238f8
extern "C" u32 __h18_call_001272d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_001272d4"); // 0x001272d4
extern "C" u32 __h18_call_00129cd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00129cd0"); // 0x00129cd0
extern "C" u32 __h18_call_0013adac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013adac"); // 0x0013adac
extern "C" u32 __h18_call_001467ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001467ec"); // 0x001467ec
extern "C" u32 __h18_call_00146830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146830"); // 0x00146830
extern "C" u32 __h18_call_001468b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001468b0"); // 0x001468b0
extern "C" u32 __h18_call_00146920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146920"); // 0x00146920
extern "C" u32 __h18_call_0014f514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f514"); // 0x0014f514
extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_00159028(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00159028"); // 0x00159028
extern "C" u32 __h18_call_00159370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00159370"); // 0x00159370
extern "C" u32 __h18_call_0015d91c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d91c"); // 0x0015d91c
extern "C" u32 __h18_call_0015e2e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e2e4"); // 0x0015e2e4
extern "C" u32 __h18_call_0026959c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0026959c"); // 0x0026959c
extern "C" u32 __h18_call_002a22f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a22f8"); // 0x002a22f8
extern "C" u32 __h18_call_002a6d28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d28"); // 0x002a6d28
extern "C" u32 __h18_call_002a6d58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d58"); // 0x002a6d58
extern "C" u32 __h18_call_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b48dc"); // 0x002b48dc
extern "C" u32 __h18_call_002bd620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bd620"); // 0x002bd620
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c3a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a44"); // 0x002c3a44
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c7420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c7420"); // 0x002c7420
extern "C" u32 __h18_call_002ee6a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("2dEventTex_func_002ee6a0"); // 0x002ee6a0
extern "C" u32 __h18_call_0033574c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033574c"); // 0x0033574c
extern "C" u32 __h18_call_003ba944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ba944"); // 0x003ba944
extern "C" u32 __h18_call_003c0aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c0aa8"); // 0x003c0aa8
extern "C" u32 __h18_call_003c6714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Btl_DemonNegotiationCalc"); // 0x003c6714
extern "C" u32 __h18_call_003c7a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c7a94"); // 0x003c7a94
extern "C" u32 __h18_call_003c83f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c83f0"); // 0x003c83f0


extern "C" u32 camp_func_002a0640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0640
extern "C" u32 func_00128e64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128e64
extern "C" u32 func_0015e808(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015e808
extern "C" u32 func_0015f00c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015f00c


extern "C" u32 engine_func_00141924(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00141924
extern "C" u32 engine_func_0025c07c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025c07c
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 func_00139c9c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00139c9c
extern "C" u32 func_001524ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001524ec
extern "C" u32 script_vm_func_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7aa0
extern "C" u32 ui_func_00220394(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00220394
extern "C" u32 ui_func_002acd38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002acd38
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Batch 22 A: fixed-width instruction encodings preserve original bytes and Thumb state.
// Bounded post-return literal/padding bytes are emitted as data.

// DECOMP_FUNC(0x001174e4, 32)
extern "C" u32 ui_func_001174e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x464ad8u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0011d0b4, 32)
extern "C" u32 func_0011d0b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e380u + 0x18u)));
    u32 t1 = (t0 & 0x7u);
    u32 t2 = (t1 == 0x6u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x6u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00121f20, 32)
extern "C" u32 engine_func_00121f20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00141924(a1, a1, a2, a3);
    u32 t1 = (0x4u + (t0 << 0x2u));
    u32 t2 = (t1 + 0x3u);
    u32 t3 = (t2 & ~(0x3u));
    return t3;
}

// DECOMP_FUNC(0x0015c434, 32)
extern "C" u32 __h18_lift_0015c434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c434");
extern "C" u32 __h18_lift_0015c434(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015c450; }
    r3 = r2;
    r2 = r1;
    r1 = 0x0u;
    return __h18_call_0015d91c(r0, r1, r2, r3);
L_0015c450:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0019da44, 32)
extern "C" u32 __h18_lift_0019da44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0019da44");
extern "C" u32 __h18_lift_0019da44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = 0x434260u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019da5c; }
    return __h18_call_0033574c(r0, r1, r2, r3);
L_0019da5c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a1538, 32)
extern "C" u32 __h18_lift_001a1538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a1538");
extern "C" u32 __h18_lift_001a1538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r0 + 0x30u), r1); }
    _cfg_wr8((r0 + 0x31u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001adc78, 32)
extern "C" u32 camp_func_001adc78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x47cu)));
    u32 t1 = camp_func_002a0640(t0, 0x0u, 0x3cu, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x001b41e0, 32)
extern "C" u32 __h18_lift_001b41e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001b41e0");
extern "C" u32 __h18_lift_001b41e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447600u;
    r1 = 0x3u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c35b8, 32)
extern "C" u32 __h18_lift_001c35b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c35b8");
extern "C" u32 __h18_lift_001c35b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcb0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x660u));
    r0 = _cfg_rd32((r0 + 0x658u));
    r0 = (r1) - (r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c87b8, 32)
extern "C" u32 func_001c87b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e140u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t2 = (t1 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t0 + 0x10u)))) : (t0);
    u32 t3 = (t1 == 0x0u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x001dc86c, 32)
extern "C" u32 __h18_lift_001dc86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001dc86c");
extern "C" u32 __h18_lift_001dc86c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = ((r0) & 0xFFFFu); }
    if (!Z && (N == V)) { r0 = __h18_call_001244b8(r0, r1, r2, r3); }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dd158, 32)
extern "C" u32 script_vm_func_001dd158(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43dcb0u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + (a0 << 0x3u))) : (a0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0xau)))) : (t1);
    u32 t3 = (t0 == 0x0u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x001dd7e8, 32)
extern "C" u32 __h18_lift_001dd7e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dd7e8");
extern "C" u32 __h18_lift_001dd7e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e140u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dd800; }
    r0 = (r0) + (0x34u);
    return __h18_call_002bef7c(r0, r1, r2, r3);
L_001dd800:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dd808, 32)
extern "C" u32 __h18_lift_001dd808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dd808");
extern "C" u32 __h18_lift_001dd808(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e140u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dd820; }
    r0 = (r0) + (0x34u);
    return __h18_call_002bef70(r0, r1, r2, r3);
L_001dd820:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dfb40, 32)
extern "C" u32 __h18_lift_001dfb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001dfb40");
extern "C" u32 __h18_lift_001dfb40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e255c, 32)
extern "C" u32 script_vm_func_001e255c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4474d8u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x14u)));
    u32 t2 = (t1 == 0x1u) ? (0x2u) : (t1);
    if (t1 == 0x1u) { *reinterpret_cast<u16*>((t0 + 0x14u)) = static_cast<u16>(t2); }
    return t0;
}

// DECOMP_FUNC(0x001e38a0, 32)
extern "C" u32 script_vm_func_001e38a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_0025c07c(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e70u));
    *reinterpret_cast<u32*>((t1 + 0x6d4u)) = static_cast<u32>(t0);
    return t0;
}

// DECOMP_FUNC(0x001e444c, 32)
extern "C" u32 __h18_lift_001e444c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e444c");
extern "C" u32 __h18_lift_001e444c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cda0u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e4464; }
    return __h18_call_00152af8(r0, r1, r2, r3);
L_001e4464:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001eb740, 32)
extern "C" u32 __h18_lift_001eb740(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001eb740");
extern "C" u32 __h18_lift_001eb740(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43da28u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ed2c4, 32)
extern "C" u32 __h18_lift_001ed2c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ed2c4");
extern "C" u32 __h18_lift_001ed2c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43ded0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_002ee6a0(r0, r1, r2, r3); }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ee97c, 32)
extern "C" u32 camp_func_001ee97c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd90u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x8u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x8u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x001f5db4, 32)
extern "C" u32 __h18_lift_001f5db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001f5db4");
extern "C" u32 __h18_lift_001f5db4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x218u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001f5dd0; }
    r2 = 0x1u;
    r1 = 0x2u;
    r0 = (r0) + (0x1c4u);
    return __h18_call_002bdac0(r0, r1, r2, r3);
L_001f5dd0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00100b64, 36)
extern "C" s32 crt_func_00100b64(char* dst, const char* fmt, va_list ap) {
    struct OutCtx { char* ptr; };
    OutCtx ctx = { dst };
    using Vfn = s32 (*)(const char*, OutCtx*, va_list, u32);
    using FlushFn = void (*)(u32, OutCtx*);
    // 0x002c6a2e & 0x002c6a1a are Thumb helpers; set bit 0.
    s32 n = reinterpret_cast<Vfn>(0x002c6a2fu)(fmt, &ctx, ap, 0x002c6a1bu);
    reinterpret_cast<FlushFn>(0x002c6a1bu)(0u, &ctx);
    return n;
}

// DECOMP_FUNC(0x001384f8, 36)
extern "C" u32 __h18_lift_001384f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001384f8");
extern "C" u32 __h18_lift_001384f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x464af0u;
    r1 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x2u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00144f98, 36)
extern "C" u32 __h18_lift_00144f98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00144f98");
extern "C" u32 __h18_lift_00144f98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4729b8u;
    r3 = _cfg_rd8(r2);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd8((r2 + 0x1u)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (!Z) { { u32 _a = (r2 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); } }
    if (Z) { goto L_00144fb4; }
L_00144fb4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00150db8, 36)
extern "C" u32 ui_func_00150db8(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x4218e0u);
    *reinterpret_cast<u16*>((0x208u + a0)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x20au)) = static_cast<u8>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x001a1558, 36)
extern "C" u32 __h18_lift_001a1558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a1558");
extern "C" u32 __h18_lift_001a1558(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44d198u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0xf0u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a157c, 36)
extern "C" u32 __h18_lift_001a157c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001a157c");
extern "C" u32 __h18_lift_001a157c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd08u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x344u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001b4b74, 36)
extern "C" u32 __h18_lift_001b4b74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001b4b74");
extern "C" u32 __h18_lift_001b4b74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cfd0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001b4b90; }
    return __h18_call_003ba944(r0, r1, r2, r3);
L_001b4b90:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001eb348, 36)
extern "C" u32 ui_func_001eb348(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00220394(0x1eb360u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0012a62c, 40)
extern "C" u32 __h18_lift_0012a62c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012a62c");
extern "C" u32 __h18_lift_0012a62c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e360u;
    r1 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0012a64c; }
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x1u), r1);
    return __h18_call_0013adac(r0, r1, r2, r3);
L_0012a64c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00141940, 40)
extern "C" u32 __h18_lift_00141940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141940");
extern "C" u32 __h18_lift_00141940(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = __h18_call_002a6d58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141964; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002a6d28(r0, r1, r2, r3);
L_00141964:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00149a1c, 40)
extern "C" u32 __h18_lift_00149a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00149a1c");
extern "C" u32 __h18_lift_00149a1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4e9dc8u;
    r1 = 0x0u;
L_00149a24:;
    r0 = 0x0u;
    r3 = (r2) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V);
    _cfg_wr32(r3, r0);
    if (N != V) { goto L_00149a24; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015ef0c, 40)
extern "C" u32 func_0015ef0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = (t0 & 0xffu);
    u32 t2 = func_0015f00c(0x4e6f64u, t1, a2, a3);
    *reinterpret_cast<u8*>((a0 + 0xcu)) = static_cast<u8>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x0017fa54, 40)
extern "C" u32 engine_func_0017fa54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43da90u));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x18u)));
    u32 t2 = (t1 == 0x30u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x30u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x001a9948, 40)
extern "C" u32 engine_func_001a9948(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x434278u + 0x4u)));
    if (t0 == 0x0u) return t0;
    u32 t1 = engine_func_002c4360(t0, a1, a2, a3);
    *reinterpret_cast<u32*>((0x434278u + 0x4u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x001ab7c0, 40)
extern "C" u32 engine_func_001ab7c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_002c0ac8(t0, 0u, 0u, 0u);
    u32 t2 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t2, 4);
    *reinterpret_cast<f32*>((t1 + 0x24u)) = f0;
    *reinterpret_cast<f32*>((t1 + 0x28u)) = f0;
    return 0x1u;
}

// DECOMP_FUNC(0x001ab8d8, 40)
extern "C" u32 script_vm_func_001ab8d8() {
    return *reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(0x43e128u) + 0xcu);
}

// DECOMP_FUNC(0x001b71b8, 40)
extern "C" u32 __h18_lift_001b71b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001b71b8");
extern "C" u32 __h18_lift_001b71b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r0 = 0x439b58u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b71d8; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_003c0aa8(r0, r1, r2, r3);
L_001b71d8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ca620, 40)
extern "C" u32 engine_func_001ca620(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43df28u));
    if (t0 == 0x0u) return 0x0u;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xcu)));
    u32 t2 = (t1 == 0x3u) ? (0x1u) : (0x0u);
    return t2;
}

// DECOMP_FUNC(0x001d2e24, 40)
extern "C" u32 __h18_lift_001d2e24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d2e24");
extern "C" u32 __h18_lift_001d2e24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4474d8u;
    r12 = 0x0u;
    r3 = 0x1u;
    r2 = _cfg_rd32(r2);
    _cfg_wr16((r2 + 0x8u), r12);
    _cfg_wr16((r2 + 0x4u), r0);
    _cfg_wr16((r2 + 0x6u), r1);
    _cfg_wr8((r2 + 0xau), r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e5d5c, 40)
extern "C" u32 engine_func_001e5d5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    if (t0 == 0x0u) return t0;
    u32 t1 = engine_func_002c4360(t0, a1, a2, a3);
    *reinterpret_cast<u32*>(0x447a78u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x001eb760, 40)
extern "C" u32 __h18_lift_001eb760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001eb760");
extern "C" u32 __h18_lift_001eb760(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43da28u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x560u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ebcfc, 40)
extern "C" u32 camp_func_001ebcfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daa8u));
    if (t0 == 0x0u) return 0x0u;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xd28u)));
    u32 t2 = (t1 == 0xfu) ? (0x1u) : (0x0u);
    return t2;
}

// DECOMP_FUNC(0x0011ba54, 44)
extern "C" u32 __h18_lift_0011ba54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011ba54");
extern "C" u32 __h18_lift_0011ba54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44e650u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32((r1 + 0x10u), r0);
    _cfg_wr32(sp, r0);
    r1 = 0x40201c8u;
    r0 = sp;
    r0 = __h18_call_001272d4(r0, r1, r2, r3);
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d020, 44)
extern "C" u32 __h18_lift_0011d020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d020");
extern "C" u32 __h18_lift_0011d020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    r0 = 0x471a70u;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011d040; }
    r0 = 0x471a84u;
    r1 = 0x0u;
    return __h18_call_00129cd0(r0, r1, r2, r3);
L_0011d040:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00130de4, 44)
extern "C" u32 __h18_lift_00130de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00130de4");
extern "C" u32 __h18_lift_00130de4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r4 = 0x0u;
L_00130df0:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bd620(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00130df0; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001311ac, 44)
extern "C" u32 __h18_lift_001311ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001311ac");
extern "C" u32 __h18_lift_001311ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4ea494u;
    r0 = 0x0u;
    r1 = (~(0x0u));
L_001311b8:;
    r3 = (r2) + ((r0 << 1u));
    r0 = (r0) + (0x2u);
    _cfg_wr16(r3, r1);
    _cfg_wr16((r3 + 0x2u), r1);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N != V) { goto L_001311b8; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00139bac, 44)
extern "C" u32 __h18_lift_00139bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139bac");
extern "C" u32 __h18_lift_00139bac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44e458u;
    r1 = r0;
    r0 = 0xc8a0a7f8u;
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139bcc; }
    r0 = r2;
    return __h18_call_00146830(r0, r1, r2, r3);
L_00139bcc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00139bd8, 44)
extern "C" u32 __h18_lift_00139bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139bd8");
extern "C" u32 __h18_lift_00139bd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44e458u;
    r1 = r0;
    r0 = 0xc8a0a7f8u;
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139bf8; }
    r0 = r2;
    return __h18_call_001468b0(r0, r1, r2, r3);
L_00139bf8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013c030, 44)
extern "C" void engine_func_0013c030(u32 a0, u32 a1, u32 a2, const char* fmt, ...) {
    using Vfn = void (*)(u32, u32, const char*, va_list);
    const u32 max_len = a2 + 1u;
    if (a1 > max_len) {
        a1 = max_len;
    }
    va_list ap;
    va_start(ap, fmt);
    // 0x002b2574 is a Thumb function; set bit 0 for interworking blx.
    reinterpret_cast<Vfn>(0x002b2575u)(a0, a1, fmt, ap);
    va_end(ap);
}

// DECOMP_FUNC(0x0014672c, 44)
extern "C" u32 __h18_lift_0014672c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014672c");
extern "C" u32 __h18_lift_0014672c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44e458u;
    r1 = r0;
    r0 = 0xc8a0a7f8u;
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014674c; }
    r0 = r2;
    return __h18_call_0014f514(r0, r1, r2, r3);
L_0014674c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00150ea0, 44)
extern "C" u32 __h18_lift_00150ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00150ea0");
extern "C" u32 __h18_lift_00150ea0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x473548u;
    r3 = 0x19660du;
    r2 = 0x3c6ef35fu;
    r0 = _cfg_rd32(r1);
    r2 = r2 + (r0 * r3);
    _cfg_wr32(r1, r2);
    r0 = (r2 >> 16u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00156c88, 44)
extern "C" u32 __h18_lift_00156c88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156c88");
extern "C" u32 __h18_lift_00156c88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0xc4u));
    r0 = (r0 + 0xc4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a22f8(r0, r1, r2, r3); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d85c, 44)
extern "C" u32 __h18_lift_0015d85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d85c");
extern "C" u32 __h18_lift_0015d85c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_0015e2e4(r0, r1, r2, r3); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015e010, 44)
extern "C" u32 func_0015e010(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0015e808(0x4e6f64u, a1, a2, a3);
    if (static_cast<s32>(t0) < static_cast<s32>(0x0u)) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x30u)));
    u32 t2 = (t0 + t1);
    *reinterpret_cast<u32*>((a0 + 0x30u)) = static_cast<u32>(t2);
    return t2;
}

// DECOMP_FUNC(0x0018ab7c, 44)
extern "C" u32 engine_func_0018ab7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4474d8u));
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u16*>((t0 + 0x4u)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u16*>((t0 + 0x6u)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u16*>((t0 + 0x8u)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x10u)) = static_cast<u32>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x001a839c, 44)
extern "C" u32 __h18_lift_001a839c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001a839c");
extern "C" u32 __h18_lift_001a839c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x4u));
    r2 = 0x464110u;
    r1 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a83c0; }
    r0 = _cfg_rd32((r0 + 0x8u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001a83c0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e1900, 44)
extern "C" u32 __h18_lift_001e1900(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001e1900");
extern "C" u32 __h18_lift_001e1900(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd16((r0 + 0x4u));
    r3 = 0x464110u;
    r2 = (r2) + ((r2 << 4u));
    r2 = (r3) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x30u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e1924; }
    r0 = _cfg_rd32((r0 + 0x8u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001e1924:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e3874, 44)
extern "C" u32 __h18_lift_001e3874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e3874");
extern "C" u32 __h18_lift_001e3874(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x447e70u;
    r12 = 0xau;
    r3 = 0x0u;
    r2 = _cfg_rd32(r2);
    _cfg_wr16((r2 + 0x8u), r12);
    _cfg_wr16((r2 + 0xau), r3);
    _cfg_wr16((r2 + 0x4u), r0);
    _cfg_wr16((r2 + 0x6u), r1);
    _cfg_wr32((r2 + 0x10u), r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f71dc, 44)
extern "C" u32 __h18_lift_001f71dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001f71dc");
extern "C" u32 __h18_lift_001f71dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd16((r0 + 0x4u));
    r3 = 0x464110u;
    r2 = (r2) + ((r2 << 4u));
    r2 = (r3) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x24u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f7200; }
    r0 = _cfg_rd32((r0 + 0x8u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001f7200:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f8cd8, 44)
extern "C" u32 engine_func_001f8cd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = (t0 + 0xc00u);
    u32 t2 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t2, 4);
    *reinterpret_cast<u32*>((t0 + 0xdc0u)) = static_cast<u32>(0x1u);
    *reinterpret_cast<f32*>((t1 + 0x1c4u)) = f0;
    *reinterpret_cast<u8*>((t0 + 0xdc8u)) = static_cast<u8>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x0010fb6c, 48)
extern "C" u32 func_0010fb6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((0x44e458u + 0x1u)));
    if (t0 == 0x0u) return 0x0u;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e458u + 0x8u)));
    u32 t2 = func_00139c9c(t1, t0, a2, a3);
    *reinterpret_cast<u8*>((0x44e458u + 0x1u)) = static_cast<u8>(0x0u);
    return t2;
}

// DECOMP_FUNC(0x0010fe28, 48)
extern "C" u32 __h18_lift_0010fe28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010fe28");
extern "C" u32 __h18_lift_0010fe28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x210000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x4719e8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011b388, 48)
extern "C" u32 engine_func_0011b388(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((a0 + 0x4u)) = static_cast<u8>(a1);
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x14u)) = static_cast<u32>(0x0u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464cb8u + (a1 << 0x2u))));
    *reinterpret_cast<u32*>((a0 + 0x1cu)) = static_cast<u32>(t0);
    return a0;
}

// DECOMP_FUNC(0x0011ba80, 48)
extern "C" u32 __h18_lift_0011ba80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011ba80");
extern "C" u32 __h18_lift_0011ba80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_get_tls();
    r2 = 0x8620040u;
    _cfg_wr32((r4 + 0x80u), r2);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d778, 48)
extern "C" u32 __h18_lift_0011d778(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d778");
extern "C" u32 __h18_lift_0011d778(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x2b0000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001244b8, 48)
extern "C" u32 __h18_lift_001244b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001244b8");
extern "C" u32 __h18_lift_001244b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e2a8u;
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C) { goto L_001244e0; }
    r1 = (r1) - (r0);
    _cfg_wr16(r2, r1);
    r1 = r0;
    r0 = r2;
    return __h18_call_0013912c(r0, r1, r2, r3);
L_001244e0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128bcc, 48)
extern "C" u32 __h18_lift_00128bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128bcc");
extern "C" u32 __h18_lift_00128bcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x110000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x472ab0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128bfc, 48)
extern "C" u32 __h18_lift_00128bfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128bfc");
extern "C" u32 __h18_lift_00128bfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_get_tls();
    r0 = 0x120000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x472ab0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013bff4, 48)
extern "C" u32 __h18_lift_0013bff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013bff4");
extern "C" u32 __h18_lift_0013bff4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x406u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002a8190(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = 0xc8a0cffcu; }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0013c018; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002bce48(r0, r1, r2, r3);
L_0013c018:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014bfdc, 48)
extern "C" u32 func_0014bfdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x421724u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x14u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x1cu)) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x0014e604, 48)
extern "C" u32 ui_func_0014e604(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_001524ec(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00152d7c, 48)
extern "C" u32 __h18_lift_00152d7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152d7c");
extern "C" u32 __h18_lift_00152d7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x465120u;
    r2 = (r1) + (0x0u);
    r3 = _cfg_rd16((r1 + 0x2u));
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r3 = (r3) + (0x1u);
    if (Z) { r12 = _cfg_rd16((r2 + 0x38u)); }
    if (Z) { _cfg_wr16(r1, r12); }
    _cfg_wr16((r1 + 0x2u), r3);
    _cfg_wr16((r2 + 0x38u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015459c, 48)
extern "C" u32 ui_func_0015459c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4652a0u));
    u32 t1 = ui_func_002acd38(t0, 0x471c58u, 0x170u, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4652a0u));
    u32 t3 = (t2 + 0x170u);
    *reinterpret_cast<u32*>(0x4652a0u) = static_cast<u32>(t3);
    return t3;
}

// DECOMP_FUNC(0x00155a08, 48)
extern "C" u32 __h18_lift_00155a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155a08");
extern "C" u32 __h18_lift_00155a08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r6);
    _cfg_wr32(sp + 4u, r7);
    _cfg_wr32(sp + 8u, r11);
    _cfg_wr32(sp + 12u, lr);
    r11 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    { u32 _b = r1;
    r3 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    r5 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r12 = (r1) & ~((r0 << 1u)); _cfg_logic_f(r12, N, Z);
    if (N) { r12 = (r4) & ~((r3 << 1u)); _cfg_logic_f(r12, N, Z); }
    if (!N) { goto L_00155a30; }
    r0 = __h18_call_00159028(r0, r1, r2, r3);
    r0 = __h18_call_00159370(r0, r1, r2, r3);
L_00155a30:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r11 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001634cc, 48)
extern "C" u32 __h18_lift_001634cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001634cc");
extern "C" u32 __h18_lift_001634cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 36u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, lr);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = (0x1634e0u) - (0x3000u);
    r3 = (r3) - (0x204u);
    r4 = (0x1634e8u) - (0x1400u);
    r4 = (r4) - (0x398u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r3 = r4; }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = __h18_call_00160e90(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00167244, 48)
extern "C" u32 __h18_lift_00167244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00167244");
extern "C" u32 __h18_lift_00167244(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 36u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, lr);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = (0x167258u) - (0x3000u);
    r3 = (r3) - (0x204u);
    r4 = (0x167260u) - (0x1400u);
    r4 = (r4) - (0x398u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r3 = r4; }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = __h18_call_00164c08(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016afbc, 48)
extern "C" u32 __h18_lift_0016afbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016afbc");
extern "C" u32 __h18_lift_0016afbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 36u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, lr);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = (0x16afd0u) - (0x3000u);
    r3 = (r3) - (0x204u);
    r4 = (0x16afd8u) - (0x1400u);
    r4 = (r4) - (0x398u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r3 = r4; }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = __h18_call_00168980(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ab830, 48)
extern "C" u32 engine_func_001ab830(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_002c0ac8(t0, 0u, 0u, 0u);
    if (t1 != 0x0u) {
        u32 t2 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t2, 4);
        *reinterpret_cast<f32*>((t1 + 0xcu)) = f0;
        *reinterpret_cast<f32*>((t1 + 0x10u)) = f0;
    }
    return 0x1u;
}

// DECOMP_FUNC(0x001d2320, 48)
extern "C" u32 __h18_lift_001d2320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001d2320");
extern "C" u32 __h18_lift_001d2320(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d2348; }
    r0 = __h18_call_0026959c(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = 0x3f800000u;
    return __h18_call_002c7420(r0, r1, r2, r3);
L_001d2348:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001d371c, 48)
extern "C" u32 script_vm_func_001d371c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cda0u));
    u32 t1 = (t0 + 0x10u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x2cu)));
    if (t2 == 0x0u) return t2;
    u32 t3 = script_vm_func_002a7aa0(t2, a1, a2, a3);
    *reinterpret_cast<u32*>((t1 + 0x1cu)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x001fa68c, 48)
extern "C" u32 script_vm_func_001fa68c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xbd0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    u32 t4 = script_vm_func_002a7aa0(t3, a1, a2, a3);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0010f9bc, 52)
extern "C" u32 __h18_lift_0010f9bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f9bc");
extern "C" u32 __h18_lift_0010f9bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r1;
    r1 = 0x471b54u;
    r3 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f9e4; }
    r3 = 0x1u;
    _cfg_wr8(r1, r3);
    r1 = r0;
    r0 = 0x4e6ef0u;
    return __h18_call_001238f8(r0, r1, r2, r3);
L_0010f9e4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011311c, 52)
extern "C" u32 __h18_lift_0011311c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0011311c");
extern "C" u32 __h18_lift_0011311c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4c6290u;
    (void)_cfg_sub_f(r0, 0x400u, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x15cu), r1); }
    if (Z) { goto L_00113148; }
    r0 = (r0) - (0x400u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x160u), r1); }
    if (Z) { goto L_00113148; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x15cu), r1); }
    if (Z) { _cfg_wr32((r2 + 0x160u), r1); }
L_00113148:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011cc00, 52)
extern "C" u32 func_0011cc00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>(a0));
    if (t0 == 0x0u) return t0;
    u32 t1 = func_00128e64(0x4ead10u, a1, a2, a3);
    u32 t2 = (~(0x0u));
    *reinterpret_cast<u32*>((a0 + 0x4cu)) = static_cast<u32>(t2);
    *reinterpret_cast<u8*>(a0) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00131420, 52)
extern "C" u32 ui_func_00131420(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x421ce4u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u16*>((a0 + 0x14u)) = static_cast<u16>(0x0u);
    u32 t0 = (~(0x0u));
    *reinterpret_cast<u16*>((a0 + 0x16u)) = static_cast<u16>(t0);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x6u);
    return a0;
}

// DECOMP_FUNC(0x00139b30, 52)
extern "C" u32 __h18_lift_00139b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139b30");
extern "C" u32 __h18_lift_00139b30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r1;
    r1 = 0x44e458u;
    r12 = r0;
    r0 = 0xc8a0a7f8u;
    r3 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139b58; }
    r1 = r12;
    r0 = r3;
    return __h18_call_001467ec(r0, r1, r2, r3);
L_00139b58:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00139e30, 52)
extern "C" u32 __h18_lift_00139e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139e30");
extern "C" u32 __h18_lift_00139e30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r1;
    r1 = 0x44e458u;
    r12 = r0;
    r0 = 0xc8a0a7f8u;
    r3 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139e58; }
    r1 = r12;
    r0 = r3;
    return __h18_call_00146920(r0, r1, r2, r3);
L_00139e58:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014c988, 52)
extern "C" u32 __h18_lift_0014c988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014c988");
extern "C" u32 __h18_lift_0014c988(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x74u);
    r2 = 0x151a8cu;
    _cfg_wr16((sp + 0x28u), r1);
    r3 = 0x68u;
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((r0 + 0x434u));
    r0 = (r0 + 0x434u);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0x74u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00151d60, 52)
extern "C" u32 __h18_lift_00151d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00151d60");
extern "C" u32 __h18_lift_00151d60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x6801u;
    r2 = _cfg_rd16((r0 + 0x14u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { r1 = (r0) + (0x14u); }
    if (Z) { goto L_00151d84; }
    r2 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { r1 = (r0) + (0x20u); }
    if (!Z) { r1 = 0x0u; }
L_00151d84:;
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) + (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d828, 52)
extern "C" u32 __h18_lift_0015d828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d828");
extern "C" u32 __h18_lift_0015d828(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    r1 = 0x44e8e0u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x80000000u, N, Z, C, V);
    if (Z) { goto L_0015d84c; }
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_0015d854; }
    r1 = _cfg_rd32((r1 + 0x4u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0015d84c:;
    r1 = _cfg_rd32(r1);
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0015d854:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a0e70, 52)
extern "C" u32 __h18_lift_001a0e70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a0e70");
extern "C" u32 __h18_lift_001a0e70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x0u;
    sp = (sp) - (0x8u);
    r1 = r0;
    r12 = r4;
    r0 = 0x4c38d8u;
    r2 = 0x4u;
    r3 = r4;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002c3a44(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001b41ac, 52)
extern "C" u32 script_vm_func_001b41ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447600u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    if (t1 == 0x0u) return a0;
    u32 t2 = (a0 == 0x0u) ? (0x7u) : (a0);
    u32 t3 = (a0 != 0x0u) ? (0x8u) : (t2);
    *reinterpret_cast<u32*>((t0 + 0x4u)) = static_cast<u32>(t3);
    *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x001c2a14, 52)
extern "C" u32 __h18_lift_001c2a14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001c2a14");
extern "C" u32 __h18_lift_001c2a14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x0u;
    sp = (sp) - (0x8u);
    r1 = r0;
    r12 = r4;
    r0 = 0x4c3880u;
    r2 = 0x4u;
    r3 = r4;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002c3a44(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001d3ca4, 52)
extern "C" u32 __h18_lift_001d3ca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001d3ca4");
extern "C" u32 __h18_lift_001d3ca4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r2 = 0x434388u;
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001d3cd0; }
    r1 = r0;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r2;
    return __h18_call_003c6714(r0, r1, r2, r3);
L_001d3cd0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001d3cd8, 52)
extern "C" u32 __h18_lift_001d3cd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001d3cd8");
extern "C" u32 __h18_lift_001d3cd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r2 = 0x435d48u;
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001d3d04; }
    r1 = r0;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r2;
    return __h18_call_003c7a94(r0, r1, r2, r3);
L_001d3d04:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001d3d0c, 52)
extern "C" u32 __h18_lift_001d3d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001d3d0c");
extern "C" u32 __h18_lift_001d3d0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r2 = 0x4398d0u;
    r2 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001d3d38; }
    r1 = r0;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r2;
    return __h18_call_003c83f0(r0, r1, r2, r3);
L_001d3d38:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001db258, 52)
extern "C" u32 __h18_lift_001db258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001db258");
extern "C" u32 __h18_lift_001db258(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x432ce0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001db284; }
    r0 = _cfg_rd32(r4);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_001db284:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001db4b0, 52)
extern "C" u32 __h18_lift_001db4b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001db4b0");
extern "C" u32 __h18_lift_001db4b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001db4d8; }
    r2 = 0x4daca0u;
    r1 = (r1) + ((r1 << 2u));
    r1 = (r2) + ((r1 << 2u));
    r2 = _cfg_rd16s(r1);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N != V) { r0 = (r1) + ((r0 << 2u)); }
    if (N != V) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (N != V) { goto L_001db4dc; }
L_001db4d8:;
    r0 = 0x0u;
L_001db4dc:;
    return r0;
    return r0;
}
