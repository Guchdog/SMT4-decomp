#include "ui/debug_hud.h"
#include "ui/status_down.h"

#ifndef H18_CFG_HELPERS_H
#define H18_CFG_HELPERS_H
#include <cstdint>
static inline float _cfg_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
static inline u32 _cfg_u32(float f) { u32 v; __builtin_memcpy(&v, &f, 4); return v; }
static inline double _cfg_f64(u64 v) { double d; __builtin_memcpy(&d, &v, 8); return d; }
static inline u64 _cfg_u64(double d) { u64 v; __builtin_memcpy(&v, &d, 8); return v; }
static inline float _cfg_sqrtf(float x) {
    float r;
    
#if defined(__arm__)
    asm volatile("vsqrt.f32 %0, %1" : "=t"(r) : "t"(x));
#else
    r = _cfg_sqrtf(x);
#endif

    return r;
}
static inline u32 _cfg_get_tls(void) {
    u32 r;
    
#if defined(__arm__)
    asm volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(r));
#else
    r = reinterpret_cast<decltype(r)>(_cfg_get_tls());
#endif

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

extern "C" u32 __h18_call_002829f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002829f0"); // 0x002829f0
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10
extern "C" u32 __h18_call_00282944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282944"); // 0x00282944
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4

namespace smt4::ui {

// DECOMP_FUNC(0x001b1a90, 8352)

// Lifted from 0x001b1a90 (8352 B) via tools/h18_autolift_cfg.py (H18 v98-batch16).
// DECOMP_FUNC(0x001b1a90, 8352)
extern "C" u32 __h18_lift_001b1a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_DebugStatsRender");
extern "C" u32 __h18_lift_001b1a90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r6 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x6cu);
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_001b2458; }
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b2458; }
    r2 = _cfg_rd32((r6 + 0x24u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001b1ad8; }
    r0 = _cfg_rd32((r6 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r0); }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001b1ad8:;
    r0 = _cfg_rd32((r6 + 0x10u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { goto L_001b2458; }
    { u32 _b = r6;
    r2 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x4724c8u;
    r4 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b1b44; }
    r1 = (0x1b1b00u) + (0x2e0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r3 = 0xeu;
    r2 = 0x96u;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002829f0(r0, r1, r2, r3);
    r7 = (r9) + (0xcu);
    r2 = 0x5u;
    r0 = (r5) + (0x2u);
    r1 = (r4) + (0x2u);
    r3 = (sp) + (0x8u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = r0;
    r0 = _cfg_rd32((r9 + 0x10u));
    r4 = (r4) + (0x12u);
    r0 = (r0) + (0xau);
    _cfg_wr32((r9 + 0x10u), r0);
L_001b1b44:;
    r0 = _cfg_rd32((r6 + 0x18u));
    r2 = _cfg_rd32((r6 + 0x10u));
    r1 = 0x4u;
    r3 = (r0) + ((r0 << 2u));
    _cfg_logic_f((r2) & (0x4u), N, Z);
    r3 = (r1) + ((r3 << 1u));
    if (!Z) { goto L_001b1b70; }
    r2 = 0x96u;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002829f0(r0, r1, r2, r3);
L_001b1b70:;
    r0 = (r5) + (0x2u);
    r1 = (r4) + (0x2u);
    { u32 _a = (r9 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r6 + 0x10u));
    r4 = _cfg_rd32((r6 + 0x14u));
    r7 = 0x0u;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r6 + 0x18u)); }
    if (Z) { r8 = _cfg_rd32((r6 + 0xcu)); }
    if (!Z) { r8 = (r0) + (0x1u); }
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[20] = 0x0u; }
    if (!Z && (N == V)) { s[19] = 0x3f800000u; }
    if (Z || (N != V)) { goto L_001b2458; }
L_001b1bac:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r7, r8, N, Z, C, V);
    if (Z) { r5 = 0x4u; }
    if (!Z) { r5 = 0x0u; }
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = (r5) + (0x8u); }
    if (Z) { goto L_001b1bd0; }
    (void)_cfg_add_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0x2u; }
L_001b1bd0:;
    _cfg_wr32((r9 + 0x14u), r5);
    s[0] = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd8((r4 + 0x4u));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    r1 = s[1];
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[0] = s[19]; }
    (void)_cfg_sub_f(r2, 0x3fu, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_001b2464; case 1u: goto L_001b1d00; case 2u: goto L_001b1d2c; case 3u: goto L_001b1d58; case 4u: goto L_001b1d84; case 5u: goto L_001b1db0; case 6u: goto L_001b1df8; case 7u: goto L_001b1e24; case 8u: goto L_001b1e50; case 9u: goto L_001b21ac; case 10u: goto L_001b21f8; case 11u: goto L_001b220c; case 12u: goto L_001b2220; case 13u: goto L_001b2234; case 14u: goto L_001b2248; case 15u: goto L_001b225c; case 16u: goto L_001b2270; case 17u: goto L_001b2284; case 18u: goto L_001b1e80; case 19u: goto L_001b1e80; case 20u: goto L_001b1f04; case 21u: goto L_001b1f60; case 22u: goto L_001b1fbc; case 23u: goto L_001b2010; case 24u: goto L_001b22d4; case 25u: goto L_001b2394; case 26u: goto L_001b23d0; case 27u: goto L_001b23d0; case 28u: goto L_001b23d0; case 29u: goto L_001b23d0; case 30u: goto L_001b23d0; case 31u: goto L_001b23d0; case 32u: goto L_001b2478; case 33u: goto L_001b22bc; case 34u: goto L_001b257c; case 35u: goto L_001b25ac; case 36u: goto L_001b22a4; case 37u: goto L_001b3250; case 38u: goto L_001b3288; case 39u: goto L_001b33b8; case 40u: goto L_001b3404; case 41u: goto L_001b34b8; case 42u: goto L_001b362c; case 43u: goto L_001b25d8; case 44u: goto L_001b2900; case 45u: goto L_001b39e4; case 46u: goto L_001b27d4; case 47u: goto L_001b2928; case 48u: goto L_001b2b18; case 49u: goto L_001b3168; case 50u: goto L_001b3168; case 51u: goto L_001b3188; case 52u: goto L_001b3168; case 53u: goto L_001b31fc; case 54u: goto L_001b2604; case 55u: goto L_001b2620; case 56u: goto L_001b2674; case 57u: goto L_001b3848; case 58u: goto L_001b3864; case 59u: goto L_001b26d0; case 60u: goto L_001b2734; case 61u: goto L_001b38fc; case 62u: goto L_001b394c; default: break; } }
    goto L_001b2444;
L_001b1d00:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8s(r0);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r3 = r0;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b1d1cu) + (0xd0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b1d2c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r3 = r0;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b1d48u) + (0xa4u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b1d58:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd16s(r0);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r3 = r0;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b1d74u) + (0x78u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b1d84:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r3 = r0;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b1da0u) + (0x4cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b1db0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r3 = r0;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b1dccu) + (0x20u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b1df8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r3 = r0;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b1e14u) - (0x28u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b1e24:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r3 = r0;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b1e40u) + (0x2e0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    /* nop/hint */
    goto L_001b21e0;
L_001b1e50:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (0x1b1e5cu) + (0x2d0u);
    s[1] = _cfg_rd32(r0);
    r0 = (sp) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    { u64 _d = _cfg_u64(static_cast<double>(_cfg_f32(s[2]))); s[0] = static_cast<u32>(_d); s[1] = static_cast<u32>(_d >> 32); }
    { u32 _a = sp; _cfg_wr32(_a, s[0]); _cfg_wr32(_a + 4u, s[1]); }
    r2 = _cfg_rd32(r4);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b1e80:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r2) & (0xffu);
    r0 = _cfg_rd32((r9 + 0xcu));
    r2 = 0x80000000u;
    r3 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r9 + 0x10u));
    r0 = (r0) + (0x4u);
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = 0x20u;
    r2 = r3;
    r0 = __h18_call_00282944(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr32((r9 + 0x14u), r0);
    r2 = _cfg_rd32(r4);
    r1 = (0x1b1ec0u) + (0x278u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (r9) + (0xcu);
    r3 = (sp) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = r0;
    r0 = _cfg_rd32((r9 + 0x10u));
    r1 = (r9) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (0x1b1ee8u) + (0x258u);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    r2 = (r0) & (0xffu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b1f04:;
    r0 = 0x4u;
    _cfg_wr32((r9 + 0x14u), r0);
    r2 = _cfg_rd32(r4);
    r1 = (0x1b1f18u) + (0x220u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (r9) + (0xcu);
    r3 = (sp) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = r0;
    r0 = _cfg_rd32((r9 + 0x10u));
    r1 = (r9) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (0x1b1f40u) + (0x200u);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    r0 = (r0 << 16u);
    r2 = (r0 >> 24u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b1f60:;
    r0 = 0x5u;
    _cfg_wr32((r9 + 0x14u), r0);
    r2 = _cfg_rd32(r4);
    r1 = (0x1b1f74u) + (0x1c4u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (r9) + (0xcu);
    r3 = (sp) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = r0;
    r0 = _cfg_rd32((r9 + 0x10u));
    r1 = (r9) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (0x1b1f9cu) + (0x1a4u);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    r0 = (r0 << 8u);
    r2 = (r0 >> 24u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b1fbc:;
    r0 = 0x6u;
    _cfg_wr32((r9 + 0x14u), r0);
    r2 = _cfg_rd32(r4);
    r1 = (0x1b1fd0u) + (0x168u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (r9) + (0xcu);
    r3 = (sp) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = r0;
    r0 = _cfg_rd32((r9 + 0x10u));
    r1 = (r9) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (0x1b1ff8u) + (0x148u);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    r2 = (r0 >> 24u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001b2008:;
    r3 = (sp) + (0x8u);
    goto L_001b21e0;
L_001b2010:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b2040; case 1u: goto L_001b205c; case 2u: goto L_001b2078; case 3u: goto L_001b2094; case 4u: goto L_001b20b0; case 5u: goto L_001b20cc; case 6u: goto L_001b20e8; default: break; } }
    goto L_001b2104;
L_001b2040:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b204cu) + (0x100u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b205c:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2068u) + (0xf0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b2078:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2084u) + (0xe0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b2094:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b20a0u) + (0xd0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b20b0:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b20bcu) + (0xc0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b20cc:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b20d8u) + (0xb0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b20e8:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b20f4u) + (0xa0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b2104:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2110u) + (0x90u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b21ac:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_asr32(r0, 28u);
    r1 = _cfg_rd32((r1 + (r2 << 2u)));
    r0 = (r0) & (r1);
    r0 = (r0) & ~(0xf0000000u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_001b2294; }
    goto L_001b229c;
L_001b21cc:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b21d8u) + (0x2e0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
L_001b21e0:;
    r0 = (r9) + (0xcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = r0;
    /* nop/hint */
    /* nop/hint */
    goto L_001b23c0;
L_001b21f8:;
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { goto L_001b2294; }
    goto L_001b229c;
L_001b220c:;
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { goto L_001b229c; }
    goto L_001b2294;
L_001b2220:;
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd16(r0);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { goto L_001b2294; }
    goto L_001b229c;
L_001b2234:;
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd8(r0);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { goto L_001b2294; }
    goto L_001b229c;
L_001b2248:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b2294; }
    goto L_001b229c;
L_001b225c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b229c; }
    goto L_001b2294;
L_001b2270:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b229c; }
    goto L_001b2294;
L_001b2284:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b229c; }
L_001b2294:;
    r3 = (0x1b229cu) + (0x228u);
    goto L_001b21cc;
L_001b229c:;
    r3 = (0x1b22a4u) + (0x224u);
    goto L_001b21cc;
L_001b22a4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (0x1b22b8u) + (0x214u); }
    if (Z) { r3 = (0x1b22bcu) + (0x218u); }
    goto L_001b21cc;
L_001b22bc:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (0x1b22d0u) + (0x20cu); }
    if (Z) { r3 = (0x1b22d4u) + (0x210u); }
    goto L_001b21cc;
L_001b22d4:;
    r0 = (r9) + (0xcu);
    s[2] = 0x43160000u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r5 = 0xffffc040u;
    r1 = (r0) - (0x2u);
    s[0] = r1;
    r0 = (r2) + (0x2u);
    s[1] = r0;
    r1 = 0x295u;
    r0 = (0x1b2300u) + (0x1f8u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[17] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[18] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x6u;
    _cfg_wr32((r1 + 0x8u), s[17]);
    _cfg_wr32((r1 + 0xcu), s[16]);
    _cfg_wr32((r1 + 0x10u), s[18]);
    _cfg_wr32((r1 + 0x14u), s[16]);
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = 0x4ea7d4u;
    _cfg_wr32((r1 + 0x18u), r5);
    r2 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r0 + 0xcu), r1); }
    if (Z) { goto L_001b2378; }
    r0 = 0x4ea7e8u;
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32(r0, r1);
L_001b2378:;
    r2 = 0x4ea7e8u;
    r0 = 0x0u;
    _cfg_wr32((r2 + 0xcu), r1);
    _cfg_wr32(r1, r0);
    r0 = _cfg_rd32((r9 + 0x10u));
    r0 = (r0) + (0x5u);
    goto L_001b23c8;
L_001b2394:;
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b23c0; }
    r0 = 0x5u;
    _cfg_wr32((r9 + 0x14u), r0);
    r1 = (0x1b23b0u) + (0x170u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2008;
L_001b23c0:;
    r0 = _cfg_rd32((r9 + 0x10u));
    r0 = (r0) + (0xau);
L_001b23c8:;
    _cfg_wr32((r9 + 0x10u), r0);
    goto L_001b2444;
L_001b23d0:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r2 = (~(0xff000000u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (Z) { goto L_001b23fc; }
    r2 = 0xfffffeu;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (Z) { r0 = (r5) + (0x8u); }
    if (Z) { _cfg_wr32((r9 + 0x14u), r0); }
    if (!Z) { goto L_001b2418; }
L_001b23fc:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2408u) + (0x120u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2428;
L_001b2418:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2424u) + (0x10cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001b2428:;
    r0 = (r9) + (0xcu);
    r3 = (sp) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = r0;
L_001b2438:;
    r0 = _cfg_rd32((r9 + 0x10u));
    r0 = (r0) + (0xau);
    _cfg_wr32((r9 + 0x10u), r0);
L_001b2444:;
    r0 = _cfg_rd32((r6 + 0x18u));
    r7 = (r7) + (0x1u);
    r4 = (r4) + (0x18u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001b1bac; }
L_001b2458:;
    sp = (sp) + (0x6cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001b2464:;
    r3 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = r5; }
    if (!Z) { goto L_001b277c; }
    goto L_001b2438;
L_001b2478:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b249c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b2544; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001b27f4; }
    goto L_001b2560;
L_001b249c:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b24a8u) + (0x90u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2544:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2550u) + (0x2dcu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2560:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b256cu) + (0x2ccu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b257c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b258cu) - (0xd4u);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (0x1b2598u) + (0x2acu); }
    if (Z) { r3 = (0x1b259cu) + (0x2b0u); }
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b25ac:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (0x1b25b8u) + (0x29cu);
    s[0] = _cfg_rd32(r0);
    r0 = (sp) + (0x8u);
    { u64 _d = _cfg_u64(static_cast<double>(_cfg_f32(s[0]))); s[0] = static_cast<u32>(_d); s[1] = static_cast<u32>(_d >> 32); }
    { u32 _a = sp; _cfg_wr32(_a, s[0]); _cfg_wr32(_a + 4u, s[1]); }
    r2 = _cfg_rd32(r4);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b25d8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (0x1b25e4u) + (0x27cu);
    s[0] = _cfg_rd32(r0);
    r0 = (sp) + (0x8u);
    { u64 _d = _cfg_u64(static_cast<double>(_cfg_f32(s[0]))); s[0] = static_cast<u32>(_d); s[1] = static_cast<u32>(_d >> 32); }
    { u32 _a = sp; _cfg_wr32(_a, s[0]); _cfg_wr32(_a + 4u, s[1]); }
    r2 = _cfg_rd32(r4);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2604:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b3568; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001b27f4; }
    goto L_001b34f8;
L_001b2620:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b263c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001b27f4; }
    goto L_001b2658;
L_001b263c:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2648u) + (0x224u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2658:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2664u) + (0x210u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2674:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b3668; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b2698; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001b27f4; }
    goto L_001b26b4;
L_001b2698:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b26a4u) + (0x1d8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b26b4:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b26c0u) + (0x1c4u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b26d0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b3a18; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b26f4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001b27f4; }
    goto L_001b2710;
L_001b26f4:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2700u) + (0x190u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2710:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b271cu) + (0x180u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b272c:;
    r0 = r0;
    goto L_001b2438;
L_001b2734:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b2784; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b27a0; }
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b27bc; }
    r1 = (0x1b2760u) + (0x148u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001b2764:;
    (void)_cfg_sub_f(r7, r8, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (!Z) { r0 = 0x5u; }
    r3 = (sp) + (0x8u);
    r2 = r0;
    _cfg_wr32((r9 + 0x14u), r0);
L_001b277c:;
    { u32 _a = (r9 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    goto L_001b272c;
L_001b2784:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2790u) + (0x124u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2764;
L_001b27a0:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b27acu) + (0x114u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2764;
L_001b27bc:;
    r1 = (0x1b27c4u) + (0x108u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2764;
L_001b27d4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b2974; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b2810; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b28e4; }
L_001b27f4:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2800u) + (0xa8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2810:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b281cu) + (0xbcu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b28e4:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b28f0u) + (0x2d0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2900:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd16s(r0);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r3 = r0;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b291cu) + (0x2b0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001b2920:;
    r3 = (sp) + (0x8u);
    goto L_001b317c;
L_001b2928:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b2974; case 1u: goto L_001b2990; case 2u: goto L_001b29ac; case 3u: goto L_001b29c8; case 4u: goto L_001b29e4; case 5u: goto L_001b2a00; case 6u: goto L_001b2a1c; case 7u: goto L_001b2a38; case 8u: goto L_001b2a54; case 9u: goto L_001b2a70; case 10u: goto L_001b2a8c; case 11u: goto L_001b2aa8; case 12u: goto L_001b2ac4; case 13u: goto L_001b2ae0; default: break; } }
    goto L_001b2afc;
L_001b2974:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2980u) + (0x258u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2990:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b299cu) + (0x248u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b29ac:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b29b8u) + (0x238u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b29c8:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b29d4u) + (0x228u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b29e4:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b29f0u) + (0x218u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2a00:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2a0cu) + (0x208u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2a1c:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2a28u) + (0x1f8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2a38:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2a44u) + (0x1e8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2a54:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2a60u) + (0x1d8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2a70:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2a7cu) + (0x1c8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2a8c:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2a98u) + (0x1b8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2aa8:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2ab4u) + (0x1a8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2ac4:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2ad0u) + (0x198u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2ae0:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2aecu) + (0x188u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2afc:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2b08u) + (0x178u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2b18:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b2b9c; case 1u: goto L_001b2c9c; case 2u: goto L_001b2cc0; case 3u: goto L_001b2ce4; case 4u: goto L_001b2d08; case 5u: goto L_001b2d2c; case 6u: goto L_001b2d50; case 7u: goto L_001b2d74; case 8u: goto L_001b2d98; case 9u: goto L_001b2dbc; case 10u: goto L_001b2de0; case 11u: goto L_001b2e04; case 12u: goto L_001b2e28; case 13u: goto L_001b2e4c; case 14u: goto L_001b2e70; case 15u: goto L_001b2e94; case 16u: goto L_001b2eb8; case 17u: goto L_001b2fdc; case 18u: goto L_001b3000; case 19u: goto L_001b3024; case 20u: goto L_001b3048; case 21u: goto L_001b306c; case 22u: goto L_001b3090; case 23u: goto L_001b30b4; case 24u: goto L_001b30d8; case 25u: goto L_001b30fc; case 26u: goto L_001b3120; case 27u: goto L_001b3144; default: break; } }
    goto L_001b2920;
L_001b2b9c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2bacu) + (0xe0u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2c9c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2cacu) + (0x230u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2cc0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2cd0u) + (0x21cu);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2ce4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2cf4u) + (0x208u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2d08:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2d18u) + (0x1f4u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2d2c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2d3cu) + (0x1e0u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2d50:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2d60u) + (0x1ccu);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2d74:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2d84u) + (0x1b8u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2d98:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2da8u) + (0x1a4u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2dbc:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2dccu) + (0x190u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2de0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2df0u) + (0x17cu);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2e04:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2e14u) + (0x168u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2e28:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2e38u) + (0x154u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2e4c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2e5cu) + (0x140u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2e70:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2e80u) + (0x12cu);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2e94:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2ea4u) + (0x118u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2eb8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2ec8u) + (0x104u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b2fdc:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b2fecu) + (0x2d4u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3000:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3010u) + (0x2c0u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3024:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3034u) + (0x2acu);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3048:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3058u) + (0x298u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b306c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b307cu) + (0x284u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3090:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b30a0u) + (0x270u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b30b4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b30c4u) + (0x25cu);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b30d8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b30e8u) + (0x248u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b30fc:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b310cu) + (0x234u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3120:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3130u) + (0x220u);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3144:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3154u) + (0x20cu);
    r3 = _cfg_rd16(r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3168:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3174u) + (0x1fcu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
L_001b317c:;
    r0 = (r9) + (0xcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    goto L_001b272c;
L_001b3188:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b31c4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b31e0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001b2920; }
    r2 = _cfg_rd32(r4);
    r1 = (0x1b31b4u) + (0x1c8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b31c4:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b31d0u) + (0x1b8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b31e0:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b31ecu) + (0x1a8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b31fc:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b3218; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001b3668; }
    goto L_001b3234;
L_001b3218:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3224u) + (0x17cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3234:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3240u) + (0x16cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3250:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b33e8; case 1u: goto L_001b3684; case 2u: goto L_001b38e0; case 3u: goto L_001b36a0; case 4u: goto L_001b36bc; case 5u: goto L_001b38a8; case 6u: goto L_001b37f4; case 7u: goto L_001b3810; case 8u: goto L_001b382c; default: break; } }
    goto L_001b2920;
L_001b3288:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b33e8; case 1u: goto L_001b3684; case 2u: goto L_001b38e0; case 3u: goto L_001b36a0; case 4u: goto L_001b36bc; case 5u: goto L_001b38a8; case 6u: goto L_001b37f4; case 7u: goto L_001b3810; case 8u: goto L_001b382c; default: break; } }
    goto L_001b2920;
L_001b33b8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b382c; case 1u: goto L_001b33e8; case 2u: goto L_001b3684; case 3u: goto L_001b38e0; case 4u: goto L_001b36a0; case 5u: goto L_001b36bc; case 6u: goto L_001b37d8; default: break; } }
    goto L_001b2920;
L_001b33e8:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b33f4u) + (0x2e4u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3404:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b342c; case 1u: goto L_001b3448; case 2u: goto L_001b3464; case 3u: goto L_001b3480; case 4u: goto L_001b349c; default: break; } }
    goto L_001b2920;
L_001b342c:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3438u) + (0x2acu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3448:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3454u) + (0x29cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3464:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3470u) + (0x28cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3480:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b348cu) + (0x27cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b349c:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b34a8u) + (0x26cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b34b8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b34f8; case 1u: goto L_001b3514; case 2u: goto L_001b3530; case 3u: goto L_001b354c; case 4u: goto L_001b3568; case 5u: goto L_001b3584; case 6u: goto L_001b35a0; case 7u: goto L_001b35bc; case 8u: goto L_001b35d8; case 9u: goto L_001b35f4; case 10u: goto L_001b3610; default: break; } }
    goto L_001b2920;
L_001b34f8:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3504u) + (0x21cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3514:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3520u) + (0x20cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3530:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b353cu) + (0x1fcu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b354c:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3558u) + (0x1ecu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3568:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3574u) + (0x1dcu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3584:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3590u) + (0x1ccu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b35a0:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b35acu) + (0x1bcu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b35bc:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b35c8u) + (0x1acu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b35d8:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b35e4u) + (0x19cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b35f4:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3600u) + (0x18cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3610:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b361cu) + (0x17cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b362c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    r0 = (r0 >> 16u);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b3668; case 1u: goto L_001b3684; case 2u: goto L_001b38e0; case 3u: goto L_001b36a0; case 4u: goto L_001b36bc; case 5u: goto L_001b37d8; case 6u: goto L_001b37f4; case 7u: goto L_001b3810; case 8u: goto L_001b382c; default: break; } }
    goto L_001b2920;
L_001b3668:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3674u) + (0x134u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3684:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3690u) + (0x124u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b36a0:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b36acu) + (0x114u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b36bc:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b36c8u) + (0x104u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b37d8:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b37e4u) + (0x268u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b37f4:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3800u) + (0x258u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3810:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b381cu) + (0x248u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b382c:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3838u) + (0x238u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3848:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3854u) + (0x228u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3864:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b38a8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b38c4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b38e0; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001b2920; }
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3898u) + (0x1f0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b38a8:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b38b4u) + (0x1e0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b38c4:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b38d0u) + (0x1d0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b38e0:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b38ecu) + (0x1c0u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b38fc:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b3930; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001b2920; }
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3920u) + (0x198u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3930:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b393cu) + (0x188u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b394c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b3990; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b39ac; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b39c8; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001b2920; }
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3980u) + (0x150u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3990:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b399cu) + (0x144u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b39ac:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b39b8u) + (0x138u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b39c8:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b39d4u) + (0x12cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b39e4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b3a18; }
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b3a34; }
    r1 = (0x1b3a08u) + (0x104u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3a18:;
    r2 = _cfg_rd32(r4);
    r1 = (0x1b3a24u) + (0xf4u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
L_001b3a34:;
    r1 = (0x1b3a3cu) + (0xe8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b2920;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

void Ui_DebugStatsRender(DebugStatsWork* work, void* display_ctx) {
    (void)__h18_lift_001b1a90(static_cast<u32>(reinterpret_cast<uintptr_t>(work)), static_cast<u32>(reinterpret_cast<uintptr_t>(display_ctx)), 0u, 0u);
}
#if 0
// Original partial readable draft retained for reconstruction; not compiled.
void Ui_DebugStatsRender(DebugStatsWork* work, void* display_ctx) {
    (void)display_ctx;
    if (work == nullptr || (work->display_flags & 1) == 0) {
        return;
    }

    // Performance Stats & Profiler Overlay:
    // Prints real-time FPS, CPU/GPU latency, and VRAM heap consumption.
}
#endif

} // namespace smt4::ui
