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


// DECOMP_FUNC(0x0022bde8, 112)
extern "C" u32 __h18_lift_0022bde8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022bde8");
extern "C" u32 __h18_lift_0022bde8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r1 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r1 + 0x14u));
    if (Z) { goto L_0022be18; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((r1 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r2, r12, N, Z, C, V); }
    if (!Z) { goto L_0022be28; }
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r1 + 0xcu));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_0022be14:;
    return r0;
L_0022be18:;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
L_0022be28:;
    r3 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    r3 = _cfg_rd32((r1 + 0x4u));
    if (C && !Z) { _cfg_wr32((r0 + 0x8u), r2); }
    r3 = (r3) + (r2);
    if (C && !Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, r1); _cfg_wr32(_b + 4u, r3); } }
    if (C && !Z) { goto L_0022be14; }
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r3);
    r0 = (r0 + 0x4u);
    r1 = (r12) + (r2);
    _cfg_wr32((r0 + 0x4u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a728c, 112)
extern "C" u32 __h18_lift_002a728c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a728c");
extern "C" u32 __h18_lift_002a728c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (Z) { r0 = 0x16u; }
    if (Z) { goto L_002a72f8; }
    if (!Z && (N == V)) { goto L_002a72d0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x9u; }
    if (Z) { goto L_002a72f8; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0xeu; }
    if (Z) { goto L_002a72f8; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0xdu; }
    if (Z) { goto L_002a72f8; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { r0 = 0x11u; }
    if (Z) { goto L_002a72f8; }
    goto L_002a72f4;
L_002a72d0:;
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (Z) { r0 = 0x14u; }
    if (Z) { goto L_002a72f8; }
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (Z) { r0 = 0xau; }
    if (Z) { goto L_002a72f8; }
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (Z) { r0 = 0xfu; }
    if (Z) { goto L_002a72f8; }
L_002a72f4:;
    r0 = (~(0x0u));
L_002a72f8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b0038, 112)
extern "C" u32 __h18_lift_003b0038(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b0038");
extern "C" u32 __h18_lift_003b0038(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b006c; }
    r3 = _cfg_rd8(r1);
    r12 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x14u), r3);
    r3 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_003b006c; }
    r3 = _cfg_rd8(r12);
    r2 = (r2) - (0x2u);
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    r1 = (r1) + (0x2u);
    _cfg_wr32((r0 + 0x18u), r3);
    if (C) { goto L_003b0074; }
L_003b006c:;
    r0 = (~(0x0u));
    return r0;
L_003b0074:;
    r3 = _cfg_rd32(r1);
    r1 = _cfg_rd8((r1 + 0x3u));
    r2 = 0x1u;
    r0 = (r0) + (0x1cu);
    r3 = _cfg_rev32(r3);
    r3 = (r3) & ~(0xffu);
    r1 = (r1) | (r3);
    r3 = (r1) & (0xffu);
    r1 = (r2) + ((r1 >> 8u));
    r2 = (r3) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x6u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013d980, 116)
extern "C" u32 __h18_lift_0013d980(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013d980");
extern "C" u32 __h18_lift_0013d980(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r1 << 1u);
    r1 = _cfg_rd32((r0 + 0x4u));
    r3 = 0x0u;
    r2 = (r2) + (0x10u);
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (!C) { r3 = (0x20u) - (r1); }
    r3 = (r3) + (0x1fu);
    r3 = (r3) & ~(0x1fu);
    r3 = (r3) + (r2);
    r3 = (r3) + (0x1fu);
    r3 = (r3) & ~(0x1fu);
    r3 = (r3) + (r2);
    r2 = 0x20u;
    _cfg_wr32((r0 + 0x4u), r2);
    r12 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r12, 0x20u, N, Z, C, V);
    if (C) { r2 = r12; }
    _cfg_wr32((r0 + 0x8u), r2);
    r2 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x4u), r1);
    r2 = (r2) + (0x1fu);
    r2 = (r2) & ~(0x1fu);
    r2 = (r2) + (r3);
    _cfg_wr32(r0, r2);
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C) { r1 = r2; }
    _cfg_wr32((r0 + 0x8u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dd08c, 116)
extern "C" u32 __h18_lift_002dd08c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002dd08c");
extern "C" u32 __h18_lift_002dd08c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[1] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x64u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x74u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x7cu), s[1]);
    s[1] = _cfg_rd32((r1 + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x84u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xc8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xc8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd0u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd0u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xdcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xdcu), s[1]);
    s[1] = _cfg_rd32((r1 + 0xe4u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xe4u), s[0]);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x002e5ba4, 116)
extern "C" u32 __h18_lift_002e5ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e5ba4");
extern "C" u32 __h18_lift_002e5ba4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[1] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x64u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x74u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x7cu), s[1]);
    s[1] = _cfg_rd32((r1 + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x84u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xc8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xc8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd0u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd0u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xdcu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xdcu), s[0]);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0030c93c, 116)
extern "C" u32 __h18_lift_0030c93c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030c93c");
extern "C" u32 __h18_lift_0030c93c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[1] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x64u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x74u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x7cu), s[1]);
    s[1] = _cfg_rd32((r1 + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x84u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xc8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xc8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xdcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xdcu), s[1]);
    s[1] = _cfg_rd32((r1 + 0xe4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xe4u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xe8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xe8u), s[0]);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0030c9b0, 116)
extern "C" u32 __h18_lift_0030c9b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030c9b0");
extern "C" u32 __h18_lift_0030c9b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[1] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x64u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x74u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x7cu), s[1]);
    s[1] = _cfg_rd32((r1 + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x84u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xc8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xc8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xe0u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xe0u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xe4u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xe4u), s[0]);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0031341c, 116)
extern "C" u32 __h18_lift_0031341c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0031341c");
extern "C" u32 __h18_lift_0031341c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[1] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x64u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x74u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x7cu), s[1]);
    s[1] = _cfg_rd32((r1 + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x84u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xc8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xc8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xe0u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xe0u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xe4u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xe4u), s[0]);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00313578, 116)
extern "C" u32 __h18_lift_00313578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00313578");
extern "C" u32 __h18_lift_00313578(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[1] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x64u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x74u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x7cu), s[1]);
    s[1] = _cfg_rd32((r1 + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x84u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xc8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xc8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd0u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd0u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xdcu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xdcu), s[0]);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00158db8, 120)
extern "C" u32 __h18_lift_00158db8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158db8");
extern "C" u32 __h18_lift_00158db8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x10u));
    r2 = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N == V) { goto L_00158df0; }
    s[2] = r1;
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[3] = r2;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
L_00158df0:;
    r1 = _cfg_rd32((r0 + 0x20u));
    r2 = _cfg_rd32((r0 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N == V) { goto L_00158e28; }
    s[3] = r1;
    s[2] = _cfg_rd32((r0 + 0x14u));
    s[4] = r2;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
L_00158e28:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dc384, 120)
extern "C" u32 __h18_lift_002dc384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002dc384");
extern "C" u32 __h18_lift_002dc384(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x2b8u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002dc3b4; }
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002dc3b8; }
L_002dc3b4:;
    r0 = 0x1u;
L_002dc3b8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r3 = (r0) + (r1);
    r0 = (r0) + ((r1 << 2u));
    r3 = (r3) + (0x3800u);
    r1 = (r0) + (0x3800u);
    r3 = (r3) + (0x9cu);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r12 = 0x1u;
    r1 = (r1) + (0xa4u);
    r0 = (r0) + (0x3800u);
    r4 = 0x0u;
    r0 = (r0) + (0xb8u);
    _cfg_wr8(r3, r12);
    _cfg_wr32(r1, r4);
    _cfg_wr32(r0, r2);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a198c, 124)
extern "C" u32 __h18_lift_002a198c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a198c");
extern "C" u32 __h18_lift_002a198c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r3;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    s[5] = _cfg_rd32(r2);
    s[4] = _cfg_rd32((r2 + 0x10u));
    s[15] = _cfg_rd32((r2 + 0x20u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[15]) * _cfg_f32(s[1]));
    s[14] = _cfg_rd32((r2 + 0x4u));
    s[13] = _cfg_rd32((r2 + 0x14u));
    s[12] = _cfg_rd32((r2 + 0x24u));
    s[11] = _cfg_rd32((r2 + 0x8u));
    s[10] = _cfg_rd32((r2 + 0x18u));
    s[9] = _cfg_rd32((r2 + 0x28u));
    s[8] = _cfg_rd32((r2 + 0xcu));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[14]) * _cfg_f32(s[2])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[13]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[12]) * _cfg_f32(s[2])));
    s[0] = _cfg_rd32((r3 + 0xcu));
    s[6] = _cfg_rd32((r2 + 0x1cu));
    s[7] = _cfg_rd32((r2 + 0x2cu));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[11]) * _cfg_f32(s[3])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[10]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[9]) * _cfg_f32(s[3])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[7]) * _cfg_f32(s[0])));
    _cfg_wr32(r1, s[5]);
    _cfg_wr32((r1 + 0x4u), s[4]);
    _cfg_wr32((r1 + 0x8u), s[1]);
    _cfg_wr32((r1 + 0xcu), s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a6d94, 124)
extern "C" u32 __h18_lift_002a6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d94");
extern "C" u32 __h18_lift_002a6d94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 16u, r8);
    r5 = 0x0u;
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    r3 = r5;
    r12 = r5;
    if (Z) { r3 = r12; }
    if (Z) { goto L_002a6de8; }
    r6 = _cfg_rd32(r0);
    r12 = 0x0u;
    r4 = (r2) + (0x1u);
    r7 = 0x1u;
L_002a6dc0:;
    _cfg_logic_f((r6) & ((((r12 & 0xFFu) >= 32u) ? 0u : (r7 << (r12 & 31u)))), N, Z);
    if (Z) { goto L_002a6dd4; }
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    r3 = (r3) + (0x1u);
    if (Z) { r5 = 0x1u; }
L_002a6dd4:;
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    r12 = (r12) + (0x1u);
    if (!Z) { goto L_002a6dc0; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a6e04; }
L_002a6de8:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a6e04; }
    r0 = _cfg_rd32((r0 + (r3 << 2u)));
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x1u;
    return r0;
L_002a6e04:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00347380, 124)
extern "C" u32 __h18_lift_00347380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00347380");
extern "C" u32 __h18_lift_00347380(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = (r1) & (0x1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00347398; }
    r2 = _cfg_rd32((r0 + 0xcu));
    r2 = (r2) + ((r2 << 1u));
    r2 = (r2 << 2u);
L_00347398:;
    r3 = (r1) & (0x2u); _cfg_logic_f(r3, N, Z);
    if (!Z) { r3 = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { r3 = (r3 << 4u); }
    r3 = (r3) + (r2);
    r2 = (r1) & (0x20u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r2 = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { r2 = (r2 << 2u); }
    r3 = (r3) + (r2);
    r2 = (r1) & (0x4u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r2 = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { r2 = (r2 << 3u); }
    r3 = (r3) + (r2);
    r2 = (r1) & (0x8u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_003473dc; }
    r2 = _cfg_rd32((r0 + 0xcu));
    r2 = (r2) + ((r2 << 1u));
    r2 = (r2 << 2u);
L_003473dc:;
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r0 + 0xcu)); }
    r2 = (r2) + (r3);
    if (!Z) { r0 = (r0) + ((r0 << 1u)); }
    if (!Z) { r0 = (r0 << 2u); }
    if (Z) { r0 = 0x0u; }
    r0 = (r0) + (r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00358fa4, 124)
extern "C" u32 __h18_lift_00358fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00358fa4");
extern "C" u32 __h18_lift_00358fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp = (sp) - (0x10u);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd32(r0);
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd8(sp);
    _cfg_wr32((sp + 0x4u), r1);
    r0 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = sp;
    _cfg_wr8((sp + 0x8u), r0);
    r0 = 0x0u;
    if (Z) { goto L_00359018; }
L_00358fe8:;
    r2 = _cfg_rd8(r1);
    r0 = (((r0 << 4u)) >= 32u ? 0u : ((r0) << (((r0 << 4u)) & 31u)));
    r3 = (r2) - (0x30u);
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (!C || Z) { r2 = (r2) - (0x30u); }
    if (C && !Z) { r2 = (r2) - (0x57u); }
    r3 = (r2) - (0x1u);
    (void)_cfg_sub_f(r3, 0xfu, N, Z, C, V);
    if (!C) { r0 = (r0) + (r2); }
    r2 = _cfg_rd8((r1 + 0x1u));
    r1 = (r1 + 0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00358fe8; }
L_00359018:;
    sp = (sp) + (0x10u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00206184, 128)
extern "C" u32 __h18_lift_00206184(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00206184");
extern "C" u32 __h18_lift_00206184(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x3000u);
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V); }
    if (Z) { goto L_002061d8; }
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V); }
    if (Z) { goto L_002061d8; }
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V); }
    if (Z) { goto L_002061d8; }
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V); }
    if (Z) { goto L_002061d8; }
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V); }
    if (Z) { goto L_002061d8; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002061dc; }
L_002061d8:;
    r0 = 0x1u;
L_002061dc:;
    return r0;
    r0 = (r0) + (0x3000u);
    r0 = _cfg_rd8((r0 + 0x60u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    r0 = (r0) + (0x3000u);
    _cfg_wr8((r0 + 0x82u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a258c, 128)
extern "C" u32 __h18_lift_002a258c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a258c");
extern "C" u32 __h18_lift_002a258c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r9);
    _cfg_wr32(sp + 12u, r10);
    _cfg_wr32(sp + 16u, r11);
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    /* nop/hint */
    { u32 _b = r1;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    r11 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r5);
    r0 = _b + 16u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    _cfg_wr32(_b + 8u, r11);
    _cfg_wr32(_b + 12u, r12);
    r0 = _b + 16u;
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r9 = _cfg_rd32(sp + 8u);
    r10 = _cfg_rd32(sp + 12u);
    r11 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r9);
    _cfg_wr32(sp + 12u, r10);
    _cfg_wr32(sp + 16u, r11);
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    /* nop/hint */
    { u32 _b = r1;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    r11 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r5);
    r0 = _b + 16u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    _cfg_wr32(_b + 8u, r11);
    _cfg_wr32(_b + 12u, r12);
    r0 = _b + 16u;
    }
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r1 = _b + 4u;
    }
    { u32 _b = r1;
    r3 = _cfg_rd32(_b + 0u);
    r1 = _b + 4u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    r0 = _b + 4u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    r0 = _b + 4u;
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r9 = _cfg_rd32(sp + 8u);
    r10 = _cfg_rd32(sp + 12u);
    r11 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r9);
    _cfg_wr32(sp + 12u, r10);
    _cfg_wr32(sp + 16u, r11);
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    /* nop/hint */
    { u32 _b = r1;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    r11 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r5);
    r0 = _b + 16u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    _cfg_wr32(_b + 8u, r11);
    _cfg_wr32(_b + 12u, r12);
    r0 = _b + 16u;
    }
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r1 = _b + 8u;
    }
    { u32 _b = r1;
    r11 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    r1 = _b + 8u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    r0 = _b + 8u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r11);
    _cfg_wr32(_b + 4u, r12);
    r0 = _b + 8u;
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r9 = _cfg_rd32(sp + 8u);
    r10 = _cfg_rd32(sp + 12u);
    r11 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002abdf4, 128)
extern "C" void engine_func_002abdf4(u32* owner, volatile u32* record) {
    owner[2] = reinterpret_cast<u32>(record);
    record[0x10 / 4] = record[0x0c / 4];
    record[0x20 / 4] = record[0x1c / 4];
    record[0x30 / 4] = record[0x2c / 4];
    record[0x40 / 4] = record[0x3c / 4];
    record[0x70 / 4] = record[0x6c / 4];
    record[0x80 / 4] = record[0x7c / 4];
    record[0x90 / 4] = record[0x8c / 4];
    record[0xa0 / 4] = record[0x9c / 4];
    record[0xb0 / 4] = record[0xac / 4];
    record[0x50 / 4] = record[0x4c / 4];
    record[0x60 / 4] = record[0x5c / 4];
    record[0xc0 / 4] = record[0xbc / 4];
    record[0xd0 / 4] = record[0xcc / 4];
    record[0xe0 / 4] = record[0xdc / 4];
    record[0xf0 / 4] = record[0xec / 4];
}

// DECOMP_FUNC(0x002e5b24, 128)
extern "C" u32 __h18_lift_002e5b24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e5b24");
extern "C" u32 __h18_lift_002e5b24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[1] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x64u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x74u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x7cu), s[1]);
    s[1] = _cfg_rd32((r1 + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x84u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xc8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xc8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xccu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xccu), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd4u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xe0u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xe0u), s[0]);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x002f29a4, 128)
extern "C" u32 __h18_lift_002f29a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f29a4");
extern "C" u32 __h18_lift_002f29a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[1] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x64u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x74u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x7cu), s[1]);
    s[1] = _cfg_rd32((r1 + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x84u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xc8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xc8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xccu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xccu), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd4u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xe4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xe4u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xf0u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xf0u), s[0]);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0030c8bc, 128)
extern "C" u32 __h18_lift_0030c8bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030c8bc");
extern "C" u32 __h18_lift_0030c8bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[1] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x64u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x74u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x7cu), s[1]);
    s[1] = _cfg_rd32((r1 + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x84u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xc8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xc8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xccu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xccu), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd4u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xe0u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xe0u), s[0]);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x003134f8, 128)
extern "C" u32 __h18_lift_003134f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003134f8");
extern "C" u32 __h18_lift_003134f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[1] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x64u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x68u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x74u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x74u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x7cu), s[1]);
    s[1] = _cfg_rd32((r1 + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x84u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xc8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xc8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xccu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xccu), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd4u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xd8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xd8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0xe0u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xe0u), s[0]);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00225b20, 132)
extern "C" u32 __h18_lift_00225b20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225b20");
extern "C" u32 __h18_lift_00225b20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd16s((r1 + 0x26u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00225b40; }
    r0 = _cfg_rd8((r1 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225b3c; }
L_00225b38:;
    r0 = 0x1u;
L_00225b3c:;
    return r0;
L_00225b40:;
    r2 = (r0) + (0x17cu);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (!Z) { r0 = (r2) + ((r3 << 3u)); }
    if (!Z) { goto L_00225b88; }
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x0u;
    r12 = _cfg_rd32((r2 + 0xd0u));
    r2 = (r2 + 0xd0u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r12); }
    if (Z) { r2 = r0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00225b88; }
    r2 = (r2) + ((r3 << 4u));
    r3 = _cfg_rd32((r2 + 0x28u));
    r2 = (r2 + 0x28u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r3) + (r2); }
L_00225b88:;
    r0 = _cfg_rd8((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r1 + 0x24u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { goto L_00225b38; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a1ac8, 132)
extern "C" u32 __h18_lift_002a1ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1ac8");
extern "C" u32 __h18_lift_002a1ac8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    r1 = _b + 48u;
    }
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x20u), s[4]);
    _cfg_wr32((r0 + 0x1cu), s[5]);
    _cfg_wr32((r0 + 0x18u), s[6]);
    _cfg_wr32((r0 + 0x14u), s[7]);
    _cfg_wr32((r0 + 0x30u), s[8]);
    _cfg_wr32((r0 + 0x2cu), s[9]);
    _cfg_wr32((r0 + 0x28u), s[10]);
    _cfg_wr32((r0 + 0x24u), s[11]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    s[12] = _cfg_rd32(_b + 48u);
    s[13] = _cfg_rd32(_b + 52u);
    s[14] = _cfg_rd32(_b + 56u);
    s[15] = _cfg_rd32(_b + 60u);
    r1 = _b + 64u;
    }
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x1cu), s[4]);
    _cfg_wr32((r0 + 0x18u), s[5]);
    _cfg_wr32((r0 + 0x14u), s[6]);
    _cfg_wr32((r0 + 0x10u), s[7]);
    _cfg_wr32((r0 + 0x2cu), s[8]);
    _cfg_wr32((r0 + 0x28u), s[9]);
    _cfg_wr32((r0 + 0x24u), s[10]);
    _cfg_wr32((r0 + 0x20u), s[11]);
    _cfg_wr32((r0 + 0x3cu), s[12]);
    _cfg_wr32((r0 + 0x38u), s[13]);
    _cfg_wr32((r0 + 0x34u), s[14]);
    _cfg_wr32((r0 + 0x30u), s[15]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00397314, 132)
extern "C" u32 __h18_lift_00397314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00397314");
extern "C" u32 __h18_lift_00397314(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_0039734c; }
    r3 = _cfg_rd32(r2);
    r0 = r1;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { goto L_00397348; }
L_00397334:;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_00397334; }
L_00397348:;
    return r0;
L_0039734c:;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0039737c; }
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_00397348; }
L_00397368:;
    r0 = r2;
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_00397368; }
    return r0;
L_0039737c:;
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (!Z) { goto L_0039737c; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00397398, 132)
extern "C" u32 __h18_lift_00397398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00397398");
extern "C" u32 __h18_lift_00397398(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_003973d0; }
    r3 = _cfg_rd32((r2 + 0x4u));
    r0 = r1;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { goto L_003973cc; }
L_003973b8:;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_003973b8; }
L_003973cc:;
    return r0;
L_003973d0:;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00397400; }
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_003973cc; }
L_003973ec:;
    r0 = r2;
    r2 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_003973ec; }
    return r0;
L_00397400:;
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (!Z) { goto L_00397400; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b00e0, 132)
extern "C" u32 __h18_lift_003b00e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b00e0");
extern "C" u32 __h18_lift_003b00e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0114; }
    r3 = _cfg_rd8(r1);
    r12 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x14u), r3);
    r3 = (r1) + (0x1u);
    if (Z) { goto L_003b0114; }
    r3 = _cfg_rd8(r3);
    r2 = (r2) - (0x2u);
    (void)_cfg_sub_f(r2, 0xau, N, Z, C, V);
    r1 = (r1) + (0x2u);
    _cfg_wr32((r0 + 0x18u), r3);
    if (C) { goto L_003b011c; }
L_003b0114:;
    r0 = (~(0x0u));
    return r0;
L_003b011c:;
    r2 = _cfg_rd16(r1);
    r2 = _cfg_rev16(r2);
    _cfg_wr32((r0 + 0x1cu), r2);
    r2 = _cfg_rd16((r1 + 0x2u));
    r2 = _cfg_rev16(r2);
    _cfg_wr32((r0 + 0x20u), r2);
    r2 = _cfg_rd16((r1 + 0x4u));
    r2 = _cfg_rev16(r2);
    _cfg_wr32((r0 + 0x24u), r2);
    r2 = _cfg_rd16((r1 + 0x6u));
    r2 = _cfg_rev16(r2);
    _cfg_wr32((r0 + 0x28u), r2);
    r2 = _cfg_rd8((r1 + 0x8u));
    _cfg_wr32((r0 + 0x2cu), r2);
    r1 = _cfg_rd8((r1 + 0x9u));
    _cfg_wr32((r0 + 0x30u), r1);
    r0 = 0xcu;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f8cfc, 132)
extern "C" u32 __h18_lift_003f8cfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8cfc");
extern "C" u32 __h18_lift_003f8cfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = r0;
    r3 = _cfg_rd8((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    r1 = s[1];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8d78; }
    r3 = _cfg_rd16(r2);
    r0 = (r2) + ((r3 << 1u));
    r12 = _cfg_rd8((r0 + 0x6u));
    r0 = (r0 + 0x6u);
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (C) { goto L_003f8d78; }
    r0 = (r3) - (0x1u);
    s[1] = r0;
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = (r2) + ((r0 << 1u));
    r2 = _cfg_rd8((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8d68; }
L_003f8d58:;
    r2 = _cfg_rd8((r0 - 0x2u));
    r0 = (r0 - 0x2u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8d58; }
    goto L_003f8d78;
L_003f8d68:;
    r2 = _cfg_rd8((r0 + 0x2u));
    r0 = (r0 + 0x2u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8d68; }
    r0 = (r0) - (0x2u);
L_003f8d78:;
    r0 = _cfg_rd8s((r0 + 0x1u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f8d80, 132)
extern "C" u32 __h18_lift_003f8d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8d80");
extern "C" u32 __h18_lift_003f8d80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = r0;
    r3 = _cfg_rd16((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    r1 = s[1];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8dfc; }
    r3 = _cfg_rd16(r2);
    r0 = (r2) + ((r3 << 2u));
    r12 = _cfg_rd16((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (C) { goto L_003f8dfc; }
    r0 = (r3) - (0x1u);
    s[1] = r0;
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = (r2) + ((r0 << 2u));
    r2 = _cfg_rd16((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8dec; }
L_003f8ddc:;
    r2 = _cfg_rd16((r0 - 0x4u));
    r0 = (r0 - 0x4u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8ddc; }
    goto L_003f8dfc;
L_003f8dec:;
    r2 = _cfg_rd16((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8dec; }
    r0 = (r0) - (0x4u);
L_003f8dfc:;
    r0 = _cfg_rd16s((r0 + 0x2u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00296690, 136)
extern "C" u32 __h18_lift_00296690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296690");
extern "C" u32 __h18_lift_00296690(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = _cfg_rd8((r0 + 0x3du));
    r3 = _cfg_rd16s((r0 + 0x18u));
    r12 = _cfg_rd16s((r0 + 0x1au));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002966f8; }
    s[1] = r1;
    s[2] = r2;
    s[3] = r3;
    s[4] = r12;
    s[0] = _cfg_rd32((r0 + 0x40u));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[4] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[3]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r2 = s[0];
    _cfg_wr16((r0 + 0x18u), r2);
    r1 = s[1];
    _cfg_wr16((r0 + 0x1au), r1);
    goto L_00296708;
L_002966f8:;
    r1 = (r1) + (r3);
    r2 = (r2) + (r12);
    _cfg_wr16((r0 + 0x18u), r1);
    _cfg_wr16((r0 + 0x1au), r2);
L_00296708:;
    r1 = 0x0u;
    _cfg_wr16((r0 + 0x1cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034d750, 136)
extern "C" u32 __h18_lift_0034d750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034d750");
extern "C" u32 __h18_lift_0034d750(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x2cu));
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { goto L_0034d76c; }
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
L_0034d76c:;
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034d7d4; }
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r2 + 0x24u));
    r3 = _cfg_rd32(r2);
    if (Z) { r2 = 0x1u; }
    if (!Z) { r2 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8((r3 + 0x1f6u), r2);
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r2 + 0x8u));
    r2 = _cfg_rd32((r2 + 0x24u));
    r3 = _cfg_rd32((r2 + 0x4u));
    if (Z) { r2 = 0x1u; }
    if (!Z) { r2 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    _cfg_wr8((r3 + 0x1f6u), r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x24u));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr8((r0 + 0x1f6u), r1);
L_0034d7d4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b540c, 140)
extern "C" u32 __h18_lift_002b540c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b540c");
extern "C" u32 __h18_lift_002b540c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x1u;
    r3 = (r3) & ~(r1); _cfg_logic_f(r3, N, Z);
    r2 = (~(0x0u));
    r3 = 0x2u;
    if (Z) { _cfg_wr32(r0, r2); }
    r3 = (r3) & ~(r1); _cfg_logic_f(r3, N, Z);
    r3 = 0x4u;
    if (Z) { _cfg_wr32((r0 + 0x4u), r2); }
    r3 = (r3) & ~(r1); _cfg_logic_f(r3, N, Z);
    r3 = 0x8u;
    if (Z) { _cfg_wr32((r0 + 0x8u), r2); }
    r3 = (r3) & ~(r1); _cfg_logic_f(r3, N, Z);
    r3 = 0x10u;
    if (Z) { _cfg_wr32((r0 + 0xcu), r2); }
    r3 = (r3) & ~(r1); _cfg_logic_f(r3, N, Z);
    r3 = 0x20u;
    if (Z) { _cfg_wr32((r0 + 0x10u), r2); }
    r3 = (r3) & ~(r1); _cfg_logic_f(r3, N, Z);
    r3 = 0x80u;
    if (Z) { _cfg_wr32((r0 + 0x14u), r2); }
    r3 = (r3) & ~(r1); _cfg_logic_f(r3, N, Z);
    r3 = 0x100u;
    if (Z) { _cfg_wr32((r0 + 0x18u), r2); }
    r3 = (r3) & ~(r1); _cfg_logic_f(r3, N, Z);
    r3 = 0x200u;
    if (Z) { _cfg_wr32((r0 + 0x1cu), r2); }
    r3 = (r3) & ~(r1); _cfg_logic_f(r3, N, Z);
    r3 = 0x800u;
    if (Z) { _cfg_wr32((r0 + 0x20u), r2); }
    r3 = (r3) & ~(r1); _cfg_logic_f(r3, N, Z);
    r3 = 0x400u;
    if (Z) { _cfg_wr32((r0 + 0x24u), r2); }
    r1 = (r3) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (Z) { _cfg_wr32((r0 + 0x28u), r2); }
    return r0;
    return r0;
}
