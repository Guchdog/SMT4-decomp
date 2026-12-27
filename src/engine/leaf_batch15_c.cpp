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


extern "C" u32 func_00157f68(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00157f68
extern "C" u32 func_00158110(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00158110
extern "C" u32 func_0015814c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015814c


// DECOMP_FUNC(0x00376954, 52)
extern "C" u32 __h18_lift_00376954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376954");
extern "C" u32 __h18_lift_00376954(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    _cfg_wr8((sp + 0x4u), r3);
    r3 = (sp) + (0x4u);
    _cfg_wr32(sp, r3);
    r3 = _cfg_rd32(r0);
    r4 = _cfg_rd32((sp + 0x10u));
    r12 = _cfg_rd32((r3 + 0x10u));
    r3 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = (r0) & (0xffu);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001db500, 56)
extern "C" u32 __h18_lift_001db500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001db500");
extern "C" u32 __h18_lift_001db500(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!C || Z) { goto L_001db534; }
    r3 = (((r1 << 29u)) >= 32u ? 0u : ((r3) << (((r1 << 29u)) & 31u)));
    r0 = (r0) - (0x4u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (N != V) { _cfg_wr32((r0 + 0x4u), r2); r0 = (r0 + 0x4u); }
    r1 = (((r1 >> 3u)) >= 32u ? 0u : ((r1) >> (((r1 >> 3u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_001db534; }
L_001db524:;
    _cfg_wr32((r0 + 0x4u), r2);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r2);
    r0 = (r0 + 0x8u);
    if (!Z) { goto L_001db524; }
L_001db534:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037734c, 56)
extern "C" u32 __h18_lift_0037734c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037734c");
extern "C" u32 __h18_lift_0037734c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r12 = r0;
    r0 = _cfg_rd32((r0 + 0x18u));
    r5 = r2;
    r2 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00377380; }
    _cfg_wr32(sp, r3);
    r1 = _cfg_rd32(r0);
    r3 = r5;
    r4 = _cfg_rd32((r1 + 0x8u));
    r1 = r12;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r4)(r0, r1, r2, r3);
L_00377380:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00381398, 56)
extern "C" u32 __h18_lift_00381398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00381398");
extern "C" u32 __h18_lift_00381398(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd8(r2);
    r3 = (r1) - (0x81u);
    (void)_cfg_sub_f(r3, 0x1fu, N, Z, C, V);
    if (!C) { goto L_003813b8; }
    (void)_cfg_sub_f(r1, 0xe0u, N, Z, C, V);
    if (!C) { r2 = (r2) + (0x1u); }
    if (!C) { goto L_003813c4; }
L_003813b8:;
    r3 = _cfg_rd8((r2 + 0x1u));
    r2 = (r2) + (0x2u);
    r1 = (r3) | ((r1 << 8u));
L_003813c4:;
    _cfg_wr32(r0, r2);
    r0 = r1;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00147994, 60)
extern "C" u32 __h18_lift_00147994(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147994");
extern "C" u32 __h18_lift_00147994(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    r1 = (r0) + (0xec000000u);
    (void)_cfg_sub_f(r1, 0x8000000u, N, Z, C, V);
    r1 = 0x0u;
    if (!C) { r1 = (r0) + (0xc000000u); }
    if (!C) { goto L_001479c8; }
    r2 = (r0) + (0xe1000000u);
    (void)_cfg_sub_f(r2, 0x600000u, N, Z, C, V);
    if (!C) { goto L_001479c4; }
    r2 = (r0) + (0xf0000000u);
    r2 = _cfg_sub_f(r2, 0xf600000u, N, Z, C, V);
    if (!Z) { goto L_001479c8; }
L_001479c4:;
    r1 = (r0) + (0xf9000000u);
L_001479c8:;
    r0 = r1;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00157f44, 60)
extern "C" u32 func_00157f44(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00157f68(a0, a1, 0x0u, a3);
}

// DECOMP_FUNC(0x001580ec, 60)
extern "C" u32 func_001580ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00158110(a0, a1, 0x0u, a3);
}

// DECOMP_FUNC(0x00158128, 60)
extern "C" u32 func_00158128(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0015814c(a0, a1, 0x0u, a3);
}

// DECOMP_FUNC(0x0023d51c, 60)
extern "C" u32 __h18_lift_0023d51c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023d51c");
extern "C" u32 __h18_lift_0023d51c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x258u));
    r4 = r1;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023d548; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x20000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_0023d548:;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002de8fc, 60)
extern "C" u32 __h18_lift_002de8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002de8fc");
extern "C" u32 __h18_lift_002de8fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x40u));
    r2 = _cfg_rd8((r1 + 0x54u));
    r0 = _cfg_rd32((r1 + 0x34u));
    r1 = _cfg_rd32((r1 + 0x4cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002de934; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002de930; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z || (N != V)) { goto L_002de934; }
L_002de930:;
    r0 = r1;
L_002de934:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034244c, 60)
extern "C" u32 __h18_lift_0034244c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034244c");
extern "C" u32 __h18_lift_0034244c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    r6 = r1;
    r5 = r2;
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r6;
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00377310, 60)
extern "C" u32 __h18_lift_00377310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377310");
extern "C" u32 __h18_lift_00377310(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x18u));
    r3 = r2;
    r2 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z) { goto L_00377344; }
    r1 = _cfg_rd32(r0);
    r4 = _cfg_rd32((r1 + 0xcu));
    r1 = r12;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r4)(r0, r1, r2, r3);
    r1 = r0;
L_00377344:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b3524, 60)
extern "C" u32 func_003b3524(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a2 < 0x14u) ? ((~(0x0u))) : (a0);
    if (a2 < 0x14u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    *reinterpret_cast<u32*>((t0 + 0xcu)) = static_cast<u32>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x4u)));
    *reinterpret_cast<u32*>((t0 + 0x10u)) = static_cast<u32>(t2);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x8u)));
    *reinterpret_cast<u32*>((t0 + 0x14u)) = static_cast<u32>(t3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0xcu)));
    *reinterpret_cast<u32*>((t0 + 0x18u)) = static_cast<u32>(t4);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x10u)));
    *reinterpret_cast<u32*>((t0 + 0x1cu)) = static_cast<u32>(t5);
    return 0x14u;
}

// DECOMP_FUNC(0x0022cac4, 64)
extern "C" u32 __h18_lift_0022cac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022cac4");
extern "C" u32 __h18_lift_0022cac4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    r0 = (~(0x0u));
    r2 = 0x0u;
L_0022cad0:;
    r12 = (r3) + ((r2 << 1u));
    r12 = (r12) + (0x2f00u);
    r12 = _cfg_rd16s((r12 + 0x6u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N == V) { r0 = (r0) + (0x1u); }
    if (N == V) { r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0))); }
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z) { goto L_0022cb00; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0022cad0; }
    r0 = (~(0x0u));
L_0022cb00:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f9820, 64)
extern "C" u32 __h18_lift_002f9820(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f9820");
extern "C" u32 __h18_lift_002f9820(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32((r1 + 0x38u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002f985c; }
    r0 = (r0) - (0x2cu);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r1 = (~(0x0u));
    if (!Z) { _cfg_wr32((r0 + 0x2cu), r1); r0 = (r0 + 0x2cu); }
    r2 = _cfg_asr32(r2, 1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002f985c; }
L_002f984c:;
    _cfg_wr32((r0 + 0x2cu), r1);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x58u), r1);
    r0 = (r0 + 0x58u);
    if (!Z) { goto L_002f984c; }
L_002f985c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030348c, 64)
extern "C" u32 __h18_lift_0030348c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030348c");
extern "C" u32 __h18_lift_0030348c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32((r1 + 0x38u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003034c8; }
    r0 = (r0) - (0x1cu);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r1 = (~(0x0u));
    if (!Z) { _cfg_wr32((r0 + 0x1cu), r1); r0 = (r0 + 0x1cu); }
    r2 = _cfg_asr32(r2, 1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_003034c8; }
L_003034b8:;
    _cfg_wr32((r0 + 0x1cu), r1);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x38u), r1);
    r0 = (r0 + 0x38u);
    if (!Z) { goto L_003034b8; }
L_003034c8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00314640, 64)
extern "C" u32 __h18_lift_00314640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00314640");
extern "C" u32 __h18_lift_00314640(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32((r1 + 0x38u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0031467c; }
    r0 = (r0) - (0x18u);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r1 = (~(0x0u));
    if (!Z) { _cfg_wr32((r0 + 0x18u), r1); r0 = (r0 + 0x18u); }
    r2 = _cfg_asr32(r2, 1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0031467c; }
L_0031466c:;
    _cfg_wr32((r0 + 0x18u), r1);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x30u), r1);
    r0 = (r0 + 0x30u);
    if (!Z) { goto L_0031466c; }
L_0031467c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003153fc, 64)
extern "C" u32 __h18_lift_003153fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003153fc");
extern "C" u32 __h18_lift_003153fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32((r1 + 0x38u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00315438; }
    r0 = (r0) - (0x28u);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r1 = (~(0x0u));
    if (!Z) { _cfg_wr32((r0 + 0x28u), r1); r0 = (r0 + 0x28u); }
    r2 = _cfg_asr32(r2, 1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00315438; }
L_00315428:;
    _cfg_wr32((r0 + 0x28u), r1);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x50u), r1);
    r0 = (r0 + 0x50u);
    if (!Z) { goto L_00315428; }
L_00315438:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00319b7c, 64)
extern "C" u32 __h18_lift_00319b7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00319b7c");
extern "C" u32 __h18_lift_00319b7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32((r1 + 0x38u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00319bb8; }
    r0 = (r0) - (0x2cu);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r1 = (~(0x0u));
    if (!Z) { _cfg_wr32((r0 + 0x2cu), r1); r0 = (r0 + 0x2cu); }
    r2 = _cfg_asr32(r2, 1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00319bb8; }
L_00319ba8:;
    _cfg_wr32((r0 + 0x2cu), r1);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x58u), r1);
    r0 = (r0 + 0x58u);
    if (!Z) { goto L_00319ba8; }
L_00319bb8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031a968, 64)
extern "C" u32 __h18_lift_0031a968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0031a968");
extern "C" u32 __h18_lift_0031a968(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32((r1 + 0x38u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0031a9a4; }
    r0 = (r0) - (0x18u);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r1 = (~(0x0u));
    if (!Z) { _cfg_wr32((r0 + 0x18u), r1); r0 = (r0 + 0x18u); }
    r2 = _cfg_asr32(r2, 1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0031a9a4; }
L_0031a994:;
    _cfg_wr32((r0 + 0x18u), r1);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x30u), r1);
    r0 = (r0 + 0x30u);
    if (!Z) { goto L_0031a994; }
L_0031a9a4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003205cc, 64)
extern "C" u32 __h18_lift_003205cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003205cc");
extern "C" u32 __h18_lift_003205cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32((r1 + 0x38u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00320608; }
    r0 = (r0) - (0x18u);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r1 = (~(0x0u));
    if (!Z) { _cfg_wr32((r0 + 0x18u), r1); r0 = (r0 + 0x18u); }
    r2 = _cfg_asr32(r2, 1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00320608; }
L_003205f8:;
    _cfg_wr32((r0 + 0x18u), r1);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x30u), r1);
    r0 = (r0 + 0x30u);
    if (!Z) { goto L_003205f8; }
L_00320608:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00321550, 64)
extern "C" u32 __h18_lift_00321550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00321550");
extern "C" u32 __h18_lift_00321550(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32((r1 + 0x38u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0032158c; }
    r0 = (r0) - (0x20u);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r1 = (~(0x0u));
    if (!Z) { _cfg_wr32((r0 + 0x20u), r1); r0 = (r0 + 0x20u); }
    r2 = _cfg_asr32(r2, 1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0032158c; }
L_0032157c:;
    _cfg_wr32((r0 + 0x20u), r1);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x40u), r1);
    r0 = (r0 + 0x40u);
    if (!Z) { goto L_0032157c; }
L_0032158c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b294, 64)
extern "C" u32 __h18_lift_0035b294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b294");
extern "C" u32 __h18_lift_0035b294(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0xdu; }
    if (Z || (N != V)) { _cfg_wr8((r2 + 0x8u), r1); }
    if (Z || (N != V)) { goto L_0035b2c0; }
    r12 = 0x0u;
    _cfg_wr8((r2 + 0x8u), r12);
    r1 = _cfg_rd32(r1);
    r3 = 0x2bu;
    _cfg_wr16((r1 + 0xau), r3);
L_0035b2c0:;
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035bbf8, 64)
extern "C" u32 __h18_lift_0035bbf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035bbf8");
extern "C" u32 __h18_lift_0035bbf8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0xcu; }
    if (Z || (N != V)) { _cfg_wr8((r2 + 0x8u), r1); }
    if (Z || (N != V)) { goto L_0035bc24; }
    r12 = 0x0u;
    _cfg_wr8((r2 + 0x8u), r12);
    r1 = _cfg_rd32(r1);
    r3 = 0x2au;
    _cfg_wr16((r1 + 0xau), r3);
L_0035bc24:;
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035bc38, 64)
extern "C" u32 __h18_lift_0035bc38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035bc38");
extern "C" u32 __h18_lift_0035bc38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0xbu; }
    if (Z || (N != V)) { _cfg_wr8((r2 + 0x8u), r1); }
    if (Z || (N != V)) { goto L_0035bc64; }
    r12 = 0x0u;
    _cfg_wr8((r2 + 0x8u), r12);
    r1 = _cfg_rd32(r1);
    r3 = 0x3fu;
    _cfg_wr16((r1 + 0xau), r3);
L_0035bc64:;
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035bfcc, 64)
extern "C" u32 __h18_lift_0035bfcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035bfcc");
extern "C" u32 __h18_lift_0035bfcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x1u; }
    if (Z || (N != V)) { _cfg_wr8((r2 + 0x8u), r1); }
    if (Z || (N != V)) { goto L_0035bff8; }
    r12 = 0x0u;
    _cfg_wr8((r2 + 0x8u), r12);
    r1 = _cfg_rd32(r1);
    r3 = 0x7cu;
    _cfg_wr16((r1 + 0xau), r3);
L_0035bff8:;
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035c128, 64)
extern "C" u32 __h18_lift_0035c128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c128");
extern "C" u32 __h18_lift_0035c128(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x9u; }
    if (Z || (N != V)) { _cfg_wr8((r2 + 0x8u), r1); }
    if (Z || (N != V)) { goto L_0035c154; }
    r12 = 0x0u;
    _cfg_wr8((r2 + 0x8u), r12);
    r1 = _cfg_rd32(r1);
    r3 = 0x28u;
    _cfg_wr16((r1 + 0xau), r3);
L_0035c154:;
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035c168, 64)
extern "C" u32 __h18_lift_0035c168(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c168");
extern "C" u32 __h18_lift_0035c168(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0xau; }
    if (Z || (N != V)) { _cfg_wr8((r2 + 0x8u), r1); }
    if (Z || (N != V)) { goto L_0035c194; }
    r12 = 0x0u;
    _cfg_wr8((r2 + 0x8u), r12);
    r1 = _cfg_rd32(r1);
    r3 = 0x29u;
    _cfg_wr16((r1 + 0xau), r3);
L_0035c194:;
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360394, 64)
extern "C" u32 __h18_lift_00360394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360394");
extern "C" u32 __h18_lift_00360394(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = (r0) + (0x4u);
    r0 = _cfg_rd32((r0 + 0x4u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003603b8; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r5, r6);
L_003603b8:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003603cc; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r6);
L_003603cc:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003715e4, 64)
extern "C" u32 __h18_lift_003715e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003715e4");
extern "C" u32 __h18_lift_003715e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = r1;
    r1 = _cfg_rd32(r2);
    r4 = r2;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r4); }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r2 = _cfg_rd32(r5);
    r0 = r5;
    r1 = r4;
    r2 = _cfg_rd32((r2 + 0xcu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002b7af0, 68)
extern "C" u32 __h18_lift_002b7af0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7af0");
extern "C" u32 __h18_lift_002b7af0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (!C || Z) { goto L_002b7b30; }
    r3 = (((r2 << 29u)) >= 32u ? 0u : ((r3) << (((r2 << 29u)) & 31u))); _cfg_logic_f(r3, N, Z);
    r0 = (r0) - (0x4u);
    r1 = (r1) - (0x4u);
    if (!N) { goto L_002b7b10; }
    r3 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    _cfg_wr32((r1 + 0x4u), r3);
    r1 = (r1 + 0x4u);
L_002b7b10:;
    r2 = (((r2 >> 3u)) >= 32u ? 0u : ((r2) >> (((r2 >> 3u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002b7b30; }
L_002b7b18:;
    r3 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r1 + 0x4u), r3);
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    _cfg_wr32((r1 + 0x8u), r3);
    r1 = (r1 + 0x8u);
    if (!Z) { goto L_002b7b18; }
L_002b7b30:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00361bac, 68)
extern "C" u32 __h18_lift_00361bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00361bac");
extern "C" u32 __h18_lift_00361bac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    if (Z) { goto L_00361be4; }
    r3 = _cfg_rd32((r0 + 0x4u));
    r2 = 0x0u;
    r1 = (r1) + (r3);
    r3 = _cfg_rd32(r0);
    r4 = _cfg_sub_f(r3, r1, N, Z, C, V);
    { u32 _sa = (r2), _sb = (r2), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r12 = static_cast<u32>(_sw); N = (r12 >> 31) != 0; Z = (r12 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r12)) >> 31) != 0); }
    if (N != V) { r1 = r3; }
    if (N != V) { goto L_00361be0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
L_00361be0:;
    _cfg_wr32((r0 + 0x4u), r1);
L_00361be4:;
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015f714, 52)
extern "C" u32 __h18_lift_0015f714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015f714");
extern "C" u32 __h18_lift_0015f714(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r3 = (r1) & ~(0x1u); _cfg_logic_f(r3, N, Z);
    if (!Z) { r1 = (r1) + (0x1u); }
    r3 = (r1 << 2u);
    sp = (sp) - (r3);
    r1 = sp;
    _cfg_wr32((sp - 0x4u), r3);
    sp = (sp - 0x4u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 4u;
    sp = (sp) + (r3);
    sp += 4u;
    return r0;
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    return r0;
    return r0;
}
