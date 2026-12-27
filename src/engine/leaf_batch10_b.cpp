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


// DECOMP_FUNC(0x003603d4, 32)
extern "C" u32 func_003603d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((a0 + 0x5u)) = static_cast<u8>(a1);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x68u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x6cu)));
    *reinterpret_cast<u8*>((t0 + 0xeu)) = static_cast<u8>(a1);
    u32 t2 = (t1 | 0x20u);
    *reinterpret_cast<u16*>((t0 + 0x6cu)) = static_cast<u16>(t2);
    return t0;
}

// DECOMP_FUNC(0x00379e08, 32)
extern "C" u32 func_00379e08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a1 + 0x1u);
    u32 t1 = (t0 * t0);
    u32 t2 = static_cast<u32>(static_cast<s32>(t1) >> (0x1fu));
    u32 t3 = (t1 + (t2 >> 0x1eu));
    u32 t4 = (t3 << 0xeu);
    u32 t5 = (t4 >> 0x10u);
    *reinterpret_cast<u16*>((a0 + 0x14u)) = static_cast<u16>(t5);
    return a0;
}

// DECOMP_FUNC(0x0037c46c, 32)
extern "C" u32 func_0037c46c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x20u)));
    *reinterpret_cast<u8*>((a0 + 0x15u)) = static_cast<u8>(0x1u);
    u32 t1 = (t0 | 0x1u);
    *reinterpret_cast<u8*>((a0 + 0x17u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u16*>((a0 + 0x20u)) = static_cast<u16>(t1);
    return a0;
}

// DECOMP_FUNC(0x0037fcc8, 32)
extern "C" u32 func_0037fcc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xf8u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xfcu)));
    u32 t2 = (a1 + t0);
    *reinterpret_cast<u32*>((a0 + 0xf8u)) = static_cast<u32>(t2);
    u32 t3 = (static_cast<s32>(t2) > static_cast<s32>(t1)) ? (t1) : (t2);
    *reinterpret_cast<u32*>((a0 + 0xf8u)) = static_cast<u32>(t3);
    return a0;
}

// DECOMP_FUNC(0x00396298, 32)
extern "C" u32 __h18_lift_00396298(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00396298");
extern "C" u32 __h18_lift_00396298(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r12 = 0x1u;
    _cfg_wr32((r0 + 0x78u), r1);
    _cfg_wr8((r0 + 0x74u), r12);
    { u32 _a = (r0 + 0x7cu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r0) + (0x84u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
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

// DECOMP_FUNC(0x003e108c, 32)
extern "C" u32 __h18_lift_003e108c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e108c");
extern "C" u32 __h18_lift_003e108c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[2] = s[0];
    s[4] = _cfg_rd32(r0);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e44e8, 32)
extern "C" u32 __h18_lift_003e44e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e44e8");
extern "C" u32 __h18_lift_003e44e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r1) + (0x8u);
    r2 = (r2) + (0x20u);
    r1 = (r1) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e46e8, 32)
extern "C" u32 __h18_lift_003e46e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e46e8");
extern "C" u32 __h18_lift_003e46e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r2) + (0x8u);
    r2 = (r2) + (0x28u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r1 = (r1) + (0x20u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8b00, 32)
extern "C" u32 __h18_lift_003e8b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8b00");
extern "C" u32 __h18_lift_003e8b00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r2 + 0x8u));
    r2 = (r2 + 0x8u);
    r3 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_add_f(r0, r2, N, Z, C, V); }
    if (!Z) { r0 = (r0) - (r1); }
    if (Z) { _cfg_wr32(r1, r3); }
    if (!Z) { _cfg_wr32(r1, r0); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00138330, 36)
extern "C" u32 engine_func_00138330(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a1) = static_cast<u32>(0x0u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = (t0 == 0x4u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)))) : (t0);
    if (t0 == 0x4u) { *reinterpret_cast<u32*>(a1) = static_cast<u32>(t1); }
    u32 t2 = (t0 == 0x4u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)))) : (a0);
    u32 t3 = (t0 != 0x4u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00147264, 36)
extern "C" u32 func_00147264(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x68u)));
    u32 t1 = (0xcu & (a1 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x1eu)));
    u32 t3 = (t2 & ~(0xcu));
    u32 t4 = (t1 | t3);
    *reinterpret_cast<u16*>((t0 + 0x1eu)) = static_cast<u16>(t4);
    return t0;
}

// DECOMP_FUNC(0x0022e2ec, 36)
extern "C" u32 __h18_lift_0022e2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022e2ec");
extern "C" u32 __h18_lift_0022e2ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd16s(r0);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r2 = (r0) + ((r2 << 5u));
    r2 = (r2) + (0x4u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r1 = _cfg_rd16(r0);
    r1 = (r1) + (0x1u);
    _cfg_wr16(r0, r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00237f10, 36)
extern "C" u32 func_00237f10(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x4u)) = static_cast<u8>(0x1u);
    u32 t0 = (a0 + 0x8u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(t0);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(t0);
    return a0;
}

// DECOMP_FUNC(0x002a4b88, 36)
extern "C" u32 __h18_lift_002a4b88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4b88");
extern "C" u32 __h18_lift_002a4b88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) - (0x1400u);
    r0 = _cfg_sub_f(r0, 0x6u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { r0 = 0x4u; }
    r0 = (r1) * (r0);
    r1 = (r2) + (0x1fu);
    r1 = (r1) & ~(0x1fu);
    r0 = (r0) + (r1);
    return r0;
    return r0;
}

struct QueueNode_002b5124 {
    QueueNode_002b5124* volatile next;
};
struct Queue_002b5124 {
    u8 pad[0x16c];
    QueueNode_002b5124* volatile head;
    QueueNode_002b5124* volatile tail;
    volatile u32 result;
};
// DECOMP_FUNC(0x002b5124, 36)
extern "C" u32 engine_func_002b5124(void* queue_data, void* node_data) {
    Queue_002b5124* const queue = static_cast<Queue_002b5124*>(queue_data);
    QueueNode_002b5124* const node = static_cast<QueueNode_002b5124*>(node_data);
    QueueNode_002b5124* tail = queue->tail;
    if (tail == 0) {
        queue->head = node;
    } else {
        tail->next = node;
    }
    queue->tail = node;
    node->next = 0;
    return queue->result;
}

// DECOMP_FUNC(0x002bd448, 36)
extern "C" void engine_func_002bd448(volatile u8* voice) {
    *reinterpret_cast<volatile u32*>(voice) = 0;
    *reinterpret_cast<volatile u32*>(voice + 4) = 0;
    *reinterpret_cast<volatile u32*>(voice + 8) = 0;
    *reinterpret_cast<volatile u32*>(voice + 0x0c) = 0;
    *reinterpret_cast<volatile u32*>(voice + 0x10) = 0;
    *reinterpret_cast<volatile u32*>(voice + 0x14) = 0;
    voice[0x11] = 0;
}

// DECOMP_FUNC(0x002bf774, 36)
extern "C" u32 __h18_lift_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774");
extern "C" u32 __h18_lift_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r1 + 0x4u));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    _cfg_wr32((r1 + 0x4u), r2);
    _cfg_wr32(r3, r2);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r0, r1);
    r0 = r2;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cffd4, 36)
extern "C" u32 camp_func_002cffd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x3000u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x48u)));
    u32 t2 = (t1 == 0x6u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x6u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x003105dc, 36)
extern "C" u32 __h18_lift_003105dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003105dc");
extern "C" u32 __h18_lift_003105dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r12 = 0x1u;
    if (Z) { r12 = 0x0u; }
    r12 = (r12) | ((r0 << 4u));
    r0 = (r3) & (0xffu);
    r0 = (r12) | ((r0 << 8u));
    r0 = (r0) | ((r1 << 16u));
    r0 = (r0) | ((r2 << 24u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034daa8, 36)
extern "C" u32 func_0034daa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = (a1 + (a1 << 0x2u));
    u32 t2 = (t1 + (a1 << 0x6u));
    u32 t3 = (t0 + 0x1c00u);
    u32 t4 = (t3 + 0x298u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    u32 t6 = (t5 + (t2 << 0x2u));
    f32 f0 = *reinterpret_cast<const f32*>((t6 + 0x28u));
    return t6;
}

// DECOMP_FUNC(0x00352950, 36)
extern "C" u32 __h18_lift_00352950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00352950");
extern "C" u32 __h18_lift_00352950(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r2;
    r4 = r3;
    _cfg_wr32(r0, r1);
    r2 = (r0) + (0x4u);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r4);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003530f8, 36)
extern "C" u32 __h18_lift_003530f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003530f8");
extern "C" u32 __h18_lift_003530f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r2;
    r4 = r3;
    _cfg_wr32(r0, r1);
    r2 = (r0) + (0x4u);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r4);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00354d28, 36)
extern "C" u32 __h18_lift_00354d28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00354d28");
extern "C" u32 __h18_lift_00354d28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r2;
    r4 = r3;
    _cfg_wr32(r0, r1);
    r2 = (r0) + (0x4u);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r4);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035c23c, 36)
extern "C" void func_0035c23c(u8* p) {
    volatile u32* words = reinterpret_cast<volatile u32*>(p);
    words[2] = 0;
    words[0] = static_cast<u32>(reinterpret_cast<uintptr_t>(p));
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    words[6] = 0;
    words[1] = static_cast<u32>(reinterpret_cast<uintptr_t>(p));
}

// DECOMP_FUNC(0x0035e794, 36)
extern "C" u32 func_0035e794(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x4u);
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(t0);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(t0);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x14u)) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x003c2c58, 36)
extern "C" void engine_func_003c2c58(u32 base, u32 val) {
    *reinterpret_cast<u8*>(base + 0xcu) = static_cast<u8>(val);
    *reinterpret_cast<u32*>(base + 0x4u) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(base + 0x8u) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>(base + 0x9u) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>(base + 0xau) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>(base + 0xbu) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>(base) = static_cast<u8>(0x0u);
}

// DECOMP_FUNC(0x003dccd8, 36)
extern "C" u32 __h18_lift_003dccd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003dccd8");
extern "C" u32 __h18_lift_003dccd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x3000u);
    r12 = (r0) + (0x2cu);
    r3 = _cfg_rd32((r0 + 0x28u));
    r2 = 0x0u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (r3) & ~(0xe0u);
    r1 = (r1) | (0x10u);
    _cfg_wr32((r0 + 0x28u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eab5c, 36)
extern "C" u32 __h18_lift_003eab5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eab5c");
extern "C" u32 __h18_lift_003eab5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x34u));
    r0 = (r0 + 0x34u);
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C) { r0 = (r1) - (r3); }
    if (C) { r0 = (r2) + ((r0 << 4u)); }
    if (!C) { r0 = (r2) + ((r1 << 4u)); }
    r0 = _cfg_rd32((r0 + 0x4u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f7394, 36)
extern "C" u32 func_003f7394(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x4u)) = static_cast<u8>(0x1u);
    u32 t0 = (a0 + 0x8u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(t0);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(t0);
    return a0;
}

// DECOMP_FUNC(0x001384d0, 40)
extern "C" u32 func_001384d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    f32 f0 = *reinterpret_cast<const f32*>(0x464a98u);
    return 0x464a98u;
}

// DECOMP_FUNC(0x00211ee4, 40)
extern "C" u32 __h18_lift_00211ee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00211ee4");
extern "C" u32 __h18_lift_00211ee4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x10u));
    r1 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32((r0 + 0x1cu));
    r0 = _cfg_rd32((r0 + 0x14u));
    r1 = (r1) ^ (r3);
    r0 = (r0) ^ (r2);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023af8c, 40)
extern "C" u32 __h18_lift_0023af8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023af8c");
extern "C" u32 __h18_lift_0023af8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x2cu));
    r2 = _cfg_rd32((r2 + 0x8u));
    r12 = (r0) + (0x7cu);
    _cfg_wr32((r0 + 0x84u), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = _cfg_rd32((r0 + 0x88u));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x88u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028c8a8, 40)
extern "C" u32 __h18_lift_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8");
extern "C" u32 __h18_lift_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x2cu));
    r3 = _cfg_rd32(r2);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r0 + 0x68u), r1);
    _cfg_wr32((r0 + 0x78u), r2);
    _cfg_wr32((r0 + 0x58u), r3);
    r1 = _cfg_rd32((r0 + 0x88u));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x88u), r1);
    return r0;
    return r0;
}
