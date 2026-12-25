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


// DECOMP_FUNC(0x0023ec0c, 48)
extern "C" u32 func_0023ec0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const s16*>((a0 + 0xeu)));
    u32 t1 = (static_cast<s32>(a1) > static_cast<s32>(t0)) ? (t0) : (a1);
    if (static_cast<s32>(a1) <= static_cast<s32>(t0)) {
        u32 t2 = (static_cast<s32>(t1) < static_cast<s32>(0x1u)) ? (0x1u) : (t1);
    }
    u32 t3 = static_cast<u32>(static_cast<s16>(t1));
    *reinterpret_cast<u16*>((a0 + 0x2au)) = static_cast<u16>(t3);
    return t3;
}

// DECOMP_FUNC(0x00245198, 48)
extern "C" u32 __h18_lift_00245198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245198");
extern "C" u32 __h18_lift_00245198(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0x224u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_002451c0; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_002451c4; }
L_002451c0:;
    r0 = 0x0u;
L_002451c4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002453e4, 48)
extern "C" u32 __h18_lift_002453e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002453e4");
extern "C" u32 __h18_lift_002453e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0x224u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0024540c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_00245410; }
L_0024540c:;
    r0 = 0x0u;
L_00245410:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027e628, 48)
extern "C" u32 __h18_lift_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628");
extern "C" u32 __h18_lift_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e648; }
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!Z) { goto L_0027e650; }
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N == V) { goto L_0027e650; }
L_0027e648:;
    r0 = 0x0u;
    return r0;
L_0027e650:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a6d28, 48)
extern "C" u32 __h18_lift_002a6d28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d28");
extern "C" u32 __h18_lift_002a6d28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd16((r0 + 0xcu));
    r0 = (r0) - (0x2200u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_002a6d54; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_002a6d54; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = 0x1u; }
L_002a6d54:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a7f94, 48)
extern "C" u32 __h18_lift_002a7f94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7f94");
extern "C" u32 __h18_lift_002a7f94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x80000000u, N, Z, C, V);
    if (Z) { goto L_002a7fc0; }
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_002a7fbc; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (!Z) { goto L_002a7fc0; }
L_002a7fbc:;
    r0 = 0x0u;
L_002a7fc0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00345164, 48)
extern "C" u32 __h18_lift_00345164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00345164");
extern "C" u32 __h18_lift_00345164(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = 0x0u;
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00345190; }
L_00345178:;
    r3 = _cfg_rd8s((r2 + 0x4u));
    r2 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x1u); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00345178; }
L_00345190:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b0358, 48)
extern "C" u32 __h18_lift_003b0358(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b0358");
extern "C" u32 __h18_lift_003b0358(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0380; }
    r3 = _cfg_rd8(r1);
    r1 = (r1 + 0x1u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x14u), r3);
    if (Z) { goto L_003b0380; }
    r1 = _cfg_rd8(r1);
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = 0x2u;
    return r0;
L_003b0380:;
    r0 = (~(0x0u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bcbb0, 48)
extern "C" u32 func_003bcbb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const s16*>((a0 + 0x10u)));
    u32 t1 = (static_cast<s32>(a1) > static_cast<s32>(t0)) ? (t0) : (a1);
    if (static_cast<s32>(a1) <= static_cast<s32>(t0)) {
        u32 t2 = (static_cast<s32>(t1) < static_cast<s32>(0x1u)) ? (0x1u) : (t1);
    }
    u32 t3 = static_cast<u32>(static_cast<s16>(t1));
    *reinterpret_cast<u16*>((a0 + 0x2cu)) = static_cast<u16>(t3);
    return t3;
}

// DECOMP_FUNC(0x003c2f7c, 48)
extern "C" u32 __h18_lift_003c2f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003c2f7c");
extern "C" u32 __h18_lift_003c2f7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = (r0) + (0x10u);
    r0 = _cfg_rd8s((r0 + 0x61u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003c2fa4; }
    r0 = (r4) + (0x10u);
    r0 = _cfg_rd8s((r0 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c2fa8; }
L_003c2fa4:;
    r0 = 0x1u;
L_003c2fa8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e873c, 48)
extern "C" u32 __h18_lift_003e873c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e873c");
extern "C" u32 __h18_lift_003e873c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x8u);
    r0 = r0;
    r1 = r0;
    r0 = 0x0u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e8768; }
L_003e8758:;
    r1 = _cfg_rd32(r1);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e8758; }
L_003e8768:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00125d54, 52)
extern "C" u32 __h18_lift_00125d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00125d54");
extern "C" u32 __h18_lift_00125d54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcb0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x67cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = 0x1u; }
    if (Z) { goto L_00125d70; }
L_00125d70:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014c3ac, 52)
extern "C" u32 __h18_lift_0014c3ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014c3ac");
extern "C" u32 __h18_lift_0014c3ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0014c3d8; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { r0 = _cfg_rd32((r3 + (r1 << 2u))); }
    if (C && !Z) { _cfg_wr32((r3 + (r1 << 2u)), r2); }
    if (C && !Z) { goto L_0014c3dc; }
L_0014c3d8:;
    r0 = 0x0u;
L_0014c3dc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022a60c, 52)
extern "C" u32 shop_func_0022a60c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x62u)));
    if (t0 != 0x0u) return t0;
    u32 t1 = (a0 + 0x28u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x24u)));
    u32 t3 = (t2 != a1) ? (0x1u) : (t2);
    if (t2 != a1) { *reinterpret_cast<u8*>((a0 + 0x61u)) = static_cast<u8>(t3); }
    *reinterpret_cast<u32*>((a0 + 0x4cu)) = static_cast<u32>(a1);
    return t3;
}

// DECOMP_FUNC(0x00236420, 52)
extern "C" u32 __h18_lift_00236420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236420");
extern "C" u32 __h18_lift_00236420(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x3cu));
    r2 = 0x180u;
    r1 = (r1) & ~(0x60u);
    r2 = (r2) & ~(r1); _cfg_logic_f(r2, N, Z);
    _cfg_wr32((r0 + 0x3cu), r1);
    if (!Z) { goto L_00236450; }
    r1 = (r1) | (0x40u);
    r2 = 0x200u;
    r2 = (r2) & ~(r1); _cfg_logic_f(r2, N, Z);
    _cfg_wr32((r0 + 0x3cu), r1);
    if (Z) { r1 = (r1) | (0x20u); }
    if (Z) { _cfg_wr32((r0 + 0x3cu), r1); }
L_00236450:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00294180, 52)
extern "C" u32 __h18_lift_00294180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294180");
extern "C" u32 __h18_lift_00294180(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x10u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_002941ac; }
    r1 = _cfg_rd32((r0 + 0x60u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0xb0u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002941b0; }
L_002941ac:;
    r0 = 0x0u;
L_002941b0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00299000, 52)
extern "C" u32 script_vm_func_00299000(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x62u)));
    if (t0 != 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x24u)));
    u32 t2 = (t1 != a1) ? (0x1u) : (t1);
    if (t1 != a1) { *reinterpret_cast<u8*>((a0 + 0x60u)) = static_cast<u8>(t2); }
    *reinterpret_cast<u32*>((a0 + 0x24u)) = static_cast<u32>(a1);
    return t2;
}

// DECOMP_FUNC(0x002b4fb0, 52)
extern "C" u32 __h18_lift_002b4fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4fb0");
extern "C" u32 __h18_lift_002b4fb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32(r0);
    r2 = (r2) + (r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4fe0; }
L_002b4fc0:;
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!C || Z) { (void)_cfg_sub_f(r3, r2, N, Z, C, V); }
    if (!C) { r12 = _cfg_rd32(r3); }
    if (C) { r0 = r3; }
    if (!C) { _cfg_wr32(r0, r12); }
    r3 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b4fc0; }
L_002b4fe0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003385a4, 52)
extern "C" u32 __h18_lift_003385a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003385a4");
extern "C" u32 __h18_lift_003385a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r3 = 0x6du;
    r2 = (~(0x0u));
L_003385b0:;
    r12 = ((r1 << 3u)) - (r1);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r12 = (r0) + ((r12 << 2u));
    r12 = (r12) + (0x2000u);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r12 + 0x318u), r2);
    _cfg_wr32((r12 + 0x31cu), r2);
    _cfg_wr32((r12 + 0x330u), r2);
    if (!Z) { goto L_003385b0; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033b590, 52)
extern "C" u32 __h18_lift_0033b590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033b590");
extern "C" u32 __h18_lift_0033b590(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0x224u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0033b5bc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0033b5c0; }
L_0033b5bc:;
    r0 = 0x1u;
L_0033b5c0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033b5c4, 52)
extern "C" u32 __h18_lift_0033b5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033b5c4");
extern "C" u32 __h18_lift_0033b5c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0x224u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_0033b5f0; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0033b5f4; }
L_0033b5f0:;
    r0 = 0x1u;
L_0033b5f4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037bc14, 52)
extern "C" u32 __h18_lift_0037bc14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bc14");
extern "C" u32 __h18_lift_0037bc14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r2 = 0x9u;
    r12 = r1;
    r4 = (~(0x0u));
L_0037bc28:;
    r3 = (r0) + ((r1 << 3u));
    r3 = (r3) + (0x218u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_0037bc28; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003803ec, 52)
extern "C" u32 __h18_lift_003803ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003803ec");
extern "C" u32 __h18_lift_003803ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    r0 = r1;
    r1 = _cfg_rd8((r3 + r0));
    r3 = (r3 + r0);
    (void)_cfg_sub_f(r1, 0xfeu, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { _cfg_wr32(r2, r1); }
    if (!Z) { goto L_0038041c; }
    r1 = _cfg_rd8((r3 + 0x1u));
    r3 = _cfg_rd8((r3 + 0x2u));
    r0 = (r0) + (0x3u);
    r1 = (r3) | ((r1 << 8u));
    _cfg_wr32(r2, r1);
L_0038041c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ac980, 52)
extern "C" u32 __h18_lift_003ac980(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ac980");
extern "C" u32 __h18_lift_003ac980(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd16((r0 + 0xeu));
    r3 = _cfg_rd16((r1 + 0xeu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003ac9b0; }
    r0 = _cfg_rd8((r2 + 0xcu));
    r3 = _cfg_rd8((r1 + 0xcu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003ac9b0; }
    r0 = _cfg_rd16(r2);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_003ac9b0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ac9d8, 52)
extern "C" u32 __h18_lift_003ac9d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ac9d8");
extern "C" u32 __h18_lift_003ac9d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd16((r0 + 0x12u));
    r3 = _cfg_rd16((r1 + 0x12u));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003aca08; }
    r0 = _cfg_rd8((r2 + 0xcu));
    r3 = _cfg_rd8((r1 + 0xcu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003aca08; }
    r0 = _cfg_rd16(r2);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_003aca08:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acc9c, 52)
extern "C" u32 __h18_lift_003acc9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003acc9c");
extern "C" u32 __h18_lift_003acc9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd16((r1 + 0xeu));
    r3 = _cfg_rd16((r2 + 0xeu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003acccc; }
    r0 = _cfg_rd8((r1 + 0xcu));
    r3 = _cfg_rd8((r2 + 0xcu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003acccc; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r2);
    r0 = (r0) - (r1);
L_003acccc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003accf4, 52)
extern "C" u32 __h18_lift_003accf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003accf4");
extern "C" u32 __h18_lift_003accf4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd16((r1 + 0x12u));
    r3 = _cfg_rd16((r2 + 0x12u));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003acd24; }
    r0 = _cfg_rd8((r1 + 0xcu));
    r3 = _cfg_rd8((r2 + 0xcu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003acd24; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r2);
    r0 = (r0) - (r1);
L_003acd24:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ace08, 52)
extern "C" u32 __h18_lift_003ace08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ace08");
extern "C" u32 __h18_lift_003ace08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd8((r0 + 0x2u));
    r3 = _cfg_rd8((r1 + 0x2u));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003ace38; }
    r0 = _cfg_rd8((r2 + 0xcu));
    r3 = _cfg_rd8((r1 + 0xcu));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003ace38; }
    r0 = _cfg_rd16(r2);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_003ace38:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c2ad0, 52)
extern "C" u32 engine_func_003c2ad0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    if (t0 == 0x1u) return a0;
    *reinterpret_cast<u8*>((a0 + 0xau)) = static_cast<u8>(a1);
    *reinterpret_cast<u8*>((a0 + 0xbu)) = static_cast<u8>(a1);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x1u);
    *reinterpret_cast<u8*>((a0 + 0x9u)) = static_cast<u8>(0x0u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>(a0));
    u32 t2 = (t1 | 0x1u);
    *reinterpret_cast<u8*>(a0) = static_cast<u8>(t2);
    return a0;
}

// DECOMP_FUNC(0x003c91f0, 52)
extern "C" u32 camp_func_003c91f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((a0 + 0x120u)) = static_cast<u8>(a1);
    *reinterpret_cast<u8*>((a0 + 0x121u)) = static_cast<u8>(a2);
    if (a3 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a3));
    *reinterpret_cast<u32*>((a0 + 0x122u)) = static_cast<u32>(t0);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a3 + 0x4u)));
    *reinterpret_cast<u32*>((a0 + 0x126u)) = static_cast<u32>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a3 + 0x8u)));
    *reinterpret_cast<u32*>((a0 + 0x12au)) = static_cast<u32>(t2);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((a3 + 0xcu)));
    *reinterpret_cast<u32*>((a0 + 0x12eu)) = static_cast<u32>(t3);
    return a0;
}

// DECOMP_FUNC(0x003da7e0, 52)
extern "C" u32 __h18_lift_003da7e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003da7e0");
extern "C" u32 __h18_lift_003da7e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x3000u);
    r1 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003da80c; }
    r1 = _cfg_rd8((r1 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003da80c; }
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0) & (0x2000u);
    r0 = (((r0 >> 13u)) >= 32u ? 0u : ((r0) >> (((r0 >> 13u)) & 31u)));
    return r0;
L_003da80c:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003df544, 52)
extern "C" u32 __h18_lift_003df544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003df544");
extern "C" u32 __h18_lift_003df544(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003df56c; }
    r3 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (C && !Z) { goto L_003df56c; }
    r1 = _cfg_rd32(r1);
    r2 = (r2) + ((r2 << 1u));
    r1 = (r1) + ((r2 << 4u));
    goto L_003df570;
L_003df56c:;
    r1 = 0x0u;
L_003df570:;
    _cfg_wr32(r0, r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f5a08, 52)
extern "C" u32 __h18_lift_003f5a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5a08");
extern "C" u32 __h18_lift_003f5a08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f5a38; }
    r12 = _cfg_rd32((r0 + 0x18u));
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (Z) { r3 = (r3) + (0x20u); }
    _cfg_wr32(r1, r3);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(r2, r0);
    r0 = 0x1u;
L_003f5a38:;
    return r0;
    return r0;
}
