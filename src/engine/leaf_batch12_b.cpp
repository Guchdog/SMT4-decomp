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


// DECOMP_FUNC(0x003ac9b4, 36)
extern "C" u32 __h18_lift_003ac9b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ac9b4");
extern "C" u32 __h18_lift_003ac9b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd8((r0 + 0xcu));
    r3 = _cfg_rd8((r1 + 0xcu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003ac9d4; }
    r0 = _cfg_rd16(r2);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_003ac9d4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003accd0, 36)
extern "C" u32 __h18_lift_003accd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003accd0");
extern "C" u32 __h18_lift_003accd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd8((r1 + 0xcu));
    r3 = _cfg_rd8((r2 + 0xcu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003accf0; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r2);
    r0 = (r0) - (r1);
L_003accf0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acd98, 36)
extern "C" u32 __h18_lift_003acd98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003acd98");
extern "C" u32 __h18_lift_003acd98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd16((r0 + 0xeu));
    r3 = _cfg_rd16((r1 + 0xeu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003acdb8; }
    r0 = _cfg_rd16(r2);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_003acdb8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ad230, 36)
extern "C" u32 __h18_lift_003ad230(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ad230");
extern "C" u32 __h18_lift_003ad230(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd16((r1 + 0xeu));
    r3 = _cfg_rd16((r2 + 0xeu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003ad250; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r2);
    r0 = (r0) - (r1);
L_003ad250:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003be874, 36)
extern "C" u32 __h18_lift_003be874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003be874");
extern "C" u32 __h18_lift_003be874(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V); }
    if (Z) { r0 = 0x3e0u; }
    if (Z) { goto L_003be894; }
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { r0 = ((r0) >= 32u ? 0u : ((r1) << ((r0) & 31u))); }
    if (Z) { r0 = 0x3e8u; }
L_003be894:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bf7ac, 36)
extern "C" u32 __h18_lift_003bf7ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003bf7ac");
extern "C" u32 __h18_lift_003bf7ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (N == V) { goto L_003bf7cc; }
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
L_003bf7cc:;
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

// DECOMP_FUNC(0x003eae10, 36)
extern "C" u32 func_003eae10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x20cu)));
    u32 t1 = (t0 == 0x0u) ? (0x0u) : (a0);
    if (t0 == 0x0u) return t1;
    u32 t2 = (0x4u + (a1 << 0x2u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + t2)));
    *reinterpret_cast<u32*>((t0 + t2)) = static_cast<u32>(a2);
    return t3;
}

// DECOMP_FUNC(0x001521b0, 40)
extern "C" u32 engine_func_001521b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0xcu)));
    u32 t1 = (t0 == 0x0u) ? (0x0u) : (a0);
    if (t0 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x4u)));
    u32 t3 = (a1 + (a1 << 0x1u));
    u32 t4 = (0xcu + (t3 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + t4)));
    return t5;
}

// DECOMP_FUNC(0x00155720, 40)
extern "C" u32 __h18_lift_00155720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155720");
extern "C" u32 __h18_lift_00155720(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x6800u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x14u); }
    if (Z) { goto L_00155740; }
    r1 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x6800u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x20u); }
    if (!Z) { r0 = 0x0u; }
L_00155740:;
    r0 = _cfg_rd32((r0 + 0x4u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015582c, 40)
extern "C" u32 __h18_lift_0015582c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015582c");
extern "C" u32 __h18_lift_0015582c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015584c; }
    r1 = (r1) - (0x2000u);
    r1 = _cfg_sub_f(r1, 0x20cu, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { r0 = (r0) + (r1); }
    if (Z) { goto L_00155850; }
L_0015584c:;
    r0 = 0x0u;
L_00155850:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015f77c, 40)
extern "C" u32 __h18_lift_0015f77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015f77c");
extern "C" u32 __h18_lift_0015f77c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (!N) { goto L_0015f798; }
    r3 = (0x20u) - (r2);
    r0 = ((r2) >= 32u ? 0u : ((r0) >> ((r2) & 31u)));
    r0 = (r0) | (((r3 >= 32u) ? 0u : (r1 << (r3 & 31u))));
    r1 = ((r2) >= 32u ? 0u : ((r1) >> ((r2) & 31u)));
    return r0;
L_0015f798:;
    r0 = ((r3) >= 32u ? 0u : ((r1) >> ((r3) & 31u)));
    r1 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023a4e4, 40)
extern "C" u32 func_0023a4e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 == 0x0u) ? (0x1u) : (a0);
    if (a0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 + 0x1400u);
    u32 t3 = (t2 + 0x14u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x18u)));
    *reinterpret_cast<u32*>(a1) = static_cast<u32>(t4);
    return 0x0u;
}

// DECOMP_FUNC(0x0024ddb0, 40)
extern "C" u32 __h18_lift_0024ddb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024ddb0");
extern "C" u32 __h18_lift_0024ddb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (!N) { goto L_0024ddcc; }
    r3 = (0x20u) - (r2);
    r1 = ((r2) >= 32u ? 0u : ((r1) << ((r2) & 31u)));
    r1 = (r1) | (((r3 >= 32u) ? 0u : (r0 >> (r3 & 31u))));
    r0 = ((r2) >= 32u ? 0u : ((r0) << ((r2) & 31u)));
    return r0;
L_0024ddcc:;
    r1 = ((r3) >= 32u ? 0u : ((r0) << ((r3) & 31u)));
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bd114, 40)
extern "C" u32 func_002bd114(u8* dst, volatile u32* count, u16 value, u32 flag) {
    if (flag == 0) {
        const u32 index = *count;
        *reinterpret_cast<volatile u16*>(dst + index * 2) = value;
    }
    *count = *count + 1;
    return 1;
}

// DECOMP_FUNC(0x002cffac, 40)
extern "C" u32 __h18_lift_002cffac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cffac");
extern "C" u32 __h18_lift_002cffac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x3000u);
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_002cffcc; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002cffd0; }
L_002cffcc:;
    r0 = 0x1u;
L_002cffd0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034c9b8, 40)
extern "C" u32 __h18_lift_0034c9b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034c9b8");
extern "C" u32 __h18_lift_0034c9b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd8((r1 + 0x1f6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034c9d8; }
    r0 = _cfg_rd32((r1 + 0x21cu));
    r1 = 0x1u;
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0034c9dc; }
L_0034c9d8:;
    r0 = 0x0u;
L_0034c9dc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a63c, 40)
extern "C" u32 __h18_lift_0035a63c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a63c");
extern "C" u32 __h18_lift_0035a63c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_0035a65c; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0035a660; }
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_0035a660; }
L_0035a65c:;
    r0 = 0x1u;
L_0035a660:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f5de0, 40)
extern "C" u32 func_003f5de0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    *reinterpret_cast<u32*>(a1) = static_cast<u32>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xcu)));
    *reinterpret_cast<u32*>(a2) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x003f62f0, 40)
extern "C" u32 func_003f62f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x10u)));
    *reinterpret_cast<u32*>(a1) = static_cast<u32>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x18u)));
    *reinterpret_cast<u32*>(a2) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x0014bfb0, 44)
extern "C" u32 __h18_lift_0014bfb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014bfb0");
extern "C" u32 __h18_lift_0014bfb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r2) + (r1);
    r1 = (r1) + (0x1fu);
    r1 = (r1) & ~(0x1fu);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C && !Z) { r0 = 0x0u; }
    if (C && !Z) { goto L_0014bfd8; }
    r3 = (r0) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r1);
    r0 = 0x1u;
L_0014bfd8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00153134, 44)
extern "C" u32 __h18_lift_00153134(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00153134");
extern "C" u32 __h18_lift_00153134(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00153158; }
L_00153140:;
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_0015315c; }
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00153140; }
L_00153158:;
    r0 = 0x0u;
L_0015315c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001556f4, 44)
extern "C" u32 __h18_lift_001556f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001556f4");
extern "C" u32 __h18_lift_001556f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x6800u, N, Z, C, V);
    if (Z) { r1 = (r0) + (0x14u); }
    if (Z) { goto L_00155714; }
    r1 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x6800u, N, Z, C, V);
    if (Z) { r1 = (r0) + (0x20u); }
    if (!Z) { r1 = 0x0u; }
L_00155714:;
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) + (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001557dc, 44)
extern "C" u32 __h18_lift_001557dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001557dc");
extern "C" u32 __h18_lift_001557dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) - (0x2000u); }
    if (!Z) { r1 = _cfg_sub_f(r1, 0x20cu, N, Z, C, V); }
    if (Z) { goto L_00155800; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { r0 = (r0) + (r1); }
    if (Z) { goto L_00155804; }
L_00155800:;
    r0 = 0x0u;
L_00155804:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cf074, 44)
extern "C" u32 __h18_lift_002cf074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cf074");
extern "C" u32 __h18_lift_002cf074(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 << 23u);
    r0 = (r0 >> 28u); _cfg_logic_f(r0, N, Z);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_002cf098; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002cf09c; }
L_002cf098:;
    r0 = 0x1u;
L_002cf09c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002de8d0, 44)
extern "C" u32 __h18_lift_002de8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002de8d0");
extern "C" u32 __h18_lift_002de8d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002de8f4; }
L_002de8dc:;
    r2 = _cfg_rd32((r0 + 0x90u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_002de8f8; }
    r0 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002de8dc; }
L_002de8f4:;
    r0 = 0x0u;
L_002de8f8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f2578, 44)
extern "C" u32 __h18_lift_002f2578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002f2578");
extern "C" u32 __h18_lift_002f2578(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x3000u);
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V); }
    if (Z) { goto L_002f259c; }
    (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V); }
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_002f25a0; }
L_002f259c:;
    r0 = 0x0u;
L_002f25a0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003683bc, 44)
extern "C" u32 func_003683bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x14u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xa0u)));
    u32 t2 = (t0 & ~(0xc0000000u));
    if (t1 == t2) return a0;
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    *reinterpret_cast<u32*>((t3 + (t1 << 0x2u))) = static_cast<u32>(a1);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xa0u)));
    u32 t5 = (t4 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0xa0u)) = static_cast<u32>(t5);
    return a0;
}

// DECOMP_FUNC(0x003bb814, 44)
extern "C" u32 engine_func_003bb814(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a1 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x52cu)));
    u32 t1 = (a0 + 0x400u);
    u32 t2 = (t1 + 0x12cu);
    u32 t3 = (a0 + (t0 << 0x2u));
    *reinterpret_cast<u32*>((t3 + 0x530u)) = static_cast<u32>(a1);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t5 = (t4 + 0x1u);
    *reinterpret_cast<u32*>(t2) = static_cast<u32>(t5);
    return t5;
}

// DECOMP_FUNC(0x003c0cdc, 44)
extern "C" u32 __h18_lift_003c0cdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c0cdc");
extern "C" u32 __h18_lift_003c0cdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (Z) { goto L_003c0d00; }
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_003c0d00; }
    r0 = _cfg_rd32((r0 + 0x54u));
    r0 = (r0) & (0x4u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003c0d04; }
L_003c0d00:;
    r0 = 0x1u;
L_003c0d04:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003db7e8, 44)
extern "C" u32 __h18_lift_003db7e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003db7e8");
extern "C" u32 __h18_lift_003db7e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r2 = 0x6du;
    r3 = (~(0x0u));
L_003db7f4:;
    r12 = (r0) + ((r1 << 3u));
    r12 = (r12) + (0x1000u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r12 + 0x30u), r3);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r12 + 0x34u), r3);
    if (!Z) { goto L_003db7f4; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ead70, 44)
extern "C" u32 __h18_lift_003ead70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ead70");
extern "C" u32 __h18_lift_003ead70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003ead94; }
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003ead98; }
L_003ead94:;
    r0 = 0x0u;
L_003ead98:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00139f54, 48)
extern "C" u32 __h18_lift_00139f54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139f54");
extern "C" u32 __h18_lift_00139f54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00139f7c; }
L_00139f64:;
    r1 = (r0) + (0x4u);
    _cfg_wr32(sp, r1);
    _cfg_wr32(r0, r2);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00139f64; }
L_00139f7c:;
    sp = (sp) + (0xcu);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014f3fc, 48)
extern "C" u32 __h18_lift_0014f3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014f3fc");
extern "C" u32 __h18_lift_0014f3fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd8((r1 + 0x3u));
    r0 = (r0) & ~(0xff000000u);
    r0 = (r0) | ((r2 << 24u));
    r0 = (r0 >> 8u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0014f428; }
    r0 = _cfg_rd32((r1 + 0x4u));
    r1 = _cfg_rd8((r1 + 0x7u));
    r0 = (r0) & ~(0xff000000u);
    r0 = (r0) | ((r1 << 24u));
L_0014f428:;
    return r0;
    return r0;
}
