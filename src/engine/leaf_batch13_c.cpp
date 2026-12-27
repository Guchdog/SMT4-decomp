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


// DECOMP_FUNC(0x001dc748, 88)
extern "C" u32 __h18_lift_001dc748(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dc748");
extern "C" u32 __h18_lift_001dc748(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32((r0 + 0xbcu));
    r3 = 0x2u;
    r12 = (r0) + (0x20u);
    r3 = (r3) + ((r1 << 2u));
    r1 = _cfg_rd32((r0 + 0xc4u));
    r2 = _cfg_rd16((r2 + r3));
    r3 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) + (r2);
    r2 = 0x5u;
    _cfg_wr8((r3 + r12), r2);
    r2 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x3cu), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = 0x1u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0022b3d8, 88)
extern "C" u32 __h18_lift_0022b3d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b3d8");
extern "C" u32 __h18_lift_0022b3d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0x15u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b40c; }
    r0 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b410; }
    r2 = _cfg_rd32(r0);
    r1 = 0x1u;
    r2 = (r2) & ~(0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
L_0022b40c:;
    return r0;
L_0022b410:;
    r2 = _cfg_rd32(r0);
    r1 = 0x0u;
    r2 = (r2) | (0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023509c, 88)
extern "C" u32 __h18_lift_0023509c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023509c");
extern "C" u32 __h18_lift_0023509c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0x15u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002350d0; }
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002350d4; }
    r2 = _cfg_rd32(r0);
    r1 = 0x1u;
    r2 = (r2) & ~(0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
L_002350d0:;
    return r0;
L_002350d4:;
    r2 = _cfg_rd32(r0);
    r1 = 0x0u;
    r2 = (r2) | (0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282ea8, 88)
extern "C" u32 __h18_lift_00282ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00282ea8");
extern "C" u32 __h18_lift_00282ea8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r1) & (0x80000000u); _cfg_logic_f(r2, N, Z);
    if (!N) { goto L_00282eb8; }
    r0 = _cfg_sub_f(0x0u, r0, N, Z, C, V);
    r1 = (0x0u) - (r1) - (C ? 0u : 1u);
L_00282eb8:;
    r2 = (r2) | (0x3f800000u);
    r3 = r1; _cfg_logic_f(r3, N, Z);
    r2 = (r2) + (0xf000000u);
    if (!Z) { r3 = 0x20u; }
    if (Z) { r1 = r0; _cfg_logic_f(r1, N, Z); }
    if (Z) { return r0; }
    r12 = _cfg_clz32(r1);
    r3 = (r3) - (r12);
    r1 = ((r12) >= 32u ? 0u : ((r1) << ((r12) & 31u)));
    r1 = (r1) | (((r3 >= 32u) ? 0u : (r0 >> (r3 & 31u))));
    r2 = (r2) + ((r3 << 23u));
    r3 = (0x20u) - (r3);
    r12 = ((r3) >= 32u ? 0u : ((r0) << ((r3) & 31u))); _cfg_logic_f(r12, N, Z);
    r12 = (r12) | ((r1 << 25u)); _cfg_logic_f(r12, N, Z);
    r0 = (r2) + ((r1 >> 8u)) + (C ? 1u : 0u);
    if (!Z) { r12 = 0x4000000u; _cfg_logic_f(r12, N, Z); }
    if (C) { r0 = (r0) & ~(0x1u); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037b7d4, 88)
extern "C" u32 __h18_lift_0037b7d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b7d4");
extern "C" u32 __h18_lift_0037b7d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0x260u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { return r0; }
    r2 = 0x1u;
    r12 = 0x0u;
    _cfg_wr8((r0 + 0x260u), r2);
    _cfg_wr8((r0 + 0x261u), r12);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r2 = r12;
    r3 = 0x9u;
    r4 = (~(0x0u));
L_0037b800:;
    r5 = (r0) + ((r2 << 3u));
    r5 = (r5) + (0x218u);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = (r2) + (0x1u);
    if (!Z) { goto L_0037b800; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) + (0xcu);
    r0 = r0;
    _cfg_wr32((r0 + 0x4u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8ba0, 88)
extern "C" u32 __h18_lift_003e8ba0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8ba0");
extern "C" u32 __h18_lift_003e8ba0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r2) + (0x8u);
    r12 = _cfg_rd32((r2 + 0x4u));
    r2 = (r2 + 0x4u);
    r3 = 0x1u;
    r3 = (r3) & ~(r12); _cfg_logic_f(r3, N, Z);
    if (Z) { r3 = _cfg_rd32(r0); }
    if (Z) { _cfg_wr32(r1, r3); }
    r12 = _cfg_rd32(r2);
    r3 = 0x2u;
    r3 = (r3) & ~(r12); _cfg_logic_f(r3, N, Z);
    if (Z) { r3 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { _cfg_wr32((r1 + 0x4u), r3); }
    r12 = _cfg_rd32(r2);
    r3 = 0x4u;
    r3 = (r3) & ~(r12); _cfg_logic_f(r3, N, Z);
    if (Z) { r3 = _cfg_rd32((r0 + 0x8u)); }
    if (Z) { _cfg_wr32((r1 + 0x8u), r3); }
    r3 = _cfg_rd32(r2);
    r2 = 0x8u;
    r2 = (r2) & ~(r3); _cfg_logic_f(r2, N, Z);
    if (Z) { r0 = _cfg_rd32((r0 + 0xcu)); }
    if (Z) { _cfg_wr32((r1 + 0xcu), r0); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012638c, 92)
extern "C" u32 script_vm_func_0012638c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((0x4e3154u + 0x15u)));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((0x4e3154u + 0x4u)))) : (0x0u);
    return t1;
}

// DECOMP_FUNC(0x002b6410, 92)
extern "C" u32 __h18_lift_002b6410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b6410");
extern "C" u32 __h18_lift_002b6410(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x1u;
    r1 = 0x0u;
    _cfg_wr8(r0, r2);
    _cfg_wr8((r0 + 0x1u), r1);
    _cfg_wr8((r0 + 0x2u), r1);
    _cfg_wr8((r0 + 0x3u), r1);
    r3 = 0x3u;
    _cfg_wr8((r0 + 0x4u), r1);
    r12 = 0xfu;
    _cfg_wr8((r0 + 0x5u), r3);
    _cfg_wr8((r0 + 0x6u), r12);
    _cfg_wr8((r0 + 0x7u), r1);
    _cfg_wr8((r0 + 0x8u), r1);
    _cfg_wr8((r0 + 0x9u), r2);
    _cfg_wr8((r0 + 0xau), r1);
    _cfg_wr8((r0 + 0xbu), r1);
    _cfg_wr8((r0 + 0xcu), r1);
    _cfg_wr8((r0 + 0xdu), r1);
    _cfg_wr8((r0 + 0xeu), r3);
    _cfg_wr8((r0 + 0xfu), r12);
    _cfg_wr8((r0 + 0x10u), r1);
    _cfg_wr8((r0 + 0x11u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b0570, 92)
extern "C" void func_003b0570(u32* destination, const u32* source) {
    destination[0x34 / 4] = source[0x34 / 4];
    destination[0x38 / 4] = source[0x38 / 4];
    destination[0x1c / 4] = source[0x1c / 4];
    destination[0x20 / 4] = source[0x20 / 4];
    destination[0x24 / 4] = source[0x24 / 4];
    destination[0x28 / 4] = source[0x28 / 4];
    destination[0x2c / 4] = source[0x2c / 4];
    destination[0x30 / 4] = source[0x30 / 4];
    destination[0x18 / 4] = source[0x18 / 4];
    destination[1] = source[1];
    destination[2] = source[2];
}

// DECOMP_FUNC(0x003c9180, 92)
extern "C" u32 __h18_lift_003c9180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9180");
extern "C" u32 __h18_lift_003c9180(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r2 = (r0) + (0x100u);
    _cfg_wr8((r0 + 0x11cu), r1);
    _cfg_wr16((r2 + 0x1eu), r1);
    _cfg_wr8((r0 + 0x118u), r1);
    _cfg_wr16((r2 + 0x1au), r1);
    _cfg_wr8((r0 + 0x143u), r1);
    _cfg_wr8((r0 + 0x120u), r1);
    _cfg_wr8((r0 + 0x121u), r1);
    _cfg_wr32((r0 + 0x122u), r1);
    _cfg_wr32((r0 + 0x126u), r1);
    _cfg_wr32((r0 + 0x12au), r1);
    _cfg_wr32((r0 + 0x12eu), r1);
    _cfg_wr8((r0 + 0x132u), r1);
    r12 = _cfg_rd16((r2 + 0x34u));
    r3 = (~(0x0u));
    r12 = (r12) & ~(0xfc00u);
    _cfg_wr16((r2 + 0x34u), r12);
    _cfg_wr8((r0 + 0x136u), r1);
    _cfg_wr16((r2 + 0x38u), r3);
    _cfg_wr16((r2 + 0x3au), r3);
    _cfg_wr8((r0 + 0x17cu), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8b44, 92)
extern "C" u32 __h18_lift_003e8b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8b44");
extern "C" u32 __h18_lift_003e8b44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r1 + 0x4u));
    r3 = (r1) + (0x8u);
    r0 = (r0) & ~(0xfu);
    r0 = (r0) | (0x1u);
    _cfg_wr32((r1 + 0x4u), r0);
    r12 = _cfg_rd32(r2);
    _cfg_wr32((r1 + 0x8u), r12);
    r12 = _cfg_rd32((r1 + 0x4u));
    r12 = (r12) | (0x2u);
    _cfg_wr32((r1 + 0x4u), r12);
    r12 = _cfg_rd32((r2 + 0x4u));
    _cfg_wr32((r1 + 0xcu), r12);
    r12 = _cfg_rd32((r1 + 0x4u));
    r12 = (r12) | (0x4u);
    _cfg_wr32((r1 + 0x4u), r12);
    r12 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r12);
    r0 = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) | (0x8u);
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r3 + 0xcu), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eab80, 92)
extern "C" u32 __h18_lift_003eab80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eab80");
extern "C" u32 __h18_lift_003eab80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eabd4; }
    r2 = _cfg_rd32((r1 + 0x8u));
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eabd4; }
    r2 = _cfg_rd32((r1 + 0x18u));
    r3 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eabd4; }
    r2 = _cfg_rd32((r1 + 0x1cu));
    r3 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eabd4; }
    r1 = _cfg_rd32((r1 + 0x20u));
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003eabd8; }
L_003eabd4:;
    r0 = 0x0u;
L_003eabd8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00144c80, 96)
extern "C" u32 __h18_lift_00144c80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00144c80");
extern "C" u32 __h18_lift_00144c80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x18u));
    r0 = 0x0u;
    { u32 _a = (r3 + 0x20u); u32 _wb = (r3 + 0x20u); r12 = _cfg_rd32(_a); r3 = _wb; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r12); }
    if (Z) { r3 = r0; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_00144cc0; }
    r1 = (r3) + ((r1 << 4u));
    { u32 _a = (r1 + 0x28u); u32 _wb = (r1 + 0x28u); r3 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r3); }
    if (Z) { r1 = r0; }
L_00144cc0:;
    { u32 _a = (r1 + 0xc8u); u32 _wb = (r1 + 0xc8u); r3 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r3); }
    if (Z) { r1 = r0; }
    { u32 _a = (r1 + (r2 << 2u)); u32 _wb = (r1 + (r2 << 2u)); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r2) + (r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00151ff4, 96)
extern "C" u32 __h18_lift_00151ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151ff4");
extern "C" u32 __h18_lift_00151ff4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (r2);
    r2 = (~(0x0u));
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { _cfg_wr32(r1, r2); }
    if (!Z) { _cfg_wr32(r1, r3); }
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (C && !Z) { r3 = _cfg_rd32((r0 + 0x8u)); }
    if (!C || Z) { _cfg_wr32((r1 + 0x4u), r2); }
    if (C && !Z) { _cfg_wr32((r1 + 0x4u), r3); }
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (C && !Z) { r3 = _cfg_rd32((r0 + 0xcu)); }
    if (!C || Z) { _cfg_wr32((r1 + 0x8u), r2); }
    if (C && !Z) { _cfg_wr32((r1 + 0x8u), r3); }
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (C && !Z) { r0 = _cfg_rd32((r0 + 0x10u)); }
    if (!C || Z) { _cfg_wr32((r1 + 0xcu), r2); }
    if (C && !Z) { _cfg_wr32((r1 + 0xcu), r0); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dc648, 96)
extern "C" u32 __h18_lift_001dc648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dc648");
extern "C" u32 __h18_lift_001dc648(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r0) + (0x18u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r5 = 0x2u;
    r1 = _cfg_rd32((r0 + 0xbcu));
    r4 = _cfg_rd32((r0 + 0xecu));
    r5 = (r5) + ((r2 << 2u));
    r2 = (r0) + (0x20u);
    r1 = _cfg_rd16((r1 + r5));
    r3 = 0x1u;
    r1 = _cfg_rd32((r4 + (r1 << 2u)));
    _cfg_wr8((r12 + r2), r3);
    r2 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x3cu), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dc6a8, 96)
extern "C" u32 __h18_lift_001dc6a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dc6a8");
extern "C" u32 __h18_lift_001dc6a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) + (0x18u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r5 = 0x2u;
    r1 = _cfg_rd32((r0 + 0xbcu));
    r4 = _cfg_rd32((r0 + 0xe8u));
    r5 = (r5) + ((r3 << 2u));
    r3 = (r0) + (0x20u);
    r1 = _cfg_rd16((r1 + r5));
    r2 = 0x0u;
    r1 = _cfg_rd32((r4 + (r1 << 2u)));
    _cfg_wr8((r12 + r3), r2);
    r2 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x3cu), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00232a54, 96)
extern "C" u32 __h18_lift_00232a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232a54");
extern "C" u32 __h18_lift_00232a54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r2 + 0x4u));
    r3 = _cfg_rd8((r2 + 0xcu));
    r12 = _cfg_rd32((r1 + 0x4u));
    r12 = _cfg_rd8((r12 + 0xcu));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_00232ab0; }
    r3 = _cfg_rd32(r1);
    s[0] = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x4u), r3);
    r2 = _cfg_rd32(r0);
    _cfg_wr32(r1, r2);
    _cfg_wr32(r0, r1);
    r2 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x8u), s[0]);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r2 + 0x8u), r1);
    r1 = _cfg_rd32((r2 + 0x4u));
    _cfg_wr32((r1 + 0x8u), r2);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd8((r0 + 0xcu));
    r1 = (r1) + (0x1u);
    _cfg_wr8((r0 + 0xcu), r1);
L_00232ab0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aad98, 96)
extern "C" u32 __h18_lift_003aad98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aad98");
extern "C" u32 __h18_lift_003aad98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    return r0;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r1 = 0x0u;
    r2 = 0x10u;
    r4 = (~(0x0u));
L_003aadc0:;
    r3 = (r0) + ((r1 << 1u));
    r12 = _cfg_rd16s(r3);
    (void)_cfg_add_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003aade4; }
    r12 = (r0) + (r1);
    r12 = _cfg_rd8((r12 + 0x20u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16(r3, r4); }
L_003aade4:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_003aadc0; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013aa8c, 100)
extern "C" u32 __h18_lift_0013aa8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013aa8c");
extern "C" u32 __h18_lift_0013aa8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_0013aa94:;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r3 = (r1) & (0xffu);
    (void)_cfg_sub_f(r3, 0xfu, N, Z, C, V);
    if (C) { r1 = (r1) & ~(0xffu); }
    if (C) { r1 = (r1) | (r2); }
    r3 = (((r2 << 8u)) >= 32u ? 0u : ((r3) << (((r2 << 8u)) & 31u)));
    r1 = (r1) & ~(0xff00u);
    r3 = (r3) & (0xff00u);
    r1 = (r1) | (r3);
    r12 = (((r2 << 16u)) >= 32u ? 0u : ((r12) << (((r2 << 16u)) & 31u)));
    r12 = (r12) & (0xff0000u);
    r1 = (r1) & ~(0xff0000u);
    r3 = _cfg_rd32(r0);
    r1 = (r1) | (r12);
    r1 = (r1) & ~(0xff000000u);
    r1 = (r1) | ((r2 << 24u));
    _cfg_wr32(r3, r1); r12 = 0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0013aa94; }
    _cfg_wr32(r0, r2);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00147758, 100)
extern "C" u32 __h18_lift_00147758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147758");
extern "C" u32 __h18_lift_00147758(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r2 = 0x0u;
    _cfg_wr32(r0, r1);
L_00147764:;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r3 = (r1) & (0xffu);
    (void)_cfg_sub_f(r3, 0xfu, N, Z, C, V);
    if (C) { r1 = (r1) & ~(0xffu); }
    if (C) { r1 = (r1) | (r2); }
    r3 = (((r2 << 8u)) >= 32u ? 0u : ((r3) << (((r2 << 8u)) & 31u)));
    r1 = (r1) & ~(0xff00u);
    r3 = (r3) & (0xff00u);
    r1 = (r1) | (r3);
    r12 = (((r2 << 16u)) >= 32u ? 0u : ((r12) << (((r2 << 16u)) & 31u)));
    r12 = (r12) & (0xff0000u);
    r1 = (r1) & ~(0xff0000u);
    r3 = _cfg_rd32(r0);
    r1 = (r1) | (r12);
    r1 = (r1) & ~(0xff000000u);
    r1 = (r1) | ((r2 << 24u));
    _cfg_wr32(r3, r1); r12 = 0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00147764; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014ce9c, 100)
extern "C" u32 __h18_lift_0014ce9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014ce9c");
extern "C" u32 __h18_lift_0014ce9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x80000000u, N, Z, C, V);
    if (!Z) { goto L_0014cefc; }
    r0 = _cfg_rd32((r1 + 0x4u));
    r2 = _cfg_rd32(r1);
    r2 = (r2) + (r0);
    r0 = (r0) - (0x1u);
    r2 = (r2) - (0x1u);
    r0 = (r2) & ~(r0);
    r2 = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) + (0x4cu);
    r0 = (r0) + (r2);
    r2 = (r2) - (0x1u);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r2);
    r2 = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) + (0x20u);
    r0 = (r0) + (r2);
    r2 = (r2) - (0x1u);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r2);
    r0 = (r0) + (0x20u);
    _cfg_wr32(r1, r0);
L_0014cefc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a0768, 100)
extern "C" u32 __h18_lift_001a0768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001a0768");
extern "C" u32 __h18_lift_001a0768(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r3 = _cfg_rd32((r0 + 0x1cu));
    r12 = (r0) + (0x20u);
    r1 = _cfg_rd32((r0 + 0x18u));
    r2 = 0x4u;
    _cfg_wr8((r3 + r12), r2);
    r2 = _cfg_rd32((r0 + 0x1cu));
    r12 = 0x18u;
    r2 = (r0) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x3cu), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r3 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32((r0 + 0xbcu));
    r1 = 0x2u;
    r4 = _cfg_rd32((r0 + 0xb4u));
    r1 = (r1) + ((r3 << 2u));
    r1 = _cfg_rd16((r2 + r1));
    r1 = (r12) + ((r1 << 5u));
    r1 = _cfg_rd32((r4 + r1));
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002992d8, 100)
extern "C" u32 __h18_lift_002992d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002992d8");
extern "C" u32 __h18_lift_002992d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00299334; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029932c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00299314; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00299334; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00299324; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_0029932c; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0029932c; }
    goto L_00299334;
L_00299314:;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V); }
    if (Z) { goto L_00299334; }
    goto L_0029932c;
L_00299324:;
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (Z) { goto L_00299334; }
L_0029932c:;
    r0 = 0x0u;
    return r0;
L_00299334:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035ae44, 100)
extern "C" void func_0035ae44() {
    
}

// DECOMP_FUNC(0x003e0fec, 100)
extern "C" u32 __h18_lift_003e0fec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0fec");
extern "C" u32 __h18_lift_003e0fec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32((r1 + 0x4u));
L_003e0ff8:;
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, r1, N, Z, C, V); }
    if (Z) { goto L_003e1028; }
    r12 = _cfg_rd16((r2 + 0x8u));
    r4 = _cfg_rd16((r3 + 0x8u));
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (C && !Z) { goto L_003e1034; }
    r12 = _cfg_rd16((r2 + 0xau));
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (C && !Z) { r2 = _cfg_rd32((r2 + 0x4u)); }
    if (C && !Z) { goto L_003e0ff8; }
    goto L_003e1044;
L_003e1028:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return r0;
L_003e1034:;
    r4 = _cfg_rd16((r3 + 0xau));
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (C && !Z) { r3 = _cfg_rd32((r3 + 0x4u)); }
    if (C && !Z) { goto L_003e0ff8; }
L_003e1044:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023c2b0, 104)
extern "C" u32 __h18_lift_0023c2b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_0023c2b0");
extern "C" u32 __h18_lift_0023c2b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    r0 = (r0) + (0x2000u);
    r7 = (r0) + (0x310u);
    r12 = _cfg_rd32((sp + 0x14u));
    { u32 _b = r7;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r4 = 0x4u;
    r6 = 0x8u;
    r5 = 0xcu;
    _cfg_wr32((r7 + (r8 << 4u)), r1);
    r7 = (r0) + (0x310u);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + ((r7 << 4u));
    _cfg_wr32((r1 + r4), r2);
    r2 = _cfg_rd32((r0 + 0x314u));
    r1 = _cfg_rd32((r0 + 0x310u));
    r2 = (r6) + ((r2 << 4u));
    _cfg_wr32((r1 + r2), r3);
    r2 = _cfg_rd32((r0 + 0x314u));
    r1 = _cfg_rd32((r0 + 0x310u));
    r2 = (r5) + ((r2 << 4u));
    _cfg_wr32((r1 + r2), r12);
    r1 = _cfg_rd32((r0 + 0x314u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x314u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f293c, 104)
extern "C" u32 __h18_lift_002f293c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f293c");
extern "C" u32 __h18_lift_002f293c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

// DECOMP_FUNC(0x00313490, 104)
extern "C" u32 __h18_lift_00313490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00313490");
extern "C" u32 __h18_lift_00313490(u32 a0, u32 a1, u32 a2, u32 a3) {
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

// DECOMP_FUNC(0x003c3588, 104)
extern "C" u32 __h18_lift_003c3588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c3588");
extern "C" u32 __h18_lift_003c3588(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r1) + (0x4400u);
    r1 = (r1) + (0xa8u);
    r2 = _cfg_rd32(r1);
    _cfg_logic_f((r2) & (0x100000u), N, Z);
    r0 = r2;
    if (Z) { goto L_003c35b8; }
    r0 = (r2) & ~(0x40000000u);
    r0 = (r0) & ~(0x200u);
    r0 = (r0) | (0x12000000u);
    r0 = (r0) | (0x440u);
    r0 = (r0) | (0x4000u);
    goto L_003c35d4;
L_003c35b8:;
    _cfg_logic_f((r2) & (0x80000000u), N, Z);
    if (Z) { goto L_003c35dc; }
    r0 = (r0) & ~(0x200u);
    r0 = (r0) | (0x12000000u);
    r0 = (r0) | (0x440u);
    r0 = (r0) | (0x40000000u);
    r0 = (r0) | (0x4000u);
L_003c35d4:;
    _cfg_wr32(r1, r0);
    return r0;
L_003c35dc:;
    r0 = (r0) & ~(0x52000000u);
    r0 = (r0) & ~(0x440u);
    r0 = (r0) | (0x200u);
    _cfg_wr32(r1, r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001537c4, 108)
extern "C" u32 __h18_lift_001537c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001537c4");
extern "C" u32 __h18_lift_001537c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r6 = _cfg_rd32(_b + 16u);
    r7 = _cfg_rd32(_b + 20u);
    r8 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r9 = (r0) + (0x34u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r6);
    _cfg_wr32(_b + 20u, r7);
    _cfg_wr32(_b + 24u, r8);
    _cfg_wr32(_b + 28u, r12);
    }
    r2 = (r1) + (0x20u);
    r5 = (r0) + (0x54u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = _cfg_rd32((r0 + 0x68u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r0;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r6 = _cfg_rd32(_b + 16u);
    r7 = _cfg_rd32(_b + 20u);
    r8 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _a = (r0 + 0x38u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = (r0) + (0x40u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r7);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r12);
    }
    r2 = (r1) + (0x20u);
    r4 = (r0) + (0x58u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr32((r0 + 0x64u), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r1 = _cfg_rd16((r0 + 0x6cu));
    r1 = (r1) | (0x1u);
    _cfg_wr16((r0 + 0x6cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00230680, 108)
extern "C" u32 __h18_lift_00230680(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("shop_func_00230680");
extern "C" u32 __h18_lift_00230680(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = (r0) + (0x1000u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r5 = _cfg_rd16(r12);
    r4 = _cfg_rd32((sp + 0x8u));
    r5 = (r0) + ((r5 << 2u));
    _cfg_wr16(r5, r1);
    r1 = _cfg_rd16(r12);
    r1 = (r0) + ((r1 << 2u));
    r5 = _cfg_rd16((r1 + 0x2u));
    r5 = (r5) & ~(0x1u);
    r2 = (r2) | (r5);
    _cfg_wr16((r1 + 0x2u), r2);
    r1 = (r2) & ~(0x2u);
    r2 = _cfg_rd16(r12);
    r1 = (r1) | ((r3 << 1u));
    r3 = (r1) & ~(0x3fcu);
    r2 = (r0) + ((r2 << 2u));
    _cfg_wr16((r2 + 0x2u), r1);
    r2 = _cfg_rd16(r12);
    r1 = (r3) | ((r4 << 2u));
    r0 = (r0) + ((r2 << 2u));
    _cfg_wr16((r0 + 0x2u), r1);
    r0 = _cfg_rd16(r12);
    r0 = (r0) + (0x1u);
    _cfg_wr16(r12, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bdac0, 108)
extern "C" void* camp_func_002bdac0(void* object, u32 mode, u32 selector) {
    // Volatile accesses preserve the original order when the table aliases this object.
    auto* bytes = static_cast<u8*>(object);
    const u32 table = *reinterpret_cast<const u32*>(bytes + 0x4cu);
    if (table == 0) {
        return object;
    }

    *reinterpret_cast<volatile u16*>(bytes + 0x50u) = static_cast<u16>(mode);
    *reinterpret_cast<volatile u16*>(bytes + 0x52u) = 0;
    *reinterpret_cast<volatile u8*>(bytes + 0x86u) = 0;
    *reinterpret_cast<volatile u8*>(bytes + 0x8au) = 0;
    *reinterpret_cast<volatile u8*>(bytes + 0x54u) = static_cast<u8>(selector);

    const u32 row_address = table + mode * 12u;
    const auto* row = reinterpret_cast<const u8*>(row_address);
    const u32 first_offset = selector == 0 ? 0u : 4u;
    const auto* fields = reinterpret_cast<const volatile s16*>(row + first_offset);
    const s32 x = fields[0];
    *reinterpret_cast<volatile u32*>(bytes + 0x0cu) = static_cast<u32>(x) << 12;
    const s32 y = fields[1];
    *reinterpret_cast<volatile u32*>(bytes + 0x10u) = static_cast<u32>(y) << 12;
    return object;
}

// DECOMP_FUNC(0x0035b8f0, 108)
extern "C" u32 __h18_lift_0035b8f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b8f0");
extern "C" u32 __h18_lift_0035b8f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x10u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    _cfg_wr32((r0 + 0x10u), r2);
    if (Z) { goto L_0035b954; }
    r3 = _cfg_rd32((r0 + 0xcu));
    r2 = (r3) + ((r2 << 1u));
    r2 = _cfg_rd16(r2);
    r2 = (r2) - (0x41u);
    (void)_cfg_sub_f(r2, 0x1eu, N, Z, C, V);
    if (C && !Z) { goto L_0035b954; }
    r3 = _cfg_rd32(r1);
    r2 = 0x0u;
    _cfg_wr8((r3 + 0x8u), r2);
    { u32 _a = (r0 + 0xcu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r12 = _cfg_rd32(r1);
    r1 = (r2) + ((r3 << 1u));
    r1 = _cfg_rd16(r1);
    r1 = (r1) - (0x40u);
    _cfg_wr16((r12 + 0xau), r1);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
L_0035b954:;
    r0 = 0x8u;
    return r0;
    return r0;
}
