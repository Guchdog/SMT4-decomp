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


// DECOMP_FUNC(0x00132aa0, 56)
extern "C" u32 __h18_lift_00132aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132aa0");
extern "C" u32 __h18_lift_00132aa0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x2000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x14u); }
    if (Z) { goto L_00132ad0; }
    r1 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x2000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x20u); }
    if (Z) { goto L_00132ad0; }
    r1 = _cfg_rd16((r0 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x2000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x2cu); }
    if (!Z) { r0 = 0x0u; }
L_00132ad0:;
    r0 = _cfg_rd32((r0 + 0x8u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00132ad8, 56)
extern "C" u32 __h18_lift_00132ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132ad8");
extern "C" u32 __h18_lift_00132ad8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x2000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x14u); }
    if (Z) { goto L_00132b08; }
    r1 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x2000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x20u); }
    if (Z) { goto L_00132b08; }
    r1 = _cfg_rd16((r0 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x2000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x2cu); }
    if (!Z) { r0 = 0x0u; }
L_00132b08:;
    r0 = _cfg_rd32((r0 + 0x4u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00235f90, 56)
extern "C" u32 __h18_lift_00235f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235f90");
extern "C" u32 __h18_lift_00235f90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r2 = _cfg_rd16((sp + 0x4u));
    r1 = _cfg_rd32((r1 + 0x188u));
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { goto L_00235fc0; }
    r1 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((r0 + 0x10u)); }
    if (!Z && (N == V)) { r0 = _cfg_rd32(r0); }
    if (Z || (N != V)) { r0 = 0x0u; }
L_00235fc0:;
    sp = (sp) + (0x8u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002364b0, 56)
extern "C" u32 __h18_lift_002364b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002364b0");
extern "C" u32 __h18_lift_002364b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x3cu));
    r2 = 0x10u;
    r2 = (r2) & ~(r1); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002364e4; }
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x3f800000u, N, Z, C, V);
    if (!Z) { goto L_002364dc; }
    r2 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r2, 0x3f800000u, N, Z, C, V);
    if (Z) { r1 = (r1) | (0x80u); }
    if (Z) { goto L_002364e0; }
L_002364dc:;
    r1 = (r1) & ~(0x80u);
L_002364e0:;
    _cfg_wr32((r0 + 0x3cu), r1);
L_002364e4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027e92c, 56)
extern "C" u32 __h18_lift_0027e92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e92c");
extern "C" u32 __h18_lift_0027e92c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e960; }
L_0027e93c:;
    r3 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_0027e954; }
    r3 = _cfg_rd8((r2 + 0x5u));
    _cfg_logic_f((r3) & (0x4u), N, Z);
    if (Z) { r0 = (r0) + (0x1u); }
L_0027e954:;
    r2 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027e93c; }
L_0027e960:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035ebd0, 56)
extern "C" u32 __h18_lift_0035ebd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ebd0");
extern "C" u32 __h18_lift_0035ebd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    _cfg_wr32(r0, r3);
    r3 = _cfg_rd32((r1 + 0x4u));
L_0035ebe0:;
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    _cfg_wr32(r0, r3);
    if (Z) { goto L_0035ec00; }
    r4 = _cfg_rd32(r2);
    r12 = _cfg_rd32((r3 + 0x8u));
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r3 + 0x4u)); }
    if (!Z) { goto L_0035ebe0; }
L_0035ec00:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aad60, 56)
extern "C" u32 __h18_lift_003aad60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_003aad60");
extern "C" u32 __h18_lift_003aad60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r2 = 0x10u;
    r12 = r1;
    r3 = (~(0x0u));
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
L_003aad74:;
    r4 = (r0) + ((r1 << 1u));
    r5 = (r0) + (r1);
    _cfg_wr16(r4, r3);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr8((r5 + 0x20u), r12);
    if (!Z) { goto L_003aad74; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6884, 56)
extern "C" u32 __h18_lift_003e6884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6884");
extern "C" u32 __h18_lift_003e6884(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x4000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x14u); }
    if (Z) { goto L_003e68b4; }
    r1 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x4000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x20u); }
    if (Z) { goto L_003e68b4; }
    r1 = _cfg_rd16((r0 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x4000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x2cu); }
    if (!Z) { r0 = 0x0u; }
L_003e68b4:;
    r0 = _cfg_rd32((r0 + 0x8u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e68fc, 56)
extern "C" u32 __h18_lift_003e68fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e68fc");
extern "C" u32 __h18_lift_003e68fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x4000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x14u); }
    if (Z) { goto L_003e692c; }
    r1 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x4000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x20u); }
    if (Z) { goto L_003e692c; }
    r1 = _cfg_rd16((r0 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x4000u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x2cu); }
    if (!Z) { r0 = 0x0u; }
L_003e692c:;
    r0 = _cfg_rd32((r0 + 0x4u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d230, 60)
extern "C" u32 __h18_lift_0014d230(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d230");
extern "C" u32 __h18_lift_0014d230(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4u;
    (void)_cfg_sub_f(r2, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014d254; }
    r2 = _cfg_rd32((r0 + 0x2cu));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r2);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_0014d25c; }
L_0014d254:;
    r0 = 0x0u;
    return r0;
L_0014d25c:;
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00151f64, 60)
extern "C" u32 __h18_lift_00151f64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151f64");
extern "C" u32 __h18_lift_00151f64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x2u;
    (void)_cfg_sub_f(r2, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00151f88; }
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r2);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_00151f90; }
L_00151f88:;
    r0 = 0x0u;
    return r0;
L_00151f90:;
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00155774, 60)
extern "C" u32 __h18_lift_00155774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155774");
extern "C" u32 __h18_lift_00155774(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x5u;
    (void)_cfg_sub_f(r2, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00155798; }
    r2 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r2);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_001557a0; }
L_00155798:;
    r0 = 0x0u;
    return r0;
L_001557a0:;
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002347b8, 60)
extern "C" u32 __h18_lift_002347b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002347b8");
extern "C" u32 __h18_lift_002347b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002347e8; }
    r3 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (C && !Z) { goto L_002347e8; }
    r1 = _cfg_rd32(r1);
    r2 = (r2) + ((r2 << 1u));
    r1 = (r1) + ((r2 << 4u));
    goto L_002347ec;
L_002347e8:;
    r1 = 0x0u;
L_002347ec:;
    _cfg_wr32(r0, r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a6d58, 60)
extern "C" u32 __h18_lift_002a6d58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d58");
extern "C" u32 __h18_lift_002a6d58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x1u;
    (void)_cfg_sub_f(r2, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_002a6d7c; }
    r2 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r2);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_002a6d84; }
L_002a6d7c:;
    r0 = 0x0u;
    return r0;
L_002a6d84:;
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bdbcc, 60)
extern "C" u32 engine_func_002bdbcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    if (t0 == 0x0u) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    if (t1 == a0) { *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x0u); }
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0xcu)));
    if (t3 == a0) { *reinterpret_cast<u32*>((t2 + 0xcu)) = static_cast<u32>(0x0u); }
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    if (t4 != 0x0u) { *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u); }
    return a0;
}

// DECOMP_FUNC(0x00378d60, 60)
extern "C" u32 __h18_lift_00378d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00378d60");
extern "C" u32 __h18_lift_00378d60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x254u));
    r0 = r0;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00378d98; }
    r3 = _cfg_rd32((r1 + 0x254u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z) { goto L_00378d94; }
    _cfg_wr32((r1 + 0x254u), r2);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00378d98; }
L_00378d94:;
    _cfg_wr32(r0, r2);
L_00378d98:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bd310, 60)
extern "C" u32 __h18_lift_003bd310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003bd310");
extern "C" u32 __h18_lift_003bd310(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x20u), N, Z); }
    if (!Z) { goto L_003bd344; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x80u), N, Z); }
    if (!Z) { goto L_003bd344; }
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x200u), N, Z); }
    if (!Z) { goto L_003bd344; }
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x4u), N, Z); }
    if (Z) { r0 = (r0) & (0x8u); _cfg_logic_f(r0, N, Z); }
    if (Z) { goto L_003bd348; }
L_003bd344:;
    r0 = 0x1u;
L_003bd348:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6a44, 60)
extern "C" u32 __h18_lift_003e6a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6a44");
extern "C" u32 __h18_lift_003e6a44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x6u;
    (void)_cfg_sub_f(r2, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_003e6a68; }
    r2 = _cfg_rd32((r0 + 0x24u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r2);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003e6a70; }
L_003e6a68:;
    r0 = 0x0u;
    return r0;
L_003e6a70:;
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eac78, 60)
extern "C" u32 __h18_lift_003eac78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eac78");
extern "C" u32 __h18_lift_003eac78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eacac; }
    r2 = _cfg_rd32((r1 + 0x8u));
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eacac; }
    r1 = _cfg_rd32((r1 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003eacb0; }
L_003eacac:;
    r0 = 0x0u;
L_003eacb0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013add4, 64)
extern "C" u32 __h18_lift_0013add4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013add4");
extern "C" u32 __h18_lift_0013add4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013ae10; }
L_0013ade0:;
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32(r2);
    r3 = (r2 >> 24u);
    if (!Z) { r3 = (r3) | (0x1u); }
    if (Z) { r3 = (r3) & ~(0x1u); }
    r2 = (r2) & ~(0xff000000u);
    r2 = (r2) | ((r3 << 24u));
    r3 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r3, r2); r12 = 0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0013ade0; }
L_0013ae10:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d5b4, 64)
extern "C" u32 func_0015d5b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x104u)));
    if (t0 == 0x0u) return a0;
    *reinterpret_cast<u8*>((a0 + 0x104u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x3cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x4cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x5cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x60u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x7cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x40u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x50u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x64u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x68u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x80u)) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x0023d460, 64)
extern "C" u32 __h18_lift_0023d460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023d460");
extern "C" u32 __h18_lift_0023d460(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r1 = r2;
    r3 = 0xcu;
    r4 = (~(0x0u));
    _cfg_wr32(r0, r2);
L_0023d478:;
    r5 = (r0) + (r1);
    r12 = (r0) + ((r1 << 2u));
    _cfg_wr8((r5 + 0x4u), r2);
    _cfg_wr32((r12 + 0x10u), r2);
    r12 = (r12 + 0x10u);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r12 + 0x30u), r4);
    if (!Z) { goto L_0023d478; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00249acc, 64)
extern "C" u32 __h18_lift_00249acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249acc");
extern "C" u32 __h18_lift_00249acc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x1c4u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00249af0; }
    r0 = _cfg_rd8((r4 + 0x218u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00249af8; }
L_00249af0:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00249af8:;
    r0 = (r4) + (0x1c4u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    r0 = _cfg_rd8s((r0 + 0x8au));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002af854, 64)
extern "C" uint8_t* battle_func_002af854(uint8_t* object, uint32_t index, uint32_t mode) {
    auto list = *reinterpret_cast<const uint32_t* const*>(object + 0x58);
    if (list == nullptr) {
        return object;
    }

    *reinterpret_cast<volatile uint16_t*>(object + 0x5c) = static_cast<uint16_t>(index);
    *reinterpret_cast<volatile uint16_t*>(object + 0x5e) = 0;
    *reinterpret_cast<volatile uint8_t*>(object + 0x87) = 0;
    *reinterpret_cast<volatile uint8_t*>(object + 0x8a) = 0;
    *reinterpret_cast<volatile uint8_t*>(object + 0x60) = static_cast<uint8_t>(mode);

    auto entry = reinterpret_cast<const uint8_t*>(list) + index * 12u;
    auto selected = *reinterpret_cast<const volatile uint32_t*>(entry + (mode != 0 ? 4 : 0));
    *reinterpret_cast<uint32_t*>(object + 0x20) = selected;
    return object;
}

// DECOMP_FUNC(0x0035b324, 64)
extern "C" u32 __h18_lift_0035b324(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b324");
extern "C" u32 __h18_lift_0035b324(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x5u; }
    if (!Z && (N == V)) { _cfg_wr8((r2 + 0x8u), r1); }
    if (!Z && (N == V)) { goto L_0035b350; }
    r12 = 0x0u;
    _cfg_wr8((r2 + 0x8u), r12);
    r1 = _cfg_rd32(r1);
    r3 = 0x2du;
    _cfg_wr16((r1 + 0xau), r3);
L_0035b350:;
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00376678, 64)
extern "C" u32 __h18_lift_00376678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376678");
extern "C" u32 __h18_lift_00376678(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd32((r0 + 0x38u));
    r3 = _cfg_rd8s((r0 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037669c; }
    r1 = _cfg_rd32((r1 + 0x38u));
    r12 = 0x1u;
    r1 = (r12) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003766a8; }
L_0037669c:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r2) | (0x1u); }
    if (!Z) { goto L_003766ac; }
L_003766a8:;
    r1 = (r2) & ~(0x1u);
L_003766ac:;
    r1 = (r1) & ~(0x2u);
    _cfg_wr32((r0 + 0x38u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001465d8, 68)
extern "C" u32 __h18_lift_001465d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001465d8");
extern "C" u32 __h18_lift_001465d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
L_001465dc:;
    r3 = _cfg_rd32(r0);
    _cfg_wr32(r0, r1); r4 = 0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001465dc; }
    r3 = 0x0u;
    _cfg_wr16(sp, r3);
    r1 = (r0) + (0x4u);
    r3 = sp;
L_001465fc:;
    r12 = _cfg_rd16(r1);
    r12 = _cfg_rd16s(r3);
    _cfg_wr16(r1, r12); r4 = 0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001465fc; }
    _cfg_wr16((r0 + 0x6u), r2);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00158790, 68)
extern "C" u32 __h18_lift_00158790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158790");
extern "C" u32 __h18_lift_00158790(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_001587c0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001587c4; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001587c0; }
    s[0] = r2;
    s[1] = _cfg_rd32((r0 + 0x70u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x70u), s[0]);
L_001587c0:;
    return r0;
L_001587c4:;
    r1 = _cfg_rd32((r0 + 0x6cu));
    r1 = (r1) + (r2);
    _cfg_wr32((r0 + 0x6cu), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002baca8, 68)
extern "C" u32 __h18_lift_002baca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002baca8");
extern "C" u32 __h18_lift_002baca8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (!Z) { goto L_002bace4; }
    r12 = (r12) | (0x5u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x754u), r12);
    if (!Z) { _cfg_wr8((r0 + 0xd50u), r3); }
    { u32 _b = r1;
    r3 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    r5 = _cfg_rd32(_b + 8u);
    r6 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xd54u), r2);
    _cfg_wr32((r0 + 0xd58u), r1);
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x358u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r5);
    _cfg_wr32(_b + 12u, r6);
    _cfg_wr32(_b + 16u, r12);
    }
L_002bace4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00336fdc, 68)
extern "C" u32 __h18_lift_00336fdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00336fdc");
extern "C" u32 __h18_lift_00336fdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r2 = 0x2au;
    r12 = r1;
    r4 = (~(0x0u));
L_00336ff0:;
    r3 = (r0) + ((r1 << 3u));
    r5 = (r3) + (0x1c00u);
    r5 = (r5) + (0x3e4u);
    r3 = (r3) + (0x1c00u);
    r3 = (r3) + (0x3e8u);
    _cfg_wr32(r5, r12);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r3, r4);
    if (!Z) { goto L_00336ff0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aadf8, 68)
extern "C" u32 __h18_lift_003aadf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aadf8");
extern "C" u32 __h18_lift_003aadf8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r2 = 0x10u;
    r4 = r1;
    r12 = (~(0x0u));
L_003aae0c:;
    r3 = (r0) + ((r1 << 1u));
    r5 = _cfg_rd16s(r3);
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_003aae28; }
    r5 = (r0) + (r1);
    _cfg_wr16(r3, r12);
    _cfg_wr8((r5 + 0x20u), r4);
L_003aae28:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_003aae0c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8474, 68)
extern "C" u32 __h18_lift_003e8474(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8474");
extern "C" u32 __h18_lift_003e8474(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0xcu));
    r2 = (r2) + (r0);
    r3 = (r2) + ((r1 << 3u));
    r0 = _cfg_rd16((r3 + 0x4u));
    (void)_cfg_sub_f(r0, 0x5900u, N, Z, C, V);
    if (Z) { goto L_003e849c; }
    r0 = (r0) - (0x5900u);
    r0 = _cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003e84b4; }
    goto L_003e84b0;
L_003e849c:;
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { r0 = _cfg_rd32((r3 + 0x8u)); }
    if (C && !Z) { r0 = (r0) + (r2); }
    if (C && !Z) { goto L_003e84b4; }
L_003e84b0:;
    r0 = 0x0u;
L_003e84b4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001263e8, 72)
extern "C" u32 __h18_lift_001263e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001263e8");
extern "C" u32 __h18_lift_001263e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x44u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00126428; }
    r1 = _cfg_rd32((r0 + 0x34u));
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (Z) { goto L_0012641c; }
    r2 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = (r2) + ((r0 << 5u));
    r0 = _cfg_rd16(r0);
    r3 = (r0) - (0xff00u);
    r3 = _cfg_sub_f(r3, 0xffu, N, Z, C, V);
    if (Z) { goto L_00126428; }
L_0012641c:;
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0012642c; }
L_00126428:;
    r0 = 0x0u;
L_0012642c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002215a0, 72)
extern "C" u32 __h18_lift_002215a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002215a0");
extern "C" u32 __h18_lift_002215a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    r1 = 0x1u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r0 = 0x0u;
    r2 = 0x1f4u;
    r4 = r1;
L_002215b8:;
    r12 = _cfg_asr32(r12, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    r12 = (r1) + ((r12 >> 29u));
    r6 = (r12) & ~(0x7u);
    r12 = _cfg_rd8((r3 + _cfg_asr32(r12, 3u)));
    r5 = (r1) - (r6);
    r1 = (r1) + (0x1u);
    _cfg_logic_f((r12) & (((r5 >= 32u) ? 0u : (r4 << (r5 & 31u)))), N, Z);
    if (!Z) { r0 = (r0) + (0x1u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002215b8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}
