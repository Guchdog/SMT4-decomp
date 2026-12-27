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


// DECOMP_FUNC(0x002d8bd4, 140)
extern "C" u32 __h18_lift_002d8bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d8bd4");
extern "C" u32 __h18_lift_002d8bd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r1 = 0x3e8u;
    r3 = _cfg_rd8s((r0 + 0x4u));
    r4 = _cfg_rd8s((r0 + 0x5u));
    r2 = (r1) + (0x12cu);
    r6 = (r3) - (0x30u);
    r5 = _cfg_rd8s((r0 + 0x6u));
    r1 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r6))) * (static_cast<s32>(static_cast<s16>(r1))));
    r6 = (r4) + ((r4 << 3u));
    r4 = (r6) + ((r4 << 4u));
    r5 = (r5) + ((r5 << 2u));
    r1 = (r1) + ((r4 << 2u));
    r12 = _cfg_rd8s((r0 + 0x7u));
    r3 = _cfg_rd8((r0 + 0xau));
    r1 = (r1) - (0x12c0u);
    r1 = (r1) + ((r5 << 1u));
    r1 = (r1) - (0x210u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = (r1) + (r12);
    if (Z) { goto L_002d8c30; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_002d8c44; }
    goto L_002d8c54;
L_002d8c30:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N == V) { r1 = _cfg_rd16((r0 + 0x8u)); }
    if (N == V) { r0 = (r0) + (r1); }
    if (N == V) { goto L_002d8c58; }
    goto L_002d8c54;
L_002d8c44:;
    r3 = _cfg_rd16((r0 + 0x8u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (r3);
    if (N == V) { goto L_002d8c58; }
L_002d8c54:;
    r0 = 0x0u;
L_002d8c58:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b04d8, 140)
extern "C" u32 __h18_lift_003b04d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003b04d8");
extern "C" u32 __h18_lift_003b04d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r4 = _cfg_rd16(r12);
    r3 = 0xcu;
    r4 = _cfg_rev16(r4);
    _cfg_wr32((r0 + 0x1cu), r4);
    r4 = _cfg_rd16((r12 + 0x2u));
    r4 = _cfg_rev16(r4);
    _cfg_wr32((r0 + 0x20u), r4);
    r4 = _cfg_rd16((r12 + 0x4u));
    r4 = _cfg_rev16(r4);
    _cfg_wr32((r0 + 0x24u), r4);
    r4 = _cfg_rd16((r12 + 0x6u));
    r4 = _cfg_rev16(r4);
    _cfg_wr32((r0 + 0x28u), r4);
    r4 = _cfg_rd8((r12 + 0x8u));
    _cfg_wr32((r0 + 0x2cu), r4);
    r12 = _cfg_rd8((r12 + 0x9u));
    _cfg_wr32((r0 + 0x30u), r12);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003b0530; }
    r0 = r3;
L_003b0528:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_003b0530:;
    r2 = _cfg_sub_f(r2, r3, N, Z, C, V);
    r1 = (r1) + (r3);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_003b0528; }
    r2 = _cfg_rd8(r1);
    r2 = (r2) & (0xfu);
    _cfg_wr32((r0 + 0x34u), r2);
    r1 = _cfg_rd8(r1);
    r1 = (r1 >> 4u);
    _cfg_wr32((r0 + 0x38u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = (r3) + (0x1u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00254718, 144)
extern "C" u32 __h18_lift_00254718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00254718");
extern "C" u32 __h18_lift_00254718(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) + (0x140u);
    r2 = (r0) + (0x140u);
    { u32 _b = r1;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r1 = (r0) + (0x154u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[3]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[1]));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = _cfg_rd32((r0 + 0x58u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    _cfg_wr32((r0 + 0x58u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x9cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    _cfg_wr32((r0 + 0x9cu), s[0]);
    s[0] = _cfg_rd32((r0 + 0xe0u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    _cfg_wr32((r0 + 0xe0u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x124u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    _cfg_wr32((r0 + 0x124u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x168u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((r1 + 0x14u), s[0]);
    r0 = _cfg_rd16s((r1 + 0x38u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r1 + 0x38u), r0);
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

// DECOMP_FUNC(0x0029b0fc, 144)
extern "C" u32 __h18_lift_0029b0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029b0fc");
extern "C" u32 __h18_lift_0029b0fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x1u;
    r3 = _cfg_rd32(r1);
    r3 = (r3) & ~(0x2u);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr8((r1 + 0x1f6u), r2);
    r1 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b140; }
    r3 = _cfg_rd32(r1);
    r3 = (r3) & ~(0x2u);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr8((r1 + 0x1f6u), r2);
L_0029b140:;
    r1 = _cfg_rd32((r0 + 0x68u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b164; }
    r3 = _cfg_rd32(r1);
    r3 = (r3) & ~(0x2u);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr8((r1 + 0x1f6u), r2);
L_0029b164:;
    r0 = _cfg_rd32((r0 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b188; }
    r1 = _cfg_rd32(r0);
    r1 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r2);
L_0029b188:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029bb8c, 144)
extern "C" u32 __h18_lift_0029bb8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bb8c");
extern "C" u32 __h18_lift_0029bb8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x0u;
    r3 = _cfg_rd32(r1);
    r3 = (r3) | (0x2u);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr8((r1 + 0x1f6u), r2);
    r1 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029bbd0; }
    r3 = _cfg_rd32(r1);
    r3 = (r3) | (0x2u);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr8((r1 + 0x1f6u), r2);
L_0029bbd0:;
    r1 = _cfg_rd32((r0 + 0x68u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029bbf4; }
    r3 = _cfg_rd32(r1);
    r3 = (r3) | (0x2u);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr8((r1 + 0x1f6u), r2);
L_0029bbf4:;
    r0 = _cfg_rd32((r0 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029bc18; }
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r2);
L_0029bc18:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d888, 148)
extern "C" u32 __h18_lift_0015d888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d888");
extern "C" u32 __h18_lift_0015d888(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r1 = _cfg_rd32(r0);
    r12 = 0x0u;
    r3 = r12;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1 + 0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r1); }
    if (Z) { r2 = r3; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r4 = _cfg_rd32((r2 + 0x8u));
    r1 = (r2) + (0x8u);
    r0 = (r0) & (0xffu);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r4); }
    if (Z) { r1 = r3; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0015d8fc; }
    r0 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x20000004u, N, Z, C, V);
    if (!Z) { goto L_0015d8f4; }
    r0 = _cfg_rd32((r1 + 0x1cu));
    r1 = (r1 + 0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r0) + (r1); }
    r1 = r3;
L_0015d8f4:;
    r0 = _cfg_rd32((r1 + 0x28u));
    r12 = (r0) - (0x1u);
L_0015d8fc:;
    r0 = (r2) + (0x10u);
    r2 = (r12 << 28u);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) & ~(0xf0000u);
    r1 = (r1) | ((r2 >> 12u));
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a691c, 148)
extern "C" u32 __h18_lift_002a691c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a691c");
extern "C" u32 __h18_lift_002a691c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r2 = _cfg_rd32(r0);
    r12 = 0x0u;
    { u32 _a = (r2 + 0x28u); u32 _wb = (r2 + 0x28u); r3 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    r3 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    if (Z) { r2 = r12; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r3 = _cfg_rd32((r3 + 0x24u));
    if (!Z) { r2 = (r2) + (0x1cu); }
    r3 = (r2) + ((r3 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r12; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r0) + (0x1cu); }
    if (Z) { r2 = 0x0u; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { goto L_002a69a8; }
L_002a6974:;
    r0 = _cfg_rd32((r2 + 0xcu));
    r4 = (r2) + (0xcu);
    r2 = (r2) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r4); }
    if (Z) { r0 = r12; }
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x20000009u, N, Z, C, V);
    if (!Z) { r4 = (r4) - (0x10u); }
    if (!Z) { r4 = _cfg_sub_f(r4, 0x20000001u, N, Z, C, V); }
    if (Z) { _cfg_wr32((r0 + 0x30u), r1); }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_002a6974; }
L_002a69a8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026a86c, 152)
extern "C" u32 __h18_lift_0026a86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a86c");
extern "C" u32 __h18_lift_0026a86c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x38u));
    r3 = 0x5u;
    r2 = (((r0 << 12u)) >= 32u ? 0u : ((r2) << (((r0 << 12u)) & 31u)));
    (void)_cfg_sub_f(r3, (r2 >> 28u), N, Z, C, V);
    if (!Z) { r3 = 0x6u; }
    if (!Z) { (void)_cfg_sub_f(r3, (r2 >> 28u), N, Z, C, V); }
    if (!Z) { goto L_0026a8fc; }
    r2 = _cfg_rd8((r1 + 0x23u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0026a8a4; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { goto L_0026a8c0; }
    goto L_0026a8fc;
L_0026a8a4:;
    r1 = _cfg_rd32((r1 + 0x28u));
    r0 = (((r0 << 16u)) >= 32u ? 0u : ((r0) << (((r0 << 16u)) & 31u)));
    r1 = (((r1 << 15u)) >= 32u ? 0u : ((r1) << (((r1 << 15u)) & 31u)));
    r1 = (((r1 >> 27u)) >= 32u ? 0u : ((r1) >> (((r1 >> 27u)) & 31u)));
    (void)_cfg_sub_f(r1, (r0 >> 27u), N, Z, C, V);
    if (Z) { goto L_0026a8f4; }
    goto L_0026a8fc;
L_0026a8c0:;
    r0 = (r0) & (0xf800u);
    (void)_cfg_sub_f(r0, 0xa000u, N, Z, C, V);
    if (!Z) { goto L_0026a8fc; }
    r0 = _cfg_rd16((r1 + 0x36u));
    r2 = (((r0 << 20u)) >= 32u ? 0u : ((r2) << (((r0 << 20u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0026a8e8; }
    r1 = 0xfa000000u;
    (void)_cfg_sub_f(r1, (r0 << 20u), N, Z, C, V);
    if (!Z) { goto L_0026a8f4; }
    goto L_0026a8fc;
L_0026a8e8:;
    r0 = _cfg_rd8((r1 + 0x43u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026a8fc; }
L_0026a8f4:;
    r0 = 0x1u;
    return r0;
L_0026a8fc:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003617ec, 156)
extern "C" u32 __h18_lift_003617ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003617ec");
extern "C" u32 __h18_lift_003617ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd16((r0 + 0x20u)); }
    if (Z) { goto L_0036180c; }
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (C) { r0 = (~(0x0u)); }
    if (!C) { r0 = 0x0u; }
    return r0;
L_0036180c:;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = _cfg_rd16((r0 + 0x22u));
    r5 = 0x53u;
    r12 = 0x5u;
    r12 = (r12) + ((r3 << 1u));
    r4 = (r4) * (r5);
    r3 = 0x3u;
    r12 = (r12) & ~(0x3u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r3 = (r3) + ((r4 << 1u));
    r3 = (r3) & ~(0x3u);
    r3 = (r3) + (r12);
    if (!Z) { r3 = (r3) + (0x44u); }
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (0xa400u); }
    if (!Z) { r3 = (r3) + (0x6cu); }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r1 = r12;
    if (!Z) { r1 = (r12) + (0x44u); }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r1 = (r1) + (0xa400u); }
    if (!Z) { r1 = (r1) + (0x6cu); }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (C) { r1 = r3; }
    r0 = (r1) + (0xf00u);
    r0 = (r0) + (0xffu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (((r0 >> 12u)) >= 32u ? 0u : ((r0) >> (((r0 >> 12u)) & 31u)));
    r0 = (((r0 << 12u)) >= 32u ? 0u : ((r0) << (((r0 << 12u)) & 31u)));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037af88, 156)
extern "C" u32 __h18_lift_0037af88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037af88");
extern "C" u32 __h18_lift_0037af88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x254u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    return r0;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    { u32 _b = sp;
    r4 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    if (Z) { r0 = 0x4u; }
    if (Z) { goto L_0037b018; }
    r0 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r12 + 0x52cu), r0);
    r0 = _cfg_rd32((r2 + 0x4u));
    _cfg_wr32((r12 + 0x530u), r0);
    r0 = _cfg_rd32((r3 + 0x4u));
    _cfg_wr32((r12 + 0x540u), r0);
    r0 = _cfg_rd8(r4);
    _cfg_wr8((r12 + 0x550u), r0);
    r0 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r12 + 0x534u), r0);
    r0 = _cfg_rd32((r3 + 0xcu));
    _cfg_wr32((r12 + 0x544u), r0);
    r0 = _cfg_rd8((r4 + 0x1u));
    _cfg_wr8((r12 + 0x551u), r0);
    r0 = _cfg_rd32((r2 + 0x14u));
    _cfg_wr32((r12 + 0x538u), r0);
    r0 = _cfg_rd32((r3 + 0x14u));
    _cfg_wr32((r12 + 0x548u), r0);
    r0 = _cfg_rd8((r4 + 0x2u));
    _cfg_wr8((r12 + 0x552u), r0);
    r0 = _cfg_rd32((r2 + 0x1cu));
    _cfg_wr32((r12 + 0x53cu), r0);
    r0 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r12 + 0x54cu), r0);
    r0 = _cfg_rd8((r4 + 0x3u));
    _cfg_wr8((r12 + 0x553u), r0);
    r0 = 0x2u;
L_0037b018:;
    _cfg_wr8((r12 + 0x554u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eabdc, 156)
extern "C" u32 __h18_lift_003eabdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eabdc");
extern "C" u32 __h18_lift_003eabdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eac70; }
    r2 = _cfg_rd32((r1 + 0x8u));
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eac70; }
    r2 = _cfg_rd32((r1 + 0x18u));
    r3 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eac70; }
    r2 = _cfg_rd32((r1 + 0x1cu));
    r3 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eac70; }
    r2 = _cfg_rd32((r1 + 0x20u));
    r3 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eac70; }
    r2 = _cfg_rd32((r1 + 0x24u));
    r3 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eac70; }
    r2 = _cfg_rd32((r1 + 0x28u));
    r3 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eac70; }
    r2 = _cfg_rd32((r1 + 0x2cu));
    r3 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eac70; }
    r1 = _cfg_rd32((r1 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003eac74; }
L_003eac70:;
    r0 = 0x0u;
L_003eac74:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00155854, 164)
extern "C" u32 __h18_lift_00155854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155854");
extern "C" u32 __h18_lift_00155854(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001558a0; }
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r2 = _cfg_rd32(_a); r0 = _wb; }
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = r1; }
    if (!Z) { r0 = (r0) + (r2); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_00155890; }
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r2) + (r0); }
L_00155890:;
    r0 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_001558a4; }
L_001558a0:;
    r0 = 0x0u;
L_001558a4:;
    return r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = (r0 << 1u);
    r0 = _cfg_rd32(sp);
    sp = (sp) + (0x8u);
    r0 = (r0) | ((r1 << 11u)); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x4u; }
    r2 = (r1 >> 21u); _cfg_logic_f(r2, N, Z);
    r2 = 0x7ffu;
    if (!Z) { r0 = (r0) | (0x1u); }
    (void)_cfg_sub_f(r2, (r1 >> 21u), N, Z, C, V);
    if (Z) { r0 = (r0) | (0x2u); }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x5u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00225dac, 164)
extern "C" u32 __h18_lift_00225dac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225dac");
extern "C" u32 __h18_lift_00225dac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = (r0) + (0x1400u);
    r12 = (r12) + (0x14u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r2 = _cfg_rd32((r12 + 0x14u));
    r3 = 0x0u;
    r0 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z) { goto L_00225e40; }
L_00225dcc:;
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z) { goto L_00225de0; }
    r0 = _cfg_rd32((r0 + 0x18u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_00225de0:;
    r2 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225e00; }
L_00225dec:;
    r0 = r2;
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00225dec; }
    goto L_00225e30;
L_00225e00:;
    r2 = _cfg_rd32((r0 + 0x4u));
    r5 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_00225e24; }
L_00225e10:;
    r0 = r2;
    r2 = _cfg_rd32((r2 + 0x4u));
    r4 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { goto L_00225e10; }
L_00225e24:;
    r4 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { r0 = r2; }
L_00225e30:;
    r2 = _cfg_rd32((r12 + 0x14u));
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_00225dcc; }
L_00225e40:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return r0;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026e9d8, 164)
extern "C" u32 __h18_lift_0026e9d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0026e9d8");
extern "C" u32 __h18_lift_0026e9d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r3 = (r0) + (0x4u);
    s[0] = _cfg_rd32(r1);
    s[2] = _cfg_rd32((r1 + 0x10u));
    s[3] = _cfg_rd32((r1 + 0x20u));
    s[19] = _cfg_rd32((r1 + 0x30u));
    s[18] = _cfg_rd32((r1 + 0x4u));
    s[15] = _cfg_rd32((r1 + 0x34u));
    s[16] = _cfg_rd32((r1 + 0x24u));
    s[17] = _cfg_rd32((r1 + 0x14u));
    s[14] = _cfg_rd32((r1 + 0x8u));
    s[11] = _cfg_rd32((r1 + 0x38u));
    s[12] = _cfg_rd32((r1 + 0x28u));
    s[13] = _cfg_rd32((r1 + 0x18u));
    s[10] = _cfg_rd32((r1 + 0xcu));
    s[8] = _cfg_rd32((r1 + 0x3cu));
    s[7] = _cfg_rd32((r1 + 0x2cu));
    s[9] = _cfg_rd32((r1 + 0x1cu));
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    r2 = _b + 4u;
    }
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[18]) * _cfg_f32(s[4])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[17]) * _cfg_f32(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[16]) * _cfg_f32(s[4])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[15]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[14]) * _cfg_f32(s[5])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[13]) * _cfg_f32(s[5])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[12]) * _cfg_f32(s[5])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[11]) * _cfg_f32(s[5])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[10]) * _cfg_f32(s[6])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[9]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[7]) * _cfg_f32(s[6])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[8]) * _cfg_f32(s[6])));
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b43b0, 164)
extern "C" u32 __h18_lift_002b43b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b43b0");
extern "C" u32 __h18_lift_002b43b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r12 = _cfg_rd32((r1 + 0x10u));
    r1 = (r1 + 0x10u);
    r4 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r4 = (r4) + (r1);
    r1 = (r1) - (0x1u);
    r4 = (r4) - (0x1u);
    r1 = (r4) & ~(r1);
    r3 = (r1) + ((r3 << 2u));
    r1 = (r12 << 2u);
    r12 = _cfg_rd32((r0 + 0x4u));
    r3 = (r3) + (r12);
    r12 = (r12) - (0x1u);
    r3 = (r3) - (0x1u);
    r3 = (r3) & ~(r12);
    r12 = _cfg_rd32((r0 + 0x4u));
    r3 = (r3) + (r1);
    r3 = (r3) + (r12);
    r12 = (r12) - (0x1u);
    r3 = (r3) - (0x1u);
    r3 = (r3) & ~(r12);
    r12 = _cfg_rd32((r0 + 0x4u));
    r3 = (r3) + (r1);
    r3 = (r3) + (r12);
    r12 = (r12) - (0x1u);
    r3 = (r3) - (0x1u);
    r3 = (r3) & ~(r12);
    r3 = (r3) + (r1);
    _cfg_wr32(r0, r3);
    if (Z) { goto L_002b444c; }
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = (r3) + (r2);
    r2 = (r2) - (0x1u);
    r3 = (r3) - (0x1u);
    r2 = (r3) & ~(r2);
    r1 = (r1) + (r2);
    _cfg_wr32(r0, r1);
L_002b444c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eacb4, 172)
extern "C" u32 __h18_lift_003eacb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eacb4");
extern "C" u32 __h18_lift_003eacb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003ead58; }
    r2 = _cfg_rd32((r1 + 0x8u));
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003ead58; }
    r2 = _cfg_rd32((r1 + 0x18u));
    r3 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003ead58; }
    r2 = _cfg_rd32((r1 + 0x1cu));
    r3 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003ead58; }
    r2 = _cfg_rd32((r1 + 0x20u));
    r3 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003ead58; }
    r2 = _cfg_rd32((r1 + 0x24u));
    r3 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003ead58; }
    r2 = _cfg_rd32((r1 + 0x28u));
    r3 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003ead58; }
    r2 = _cfg_rd32((r1 + 0x2cu));
    r3 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003ead58; }
    r2 = _cfg_rd32((r1 + 0x30u));
    r3 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003ead58; }
    r1 = _cfg_rd32((r1 + 0x34u));
    r0 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003ead5c; }
L_003ead58:;
    r0 = 0x0u;
L_003ead5c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00245908, 184)
extern "C" u32 __h18_lift_00245908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245908");
extern "C" u32 __h18_lift_00245908(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r0);
    r0 = (r0 + 0x200u);
    _cfg_logic_f((r2) & (0x10u), N, Z);
    if (Z) { goto L_00245930; }
    r2 = _cfg_rd16s((r0 + 0x20u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd16s((r0 + 0x22u)); }
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_002459b8; }
    goto L_002459b0;
L_00245930:;
    r2 = _cfg_rd16s((r0 + 0x28u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_00245944; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00245950; }
L_00245944:;
    r2 = _cfg_rd16s((r0 + 0x2au));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_002459b0; }
L_00245950:;
    r2 = _cfg_rd16s((r0 + 0x30u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { r2 = _cfg_rd16s((r0 + 0x32u)); }
    if (Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (Z) { goto L_002459b0; }
    r2 = _cfg_rd16s((r0 + 0x38u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { r2 = _cfg_rd16s((r0 + 0x3au)); }
    if (Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (Z) { goto L_002459b0; }
    r2 = _cfg_rd16s((r0 + 0x40u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { r2 = _cfg_rd16s((r0 + 0x42u)); }
    if (Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (Z) { goto L_002459b0; }
    r2 = _cfg_rd16s((r0 + 0x48u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd16s((r0 + 0x4au)); }
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_002459b8; }
L_002459b0:;
    r0 = 0x1u;
    return r0;
L_002459b8:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bc0b4, 188)
extern "C" u32 __h18_lift_002bc0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc0b4");
extern "C" u32 __h18_lift_002bc0b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V); }
    if (Z) { goto L_002bc0f8; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_002bc0fc; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_002bc128; }
    s[0] = _cfg_rd32((r0 + 0xcu));
    r1 = (r0) + (0x10u);
    { u32 _b = r0;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    s[7] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    s[5] = _cfg_u32((-_cfg_f32(s[5])));
    s[7] = _cfg_u32((-_cfg_f32(s[7])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[6] = _cfg_u32((-_cfg_f32(s[6])));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    _cfg_wr32(_b + 16u, s[5]);
    _cfg_wr32(_b + 20u, s[6]);
    _cfg_wr32(_b + 24u, s[7]);
    }
L_002bc0f8:;
    return r0;
L_002bc0fc:;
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
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])));
    s[7] = _cfg_u32((-_cfg_f32(s[7])));
    s[4] = _cfg_u32((-_cfg_f32(s[4])));
    s[5] = _cfg_u32((-_cfg_f32(s[5])));
    s[6] = _cfg_u32((-_cfg_f32(s[6])));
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
    return r0;
L_002bc128:;
    r1 = (r0) + (0x10u);
    s[4] = _cfg_rd32((r0 + 0x1cu));
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_rd32(r0);
    s[4] = _cfg_u32((-_cfg_f32(s[4])));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r0) + (0x8u);
    { u32 _b = r1;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x14u), s[3]);
    r1 = (r0) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    r1 = (r0) + (0x18u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[6]);
    _cfg_wr32(_b + 4u, s[7]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022b90c, 196)
extern "C" u32 __h18_lift_0022b90c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022b90c");
extern "C" u32 __h18_lift_0022b90c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x20u));
    _cfg_logic_f((r3) & (0x1000u), N, Z);
    if (Z) { goto L_0022b9cc; }
    r1 = (r0) + (0x88u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { r3 = (r3) & ~(0x1000u); }
    s[0] = r1;
    _cfg_wr32((r0 + 0x88u), r1);
    if (Z) { _cfg_wr32((r0 + 0x20u), r3); }
    r3 = (r0) + (0x80u);
    s[1] = r2;
    { u32 _b = r3;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    }
    s[10] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[12] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[6] = _cfg_rd32((r0 + 0x6cu));
    s[4] = _cfg_rd32((r0 + 0x64u));
    s[11] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[5] = _cfg_rd32((r0 + 0x7cu));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[4]));
    s[13] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[5]));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[9] = _cfg_rd32((r0 + 0x68u));
    s[2] = _cfg_rd32((r0 + 0x60u));
    s[3] = _cfg_rd32((r0 + 0x78u));
    s[15] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) - _cfg_f32(s[2]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[3]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[11]));
    s[14] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[11] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[13]));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[10]));
    s[10] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[12]));
    s[8] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[10]) / _cfg_f32(s[15]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[6] = _cfg_u32(_cfg_f32(s[11]) / _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x70u), s[0]);
    s[3] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[5]));
    s[7] = _cfg_u32(_cfg_f32(s[9]) / _cfg_f32(s[14]));
    _cfg_wr32((r0 + 0x74u), s[3]);
    r0 = (r0) + (0x58u);
    s[1] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[4]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
L_0022b9cc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0032b3e8, 196)
extern "C" u32 __h18_lift_0032b3e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0032b3e8");
extern "C" u32 __h18_lift_0032b3e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0x6au));
    r0 = 0x0u;
    _cfg_logic_f((r2) & (0x7fu), N, Z);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0032b43c; }
    r2 = (r2) & (0x7fu);
    (void)_cfg_sub_f(r2, 0xcu, N, Z, C, V);
    if (Z) { goto L_0032b440; }
    (void)_cfg_sub_f(r2, 0xdu, N, Z, C, V);
    if (Z) { goto L_0032b470; }
    (void)_cfg_sub_f(r2, 0x12u, N, Z, C, V);
    if (Z) { goto L_0032b47c; }
    (void)_cfg_sub_f(r2, 0xeu, N, Z, C, V);
    if (Z) { r0 = r1; }
    if (Z) { goto L_0032b43c; }
    (void)_cfg_sub_f(r2, 0x15u, N, Z, C, V);
    if (Z) { goto L_0032b498; }
    r3 = 0x1u;
    r2 = ((r2) >= 32u ? 0u : ((r3) << ((r2) & 31u)));
    _cfg_logic_f((r1) & (r2), N, Z);
    if (!Z) { r0 = ((r2) & 0xFFFFu); }
L_0032b43c:;
    return r0;
L_0032b440:;
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { r0 = 0x20u; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { r0 = (r0) | (0x40u); }
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (!Z) { r0 = (r0) | (0x80u); }
    _cfg_logic_f((r1) & (0x100u), N, Z);
    if (!Z) { r0 = (r0) | (0x100u); }
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (Z) { goto L_0032b43c; }
L_0032b468:;
    r0 = (r0) | (0x200u);
    return r0;
L_0032b470:;
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (!Z) { r0 = 0x80u; }
    return r0;
L_0032b47c:;
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { r0 = 0x40u; }
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (!Z) { r0 = (r0) | (0x80u); }
    _cfg_logic_f((r1) & (0x100u), N, Z);
    if (!Z) { r0 = (r0) | (0x100u); }
    return r0;
L_0032b498:;
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { r0 = 0x20u; }
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (!Z) { goto L_0032b468; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037377c, 204)
extern "C" u32 __h18_lift_0037377c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037377c");
extern "C" u32 __h18_lift_0037377c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x274u;
    r0 = 0x0u;
    r12 = _cfg_rd32((r12 + 0x10u));
    (void)_cfg_sub_f(r12, 0x6u, N, Z, C, V);
    if (!C) { switch (r12) { case 0u: goto L_00373840; case 1u: goto L_003737b0; case 2u: goto L_003737c0; case 3u: goto L_003737e8; case 4u: goto L_0037380c; case 5u: goto L_0037381c; default: break; } }
    goto L_00373840;
L_003737b0:;
    r0 = _cfg_rd32(r1);
    _cfg_wr32((r0 + 0x18u), r2);
    r0 = (r2) + (0x24u);
L_003737bc:;
    return r0;
L_003737c0:;
    r1 = _cfg_rd32(r1);
    r12 = _cfg_rd32((r1 + 0x20u));
    _cfg_wr32((r1 + 0x18u), r2);
    r1 = (r3) + ((r12 << 2u));
    r1 = (r1) + (r2);
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003737bc; }
L_003737e0:;
    r0 = (r2) + (r1);
    return r0;
L_003737e8:;
    r1 = _cfg_rd32(r1);
    r12 = _cfg_rd32((r1 + 0x20u));
    _cfg_wr32((r1 + 0x18u), r2);
    r1 = (r3) + ((r12 << 2u));
    r1 = (r1) + (r2);
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003737bc; }
    goto L_003737e0;
L_0037380c:;
    r0 = _cfg_rd32(r1);
    _cfg_wr32((r0 + 0x18u), r2);
    r0 = (r2) + (0x12cu);
    return r0;
L_0037381c:;
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32((r0 + 0x18u), r2);
    r0 = 0x16cu;
    r3 = (r1) + ((r1 << 1u));
    r1 = (r3) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 3u));
    r0 = (r0) + (r2);
    return r0;
L_00373840:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a2a2c, 208)
extern "C" u32 __h18_lift_002a2a2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2a2c");
extern "C" u32 __h18_lift_002a2a2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    { u32 _b = r1;
    r11 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    r1 = _b + 8u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r5);
    r0 = _b + 16u;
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

// DECOMP_FUNC(0x003bc204, 208)
extern "C" u32 __h18_lift_003bc204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003bc204");
extern "C" u32 __h18_lift_003bc204(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd16((r1 + 0xcu));
    _cfg_wr32(r0, r2);
    r2 = _cfg_rd16((r1 + 0xeu));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd16((r1 + 0x10u));
    _cfg_wr32((r0 + 0x8u), r2);
    r2 = _cfg_rd16((r1 + 0x12u));
    _cfg_wr32((r0 + 0xcu), r2);
    r2 = _cfg_rd16((r1 + 0x14u));
    _cfg_wr32((r0 + 0x10u), r2);
    r2 = _cfg_rd16((r1 + 0x16u));
    _cfg_wr32((r0 + 0x14u), r2);
    r2 = 0x0u;
    _cfg_wr8((r0 + 0x38u), r2);
    r3 = _cfg_rd8((r1 + 0x4u));
    _cfg_wr8((r0 + 0x1fu), r3);
    r3 = _cfg_rd8((r1 + 0x5u));
    _cfg_wr8((r0 + 0x20u), r3);
    r3 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r0 + 0x24u), r3);
    r3 = _cfg_rd32((r0 + 0x18u));
    r3 = (r3) | (0x40000000u);
    _cfg_wr32((r0 + 0x18u), r3);
    r12 = _cfg_rd32(r1);
    r12 = (((r12 << 27u)) >= 32u ? 0u : ((r12) << (((r12 << 27u)) & 31u)));
    r12 = (((r12 >> 29u)) >= 32u ? 0u : ((r12) >> (((r12 >> 29u)) & 31u)));
    r12 = (r12) - (0x1u);
    _cfg_wr8((r0 + 0x1eu), r12);
    r12 = _cfg_rd32(r1);
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (!Z) { r3 = (r3) | (0x10000u); }
    if (!Z) { _cfg_wr32((r0 + 0x18u), r3); }
    r3 = _cfg_rd32(r1);
    _cfg_logic_f((r3) & (0x2u), N, Z);
    if (Z) { goto L_003bc29c; }
    r3 = _cfg_rd32((r0 + 0x18u));
    r3 = (r3) | (0x20000u);
    _cfg_wr32((r0 + 0x18u), r3);
L_003bc29c:;
    r3 = _cfg_rd16((r1 + 0x18u));
    _cfg_wr16((r0 + 0x50u), r3);
    r1 = _cfg_rd16((r1 + 0x1au));
    _cfg_wr16((r0 + 0x52u), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr16((r0 + 0x28u), r2);
    _cfg_wr16((r0 + 0x2au), r2);
    r1 = (r1) & ~(0x3cu);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr8((r0 + 0x2cu), r2);
    _cfg_wr8((r0 + 0x2du), r2);
    _cfg_wr8((r0 + 0x2eu), r2);
    _cfg_wr8((r0 + 0x2fu), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ea174, 216)
extern "C" u32 __h18_lift_003ea174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ea174");
extern "C" u32 __h18_lift_003ea174(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ea198; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003ea1dc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003ea240; }
    goto L_003ea200;
L_003ea198:;
    s[1] = _cfg_rd32((r1 + 0x10u));
    s[0] = _cfg_rd32(r2);
    r0 = (r1) + (0x10u);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003ea1c4; }
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_rd32((r2 + 0x4u));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_003ea240; }
L_003ea1c4:;
    s[1] = _cfg_rd32((r2 + 0x4u));
    r0 = (r1) + (0x10u);
    r2 = 0x1u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr8((r1 + 0x24u), r2);
    goto L_003ea240;
L_003ea1dc:;
    s[0] = _cfg_rd32(r2);
    s[1] = _cfg_rd32((r1 + 0x18u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_003ea240; }
    _cfg_wr32((r1 + 0x18u), s[0]);
    r2 = 0x1u;
    _cfg_wr8((r1 + 0x24u), r2);
    goto L_003ea240;
L_003ea200:;
    s[1] = _cfg_rd32((r1 + 0x1cu));
    s[0] = _cfg_rd32(r2);
    r0 = (r1) + (0x1cu);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003ea22c; }
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_rd32((r2 + 0x4u));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_003ea240; }
L_003ea22c:;
    s[1] = _cfg_rd32((r2 + 0x4u));
    r0 = (r1) + (0x1cu);
    r2 = 0x1u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr8((r1 + 0x24u), r2);
L_003ea240:;
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x24u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a5078, 228)
extern "C" u32 __h18_lift_002a5078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a5078");
extern "C" u32 __h18_lift_002a5078(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[3] = _cfg_rd32((r1 + 0xcu));
    s[7] = _cfg_rd32((r1 + 0x1cu));
    s[11] = _cfg_rd32((r1 + 0x2cu));
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    s[15] = _cfg_rd32(_b + 12u);
    r2 = _b + 16u;
    }
    s[20] = _cfg_rd32(r1);
    s[21] = _cfg_rd32((r1 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[20]));
    s[2] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[20]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[15]) * _cfg_f32(s[20])));
    s[20] = _cfg_rd32((r1 + 0x20u));
    s[4] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[21]));
    s[5] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[21]));
    s[6] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[21]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[15]) * _cfg_f32(s[21])));
    { u32 _b = r2;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    s[19] = _cfg_rd32(_b + 12u);
    r2 = _b + 16u;
    }
    s[21] = _cfg_rd32((r1 + 0x4u));
    s[8] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[20]));
    s[9] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[20]));
    s[10] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[20]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[15]) * _cfg_f32(s[20])));
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    s[15] = _cfg_rd32(_b + 12u);
    }
    s[20] = _cfg_rd32((r1 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[21])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[17]) * _cfg_f32(s[21])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[18]) * _cfg_f32(s[21])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[19]) * _cfg_f32(s[21])));
    s[21] = _cfg_rd32((r1 + 0x24u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[16]) * _cfg_f32(s[20])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[17]) * _cfg_f32(s[20])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[18]) * _cfg_f32(s[20])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[19]) * _cfg_f32(s[20])));
    s[20] = _cfg_rd32((r1 + 0x8u));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[16]) * _cfg_f32(s[21])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[17]) * _cfg_f32(s[21])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[18]) * _cfg_f32(s[21])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[19]) * _cfg_f32(s[21])));
    s[21] = _cfg_rd32((r1 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[12]) * _cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[13]) * _cfg_f32(s[20])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[14]) * _cfg_f32(s[20])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[15]) * _cfg_f32(s[20])));
    s[20] = _cfg_rd32((r1 + 0x28u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[12]) * _cfg_f32(s[21])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[13]) * _cfg_f32(s[21])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[14]) * _cfg_f32(s[21])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[15]) * _cfg_f32(s[21])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[12]) * _cfg_f32(s[20])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[13]) * _cfg_f32(s[20])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[14]) * _cfg_f32(s[20])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[15]) * _cfg_f32(s[20])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = r0;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    r1 = _b + 16u;
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    _cfg_wr32(_b + 16u, s[8]);
    _cfg_wr32(_b + 20u, s[9]);
    _cfg_wr32(_b + 24u, s[10]);
    _cfg_wr32(_b + 28u, s[11]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001700cc, 232)
extern "C" u32 __h18_lift_001700cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001700cc");
extern "C" u32 __h18_lift_001700cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r12);
    _cfg_wr32(sp + 4u, lr);
    r7 = _cfg_rd32((r11 - 0x400u));
    r12 = _cfg_rd8((r11 - 0x401u));
    lr = (r7) & (0xffu);
    r9 = _cfg_rd8((r11 - 0x1u));
    r4 = (r7 << 16u);
    r4 = (r4 >> 24u);
    r5 = (r12) + ((lr << 1u));
    r8 = (r9) + ((r12 << 1u));
    r8 = (r8) + (lr);
    r6 = (r7 << 8u);
    r6 = (r6 >> 24u);
    lr = (lr) + ((r4 << 1u));
    r5 = (r5) + (r4);
    r4 = (r4) + ((r6 << 1u));
    r7 = (r4) + ((r7 >> 24u));
    r5 = (r5) + (0x2u);
    lr = (lr) + (r6);
    r8 = (r8) + (0x2u);
    r8 = _cfg_asr32(r8, 2u);
    lr = (lr) + (0x2u);
    r5 = _cfg_asr32(r5, 2u);
    r4 = (r8) | ((r5 << 8u));
    lr = _cfg_asr32(lr, 2u);
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r4 = (r4) | ((lr << 16u));
    r7 = (r4) | ((r7 << 24u));
    _cfg_wr32(r11, r7);
    r7 = _cfg_rd8((r11 + 0x3ffu));
    r4 = (r7) + ((r9 << 1u));
    r12 = (r4) + (r12);
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r4 = (r12) | ((r8 << 8u));
    r4 = (r4) | ((r5 << 16u));
    lr = (r4) | ((lr << 24u));
    _cfg_wr32((r11 + 0x400u), lr);
    r11 = (r11 + 0x400u);
    lr = _cfg_rd8((r11 + 0x3ffu));
    r4 = (lr) + ((r7 << 1u));
    r9 = (r4) + (r9);
    r9 = (r9) + (0x2u);
    r9 = _cfg_asr32(r9, 2u);
    r4 = (r9) | ((r12 << 8u));
    r4 = (r4) | ((r8 << 16u));
    r4 = (r4) | ((r5 << 24u));
    _cfg_wr32((r11 + 0x400u), r4);
    r11 = (r11 + 0x400u);
    r4 = _cfg_rd8((r11 + 0x3ffu));
    lr = (r4) + ((lr << 1u));
    r7 = (lr) + (r7);
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r7 = (r7) | ((r9 << 8u));
    r7 = (r7) | ((r12 << 16u));
    r7 = (r7) | ((r8 << 24u));
    _cfg_wr32((r11 + 0x400u), r7);
    r11 = (r11) - (0x800u);
    r12 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001766cc, 232)
extern "C" u32 __h18_lift_001766cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001766cc");
extern "C" u32 __h18_lift_001766cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r12);
    _cfg_wr32(sp + 4u, lr);
    r7 = _cfg_rd32((r11 - 0x100u));
    r12 = _cfg_rd8((r11 - 0x101u));
    lr = (r7) & (0xffu);
    r9 = _cfg_rd8((r11 - 0x1u));
    r4 = (r7 << 16u);
    r4 = (r4 >> 24u);
    r5 = (r12) + ((lr << 1u));
    r8 = (r9) + ((r12 << 1u));
    r8 = (r8) + (lr);
    r6 = (r7 << 8u);
    r6 = (r6 >> 24u);
    lr = (lr) + ((r4 << 1u));
    r5 = (r5) + (r4);
    r4 = (r4) + ((r6 << 1u));
    r7 = (r4) + ((r7 >> 24u));
    r5 = (r5) + (0x2u);
    lr = (lr) + (r6);
    r8 = (r8) + (0x2u);
    r8 = _cfg_asr32(r8, 2u);
    lr = (lr) + (0x2u);
    r5 = _cfg_asr32(r5, 2u);
    r4 = (r8) | ((r5 << 8u));
    lr = _cfg_asr32(lr, 2u);
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r4 = (r4) | ((lr << 16u));
    r7 = (r4) | ((r7 << 24u));
    _cfg_wr32(r11, r7);
    r7 = _cfg_rd8((r11 + 0xffu));
    r4 = (r7) + ((r9 << 1u));
    r12 = (r4) + (r12);
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r4 = (r12) | ((r8 << 8u));
    r4 = (r4) | ((r5 << 16u));
    lr = (r4) | ((lr << 24u));
    _cfg_wr32((r11 + 0x100u), lr);
    r11 = (r11 + 0x100u);
    lr = _cfg_rd8((r11 + 0xffu));
    r4 = (lr) + ((r7 << 1u));
    r9 = (r4) + (r9);
    r9 = (r9) + (0x2u);
    r9 = _cfg_asr32(r9, 2u);
    r4 = (r9) | ((r12 << 8u));
    r4 = (r4) | ((r8 << 16u));
    r4 = (r4) | ((r5 << 24u));
    _cfg_wr32((r11 + 0x100u), r4);
    r11 = (r11 + 0x100u);
    r4 = _cfg_rd8((r11 + 0xffu));
    lr = (r4) + ((lr << 1u));
    r7 = (lr) + (r7);
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r7 = (r7) | ((r9 << 8u));
    r7 = (r7) | ((r12 << 16u));
    r7 = (r7) | ((r8 << 24u));
    _cfg_wr32((r11 + 0x100u), r7);
    r11 = (r11) - (0x200u);
    r12 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017cccc, 232)
extern "C" u32 __h18_lift_0017cccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017cccc");
extern "C" u32 __h18_lift_0017cccc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r12);
    _cfg_wr32(sp + 4u, lr);
    r7 = _cfg_rd32((r11 - 0x200u));
    r12 = _cfg_rd8((r11 - 0x201u));
    lr = (r7) & (0xffu);
    r9 = _cfg_rd8((r11 - 0x1u));
    r4 = (r7 << 16u);
    r4 = (r4 >> 24u);
    r5 = (r12) + ((lr << 1u));
    r8 = (r9) + ((r12 << 1u));
    r8 = (r8) + (lr);
    r6 = (r7 << 8u);
    r6 = (r6 >> 24u);
    lr = (lr) + ((r4 << 1u));
    r5 = (r5) + (r4);
    r4 = (r4) + ((r6 << 1u));
    r7 = (r4) + ((r7 >> 24u));
    r5 = (r5) + (0x2u);
    lr = (lr) + (r6);
    r8 = (r8) + (0x2u);
    r8 = _cfg_asr32(r8, 2u);
    lr = (lr) + (0x2u);
    r5 = _cfg_asr32(r5, 2u);
    r4 = (r8) | ((r5 << 8u));
    lr = _cfg_asr32(lr, 2u);
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r4 = (r4) | ((lr << 16u));
    r7 = (r4) | ((r7 << 24u));
    _cfg_wr32(r11, r7);
    r7 = _cfg_rd8((r11 + 0x1ffu));
    r4 = (r7) + ((r9 << 1u));
    r12 = (r4) + (r12);
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r4 = (r12) | ((r8 << 8u));
    r4 = (r4) | ((r5 << 16u));
    lr = (r4) | ((lr << 24u));
    _cfg_wr32((r11 + 0x200u), lr);
    r11 = (r11 + 0x200u);
    lr = _cfg_rd8((r11 + 0x1ffu));
    r4 = (lr) + ((r7 << 1u));
    r9 = (r4) + (r9);
    r9 = (r9) + (0x2u);
    r9 = _cfg_asr32(r9, 2u);
    r4 = (r9) | ((r12 << 8u));
    r4 = (r4) | ((r8 << 16u));
    r4 = (r4) | ((r5 << 24u));
    _cfg_wr32((r11 + 0x200u), r4);
    r11 = (r11 + 0x200u);
    r4 = _cfg_rd8((r11 + 0x1ffu));
    lr = (r4) + ((lr << 1u));
    r7 = (lr) + (r7);
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r7 = (r7) | ((r9 << 8u));
    r7 = (r7) | ((r12 << 16u));
    r7 = (r7) | ((r8 << 24u));
    _cfg_wr32((r11 + 0x200u), r7);
    r11 = (r11) - (0x400u);
    r12 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ea084, 240)
extern "C" u32 __h18_lift_003ea084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ea084");
extern "C" u32 __h18_lift_003ea084(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = (r1) + (0xcu);
    (void)_cfg_sub_f(r12, 0x20000000u, N, Z, C, V);
    if (Z) { goto L_003ea0cc; }
    (void)_cfg_sub_f(r12, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_003ea0b0; }
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32(r2);
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003ea108; case 1u: goto L_003ea110; case 2u: goto L_003ea0b0; case 3u: goto L_003ea118; case 4u: goto L_003ea138; case 5u: goto L_003ea158; default: break; } }
L_003ea0b0:;
    return r0;
L_003ea0cc:;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x14u));
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0x4u), r0); }
    if (Z) { goto L_003ea0b0; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0x8u), r0); }
    if (Z) { goto L_003ea0b0; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0x10u), r0); }
    if (Z) { goto L_003ea0b0; }
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0xcu), r0); }
    return r0;
L_003ea108:;
    _cfg_wr32((r1 + 0x4u), s[0]);
    return r0;
L_003ea110:;
    _cfg_wr32((r1 + 0x8u), s[0]);
    return r0;
L_003ea118:;
    r0 = (r1) + (0x10u);
    r1 = _cfg_rd32((r1 + 0x18u));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(r3, s[0]);
    _cfg_wr32((r3 + 0xcu), r1);
    r3 = (r3) + (0x4u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
L_003ea138:;
    s[1] = _cfg_rd32((r1 + 0xcu));
    r1 = (r1) + (0x14u);
    { u32 _b = r1;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(r3, s[1]);
    _cfg_wr32((r3 + 0x4u), s[0]);
    r3 = (r3) + (0x8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    return r0;
L_003ea158:;
    r1 = (r1) + (0xcu);
    s[3] = _cfg_rd32((r2 + 0x4u));
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r3 + 0x8u), s[0]);
    _cfg_wr32((r3 + 0xcu), s[3]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ed7c0, 244)
extern "C" u32 __h18_lift_001ed7c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ed7c0");
extern "C" u32 __h18_lift_001ed7c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd8(r0);
    r0 = (r0 + 0x1u);
    (void)_cfg_sub_f(r3, 0x4cu, N, Z, C, V);
    if (!Z) { goto L_001ed8ac; }
    r3 = _cfg_rd8(r0);
    r0 = (r0 + 0x1u);
    (void)_cfg_sub_f(r3, 0x32u, N, Z, C, V);
    if (!Z) { goto L_001ed8ac; }
    r4 = _cfg_rd16(r0);
    r0 = (r0 + 0x2u);
    r7 = 0x0u;
    r11 = _cfg_rd32(r0);
    r5 = _cfg_rd8((r0 + 0x4u));
    r10 = _cfg_rd8((r0 + 0x3u));
    r8 = r7;
    r11 = _cfg_rev32(r11);
    r6 = _cfg_rd8((r0 + 0x5u));
    r11 = (r11) & ~(0xffu);
    r11 = (r11) | (r10);
    r3 = _cfg_rd8((r0 + 0x6u));
    r12 = _cfg_rd8((r0 + 0x7u));
    r9 = r7;
    r10 = r7;
    lr = (r0) + (0x8u);
    r7 = (((r7 << 24u)) >= 32u ? 0u : ((r7) << (((r7 << 24u)) & 31u)));
    r0 = (((r5 << 24u)) >= 32u ? 0u : ((r0) << (((r5 << 24u)) & 31u)));
    r7 = (r7) | ((r5 >> 8u));
    r5 = (((r9 << 8u)) >= 32u ? 0u : ((r5) << (((r9 << 8u)) & 31u)));
    r0 = (r0) | ((r6 << 16u));
    r8 = (((r8 << 16u)) >= 32u ? 0u : ((r8) << (((r8 << 16u)) & 31u)));
    r5 = (r5) | ((r3 >> 24u));
    r0 = (r0) | ((r3 << 8u));
    r7 = (r7) | (r11);
    r8 = (r8) | ((r6 >> 16u));
    r3 = (r0) | (r12);
    r0 = (r7) | (r8);
    r0 = (r0) | (r5);
    r0 = (r0) | (r10);
    _cfg_wr32((r1 + 0x4u), r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (r0) & ~(0x80000000u); }
    r5 = (((r3 >> 16u)) >= 32u ? 0u : ((r5) >> (((r3 >> 16u)) & 31u)));
    r6 = ((r0) & 0xFFFFu);
    r5 = (r5) | ((r0 << 16u));
    r12 = (((r0 >> 16u)) >= 32u ? 0u : ((r12) >> (((r0 >> 16u)) & 31u)));
    _cfg_wr32(r1, r3);
    r0 = (r12) ^ (0xaa00u);
    r1 = _cfg_rd16(lr);
    r0 = (r0) ^ (0xaau);
    r12 = ((r5) & 0xFFFFu);
    r0 = (r0) ^ (r6);
    r3 = ((r3) & 0xFFFFu);
    r0 = (r0) ^ (r12);
    r4 = _cfg_rev16(r4);
    r1 = _cfg_rev16(r1);
    r0 = (r0) ^ (r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (Z) { r0 = 0x1u; }
    _cfg_wr16(r2, r1);
    if (Z) { goto L_001ed8b0; }
L_001ed8ac:;
    r0 = 0x0u;
L_001ed8b0:;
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

// DECOMP_FUNC(0x0032b4ac, 244)
extern "C" u32 __h18_lift_0032b4ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0032b4ac");
extern "C" u32 __h18_lift_0032b4ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x38u));
    r0 = 0x0u;
    _cfg_logic_f((r2) & (0x7fu), N, Z);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0032b500; }
    r2 = (r2) & (0x7fu);
    (void)_cfg_sub_f(r2, 0xcu, N, Z, C, V);
    if (Z) { goto L_0032b504; }
    (void)_cfg_sub_f(r2, 0xdu, N, Z, C, V);
    if (Z) { goto L_0032b534; }
    (void)_cfg_sub_f(r2, 0x12u, N, Z, C, V);
    if (Z) { goto L_0032b540; }
    (void)_cfg_sub_f(r2, 0xeu, N, Z, C, V);
    if (Z) { r0 = r1; }
    if (Z) { goto L_0032b500; }
    (void)_cfg_sub_f(r2, 0x15u, N, Z, C, V);
    if (Z) { goto L_0032b55c; }
    r3 = 0x1u;
    r2 = ((r2) >= 32u ? 0u : ((r3) << ((r2) & 31u)));
    _cfg_logic_f((r1) & (r2), N, Z);
    if (!Z) { r0 = r2; }
L_0032b500:;
    return r0;
L_0032b504:;
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { r0 = 0x20u; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { r0 = (r0) | (0x40u); }
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (!Z) { r0 = (r0) | (0x80u); }
    _cfg_logic_f((r1) & (0x100u), N, Z);
    if (!Z) { r0 = (r0) | (0x100u); }
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (Z) { goto L_0032b500; }
L_0032b52c:;
    r0 = (r0) | (0x200u);
    return r0;
L_0032b534:;
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (!Z) { r0 = 0x80u; }
    return r0;
L_0032b540:;
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { r0 = 0x40u; }
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (!Z) { r0 = (r0) | (0x80u); }
    _cfg_logic_f((r1) & (0x100u), N, Z);
    if (!Z) { r0 = (r0) | (0x100u); }
    return r0;
L_0032b55c:;
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { r0 = 0x20u; }
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (!Z) { goto L_0032b52c; }
    return r0;
    r1 = _cfg_rd16(r1);
    r0 = _cfg_rd16(r0);
    r0 = (r1) - (r0);
    return r0;
    r2 = _cfg_rd8((r1 + 0x1u));
    r3 = _cfg_rd8((r0 + 0x1u));
    r2 = _cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0x2u)); }
    if (Z) { r1 = _cfg_rd8((r1 + 0x2u)); }
    if (!Z) { r0 = r2; }
    if (Z) { r0 = (r0) - (r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001492a4, 252)
extern "C" u32 __h18_lift_001492a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001492a4");
extern "C" u32 __h18_lift_001492a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r1);
    r2 = _cfg_rd32(r1);
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x1000000u, N, Z, C, V);
    if (Z) { goto L_00149358; }
    if (!Z && (N == V)) { goto L_00149308; }
    (void)_cfg_sub_f(r2, 0x100000u, N, Z, C, V);
    if (Z) { r1 = 0x24u; }
    if (Z) { goto L_0014935c; }
    if (!Z && (N == V)) { goto L_001492ec; }
    (void)_cfg_sub_f(r2, 0x80000000u, N, Z, C, V);
    if (Z) { goto L_00149348; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0xcu; }
    if (Z) { goto L_0014935c; }
    (void)_cfg_sub_f(r2, 0x80000u, N, Z, C, V);
    if (Z) { goto L_00149350; }
    goto L_0014935c;
L_001492ec:;
    (void)_cfg_sub_f(r2, 0x200000u, N, Z, C, V);
    if (Z) { goto L_00149348; }
    (void)_cfg_sub_f(r2, 0x400000u, N, Z, C, V);
    if (Z) { goto L_00149358; }
    (void)_cfg_sub_f(r2, 0x800000u, N, Z, C, V);
    if (!Z) { goto L_0014935c; }
    goto L_00149350;
L_00149308:;
    (void)_cfg_sub_f(r2, 0x10000000u, N, Z, C, V);
    if (Z) { goto L_00149350; }
    if (!Z && (N == V)) { goto L_00149334; }
    (void)_cfg_sub_f(r2, 0x2000000u, N, Z, C, V);
    if (Z) { goto L_00149358; }
    (void)_cfg_sub_f(r2, 0x4000000u, N, Z, C, V);
    if (Z) { r1 = 0x18u; }
    if (Z) { goto L_0014935c; }
    (void)_cfg_sub_f(r2, 0x8000000u, N, Z, C, V);
    if (Z) { goto L_00149350; }
    goto L_0014935c;
L_00149334:;
    (void)_cfg_sub_f(r2, 0x20000000u, N, Z, C, V);
    if (Z) { goto L_00149350; }
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (Z) { r1 = 0x20u; }
    goto L_0014935c;
L_00149348:;
    r1 = 0x1cu;
    goto L_0014935c;
L_00149350:;
    r1 = 0x10u;
    goto L_0014935c;
L_00149358:;
    r1 = 0x14u;
L_0014935c:;
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = 0x4u;
    _cfg_wr32((r0 + 0x4u), r3);
    r12 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (C) { r3 = r12; }
    _cfg_wr32((r0 + 0x8u), r3);
    r3 = _cfg_rd32(r0);
    r3 = (r3) + (0x3u);
    r3 = (r3) & ~(0x3u);
    r1 = (r1) + (r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!C) { r1 = r2; }
    _cfg_wr32((r0 + 0x8u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016ffc4, 264)
extern "C" u32 __h18_lift_0016ffc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ffc4");
extern "C" u32 __h18_lift_0016ffc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r1);
    _cfg_wr32(sp + 4u, r2);
    _cfg_wr32(sp + 8u, r3);
    _cfg_wr32(sp + 12u, r12);
    _cfg_wr32(sp + 16u, lr);
    lr = _cfg_rd32((r11 - 0x400u));
    r3 = _cfg_rd8((r11 - 0x401u));
    r1 = (lr) & (0xffu);
    r7 = (lr >> 24u);
    r2 = (r3) + (r1);
    r2 = (r2) + (0x1u);
    r4 = _cfg_asr32(r2, 1u);
    r2 = (lr << 16u);
    r2 = (r2 >> 24u);
    r12 = (r1) + (r2);
    r12 = (r12) + (0x1u);
    r5 = _cfg_asr32(r12, 1u);
    r12 = (lr << 8u);
    r12 = (r12 >> 24u);
    r6 = (r2) + (r12);
    r6 = (r6) + (0x1u);
    lr = (r12) + (r7);
    lr = (lr) + (0x1u);
    r6 = _cfg_asr32(r6, 1u);
    r8 = (r4) | ((r5 << 8u));
    r8 = (r8) | ((r6 << 16u));
    lr = _cfg_asr32(lr, 1u);
    lr = (r8) | ((lr << 24u));
    _cfg_wr32(r11, lr);
    lr = _cfg_rd8((r11 - 0x1u));
    r9 = (r3) + ((r1 << 1u));
    r9 = (r9) + (r2);
    r8 = (lr) + ((r3 << 1u));
    r8 = (r8) + (r1);
    r1 = (r1) + ((r2 << 1u));
    r2 = (r2) + ((r12 << 1u));
    r1 = (r1) + (r12);
    r8 = (r8) + (0x2u);
    r9 = (r9) + (0x2u);
    r9 = _cfg_asr32(r9, 2u);
    r8 = _cfg_asr32(r8, 2u);
    r1 = (r1) + (0x2u);
    r2 = (r2) + (r7);
    r2 = (r2) + (0x2u);
    r1 = _cfg_asr32(r1, 2u);
    r12 = (r8) | ((r9 << 8u));
    r12 = (r12) | ((r1 << 16u));
    r2 = _cfg_asr32(r2, 2u);
    r2 = (r12) | ((r2 << 24u));
    _cfg_wr32((r11 + 0x400u), r2);
    r11 = (r11 + 0x400u);
    r2 = _cfg_rd8((r11 - 0x1u));
    r3 = (r3) + ((lr << 1u));
    r3 = (r3) + (r2);
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r3 = (r3) | ((r4 << 8u));
    r3 = (r3) | ((r5 << 16u));
    r3 = (r3) | ((r6 << 24u));
    _cfg_wr32((r11 + 0x400u), r3);
    r11 = (r11 + 0x400u);
    r3 = _cfg_rd8((r11 - 0x1u));
    r2 = (lr) + ((r2 << 1u));
    r2 = (r2) + (r3);
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r2 = (r2) | ((r8 << 8u));
    r2 = (r2) | ((r9 << 16u));
    r1 = (r2) | ((r1 << 24u));
    _cfg_wr32((r11 + 0x400u), r1);
    r11 = (r11) - (0x800u);
    r1 = _cfg_rd32(sp + 0u);
    r2 = _cfg_rd32(sp + 4u);
    r3 = _cfg_rd32(sp + 8u);
    r12 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
