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

#ifndef H18_CFG_SEL_HELPERS_H
#define H18_CFG_SEL_HELPERS_H
static inline u32 _cfg_uadd8_ge(u32 a, u32 b, u32& GE) {
    u32 r = 0u, ge = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = ((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu);
        if (s >= 0x100u) ge |= (1u << i);
        r |= ((s & 0xFFu) << (i * 8u));
    }
    GE = ge;
    return r;
}
static inline u32 _cfg_ssub8_ge(u32 a, u32 b, u32& GE) {
    u32 r = 0u, ge = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        s32 d = static_cast<s32>(static_cast<s8>((a >> (i * 8u)) & 0xFFu))
              - static_cast<s32>(static_cast<s8>((b >> (i * 8u)) & 0xFFu));
        if (d >= 0) ge |= (1u << i);
        r |= ((static_cast<u32>(d) & 0xFFu) << (i * 8u));
    }
    GE = ge;
    return r;
}
static inline u32 _cfg_sel(u32 rn, u32 rm, u32 GE) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 lane = ((GE >> i) & 1u) ? ((rn >> (i * 8u)) & 0xFFu) : ((rm >> (i * 8u)) & 0xFFu);
        r |= (lane << (i * 8u));
    }
    return r;
}
#endif



// DECOMP_FUNC(0x001765c4, 264)
extern "C" u32 __h18_lift_001765c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001765c4");
extern "C" u32 __h18_lift_001765c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    lr = _cfg_rd32((r11 - 0x100u));
    r3 = _cfg_rd8((r11 - 0x101u));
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
    _cfg_wr32((r11 + 0x100u), r2);
    r11 = (r11 + 0x100u);
    r2 = _cfg_rd8((r11 - 0x1u));
    r3 = (r3) + ((lr << 1u));
    r3 = (r3) + (r2);
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r3 = (r3) | ((r4 << 8u));
    r3 = (r3) | ((r5 << 16u));
    r3 = (r3) | ((r6 << 24u));
    _cfg_wr32((r11 + 0x100u), r3);
    r11 = (r11 + 0x100u);
    r3 = _cfg_rd8((r11 - 0x1u));
    r2 = (lr) + ((r2 << 1u));
    r2 = (r2) + (r3);
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r2 = (r2) | ((r8 << 8u));
    r2 = (r2) | ((r9 << 16u));
    r1 = (r2) | ((r1 << 24u));
    _cfg_wr32((r11 + 0x100u), r1);
    r11 = (r11) - (0x200u);
    r1 = _cfg_rd32(sp + 0u);
    r2 = _cfg_rd32(sp + 4u);
    r3 = _cfg_rd32(sp + 8u);
    r12 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017cbc4, 264)
extern "C" u32 __h18_lift_0017cbc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017cbc4");
extern "C" u32 __h18_lift_0017cbc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    lr = _cfg_rd32((r11 - 0x200u));
    r3 = _cfg_rd8((r11 - 0x201u));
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
    _cfg_wr32((r11 + 0x200u), r2);
    r11 = (r11 + 0x200u);
    r2 = _cfg_rd8((r11 - 0x1u));
    r3 = (r3) + ((lr << 1u));
    r3 = (r3) + (r2);
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r3 = (r3) | ((r4 << 8u));
    r3 = (r3) | ((r5 << 16u));
    r3 = (r3) | ((r6 << 24u));
    _cfg_wr32((r11 + 0x200u), r3);
    r11 = (r11 + 0x200u);
    r3 = _cfg_rd8((r11 - 0x1u));
    r2 = (lr) + ((r2 << 1u));
    r2 = (r2) + (r3);
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r2 = (r2) | ((r8 << 8u));
    r2 = (r2) | ((r9 << 16u));
    r1 = (r2) | ((r1 << 24u));
    _cfg_wr32((r11 + 0x200u), r1);
    r11 = (r11) - (0x400u);
    r1 = _cfg_rd32(sp + 0u);
    r2 = _cfg_rd32(sp + 4u);
    r3 = _cfg_rd32(sp + 8u);
    r12 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8d58, 268)
extern "C" u32 __h18_lift_003e8d58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8d58");
extern "C" u32 __h18_lift_003e8d58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (!C) { switch (r3) { case 0u: goto L_003e8d8c; case 1u: goto L_003e8d8c; case 2u: goto L_003e8d98; case 3u: goto L_003e8da4; case 4u: goto L_003e8dc4; case 5u: goto L_003e8df0; case 6u: goto L_003e8e0c; case 7u: goto L_003e8e44; default: break; } }
    return r0;
L_003e8d8c:;
    r0 = _cfg_rd32(r2);
L_003e8d90:;
    _cfg_wr32(r1, r0);
    return r0;
L_003e8d98:;
    r0 = _cfg_rd8(r2);
    _cfg_wr8(r1, r0);
    return r0;
L_003e8da4:;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { r3 = _cfg_rd32(r2); }
    if (Z) { _cfg_wr32(r1, r3); }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { r0 = _cfg_rd32((r2 + 0x4u)); }
    if (Z) { _cfg_wr32((r1 + 0x4u), r0); }
    return r0;
L_003e8dc4:;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { r3 = _cfg_rd32(r2); }
    if (Z) { _cfg_wr32(r1, r3); }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { r3 = _cfg_rd32((r2 + 0x4u)); }
    if (Z) { _cfg_wr32((r1 + 0x4u), r3); }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { r0 = _cfg_rd32((r2 + 0x8u)); }
    if (Z) { _cfg_wr32((r1 + 0x8u), r0); }
    return r0;
L_003e8df0:;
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
    r2 = (r2) + (0x20u);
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
L_003e8e0c:;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { r3 = _cfg_rd32(r2); }
    if (Z) { _cfg_wr32(r1, r3); }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { r3 = _cfg_rd32((r2 + 0x4u)); }
    if (Z) { _cfg_wr32((r1 + 0x4u), r3); }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { r3 = _cfg_rd32((r2 + 0x8u)); }
    if (Z) { _cfg_wr32((r1 + 0x8u), r3); }
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { r0 = _cfg_rd32((r2 + 0xcu)); }
    if (Z) { _cfg_wr32((r1 + 0xcu), r0); }
    return r0;
L_003e8e44:;
    r0 = _cfg_rd32(r2);
    r3 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_add_f(r0, r2, N, Z, C, V); }
    if (!Z) { r0 = (r0) - (r1); }
    if (Z) { _cfg_wr32(r1, r3); }
    if (!Z) { goto L_003e8d90; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002eafe4, 272)
extern "C" u32 __h18_lift_002eafe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002eafe4");
extern "C" u32 __h18_lift_002eafe4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x3du, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002eb0ec; case 1u: goto L_002eb0ec; case 2u: goto L_002eb0ec; case 3u: goto L_002eb0e4; case 4u: goto L_002eb0e4; case 5u: goto L_002eb0e4; case 6u: goto L_002eb0e4; case 7u: goto L_002eb0e4; case 8u: goto L_002eb0e4; case 9u: goto L_002eb0e4; case 10u: goto L_002eb0ec; case 11u: goto L_002eb0e4; case 12u: goto L_002eb0e4; case 13u: goto L_002eb0e4; case 14u: goto L_002eb0e4; case 15u: goto L_002eb0ec; case 16u: goto L_002eb0e4; case 17u: goto L_002eb0e4; case 18u: goto L_002eb0e4; case 19u: goto L_002eb0e4; case 20u: goto L_002eb0e4; case 21u: goto L_002eb0e4; case 22u: goto L_002eb0e4; case 23u: goto L_002eb0e4; case 24u: goto L_002eb0e4; case 25u: goto L_002eb0e4; case 26u: goto L_002eb0e4; case 27u: goto L_002eb0e4; case 28u: goto L_002eb0e4; case 29u: goto L_002eb0e4; case 30u: goto L_002eb0e4; case 31u: goto L_002eb0e4; case 32u: goto L_002eb0e4; case 33u: goto L_002eb0e4; case 34u: goto L_002eb0e4; case 35u: goto L_002eb0e4; case 36u: goto L_002eb0e4; case 37u: goto L_002eb0e4; case 38u: goto L_002eb0e4; case 39u: goto L_002eb0ec; case 40u: goto L_002eb0e4; case 41u: goto L_002eb0ec; case 42u: goto L_002eb0ec; case 43u: goto L_002eb0e4; case 44u: goto L_002eb0e4; case 45u: goto L_002eb0e4; case 46u: goto L_002eb0e4; case 47u: goto L_002eb0e4; case 48u: goto L_002eb0e4; case 49u: goto L_002eb0e4; case 50u: goto L_002eb0e4; case 51u: goto L_002eb0e4; case 52u: goto L_002eb0e4; case 53u: goto L_002eb0e4; case 54u: goto L_002eb0e4; case 55u: goto L_002eb0e4; case 56u: goto L_002eb0ec; case 57u: goto L_002eb0ec; case 58u: goto L_002eb0ec; case 59u: goto L_002eb0ec; case 60u: goto L_002eb0e4; default: break; } }
    goto L_002eb0ec;
L_002eb0e4:;
    r0 = 0x0u;
    return r0;
L_002eb0ec:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012d314, 304)
extern "C" u32 __h18_lift_0012d314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d314");
extern "C" u32 __h18_lift_0012d314(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32(r0);
    r3 = (r3) + (r2);
    r2 = (r2) - (0x1u);
    r3 = (r3) - (0x1u);
    r2 = (r3) & ~(r2);
    r3 = (r2) + (0x3cu);
    _cfg_wr32(r0, r3);
    r2 = _cfg_rd32((r1 + 0x20u));
    r2 = (r2) + ((r2 << 1u));
    r12 = (r2 << 2u);
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = (r3) + (r2);
    r2 = (r2) - (0x1u);
    r3 = (r3) - (0x1u);
    r2 = (r3) & ~(r2);
    r2 = (r2) + (r12);
    _cfg_wr32(r0, r2);
    r3 = _cfg_rd32((r1 + 0x24u));
    r2 = (r1) + (0x24u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    r3 = _cfg_rd32((r1 + 0x20u));
    if (Z) { r2 = r6; }
    r4 = (r2) + ((r3 << 2u));
    r3 = _cfg_rd32((r1 + 0x24u));
    r2 = (r1) + (0x24u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r6; }
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { r5 = (r12) - (0x1u); }
    if (Z) { goto L_0012d3f0; }
L_0012d3a4:;
    r8 = _cfg_rd32(r0);
    r3 = _cfg_rd32(r2);
    r8 = (r8) + (r12);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r8 = (r8) - (0x1u);
    if (!Z) { r3 = (r3) + (r2); }
    r8 = (r8) & ~(r5);
    if (Z) { r3 = r6; }
    r8 = (r8) + (0x80u);
    _cfg_wr32(r0, r8);
    r3 = _cfg_rd32((r3 + 0x4u));
    r8 = (r8) + (r12);
    r8 = (r8) - (0x1u);
    r8 = (r8) & ~(r5);
    r3 = (r8) + ((r3 << 2u));
    r2 = (r2) + (0x4u);
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    _cfg_wr32(r0, r3);
    if (!Z) { goto L_0012d3a4; }
L_0012d3f0:;
    r2 = _cfg_rd32((r1 + 0x18u));
    r12 = _cfg_rd32(r0);
    r3 = (r2 << 3u);
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (r3);
    _cfg_wr32(r0, r2);
    r1 = _cfg_rd32((r1 + 0x28u));
    r3 = (r1 << 3u);
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (r1);
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    r1 = (r2) & ~(r1);
    r1 = (r1) + (r3);
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014809c, 328)
extern "C" u32 __h18_lift_0014809c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014809c");
extern "C" u32 __h18_lift_0014809c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r2 = _cfg_rd32((r0 + 0x1cu));
    r3 = 0x0u;
    r1 = r3;
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_001480cc; case 1u: goto L_001480d4; case 2u: goto L_001480dc; case 3u: goto L_001480dc; case 4u: goto L_001480dc; default: break; } }
    goto L_001480e0;
L_001480cc:;
    r1 = 0x4u;
    goto L_001480e0;
L_001480d4:;
    r1 = 0x3u;
    goto L_001480e0;
L_001480dc:;
    r1 = 0x2u;
L_001480e0:;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (C && !Z) { r1 = 0x3u; }
    r2 = 0x0u;
    r1 = (((r1 << 8u)) >= 32u ? 0u : ((r1) << (((r1 << 8u)) & 31u)));
    _cfg_wr32((r0 + 0x18u), r2);
    _cfg_wr32((r0 + 0x14u), r2);
    r2 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + ((r1 << 2u));
    r3 = (r3) + ((r1 << 6u));
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    r1 = 0x0u;
    if (!C) { switch (r2) { case 0u: goto L_00148128; case 1u: goto L_00148130; case 2u: goto L_00148138; case 3u: goto L_00148138; case 4u: goto L_00148138; default: break; } }
    goto L_0014813c;
L_00148128:;
    r1 = 0x4u;
    goto L_0014813c;
L_00148130:;
    r1 = 0x3u;
    goto L_0014813c;
L_00148138:;
    r1 = 0x2u;
L_0014813c:;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (C && !Z) { r12 = 0x3u; }
    if (!C || Z) { r12 = r1; }
    _cfg_wr32((r0 + 0xcu), r3);
    r4 = (((r12 << 8u)) >= 32u ? 0u : ((r4) << (((r12 << 8u)) & 31u)));
    _cfg_wr32((r0 + 0x8u), r3);
    r12 = _cfg_rd8((r0 + 0x4u));
    r5 = (r4) + ((r4 << 3u));
    r4 = (r5) + ((r4 << 4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r3 = (r3) + ((r4 << 4u));
    if (Z) { goto L_001481c4; }
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    r1 = 0x0u;
    if (!C) { switch (r2) { case 0u: goto L_00148190; case 1u: goto L_00148198; case 2u: goto L_001481a0; case 3u: goto L_001481a0; case 4u: goto L_001481a0; default: break; } }
    goto L_001481a4;
L_00148190:;
    r1 = 0x4u;
    goto L_001481a4;
L_00148198:;
    r1 = 0x3u;
    goto L_001481a4;
L_001481a0:;
    r1 = 0x2u;
L_001481a4:;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (C && !Z) { r2 = 0x3u; }
    if (!C || Z) { r2 = r1; }
    _cfg_wr32((r0 + 0xcu), r3);
    r2 = (((r2 << 8u)) >= 32u ? 0u : ((r2) << (((r2 << 8u)) & 31u)));
    r12 = (r2) + ((r2 << 3u));
    r2 = (r12) + ((r2 << 4u));
    r3 = (r3) + ((r2 << 4u));
L_001481c4:;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (C && !Z) { r1 = 0x3u; }
    r1 = (((r1 << 8u)) >= 32u ? 0u : ((r1) << (((r1 << 8u)) & 31u)));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r3) + ((r1 << 4u));
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015b33c, 348)
extern "C" u32 __h18_lift_0015b33c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015b33c");
extern "C" u32 __h18_lift_0015b33c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x90u));
    r2 = _cfg_rd32((r2 + (r1 << 2u)));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r0 + 0x9cu)); }
    if (!Z) { (void)_cfg_sub_f(r3, r1, N, Z, C, V); }
    if (Z) { { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r5 = 0x1u;
    _cfg_wr32((r0 + 0x9cu), r1);
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z) { goto L_0015b394; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr8((r0 + 0xa9u), r5);
    if (Z) { goto L_0015b38c; }
    r1 = _cfg_rd32((r3 + 0x8u));
    r1 = _cfg_rd8((r1 + 0xb4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015b390; }
L_0015b38c:;
    r3 = 0x0u;
L_0015b390:;
    _cfg_wr32(r0, r3);
L_0015b394:;
    r3 = _cfg_rd32((r2 + 0x10u));
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z) { goto L_0015b3c8; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr8((r0 + 0xabu), r5);
    if (Z) { goto L_0015b3c0; }
    r1 = _cfg_rd32((r3 + 0x8u));
    r1 = _cfg_rd8((r1 + 0xb4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015b3c4; }
L_0015b3c0:;
    r3 = 0x0u;
L_0015b3c4:;
    _cfg_wr32((r0 + 0x4u), r3);
L_0015b3c8:;
    r7 = 0x0u;
    r3 = (r2) + (0x18u);
    _cfg_wr32((r0 + 0xa0u), r7);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    r4 = (r1) & ~(0xc0000000u);
    if (Z) { goto L_0015b434; }
L_0015b3e8:;
    r12 = _cfg_rd32((r0 + 0xa0u));
    _cfg_wr8((r0 + 0xaau), r5);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (Z) { goto L_0015b434; }
    r1 = _cfg_rd32(r3);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd8((r1 + 0xb4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015b428; }
    r1 = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_rd32(r3);
    r1 = (r1) + ((r12 << 2u));
    _cfg_wr32(r1, s[0]);
    r1 = _cfg_rd32((r0 + 0xa0u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0xa0u), r1);
L_0015b428:;
    r3 = (r3) + (0x4u);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (!Z) { goto L_0015b3e8; }
L_0015b434:;
    r2 = (r2) + (0x44u);
    _cfg_wr32((r0 + 0xa4u), r7);
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (Z) { goto L_0015b490; }
L_0015b448:;
    r2 = _cfg_rd32((r0 + 0xa4u));
    _cfg_wr8((r0 + 0xa8u), r5);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (Z) { goto L_0015b490; }
    r1 = _cfg_rd32(r3);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd8((r1 + 0xb4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015b484; }
    r1 = _cfg_rd32((r0 + 0x24u));
    r4 = _cfg_rd32(r3);
    _cfg_wr32((r1 + (r2 << 2u)), r4);
    r1 = _cfg_rd32((r0 + 0xa4u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0xa4u), r1);
L_0015b484:;
    r3 = (r3) + (0x4u);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z) { goto L_0015b448; }
L_0015b490:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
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

// DECOMP_FUNC(0x002b71f8, 348)
extern "C" u32 __h18_lift_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b71f8");
extern "C" u32 __h18_lift_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    { u32 _b = r2;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    s[19] = _cfg_rd32(_b + 12u);
    s[20] = _cfg_rd32(_b + 16u);
    s[21] = _cfg_rd32(_b + 20u);
    s[22] = _cfg_rd32(_b + 24u);
    s[23] = _cfg_rd32(_b + 28u);
    r2 = _b + 32u;
    }
    s[24] = _cfg_rd32(r1);
    s[25] = _cfg_rd32((r1 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[17]));
    s[2] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[18]));
    s[3] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[19]));
    s[24] = _cfg_rd32((r1 + 0x20u));
    s[4] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[16]));
    s[5] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[17]));
    s[6] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[18]));
    s[7] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[19]));
    s[25] = _cfg_rd32((r1 + 0x30u));
    s[8] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[16]));
    s[9] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[17]));
    s[10] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[18]));
    s[11] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[19]));
    s[24] = _cfg_rd32((r1 + 0x4u));
    s[12] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[16]));
    s[13] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[17]));
    s[14] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[18]));
    s[15] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[19]));
    s[25] = _cfg_rd32((r1 + 0x14u));
    { u32 _b = r2;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    s[19] = _cfg_rd32(_b + 12u);
    r2 = _b + 16u;
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[24]) * _cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[24]) * _cfg_f32(s[21])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[24]) * _cfg_f32(s[22])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[24]) * _cfg_f32(s[23])));
    s[24] = _cfg_rd32((r1 + 0x24u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[25]) * _cfg_f32(s[20])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[25]) * _cfg_f32(s[21])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[25]) * _cfg_f32(s[22])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[25]) * _cfg_f32(s[23])));
    s[25] = _cfg_rd32((r1 + 0x34u));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[24]) * _cfg_f32(s[20])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[24]) * _cfg_f32(s[21])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[24]) * _cfg_f32(s[22])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[24]) * _cfg_f32(s[23])));
    s[24] = _cfg_rd32((r1 + 0x8u));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[25]) * _cfg_f32(s[20])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[25]) * _cfg_f32(s[21])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[25]) * _cfg_f32(s[22])));
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[25]) * _cfg_f32(s[23])));
    s[25] = _cfg_rd32((r1 + 0x18u));
    { u32 _b = r2;
    s[20] = _cfg_rd32(_b + 0u);
    s[21] = _cfg_rd32(_b + 4u);
    s[22] = _cfg_rd32(_b + 8u);
    s[23] = _cfg_rd32(_b + 12u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[24]) * _cfg_f32(s[16])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[24]) * _cfg_f32(s[17])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[24]) * _cfg_f32(s[18])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[24]) * _cfg_f32(s[19])));
    s[24] = _cfg_rd32((r1 + 0x28u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[25]) * _cfg_f32(s[16])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[25]) * _cfg_f32(s[17])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[25]) * _cfg_f32(s[18])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[25]) * _cfg_f32(s[19])));
    s[25] = _cfg_rd32((r1 + 0x38u));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[24]) * _cfg_f32(s[16])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[24]) * _cfg_f32(s[17])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[24]) * _cfg_f32(s[18])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[24]) * _cfg_f32(s[19])));
    s[24] = _cfg_rd32((r1 + 0xcu));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[25]) * _cfg_f32(s[16])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[25]) * _cfg_f32(s[17])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[25]) * _cfg_f32(s[18])));
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[25]) * _cfg_f32(s[19])));
    s[25] = _cfg_rd32((r1 + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[24]) * _cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[24]) * _cfg_f32(s[21])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[24]) * _cfg_f32(s[22])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[24]) * _cfg_f32(s[23])));
    s[24] = _cfg_rd32((r1 + 0x2cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[25]) * _cfg_f32(s[20])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[25]) * _cfg_f32(s[21])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[25]) * _cfg_f32(s[22])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[25]) * _cfg_f32(s[23])));
    s[25] = _cfg_rd32((r1 + 0x3cu));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[24]) * _cfg_f32(s[20])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[24]) * _cfg_f32(s[21])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[24]) * _cfg_f32(s[22])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[24]) * _cfg_f32(s[23])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[25]) * _cfg_f32(s[20])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[25]) * _cfg_f32(s[21])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[25]) * _cfg_f32(s[22])));
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[25]) * _cfg_f32(s[23])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    _cfg_wr32(_b + 32u, s[8]);
    _cfg_wr32(_b + 36u, s[9]);
    _cfg_wr32(_b + 40u, s[10]);
    _cfg_wr32(_b + 44u, s[11]);
    _cfg_wr32(_b + 48u, s[12]);
    _cfg_wr32(_b + 52u, s[13]);
    _cfg_wr32(_b + 56u, s[14]);
    _cfg_wr32(_b + 60u, s[15]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014dbf0, 372)
extern "C" u32 __h18_lift_0014dbf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014dbf0");
extern "C" u32 __h18_lift_0014dbf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    r3 = 0xcu;
    (void)_cfg_sub_f(r3, 0xcu, N, Z, C, V);
    if (!Z) { goto L_0014dcb0; }
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    s[12] = _cfg_rd32(_b + 8u);
    s[13] = _cfg_rd32(_b + 12u);
    s[14] = _cfg_rd32(_b + 16u);
    s[15] = _cfg_rd32(_b + 20u);
    r2 = _b + 24u;
    }
    s[16] = _cfg_rd32(r1);
    s[17] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[16]));
    s[16] = _cfg_rd32((r1 + 0x18u));
    s[3] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[17]));
    s[4] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[17]));
    s[5] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[17]));
    s[17] = _cfg_rd32((r1 + 0x4u));
    s[6] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[16]));
    s[7] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[16]));
    s[8] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[16]));
    s[16] = _cfg_rd32((r1 + 0x10u));
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    s[12] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[13]) * _cfg_f32(s[17])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[14]) * _cfg_f32(s[17])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[15]) * _cfg_f32(s[17])));
    s[17] = _cfg_rd32((r1 + 0x1cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[13]) * _cfg_f32(s[16])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[14]) * _cfg_f32(s[16])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[15]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32((r1 + 0x8u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[13]) * _cfg_f32(s[17])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[14]) * _cfg_f32(s[17])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[15]) * _cfg_f32(s[17])));
    s[17] = _cfg_rd32((r1 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[10]) * _cfg_f32(s[16])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[11]) * _cfg_f32(s[16])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[12]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32((r1 + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[10]) * _cfg_f32(s[17])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[11]) * _cfg_f32(s[17])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[12]) * _cfg_f32(s[17])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[10]) * _cfg_f32(s[16])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[11]) * _cfg_f32(s[16])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[12]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    _cfg_wr32(_b + 32u, s[8]);
    }
    return r0;
L_0014dcb0:;
    sp -= 48u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    { u32 _b = r2;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    s[11] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    s[20] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[21] = _cfg_rd32(_b + 0u);
    s[22] = _cfg_rd32(_b + 4u);
    s[23] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    { u32 _b = r2;
    s[15] = _cfg_rd32(_b + 0u);
    s[16] = _cfg_rd32(_b + 4u);
    s[17] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[24] = _cfg_rd32(_b + 0u);
    s[25] = _cfg_rd32(_b + 4u);
    s[26] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[18]));
    s[1] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[18]));
    s[3] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[21]));
    s[4] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[21]));
    s[5] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[21]));
    s[6] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[24]));
    s[7] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[24]));
    s[8] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[24]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[12]) * _cfg_f32(s[19])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[13]) * _cfg_f32(s[19])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[14]) * _cfg_f32(s[19])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[12]) * _cfg_f32(s[22])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[13]) * _cfg_f32(s[22])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[14]) * _cfg_f32(s[22])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[12]) * _cfg_f32(s[25])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[13]) * _cfg_f32(s[25])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[14]) * _cfg_f32(s[25])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[15]) * _cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[16]) * _cfg_f32(s[20])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[17]) * _cfg_f32(s[20])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[15]) * _cfg_f32(s[23])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[16]) * _cfg_f32(s[23])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[17]) * _cfg_f32(s[23])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[15]) * _cfg_f32(s[26])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[16]) * _cfg_f32(s[26])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[17]) * _cfg_f32(s[26])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    sp += 48u;
    r1 = (r0) + (r3);
    r2 = (r1) + (r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[6]);
    _cfg_wr32(_b + 4u, s[7]);
    _cfg_wr32(_b + 8u, s[8]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022651c, 372)
extern "C" u32 __h18_lift_0022651c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022651c");
extern "C" u32 __h18_lift_0022651c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    r3 = 0x10u;
    (void)_cfg_sub_f(r3, 0xcu, N, Z, C, V);
    if (!Z) { goto L_002265dc; }
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    s[12] = _cfg_rd32(_b + 8u);
    s[13] = _cfg_rd32(_b + 12u);
    s[14] = _cfg_rd32(_b + 16u);
    s[15] = _cfg_rd32(_b + 20u);
    r2 = _b + 24u;
    }
    s[16] = _cfg_rd32(r1);
    s[17] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[16]));
    s[16] = _cfg_rd32((r1 + 0x18u));
    s[3] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[17]));
    s[4] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[17]));
    s[5] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[17]));
    s[17] = _cfg_rd32((r1 + 0x4u));
    s[6] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[16]));
    s[7] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[16]));
    s[8] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[16]));
    s[16] = _cfg_rd32((r1 + 0x10u));
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    s[12] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[13]) * _cfg_f32(s[17])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[14]) * _cfg_f32(s[17])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[15]) * _cfg_f32(s[17])));
    s[17] = _cfg_rd32((r1 + 0x1cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[13]) * _cfg_f32(s[16])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[14]) * _cfg_f32(s[16])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[15]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32((r1 + 0x8u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[13]) * _cfg_f32(s[17])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[14]) * _cfg_f32(s[17])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[15]) * _cfg_f32(s[17])));
    s[17] = _cfg_rd32((r1 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[10]) * _cfg_f32(s[16])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[11]) * _cfg_f32(s[16])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[12]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32((r1 + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[10]) * _cfg_f32(s[17])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[11]) * _cfg_f32(s[17])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[12]) * _cfg_f32(s[17])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[10]) * _cfg_f32(s[16])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[11]) * _cfg_f32(s[16])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[12]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    _cfg_wr32(_b + 32u, s[8]);
    }
    return r0;
L_002265dc:;
    sp -= 48u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    { u32 _b = r2;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    s[11] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    s[20] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[21] = _cfg_rd32(_b + 0u);
    s[22] = _cfg_rd32(_b + 4u);
    s[23] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    { u32 _b = r2;
    s[15] = _cfg_rd32(_b + 0u);
    s[16] = _cfg_rd32(_b + 4u);
    s[17] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[24] = _cfg_rd32(_b + 0u);
    s[25] = _cfg_rd32(_b + 4u);
    s[26] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[18]));
    s[1] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[18]));
    s[3] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[21]));
    s[4] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[21]));
    s[5] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[21]));
    s[6] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[24]));
    s[7] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[24]));
    s[8] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[24]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[12]) * _cfg_f32(s[19])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[13]) * _cfg_f32(s[19])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[14]) * _cfg_f32(s[19])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[12]) * _cfg_f32(s[22])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[13]) * _cfg_f32(s[22])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[14]) * _cfg_f32(s[22])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[12]) * _cfg_f32(s[25])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[13]) * _cfg_f32(s[25])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[14]) * _cfg_f32(s[25])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[15]) * _cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[16]) * _cfg_f32(s[20])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[17]) * _cfg_f32(s[20])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[15]) * _cfg_f32(s[23])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[16]) * _cfg_f32(s[23])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[17]) * _cfg_f32(s[23])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[15]) * _cfg_f32(s[26])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[16]) * _cfg_f32(s[26])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[17]) * _cfg_f32(s[26])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    sp += 48u;
    r1 = (r0) + (r3);
    r2 = (r1) + (r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[6]);
    _cfg_wr32(_b + 4u, s[7]);
    _cfg_wr32(_b + 8u, s[8]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a65a8, 372)
extern "C" u32 __h18_lift_002a65a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a65a8");
extern "C" u32 __h18_lift_002a65a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    r7 = 0x0u;
    r2 = _cfg_rd32(r0);
    { u32 _a = (r2 + 0x20u); u32 _wb = (r2 + 0x20u); r3 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    r3 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    if (Z) { r2 = r7; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r3 = _cfg_rd32((r3 + 0x1cu));
    if (!Z) { r2 = (r2) + (0x1cu); }
    r6 = (r2) + ((r3 << 4u));
    { u32 _a = (r0 + 0x20u); u32 _wb = (r0 + 0x20u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0) + (0x1cu); }
    if (Z) { r5 = 0x0u; }
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (!Z) { r8 = 0x10000001u; }
    if (Z) { goto L_002a6714; }
L_002a6604:;
    r2 = _cfg_rd32((r5 + 0xcu));
    r0 = (r5) + (0xcu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r7; }
    r2 = (r0) + (0xc8u);
    r3 = _cfg_rd32((r0 + 0xc8u));
    r0 = _cfg_rd32((r0 + 0xc4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r7; }
    r4 = (r2) + ((r0 << 2u));
    r2 = _cfg_rd32((r5 + 0xcu));
    r0 = (r5) + (0xcu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r7; }
    { u32 _a = (r0 + 0xc8u); u32 _wb = (r0 + 0xc8u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r2) + (r0); }
    if (Z) { r12 = r7; }
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (Z) { goto L_002a6708; }
L_002a6660:;
    r0 = _cfg_rd32(r12);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r12); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a6684; }
    r2 = _cfg_rd32(r0);
    r2 = (r8) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = 0x0u; }
L_002a6684:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a66fc; }
    r2 = (r0) + (0x3cu);
    r3 = r2;
    r2 = _cfg_rd32((r0 + 0x3cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    r3 = _cfg_rd32((r0 + 0x38u));
    if (Z) { r2 = r7; }
    r3 = (r2) + ((r3 << 2u));
    { u32 _a = (r0 + 0x3cu); u32 _wb = (r0 + 0x3cu); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r0); }
    if (Z) { r2 = r7; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { goto L_002a66fc; }
L_002a66c4:;
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a66e8; }
    r9 = _cfg_rd32(r0);
    _cfg_logic_f((r9) & (0x40000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_002a66e8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = (r2) + (0x4u);
    if (!Z) { _cfg_wr32((r0 + 0x10u), r1); }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_002a66c4; }
L_002a66fc:;
    r12 = (r12) + (0x4u);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { goto L_002a6660; }
L_002a6708:;
    r5 = (r5) + (0x10u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (!Z) { goto L_002a6604; }
L_002a6714:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015a48c, 404)
extern "C" u32 __h18_lift_0015a48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a48c");
extern "C" u32 __h18_lift_0015a48c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x55555555u;
    r1 = 0x33333333u;
    r2 = (r2) & ((r0 >> 1u));
    r0 = (r0) - (r2);
    r2 = (r0) & (r1);
    r0 = (r1) & ((r0 >> 2u));
    r1 = 0xf0f0f0fu;
    r0 = (r0) + (r2);
    r0 = (r0) + ((r0 >> 4u));
    r0 = (r0) & (r1);
    r0 = (r0) + ((r0 >> 8u));
    r0 = (r0) + ((r0 >> 16u));
    r0 = (r0) & (0x3fu);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a1b98, 432)
extern "C" u32 __h18_lift_002a1b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1b98");
extern "C" u32 __h18_lift_002a1b98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    r1 = _b + 12u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    r1 = _b + 12u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    r1 = _b + 24u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x18u), s[4]);
    _cfg_wr32((r0 + 0x14u), s[5]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    r1 = _b + 24u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32((r0 + 0x20u), s[3]);
    _cfg_wr32((r0 + 0x1cu), s[4]);
    _cfg_wr32((r0 + 0x18u), s[5]);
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
    r1 = _b + 36u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x18u), s[4]);
    _cfg_wr32((r0 + 0x14u), s[5]);
    _cfg_wr32((r0 + 0x2cu), s[6]);
    _cfg_wr32((r0 + 0x28u), s[7]);
    _cfg_wr32((r0 + 0x24u), s[8]);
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
    r1 = _b + 36u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32((r0 + 0x20u), s[3]);
    _cfg_wr32((r0 + 0x1cu), s[4]);
    _cfg_wr32((r0 + 0x18u), s[5]);
    _cfg_wr32((r0 + 0x30u), s[6]);
    _cfg_wr32((r0 + 0x2cu), s[7]);
    _cfg_wr32((r0 + 0x28u), s[8]);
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
    r1 = _b + 48u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x30u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x18u), s[4]);
    _cfg_wr32((r0 + 0x14u), s[5]);
    _cfg_wr32((r0 + 0x2cu), s[6]);
    _cfg_wr32((r0 + 0x28u), s[7]);
    _cfg_wr32((r0 + 0x24u), s[8]);
    _cfg_wr32((r0 + 0x3cu), s[9]);
    _cfg_wr32((r0 + 0x38u), s[10]);
    _cfg_wr32((r0 + 0x34u), s[11]);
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
    r1 = _b + 48u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x34u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32((r0 + 0x20u), s[3]);
    _cfg_wr32((r0 + 0x1cu), s[4]);
    _cfg_wr32((r0 + 0x18u), s[5]);
    _cfg_wr32((r0 + 0x30u), s[6]);
    _cfg_wr32((r0 + 0x2cu), s[7]);
    _cfg_wr32((r0 + 0x28u), s[8]);
    _cfg_wr32((r0 + 0x40u), s[9]);
    _cfg_wr32((r0 + 0x3cu), s[10]);
    _cfg_wr32((r0 + 0x38u), s[11]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a1d48, 432)
extern "C" u32 __h18_lift_002a1d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1d48");
extern "C" u32 __h18_lift_002a1d48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    r1 = _b + 8u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    r1 = _b + 8u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x1cu), s[2]);
    _cfg_wr32((r0 + 0x18u), s[3]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x20u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    r1 = _b + 24u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x1cu), s[2]);
    _cfg_wr32((r0 + 0x18u), s[3]);
    _cfg_wr32((r0 + 0x2cu), s[4]);
    _cfg_wr32((r0 + 0x28u), s[5]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    r1 = _b + 24u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x20u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x30u), s[4]);
    _cfg_wr32((r0 + 0x2cu), s[5]);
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
    r1 = _b + 32u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x30u), r3);
    _cfg_wr32((r0 + 0x34u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x1cu), s[2]);
    _cfg_wr32((r0 + 0x18u), s[3]);
    _cfg_wr32((r0 + 0x2cu), s[4]);
    _cfg_wr32((r0 + 0x28u), s[5]);
    _cfg_wr32((r0 + 0x3cu), s[6]);
    _cfg_wr32((r0 + 0x38u), s[7]);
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
    r1 = _b + 32u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x34u), r3);
    _cfg_wr32((r0 + 0x38u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x20u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x30u), s[4]);
    _cfg_wr32((r0 + 0x2cu), s[5]);
    _cfg_wr32((r0 + 0x40u), s[6]);
    _cfg_wr32((r0 + 0x3cu), s[7]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a1ef8, 432)
extern "C" u32 __h18_lift_002a1ef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1ef8");
extern "C" u32 __h18_lift_002a1ef8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = _cfg_rd32(r1);
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    return r0;
    s[0] = _cfg_rd32(r1);
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    r1 = _b + 8u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[1]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    r1 = _b + 8u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x1cu), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x20u), s[1]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    r1 = _b + 12u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[1]);
    _cfg_wr32((r0 + 0x2cu), s[2]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    r1 = _b + 12u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x1cu), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x2cu), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x20u), s[1]);
    _cfg_wr32((r0 + 0x30u), s[2]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x30u), r3);
    _cfg_wr32((r0 + 0x34u), r3);
    _cfg_wr32((r0 + 0x38u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[1]);
    _cfg_wr32((r0 + 0x2cu), s[2]);
    _cfg_wr32((r0 + 0x3cu), s[3]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x1cu), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x2cu), r3);
    _cfg_wr32((r0 + 0x34u), r3);
    _cfg_wr32((r0 + 0x38u), r3);
    _cfg_wr32((r0 + 0x3cu), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[1]);
    _cfg_wr32((r0 + 0x2cu), s[2]);
    _cfg_wr32((r0 + 0x3cu), s[3]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b1fc0, 444)
extern "C" u32 __h18_lift_002b1fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1fc0");
extern "C" u32 __h18_lift_002b1fc0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 4u, r5);
    r1 = _cfg_rd8((r0 + 0x87u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b2020; }
    r1 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b2020; }
    r2 = _cfg_rd16s((r0 + 0x5cu));
    r3 = _cfg_rd16s((r0 + 0x5eu));
    r2 = (r2) + ((r2 << 1u));
    r1 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd16((r1 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b2124; }
    r3 = _cfg_rd8((r1 + 0xau));
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r3 = _cfg_rd8s((r0 + 0x60u));
    if (Z) { goto L_002b2028; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { r1 = _cfg_rd32(r1); }
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr16((r0 + 0x5eu), r2);
L_002b2020:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_002b2028:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32(r1); }
    if (Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    r3 = _cfg_rd8((r0 + 0x84u));
    r4 = 0x1u;
    _cfg_wr32((r0 + 0x20u), r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x78u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002b2118; }
    r3 = _cfg_rd16s((r0 + 0x7eu));
    r12 = 0xcu;
    r5 = ((r3 << 3u)) - (r3);
    r12 = (r12) + ((r5 << 2u));
    r12 = _cfg_rd32((r1 + r12));
    (void)_cfg_add_f(r12, 0x1u, N, Z, C, V);
    if (Z) { goto L_002b2118; }
    r3 = (r3) + (0x1u);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x7eu), r3);
    r12 = ((r3 << 3u)) - (r3);
    r12 = (r1) + ((r12 << 2u));
    r3 = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_add_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r3, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002b2118; }
    (void)_cfg_add_f(r3, 0x2u, N, Z, C, V);
    if (Z) { goto L_002b20d0; }
    r1 = _cfg_rd8s((r12 + 0x10u));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x5cu), r3);
    _cfg_wr16((r0 + 0x5eu), r2);
    _cfg_wr8((r0 + 0x60u), r1);
    _cfg_wr8((r0 + 0x8au), r2);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r3 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r2) + ((r2 << 1u));
    r1 = (r3) + ((r1 << 2u));
    if (Z) { goto L_002b2108; }
L_002b20c8:;
    r1 = _cfg_rd32((r1 + 0x4u));
    goto L_002b210c;
L_002b20d0:;
    _cfg_wr16((r0 + 0x7eu), r2);
    r3 = _cfg_rd32((r1 + 0xcu));
    r1 = _cfg_rd8s((r1 + 0x10u));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x5cu), r3);
    _cfg_wr16((r0 + 0x5eu), r2);
    _cfg_wr8((r0 + 0x60u), r1);
    _cfg_wr8((r0 + 0x8au), r2);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r3 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r2) + ((r2 << 1u));
    r1 = (r3) + ((r1 << 2u));
    if (!Z) { goto L_002b20c8; }
L_002b2108:;
    r1 = _cfg_rd32(r1);
L_002b210c:;
    _cfg_wr32((r0 + 0x20u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_002b2118:;
    _cfg_wr8((r0 + 0x87u), r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_002b2124:;
    r12 = _cfg_rd8((r0 + 0x60u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b2148; }
    s[0] = r2;
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    goto L_002b2160;
L_002b2148:;
    s[0] = r2;
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
L_002b2160:;
    s[1] = _cfg_rd32((r0 + 0x20u));
    r1 = (r3) + (0x1u);
    _cfg_wr16((r0 + 0x5eu), r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x20u), s[0]);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b1dfc, 452)
extern "C" u32 __h18_lift_002b1dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1dfc");
extern "C" u32 __h18_lift_002b1dfc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 4u, r5);
    r1 = _cfg_rd8((r0 + 0x88u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b1fb8; }
    r1 = _cfg_rd32((r0 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b1fb8; }
    r2 = _cfg_rd16s((r0 + 0x68u));
    r3 = _cfg_rd16s((r0 + 0x6au));
    r2 = (r2) + ((r2 << 1u));
    r1 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd16((r1 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b1f5c; }
    r3 = _cfg_rd8((r1 + 0xau));
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r3 = _cfg_rd8s((r0 + 0x6cu));
    if (Z) { goto L_002b1e60; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { r1 = _cfg_rd32(r1); }
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr16((r0 + 0x6au), r2);
    goto L_002b1fac;
L_002b1e60:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32(r1); }
    if (Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    r3 = _cfg_rd8((r0 + 0x84u));
    r4 = 0x1u;
    _cfg_wr32((r0 + 0x24u), r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x78u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002b1f08; }
    r3 = _cfg_rd16s((r0 + 0x80u));
    r12 = 0x14u;
    r5 = ((r3 << 3u)) - (r3);
    r12 = (r12) + ((r5 << 2u));
    r12 = _cfg_rd32((r1 + r12));
    (void)_cfg_add_f(r12, 0x1u, N, Z, C, V);
    if (Z) { goto L_002b1f08; }
    r3 = (r3) + (0x1u);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x80u), r3);
    r12 = ((r3 << 3u)) - (r3);
    r12 = (r1) + ((r12 << 2u));
    r3 = _cfg_rd32((r12 + 0x14u));
    (void)_cfg_add_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r3, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002b1f08; }
    (void)_cfg_add_f(r3, 0x2u, N, Z, C, V);
    if (Z) { goto L_002b1f10; }
    r1 = _cfg_rd8s((r12 + 0x18u));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x68u), r3);
    _cfg_wr16((r0 + 0x6au), r2);
    _cfg_wr8((r0 + 0x6cu), r1);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr8((r0 + 0x8au), r2);
    r2 = _cfg_rd32((r0 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r3) + ((r3 << 1u));
    r1 = (r2) + ((r1 << 2u));
    if (Z) { goto L_002b1f48; }
L_002b1f00:;
    r1 = _cfg_rd32((r1 + 0x4u));
    goto L_002b1f4c;
L_002b1f08:;
    _cfg_wr8((r0 + 0x88u), r4);
    goto L_002b1fac;
L_002b1f10:;
    _cfg_wr16((r0 + 0x80u), r2);
    r3 = _cfg_rd32((r1 + 0x14u));
    r1 = _cfg_rd8s((r1 + 0x18u));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x68u), r3);
    _cfg_wr16((r0 + 0x6au), r2);
    _cfg_wr8((r0 + 0x6cu), r1);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr8((r0 + 0x8au), r2);
    r2 = _cfg_rd32((r0 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r3) + ((r3 << 1u));
    r1 = (r2) + ((r1 << 2u));
    if (!Z) { goto L_002b1f00; }
L_002b1f48:;
    r1 = _cfg_rd32(r1);
L_002b1f4c:;
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    goto L_002b1fac;
L_002b1f5c:;
    r12 = _cfg_rd8((r0 + 0x6cu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b1f80; }
    s[0] = r2;
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    goto L_002b1f98;
L_002b1f80:;
    s[0] = r2;
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
L_002b1f98:;
    s[1] = _cfg_rd32((r0 + 0x24u));
    r1 = (r3) + (0x1u);
    _cfg_wr16((r0 + 0x6au), r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x24u), s[0]);
L_002b1fac:;
    r1 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
L_002b1fb8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00259b70, 508)
extern "C" u32 __h18_lift_00259b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259b70");
extern "C" u32 __h18_lift_00259b70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = _cfg_rd32(r1);
    s[5] = _cfg_rd32(r2);
    s[4] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r2 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[3] = _cfg_rd32((r2 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32(r1);
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[4] = _cfg_rd32((r2 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[2] = _cfg_rd32((r2 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32(r1);
    s[5] = _cfg_rd32((r2 + 0x8u));
    s[4] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_rd32((r2 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[3] = _cfg_rd32((r2 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x10u));
    s[5] = _cfg_rd32(r2);
    s[3] = _cfg_rd32((r1 + 0x14u));
    s[4] = _cfg_rd32((r2 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x18u));
    s[2] = _cfg_rd32((r2 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x10u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x10u));
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[4] = _cfg_rd32((r1 + 0x14u));
    s[3] = _cfg_rd32((r2 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[2] = _cfg_rd32((r1 + 0x18u));
    s[1] = _cfg_rd32((r2 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x14u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x10u));
    s[5] = _cfg_rd32((r2 + 0x8u));
    s[4] = _cfg_rd32((r1 + 0x14u));
    s[3] = _cfg_rd32((r2 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x18u));
    s[2] = _cfg_rd32((r2 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x18u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x20u));
    s[5] = _cfg_rd32(r2);
    s[3] = _cfg_rd32((r1 + 0x24u));
    s[4] = _cfg_rd32((r2 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x28u));
    s[2] = _cfg_rd32((r2 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x20u));
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[3] = _cfg_rd32((r1 + 0x24u));
    s[4] = _cfg_rd32((r2 + 0x14u));
    s[1] = _cfg_rd32((r1 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[2] = _cfg_rd32((r2 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x20u));
    s[5] = _cfg_rd32((r2 + 0x8u));
    s[3] = _cfg_rd32((r1 + 0x24u));
    s[4] = _cfg_rd32((r2 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x28u));
    s[2] = _cfg_rd32((r2 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x28u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x34u));
    s[6] = _cfg_rd32((r2 + 0x10u));
    s[2] = _cfg_rd32((r1 + 0x38u));
    s[3] = _cfg_rd32((r2 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[1] = _cfg_rd32((r2 + 0x30u));
    s[4] = _cfg_rd32((r1 + 0x30u));
    s[5] = _cfg_rd32(r2);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[5])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x34u));
    s[6] = _cfg_rd32((r2 + 0x14u));
    s[2] = _cfg_rd32((r1 + 0x38u));
    s[3] = _cfg_rd32((r2 + 0x24u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[0] = _cfg_rd32((r2 + 0x34u));
    s[4] = _cfg_rd32((r1 + 0x30u));
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[5])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x34u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x34u));
    s[5] = _cfg_rd32((r2 + 0x18u));
    s[2] = _cfg_rd32((r1 + 0x38u));
    s[4] = _cfg_rd32((r1 + 0x30u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r2 + 0x28u));
    s[0] = _cfg_rd32((r2 + 0x38u));
    s[6] = _cfg_rd32((r2 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[6])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x38u), s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a671c, 512)
extern "C" u32 __h18_lift_002a671c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a671c");
extern "C" u32 __h18_lift_002a671c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r2 = _cfg_rd32(r0);
    { u32 _a = (r2 + 0x20u); u32 _wb = (r2 + 0x20u); r3 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    r3 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    if (Z) { r2 = r6; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r3 = _cfg_rd32((r3 + 0x1cu));
    if (!Z) { r2 = (r2) + (0x1cu); }
    lr = (r2) + ((r3 << 4u));
    { u32 _a = (r0 + 0x20u); u32 _wb = (r0 + 0x20u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x1cu); }
    (void)_cfg_sub_f(r0, lr, N, Z, C, V);
    if (Z) { goto L_002a6918; }
L_002a6770:;
    r11 = r0;
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r6; }
    r2 = (r0) + (0xc8u);
    r3 = _cfg_rd32((r0 + 0xc8u));
    r0 = _cfg_rd32((r0 + 0xc4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r6; }
    r9 = (r2) + ((r0 << 2u));
    r2 = _cfg_rd32((r11 + 0xcu));
    r0 = (r11) + (0xcu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r6; }
    { u32 _a = (r0 + 0xc8u); u32 _wb = (r0 + 0xc8u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r2) + (r0); }
    if (Z) { r7 = r6; }
    (void)_cfg_sub_f(r7, r9, N, Z, C, V);
    if (Z) { goto L_002a690c; }
L_002a67cc:;
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r7); }
    if (Z) { r0 = r6; }
    r2 = (r0) + (0x30u);
    r3 = _cfg_rd32((r0 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r6; }
    r8 = (r2) + ((r0 << 2u));
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r7); }
    if (Z) { r0 = r6; }
    { u32 _a = (r0 + 0x30u); u32 _wb = (r0 + 0x30u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r2) + (r0); }
    if (Z) { r4 = r6; }
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (Z) { goto L_002a6900; }
L_002a6820:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r4); }
    if (Z) { r0 = r6; }
    r2 = (r0) + (0x10u);
    r3 = _cfg_rd32((r0 + 0x10u));
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r6; }
    r5 = (r2) + ((r0 << 2u));
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r4); }
    if (Z) { r0 = r6; }
    { u32 _a = (r0 + 0x10u); u32 _wb = (r0 + 0x10u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r2) + (r0); }
    if (Z) { r3 = r6; }
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (Z) { goto L_002a68f4; }
L_002a6874:;
    r0 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r6; }
    r2 = (r0) + (0x4u);
    r12 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r12); }
    if (Z) { r2 = r6; }
    r12 = (r2) + ((r0 << 2u));
    r0 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r6; }
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (Z) { goto L_002a68e8; }
L_002a68c8:;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r0); }
    if (Z) { r2 = r6; }
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    _cfg_wr32((r2 + 0x14u), r1);
    if (!Z) { goto L_002a68c8; }
L_002a68e8:;
    r3 = (r3) + (0x4u);
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z) { goto L_002a6874; }
L_002a68f4:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (!Z) { goto L_002a6820; }
L_002a6900:;
    r7 = (r7) + (0x4u);
    (void)_cfg_sub_f(r7, r9, N, Z, C, V);
    if (!Z) { goto L_002a67cc; }
L_002a690c:;
    r0 = (r11) + (0x10u);
    (void)_cfg_sub_f(r0, lr, N, Z, C, V);
    if (!Z) { goto L_002a6770; }
L_002a6918:;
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

// DECOMP_FUNC(0x0016f5bc, 568)
extern "C" u32 __h18_lift_0016f5bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016f5bc");
extern "C" u32 __h18_lift_0016f5bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r10);
    _cfg_wr32(sp + 20u, r12);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x4u);
    r6 = _cfg_rd32((r11 - 0x400u));
    r5 = _cfg_rd8((r11 - 0x1u));
    r4 = _cfg_rd8((r11 - 0x401u));
    r3 = (r6) & (0xffu);
    r2 = (r6 << 16u);
    r12 = (r2 >> 24u);
    r2 = (r4) + (r12);
    r1 = (r5) + (r3);
    r2 = (r2) + ((r3 << 1u));
    lr = (r6 << 8u);
    lr = (lr >> 24u);
    r3 = (r3) + (lr);
    r3 = (r3) + ((r12 << 1u));
    r6 = (r6 >> 24u);
    r1 = (r1) + ((r4 << 1u));
    r1 = (r1) + (0x2u);
    r12 = (r12) + (r6);
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r12 = (r12) + ((lr << 1u));
    r1 = _cfg_asr32(r1, 2u);
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r8 = (r1) | ((r2 << 8u));
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r8 = (r8) | ((r3 << 16u));
    r8 = (r8) | ((r12 << 24u));
    _cfg_wr32(sp, r8);
    _cfg_wr32(r11, r8);
    r7 = (r11) - (0x400u);
    r7 = _cfg_rd32((r7 + 0x4u));
    r0 = (r3) | ((r12 << 8u));
    r8 = (r7) & (0xffu);
    r9 = (r7 << 16u);
    r9 = (r9 >> 24u);
    lr = (lr) + (r8);
    lr = (lr) + ((r6 << 1u));
    r10 = (r7 << 8u);
    r10 = (r10 >> 24u);
    r6 = (r6) + (r9);
    r6 = (r6) + ((r8 << 1u));
    r8 = (r8) + (r10);
    r7 = (r9) + ((r7 >> 24u));
    lr = (lr) + (0x2u);
    lr = _cfg_asr32(lr, 2u);
    r7 = (r7) + ((r10 << 1u));
    r8 = (r8) + ((r9 << 1u));
    r6 = (r6) + (0x2u);
    r6 = _cfg_asr32(r6, 2u);
    r8 = (r8) + (0x2u);
    r8 = _cfg_asr32(r8, 2u);
    r9 = (lr) | ((r6 << 8u));
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r9 = (r9) | ((r8 << 16u));
    r7 = (r9) | ((r7 << 24u));
    _cfg_wr32((r11 + 0x4u), r7);
    r7 = _cfg_rd8((r11 + 0x3ffu));
    r10 = (r12) | ((lr << 8u));
    r10 = (r10) | ((r6 << 16u));
    r4 = (r7) + (r4);
    r4 = (r4) + ((r5 << 1u));
    r4 = (r4) + (0x2u);
    r4 = _cfg_asr32(r4, 2u);
    r9 = (r4) | ((r1 << 8u));
    r9 = (r9) | ((r2 << 16u));
    r8 = (r10) | ((r8 << 24u));
    _cfg_wr32((r11 + 0x404u), r8);
    r9 = (r9) | ((r3 << 24u));
    _cfg_wr32((r11 + 0x400u), r9);
    r11 = (r11 + 0x400u);
    r8 = _cfg_rd8((r11 + 0x3ffu));
    r0 = (r0) | ((lr << 16u));
    r6 = (r0) | ((r6 << 24u));
    r5 = (r8) + (r5);
    r5 = (r5) + ((r7 << 1u));
    r5 = (r5) + (0x2u);
    r5 = _cfg_asr32(r5, 2u);
    r10 = (r5) | ((r4 << 8u));
    r10 = (r10) | ((r1 << 16u));
    r10 = (r10) | ((r2 << 24u));
    _cfg_wr32((r11 + 0x404u), r6);
    _cfg_wr32((r11 + 0x400u), r10);
    r11 = (r11 + 0x400u);
    r6 = _cfg_rd8((r11 + 0x3ffu));
    r2 = (r2) | ((r3 << 8u));
    r2 = (r2) | ((r12 << 16u));
    r7 = (r6) + (r7);
    r7 = (r7) + ((r8 << 1u));
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r0 = (r7) | ((r5 << 8u));
    r0 = (r0) | ((r4 << 16u));
    r1 = (r0) | ((r1 << 24u));
    r2 = (r2) | ((lr << 24u));
    r11 = (r11) + (0x400u);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = _cfg_rd8((r11 + 0x3ffu));
    r3 = (r2) + (r8);
    r3 = (r3) + ((r6 << 1u));
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r12 = (r3) | ((r7 << 8u));
    r12 = (r12) | ((r5 << 16u));
    r12 = (r12) | ((r4 << 24u));
    _cfg_wr32((r11 + 0x400u), r12);
    r11 = (r11 + 0x400u);
    r8 = _cfg_rd32(sp);
    _cfg_wr32((r11 + 0x4u), r8);
    r12 = _cfg_rd8((r11 + 0x3ffu));
    lr = (r12) + (r6);
    lr = (lr) + ((r2 << 1u));
    lr = (lr) + (0x2u);
    lr = _cfg_asr32(lr, 2u);
    r4 = (lr) | ((r3 << 8u));
    r4 = (r4) | ((r7 << 16u));
    r4 = (r4) | ((r5 << 24u));
    r11 = (r11) + (0x400u);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    r4 = _cfg_rd8((r11 + 0x3ffu));
    r11 = (r11) + (0x400u);
    r2 = (r4) + (r2);
    r2 = (r2) + ((r12 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r5 = (r2) | ((lr << 8u));
    r5 = (r5) | ((r3 << 16u));
    r5 = (r5) | ((r7 << 24u));
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r10);
    }
    r5 = _cfg_rd8((r11 + 0x3ffu));
    r12 = (r5) + (r12);
    r12 = (r12) + ((r4 << 1u));
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r2 = (r12) | ((r2 << 8u));
    r2 = (r2) | ((lr << 16u));
    r2 = (r2) | ((r3 << 24u));
    _cfg_wr32((r11 + 0x400u), r2);
    _cfg_wr32((r11 + 0x404u), r1);
    r11 = (r11) - (0x1800u);
    sp = (sp) + (0x4u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r10 = _cfg_rd32(sp + 16u);
    r12 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00175bbc, 568)
extern "C" u32 __h18_lift_00175bbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00175bbc");
extern "C" u32 __h18_lift_00175bbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r10);
    _cfg_wr32(sp + 20u, r12);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x4u);
    r6 = _cfg_rd32((r11 - 0x100u));
    r5 = _cfg_rd8((r11 - 0x1u));
    r4 = _cfg_rd8((r11 - 0x101u));
    r3 = (r6) & (0xffu);
    r2 = (r6 << 16u);
    r12 = (r2 >> 24u);
    r2 = (r4) + (r12);
    r1 = (r5) + (r3);
    r2 = (r2) + ((r3 << 1u));
    lr = (r6 << 8u);
    lr = (lr >> 24u);
    r3 = (r3) + (lr);
    r3 = (r3) + ((r12 << 1u));
    r6 = (r6 >> 24u);
    r1 = (r1) + ((r4 << 1u));
    r1 = (r1) + (0x2u);
    r12 = (r12) + (r6);
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r12 = (r12) + ((lr << 1u));
    r1 = _cfg_asr32(r1, 2u);
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r8 = (r1) | ((r2 << 8u));
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r8 = (r8) | ((r3 << 16u));
    r8 = (r8) | ((r12 << 24u));
    _cfg_wr32(sp, r8);
    _cfg_wr32(r11, r8);
    r7 = (r11) - (0x100u);
    r7 = _cfg_rd32((r7 + 0x4u));
    r0 = (r3) | ((r12 << 8u));
    r8 = (r7) & (0xffu);
    r9 = (r7 << 16u);
    r9 = (r9 >> 24u);
    lr = (lr) + (r8);
    lr = (lr) + ((r6 << 1u));
    r10 = (r7 << 8u);
    r10 = (r10 >> 24u);
    r6 = (r6) + (r9);
    r6 = (r6) + ((r8 << 1u));
    r8 = (r8) + (r10);
    r7 = (r9) + ((r7 >> 24u));
    lr = (lr) + (0x2u);
    lr = _cfg_asr32(lr, 2u);
    r7 = (r7) + ((r10 << 1u));
    r8 = (r8) + ((r9 << 1u));
    r6 = (r6) + (0x2u);
    r6 = _cfg_asr32(r6, 2u);
    r8 = (r8) + (0x2u);
    r8 = _cfg_asr32(r8, 2u);
    r9 = (lr) | ((r6 << 8u));
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r9 = (r9) | ((r8 << 16u));
    r7 = (r9) | ((r7 << 24u));
    _cfg_wr32((r11 + 0x4u), r7);
    r7 = _cfg_rd8((r11 + 0xffu));
    r10 = (r12) | ((lr << 8u));
    r10 = (r10) | ((r6 << 16u));
    r4 = (r7) + (r4);
    r4 = (r4) + ((r5 << 1u));
    r4 = (r4) + (0x2u);
    r4 = _cfg_asr32(r4, 2u);
    r9 = (r4) | ((r1 << 8u));
    r9 = (r9) | ((r2 << 16u));
    r8 = (r10) | ((r8 << 24u));
    _cfg_wr32((r11 + 0x104u), r8);
    r9 = (r9) | ((r3 << 24u));
    _cfg_wr32((r11 + 0x100u), r9);
    r11 = (r11 + 0x100u);
    r8 = _cfg_rd8((r11 + 0xffu));
    r0 = (r0) | ((lr << 16u));
    r6 = (r0) | ((r6 << 24u));
    r5 = (r8) + (r5);
    r5 = (r5) + ((r7 << 1u));
    r5 = (r5) + (0x2u);
    r5 = _cfg_asr32(r5, 2u);
    r10 = (r5) | ((r4 << 8u));
    r10 = (r10) | ((r1 << 16u));
    r10 = (r10) | ((r2 << 24u));
    _cfg_wr32((r11 + 0x104u), r6);
    _cfg_wr32((r11 + 0x100u), r10);
    r11 = (r11 + 0x100u);
    r6 = _cfg_rd8((r11 + 0xffu));
    r2 = (r2) | ((r3 << 8u));
    r2 = (r2) | ((r12 << 16u));
    r7 = (r6) + (r7);
    r7 = (r7) + ((r8 << 1u));
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r0 = (r7) | ((r5 << 8u));
    r0 = (r0) | ((r4 << 16u));
    r1 = (r0) | ((r1 << 24u));
    r2 = (r2) | ((lr << 24u));
    r11 = (r11) + (0x100u);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = _cfg_rd8((r11 + 0xffu));
    r3 = (r2) + (r8);
    r3 = (r3) + ((r6 << 1u));
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r12 = (r3) | ((r7 << 8u));
    r12 = (r12) | ((r5 << 16u));
    r12 = (r12) | ((r4 << 24u));
    _cfg_wr32((r11 + 0x100u), r12);
    r11 = (r11 + 0x100u);
    r8 = _cfg_rd32(sp);
    _cfg_wr32((r11 + 0x4u), r8);
    r12 = _cfg_rd8((r11 + 0xffu));
    lr = (r12) + (r6);
    lr = (lr) + ((r2 << 1u));
    lr = (lr) + (0x2u);
    lr = _cfg_asr32(lr, 2u);
    r4 = (lr) | ((r3 << 8u));
    r4 = (r4) | ((r7 << 16u));
    r4 = (r4) | ((r5 << 24u));
    r11 = (r11) + (0x100u);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    r4 = _cfg_rd8((r11 + 0xffu));
    r11 = (r11) + (0x100u);
    r2 = (r4) + (r2);
    r2 = (r2) + ((r12 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r5 = (r2) | ((lr << 8u));
    r5 = (r5) | ((r3 << 16u));
    r5 = (r5) | ((r7 << 24u));
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r10);
    }
    r5 = _cfg_rd8((r11 + 0xffu));
    r12 = (r5) + (r12);
    r12 = (r12) + ((r4 << 1u));
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r2 = (r12) | ((r2 << 8u));
    r2 = (r2) | ((lr << 16u));
    r2 = (r2) | ((r3 << 24u));
    _cfg_wr32((r11 + 0x100u), r2);
    _cfg_wr32((r11 + 0x104u), r1);
    r11 = (r11) - (0x600u);
    sp = (sp) + (0x4u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r10 = _cfg_rd32(sp + 16u);
    r12 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017c1bc, 568)
extern "C" u32 __h18_lift_0017c1bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017c1bc");
extern "C" u32 __h18_lift_0017c1bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r10);
    _cfg_wr32(sp + 20u, r12);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x4u);
    r6 = _cfg_rd32((r11 - 0x200u));
    r5 = _cfg_rd8((r11 - 0x1u));
    r4 = _cfg_rd8((r11 - 0x201u));
    r3 = (r6) & (0xffu);
    r2 = (r6 << 16u);
    r12 = (r2 >> 24u);
    r2 = (r4) + (r12);
    r1 = (r5) + (r3);
    r2 = (r2) + ((r3 << 1u));
    lr = (r6 << 8u);
    lr = (lr >> 24u);
    r3 = (r3) + (lr);
    r3 = (r3) + ((r12 << 1u));
    r6 = (r6 >> 24u);
    r1 = (r1) + ((r4 << 1u));
    r1 = (r1) + (0x2u);
    r12 = (r12) + (r6);
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r12 = (r12) + ((lr << 1u));
    r1 = _cfg_asr32(r1, 2u);
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r8 = (r1) | ((r2 << 8u));
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r8 = (r8) | ((r3 << 16u));
    r8 = (r8) | ((r12 << 24u));
    _cfg_wr32(sp, r8);
    _cfg_wr32(r11, r8);
    r7 = (r11) - (0x200u);
    r7 = _cfg_rd32((r7 + 0x4u));
    r0 = (r3) | ((r12 << 8u));
    r8 = (r7) & (0xffu);
    r9 = (r7 << 16u);
    r9 = (r9 >> 24u);
    lr = (lr) + (r8);
    lr = (lr) + ((r6 << 1u));
    r10 = (r7 << 8u);
    r10 = (r10 >> 24u);
    r6 = (r6) + (r9);
    r6 = (r6) + ((r8 << 1u));
    r8 = (r8) + (r10);
    r7 = (r9) + ((r7 >> 24u));
    lr = (lr) + (0x2u);
    lr = _cfg_asr32(lr, 2u);
    r7 = (r7) + ((r10 << 1u));
    r8 = (r8) + ((r9 << 1u));
    r6 = (r6) + (0x2u);
    r6 = _cfg_asr32(r6, 2u);
    r8 = (r8) + (0x2u);
    r8 = _cfg_asr32(r8, 2u);
    r9 = (lr) | ((r6 << 8u));
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r9 = (r9) | ((r8 << 16u));
    r7 = (r9) | ((r7 << 24u));
    _cfg_wr32((r11 + 0x4u), r7);
    r7 = _cfg_rd8((r11 + 0x1ffu));
    r10 = (r12) | ((lr << 8u));
    r10 = (r10) | ((r6 << 16u));
    r4 = (r7) + (r4);
    r4 = (r4) + ((r5 << 1u));
    r4 = (r4) + (0x2u);
    r4 = _cfg_asr32(r4, 2u);
    r9 = (r4) | ((r1 << 8u));
    r9 = (r9) | ((r2 << 16u));
    r8 = (r10) | ((r8 << 24u));
    _cfg_wr32((r11 + 0x204u), r8);
    r9 = (r9) | ((r3 << 24u));
    _cfg_wr32((r11 + 0x200u), r9);
    r11 = (r11 + 0x200u);
    r8 = _cfg_rd8((r11 + 0x1ffu));
    r0 = (r0) | ((lr << 16u));
    r6 = (r0) | ((r6 << 24u));
    r5 = (r8) + (r5);
    r5 = (r5) + ((r7 << 1u));
    r5 = (r5) + (0x2u);
    r5 = _cfg_asr32(r5, 2u);
    r10 = (r5) | ((r4 << 8u));
    r10 = (r10) | ((r1 << 16u));
    r10 = (r10) | ((r2 << 24u));
    _cfg_wr32((r11 + 0x204u), r6);
    _cfg_wr32((r11 + 0x200u), r10);
    r11 = (r11 + 0x200u);
    r6 = _cfg_rd8((r11 + 0x1ffu));
    r2 = (r2) | ((r3 << 8u));
    r2 = (r2) | ((r12 << 16u));
    r7 = (r6) + (r7);
    r7 = (r7) + ((r8 << 1u));
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r0 = (r7) | ((r5 << 8u));
    r0 = (r0) | ((r4 << 16u));
    r1 = (r0) | ((r1 << 24u));
    r2 = (r2) | ((lr << 24u));
    r11 = (r11) + (0x200u);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = _cfg_rd8((r11 + 0x1ffu));
    r3 = (r2) + (r8);
    r3 = (r3) + ((r6 << 1u));
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r12 = (r3) | ((r7 << 8u));
    r12 = (r12) | ((r5 << 16u));
    r12 = (r12) | ((r4 << 24u));
    _cfg_wr32((r11 + 0x200u), r12);
    r11 = (r11 + 0x200u);
    r8 = _cfg_rd32(sp);
    _cfg_wr32((r11 + 0x4u), r8);
    r12 = _cfg_rd8((r11 + 0x1ffu));
    lr = (r12) + (r6);
    lr = (lr) + ((r2 << 1u));
    lr = (lr) + (0x2u);
    lr = _cfg_asr32(lr, 2u);
    r4 = (lr) | ((r3 << 8u));
    r4 = (r4) | ((r7 << 16u));
    r4 = (r4) | ((r5 << 24u));
    r11 = (r11) + (0x200u);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    r4 = _cfg_rd8((r11 + 0x1ffu));
    r11 = (r11) + (0x200u);
    r2 = (r4) + (r2);
    r2 = (r2) + ((r12 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r5 = (r2) | ((lr << 8u));
    r5 = (r5) | ((r3 << 16u));
    r5 = (r5) | ((r7 << 24u));
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r10);
    }
    r5 = _cfg_rd8((r11 + 0x1ffu));
    r12 = (r5) + (r12);
    r12 = (r12) + ((r4 << 1u));
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r2 = (r12) | ((r2 << 8u));
    r2 = (r2) | ((lr << 16u));
    r2 = (r2) | ((r3 << 24u));
    _cfg_wr32((r11 + 0x200u), r2);
    _cfg_wr32((r11 + 0x204u), r1);
    r11 = (r11) - (0xc00u);
    sp = (sp) + (0x4u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r10 = _cfg_rd32(sp + 16u);
    r12 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016f010, 600)
extern "C" u32 __h18_lift_0016f010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016f010");
extern "C" u32 __h18_lift_0016f010(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r10);
    _cfg_wr32(sp + 20u, r12);
    _cfg_wr32(sp + 24u, lr);
    r0 = (r11) - (0x400u);
    { u32 _b = r0;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x400u);
    r1 = _cfg_rd8((r0 - 0x1u));
    r2 = _cfg_rd8((r0 - 0x401u));
    r4 = (r1) + (r2);
    r4 = (r4) + (0x1u);
    lr = _cfg_asr32(r4, 1u);
    r7 = (r3) & (0xffu);
    r4 = (r7) + (r1);
    r4 = (r4) + ((r2 << 1u));
    r4 = (r4) + (0x2u);
    r5 = _cfg_asr32(r4, 2u);
    r4 = (r3 << 16u);
    r4 = (r4 >> 24u);
    r6 = (r2) + (r4);
    r8 = (r3 << 8u);
    r6 = (r6) + ((r7 << 1u));
    r9 = (r8 >> 24u);
    r7 = (r7) + (r9);
    r7 = (r7) + ((r4 << 1u));
    r6 = (r6) + (0x2u);
    r3 = (r3 >> 24u);
    r4 = (r4) + (r3);
    r6 = _cfg_asr32(r6, 2u);
    r7 = (r7) + (0x2u);
    r8 = (lr) | ((r5 << 8u));
    r8 = (r8) | ((r6 << 16u));
    r7 = _cfg_asr32(r7, 2u);
    r4 = (r4) + ((r9 << 1u));
    r4 = (r4) + (0x2u);
    r11 = (r8) | ((r7 << 24u));
    r8 = _cfg_asr32(r4, 2u);
    r4 = (r12) & (0xffu);
    r10 = (r12 << 16u);
    r10 = (r10 >> 24u);
    r9 = (r9) + (r4);
    r9 = (r9) + ((r3 << 1u));
    r12 = (r12 << 8u);
    r12 = (r4) + ((r12 >> 24u));
    r3 = (r3) + (r10);
    r3 = (r3) + ((r4 << 1u));
    r9 = (r9) + (0x2u);
    r9 = _cfg_asr32(r9, 2u);
    r3 = (r3) + (0x2u);
    r12 = (r12) + ((r10 << 1u));
    r12 = (r12) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r4 = (r8) | ((r9 << 8u));
    r3 = (r4) | ((r3 << 16u));
    r12 = _cfg_asr32(r12, 2u);
    r12 = (r3) | ((r12 << 24u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r11);
    _cfg_wr32(_b + 4u, r12);
    }
    r12 = _cfg_rd8((r0 + 0x3ffu));
    r2 = (r2) + (r12);
    r2 = (r2) + ((r1 << 1u));
    r3 = (r12) + (r1);
    r3 = (r3) + (0x1u);
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r3 = _cfg_asr32(r3, 1u);
    r4 = (r3) | ((r2 << 8u));
    r4 = (r4) | ((lr << 16u));
    lr = (r6) | ((r7 << 8u));
    lr = (lr) | ((r8 << 16u));
    lr = (lr) | ((r9 << 24u));
    r4 = (r4) | ((r5 << 24u));
    r0 = (r0) + (0x400u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, lr);
    }
    lr = _cfg_rd8((r0 + 0x3ffu));
    r1 = (r1) + (lr);
    r1 = (r1) + ((r12 << 1u));
    r5 = (lr) + (r12);
    r5 = (r5) + (0x1u);
    r1 = (r1) + (0x2u);
    r1 = _cfg_asr32(r1, 2u);
    r5 = _cfg_asr32(r5, 1u);
    r6 = (r5) | ((r1 << 8u));
    r3 = (r6) | ((r3 << 16u));
    r2 = (r3) | ((r2 << 24u));
    r6 = (r0) + (0x400u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r11);
    }
    r3 = _cfg_rd8((r0 + 0x7ffu));
    r12 = (r12) + (r3);
    r12 = (r12) + ((lr << 1u));
    r6 = (r3) + (lr);
    r6 = (r6) + (0x1u);
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r6 = _cfg_asr32(r6, 1u);
    r7 = (r6) | ((r12 << 8u));
    r5 = (r7) | ((r5 << 16u));
    r1 = (r5) | ((r1 << 24u));
    r0 = (r0) + (0x800u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r4 = _cfg_rd8((r0 + 0x3ffu));
    _cfg_wr32((r0 + 0x404u), r2);
    lr = (lr) + (r4);
    lr = (lr) + ((r3 << 1u));
    r5 = (r4) + (r3);
    r5 = (r5) + (0x1u);
    lr = (lr) + (0x2u);
    lr = _cfg_asr32(lr, 2u);
    r5 = _cfg_asr32(r5, 1u);
    r7 = (r5) | ((lr << 8u));
    r6 = (r7) | ((r6 << 16u));
    r12 = (r6) | ((r12 << 24u));
    _cfg_wr32((r0 + 0x400u), r12);
    r0 = (r0 + 0x400u);
    r2 = _cfg_rd8((r0 + 0x3ffu));
    _cfg_wr32((r0 + 0x404u), r1);
    r3 = (r3) + (r2);
    r3 = (r3) + ((r4 << 1u));
    r6 = (r2) + (r4);
    r6 = (r6) + (0x1u);
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r6 = _cfg_asr32(r6, 1u);
    r7 = (r6) | ((r3 << 8u));
    r5 = (r7) | ((r5 << 16u));
    lr = (r5) | ((lr << 24u));
    _cfg_wr32((r0 + 0x400u), lr);
    r0 = (r0 + 0x400u);
    r1 = _cfg_rd8((r0 + 0x3ffu));
    _cfg_wr32((r0 + 0x404u), r12);
    r4 = (r4) + (r1);
    r4 = (r4) + ((r2 << 1u));
    r5 = (r1) + (r2);
    r5 = (r5) + (0x1u);
    r4 = (r4) + (0x2u);
    r4 = _cfg_asr32(r4, 2u);
    r5 = _cfg_asr32(r5, 1u);
    r7 = (r5) | ((r4 << 8u));
    r6 = (r7) | ((r6 << 16u));
    r3 = (r6) | ((r3 << 24u));
    _cfg_wr32((r0 + 0x400u), r3);
    r12 = _cfg_rd8((r0 + 0x7ffu));
    r3 = (r12) + (r1);
    r2 = (r2) + (r12);
    r1 = (r2) + ((r1 << 1u));
    r1 = (r1) + (0x2u);
    r3 = (r3) + (0x1u);
    r3 = _cfg_asr32(r3, 1u);
    r1 = _cfg_asr32(r1, 2u);
    r1 = (r3) | ((r1 << 8u));
    r1 = (r1) | ((r5 << 16u));
    r1 = (r1) | ((r4 << 24u));
    r2 = (r0) + (0x800u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, lr);
    }
    r11 = (r0) - (0x1400u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r10 = _cfg_rd32(sp + 16u);
    r12 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00175610, 600)
extern "C" u32 __h18_lift_00175610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00175610");
extern "C" u32 __h18_lift_00175610(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r10);
    _cfg_wr32(sp + 20u, r12);
    _cfg_wr32(sp + 24u, lr);
    r0 = (r11) - (0x100u);
    { u32 _b = r0;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x100u);
    r1 = _cfg_rd8((r0 - 0x1u));
    r2 = _cfg_rd8((r0 - 0x101u));
    r4 = (r1) + (r2);
    r4 = (r4) + (0x1u);
    lr = _cfg_asr32(r4, 1u);
    r7 = (r3) & (0xffu);
    r4 = (r7) + (r1);
    r4 = (r4) + ((r2 << 1u));
    r4 = (r4) + (0x2u);
    r5 = _cfg_asr32(r4, 2u);
    r4 = (r3 << 16u);
    r4 = (r4 >> 24u);
    r6 = (r2) + (r4);
    r8 = (r3 << 8u);
    r6 = (r6) + ((r7 << 1u));
    r9 = (r8 >> 24u);
    r7 = (r7) + (r9);
    r7 = (r7) + ((r4 << 1u));
    r6 = (r6) + (0x2u);
    r3 = (r3 >> 24u);
    r4 = (r4) + (r3);
    r6 = _cfg_asr32(r6, 2u);
    r7 = (r7) + (0x2u);
    r8 = (lr) | ((r5 << 8u));
    r8 = (r8) | ((r6 << 16u));
    r7 = _cfg_asr32(r7, 2u);
    r4 = (r4) + ((r9 << 1u));
    r4 = (r4) + (0x2u);
    r11 = (r8) | ((r7 << 24u));
    r8 = _cfg_asr32(r4, 2u);
    r4 = (r12) & (0xffu);
    r10 = (r12 << 16u);
    r10 = (r10 >> 24u);
    r9 = (r9) + (r4);
    r9 = (r9) + ((r3 << 1u));
    r12 = (r12 << 8u);
    r12 = (r4) + ((r12 >> 24u));
    r3 = (r3) + (r10);
    r3 = (r3) + ((r4 << 1u));
    r9 = (r9) + (0x2u);
    r9 = _cfg_asr32(r9, 2u);
    r3 = (r3) + (0x2u);
    r12 = (r12) + ((r10 << 1u));
    r12 = (r12) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r4 = (r8) | ((r9 << 8u));
    r3 = (r4) | ((r3 << 16u));
    r12 = _cfg_asr32(r12, 2u);
    r12 = (r3) | ((r12 << 24u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r11);
    _cfg_wr32(_b + 4u, r12);
    }
    r12 = _cfg_rd8((r0 + 0xffu));
    r2 = (r2) + (r12);
    r2 = (r2) + ((r1 << 1u));
    r3 = (r12) + (r1);
    r3 = (r3) + (0x1u);
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r3 = _cfg_asr32(r3, 1u);
    r4 = (r3) | ((r2 << 8u));
    r4 = (r4) | ((lr << 16u));
    lr = (r6) | ((r7 << 8u));
    lr = (lr) | ((r8 << 16u));
    lr = (lr) | ((r9 << 24u));
    r4 = (r4) | ((r5 << 24u));
    r0 = (r0) + (0x100u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, lr);
    }
    lr = _cfg_rd8((r0 + 0xffu));
    r1 = (r1) + (lr);
    r1 = (r1) + ((r12 << 1u));
    r5 = (lr) + (r12);
    r5 = (r5) + (0x1u);
    r1 = (r1) + (0x2u);
    r1 = _cfg_asr32(r1, 2u);
    r5 = _cfg_asr32(r5, 1u);
    r6 = (r5) | ((r1 << 8u));
    r3 = (r6) | ((r3 << 16u));
    r2 = (r3) | ((r2 << 24u));
    r6 = (r0) + (0x100u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r11);
    }
    r3 = _cfg_rd8((r0 + 0x1ffu));
    r12 = (r12) + (r3);
    r12 = (r12) + ((lr << 1u));
    r6 = (r3) + (lr);
    r6 = (r6) + (0x1u);
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r6 = _cfg_asr32(r6, 1u);
    r7 = (r6) | ((r12 << 8u));
    r5 = (r7) | ((r5 << 16u));
    r1 = (r5) | ((r1 << 24u));
    r0 = (r0) + (0x200u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r4 = _cfg_rd8((r0 + 0xffu));
    _cfg_wr32((r0 + 0x104u), r2);
    lr = (lr) + (r4);
    lr = (lr) + ((r3 << 1u));
    r5 = (r4) + (r3);
    r5 = (r5) + (0x1u);
    lr = (lr) + (0x2u);
    lr = _cfg_asr32(lr, 2u);
    r5 = _cfg_asr32(r5, 1u);
    r7 = (r5) | ((lr << 8u));
    r6 = (r7) | ((r6 << 16u));
    r12 = (r6) | ((r12 << 24u));
    _cfg_wr32((r0 + 0x100u), r12);
    r0 = (r0 + 0x100u);
    r2 = _cfg_rd8((r0 + 0xffu));
    _cfg_wr32((r0 + 0x104u), r1);
    r3 = (r3) + (r2);
    r3 = (r3) + ((r4 << 1u));
    r6 = (r2) + (r4);
    r6 = (r6) + (0x1u);
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r6 = _cfg_asr32(r6, 1u);
    r7 = (r6) | ((r3 << 8u));
    r5 = (r7) | ((r5 << 16u));
    lr = (r5) | ((lr << 24u));
    _cfg_wr32((r0 + 0x100u), lr);
    r0 = (r0 + 0x100u);
    r1 = _cfg_rd8((r0 + 0xffu));
    _cfg_wr32((r0 + 0x104u), r12);
    r4 = (r4) + (r1);
    r4 = (r4) + ((r2 << 1u));
    r5 = (r1) + (r2);
    r5 = (r5) + (0x1u);
    r4 = (r4) + (0x2u);
    r4 = _cfg_asr32(r4, 2u);
    r5 = _cfg_asr32(r5, 1u);
    r7 = (r5) | ((r4 << 8u));
    r6 = (r7) | ((r6 << 16u));
    r3 = (r6) | ((r3 << 24u));
    _cfg_wr32((r0 + 0x100u), r3);
    r12 = _cfg_rd8((r0 + 0x1ffu));
    r3 = (r12) + (r1);
    r2 = (r2) + (r12);
    r1 = (r2) + ((r1 << 1u));
    r1 = (r1) + (0x2u);
    r3 = (r3) + (0x1u);
    r3 = _cfg_asr32(r3, 1u);
    r1 = _cfg_asr32(r1, 2u);
    r1 = (r3) | ((r1 << 8u));
    r1 = (r1) | ((r5 << 16u));
    r1 = (r1) | ((r4 << 24u));
    r2 = (r0) + (0x200u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, lr);
    }
    r11 = (r0) - (0x500u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r10 = _cfg_rd32(sp + 16u);
    r12 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017bc10, 600)
extern "C" u32 __h18_lift_0017bc10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017bc10");
extern "C" u32 __h18_lift_0017bc10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r10);
    _cfg_wr32(sp + 20u, r12);
    _cfg_wr32(sp + 24u, lr);
    r0 = (r11) - (0x200u);
    { u32 _b = r0;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x200u);
    r1 = _cfg_rd8((r0 - 0x1u));
    r2 = _cfg_rd8((r0 - 0x201u));
    r4 = (r1) + (r2);
    r4 = (r4) + (0x1u);
    lr = _cfg_asr32(r4, 1u);
    r7 = (r3) & (0xffu);
    r4 = (r7) + (r1);
    r4 = (r4) + ((r2 << 1u));
    r4 = (r4) + (0x2u);
    r5 = _cfg_asr32(r4, 2u);
    r4 = (r3 << 16u);
    r4 = (r4 >> 24u);
    r6 = (r2) + (r4);
    r8 = (r3 << 8u);
    r6 = (r6) + ((r7 << 1u));
    r9 = (r8 >> 24u);
    r7 = (r7) + (r9);
    r7 = (r7) + ((r4 << 1u));
    r6 = (r6) + (0x2u);
    r3 = (r3 >> 24u);
    r4 = (r4) + (r3);
    r6 = _cfg_asr32(r6, 2u);
    r7 = (r7) + (0x2u);
    r8 = (lr) | ((r5 << 8u));
    r8 = (r8) | ((r6 << 16u));
    r7 = _cfg_asr32(r7, 2u);
    r4 = (r4) + ((r9 << 1u));
    r4 = (r4) + (0x2u);
    r11 = (r8) | ((r7 << 24u));
    r8 = _cfg_asr32(r4, 2u);
    r4 = (r12) & (0xffu);
    r10 = (r12 << 16u);
    r10 = (r10 >> 24u);
    r9 = (r9) + (r4);
    r9 = (r9) + ((r3 << 1u));
    r12 = (r12 << 8u);
    r12 = (r4) + ((r12 >> 24u));
    r3 = (r3) + (r10);
    r3 = (r3) + ((r4 << 1u));
    r9 = (r9) + (0x2u);
    r9 = _cfg_asr32(r9, 2u);
    r3 = (r3) + (0x2u);
    r12 = (r12) + ((r10 << 1u));
    r12 = (r12) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r4 = (r8) | ((r9 << 8u));
    r3 = (r4) | ((r3 << 16u));
    r12 = _cfg_asr32(r12, 2u);
    r12 = (r3) | ((r12 << 24u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r11);
    _cfg_wr32(_b + 4u, r12);
    }
    r12 = _cfg_rd8((r0 + 0x1ffu));
    r2 = (r2) + (r12);
    r2 = (r2) + ((r1 << 1u));
    r3 = (r12) + (r1);
    r3 = (r3) + (0x1u);
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r3 = _cfg_asr32(r3, 1u);
    r4 = (r3) | ((r2 << 8u));
    r4 = (r4) | ((lr << 16u));
    lr = (r6) | ((r7 << 8u));
    lr = (lr) | ((r8 << 16u));
    lr = (lr) | ((r9 << 24u));
    r4 = (r4) | ((r5 << 24u));
    r0 = (r0) + (0x200u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, lr);
    }
    lr = _cfg_rd8((r0 + 0x1ffu));
    r1 = (r1) + (lr);
    r1 = (r1) + ((r12 << 1u));
    r5 = (lr) + (r12);
    r5 = (r5) + (0x1u);
    r1 = (r1) + (0x2u);
    r1 = _cfg_asr32(r1, 2u);
    r5 = _cfg_asr32(r5, 1u);
    r6 = (r5) | ((r1 << 8u));
    r3 = (r6) | ((r3 << 16u));
    r2 = (r3) | ((r2 << 24u));
    r6 = (r0) + (0x200u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r11);
    }
    r3 = _cfg_rd8((r0 + 0x3ffu));
    r12 = (r12) + (r3);
    r12 = (r12) + ((lr << 1u));
    r6 = (r3) + (lr);
    r6 = (r6) + (0x1u);
    r12 = (r12) + (0x2u);
    r12 = _cfg_asr32(r12, 2u);
    r6 = _cfg_asr32(r6, 1u);
    r7 = (r6) | ((r12 << 8u));
    r5 = (r7) | ((r5 << 16u));
    r1 = (r5) | ((r1 << 24u));
    r0 = (r0) + (0x400u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r4 = _cfg_rd8((r0 + 0x1ffu));
    _cfg_wr32((r0 + 0x204u), r2);
    lr = (lr) + (r4);
    lr = (lr) + ((r3 << 1u));
    r5 = (r4) + (r3);
    r5 = (r5) + (0x1u);
    lr = (lr) + (0x2u);
    lr = _cfg_asr32(lr, 2u);
    r5 = _cfg_asr32(r5, 1u);
    r7 = (r5) | ((lr << 8u));
    r6 = (r7) | ((r6 << 16u));
    r12 = (r6) | ((r12 << 24u));
    _cfg_wr32((r0 + 0x200u), r12);
    r0 = (r0 + 0x200u);
    r2 = _cfg_rd8((r0 + 0x1ffu));
    _cfg_wr32((r0 + 0x204u), r1);
    r3 = (r3) + (r2);
    r3 = (r3) + ((r4 << 1u));
    r6 = (r2) + (r4);
    r6 = (r6) + (0x1u);
    r3 = (r3) + (0x2u);
    r3 = _cfg_asr32(r3, 2u);
    r6 = _cfg_asr32(r6, 1u);
    r7 = (r6) | ((r3 << 8u));
    r5 = (r7) | ((r5 << 16u));
    lr = (r5) | ((lr << 24u));
    _cfg_wr32((r0 + 0x200u), lr);
    r0 = (r0 + 0x200u);
    r1 = _cfg_rd8((r0 + 0x1ffu));
    _cfg_wr32((r0 + 0x204u), r12);
    r4 = (r4) + (r1);
    r4 = (r4) + ((r2 << 1u));
    r5 = (r1) + (r2);
    r5 = (r5) + (0x1u);
    r4 = (r4) + (0x2u);
    r4 = _cfg_asr32(r4, 2u);
    r5 = _cfg_asr32(r5, 1u);
    r7 = (r5) | ((r4 << 8u));
    r6 = (r7) | ((r6 << 16u));
    r3 = (r6) | ((r3 << 24u));
    _cfg_wr32((r0 + 0x200u), r3);
    r12 = _cfg_rd8((r0 + 0x3ffu));
    r3 = (r12) + (r1);
    r2 = (r2) + (r12);
    r1 = (r2) + ((r1 << 1u));
    r1 = (r1) + (0x2u);
    r3 = (r3) + (0x1u);
    r3 = _cfg_asr32(r3, 1u);
    r1 = _cfg_asr32(r1, 2u);
    r1 = (r3) | ((r1 << 8u));
    r1 = (r1) | ((r5 << 16u));
    r1 = (r1) | ((r4 << 24u));
    r2 = (r0) + (0x400u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, lr);
    }
    r11 = (r0) - (0xa00u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r10 = _cfg_rd32(sp + 16u);
    r12 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015944c, 612)
extern "C" u32 __h18_lift_0015944c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015944c");
extern "C" u32 __h18_lift_0015944c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r7 = (r0) & ~(0xff000000u);
    r0 = (r0) ^ (r3);
    r12 = (r3) & ~(0xff000000u);
    r3 = (r7) + (r12);
    r3 = (r3) - (0x3f00u);
    r0 = (r0) & (0x80000000u);
    r3 = (r3) - (0xfeu);
    _cfg_logic_f((r2) ^ (0x0u), N, Z);
    if (Z) { goto L_001595e8; }
    _cfg_logic_f((r5) ^ (0x0u), N, Z);
    if (Z) { goto L_00159570; }
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r8);
    _cfg_wr32(sp + 8u, r11);
    _cfg_wr32(sp + 12u, lr);
    r0 = (r1 >> 16u);
    r6 = (r4 >> 16u);
    r8 = (r1) & ~((r0 << 16u));
    r12 = (r0) * (r6);
    r7 = (r4) & ~((r6 << 16u));
    r6 = (r8) * (r6);
    r8 = (r7) * (r8);
    r7 = (r0) * (r7);
    r8 = _cfg_add_f(r8, (r6 << 16u), N, Z, C, V);
    r12 = (r12) + ((r6 >> 16u)) + (C ? 1u : 0u);
    r11 = (r2 >> 16u);
    r8 = _cfg_add_f(r8, (r7 << 16u), N, Z, C, V);
    r6 = (r5 >> 16u);
    r0 = (r12) + ((r7 >> 16u)) + (C ? 1u : 0u);
    lr = (r2) & ~((r11 << 16u));
    r12 = (r11) * (r6);
    r7 = (r5) & ~((r6 << 16u));
    r6 = (lr) * (r6);
    lr = (r7) * (lr);
    r7 = (r11) * (r7);
    lr = _cfg_add_f(lr, (r6 << 16u), N, Z, C, V);
    r12 = (r12) + ((r6 >> 16u)) + (C ? 1u : 0u);
    r6 = 0x0u;
    lr = _cfg_add_f(lr, (r7 << 16u), N, Z, C, V);
    r11 = (r12) + ((r7 >> 16u)) + (C ? 1u : 0u);
    r8 = _cfg_add_f(r8, r11, N, Z, C, V);
    r0 = (r0) + (0x0u) + (C ? 1u : 0u);
    r11 = _cfg_add_f(r8, lr, N, Z, C, V);
    { u32 _aa = (r8), _ab = (r0), _ac = C ? 1u : 0u; u64 _aw = static_cast<u64>(_aa) + static_cast<u64>(_ab) + static_cast<u64>(_ac); r8 = static_cast<u32>(_aw); N = (r8 >> 31) != 0; Z = (r8 == 0); C = (_aw >> 32) != 0; V = (((~(_aa ^ _ab)) & (_aa ^ r8)) >> 31) != 0; }
    r0 = (r0) + (0x0u) + (C ? 1u : 0u);
    r7 = _cfg_sub_f(r1, r2, N, Z, C, V);
    r1 = 0x0u;
    if (!C) { r1 = (~(r1)); }
    if (!C) { r6 = (r4) - (r5); }
    if (!Z) { r12 = _cfg_sub_f(r5, r4, N, Z, C, V); }
    r4 = (r7 >> 16u);
    if (Z) { r1 = 0x0u; }
    if (!C) { r6 = (r6) - (r7); }
    r5 = (r7) & ~((r4 << 16u));
    r7 = (r12 >> 16u);
    if (!C) { r1 = (~(r1)); }
    r2 = r6 + (r4 * r7);
    r12 = (r12) & ~((r7 << 16u));
    r7 = (r5) * (r7);
    r6 = (r12) * (r5);
    r12 = (r4) * (r12);
    r6 = _cfg_add_f(r6, (r7 << 16u), N, Z, C, V);
    r2 = (r2) + ((r7 >> 16u)) + (C ? 1u : 0u);
    r6 = _cfg_add_f(r6, (r12 << 16u), N, Z, C, V);
    r2 = (r2) + ((r12 >> 16u)) + (C ? 1u : 0u);
    r6 = _cfg_add_f(r11, r6, N, Z, C, V);
    lr = (lr) | ((lr << 2u));
    { u32 _aa = (r8), _ab = (r2), _ac = C ? 1u : 0u; u64 _aw = static_cast<u64>(_aa) + static_cast<u64>(_ab) + static_cast<u64>(_ac); r2 = static_cast<u32>(_aw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_aw >> 32) != 0; V = (((~(_aa ^ _ab)) & (_aa ^ r2)) >> 31) != 0; }
    { u32 _aa = (r0), _ab = (r1), _ac = C ? 1u : 0u; u64 _aw = static_cast<u64>(_aa) + static_cast<u64>(_ab) + static_cast<u64>(_ac); r1 = static_cast<u32>(_aw); N = (r1 >> 31) != 0; Z = (r1 == 0); C = (_aw >> 32) != 0; V = (((~(_aa ^ _ab)) & (_aa ^ r1)) >> 31) != 0; }
    r6 = (r6) | ((lr >> 2u));
    if (N) { r0 = _cfg_rd32(sp + 0u); r8 = _cfg_rd32(sp + 4u); r11 = _cfg_rd32(sp + 8u); sp += 16u; return r0; }
    r6 = _cfg_add_f(r6, r6, N, Z, C, V);
    { u32 _aa = (r2), _ab = (r2), _ac = C ? 1u : 0u; u64 _aw = static_cast<u64>(_aa) + static_cast<u64>(_ab) + static_cast<u64>(_ac); r2 = static_cast<u32>(_aw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_aw >> 32) != 0; V = (((~(_aa ^ _ab)) & (_aa ^ r2)) >> 31) != 0; }
    r1 = (r1) + (r1) + (C ? 1u : 0u);
    r3 = (r3) - (0x1u);
    r0 = _cfg_rd32(sp + 0u);
    r8 = _cfg_rd32(sp + 4u);
    r11 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00159570:;
    r5 = (r4 >> 16u);
    r7 = (r1 >> 16u);
    r6 = (r4) & ~((r5 << 16u));
    r12 = (r1) & ~((r7 << 16u));
    r4 = (r5) * (r7);
    r7 = (r6) * (r7);
    r1 = (r12) * (r6);
    r12 = (r5) * (r12);
    r1 = _cfg_add_f(r1, (r7 << 16u), N, Z, C, V);
    r4 = (r4) + ((r7 >> 16u)) + (C ? 1u : 0u);
    r7 = (r2 >> 16u);
    r1 = _cfg_add_f(r1, (r12 << 16u), N, Z, C, V);
    r4 = (r4) + ((r12 >> 16u)) + (C ? 1u : 0u);
    r12 = (r2) & ~((r7 << 16u));
    r2 = (r5) * (r7);
    r7 = (r6) * (r7);
    r6 = (r12) * (r6);
    r12 = (r5) * (r12);
    r6 = _cfg_add_f(r6, (r7 << 16u), N, Z, C, V);
    r2 = (r2) + ((r7 >> 16u)) + (C ? 1u : 0u);
    r6 = _cfg_add_f(r6, (r12 << 16u), N, Z, C, V);
    r5 = (r2) + ((r12 >> 16u)) + (C ? 1u : 0u);
    r2 = _cfg_add_f(r5, r1, N, Z, C, V);
    { u32 _aa = (r4), _ab = (0x0u), _ac = C ? 1u : 0u; u64 _aw = static_cast<u64>(_aa) + static_cast<u64>(_ab) + static_cast<u64>(_ac); r1 = static_cast<u32>(_aw); N = (r1 >> 31) != 0; Z = (r1 == 0); C = (_aw >> 32) != 0; V = (((~(_aa ^ _ab)) & (_aa ^ r1)) >> 31) != 0; }
    if (N) { return r0; }
    r6 = _cfg_add_f(r6, r6, N, Z, C, V);
    { u32 _aa = (r2), _ab = (r2), _ac = C ? 1u : 0u; u64 _aw = static_cast<u64>(_aa) + static_cast<u64>(_ab) + static_cast<u64>(_ac); r2 = static_cast<u32>(_aw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_aw >> 32) != 0; V = (((~(_aa ^ _ab)) & (_aa ^ r2)) >> 31) != 0; }
    r1 = (r1) + (r1) + (C ? 1u : 0u);
    r3 = (r3) - (0x1u);
    return r0;
L_001595e8:;
    _cfg_logic_f((r5) ^ (0x0u), N, Z);
    if (Z) { goto L_00159668; }
    r2 = (r1 >> 16u);
    r7 = (r4 >> 16u);
    r6 = (r1) & ~((r2 << 16u));
    r12 = (r4) & ~((r7 << 16u));
    r1 = (r2) * (r7);
    r7 = (r6) * (r7);
    r4 = (r12) * (r6);
    r12 = (r2) * (r12);
    r4 = _cfg_add_f(r4, (r7 << 16u), N, Z, C, V);
    r1 = (r1) + ((r7 >> 16u)) + (C ? 1u : 0u);
    r7 = (r5 >> 16u);
    r4 = _cfg_add_f(r4, (r12 << 16u), N, Z, C, V);
    r1 = (r1) + ((r12 >> 16u)) + (C ? 1u : 0u);
    r12 = (r5) & ~((r7 << 16u));
    r5 = (r2) * (r7);
    r7 = (r6) * (r7);
    r6 = (r12) * (r6);
    r12 = (r2) * (r12);
    r6 = _cfg_add_f(r6, (r7 << 16u), N, Z, C, V);
    r5 = (r5) + ((r7 >> 16u)) + (C ? 1u : 0u);
    r6 = _cfg_add_f(r6, (r12 << 16u), N, Z, C, V);
    r2 = (r5) + ((r12 >> 16u)) + (C ? 1u : 0u);
    r2 = _cfg_add_f(r2, r4, N, Z, C, V);
    { u32 _aa = (r1), _ab = (0x0u), _ac = C ? 1u : 0u; u64 _aw = static_cast<u64>(_aa) + static_cast<u64>(_ab) + static_cast<u64>(_ac); r1 = static_cast<u32>(_aw); N = (r1 >> 31) != 0; Z = (r1 == 0); C = (_aw >> 32) != 0; V = (((~(_aa ^ _ab)) & (_aa ^ r1)) >> 31) != 0; }
    if (N) { return r0; }
    r6 = _cfg_add_f(r6, r6, N, Z, C, V);
    { u32 _aa = (r2), _ab = (r2), _ac = C ? 1u : 0u; u64 _aw = static_cast<u64>(_aa) + static_cast<u64>(_ab) + static_cast<u64>(_ac); r2 = static_cast<u32>(_aw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_aw >> 32) != 0; V = (((~(_aa ^ _ab)) & (_aa ^ r2)) >> 31) != 0; }
    r1 = (r1) + (r1) + (C ? 1u : 0u);
    r3 = (r3) - (0x1u);
    return r0;
L_00159668:;
    r5 = (r4 >> 16u);
    r7 = (r1 >> 16u);
    r6 = (r4) & ~((r5 << 16u));
    r12 = (r1) & ~((r7 << 16u));
    r1 = (r5) * (r7);
    r7 = (r6) * (r7);
    r2 = (r12) * (r6);
    r6 = 0x0u;
    r12 = (r5) * (r12);
    r2 = _cfg_add_f(r2, (r7 << 16u), N, Z, C, V);
    r1 = (r1) + ((r7 >> 16u)) + (C ? 1u : 0u);
    r2 = _cfg_add_f(r2, (r12 << 16u), N, Z, C, V);
    { u32 _aa = (r1), _ab = ((r12 >> 16u)), _ac = C ? 1u : 0u; u64 _aw = static_cast<u64>(_aa) + static_cast<u64>(_ab) + static_cast<u64>(_ac); r1 = static_cast<u32>(_aw); N = (r1 >> 31) != 0; Z = (r1 == 0); C = (_aw >> 32) != 0; V = (((~(_aa ^ _ab)) & (_aa ^ r1)) >> 31) != 0; }
    if (N) { return r0; }
    r2 = _cfg_add_f(r2, r2, N, Z, C, V);
    r1 = (r1) + (r1) + (C ? 1u : 0u);
    r3 = (r3) - (0x1u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016f268, 852)
extern "C" u32 __h18_lift_0016f268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016f268");
extern "C" u32 __h18_lift_0016f268(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r10);
    _cfg_wr32(sp + 20u, r12);
    _cfg_wr32(sp + 24u, lr);
    r0 = (r11) - (0x400u);
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r3 = _cfg_rd8((r0 - 0x1u));
    r9 = (r2) & (0xffu);
    sp = (sp) - (0x34u);
    r1 = (r3) + (r9);
    r1 = (r1) + (0x1u);
    _cfg_wr32((sp + 0x30u), r3);
    r3 = _cfg_asr32(r1, 1u);
    r1 = (r2 << 16u);
    r10 = (r1 >> 24u);
    r1 = (r9) + (r10);
    r1 = (r1) + (0x1u);
    _cfg_wr32((sp + 0x2cu), r3);
    r3 = _cfg_asr32(r1, 1u);
    r1 = (r2 << 8u);
    _cfg_wr32((sp + 0x28u), r3);
    r1 = (r1 >> 24u);
    r3 = (r10) + (r1);
    r3 = (r3) + (0x1u);
    lr = _cfg_asr32(r3, 1u);
    r2 = (r2 >> 24u);
    r3 = (r1) + (r2);
    r3 = (r3) + (0x1u);
    r4 = _cfg_asr32(r3, 1u);
    r3 = _cfg_rd32((sp + 0x2cu));
    r11 = _cfg_rd32((sp + 0x28u));
    r3 = (r3) | ((r11 << 8u));
    r3 = (r3) | ((lr << 16u));
    r3 = (r3) | ((r4 << 24u));
    _cfg_wr32((r0 + 0x400u), r3);
    r0 = (r0 + 0x400u);
    r3 = (r7) & (0xffu);
    r12 = (r2) + (r3);
    r12 = (r12) + (0x1u);
    r5 = _cfg_asr32(r12, 1u);
    r12 = (r7 << 16u);
    r12 = (r12 >> 24u);
    r6 = (r3) + (r12);
    r6 = (r6) + (0x1u);
    r8 = _cfg_asr32(r6, 1u);
    r6 = (r7 << 8u);
    r6 = (r6 >> 24u);
    _cfg_wr32((sp + 0x24u), r8);
    r8 = (r12) + (r6);
    r8 = (r8) + (0x1u);
    r11 = _cfg_asr32(r8, 1u);
    r8 = (sp) + (0x1cu);
    r7 = (r7 >> 24u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r11);
    }
    r8 = _cfg_rd32((sp + 0x24u));
    r7 = (r6) + (r7);
    r7 = (r7) + (0x1u);
    r8 = (r5) | ((r8 << 8u));
    r8 = (r8) | ((r11 << 16u));
    r7 = _cfg_asr32(r7, 1u);
    r7 = (r8) | ((r7 << 24u));
    _cfg_wr32((r0 + 0x4u), r7);
    r7 = _cfg_rd8((r0 - 0x1u));
    r8 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0x18u), r7);
    r7 = (r7) + (r9);
    r7 = (r7) + ((r8 << 1u));
    r8 = (r8) + (r10);
    r8 = (r8) + ((r9 << 1u));
    r9 = (r9) + (r1);
    r9 = (r9) + ((r10 << 1u));
    r10 = (r10) + (r2);
    r10 = (r10) + ((r1 << 1u));
    r1 = (r1) + (r3);
    r8 = (r8) + (0x2u);
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r8 = _cfg_asr32(r8, 2u);
    r1 = (r1) + ((r2 << 1u));
    r9 = (r9) + (0x2u);
    r9 = _cfg_asr32(r9, 2u);
    r2 = (r2) + (r12);
    r11 = (r7) | ((r8 << 8u));
    r10 = (r10) + (0x2u);
    r10 = _cfg_asr32(r10, 2u);
    r11 = (r11) | ((r9 << 16u));
    r2 = (r2) + ((r3 << 1u));
    r2 = (r2) + (0x2u);
    r11 = (r11) | ((r10 << 24u));
    _cfg_wr32((r0 + 0x400u), r11);
    r0 = (r0 + 0x400u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32((sp + 0x14u), r2);
    r2 = (r3) + (r6);
    r2 = (r2) + ((r12 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32((sp + 0x10u), r2);
    r2 = _cfg_rd32((sp + 0x1cu));
    r1 = (r1) + (0x2u);
    r2 = (r12) + (r2);
    r2 = (r2) + ((r6 << 1u));
    r2 = (r2) + (0x2u);
    r3 = _cfg_asr32(r2, 2u);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_asr32(r1, 2u);
    r12 = (r1) | ((r2 << 8u));
    r2 = _cfg_rd32((sp + 0x10u));
    r6 = (r10) | ((r1 << 8u));
    r2 = (r12) | ((r2 << 16u));
    r2 = (r2) | ((r3 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd8((r0 - 0x1u));
    r3 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0xcu), r2);
    r2 = (r2) + (r3);
    r3 = _cfg_rd32((sp + 0x18u));
    r2 = (r2) + ((r3 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r3 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x8u), r2);
    r2 = (r2) | ((r3 << 8u));
    r3 = _cfg_rd32((sp + 0x28u));
    r2 = (r2) | ((r3 << 16u));
    r2 = (r2) | ((lr << 24u));
    _cfg_wr32((r0 + 0x400u), r2);
    r0 = (r0 + 0x400u);
    r3 = _cfg_rd32((sp + 0x24u));
    r2 = (r4) | ((r5 << 8u));
    r11 = _cfg_rd32((sp + 0x20u));
    r2 = (r2) | ((r3 << 16u));
    r2 = (r2) | ((r11 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r3 = _cfg_rd8((r0 - 0x1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r12 = (r3) + (r2);
    r2 = _cfg_rd32((sp + 0xcu));
    r2 = (r12) + ((r2 << 1u));
    r2 = (r2) + (0x2u);
    r12 = _cfg_asr32(r2, 2u);
    r2 = (r12) | ((r7 << 8u));
    r2 = (r2) | ((r8 << 16u));
    r2 = (r2) | ((r9 << 24u));
    _cfg_wr32((r0 + 0x400u), r2);
    r0 = (r0 + 0x400u);
    r2 = _cfg_rd32((sp + 0x14u));
    r6 = (r6) | ((r2 << 16u));
    r2 = _cfg_rd32((sp + 0x10u));
    r2 = (r6) | ((r2 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r6 = _cfg_rd8((r0 - 0x1u));
    r2 = _cfg_rd32((sp + 0xcu));
    r11 = _cfg_rd32((sp + 0x8u));
    r2 = (r6) + (r2);
    r2 = (r2) + ((r3 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32((sp + 0x4u), r2);
    r2 = (r2) | ((r11 << 8u));
    r11 = _cfg_rd32((sp + 0x2cu));
    r2 = (r2) | ((r11 << 16u));
    r11 = _cfg_rd32((sp + 0x28u));
    r2 = (r2) | ((r11 << 24u));
    _cfg_wr32((r0 + 0x400u), r2);
    r0 = (r0 + 0x400u);
    r2 = (lr) | ((r4 << 8u));
    r11 = _cfg_rd32((sp + 0x24u));
    r2 = (r2) | ((r5 << 16u));
    r2 = (r2) | ((r11 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r11 = _cfg_rd8((r0 - 0x1u));
    r2 = (r11) + (r3);
    r2 = (r2) + ((r6 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32(sp, r2);
    r2 = (r2) | ((r12 << 8u));
    r2 = (r2) | ((r7 << 16u));
    r2 = (r2) | ((r8 << 24u));
    _cfg_wr32((r0 + 0x400u), r2);
    r0 = (r0 + 0x400u);
    r2 = (r9) | ((r10 << 8u));
    r3 = (r2) | ((r1 << 16u));
    r2 = _cfg_rd32((sp + 0x14u));
    r2 = (r3) | ((r2 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd8((r0 - 0x1u));
    r3 = (r2) + (r6);
    r3 = (r3) + ((r11 << 1u));
    r3 = (r3) + (0x2u);
    r6 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_asr32(r3, 2u);
    r3 = (r3) | ((r6 << 8u));
    r6 = _cfg_rd32((sp + 0x8u));
    r3 = (r3) | ((r6 << 16u));
    r6 = _cfg_rd32((sp + 0x2cu));
    r3 = (r3) | ((r6 << 24u));
    _cfg_wr32((r0 + 0x400u), r3);
    r0 = (r0 + 0x400u);
    r3 = _cfg_rd32((sp + 0x28u));
    r3 = (r3) | ((lr << 8u));
    r3 = (r3) | ((r4 << 16u));
    r3 = (r3) | ((r5 << 24u));
    _cfg_wr32((r0 + 0x4u), r3);
    r3 = _cfg_rd8((r0 - 0x1u));
    r3 = (r3) + (r11);
    r2 = (r3) + ((r2 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r3 = _cfg_rd32(sp);
    r2 = (r2) | ((r3 << 8u));
    r2 = (r2) | ((r12 << 16u));
    r2 = (r2) | ((r7 << 24u));
    r0 = (r0) + (0x400u);
    _cfg_wr32(r0, r2);
    r2 = (r8) | ((r9 << 8u));
    r2 = (r2) | ((r10 << 16u));
    r1 = (r2) | ((r1 << 24u));
    _cfg_wr32((r0 + 0x4u), r1);
    sp = (sp) + (0x34u);
    r11 = (r0) - (0x1c00u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r10 = _cfg_rd32(sp + 16u);
    r12 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00175868, 852)
extern "C" u32 __h18_lift_00175868(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00175868");
extern "C" u32 __h18_lift_00175868(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r10);
    _cfg_wr32(sp + 20u, r12);
    _cfg_wr32(sp + 24u, lr);
    r0 = (r11) - (0x100u);
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r3 = _cfg_rd8((r0 - 0x1u));
    r9 = (r2) & (0xffu);
    sp = (sp) - (0x34u);
    r1 = (r3) + (r9);
    r1 = (r1) + (0x1u);
    _cfg_wr32((sp + 0x30u), r3);
    r3 = _cfg_asr32(r1, 1u);
    r1 = (r2 << 16u);
    r10 = (r1 >> 24u);
    r1 = (r9) + (r10);
    r1 = (r1) + (0x1u);
    _cfg_wr32((sp + 0x2cu), r3);
    r3 = _cfg_asr32(r1, 1u);
    r1 = (r2 << 8u);
    _cfg_wr32((sp + 0x28u), r3);
    r1 = (r1 >> 24u);
    r3 = (r10) + (r1);
    r3 = (r3) + (0x1u);
    lr = _cfg_asr32(r3, 1u);
    r2 = (r2 >> 24u);
    r3 = (r1) + (r2);
    r3 = (r3) + (0x1u);
    r4 = _cfg_asr32(r3, 1u);
    r3 = _cfg_rd32((sp + 0x2cu));
    r11 = _cfg_rd32((sp + 0x28u));
    r3 = (r3) | ((r11 << 8u));
    r3 = (r3) | ((lr << 16u));
    r3 = (r3) | ((r4 << 24u));
    _cfg_wr32((r0 + 0x100u), r3);
    r0 = (r0 + 0x100u);
    r3 = (r7) & (0xffu);
    r12 = (r2) + (r3);
    r12 = (r12) + (0x1u);
    r5 = _cfg_asr32(r12, 1u);
    r12 = (r7 << 16u);
    r12 = (r12 >> 24u);
    r6 = (r3) + (r12);
    r6 = (r6) + (0x1u);
    r8 = _cfg_asr32(r6, 1u);
    r6 = (r7 << 8u);
    r6 = (r6 >> 24u);
    _cfg_wr32((sp + 0x24u), r8);
    r8 = (r12) + (r6);
    r8 = (r8) + (0x1u);
    r11 = _cfg_asr32(r8, 1u);
    r8 = (sp) + (0x1cu);
    r7 = (r7 >> 24u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r11);
    }
    r8 = _cfg_rd32((sp + 0x24u));
    r7 = (r6) + (r7);
    r7 = (r7) + (0x1u);
    r8 = (r5) | ((r8 << 8u));
    r8 = (r8) | ((r11 << 16u));
    r7 = _cfg_asr32(r7, 1u);
    r7 = (r8) | ((r7 << 24u));
    _cfg_wr32((r0 + 0x4u), r7);
    r7 = _cfg_rd8((r0 - 0x1u));
    r8 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0x18u), r7);
    r7 = (r7) + (r9);
    r7 = (r7) + ((r8 << 1u));
    r8 = (r8) + (r10);
    r8 = (r8) + ((r9 << 1u));
    r9 = (r9) + (r1);
    r9 = (r9) + ((r10 << 1u));
    r10 = (r10) + (r2);
    r10 = (r10) + ((r1 << 1u));
    r1 = (r1) + (r3);
    r8 = (r8) + (0x2u);
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r8 = _cfg_asr32(r8, 2u);
    r1 = (r1) + ((r2 << 1u));
    r9 = (r9) + (0x2u);
    r9 = _cfg_asr32(r9, 2u);
    r2 = (r2) + (r12);
    r11 = (r7) | ((r8 << 8u));
    r10 = (r10) + (0x2u);
    r10 = _cfg_asr32(r10, 2u);
    r11 = (r11) | ((r9 << 16u));
    r2 = (r2) + ((r3 << 1u));
    r2 = (r2) + (0x2u);
    r11 = (r11) | ((r10 << 24u));
    _cfg_wr32((r0 + 0x100u), r11);
    r0 = (r0 + 0x100u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32((sp + 0x14u), r2);
    r2 = (r3) + (r6);
    r2 = (r2) + ((r12 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32((sp + 0x10u), r2);
    r2 = _cfg_rd32((sp + 0x1cu));
    r1 = (r1) + (0x2u);
    r2 = (r12) + (r2);
    r2 = (r2) + ((r6 << 1u));
    r2 = (r2) + (0x2u);
    r3 = _cfg_asr32(r2, 2u);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_asr32(r1, 2u);
    r12 = (r1) | ((r2 << 8u));
    r2 = _cfg_rd32((sp + 0x10u));
    r6 = (r10) | ((r1 << 8u));
    r2 = (r12) | ((r2 << 16u));
    r2 = (r2) | ((r3 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd8((r0 - 0x1u));
    r3 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0xcu), r2);
    r2 = (r2) + (r3);
    r3 = _cfg_rd32((sp + 0x18u));
    r2 = (r2) + ((r3 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r3 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x8u), r2);
    r2 = (r2) | ((r3 << 8u));
    r3 = _cfg_rd32((sp + 0x28u));
    r2 = (r2) | ((r3 << 16u));
    r2 = (r2) | ((lr << 24u));
    _cfg_wr32((r0 + 0x100u), r2);
    r0 = (r0 + 0x100u);
    r3 = _cfg_rd32((sp + 0x24u));
    r2 = (r4) | ((r5 << 8u));
    r11 = _cfg_rd32((sp + 0x20u));
    r2 = (r2) | ((r3 << 16u));
    r2 = (r2) | ((r11 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r3 = _cfg_rd8((r0 - 0x1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r12 = (r3) + (r2);
    r2 = _cfg_rd32((sp + 0xcu));
    r2 = (r12) + ((r2 << 1u));
    r2 = (r2) + (0x2u);
    r12 = _cfg_asr32(r2, 2u);
    r2 = (r12) | ((r7 << 8u));
    r2 = (r2) | ((r8 << 16u));
    r2 = (r2) | ((r9 << 24u));
    _cfg_wr32((r0 + 0x100u), r2);
    r0 = (r0 + 0x100u);
    r2 = _cfg_rd32((sp + 0x14u));
    r6 = (r6) | ((r2 << 16u));
    r2 = _cfg_rd32((sp + 0x10u));
    r2 = (r6) | ((r2 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r6 = _cfg_rd8((r0 - 0x1u));
    r2 = _cfg_rd32((sp + 0xcu));
    r11 = _cfg_rd32((sp + 0x8u));
    r2 = (r6) + (r2);
    r2 = (r2) + ((r3 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32((sp + 0x4u), r2);
    r2 = (r2) | ((r11 << 8u));
    r11 = _cfg_rd32((sp + 0x2cu));
    r2 = (r2) | ((r11 << 16u));
    r11 = _cfg_rd32((sp + 0x28u));
    r2 = (r2) | ((r11 << 24u));
    _cfg_wr32((r0 + 0x100u), r2);
    r0 = (r0 + 0x100u);
    r2 = (lr) | ((r4 << 8u));
    r11 = _cfg_rd32((sp + 0x24u));
    r2 = (r2) | ((r5 << 16u));
    r2 = (r2) | ((r11 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r11 = _cfg_rd8((r0 - 0x1u));
    r2 = (r11) + (r3);
    r2 = (r2) + ((r6 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32(sp, r2);
    r2 = (r2) | ((r12 << 8u));
    r2 = (r2) | ((r7 << 16u));
    r2 = (r2) | ((r8 << 24u));
    _cfg_wr32((r0 + 0x100u), r2);
    r0 = (r0 + 0x100u);
    r2 = (r9) | ((r10 << 8u));
    r3 = (r2) | ((r1 << 16u));
    r2 = _cfg_rd32((sp + 0x14u));
    r2 = (r3) | ((r2 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd8((r0 - 0x1u));
    r3 = (r2) + (r6);
    r3 = (r3) + ((r11 << 1u));
    r3 = (r3) + (0x2u);
    r6 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_asr32(r3, 2u);
    r3 = (r3) | ((r6 << 8u));
    r6 = _cfg_rd32((sp + 0x8u));
    r3 = (r3) | ((r6 << 16u));
    r6 = _cfg_rd32((sp + 0x2cu));
    r3 = (r3) | ((r6 << 24u));
    _cfg_wr32((r0 + 0x100u), r3);
    r0 = (r0 + 0x100u);
    r3 = _cfg_rd32((sp + 0x28u));
    r3 = (r3) | ((lr << 8u));
    r3 = (r3) | ((r4 << 16u));
    r3 = (r3) | ((r5 << 24u));
    _cfg_wr32((r0 + 0x4u), r3);
    r3 = _cfg_rd8((r0 - 0x1u));
    r3 = (r3) + (r11);
    r2 = (r3) + ((r2 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r3 = _cfg_rd32(sp);
    r2 = (r2) | ((r3 << 8u));
    r2 = (r2) | ((r12 << 16u));
    r2 = (r2) | ((r7 << 24u));
    r0 = (r0) + (0x100u);
    _cfg_wr32(r0, r2);
    r2 = (r8) | ((r9 << 8u));
    r2 = (r2) | ((r10 << 16u));
    r1 = (r2) | ((r1 << 24u));
    _cfg_wr32((r0 + 0x4u), r1);
    sp = (sp) + (0x34u);
    r11 = (r0) - (0x700u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r10 = _cfg_rd32(sp + 16u);
    r12 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017be68, 852)
extern "C" u32 __h18_lift_0017be68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017be68");
extern "C" u32 __h18_lift_0017be68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r10);
    _cfg_wr32(sp + 20u, r12);
    _cfg_wr32(sp + 24u, lr);
    r0 = (r11) - (0x200u);
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r3 = _cfg_rd8((r0 - 0x1u));
    r9 = (r2) & (0xffu);
    sp = (sp) - (0x34u);
    r1 = (r3) + (r9);
    r1 = (r1) + (0x1u);
    _cfg_wr32((sp + 0x30u), r3);
    r3 = _cfg_asr32(r1, 1u);
    r1 = (r2 << 16u);
    r10 = (r1 >> 24u);
    r1 = (r9) + (r10);
    r1 = (r1) + (0x1u);
    _cfg_wr32((sp + 0x2cu), r3);
    r3 = _cfg_asr32(r1, 1u);
    r1 = (r2 << 8u);
    _cfg_wr32((sp + 0x28u), r3);
    r1 = (r1 >> 24u);
    r3 = (r10) + (r1);
    r3 = (r3) + (0x1u);
    lr = _cfg_asr32(r3, 1u);
    r2 = (r2 >> 24u);
    r3 = (r1) + (r2);
    r3 = (r3) + (0x1u);
    r4 = _cfg_asr32(r3, 1u);
    r3 = _cfg_rd32((sp + 0x2cu));
    r11 = _cfg_rd32((sp + 0x28u));
    r3 = (r3) | ((r11 << 8u));
    r3 = (r3) | ((lr << 16u));
    r3 = (r3) | ((r4 << 24u));
    _cfg_wr32((r0 + 0x200u), r3);
    r0 = (r0 + 0x200u);
    r3 = (r7) & (0xffu);
    r12 = (r2) + (r3);
    r12 = (r12) + (0x1u);
    r5 = _cfg_asr32(r12, 1u);
    r12 = (r7 << 16u);
    r12 = (r12 >> 24u);
    r6 = (r3) + (r12);
    r6 = (r6) + (0x1u);
    r8 = _cfg_asr32(r6, 1u);
    r6 = (r7 << 8u);
    r6 = (r6 >> 24u);
    _cfg_wr32((sp + 0x24u), r8);
    r8 = (r12) + (r6);
    r8 = (r8) + (0x1u);
    r11 = _cfg_asr32(r8, 1u);
    r8 = (sp) + (0x1cu);
    r7 = (r7 >> 24u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r11);
    }
    r8 = _cfg_rd32((sp + 0x24u));
    r7 = (r6) + (r7);
    r7 = (r7) + (0x1u);
    r8 = (r5) | ((r8 << 8u));
    r8 = (r8) | ((r11 << 16u));
    r7 = _cfg_asr32(r7, 1u);
    r7 = (r8) | ((r7 << 24u));
    _cfg_wr32((r0 + 0x4u), r7);
    r7 = _cfg_rd8((r0 - 0x1u));
    r8 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0x18u), r7);
    r7 = (r7) + (r9);
    r7 = (r7) + ((r8 << 1u));
    r8 = (r8) + (r10);
    r8 = (r8) + ((r9 << 1u));
    r9 = (r9) + (r1);
    r9 = (r9) + ((r10 << 1u));
    r10 = (r10) + (r2);
    r10 = (r10) + ((r1 << 1u));
    r1 = (r1) + (r3);
    r8 = (r8) + (0x2u);
    r7 = (r7) + (0x2u);
    r7 = _cfg_asr32(r7, 2u);
    r8 = _cfg_asr32(r8, 2u);
    r1 = (r1) + ((r2 << 1u));
    r9 = (r9) + (0x2u);
    r9 = _cfg_asr32(r9, 2u);
    r2 = (r2) + (r12);
    r11 = (r7) | ((r8 << 8u));
    r10 = (r10) + (0x2u);
    r10 = _cfg_asr32(r10, 2u);
    r11 = (r11) | ((r9 << 16u));
    r2 = (r2) + ((r3 << 1u));
    r2 = (r2) + (0x2u);
    r11 = (r11) | ((r10 << 24u));
    _cfg_wr32((r0 + 0x200u), r11);
    r0 = (r0 + 0x200u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32((sp + 0x14u), r2);
    r2 = (r3) + (r6);
    r2 = (r2) + ((r12 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32((sp + 0x10u), r2);
    r2 = _cfg_rd32((sp + 0x1cu));
    r1 = (r1) + (0x2u);
    r2 = (r12) + (r2);
    r2 = (r2) + ((r6 << 1u));
    r2 = (r2) + (0x2u);
    r3 = _cfg_asr32(r2, 2u);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_asr32(r1, 2u);
    r12 = (r1) | ((r2 << 8u));
    r2 = _cfg_rd32((sp + 0x10u));
    r6 = (r10) | ((r1 << 8u));
    r2 = (r12) | ((r2 << 16u));
    r2 = (r2) | ((r3 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd8((r0 - 0x1u));
    r3 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0xcu), r2);
    r2 = (r2) + (r3);
    r3 = _cfg_rd32((sp + 0x18u));
    r2 = (r2) + ((r3 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r3 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x8u), r2);
    r2 = (r2) | ((r3 << 8u));
    r3 = _cfg_rd32((sp + 0x28u));
    r2 = (r2) | ((r3 << 16u));
    r2 = (r2) | ((lr << 24u));
    _cfg_wr32((r0 + 0x200u), r2);
    r0 = (r0 + 0x200u);
    r3 = _cfg_rd32((sp + 0x24u));
    r2 = (r4) | ((r5 << 8u));
    r11 = _cfg_rd32((sp + 0x20u));
    r2 = (r2) | ((r3 << 16u));
    r2 = (r2) | ((r11 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r3 = _cfg_rd8((r0 - 0x1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r12 = (r3) + (r2);
    r2 = _cfg_rd32((sp + 0xcu));
    r2 = (r12) + ((r2 << 1u));
    r2 = (r2) + (0x2u);
    r12 = _cfg_asr32(r2, 2u);
    r2 = (r12) | ((r7 << 8u));
    r2 = (r2) | ((r8 << 16u));
    r2 = (r2) | ((r9 << 24u));
    _cfg_wr32((r0 + 0x200u), r2);
    r0 = (r0 + 0x200u);
    r2 = _cfg_rd32((sp + 0x14u));
    r6 = (r6) | ((r2 << 16u));
    r2 = _cfg_rd32((sp + 0x10u));
    r2 = (r6) | ((r2 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r6 = _cfg_rd8((r0 - 0x1u));
    r2 = _cfg_rd32((sp + 0xcu));
    r11 = _cfg_rd32((sp + 0x8u));
    r2 = (r6) + (r2);
    r2 = (r2) + ((r3 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32((sp + 0x4u), r2);
    r2 = (r2) | ((r11 << 8u));
    r11 = _cfg_rd32((sp + 0x2cu));
    r2 = (r2) | ((r11 << 16u));
    r11 = _cfg_rd32((sp + 0x28u));
    r2 = (r2) | ((r11 << 24u));
    _cfg_wr32((r0 + 0x200u), r2);
    r0 = (r0 + 0x200u);
    r2 = (lr) | ((r4 << 8u));
    r11 = _cfg_rd32((sp + 0x24u));
    r2 = (r2) | ((r5 << 16u));
    r2 = (r2) | ((r11 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r11 = _cfg_rd8((r0 - 0x1u));
    r2 = (r11) + (r3);
    r2 = (r2) + ((r6 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    _cfg_wr32(sp, r2);
    r2 = (r2) | ((r12 << 8u));
    r2 = (r2) | ((r7 << 16u));
    r2 = (r2) | ((r8 << 24u));
    _cfg_wr32((r0 + 0x200u), r2);
    r0 = (r0 + 0x200u);
    r2 = (r9) | ((r10 << 8u));
    r3 = (r2) | ((r1 << 16u));
    r2 = _cfg_rd32((sp + 0x14u));
    r2 = (r3) | ((r2 << 24u));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd8((r0 - 0x1u));
    r3 = (r2) + (r6);
    r3 = (r3) + ((r11 << 1u));
    r3 = (r3) + (0x2u);
    r6 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_asr32(r3, 2u);
    r3 = (r3) | ((r6 << 8u));
    r6 = _cfg_rd32((sp + 0x8u));
    r3 = (r3) | ((r6 << 16u));
    r6 = _cfg_rd32((sp + 0x2cu));
    r3 = (r3) | ((r6 << 24u));
    _cfg_wr32((r0 + 0x200u), r3);
    r0 = (r0 + 0x200u);
    r3 = _cfg_rd32((sp + 0x28u));
    r3 = (r3) | ((lr << 8u));
    r3 = (r3) | ((r4 << 16u));
    r3 = (r3) | ((r5 << 24u));
    _cfg_wr32((r0 + 0x4u), r3);
    r3 = _cfg_rd8((r0 - 0x1u));
    r3 = (r3) + (r11);
    r2 = (r3) + ((r2 << 1u));
    r2 = (r2) + (0x2u);
    r2 = _cfg_asr32(r2, 2u);
    r3 = _cfg_rd32(sp);
    r2 = (r2) | ((r3 << 8u));
    r2 = (r2) | ((r12 << 16u));
    r2 = (r2) | ((r7 << 24u));
    r0 = (r0) + (0x200u);
    _cfg_wr32(r0, r2);
    r2 = (r8) | ((r9 << 8u));
    r2 = (r2) | ((r10 << 16u));
    r1 = (r2) | ((r1 << 24u));
    _cfg_wr32((r0 + 0x4u), r1);
    sp = (sp) + (0x34u);
    r11 = (r0) - (0xe00u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r10 = _cfg_rd32(sp + 16u);
    r12 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a263c, 1008)
extern "C" u32 __h18_lift_002a263c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a263c");
extern "C" u32 __h18_lift_002a263c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

// DECOMP_FUNC(0x00207554, 1572)
extern "C" u32 __h18_lift_00207554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00207554");
extern "C" u32 __h18_lift_00207554(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = (r0) + (0x10u);
    r1 = 0x4ea81cu;
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    { u32 _b = r4;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    r3 = (r1) + (0x100u);
    r2 = (r1) + (0x110u);
    r12 = (r1) + (0x110u);
    s[1] = 0x3f000000u;
    s[2] = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    r3 = r2;
    s[10] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    r2 = (r1) + (0x100u);
    s[5] = _cfg_rd32(r3);
    s[4] = _cfg_rd32((r1 + 0x100u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r3 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r3 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r3 + 0xcu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    r3 = r2;
    r2 = (r1) + (0x120u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x10cu), s[4]);
    { u32 _b = r3;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    r2 = (r0) + (0x20u);
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    r2 = (r0) + (0x10u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    r2 = (r1) + (0x100u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    s[5] = _cfg_rd32((r1 + 0x110u));
    s[4] = _cfg_rd32((r1 + 0x100u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r1 + 0x114u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r12 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r12 + 0xcu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r2 + 0xcu), s[4]);
    s[5] = _cfg_rd32((r1 + 0x120u));
    s[4] = _cfg_rd32((r1 + 0x100u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r1 + 0x124u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r1 + 0x128u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r1 + 0x12cu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x10cu), s[4]);
    _cfg_wr32(r12, s[1]);
    _cfg_wr32((r12 + 0x4u), s[1]);
    _cfg_wr32((r12 + 0x8u), s[1]);
    _cfg_wr32((r12 + 0xcu), s[2]);
    s[4] = _cfg_rd32((r1 + 0x100u));
    s[5] = _cfg_rd32(r12);
    r2 = (r1) + (0x100u);
    r3 = r12;
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    r4 = (r0) + (0x20u);
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r12 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r12 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r12 + 0xcu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    r12 = (r2) + (0x4u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x10cu), s[4]);
    s[12] = _cfg_rd32((r0 + 0x2cu));
    s[11] = _cfg_rd32(r2);
    s[9] = _cfg_rd32((r2 + 0xcu));
    { u32 _b = r4;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r4 = (r0) + (0x10u);
    { u32 _b = r12;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    }
    r12 = (r1) + (0x110u);
    _cfg_wr32((r2 + 0xcu), s[12]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[12] = _cfg_rd32((r0 + 0x1cu));
    { u32 _b = r4;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r3 + 0xcu), s[12]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[5] = s[4];
    s[4] = _cfg_rd32(r2);
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32(r2, s[4]);
    s[4] = _cfg_rd32((r2 + 0x4u));
    s[5] = _cfg_rd32((r3 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r2 + 0x4u), s[4]);
    s[4] = _cfg_rd32((r2 + 0x8u));
    s[5] = _cfg_rd32((r3 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r2 + 0x8u), s[4]);
    s[5] = _cfg_rd32((r3 + 0xcu));
    s[4] = _cfg_rd32((r2 + 0xcu));
    r3 = r2;
    r4 = (r3) + (0x4u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r2 + 0xcu), s[4]);
    s[12] = _cfg_rd32(r3);
    r2 = (r1) + (0x124u);
    { u32 _b = r4;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r1 + 0x120u), s[12]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    r2 = (r0) + (0x30u);
    s[12] = _cfg_rd32((r0 + 0x3cu));
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r2 = (r0) + (0x20u);
    _cfg_wr32((r3 + 0xcu), s[12]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[12] = _cfg_rd32((r0 + 0x2cu));
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r2 = (r1) + (0x100u);
    _cfg_wr32((r1 + 0x11cu), s[12]);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[5] = _cfg_rd32(r12);
    s[4] = _cfg_rd32((r1 + 0x100u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r12 + 0x4u));
    s[13] = s[10];
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r12 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r12 + 0xcu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r2 + 0xcu), s[4]);
    s[5] = _cfg_rd32((r1 + 0x120u));
    s[4] = _cfg_rd32((r1 + 0x100u));
    r2 = (r12) + (0x4u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r1 + 0x124u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r1 + 0x128u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r1 + 0x12cu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    s[5] = s[1];
    _cfg_wr32((r1 + 0x10cu), s[4]);
    s[4] = s[1];
    _cfg_wr32(r12, s[1]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    r2 = (r1) + (0x100u);
    _cfg_wr32((r12 + 0xcu), s[2]);
    s[1] = _cfg_rd32((r1 + 0x100u));
    s[2] = _cfg_rd32(r12);
    s[4] = 0x40400000u;
    s[5] = 0x3f800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    r4 = r2;
    r3 = r2;
    r2 = (r1) + (0x110u);
    _cfg_wr32((r1 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x104u));
    s[2] = _cfg_rd32((r12 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x108u));
    s[2] = _cfg_rd32((r12 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x108u), s[1]);
    s[2] = _cfg_rd32((r12 + 0xcu));
    s[1] = _cfg_rd32((r1 + 0x10cu));
    r12 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = 0x40000000u;
    s[12] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[2]));
    s[13] = _cfg_u32(_cfg_f32(s[13]) - (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[10]) - _cfg_f32(s[3]));
    _cfg_wr32((r1 + 0x10cu), s[1]);
    s[1] = 0xc0000000u;
    s[6] = _cfg_rd32(r4);
    s[1] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[1]));
    s[12] = _cfg_u32(_cfg_f32(s[12]) - (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[13]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r4 + 0x4u));
    s[5] = _cfg_rd32((r4 + 0x8u));
    s[4] = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r3, s[12]);
    _cfg_wr32((r3 + 0x4u), s[12]);
    _cfg_wr32((r3 + 0x8u), s[12]);
    _cfg_wr32((r3 + 0xcu), r12);
    r3 = (r0) + (0x14u);
    s[10] = _cfg_rd32((r0 + 0x10u));
    { u32 _b = r3;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    r3 = (r2) + (0x4u);
    _cfg_wr32((r1 + 0x110u), s[10]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[12]);
    _cfg_wr32(_b + 4u, s[13]);
    _cfg_wr32(_b + 8u, s[14]);
    }
    r3 = r2;
    s[12] = _cfg_rd32(r2);
    s[10] = _cfg_rd32(r4);
    r2 = r4;
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[12]));
    _cfg_wr32(r4, s[10]);
    s[10] = _cfg_rd32((r4 + 0x4u));
    s[12] = _cfg_rd32((r3 + 0x4u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[12]));
    _cfg_wr32((r4 + 0x4u), s[10]);
    s[10] = _cfg_rd32((r4 + 0x8u));
    s[12] = _cfg_rd32((r3 + 0x8u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[12]));
    _cfg_wr32((r4 + 0x8u), s[10]);
    s[12] = _cfg_rd32((r3 + 0xcu));
    goto L_00207950;
L_00207950:;
    s[10] = _cfg_rd32((r4 + 0xcu));
    r2 = (r2) + (0x4u);
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[12]));
    _cfg_wr32((r4 + 0xcu), s[10]);
    s[10] = _cfg_rd32(r4);
    s[14] = _cfg_rd32((r4 + 0xcu));
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    }
    r2 = (r1) + (0x124u);
    _cfg_wr32((r1 + 0x120u), s[10]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[12]);
    _cfg_wr32(_b + 4u, s[13]);
    _cfg_wr32(_b + 8u, s[14]);
    }
    r2 = (r3) + (0x4u);
    _cfg_wr32(r4, s[0]);
    _cfg_wr32((r4 + 0x4u), s[0]);
    _cfg_wr32((r4 + 0x8u), s[0]);
    _cfg_wr32((r4 + 0xcu), r12);
    _cfg_wr32(r3, s[11]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[7]);
    _cfg_wr32(_b + 4u, s[8]);
    }
    r2 = r4;
    _cfg_wr32((r3 + 0xcu), s[9]);
    s[7] = _cfg_rd32(r3);
    s[0] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    _cfg_wr32(r4, s[0]);
    s[0] = _cfg_rd32((r4 + 0x4u));
    s[7] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    _cfg_wr32((r4 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[7] = _cfg_rd32((r3 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[7] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_rd32((r4 + 0xcu));
    r3 = r2;
    r2 = (r1) + (0x110u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    _cfg_wr32((r4 + 0xcu), s[0]);
    s[7] = _cfg_rd32(r3);
    s[0] = _cfg_rd32((r1 + 0x120u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[7]));
    _cfg_wr32((r1 + 0x120u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x124u));
    s[7] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[7]));
    _cfg_wr32((r1 + 0x124u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x128u));
    s[7] = _cfg_rd32((r3 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[7]));
    _cfg_wr32((r1 + 0x128u), s[0]);
    s[7] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_rd32((r1 + 0x12cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[7]));
    _cfg_wr32((r1 + 0x12cu), s[0]);
    _cfg_wr32(r3, s[2]);
    _cfg_wr32((r3 + 0x4u), s[2]);
    _cfg_wr32((r3 + 0x8u), s[2]);
    _cfg_wr32((r3 + 0xcu), r12);
    _cfg_wr32((r1 + 0x110u), s[6]);
    _cfg_wr32((r1 + 0x114u), s[3]);
    _cfg_wr32((r1 + 0x118u), s[5]);
    _cfg_wr32((r1 + 0x11cu), s[4]);
    r3 = r2;
    s[0] = _cfg_rd32(r4);
    s[2] = _cfg_rd32(r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32(r4, s[0]);
    s[0] = _cfg_rd32((r4 + 0x4u));
    s[2] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[2] = _cfg_rd32((r3 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[2] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_rd32((r4 + 0xcu));
    r3 = r4;
    r2 = r3;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    r0 = (r0) + (0x20u);
    r3 = (r1) + (0x110u);
    _cfg_wr32((r4 + 0xcu), s[0]);
    s[0] = _cfg_rd32((r1 + 0x120u));
    s[2] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x120u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x124u));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x124u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x128u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x128u), s[0]);
    s[2] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32((r1 + 0x12cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x12cu), s[0]);
    _cfg_wr32(r2, s[1]);
    _cfg_wr32((r2 + 0x4u), s[1]);
    _cfg_wr32((r2 + 0x8u), s[1]);
    _cfg_wr32((r2 + 0xcu), r12);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[1] = _cfg_rd32((r1 + 0x110u));
    s[0] = _cfg_rd32((r1 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x11cu));
    s[0] = _cfg_rd32((r1 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x10cu), s[0]);
    s[1] = _cfg_rd32((r1 + 0x120u));
    s[0] = _cfg_rd32((r1 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x124u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x128u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x12cu));
    s[0] = _cfg_rd32((r1 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x10cu), s[0]);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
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

// DECOMP_FUNC(0x00162ba4, 2344)
extern "C" u32 __h18_lift_00162ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00162ba4");
extern "C" u32 __h18_lift_00162ba4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 GE = 0u; (void)GE;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x8u));
    r12 = 0x4u;
L_00162bb8:;
    /* nop/hint */
    { u32 _a = (r1 + 0x18u); r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x10u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x8u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    { u32 _a = r1; u32 _wb = (r1 + 0x20u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); r1 = _wb; }
    { u32 _a = (r2 + 0x18u); _cfg_wr32(_a, r10); _cfg_wr32(_a + 4u, r11); }
    { u32 _a = (r2 + 0x10u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    { u32 _a = r2; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r2 = (r2 + 0x20u);
    r3 = _cfg_sub_f(r3, 0x20u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00162bb8; }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    r3 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x400u);
    r2 = (r2) + (0x400u);
    r1 = (r1) - (r3);
    r2 = (r2) - (r3);
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00162bb8; }
    r4 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    r4 = (r4) - (0x4u);
    r3 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + ((r4 << 10u));
    r2 = (r2) + ((r4 << 10u));
    r12 = 0x4u;
L_00162c28:;
    /* nop/hint */
    { u32 _a = (r1 + 0x18u); r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x10u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x8u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    { u32 _a = r1; u32 _wb = (r1 + 0x20u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); r1 = _wb; }
    { u32 _a = (r2 + 0x18u); _cfg_wr32(_a, r10); _cfg_wr32(_a + 4u, r11); }
    { u32 _a = (r2 + 0x10u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    { u32 _a = r2; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r2 = (r2 + 0x20u);
    r3 = _cfg_sub_f(r3, 0x20u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00162c28; }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    r3 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x400u);
    r2 = (r2) + (0x400u);
    r1 = (r1) - (r3);
    r2 = (r2) - (r3);
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00162c28; }
    r8 = _cfg_rd32((r0 + 0x10u));
    r9 = _cfg_rd32((r0 + 0x14u));
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r0 + 0xcu));
    r8 = (r8) | ((r8 << 8u));
    r8 = (r8) | ((r8 << 16u));
    _cfg_wr32((sp - 0x4u), r8);
    sp = (sp - 0x4u);
    r8 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    r3 = (r3) - (0x8u);
    r2 = (r2) - (0x18u);
    { u32 _a = (sp - 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    sp = (sp - 0x8u);
    r12 = 0x1010101u;
    lr = 0x20202020u;
    r0 = (r0) + (0x2000u);
    r8 = (r8) + (0x2000u);
    _cfg_wr32((sp - 0x4u), r2);
    sp = (sp - 0x4u);
    r9 = (r9) | ((r9 << 8u));
    r9 = (r9) | ((r9 << 16u));
L_00162cc4:;
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0xc00u));
    r7 = _cfg_rd32((r0 + 0x800u));
    r4 = _cfg_rd32((r0 + 0x400u));
    { u32 _a = r0; u32 _wb = (r0 - 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0xc00u), r11);
    _cfg_wr32((r8 + 0x800u), r7);
    _cfg_wr32((r8 + 0x400u), r4);
    r8 = (r8) - (0x400u);
    r10 = _cfg_rd32((r0 - 0xc00u));
    r6 = _cfg_rd32((r0 - 0x800u));
    r1 = _cfg_rd32((r0 - 0x400u));
    { u32 _a = r0; u32 _wb = (r0 + 0x404u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0xc00u), r10);
    _cfg_wr32((r8 - 0x800u), r6);
    _cfg_wr32((r8 - 0x400u), r1);
    r8 = (r8) + (0x400u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x400u), r10);
    _cfg_wr32(r8, r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0xc00u));
    r7 = _cfg_rd32((r0 + 0x800u));
    r4 = _cfg_rd32((r0 + 0x400u));
    { u32 _a = r0; u32 _wb = (r0 - 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0xc04u), r11);
    _cfg_wr32((r8 + 0x804u), r7);
    _cfg_wr32((r8 + 0x404u), r4);
    r8 = (r8) - (0x400u);
    r10 = _cfg_rd32((r0 - 0xc00u));
    r6 = _cfg_rd32((r0 - 0x800u));
    r1 = _cfg_rd32((r0 - 0x400u));
    { u32 _a = r0; u32 _wb = (r0 + 0x404u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0xbfcu), r10);
    _cfg_wr32((r8 - 0x7fcu), r6);
    _cfg_wr32((r8 - 0x3fcu), r1);
    r8 = (r8) + (0x400u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x3fcu), r10);
    _cfg_wr32((r8 + 0x4u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0xc00u));
    r7 = _cfg_rd32((r0 + 0x800u));
    r4 = _cfg_rd32((r0 + 0x400u));
    { u32 _a = r0; u32 _wb = (r0 - 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0xc08u), r11);
    _cfg_wr32((r8 + 0x808u), r7);
    _cfg_wr32((r8 + 0x408u), r4);
    r8 = (r8) - (0x400u);
    r10 = _cfg_rd32((r0 - 0xc00u));
    r6 = _cfg_rd32((r0 - 0x800u));
    r1 = _cfg_rd32((r0 - 0x400u));
    { u32 _a = r0; u32 _wb = (r0 + 0x404u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0xbf8u), r10);
    _cfg_wr32((r8 - 0x7f8u), r6);
    _cfg_wr32((r8 - 0x3f8u), r1);
    r8 = (r8) + (0x400u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x3f8u), r10);
    _cfg_wr32((r8 + 0x8u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0xc00u));
    r7 = _cfg_rd32((r0 + 0x800u));
    r4 = _cfg_rd32((r0 + 0x400u));
    { u32 _a = r0; u32 _wb = (r0 - 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0xc0cu), r11);
    _cfg_wr32((r8 + 0x80cu), r7);
    _cfg_wr32((r8 + 0x40cu), r4);
    r8 = (r8) - (0x400u);
    r10 = _cfg_rd32((r0 - 0xc00u));
    r6 = _cfg_rd32((r0 - 0x800u));
    r1 = _cfg_rd32((r0 - 0x400u));
    { u32 _a = r0; u32 _wb = (r0 + 0x404u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0xbf4u), r10);
    _cfg_wr32((r8 - 0x7f4u), r6);
    _cfg_wr32((r8 - 0x3f4u), r1);
    r8 = (r8) + (0x400u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x3f4u), r10);
    _cfg_wr32((r8 + 0xcu), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0xc00u));
    r7 = _cfg_rd32((r0 + 0x800u));
    r4 = _cfg_rd32((r0 + 0x400u));
    { u32 _a = r0; u32 _wb = (r0 - 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0xc10u), r11);
    _cfg_wr32((r8 + 0x810u), r7);
    _cfg_wr32((r8 + 0x410u), r4);
    r8 = (r8) - (0x400u);
    r10 = _cfg_rd32((r0 - 0xc00u));
    r6 = _cfg_rd32((r0 - 0x800u));
    r1 = _cfg_rd32((r0 - 0x400u));
    { u32 _a = r0; u32 _wb = (r0 + 0x404u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0xbf0u), r10);
    _cfg_wr32((r8 - 0x7f0u), r6);
    _cfg_wr32((r8 - 0x3f0u), r1);
    r8 = (r8) + (0x400u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x3f0u), r10);
    _cfg_wr32((r8 + 0x10u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0xc00u));
    r7 = _cfg_rd32((r0 + 0x800u));
    r4 = _cfg_rd32((r0 + 0x400u));
    { u32 _a = r0; u32 _wb = (r0 - 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0xc14u), r11);
    _cfg_wr32((r8 + 0x814u), r7);
    _cfg_wr32((r8 + 0x414u), r4);
    r8 = (r8) - (0x400u);
    r10 = _cfg_rd32((r0 - 0xc00u));
    r6 = _cfg_rd32((r0 - 0x800u));
    r1 = _cfg_rd32((r0 - 0x400u));
    { u32 _a = r0; u32 _wb = (r0 + 0x404u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0xbecu), r10);
    _cfg_wr32((r8 - 0x7ecu), r6);
    _cfg_wr32((r8 - 0x3ecu), r1);
    r8 = (r8) + (0x400u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x3ecu), r10);
    _cfg_wr32((r8 + 0x14u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0xc00u));
    r7 = _cfg_rd32((r0 + 0x800u));
    r4 = _cfg_rd32((r0 + 0x400u));
    { u32 _a = r0; u32 _wb = (r0 - 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0xc18u), r11);
    _cfg_wr32((r8 + 0x818u), r7);
    _cfg_wr32((r8 + 0x418u), r4);
    r8 = (r8) - (0x400u);
    r10 = _cfg_rd32((r0 - 0xc00u));
    r6 = _cfg_rd32((r0 - 0x800u));
    r1 = _cfg_rd32((r0 - 0x400u));
    { u32 _a = r0; u32 _wb = (r0 + 0x404u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0xbe8u), r10);
    _cfg_wr32((r8 - 0x7e8u), r6);
    _cfg_wr32((r8 - 0x3e8u), r1);
    r8 = (r8) + (0x400u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x3e8u), r10);
    _cfg_wr32((r8 + 0x18u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0xc00u));
    r7 = _cfg_rd32((r0 + 0x800u));
    r4 = _cfg_rd32((r0 + 0x400u));
    { u32 _a = r0; u32 _wb = (r0 - 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0xc1cu), r11);
    _cfg_wr32((r8 + 0x81cu), r7);
    _cfg_wr32((r8 + 0x41cu), r4);
    r8 = (r8) - (0x400u);
    r10 = _cfg_rd32((r0 - 0xc00u));
    r6 = _cfg_rd32((r0 - 0x800u));
    r1 = _cfg_rd32((r0 - 0x400u));
    { u32 _a = r0; u32 _wb = (r0 + 0x404u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0xbe4u), r10);
    _cfg_wr32((r8 - 0x7e4u), r6);
    _cfg_wr32((r8 - 0x3e4u), r1);
    r8 = (r8) + (0x400u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x3e4u), r10);
    _cfg_wr32((r8 + 0x1cu), r11);
    r1 = _cfg_rd32(sp);
    r8 = (r8) + (0x20u);
    r1 = _cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(sp, r1); }
    if (!Z && (N == V)) { goto L_00162cc4; }
    r1 = _cfg_add_f(r1, 0x18u, N, Z, C, V);
    if (Z) { goto L_00163498; }
    _cfg_wr32(sp, r1);
L_00163304:;
    r11 = _cfg_rd32((r0 + 0xc00u));
    r7 = _cfg_rd32((r0 + 0x800u));
    r4 = _cfg_rd32((r0 + 0x400u));
    { u32 _a = r0; u32 _wb = (r0 - 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0xc00u), r11);
    _cfg_wr32((r8 + 0x800u), r7);
    _cfg_wr32((r8 + 0x400u), r4);
    r8 = (r8) - (0x400u);
    r10 = _cfg_rd32((r0 - 0xc00u));
    r6 = _cfg_rd32((r0 - 0x800u));
    r1 = _cfg_rd32((r0 - 0x400u));
    { u32 _a = r0; u32 _wb = (r0 + 0x404u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0xc00u), r10);
    _cfg_wr32((r8 - 0x800u), r6);
    _cfg_wr32((r8 - 0x400u), r1);
    r8 = (r8) + (0x400u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x400u), r10);
    _cfg_wr32(r8, r11);
    r11 = _cfg_rd32((r0 + 0xc00u));
    r7 = _cfg_rd32((r0 + 0x800u));
    r4 = _cfg_rd32((r0 + 0x400u));
    { u32 _a = r0; u32 _wb = (r0 - 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0xc04u), r11);
    _cfg_wr32((r8 + 0x804u), r7);
    _cfg_wr32((r8 + 0x404u), r4);
    r8 = (r8) - (0x400u);
    r10 = _cfg_rd32((r0 - 0xc00u));
    r6 = _cfg_rd32((r0 - 0x800u));
    r1 = _cfg_rd32((r0 - 0x400u));
    { u32 _a = r0; u32 _wb = (r0 + 0x404u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0xbfcu), r10);
    _cfg_wr32((r8 - 0x7fcu), r6);
    _cfg_wr32((r8 - 0x3fcu), r1);
    r8 = (r8) + (0x400u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x3fcu), r10);
    _cfg_wr32((r8 + 0x4u), r11);
    r1 = _cfg_rd32(sp);
    r8 = (r8) + (0x8u);
    r1 = _cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(sp, r1); }
    if (!Z && (N == V)) { goto L_00163304; }
L_00163498:;
    { u32 _a = (sp + 0x4u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (0x2000u);
    r8 = (r8) + (0x2000u);
    r0 = (r0) - (0x18u);
    r8 = (r8) - (0x18u);
    r3 = _cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (r2); }
    if (!Z) { r8 = (r8) - (r2); }
    if (!Z) { _cfg_wr32(sp, r2); }
    if (!Z) { _cfg_wr32((sp + 0x8u), r3); }
    if (!Z) { goto L_00162cc4; }
    sp = (sp) + (0x10u);
    r0 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016691c, 2344)
extern "C" u32 __h18_lift_0016691c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016691c");
extern "C" u32 __h18_lift_0016691c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 GE = 0u; (void)GE;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x8u));
    r12 = 0x4u;
L_00166930:;
    /* nop/hint */
    { u32 _a = (r1 + 0x18u); r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x10u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x8u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    { u32 _a = r1; u32 _wb = (r1 + 0x20u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); r1 = _wb; }
    { u32 _a = (r2 + 0x18u); _cfg_wr32(_a, r10); _cfg_wr32(_a + 4u, r11); }
    { u32 _a = (r2 + 0x10u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    { u32 _a = r2; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r2 = (r2 + 0x20u);
    r3 = _cfg_sub_f(r3, 0x20u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00166930; }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    r3 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x100u);
    r2 = (r2) + (0x100u);
    r1 = (r1) - (r3);
    r2 = (r2) - (r3);
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00166930; }
    r4 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    r4 = (r4) - (0x4u);
    r3 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + ((r4 << 8u));
    r2 = (r2) + ((r4 << 8u));
    r12 = 0x4u;
L_001669a0:;
    /* nop/hint */
    { u32 _a = (r1 + 0x18u); r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x10u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x8u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    { u32 _a = r1; u32 _wb = (r1 + 0x20u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); r1 = _wb; }
    { u32 _a = (r2 + 0x18u); _cfg_wr32(_a, r10); _cfg_wr32(_a + 4u, r11); }
    { u32 _a = (r2 + 0x10u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    { u32 _a = r2; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r2 = (r2 + 0x20u);
    r3 = _cfg_sub_f(r3, 0x20u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001669a0; }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    r3 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x100u);
    r2 = (r2) + (0x100u);
    r1 = (r1) - (r3);
    r2 = (r2) - (r3);
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001669a0; }
    r8 = _cfg_rd32((r0 + 0x10u));
    r9 = _cfg_rd32((r0 + 0x14u));
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r0 + 0xcu));
    r8 = (r8) | ((r8 << 8u));
    r8 = (r8) | ((r8 << 16u));
    _cfg_wr32((sp - 0x4u), r8);
    sp = (sp - 0x4u);
    r8 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    r3 = (r3) - (0x8u);
    r2 = (r2) - (0x18u);
    { u32 _a = (sp - 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    sp = (sp - 0x8u);
    r12 = 0x1010101u;
    lr = 0x20202020u;
    r0 = (r0) + (0x800u);
    r8 = (r8) + (0x800u);
    _cfg_wr32((sp - 0x4u), r2);
    sp = (sp - 0x4u);
    r9 = (r9) | ((r9 << 8u));
    r9 = (r9) | ((r9 << 16u));
L_00166a3c:;
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x300u));
    r7 = _cfg_rd32((r0 + 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    { u32 _a = r0; u32 _wb = (r0 - 0x100u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x300u), r11);
    _cfg_wr32((r8 + 0x200u), r7);
    _cfg_wr32((r8 + 0x100u), r4);
    r8 = (r8) - (0x100u);
    r10 = _cfg_rd32((r0 - 0x300u));
    r6 = _cfg_rd32((r0 - 0x200u));
    r1 = _cfg_rd32((r0 - 0x100u));
    { u32 _a = r0; u32 _wb = (r0 + 0x104u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x300u), r10);
    _cfg_wr32((r8 - 0x200u), r6);
    _cfg_wr32((r8 - 0x100u), r1);
    r8 = (r8) + (0x100u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x100u), r10);
    _cfg_wr32(r8, r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x300u));
    r7 = _cfg_rd32((r0 + 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    { u32 _a = r0; u32 _wb = (r0 - 0x100u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x304u), r11);
    _cfg_wr32((r8 + 0x204u), r7);
    _cfg_wr32((r8 + 0x104u), r4);
    r8 = (r8) - (0x100u);
    r10 = _cfg_rd32((r0 - 0x300u));
    r6 = _cfg_rd32((r0 - 0x200u));
    r1 = _cfg_rd32((r0 - 0x100u));
    { u32 _a = r0; u32 _wb = (r0 + 0x104u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x2fcu), r10);
    _cfg_wr32((r8 - 0x1fcu), r6);
    _cfg_wr32((r8 - 0xfcu), r1);
    r8 = (r8) + (0x100u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0xfcu), r10);
    _cfg_wr32((r8 + 0x4u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x300u));
    r7 = _cfg_rd32((r0 + 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    { u32 _a = r0; u32 _wb = (r0 - 0x100u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x308u), r11);
    _cfg_wr32((r8 + 0x208u), r7);
    _cfg_wr32((r8 + 0x108u), r4);
    r8 = (r8) - (0x100u);
    r10 = _cfg_rd32((r0 - 0x300u));
    r6 = _cfg_rd32((r0 - 0x200u));
    r1 = _cfg_rd32((r0 - 0x100u));
    { u32 _a = r0; u32 _wb = (r0 + 0x104u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x2f8u), r10);
    _cfg_wr32((r8 - 0x1f8u), r6);
    _cfg_wr32((r8 - 0xf8u), r1);
    r8 = (r8) + (0x100u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0xf8u), r10);
    _cfg_wr32((r8 + 0x8u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x300u));
    r7 = _cfg_rd32((r0 + 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    { u32 _a = r0; u32 _wb = (r0 - 0x100u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x30cu), r11);
    _cfg_wr32((r8 + 0x20cu), r7);
    _cfg_wr32((r8 + 0x10cu), r4);
    r8 = (r8) - (0x100u);
    r10 = _cfg_rd32((r0 - 0x300u));
    r6 = _cfg_rd32((r0 - 0x200u));
    r1 = _cfg_rd32((r0 - 0x100u));
    { u32 _a = r0; u32 _wb = (r0 + 0x104u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x2f4u), r10);
    _cfg_wr32((r8 - 0x1f4u), r6);
    _cfg_wr32((r8 - 0xf4u), r1);
    r8 = (r8) + (0x100u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0xf4u), r10);
    _cfg_wr32((r8 + 0xcu), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x300u));
    r7 = _cfg_rd32((r0 + 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    { u32 _a = r0; u32 _wb = (r0 - 0x100u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x310u), r11);
    _cfg_wr32((r8 + 0x210u), r7);
    _cfg_wr32((r8 + 0x110u), r4);
    r8 = (r8) - (0x100u);
    r10 = _cfg_rd32((r0 - 0x300u));
    r6 = _cfg_rd32((r0 - 0x200u));
    r1 = _cfg_rd32((r0 - 0x100u));
    { u32 _a = r0; u32 _wb = (r0 + 0x104u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x2f0u), r10);
    _cfg_wr32((r8 - 0x1f0u), r6);
    _cfg_wr32((r8 - 0xf0u), r1);
    r8 = (r8) + (0x100u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0xf0u), r10);
    _cfg_wr32((r8 + 0x10u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x300u));
    r7 = _cfg_rd32((r0 + 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    { u32 _a = r0; u32 _wb = (r0 - 0x100u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x314u), r11);
    _cfg_wr32((r8 + 0x214u), r7);
    _cfg_wr32((r8 + 0x114u), r4);
    r8 = (r8) - (0x100u);
    r10 = _cfg_rd32((r0 - 0x300u));
    r6 = _cfg_rd32((r0 - 0x200u));
    r1 = _cfg_rd32((r0 - 0x100u));
    { u32 _a = r0; u32 _wb = (r0 + 0x104u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x2ecu), r10);
    _cfg_wr32((r8 - 0x1ecu), r6);
    _cfg_wr32((r8 - 0xecu), r1);
    r8 = (r8) + (0x100u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0xecu), r10);
    _cfg_wr32((r8 + 0x14u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x300u));
    r7 = _cfg_rd32((r0 + 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    { u32 _a = r0; u32 _wb = (r0 - 0x100u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x318u), r11);
    _cfg_wr32((r8 + 0x218u), r7);
    _cfg_wr32((r8 + 0x118u), r4);
    r8 = (r8) - (0x100u);
    r10 = _cfg_rd32((r0 - 0x300u));
    r6 = _cfg_rd32((r0 - 0x200u));
    r1 = _cfg_rd32((r0 - 0x100u));
    { u32 _a = r0; u32 _wb = (r0 + 0x104u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x2e8u), r10);
    _cfg_wr32((r8 - 0x1e8u), r6);
    _cfg_wr32((r8 - 0xe8u), r1);
    r8 = (r8) + (0x100u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0xe8u), r10);
    _cfg_wr32((r8 + 0x18u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x300u));
    r7 = _cfg_rd32((r0 + 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    { u32 _a = r0; u32 _wb = (r0 - 0x100u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x31cu), r11);
    _cfg_wr32((r8 + 0x21cu), r7);
    _cfg_wr32((r8 + 0x11cu), r4);
    r8 = (r8) - (0x100u);
    r10 = _cfg_rd32((r0 - 0x300u));
    r6 = _cfg_rd32((r0 - 0x200u));
    r1 = _cfg_rd32((r0 - 0x100u));
    { u32 _a = r0; u32 _wb = (r0 + 0x104u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x2e4u), r10);
    _cfg_wr32((r8 - 0x1e4u), r6);
    _cfg_wr32((r8 - 0xe4u), r1);
    r8 = (r8) + (0x100u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0xe4u), r10);
    _cfg_wr32((r8 + 0x1cu), r11);
    r1 = _cfg_rd32(sp);
    r8 = (r8) + (0x20u);
    r1 = _cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(sp, r1); }
    if (!Z && (N == V)) { goto L_00166a3c; }
    r1 = _cfg_add_f(r1, 0x18u, N, Z, C, V);
    if (Z) { goto L_00167210; }
    _cfg_wr32(sp, r1);
L_0016707c:;
    r11 = _cfg_rd32((r0 + 0x300u));
    r7 = _cfg_rd32((r0 + 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    { u32 _a = r0; u32 _wb = (r0 - 0x100u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x300u), r11);
    _cfg_wr32((r8 + 0x200u), r7);
    _cfg_wr32((r8 + 0x100u), r4);
    r8 = (r8) - (0x100u);
    r10 = _cfg_rd32((r0 - 0x300u));
    r6 = _cfg_rd32((r0 - 0x200u));
    r1 = _cfg_rd32((r0 - 0x100u));
    { u32 _a = r0; u32 _wb = (r0 + 0x104u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x300u), r10);
    _cfg_wr32((r8 - 0x200u), r6);
    _cfg_wr32((r8 - 0x100u), r1);
    r8 = (r8) + (0x100u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x100u), r10);
    _cfg_wr32(r8, r11);
    r11 = _cfg_rd32((r0 + 0x300u));
    r7 = _cfg_rd32((r0 + 0x200u));
    r4 = _cfg_rd32((r0 + 0x100u));
    { u32 _a = r0; u32 _wb = (r0 - 0x100u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x304u), r11);
    _cfg_wr32((r8 + 0x204u), r7);
    _cfg_wr32((r8 + 0x104u), r4);
    r8 = (r8) - (0x100u);
    r10 = _cfg_rd32((r0 - 0x300u));
    r6 = _cfg_rd32((r0 - 0x200u));
    r1 = _cfg_rd32((r0 - 0x100u));
    { u32 _a = r0; u32 _wb = (r0 + 0x104u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x2fcu), r10);
    _cfg_wr32((r8 - 0x1fcu), r6);
    _cfg_wr32((r8 - 0xfcu), r1);
    r8 = (r8) + (0x100u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0xfcu), r10);
    _cfg_wr32((r8 + 0x4u), r11);
    r1 = _cfg_rd32(sp);
    r8 = (r8) + (0x8u);
    r1 = _cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(sp, r1); }
    if (!Z && (N == V)) { goto L_0016707c; }
L_00167210:;
    { u32 _a = (sp + 0x4u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (0x800u);
    r8 = (r8) + (0x800u);
    r0 = (r0) - (0x18u);
    r8 = (r8) - (0x18u);
    r3 = _cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (r2); }
    if (!Z) { r8 = (r8) - (r2); }
    if (!Z) { _cfg_wr32(sp, r2); }
    if (!Z) { _cfg_wr32((sp + 0x8u), r3); }
    if (!Z) { goto L_00166a3c; }
    sp = (sp) + (0x10u);
    r0 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016a694, 2344)
extern "C" u32 __h18_lift_0016a694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016a694");
extern "C" u32 __h18_lift_0016a694(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 GE = 0u; (void)GE;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x8u));
    r12 = 0x4u;
L_0016a6a8:;
    /* nop/hint */
    { u32 _a = (r1 + 0x18u); r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x10u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x8u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    { u32 _a = r1; u32 _wb = (r1 + 0x20u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); r1 = _wb; }
    { u32 _a = (r2 + 0x18u); _cfg_wr32(_a, r10); _cfg_wr32(_a + 4u, r11); }
    { u32 _a = (r2 + 0x10u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    { u32 _a = r2; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r2 = (r2 + 0x20u);
    r3 = _cfg_sub_f(r3, 0x20u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0016a6a8; }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    r3 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x200u);
    r2 = (r2) + (0x200u);
    r1 = (r1) - (r3);
    r2 = (r2) - (r3);
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0016a6a8; }
    r4 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    r4 = (r4) - (0x4u);
    r3 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + ((r4 << 9u));
    r2 = (r2) + ((r4 << 9u));
    r12 = 0x4u;
L_0016a718:;
    /* nop/hint */
    { u32 _a = (r1 + 0x18u); r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x10u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x8u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    { u32 _a = r1; u32 _wb = (r1 + 0x20u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); r1 = _wb; }
    { u32 _a = (r2 + 0x18u); _cfg_wr32(_a, r10); _cfg_wr32(_a + 4u, r11); }
    { u32 _a = (r2 + 0x10u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    { u32 _a = r2; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r2 = (r2 + 0x20u);
    r3 = _cfg_sub_f(r3, 0x20u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0016a718; }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    r3 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x200u);
    r2 = (r2) + (0x200u);
    r1 = (r1) - (r3);
    r2 = (r2) - (r3);
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0016a718; }
    r8 = _cfg_rd32((r0 + 0x10u));
    r9 = _cfg_rd32((r0 + 0x14u));
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r0 + 0xcu));
    r8 = (r8) | ((r8 << 8u));
    r8 = (r8) | ((r8 << 16u));
    _cfg_wr32((sp - 0x4u), r8);
    sp = (sp - 0x4u);
    r8 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    r3 = (r3) - (0x8u);
    r2 = (r2) - (0x18u);
    { u32 _a = (sp - 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    sp = (sp - 0x8u);
    r12 = 0x1010101u;
    lr = 0x20202020u;
    r0 = (r0) + (0x1000u);
    r8 = (r8) + (0x1000u);
    _cfg_wr32((sp - 0x4u), r2);
    sp = (sp - 0x4u);
    r9 = (r9) | ((r9 << 8u));
    r9 = (r9) | ((r9 << 16u));
L_0016a7b4:;
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x600u));
    r7 = _cfg_rd32((r0 + 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    { u32 _a = r0; u32 _wb = (r0 - 0x200u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x600u), r11);
    _cfg_wr32((r8 + 0x400u), r7);
    _cfg_wr32((r8 + 0x200u), r4);
    r8 = (r8) - (0x200u);
    r10 = _cfg_rd32((r0 - 0x600u));
    r6 = _cfg_rd32((r0 - 0x400u));
    r1 = _cfg_rd32((r0 - 0x200u));
    { u32 _a = r0; u32 _wb = (r0 + 0x204u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x600u), r10);
    _cfg_wr32((r8 - 0x400u), r6);
    _cfg_wr32((r8 - 0x200u), r1);
    r8 = (r8) + (0x200u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x200u), r10);
    _cfg_wr32(r8, r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x600u));
    r7 = _cfg_rd32((r0 + 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    { u32 _a = r0; u32 _wb = (r0 - 0x200u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x604u), r11);
    _cfg_wr32((r8 + 0x404u), r7);
    _cfg_wr32((r8 + 0x204u), r4);
    r8 = (r8) - (0x200u);
    r10 = _cfg_rd32((r0 - 0x600u));
    r6 = _cfg_rd32((r0 - 0x400u));
    r1 = _cfg_rd32((r0 - 0x200u));
    { u32 _a = r0; u32 _wb = (r0 + 0x204u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x5fcu), r10);
    _cfg_wr32((r8 - 0x3fcu), r6);
    _cfg_wr32((r8 - 0x1fcu), r1);
    r8 = (r8) + (0x200u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x1fcu), r10);
    _cfg_wr32((r8 + 0x4u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x600u));
    r7 = _cfg_rd32((r0 + 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    { u32 _a = r0; u32 _wb = (r0 - 0x200u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x608u), r11);
    _cfg_wr32((r8 + 0x408u), r7);
    _cfg_wr32((r8 + 0x208u), r4);
    r8 = (r8) - (0x200u);
    r10 = _cfg_rd32((r0 - 0x600u));
    r6 = _cfg_rd32((r0 - 0x400u));
    r1 = _cfg_rd32((r0 - 0x200u));
    { u32 _a = r0; u32 _wb = (r0 + 0x204u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x5f8u), r10);
    _cfg_wr32((r8 - 0x3f8u), r6);
    _cfg_wr32((r8 - 0x1f8u), r1);
    r8 = (r8) + (0x200u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x1f8u), r10);
    _cfg_wr32((r8 + 0x8u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x600u));
    r7 = _cfg_rd32((r0 + 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    { u32 _a = r0; u32 _wb = (r0 - 0x200u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x60cu), r11);
    _cfg_wr32((r8 + 0x40cu), r7);
    _cfg_wr32((r8 + 0x20cu), r4);
    r8 = (r8) - (0x200u);
    r10 = _cfg_rd32((r0 - 0x600u));
    r6 = _cfg_rd32((r0 - 0x400u));
    r1 = _cfg_rd32((r0 - 0x200u));
    { u32 _a = r0; u32 _wb = (r0 + 0x204u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x5f4u), r10);
    _cfg_wr32((r8 - 0x3f4u), r6);
    _cfg_wr32((r8 - 0x1f4u), r1);
    r8 = (r8) + (0x200u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x1f4u), r10);
    _cfg_wr32((r8 + 0xcu), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x600u));
    r7 = _cfg_rd32((r0 + 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    { u32 _a = r0; u32 _wb = (r0 - 0x200u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x610u), r11);
    _cfg_wr32((r8 + 0x410u), r7);
    _cfg_wr32((r8 + 0x210u), r4);
    r8 = (r8) - (0x200u);
    r10 = _cfg_rd32((r0 - 0x600u));
    r6 = _cfg_rd32((r0 - 0x400u));
    r1 = _cfg_rd32((r0 - 0x200u));
    { u32 _a = r0; u32 _wb = (r0 + 0x204u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x5f0u), r10);
    _cfg_wr32((r8 - 0x3f0u), r6);
    _cfg_wr32((r8 - 0x1f0u), r1);
    r8 = (r8) + (0x200u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x1f0u), r10);
    _cfg_wr32((r8 + 0x10u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x600u));
    r7 = _cfg_rd32((r0 + 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    { u32 _a = r0; u32 _wb = (r0 - 0x200u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x614u), r11);
    _cfg_wr32((r8 + 0x414u), r7);
    _cfg_wr32((r8 + 0x214u), r4);
    r8 = (r8) - (0x200u);
    r10 = _cfg_rd32((r0 - 0x600u));
    r6 = _cfg_rd32((r0 - 0x400u));
    r1 = _cfg_rd32((r0 - 0x200u));
    { u32 _a = r0; u32 _wb = (r0 + 0x204u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x5ecu), r10);
    _cfg_wr32((r8 - 0x3ecu), r6);
    _cfg_wr32((r8 - 0x1ecu), r1);
    r8 = (r8) + (0x200u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x1ecu), r10);
    _cfg_wr32((r8 + 0x14u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x600u));
    r7 = _cfg_rd32((r0 + 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    { u32 _a = r0; u32 _wb = (r0 - 0x200u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x618u), r11);
    _cfg_wr32((r8 + 0x418u), r7);
    _cfg_wr32((r8 + 0x218u), r4);
    r8 = (r8) - (0x200u);
    r10 = _cfg_rd32((r0 - 0x600u));
    r6 = _cfg_rd32((r0 - 0x400u));
    r1 = _cfg_rd32((r0 - 0x200u));
    { u32 _a = r0; u32 _wb = (r0 + 0x204u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x5e8u), r10);
    _cfg_wr32((r8 - 0x3e8u), r6);
    _cfg_wr32((r8 - 0x1e8u), r1);
    r8 = (r8) + (0x200u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x1e8u), r10);
    _cfg_wr32((r8 + 0x18u), r11);
    /* nop/hint */
    r11 = _cfg_rd32((r0 + 0x600u));
    r7 = _cfg_rd32((r0 + 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    { u32 _a = r0; u32 _wb = (r0 - 0x200u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x61cu), r11);
    _cfg_wr32((r8 + 0x41cu), r7);
    _cfg_wr32((r8 + 0x21cu), r4);
    r8 = (r8) - (0x200u);
    r10 = _cfg_rd32((r0 - 0x600u));
    r6 = _cfg_rd32((r0 - 0x400u));
    r1 = _cfg_rd32((r0 - 0x200u));
    { u32 _a = r0; u32 _wb = (r0 + 0x204u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x5e4u), r10);
    _cfg_wr32((r8 - 0x3e4u), r6);
    _cfg_wr32((r8 - 0x1e4u), r1);
    r8 = (r8) + (0x200u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x1e4u), r10);
    _cfg_wr32((r8 + 0x1cu), r11);
    r1 = _cfg_rd32(sp);
    r8 = (r8) + (0x20u);
    r1 = _cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(sp, r1); }
    if (!Z && (N == V)) { goto L_0016a7b4; }
    r1 = _cfg_add_f(r1, 0x18u, N, Z, C, V);
    if (Z) { goto L_0016af88; }
    _cfg_wr32(sp, r1);
L_0016adf4:;
    r11 = _cfg_rd32((r0 + 0x600u));
    r7 = _cfg_rd32((r0 + 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    { u32 _a = r0; u32 _wb = (r0 - 0x200u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x600u), r11);
    _cfg_wr32((r8 + 0x400u), r7);
    _cfg_wr32((r8 + 0x200u), r4);
    r8 = (r8) - (0x200u);
    r10 = _cfg_rd32((r0 - 0x600u));
    r6 = _cfg_rd32((r0 - 0x400u));
    r1 = _cfg_rd32((r0 - 0x200u));
    { u32 _a = r0; u32 _wb = (r0 + 0x204u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x600u), r10);
    _cfg_wr32((r8 - 0x400u), r6);
    _cfg_wr32((r8 - 0x200u), r1);
    r8 = (r8) + (0x200u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x200u), r10);
    _cfg_wr32(r8, r11);
    r11 = _cfg_rd32((r0 + 0x600u));
    r7 = _cfg_rd32((r0 + 0x400u));
    r4 = _cfg_rd32((r0 + 0x200u));
    { u32 _a = r0; u32 _wb = (r0 - 0x200u); r3 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 + 0x604u), r11);
    _cfg_wr32((r8 + 0x404u), r7);
    _cfg_wr32((r8 + 0x204u), r4);
    r8 = (r8) - (0x200u);
    r10 = _cfg_rd32((r0 - 0x600u));
    r6 = _cfg_rd32((r0 - 0x400u));
    r1 = _cfg_rd32((r0 - 0x200u));
    { u32 _a = r0; u32 _wb = (r0 + 0x204u); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_wr32((r8 - 0x5fcu), r10);
    _cfg_wr32((r8 - 0x3fcu), r6);
    _cfg_wr32((r8 - 0x1fcu), r1);
    r8 = (r8) + (0x200u);
    r6 = (~(r4));
    r6 = _cfg_uhadd8(r6, r1);
    r5 = _cfg_uhadd8(r2, r3);
    r6 = _cfg_uhadd8(r6, r12);
    r11 = _cfg_uqsub8(r1, r2);
    r6 = _cfg_uhadd8(r6, r12);
    r1 = _cfg_uqsub8(r2, r1);
    r7 = _cfg_uqsub8(r6, lr);
    r6 = _cfg_uqsub8(lr, r6);
    r10 = _cfg_uqadd8(r5, r7);
    r1 = _cfg_uadd8_ge(r1, r11, GE);
    r10 = _cfg_uqsub8(r10, r6);
    r11 = _cfg_uqsub8(r5, r7);
    r5 = _cfg_uqsub8(r3, r4);
    r11 = _cfg_uqadd8(r11, r6);
    r4 = _cfg_uqsub8(r4, r3);
    r7 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_ssub8_ge(r1, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r4 = _cfg_uadd8_ge(r4, r5, GE);
    r5 = _cfg_uqsub8(r2, r3);
    r6 = _cfg_uqsub8(r3, r2);
    r4 = _cfg_ssub8_ge(r4, r9, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    r5 = _cfg_uadd8_ge(r5, r6, GE);
    r5 = _cfg_ssub8_ge(r5, r7, GE);
    r10 = _cfg_sel(r2, r10, GE);
    r11 = _cfg_sel(r3, r11, GE);
    _cfg_wr32((r8 - 0x1fcu), r10);
    _cfg_wr32((r8 + 0x4u), r11);
    r1 = _cfg_rd32(sp);
    r8 = (r8) + (0x8u);
    r1 = _cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(sp, r1); }
    if (!Z && (N == V)) { goto L_0016adf4; }
L_0016af88:;
    { u32 _a = (sp + 0x4u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (0x1000u);
    r8 = (r8) + (0x1000u);
    r0 = (r0) - (0x18u);
    r8 = (r8) - (0x18u);
    r3 = _cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (r2); }
    if (!Z) { r8 = (r8) - (r2); }
    if (!Z) { _cfg_wr32(sp, r2); }
    if (!Z) { _cfg_wr32((sp + 0x8u), r3); }
    if (!Z) { goto L_0016a7b4; }
    sp = (sp) + (0x10u);
    r0 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
