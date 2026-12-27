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


// DECOMP_FUNC(0x002b93f0, 24)
extern "C" u32 __h18_lift_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0");
extern "C" u32 __h18_lift_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b9404; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x2cu));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002b9404:;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x001382cc, 32)
extern "C" u32 __h18_lift_001382cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001382cc");
extern "C" u32 __h18_lift_001382cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r0);
    sp = (sp - 0x4u);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x2d" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x2du, r0, r1, r2, r3);
#endif

    r2 = _cfg_rd32(sp);
    _cfg_wr32(r2, r1);
    sp = (sp) + (0x4u);
    return r0;
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0xa" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0xau, r0, r1, r2, r3);
#endif

    return r0;
    return r0;
}

// DECOMP_FUNC(0x00100c90, 40)
extern "C" s32 crt_func_00100c90(const u16* s1, const u16* s2, u32 n) {
    while (n != 0u) {
        u16 c1 = *s1;
        if (c1 == 0u || c1 != *s2) {
            return static_cast<s32>(c1) - static_cast<s32>(*s2);
        }
        ++s1;
        ++s2;
        --n;
    }
    return 0;
}

// DECOMP_FUNC(0x00240618, 56)
extern "C" u32 func_00240618(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
L_0024061c:;
    r2 = (r0) + ((r1 << 2u));
    r3 = _cfg_rd32((r2 + 0xc8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r2 = _cfg_rd32((r2 + 0xccu)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0024063c; }
    r0 = 0x0u;
    return r0;
L_0024063c:;
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r1, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0024061c; }
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026b9ec, 64)
extern "C" u32 ui_func_0026b9ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (Z) { goto L_0026ba14; }
L_0026b9f8:;
    r3 = (r0) + ((r2 << 1u));
    r12 = _cfg_rd16((r3 + 0x34u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd16((r3 + 0x36u)); }
    if (!Z) { (void)_cfg_sub_f(r3, r1, N, Z, C, V); }
    if (!Z) { goto L_0026ba18; }
    r0 = 0x1u;
L_0026ba14:;
    return r0;
L_0026ba18:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0026b9f8; }
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00339310, 64)
extern "C" u32 func_00339310(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r1 + 0x50u)); }
    if (N != V) { r0 = (r0) | (0x200u); }
    if (N != V) { goto L_00339330; }
    (void)_cfg_sub_f(r2, 0x36u, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r1 + 0x50u)); }
    if (N != V) { r0 = (r0) | (0x400u); }
    if (N == V) { goto L_00339338; }
L_00339330:;
    _cfg_wr32((r1 + 0x50u), r0);
L_00339334:;
    return r0;
L_00339338:;
    (void)_cfg_sub_f(r2, 0x37u, N, Z, C, V);
    if (N == V) { goto L_00339334; }
    r0 = _cfg_rd32((r1 + 0x50u));
    r0 = (r0) | (0x800u);
    _cfg_wr32((r1 + 0x50u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00339444, 68)
extern "C" u32 ui_func_00339444(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = 0x0u;
L_0033944c:;
    r3 = (r2) + ((r0 << 2u));
    r3 = (r3) + (0x2000u);
    r3 = _cfg_rd32((r3 + 0x134u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00339474; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2au, N, Z, C, V);
    if (N != V) { goto L_0033944c; }
    r0 = 0x0u;
    return r0;
L_00339474:;
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0x2000u);
    _cfg_wr32((r0 + 0x134u), r1);
    r0 = r1;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00249b0c, 72)
extern "C" u32 battle_func_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x1fc0u);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
L_00249b18:;
    r2 = (r1) + ((r1 << 4u));
    r2 = (r2) + ((r1 << 6u));
    r2 = _cfg_rd32((r0 + (r2 << 3u)));
    _cfg_logic_f((r2) & (0x20u), N, Z);
    if (!Z) { _cfg_logic_f((r2) & (0x1u), N, Z); }
    if (Z) { goto L_00249b40; }
    r2 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 6u));
    r0 = (r0) + ((r1 << 3u));
    return r0;
L_00249b40:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00249b18; }
    r0 = 0x0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002b931c, 72)
extern "C" u32 __h18_lift_002b931c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b931c");
extern "C" u32 __h18_lift_002b931c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x37cu));
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((r0 + 0x380u)); }
    if (Z || (N != V)) { goto L_002b935c; }
L_002b9330:;
    r12 = (r2) + ((r2 << 4u));
    r12 = (r0) + ((r12 << 1u));
    r12 = _cfg_rd16(r12);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_002b9350; }
    r1 = (r2) + ((r2 << 4u));
    r0 = (r0) + ((r1 << 1u));
    return r0;
L_002b9350:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b9330; }
L_002b935c:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00368540, 72)
extern "C" u32 __h18_lift_00368540(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00368540");
extern "C" u32 __h18_lift_00368540(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368584; }
    r1 = (r1) + (0x164u);
    { u32 _b = r1;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_00368584; }
L_00368564:;
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_00368564; }
L_00368584:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039f1f0, 72)
extern "C" u32 __h18_lift_0039f1f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039f1f0");
extern "C" u32 __h18_lift_0039f1f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = (r0) + ((r1 << 3u));
    r2 = _cfg_rd32((r1 + 0xb14u));
    r1 = _cfg_rd32((r1 + 0xb18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0039f218; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0039f234; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039f234; }
L_0039f218:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    if (Z) { goto L_0039f22c; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + r2));
L_0039f22c:;
    /* nop/hint */
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0039f234:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014be3c, 76)
extern "C" u32 __h18_lift_0014be3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014be3c");
extern "C" u32 __h18_lift_0014be3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r1 = r0; }
    if (N != V) { goto L_0014be5c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
L_0014be5c:;
    _cfg_wr32((r4 + 0x24u), r1);
L_0014be60:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014be84; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r0 - 0xe4u));
    r0 = (r0 - 0xe4u);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_0014be60;
L_0014be84:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00256418, 76)
extern "C" u32 __h18_lift_00256418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256418");
extern "C" u32 __h18_lift_00256418(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0025645c; }
    (void)_cfg_sub_f(r1, 0x6du, N, Z, C, V);
    if (N == V) { goto L_0025645c; }
    r0 = (r0) + (0x1fc0u);
    r3 = (r1) + ((r1 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r3) + ((r1 << 6u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    r1 = (r1) & (0x1u);
    if (Z) { goto L_00256454; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00256460; }
    goto L_0025645c;
L_00256454:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00256460; }
L_0025645c:;
    r0 = 0x0u;
L_00256460:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00376c3c, 76)
extern "C" u32 __h18_lift_00376c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376c3c");
extern "C" u32 __h18_lift_00376c3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00376c78; }
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00376c80; }
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = _cfg_sub_f(r0, 0xe4u, N, Z, C, V);
    if (Z) { goto L_00376c7c; }
    r2 = _cfg_rd8((r0 + 0x98u));
    r0 = _cfg_rd32((r0 + 0x50u));
    r0 = (r0) + (r2);
    { s32 _sv = static_cast<s32>(r0); r0 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00376c80; }
L_00376c78:;
    r0 = 0x0u;
L_00376c7c:;
    return r0;
L_00376c80:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013a5dc, 80)
extern "C" u32 __h18_lift_0013a5dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013a5dc");
extern "C" u32 __h18_lift_0013a5dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0) + (0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r0) + (r2);
    if (N != V) { goto L_0013a624; }
    r2 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!C || Z) { goto L_0013a624; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x1cu));
    r0 = (r0) + (r1);
    r0 = _cfg_add_f(r0, 0x14u, N, Z, C, V);
    if (Z) { goto L_0013a624; }
    r1 = _cfg_rd16((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x300u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0xcu)); }
    if (Z) { r0 = (r0) + (r1); }
    if (Z) { goto L_0013a628; }
L_0013a624:;
    r0 = 0x0u;
L_0013a628:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002872b0, 80)
extern "C" u32 __h18_lift_002872b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002872b0");
extern "C" u32 __h18_lift_002872b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002872fc; }
    s[1] = _cfg_rd32((r4 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32((r4 + 0x50u));
    s[2] = s[1];
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[2]; }
    s[2] = s[0];
    s[0] = _cfg_rd32((r4 + 0x44u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x58u), r0);
L_002872fc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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
// DECOMP_FUNC(0x0035b2d4, 80)
extern "C" u32 __h18_lift_0035b2d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b2d4");
extern "C" u32 __h18_lift_0035b2d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0035b2fc; }
    r12 = 0x0u;
    _cfg_wr8((r2 + 0x8u), r12);
    r1 = _cfg_rd32(r1);
    r3 = 0x24u;
    _cfg_wr16((r1 + 0xau), r3);
    goto L_0035b310;
L_0035b2fc:;
    r12 = 0x11u;
    _cfg_wr8((r2 + 0x8u), r12);
    r1 = _cfg_rd32(r1);
    r3 = 0x1u;
    _cfg_wr8((r1 + 0xau), r3);
L_0035b310:;
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bef88, 84)
extern "C" u32 __h18_lift_002bef88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bef88");
extern "C" u32 __h18_lift_002bef88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + ((r1 << 5u));
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x1ecu);
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = (r0) - (0x1u);
    r5 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32(r4, r0);
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd8((r4 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r5, r0, N, Z, C, V); }
    if (Z) { goto L_002befd4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_002befd4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00362a44, 84)
extern "C" u32 __h18_lift_00362a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00362a44");
extern "C" u32 __h18_lift_00362a44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32(r1);
    r4 = r1;
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x30u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r5) + (0x10u);
    r6 = r4;
    { u32 _a = (r0 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    goto L_00362a88;
L_00362a74:;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
L_00362a88:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { goto L_00362a74; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003647cc, 84)
extern "C" u32 __h18_lift_003647cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003647cc");
extern "C" u32 __h18_lift_003647cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32(r1);
    r4 = r1;
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x44u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r5) + (0x10u);
    r6 = r4;
    { u32 _a = (r0 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    goto L_00364810;
L_003647fc:;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
L_00364810:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { goto L_003647fc; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003677d0, 84)
extern "C" u32 __h18_lift_003677d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003677d0");
extern "C" u32 __h18_lift_003677d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32(r1);
    r4 = r1;
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x14u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r5) + (0x10u);
    r6 = r4;
    { u32 _a = (r0 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    goto L_00367814;
L_00367800:;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
L_00367814:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { goto L_00367800; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036e644, 84)
extern "C" u32 __h18_lift_0036e644(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036e644");
extern "C" u32 __h18_lift_0036e644(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32(r1);
    r4 = r1;
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r5) + (0x10u);
    r6 = r4;
    { u32 _a = (r0 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    goto L_0036e688;
L_0036e674:;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
L_0036e688:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { goto L_0036e674; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00372a74, 84)
extern "C" u32 __h18_lift_00372a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00372a74");
extern "C" u32 __h18_lift_00372a74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32(r1);
    r4 = r1;
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r5) + (0x10u);
    r6 = r4;
    { u32 _a = (r0 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    goto L_00372ab8;
L_00372aa4:;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
L_00372ab8:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { goto L_00372aa4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022e490, 88)
extern "C" u32 __h18_lift_0022e490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022e490");
extern "C" u32 __h18_lift_0022e490(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r0) + (0xa000u);
    r12 = 0xffu;
    r1 = 0x0u;
    _cfg_wr8((r2 + 0x4u), r12);
    r3 = 0x500u;
    _cfg_wr16(r0, r1);
    _cfg_wr16((r2 + 0x6u), r3);
    r3 = r1;
L_0022e4b0:;
    r2 = (r0) + ((r3 << 5u));
    r3 = (r3) + (0x1u);
    _cfg_wr16((r2 + 0x4u), r1);
    _cfg_wr8((r2 + 0x6u), r1);
    _cfg_wr8((r2 + 0x10u), r1);
    _cfg_wr8((r2 + 0x7u), r1);
    _cfg_wr8((r2 + 0x8u), r1);
    _cfg_wr16((r2 + 0xau), r1);
    _cfg_wr16((r2 + 0x12u), r1);
    _cfg_wr16((r2 + 0x16u), r1);
    (void)_cfg_sub_f(r3, 0x500u, N, Z, C, V);
    _cfg_wr32((r2 + 0x20u), r1);
    if (N != V) { goto L_0022e4b0; }
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00362310, 88)
extern "C" u32 func_00362310(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x18u));
    r1 = _cfg_rd32((r5 + 0x14u));
    r4 = 0x0u;
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r4, _cfg_asr32(r0, 2u), N, Z, C, V);
    if (N == V) { goto L_00362364; }
L_00362330:;
    r0 = _cfg_rd32((r5 + 0x14u));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036234c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x14u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0036234c:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = _cfg_rd32((r5 + 0x14u));
    r4 = (r4) + (0x1u);
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r4, _cfg_asr32(r0, 2u), N, Z, C, V);
    if (N != V) { goto L_00362330; }
L_00362364:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a8534, 88)
extern "C" u32 __h18_lift_003a8534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a8534");
extern "C" u32 __h18_lift_003a8534(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x14u));
    r1 = (r0) + ((r1 << 3u));
    r2 = (r1) + (0xa400u);
    r2 = (r2) + (0x228u);
    r1 = (r1) + (0xa400u);
    r1 = (r1) + (0x22cu);
    r2 = _cfg_rd32(r2);
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a856c; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003a8588; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a8588; }
L_003a856c:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    if (Z) { goto L_003a8580; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + r2));
L_003a8580:;
    /* nop/hint */
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003a8588:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003abfc8, 88)
extern "C" u32 __h18_lift_003abfc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003abfc8");
extern "C" u32 __h18_lift_003abfc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x14u));
    r1 = (r0) + ((r1 << 3u));
    r2 = (r1) + (0xa000u);
    r2 = (r2) + (0x620u);
    r1 = (r1) + (0xa400u);
    r1 = (r1) + (0x224u);
    r2 = _cfg_rd32(r2);
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ac000; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003ac01c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ac01c; }
L_003ac000:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    if (Z) { goto L_003ac014; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + r2));
L_003ac014:;
    /* nop/hint */
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003ac01c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022c238, 92)
extern "C" u32 __h18_lift_0022c238(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c238");
extern "C" u32 __h18_lift_0022c238(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_0022c274; }
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022c28c; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_0022c28c;
L_0022c274:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r4 + 0x8u), r5);
    _cfg_wr32((r4 + 0xcu), r5);
L_0022c28c:;
    _cfg_wr32((r4 + 0x4u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034cbec, 92)
extern "C" u32 func_0034cbec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0034cc40; }
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = r0;
    r0 = 0x1u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034cc20; }
    s[0] = _cfg_rd32((r2 + 0x38u));
    s[1] = _cfg_rd32((r2 + 0x48u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { r0 = 0x0u; }
L_0034cc20:;
    r1 = _cfg_rd32((r1 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034cc44; }
    s[0] = _cfg_rd32((r1 + 0x38u));
    s[1] = _cfg_rd32((r1 + 0x48u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0034cc44; }
L_0034cc40:;
    r0 = 0x0u;
L_0034cc44:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00229888, 96)
extern "C" u32 __h18_lift_00229888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229888");
extern "C" u32 __h18_lift_00229888(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r2) + ((r2 << 2u));
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r0 = (r1) + ((r0 << 1u));
    r0 = (r0) + (0x900u);
    { u32 _b = sp;
    r4 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r1 = _cfg_rd16((r0 + 0xd0u));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z && (N == V)) { r3 = r1; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N == V) { r2 = (r3) + (r4); }
    if (N == V) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (!Z && (N == V)) { _cfg_wr16((r0 + 0xd0u), r2); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002298e0; }
    r2 = _cfg_rd16((r0 + 0xd2u));
    r1 = (r3) + (r12);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { _cfg_wr16((r0 + 0xd2u), r1); }
    r1 = _cfg_rd16((r0 + 0xd0u));
    r2 = _cfg_rd16((r0 + 0xd2u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!C) { _cfg_wr16((r0 + 0xd2u), r1); }
L_002298e0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d569c, 96)
extern "C" u32 __h18_lift_002d569c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d569c");
extern "C" u32 __h18_lift_002d569c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002d56f4; }
    r0 = _cfg_rd32((r0 + 0x2cu));
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x148u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d56f4; }
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x14cu));
    r3 = _cfg_rd32((r2 + 0x28u));
    r2 = _cfg_rd32((r2 + 0x1cu));
    r0 = r1 + (r0 * r3);
    r0 = _cfg_rd32((r2 + (r0 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d56f4; }
    s[0] = _cfg_rd32((r0 + 0x38u));
    s[1] = _cfg_rd32((r0 + 0x48u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { r0 = 0x0u; }
    if (C && !Z) { goto L_002d56f8; }
L_002d56f4:;
    r0 = 0x1u;
L_002d56f8:;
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

// DECOMP_FUNC(0x00375cc8, 96)
extern "C" u32 __h18_lift_00375cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00375cc8");
extern "C" u32 __h18_lift_00375cc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00375d24; }
    r0 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((r5 + 0x1cu));
    r4 = 0x0u;
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r4, _cfg_asr32(r0, 2u), N, Z, C, V);
    if (N == V) { goto L_00375d24; }
L_00375cf0:;
    r0 = _cfg_rd32((r5 + 0x1cu));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00375d0c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x14u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00375d0c:;
    r0 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((r5 + 0x1cu));
    r4 = (r4) + (0x1u);
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r4, _cfg_asr32(r0, 2u), N, Z, C, V);
    if (N != V) { goto L_00375cf0; }
L_00375d24:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002b01a0, 100)
extern "C" u32 __h18_lift_002b01a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b01a0");
extern "C" u32 __h18_lift_002b01a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 20u, lr);
    r4 = 0x0u;
    r5 = r0;
    r8 = r4;
L_002b01b0:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_002b01f4; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((r6 + 0x18u), r8);
    if (!Z) { goto L_002b01e8; }
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r5 + 0x14u), r1);
L_002b01e8:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r5 + 0x10u), r1);
L_002b01f4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_002b01b0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00150e38, 104)
extern "C" u32 __h18_lift_00150e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00150e38");
extern "C" u32 __h18_lift_00150e38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0xcu));
    r1 = 0x0u;
    r3 = r1;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00150e84; }
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00150e84; }
L_00150e5c:;
    r12 = _cfg_rd32((r0 + 0x8u));
    r2 = r3;
    _cfg_wr32((r12 + (r1 << 2u)), r3);
    r12 = _cfg_rd8((r0 + 0xcu));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { r2 = _cfg_rd32(r2); }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_00150e5c; }
L_00150e84:;
    return r0;
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr8((r0 + 0xcu), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00154d90, 108)
extern "C" u32 __h18_lift_00154d90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00154d90");
extern "C" u32 __h18_lift_00154d90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x16u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00154df8; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x1cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00154df8; }
    r0 = _cfg_rd8((r0 + 0x11u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_00154df8; }
    r3 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00154dec; }
    r2 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00154dec:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x16u), r0);
    _cfg_wr8((r4 + 0x15u), r0);
L_00154df8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022c1cc, 108)
extern "C" u32 __h18_lift_0022c1cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c1cc");
extern "C" u32 __h18_lift_0022c1cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_0022c214; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022c22c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_0022c22c;
L_0022c214:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r4 + 0x8u), r5);
    _cfg_wr32((r4 + 0xcu), r5);
L_0022c22c:;
    r0 = r4;
    _cfg_wr32((r4 + 0x4u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6b80, 108)
extern "C" u32 __h18_lift_003e6b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6b80");
extern "C" u32 __h18_lift_003e6b80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = _cfg_rd16((r0 + 0x10u));
    r3 = (r0) + (0x14u);
    r5 = r0;
    r0 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r2 = 0x5000u;
    r1 = r0;
    if (Z || (N != V)) { goto L_003e6bd0; }
L_003e6ba4:;
    r4 = (r1) + ((r1 << 1u));
    r4 = (r3) + ((r4 << 2u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { goto L_003e6bd8; }
    r1 = (r1) + ((r1 << 1u));
    r1 = _cfg_add_f(r3, (r1 << 2u), N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = (r1) + (r5); }
    if (Z) { goto L_003e6bd0; }
L_003e6bd0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_003e6bd8:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003e6ba4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b539c, 112)
extern "C" u32 __h18_lift_002b539c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b539c");
extern "C" u32 __h18_lift_002b539c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = (r4) + (0x4u);
    r0 = _cfg_rd32((r0 + 0x8u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x1u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r2 = (r2) - (r1);
    if (C && !Z) { r0 = (((r2 << 27u)) >= 32u ? 0u : ((r0) << (((r2 << 27u)) & 31u))); }
    r2 = (r3) + (_cfg_asr32(r2, 4u));
    if (C && !Z) { r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); }
    if (!C || Z) { r0 = 0x0u; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_002b53e4; }
L_002b53d8:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b53d8; }
L_002b53e4:;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002b5404; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002b5404:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e10ac, 112)
extern "C" u32 func_003e10ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r6 = r1;
    r0 = _cfg_rd32((r0 + 0x18u));
    r1 = _cfg_rd32((r5 + 0x14u));
    r4 = 0x0u;
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r4, _cfg_asr32(r0, 2u), N, Z, C, V);
    if (N == V) { goto L_003e1114; }
L_003e10d0:;
    r0 = _cfg_rd32((r1 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e10fc; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x1cu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e10fc; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003e10fc:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = _cfg_rd32((r5 + 0x14u));
    r4 = (r4) + (0x1u);
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r4, _cfg_asr32(r0, 2u), N, Z, C, V);
    if (N != V) { goto L_003e10d0; }
L_003e1114:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014cf30, 116)
extern "C" u32 __h18_lift_0014cf30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014cf30");
extern "C" u32 __h18_lift_0014cf30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x258u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x14u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014cf60; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x80000000u), N, Z);
    if (!Z) { r4 = r0; }
    if (!Z) { goto L_0014cf64; }
L_0014cf60:;
    r4 = 0x0u;
L_0014cf64:;
    r0 = _cfg_rd32((r5 + 0x258u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x14u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014cf88; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x40000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_0014cf88:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0x8u); }
    if (!Z) { goto L_0014cfa0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x8u); }
    if (Z) { r0 = 0x8u; }
L_0014cfa0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0033a1dc, 116)
extern "C" u32 __h18_lift_0033a1dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033a1dc");
extern "C" u32 __h18_lift_0033a1dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r0) + (0x1c00u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r1 = 0x43u;
    r12 = 0x0u;
    r2 = (r2) + (0x298u);
    r4 = (r0) + (0x4000u);
L_0033a1f4:;
    r0 = _cfg_rd32(r2);
    r3 = (r1) + ((r1 << 2u));
    r3 = (r3) + ((r1 << 6u));
    r0 = (r0) + ((r3 << 2u));
    r3 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r3) & (0x8000u), N, Z); }
    if (Z) { goto L_0033a23c; }
    r3 = _cfg_rd32((r0 + 0x54u));
    _cfg_logic_f((r3) & (0x8u), N, Z);
    if (Z) { goto L_0033a23c; }
    r3 = (r3) & ~(0x8u);
    _cfg_wr32((r0 + 0x54u), r3);
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x39cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr16((r0 + 0x5au), r12);
L_0033a23c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0033a1f4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x00282b94, 120)
extern "C" u32 __h18_lift_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94");
extern "C" u32 __h18_lift_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r2 = (r2) + (0x1fc0u);
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r0 = 0x0u;
    r6 = _cfg_rd32(r2);
    r12 = r0;
    r4 = 0x8u;
L_00282bb0:;
    r3 = (r12) + ((r12 << 4u));
    r3 = (r3) + ((r12 << 6u));
    r2 = 0x0u;
    r3 = (r6) + ((r3 << 3u));
L_00282bc0:;
    r5 = (r4) + ((r2 << 1u));
    r5 = _cfg_rd16s((r3 + r5));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00282bf8; }
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z) { goto L_00282bec; }
    r0 = (r12) + ((r12 << 4u));
    r0 = (r0) + ((r12 << 6u));
    r0 = (r6) + ((r0 << 3u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_00282bec:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x32u, N, Z, C, V);
    if (N != V) { goto L_00282bc0; }
L_00282bf8:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00282bb0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002892c0, 124)
static inline bool camp_less_signed_u32(u32 left, u32 right) {
    return static_cast<s32>(left) < static_cast<s32>(right);
}

extern "C" u32 camp_func_002892c0(void* object, u32 index) {
    auto words = static_cast<u32*>(object);
    auto writes = static_cast<volatile u32*>(object);
    const u32 count = words[7];
    if (count == 0) {
        writes[9] = 0;
        writes[8] = 0;
        return 1;
    }

    if (!camp_less_signed_u32(0, index)) {
        index = 0;
    } else if (camp_less_signed_u32(count, index)) {
        index = count - 1u;
    }

    const u32 delta = index - words[8];
    if (camp_less_signed_u32(delta, 0)) {
        writes[8] = index;
        writes[9] = 0;
    } else {
        u32 visible = words[4];
        writes[9] = delta;
        if (camp_less_signed_u32(count, visible)) {
            visible = count;
        }
        const u32 limit = count - visible;
        if (camp_less_signed_u32(limit, delta)) {
            writes[9] = limit;
            writes[8] = index - limit;
        }
    }
    return 1;
}

// DECOMP_FUNC(0x0012aa74, 128)
extern "C" u32 ui_func_0012aa74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_0012aae8; }
    r1 = _cfg_rd16((r0 + 0x4u));
    r12 = (r1) - (0xfe00u);
    r12 = _cfg_sub_f(r12, 0xffu, N, Z, C, V);
    if (!Z) { goto L_0012aae8; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r12 = (((r2 >> 24u)) >= 32u ? 0u : ((r12) >> (((r2 >> 24u)) & 31u)));
    (void)_cfg_sub_f(r12, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0012aae8; }
    r12 = (((r2 << 8u)) >= 32u ? 0u : ((r12) << (((r2 << 8u)) & 31u)));
    r4 = (((r1 << 8u)) >= 32u ? 0u : ((r4) << (((r1 << 8u)) & 31u)));
    r12 = (((r12 >> 24u)) >= 32u ? 0u : ((r12) >> (((r12 >> 24u)) & 31u)));
    r4 = (((r4 >> 24u)) >= 32u ? 0u : ((r4) >> (((r4 >> 24u)) & 31u)));
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!C) { goto L_0012aae8; }
    r2 = (((r2 << 24u)) >= 32u ? 0u : ((r2) << (((r2 << 24u)) & 31u)));
    (void)_cfg_sub_f(r2, (r1 << 24u), N, Z, C, V);
    if (C && !Z) { goto L_0012aae8; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = 0x14u;
    r2 = (r2) + ((r3 << 3u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { r0 = _cfg_rd16((r0 + 0x10u)); }
    if (C) { (void)_cfg_sub_f(r0, r3, N, Z, C, V); }
    if (C) { r0 = 0x1u; }
    if (C) { goto L_0012aaec; }
L_0012aae8:;
    r0 = 0x0u;
L_0012aaec:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029d080, 128)
extern "C" u32 __h18_lift_0029d080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d080");
extern "C" u32 __h18_lift_0029d080(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r3 = 0x0u; }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    if (Z || (N != V)) { goto L_0029d0bc; }
    r3 = (r1) & (0x1u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r12 = 0x0u;
    if (Z || (N != V)) { goto L_0029d0bc; }
L_0029d0a0:;
    r4 = (r0) + ((r12 << 1u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (Z) { goto L_0029d0dc; }
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0029d0a0; }
L_0029d0bc:;
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N == V) { goto L_0029d0f4; }
L_0029d0c4:;
    r12 = (r0) + ((r3 << 1u));
    r4 = _cfg_rd16(r12);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd16((r12 + 0x2u)); }
    if (!Z) { (void)_cfg_sub_f(r12, r2, N, Z, C, V); }
    if (!Z) { goto L_0029d0e8; }
L_0029d0dc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x1u;
    return r0;
L_0029d0e8:;
    r3 = (r3) + (0x2u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0029d0c4; }
L_0029d0f4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003fbde0, 132)
extern "C" u32 __h18_lift_003fbde0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fbde0");
extern "C" u32 __h18_lift_003fbde0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r4 = (r1) + (0x14u);
    r0 = _cfg_rd32((r1 + 0x1cu));
    r5 = r1;
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_003fbe30; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fbe48; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_003fbe48;
L_003fbe30:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r4 + 0x8u), r7);
    _cfg_wr32((r4 + 0xcu), r7);
L_003fbe48:;
    _cfg_wr32((r4 + 0x4u), r7);
    r0 = _cfg_rd32((r6 + 0x24u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00397008, 136)
extern "C" u32 __h18_lift_00397008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00397008");
extern "C" u32 __h18_lift_00397008(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { r4 = 0x0u; }
    if (Z) { r8 = r4; }
    if (!Z) { goto L_0039708c; }
L_00397024:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00397080; }
    r1 = _cfg_rd8((r0 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { r7 = _cfg_rd32((r0 + 0x4u)); }
    r1 = _cfg_rd32(r0);
    if (Z) { goto L_00397054; }
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_00397080;
L_00397054:;
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((r6 + 0x18u), r8);
    if (!Z) { goto L_00397074; }
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r5 + 0x14u), r1);
L_00397074:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r5 + 0x10u), r1);
L_00397080:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00397024; }
L_0039708c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e608c, 144)
extern "C" u32 __h18_lift_003e608c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e608c");
extern "C" u32 __h18_lift_003e608c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003e610c; }
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    r2 = 0x20u;
    r0 = _cfg_rd32((r0 + 0x188u));
    if (!C) { switch (r1) { case 0u: goto L_003e610c; case 1u: goto L_003e60c8; case 2u: goto L_003e60d8; case 3u: goto L_003e60e4; case 4u: goto L_003e60f0; case 5u: goto L_003e6100; default: break; } }
    goto L_003e610c;
L_003e60c8:;
    r1 = 0x4u;
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e6114; }
    goto L_003e610c;
L_003e60d8:;
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e6114; }
    goto L_003e610c;
L_003e60e4:;
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e6114; }
    goto L_003e610c;
L_003e60f0:;
    r1 = 0x800u;
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e6114; }
    goto L_003e610c;
L_003e6100:;
    r1 = 0x10u;
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e6114; }
L_003e610c:;
    r0 = 0x0u;
    return r0;
L_003e6114:;
    r0 = 0x1u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002d8c60, 152)
extern "C" u32 __h18_lift_002d8c60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d8c60");
extern "C" u32 __h18_lift_002d8c60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_002d8cbc; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_002d8cd8; }
    goto L_002d8cec;
L_002d8cbc:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { goto L_002d8cec; }
    r1 = _cfg_rd16((r0 + 0x8u));
    r0 = (r0) + (r1);
    r0 = (r0) + (0xcu);
L_002d8cd0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_002d8cd8:;
    r3 = _cfg_rd16((r0 + 0x8u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (r3);
    if (N == V) { r0 = (r0) + (0xcu); }
    if (N == V) { goto L_002d8cd0; }
L_002d8cec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036f11c, 156)
extern "C" u32 __h18_lift_0036f11c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0036f11c");
extern "C" u32 __h18_lift_0036f11c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r7 = 0x0u;
    r0 = _cfg_rd32(r0);
    { u32 _a = (r0 + 0x38u); u32 _wb = (r0 + 0x38u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    r1 = _cfg_rd32(r4);
    r5 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036f1b4; }
    { u32 _a = (r1 + 0x38u); u32 _wb = (r1 + 0x38u); r0 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0) + (r1); }
    if (Z) { r6 = r7; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036f19c; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r0 = (r6) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_add_f(r1, r0, N, Z, C, V); }
    if (!Z) { r0 = r5; }
    if (Z) { goto L_0036f188; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036f188:;
    r1 = _cfg_rd32(r5);
    r0 = r5;
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036f19c:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32(r4, r7);
L_0036f1b4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00149a44, 164)
extern "C" u32 __h18_lift_00149a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00149a44");
extern "C" u32 __h18_lift_00149a44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = 0x0u;
    r4 = (~(0x0u));
    _cfg_wr32(r0, r3);
    r12 = 0x1u;
    _cfg_wr32((r0 + 0x9cu), r4);
    _cfg_wr8((r0 + 0xa9u), r12);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr8((r0 + 0xabu), r12);
    r2 = _cfg_rd32((r0 + 0xa4u));
    r1 = r3;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00149a94; }
L_00149a78:;
    r5 = _cfg_rd32((r0 + 0x24u));
    r2 = r1;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r5 + (r2 << 2u)), r3);
    r2 = _cfg_rd32((r0 + 0xa4u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00149a78; }
L_00149a94:;
    _cfg_wr32((r0 + 0xa4u), r3);
    _cfg_wr8((r0 + 0xa8u), r12);
    r2 = _cfg_rd32((r0 + 0xa0u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00149ac8; }
L_00149aac:;
    r5 = _cfg_rd32((r0 + 0xcu));
    r2 = r1;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r5 + (r2 << 2u)), r3);
    r2 = _cfg_rd32((r0 + 0xa0u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00149aac; }
L_00149ac8:;
    _cfg_wr32((r0 + 0xa0u), r3);
    _cfg_wr8((r0 + 0xaau), r12);
    _cfg_wr32((r0 + 0x60u), r3);
    _cfg_wr8((r0 + 0xacu), r12);
    _cfg_wr32((r0 + 0x64u), r3);
    r0 = (r0 + 0x64u);
    _cfg_wr32((r0 + 0x14u), r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f8e04, 168)
extern "C" u32 __h18_lift_003f8e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8e04");
extern "C" u32 __h18_lift_003f8e04(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = (r0) + (0x8u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f8ea4; }
    r2 = _cfg_rd16(r1);
    s[1] = s[0];
    r0 = (r1) + ((r2 << 3u));
    s[2] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f8ea4; }
    r0 = (r2) - (0x1u);
    s[1] = r0;
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = s[1];
    r0 = (r1) + ((r0 << 3u));
    r0 = (r0) + (0x8u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003f8e8c; }
L_003f8e74:;
    r0 = (r0) - (0x8u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f8e74; }
    goto L_003f8ea4;
L_003f8e8c:;
    r0 = (r0) + (0x8u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f8e8c; }
    r0 = (r0) - (0x8u);
L_003f8ea4:;
    r0 = _cfg_rd32((r0 + 0x4u));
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

// DECOMP_FUNC(0x00349bb8, 172)
extern "C" u32 __h18_lift_00349bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00349bb8");
extern "C" u32 __h18_lift_00349bb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32(r0);
    r2 = (r1) - (0x6700u);
    r2 = _cfg_sub_f(r2, 0x52u, N, Z, C, V);
    if (Z) { r2 = 0x4u; }
    if (Z) { goto L_00349bf0; }
    r2 = (r1) - (0x6400u);
    r2 = _cfg_sub_f(r2, 0x354u, N, Z, C, V);
    if (Z) { r2 = 0x3u; }
    if (Z) { goto L_00349bf0; }
    r2 = (r1) - (0x6400u);
    r2 = _cfg_sub_f(r2, 0x358u, N, Z, C, V);
    if (Z) { r2 = 0x2u; }
    if (!Z) { r2 = 0x1u; }
L_00349bf0:;
    r1 = (r0) + (0x18u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) * (r3);
    r12 = (r1) * (r2);
    r1 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00349c58; }
L_00349c0c:;
    r3 = _cfg_rd32((r0 + 0x10u));
    r4 = (r1) + (0x3u);
    r7 = (r1) + (0x1u);
    r4 = (r4) + (r3);
    r3 = (r3) + (r1);
    r8 = _cfg_rd8(r4);
    r5 = _cfg_rd8(r3);
    r6 = (r1) + (0x2u);
    _cfg_wr8(r3, r8);
    _cfg_wr8(r4, r5);
    r4 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    r3 = (r4) + (r7);
    { u32 _a = (r4 + r6); u32 _wb = (r4 + r6); r6 = _cfg_rd8(_a); r4 = _wb; }
    r5 = _cfg_rd8(r3);
    _cfg_wr8(r3, r6);
    _cfg_wr8(r4, r5);
    if (!Z && (N == V)) { goto L_00349c0c; }
L_00349c58:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00368638, 176)
extern "C" u32 __h18_lift_00368638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00368638");
extern "C" u32 __h18_lift_00368638(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r2 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = 0x0u;
    if (!C || Z) { goto L_00368698; }
L_00368658:;
    r3 = _cfg_rd32(r0);
    r12 = _cfg_rd32(r1);
    r4 = (r0) + ((r2 << 2u));
    r3 = (r3) + (r12);
    _cfg_wr32((r4 + 0x8u), r3);
    r3 = _cfg_rd8((r3 + 0x6u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368684; }
    r3 = _cfg_rd32((r0 + 0x294u));
    r3 = (r3) + (0x1u);
    _cfg_wr32((r0 + 0x294u), r3);
L_00368684:;
    r3 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C && !Z) { goto L_00368658; }
L_00368698:;
    r3 = _cfg_rd32((r1 + 0x8u));
    r3 = (r3) + (r1);
    _cfg_wr32((r0 + 0x88u), r3);
    r3 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r0 + 0x8cu), r3);
    r2 = _cfg_rd32((r1 + 0x14u));
    r3 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = (r1) + (r3);
    if (!Z) { r3 = 0x0u; }
    _cfg_wr32((r0 + 0x290u), r2);
    if (Z) { goto L_003686e0; }
L_003686c8:;
    { u32 _a = r1; u32 _wb = (r1 + 0x8u); r12 = _cfg_rd32(_a); r1 = _wb; }
    r4 = (r0) + ((r3 << 2u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r3 = (r3) + (0x1u);
    _cfg_wr32((r4 + 0x90u), r12);
    if (!Z) { goto L_003686c8; }
L_003686e0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015c514, 180)
extern "C" u32 __h18_lift_0015c514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c514");
extern "C" u32 __h18_lift_0015c514(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) + (0xcu);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015c588; }
    r1 = (r1) + (0x7u);
    r1 = (r1) & ~(0x7u);
    r12 = 0x0u;
    r2 = _cfg_asr32(r1, 31u);
    r1 = (r1) + ((r2 >> 29u));
    r4 = _cfg_asr32(r1, 3u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015c588; }
L_0015c548:;
    r1 = (r0) + (r12);
    r3 = _cfg_rd8((r1 + 0x14u));
    (void)_cfg_sub_f(r3, 0xffu, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { r2 = 0x0u; }
    if (Z) { goto L_0015c57c; }
L_0015c560:;
    _cfg_logic_f((r3) & (r1), N, Z);
    if (Z) { goto L_0015c594; }
    r1 = (r1 << 25u);
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    r1 = (r1 >> 24u);
    if (N != V) { goto L_0015c560; }
L_0015c57c:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (N != V) { goto L_0015c548; }
L_0015c588:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return r0;
L_0015c594:;
    r3 = (r0) + (r12);
    r2 = (r2) + ((r12 << 3u));
    r12 = _cfg_rd8((r3 + 0x14u));
    r1 = (r1) | (r12);
    _cfg_wr8((r3 + 0x14u), r1);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0 + (r1 * r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e83c0, 180)
extern "C" u32 func_003e83c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x4u));
    r12 = _cfg_rd16(r0);
    r2 = r0;
    r2 = (r2) + (r3);
    (void)_cfg_sub_f(r12, 0x6000u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { r0 = _cfg_rd32((r2 + 0x4u)); }
    if (Z) { r0 = (r0) + (r2); }
    if (Z) { goto L_003e845c; }
    r3 = (r12) - (0x6000u);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_003e8410; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003e845c; }
    r0 = _cfg_rd8(r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { r3 = _cfg_rd8((r2 + 0x1u)); }
    if (!C || Z) { (void)_cfg_sub_f(r1, r3, N, Z, C, V); }
    if (C && !Z) { goto L_003e8458; }
    goto L_003e8460;
L_003e8410:;
    r12 = _cfg_rd32(r2);
    r0 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003e8458; }
L_003e8420:;
    r3 = (r2) + (r0);
    r3 = _cfg_rd8((r3 + 0x4u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C) { goto L_003e844c; }
    r1 = (r12) + (0x3u);
    r1 = (r1) & ~(0x3u);
    r0 = (r1) + ((r0 << 3u));
    r0 = (r0) + (0x4u);
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0x4u));
    goto L_003e846c;
L_003e844c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (!C) { goto L_003e8420; }
L_003e8458:;
    r0 = 0x0u;
L_003e845c:;
    return r0;
L_003e8460:;
    r0 = (r1) - (r0);
    r0 = (r2) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x8u));
L_003e846c:;
    r0 = (r0) + (r2);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x001dd938, 188)
extern "C" u32 func_001dd938(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) + (0x200u);
    r2 = 0x1u;
    r12 = _cfg_rd8s((r3 + 0xe3u));
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    if (N == V) { r12 = 0x4u; }
    if (N == V) { _cfg_wr8((r0 + 0x2e3u), r12); }
    r3 = _cfg_rd8s((r3 + 0xe3u));
    r12 = (r3) + (0x1u);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N == V) { return r0; }
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r5 = (r3) + ((r3 << 4u));
    r4 = (r1) + ((r5 << 2u));
L_001dd96c:;
    r12 = (r3) + (r2);
    r6 = _cfg_rd32((r4 + 0x18u));
    r12 = (r12) + ((r12 << 4u));
    r12 = (r1) + ((r12 << 2u));
    r12 = _cfg_rd32((r12 + 0x18u));
    r12 = (r12) - (r6);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x31cu), r12);
    if (Z || (N != V)) { goto L_001dd9dc; }
    r1 = (r3) + (r2);
    r3 = (r0) + ((r5 << 2u));
    r2 = (r1) + ((r1 << 4u));
    s[1] = _cfg_rd32((r3 + 0x38u));
    r2 = (r0) + ((r2 << 2u));
    r12 = _cfg_rd32((r3 + 0x18u));
    r3 = _cfg_rd32((r2 + 0x18u));
    s[0] = _cfg_rd32((r2 + 0x38u));
    r3 = (r3) - (r12);
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = r3;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x220u), s[0]);
    r2 = _cfg_rd32((r2 + 0x38u));
    _cfg_wr32((r0 + 0x24cu), r2);
    _cfg_wr8((r0 + 0x2e3u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_001dd9dc:;
    r2 = (r2) + (0x1u);
    r12 = (r3) + (r2);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001dd96c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001587d4, 192)
extern "C" u32 __h18_lift_001587d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001587d4");
extern "C" u32 __h18_lift_001587d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 20u, lr);
    r4 = r2;
    r7 = r0;
    _cfg_wr32((r0 + 0x7cu), r3);
    r0 = r2; _cfg_logic_f(r0, N, Z);
    r8 = r1;
    r5 = 0x0u;
    if (Z) { goto L_00158804; }
L_001587f4:;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r5 = (r5) + (0x1u); }
    r0 = (r0 >> 1u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_001587f4; }
L_00158804:;
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00158830; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00158830:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_0015888c; }
L_0015883c:;
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_00158880; }
    r0 = _cfg_rd32(r8);
    r1 = r7;
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0xfu, N, Z, C, V);
    r6 = r0;
    r1 = r5;
    if (!Z && (N == V)) { goto L_00158880; }
    r0 = (r7) + ((r1 << 2u));
    _cfg_wr32((r0 + 0x8cu), r6);
    r0 = r6;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd8((r7 + 0x2eu));
    _cfg_wr8((r6 + 0x41u), r0);
L_00158880:;
    r4 = (r4 >> 1u); _cfg_logic_f(r4, N, Z);
    r5 = (r5) + (0x1u);
    if (!Z) { goto L_0015883c; }
L_0015888c:;
    _cfg_wr32((r7 + 0x80u), r8);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00350de0, 200)
extern "C" u32 __h18_lift_00350de0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00350de0");
extern "C" u32 __h18_lift_00350de0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x2e8u)); }
    r5 = r2;
    if (N == V) { (void)_cfg_sub_f(r0, r5, N, Z, C, V); }
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_00350e90; }
    r6 = (r4) + ((r1 << 2u));
    r7 = r6;
    { u32 _a = (r6 + 0x46cu); u32 _wb = (r6 + 0x46cu); r0 = _cfg_rd32(_a); r6 = _wb; }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_00350e50; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350e50; }
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x1b8u));
    r2 = _cfg_rd32((r1 + 0x2ecu));
    r1 = _cfg_rd32((r4 + 0x14u));
    r3 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r3 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = (~(0x0u));
    r2 = (r4) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x2ecu), r1);
    _cfg_wr32(r6, r0);
L_00350e50:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350e8c; }
    r0 = (r5) + ((r5 << 2u));
    r3 = (r4) + ((r5 << 2u));
    r2 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd32((r4 + 0x1b8u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r3 = (r3) + (0x2ecu);
    r2 = (r2) + (0x30cu);
    r12 = _cfg_rd32(r0);
    r12 = _cfg_rd32(r12);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r7 + 0x46cu), r5); }
    if (Z) { goto L_00350e94; }
L_00350e8c:;
    r0 = 0x1u;
L_00350e90:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00350e94:;
    r1 = _cfg_rd32((r4 + 0x550u));
    r0 = 0x0u;
    r1 = (r1) | (0x800u);
    _cfg_wr32((r4 + 0x550u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036edd0, 204)
extern "C" u32 __h18_lift_0036edd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036edd0");
extern "C" u32 __h18_lift_0036edd0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r1 = _cfg_rd32(r0);
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036ee58; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    r2 = 0x20000004u;
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32(r0, r2);
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, 0x20000002u, N, Z, C, V);
    if (Z) { goto L_0036ee8c; }
    (void)_cfg_sub_f(r2, 0x20000004u, N, Z, C, V);
    if (Z) { goto L_0036ee6c; }
    (void)_cfg_sub_f(r2, 0x20000009u, N, Z, C, V);
    if (Z) { goto L_0036ee5c; }
    r1 = (r2) - (0x10u);
    r1 = _cfg_sub_f(r1, 0x20000001u, N, Z, C, V);
    if (!Z) { goto L_0036ee58; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = (r0) + (0x1cu);
    if (Z) { goto L_0036ee58; }
L_0036ee50:;
    r2 = (r4) - (r1);
    _cfg_wr32(r1, r2);
L_0036ee58:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0036ee5c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = (r0) + (0x1cu);
    if (Z) { goto L_0036ee58; }
    goto L_0036ee50;
L_0036ee6c:;
    r3 = _cfg_rd32((r4 + 0x1cu));
    r4 = (r4 + 0x1cu);
    r2 = (r0) + (0x1cu);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (r4); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) - (r2); }
    if (!Z) { _cfg_wr32(r2, r1); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0036ee8c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = (r0) + (0x1cu);
    if (!Z) { goto L_0036ee50; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023f56c, 212)
extern "C" u32 engine_func_0023f56c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[276];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 276));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x0u;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = r12;
    if (Z) { r4 = 0x4u; }
    if (Z) { goto L_0023f5b0; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r12 = 0x4u; }
    if (Z) { r4 = 0x32u; }
    if (Z) { goto L_0023f5b0; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r12 = 0x36u; }
    if (Z) { r4 = 0x1u; }
    if (Z) { goto L_0023f5b0; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r12 = 0x43u; }
    if (Z) { r4 = 0x2au; }
L_0023f5b0:;
    r4 = (r4) + (r12);
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (Z || (N != V)) { goto L_0023f638; }
    r5 = (r0) + (0x1c00u);
    r6 = 0x0u;
    r7 = 0x4u;
    r5 = (r5) + (0x298u);
L_0023f5cc:;
    r1 = (r12) + ((r12 << 2u));
    r0 = _cfg_rd32(r5);
    r1 = (r1) + ((r12 << 6u));
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (Z) { goto L_0023f62c; }
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_0023f62c; }
    r8 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = (r8) & ~(0x6u);
    r1 = (r1) | (0x1u);
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x4cu), r6);
    if (!Z) { r1 = (r1) | (0x8u); }
    _cfg_wr32((r0 + 0x48u), r7);
    if (!Z) { _cfg_wr32((r0 + 0x54u), r1); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023f62c; }
    r1 = _cfg_rd16((r0 + 0x58u));
    r1 = (r1) | (0x200u);
    _cfg_wr16((r0 + 0x58u), r1);
L_0023f62c:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0023f5cc; }
L_0023f638:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00363da0, 216)
extern "C" u32 __h18_lift_00363da0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00363da0");
extern "C" u32 __h18_lift_00363da0(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r3 = 0x8u;
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r1 + 0x18u));
    r2 = (r3) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00363dd4; }
    r2 = (r1) + (0x10cu);
    r1 = _cfg_rd32((r1 + 0x114u));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x184u), r1);
    r0 = (r0) + (0x17cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
L_00363dd0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00363dd4:;
    r2 = _cfg_rd32((r0 + 0xcu));
    r4 = (r1) + (0x10cu);
    r5 = (r0) + (0x17cu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { { u32 _b = r4; r0 = _cfg_rd32(_b + 0u); r1 = _cfg_rd32(_b + 4u); r2 = _cfg_rd32(_b + 8u); } }
    if (Z) { { u32 _b = r5; _cfg_wr32(_b + 0u, r0); _cfg_wr32(_b + 4u, r1); _cfg_wr32(_b + 8u, r2); } }
    if (Z) { goto L_00363dd0; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x14u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    s[0] = _cfg_rd32(r0);
    s[5] = _cfg_rd32(r4);
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32(r5, s[0]);
    s[0] = _cfg_rd32((r0 + 0x10u));
    s[5] = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x14u));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r0 + 0x18u));
    s[4] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    _cfg_wr32((r5 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[5] = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r0 + 0x28u));
    s[4] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    _cfg_wr32((r5 + 0x8u), s[0]);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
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

// DECOMP_FUNC(0x00158f48, 224)
extern "C" u32 __h18_lift_00158f48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158f48");
extern "C" u32 __h18_lift_00158f48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00158fa4; case 1u: goto L_00158fa4; case 2u: goto L_00158f7c; case 3u: goto L_00158f84; case 4u: goto L_00158f8c; case 5u: goto L_00158f94; case 6u: goto L_00158f9c; case 7u: goto L_00158fa4; default: break; } }
    goto L_00158fac;
L_00158f7c:;
    r0 = 0x1u;
    return r0;
L_00158f84:;
    r0 = 0x8u;
    return r0;
L_00158f8c:;
    r0 = 0xcu;
    return r0;
L_00158f94:;
    r0 = 0x40u;
    return r0;
L_00158f9c:;
    r0 = 0x10u;
    return r0;
L_00158fa4:;
    r0 = 0x4u;
    return r0;
L_00158fac:;
    r0 = 0x0u;
    return r0;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r0); }
    if (!Z) { _cfg_wr32(r1, r0); }
    return r0;
    r2 = r0;
    r0 = _cfg_rd32(r1);
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    return r0;
    r3 = (((r2 >> 16u)) >= 32u ? 0u : ((r3) >> (((r2 >> 16u)) & 31u))); _cfg_logic_f(r3, N, Z);
    if (Z) { r2 = (((r2 << 16u)) >= 32u ? 0u : ((r2) << (((r2 << 16u)) & 31u))); }
    if (Z) { r12 = 0x10u; }
    if (!Z) { r12 = 0x0u; }
    r0 = (r0) - (0x1fu);
    r3 = (((r2 >> 24u)) >= 32u ? 0u : ((r3) >> (((r2 >> 24u)) & 31u))); _cfg_logic_f(r3, N, Z);
    if (Z) { r2 = (((r2 << 8u)) >= 32u ? 0u : ((r2) << (((r2 << 8u)) & 31u))); }
    if (Z) { r12 = (r12) + (0x8u); }
    r3 = (((r2 >> 28u)) >= 32u ? 0u : ((r3) >> (((r2 >> 28u)) & 31u))); _cfg_logic_f(r3, N, Z);
    if (Z) { r2 = (((r2 << 4u)) >= 32u ? 0u : ((r2) << (((r2 << 4u)) & 31u))); }
    if (Z) { r12 = (r12) + (0x4u); }
    r3 = (((r2 >> 30u)) >= 32u ? 0u : ((r3) >> (((r2 >> 30u)) & 31u))); _cfg_logic_f(r3, N, Z);
    if (Z) { r2 = (((r2 << 2u)) >= 32u ? 0u : ((r2) << (((r2 << 2u)) & 31u))); }
    if (Z) { r12 = (r12) + (0x2u); }
    r3 = (((r2 >> 31u)) >= 32u ? 0u : ((r3) >> (((r2 >> 31u)) & 31u))); _cfg_logic_f(r3, N, Z);
    if (Z) { r2 = (((r2 << 1u)) >= 32u ? 0u : ((r2) << (((r2 << 1u)) & 31u))); }
    if (Z) { r12 = (r12) + (0x1u); }
    r1 = r2;
    r2 = 0x0u;
    r0 = (r0) - (r12);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015e84c, 228)
extern "C" u32 __h18_lift_0015e84c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e84c");
extern "C" u32 __h18_lift_0015e84c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r6 = 0x0u;
    r2 = _cfg_rd32(r1);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((sp + 0x4u), r2);
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((sp + 0x8u), r2);
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd32((r0 + 0x40u));
    r1 = (r1) + ((r1 << 2u));
    r8 = (r1 << 5u);
    r1 = _cfg_rd8((r0 + 0x55u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (C && !Z) { r9 = sp; }
    if (!C || Z) { goto L_0015e90c; }
L_0015e894:;
    r7 = (r0) + ((r6 << 2u));
    r2 = _cfg_rd32((r9 + (r6 << 2u)));
    r1 = _cfg_rd32((r7 + 0x1cu));
    r4 = 0x0u;
    r3 = (r1) + ((r8 << 2u));
    r1 = _cfg_rd32((r7 + 0x2cu));
L_0015e8ac:;
    r12 = _cfg_rd32(r3);
    r10 = _cfg_rd32((r0 + 0x44u));
    lr = _cfg_rd32(r2);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N == V) { r5 = r12; }
    if (N != V) { r5 = (0x0u) - (r12); }
    r4 = (r4) + (0x1u);
    r5 = (r5) * (r10);
    { u32 _a = (r0 + 0x48u); r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
    r5 = _cfg_asr32(r5, 7u);
    if (N != V) { r5 = (0x0u) - (r5); }
    r5 = (lr) - (r5);
    (void)_cfg_sub_f(r4, 0xa0u, N, Z, C, V);
    r5 = (r10) * (r5);
    r1 = r5 + (r11 * r1);
    r1 = _cfg_asr32(r1, 7u);
    _cfg_wr32(r3, r1);
    r3 = (r3 + 0x4u);
    _cfg_wr32(r2, r12);
    r2 = (r2 + 0x4u);
    if (!C) { goto L_0015e8ac; }
    _cfg_wr32((r7 + 0x2cu), r1);
    r1 = _cfg_rd8((r0 + 0x55u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!C) { goto L_0015e894; }
L_0015e90c:;
    r1 = _cfg_rd32((r0 + 0x40u));
    r2 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    _cfg_wr32((r0 + 0x40u), r1);
    if (!C || Z) { r1 = 0x0u; }
    if (!C || Z) { _cfg_wr32((r0 + 0x40u), r1); }
    sp = (sp) + (0x14u);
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
// DECOMP_FUNC(0x0014f30c, 240)
extern "C" u32 __h18_lift_0014f30c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014f30c");
extern "C" u32 __h18_lift_0014f30c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r4 = 0x0u;
    r12 = r4;
    r2 = _cfg_rd32(r0);
    r3 = (r2 >> 8u);
    r2 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0) + (0x4u); }
    r6 = (r2) & (0xfu);
    r2 = (r6) & (0x7u);
    r2 = (r2) + (0x4u);
    if (Z) { r5 = (r0) + (0x8u); }
    _cfg_wr32((sp + 0x4u), r2);
    if (Z) { r3 = _cfg_rd32((r0 + 0x4u)); }
    r0 = _cfg_rd8(r5);
    r7 = (r5) + (0x1u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = r7;
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x2u);
    if (!Z && (N == V)) { r11 = (0x20u) - (r6); }
    _cfg_wr32(sp, r0);
    if (Z || (N != V)) { goto L_0014f3f4; }
L_0014f36c:;
    r0 = _cfg_rd32(sp);
    r5 = _cfg_rd32(sp);
    r8 = 0x1u;
    r10 = 0x21u;
    r0 = _cfg_rd32(r0);
    r5 = (r5) + (0x4u);
    _cfg_wr32(sp, r5);
L_0014f388:;
    r5 = _cfg_rd8(r2);
    r9 = (r0 >> 31u);
    lr = (r5) & (0x3fu);
    r2 = (lr) + ((r2 >> 1u));
    r5 = (((r9) & 0xFFu) >= 32u ? 0u : ((r5) << ((r9) & 31u)));
    r2 = (r2) + (0x1u);
    _cfg_logic_f((r5) & (0x80u), N, Z);
    r2 = (r9) + ((r2 << 1u));
    if (Z) { goto L_0014f3d8; }
    r9 = (((r6) & 0xFFu) >= 32u ? 0u : ((r4) >> ((r6) & 31u)));
    r5 = _cfg_rd8(r2);
    r4 = _cfg_rd32((sp + 0x4u));
    r12 = (r12) + (0x1u);
    r2 = r7;
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    r4 = (r9) | ((((r11 & 0xFFu) >= 32u) ? 0u : (r5 << (r11 & 31u))));
    if (!Z) { goto L_0014f3d8; }
    r12 = 0x0u;
    r3 = (r3) - (0x4u);
    _cfg_wr32(r1, r4);
    r1 = (r1 + 0x4u);
L_0014f3d8:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014f3f4; }
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r10, r8, N, Z, C, V);
    r0 = (r0 << 1u);
    if (!Z && (N == V)) { goto L_0014f388; }
    goto L_0014f36c;
L_0014f3f4:;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x003e2eec, 248)
extern "C" u32 __h18_lift_003e2eec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e2eec");
extern "C" u32 __h18_lift_003e2eec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) + ((r1 << 2u));
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r3 = 0x0u;
    r1 = _cfg_rd32((r1 + 0x8u));
    r6 = 0x8u;
    r12 = _cfg_rd32((r1 + 0x18u));
    r4 = _cfg_rd32((r1 + 0x1cu));
    r12 = (r12) + (r1);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = r3;
    if (!C || Z) { goto L_003e2f4c; }
L_003e2f18:;
    r5 = (r1) + ((r1 << 2u));
    r5 = (r12) + ((r5 << 2u));
    r5 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e2f40; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { r3 = (r3) + (0x8u); }
    if (Z) { goto L_003e2f40; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { r3 = (r3) + (0x18u); }
L_003e2f40:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (C && !Z) { goto L_003e2f18; }
L_003e2f4c:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r5 = (r3) + (r6);
    if (N != V) { goto L_003e2fb4; }
    r0 = (r0) + ((r2 << 2u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r0 + 0x18u));
    r12 = (r3) + (r0);
    r3 = _cfg_rd32((r0 + 0x1cu));
    r0 = r1;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003e2fb0; }
L_003e2f7c:;
    r4 = (r0) + ((r0 << 2u));
    r4 = (r12) + ((r4 << 2u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e2fa4; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { r1 = (r1) + (0x8u); }
    if (Z) { goto L_003e2fa4; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { r1 = (r1) + (0x18u); }
L_003e2fa4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (C && !Z) { goto L_003e2f7c; }
L_003e2fb0:;
    r5 = (r5) + (r1);
L_003e2fb4:;
    r0 = 0x1u;
    r0 = (r0) + (_cfg_asr32(r2, 31u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = 0x2u; }
    r0 = (0x8u) - (r0);
    r0 = (r0 << 2u);
    r0 = (r0) + (0x60u);
    if (!Z) { r0 = (r0) + (0x18u); }
    r0 = (r0) + (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00378e44, 256)
extern "C" u32 __h18_lift_00378e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00378e44");
extern "C" u32 __h18_lift_00378e44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r1 = _cfg_rd8((r0 + 0x5eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00378f3c; }
    r1 = _cfg_rd32(r2);
    r4 = 0x0u;
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32((r2 + 0x4u));
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd32((r0 + 0x48u));
    r1 = (r1) + ((r1 << 2u));
    r8 = (r1 << 5u);
    r1 = _cfg_rd8((r0 + 0x5du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00378f20; }
L_00378e94:;
    r2 = (r0) + ((r4 << 2u));
    r5 = _cfg_rd32((sp + (r4 << 2u)));
    r6 = _cfg_rd32((r2 + 0x24u));
    r7 = (r2) + (0x34u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = r8;
    r2 = 0x0u;
    if (!C || Z) { goto L_00378f10; }
L_00378eb4:;
    r12 = _cfg_rd32((r6 + (r1 << 2u)));
    r10 = _cfg_rd32((r0 + 0x4cu));
    r11 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { r9 = (0x0u) - (r12); }
    lr = _cfg_rd32((r5 + (r2 << 2u)));
    if (N != V) { r9 = (r10) * (r9); }
    if (N == V) { r9 = (r10) * (r12); }
    r10 = _cfg_rd32((r0 + 0x54u));
    r9 = _cfg_asr32(r9, 7u);
    r10 = (r10) * (r11);
    r11 = _cfg_rd32((r0 + 0x50u));
    if (N != V) { r9 = (0x0u) - (r9); }
    r9 = (lr) - (r9);
    r9 = r10 + (r11 * r9);
    r9 = _cfg_asr32(r9, 7u);
    _cfg_wr32(r7, r9);
    _cfg_wr32((r6 + (r1 << 2u)), r9);
    _cfg_wr32((r5 + (r2 << 2u)), r12);
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!C) { goto L_00378eb4; }
L_00378f10:;
    r1 = _cfg_rd8((r0 + 0x5du));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!C) { goto L_00378e94; }
L_00378f20:;
    r1 = _cfg_rd32((r0 + 0x48u));
    r2 = _cfg_rd32((r0 + 0x44u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    _cfg_wr32((r0 + 0x48u), r1);
    if (!C || Z) { r1 = 0x0u; }
    if (!C || Z) { _cfg_wr32((r0 + 0x48u), r1); }
L_00378f3c:;
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x001ca504, 284)
extern "C" u32 func_001ca504(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_001ca50c:;
    r2 = (r12) + ((r12 << 4u));
    r12 = (r12) + (0x1u);
    r3 = (r1) + ((r2 << 2u));
    r2 = (r0) + ((r2 << 2u));
    s[0] = _cfg_rd32((r3 + 0x10u));
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    _cfg_wr32((r2 + 0x10u), s[0]);
    s[0] = _cfg_rd32((r3 + 0x14u));
    _cfg_wr32((r2 + 0x14u), s[0]);
    s[0] = _cfg_rd32((r3 + 0x18u));
    _cfg_wr32((r2 + 0x18u), s[0]);
    s[0] = _cfg_rd32((r3 + 0x20u));
    _cfg_wr32((r2 + 0x20u), s[0]);
    s[0] = _cfg_rd32((r3 + 0x24u));
    _cfg_wr32((r2 + 0x24u), s[0]);
    s[0] = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r2 + 0x1cu), s[0]);
    s[0] = _cfg_rd32((r3 + 0x28u));
    _cfg_wr32((r2 + 0x28u), s[0]);
    s[0] = _cfg_rd32((r3 + 0x2cu));
    _cfg_wr32((r2 + 0x2cu), s[0]);
    s[0] = _cfg_rd32((r3 + 0x30u));
    _cfg_wr32((r2 + 0x30u), s[0]);
    r4 = _cfg_rd8((r3 + 0x34u));
    _cfg_wr8((r2 + 0x34u), r4);
    r4 = _cfg_rd8((r3 + 0x35u));
    _cfg_wr8((r2 + 0x35u), r4);
    r4 = _cfg_rd8((r3 + 0x36u));
    _cfg_wr8((r2 + 0x36u), r4);
    r4 = _cfg_rd8((r3 + 0x37u));
    _cfg_wr8((r2 + 0x37u), r4);
    r4 = _cfg_rd32((r3 + 0x38u));
    _cfg_wr32((r2 + 0x38u), r4);
    r4 = _cfg_rd32((r3 + 0x40u));
    _cfg_wr32((r2 + 0x40u), r4);
    r4 = _cfg_rd32((r3 + 0x44u));
    _cfg_wr32((r2 + 0x44u), r4);
    r4 = _cfg_rd16((r3 + 0x3cu));
    _cfg_wr16((r2 + 0x3cu), r4);
    r4 = _cfg_rd16((r3 + 0x48u));
    _cfg_wr16((r2 + 0x48u), r4);
    r4 = _cfg_rd16((r3 + 0x4au));
    _cfg_wr16((r2 + 0x4au), r4);
    r4 = _cfg_rd16((r3 + 0x4cu));
    _cfg_wr16((r2 + 0x4cu), r4);
    r3 = _cfg_rd32((r3 + 0x50u));
    _cfg_wr32((r2 + 0x50u), r3);
    if (N != V) { goto L_001ca50c; }
    r2 = _cfg_rd8((r0 + 0x130u));
    r3 = _cfg_rd8((r1 + 0x130u));
    r2 = (r2) & ~(0x1u);
    r3 = (r3) & (0x1u);
    r2 = (r2) | (r3);
    _cfg_wr8((r0 + 0x130u), r2);
    r3 = _cfg_rd8((r1 + 0x130u));
    r2 = (r2) & ~(0x6u);
    r3 = (r3) & (0x6u);
    r2 = (r2) | (r3);
    _cfg_wr8((r0 + 0x130u), r2);
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r2);
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = _cfg_rd32((r0 + 0xdcu));
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e2d24, 284)
extern "C" u32 __h18_lift_003e2d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e2d24");
extern "C" u32 __h18_lift_003e2d24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x8u;
    r1 = _cfg_rd32((r0 + 0x290u));
    r5 = r4;
    r3 = 0x0u;
    r2 = r1;
L_003e2d3c:;
    (void)_cfg_sub_f(r2, 0x100u, N, Z, C, V);
    if (C && !Z) { r12 = 0x100u; }
    if (!C || Z) { r12 = r2; }
    r3 = (r3) + (0x8u);
    r3 = (r3) + ((r12 << 2u));
    _cfg_logic_f((r12) & (0x1u), N, Z);
    r3 = (r3) - (0x4u);
    if (Z) { r3 = (r3) + (0x4u); }
    r2 = _cfg_sub_f(r2, r12, N, Z, C, V);
    if (!Z) { goto L_003e2d3c; }
    r12 = _cfg_rd32((r0 + 0x294u));
    r3 = (r3) + (r5);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = (r3) + (0x8u); }
    if (!Z && (N == V)) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_003e2da8; }
L_003e2d7c:;
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    if (C && !Z) { r3 = 0x100u; }
    if (!C || Z) { r3 = r1; }
    r2 = (r2) + (0x8u);
    r2 = (r2) + ((r3 << 2u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    r2 = (r2) - (0x4u);
    if (Z) { r2 = (r2) + (0x4u); }
    r1 = _cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z) { goto L_003e2d7c; }
    r3 = (r2) + (r5);
L_003e2da8:;
    r1 = _cfg_rd32((r0 + 0x8cu));
    r4 = (r4) + (r3);
    r5 = 0x8u;
    (void)_cfg_sub_f(r1, 0x200u, N, Z, C, V);
    if (C && !Z) { r0 = 0x200u; }
    if (!C || Z) { r0 = r1; }
    r2 = 0x0u;
L_003e2dc4:;
    (void)_cfg_sub_f(r0, 0x100u, N, Z, C, V);
    if (C && !Z) { r3 = 0x100u; }
    if (!C || Z) { r3 = r0; }
    r2 = (r2) + (0x8u);
    r2 = (r2) + ((r3 << 2u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    r2 = (r2) - (0x4u);
    if (Z) { r2 = (r2) + (0x4u); }
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003e2dc4; }
    r0 = (r2) + (r5);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x8u);
    if (!Z && (N == V)) { r3 = (r0) + (0x8u); }
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_003e2e34; }
L_003e2e04:;
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    if (C && !Z) { r2 = 0x100u; }
    if (!C || Z) { r2 = r1; }
    r0 = (r0) + (0x8u);
    r0 = (r0) + ((r2 << 2u));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r0 = (r0) - (0x4u);
    if (Z) { r0 = (r0) + (0x4u); }
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_003e2e04; }
    r0 = (r0) + (r3);
    r0 = (r0) + (0x8u);
L_003e2e34:;
    r0 = (r0) + (r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003fcba4, 288)
extern "C" u32 __h18_lift_003fcba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fcba4");
extern "C" u32 __h18_lift_003fcba4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r5 = (r0) + (0x10u);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (Z) { goto L_003fccbc; }
L_003fcbbc:;
    r6 = _cfg_rd32((r5 + 0x8u));
    r3 = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_rd32(r5);
    s[4] = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, r3, N, Z, C, V);
    s[5] = _cfg_rd32((r5 + 0xcu));
    r2 = r5;
    if (C) { r3 = r5; }
    if (C) { goto L_003fcc94; }
    r12 = (r2) - (r0);
    r3 = (r2) + (0x10u);
    r4 = _cfg_asr32(r12, 4u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003fcc60; }
    r4 = (r12 << 27u); _cfg_logic_f(r4, N, Z);
    if (!N) { goto L_003fcc14; }
    r2 = (r5) - (0x10u);
    r3 = (r3) - (0x10u);
    s[6] = _cfg_rd32((r5 - 0x4u));
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r3 + 0xcu), s[6]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
L_003fcc14:;
    r12 = _cfg_asr32(r12, 5u); _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_003fcc60; }
L_003fcc1c:;
    s[2] = _cfg_rd32((r2 - 0x10u));
    s[0] = _cfg_rd32((r2 - 0xcu));
    s[1] = _cfg_rd32((r2 - 0x8u));
    s[6] = _cfg_rd32((r2 - 0x4u));
    r4 = r3;
    r2 = (r2) - (0x20u);
    _cfg_wr32((r4 - 0x10u), s[2]);
    _cfg_wr32((r4 - 0xcu), s[0]);
    _cfg_wr32((r4 - 0x8u), s[1]);
    _cfg_wr32((r4 - 0x4u), s[6]);
    r3 = (r3) - (0x20u);
    s[6] = _cfg_rd32((r2 + 0xcu));
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r3 + 0xcu), s[6]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    if (!Z) { goto L_003fcc1c; }
L_003fcc60:;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32((r0 + 0xcu), s[5]);
    goto L_003fccb0;
L_003fcc70:;
    s[0] = _cfg_rd32(r3);
    r4 = r2;
    s[2] = _cfg_rd32((r3 + 0x4u));
    s[1] = _cfg_rd32((r3 + 0xcu));
    _cfg_wr32(r4, s[0]);
    _cfg_wr32((r4 + 0x4u), s[2]);
    _cfg_wr32((r4 + 0x8u), r12);
    r2 = r3;
    _cfg_wr32((r4 + 0xcu), s[1]);
L_003fcc94:;
    r3 = (r3) - (0x10u);
    r12 = _cfg_rd32((r3 + 0x8u));
    (void)_cfg_sub_f(r6, r12, N, Z, C, V);
    if (!C) { goto L_003fcc70; }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    _cfg_wr32((r2 + 0x8u), r6);
    _cfg_wr32((r2 + 0xcu), s[5]);
L_003fccb0:;
    r5 = (r5) + (0x10u);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z) { goto L_003fcbbc; }
L_003fccbc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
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

// DECOMP_FUNC(0x003f77ac, 292)
extern "C" u32 __h18_lift_003f77ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f77ac");
extern "C" u32 __h18_lift_003f77ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r4 = r0;
    r8 = r1;
    r1 = (r4) + (0x8u);
    r3 = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x1u;
    r3 = (r1) - (r3);
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_003f78b0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (((r1 << 1u)) >= 32u ? 0u : ((r5) << (((r1 << 1u)) & 31u))); }
    if (Z) { r5 = 0x1u; }
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    r9 = 0x1u;
    if (N == V) { goto L_003f78b0; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f7810; }
    r2 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_003f7818; }
L_003f7810:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003f7818:;
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r5 << 2u)) >= 32u ? 0u : ((r1) << (((r5 << 2u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0x4u);
    r6 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (Z) { goto L_003f7874; }
L_003f7848:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_003f7848; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r7, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_003f7874:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f7890; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003f7890:;
    r0 = (r6) + ((r7 << 2u));
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = r9;
L_003f78b0:;
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32(r8); }
    if (!Z) { _cfg_wr32(r1, r2); }
    r1 = _cfg_rd32((r4 + 0x8u));
    r1 = (r1) + (0x4u);
    _cfg_wr32((r4 + 0x8u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014f1cc, 320)
extern "C" u32 __h18_lift_0014f1cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014f1cc");
extern "C" u32 __h18_lift_0014f1cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd8((r0 + 0x3u));
    r0 = (r0) + (0x4u);
    r2 = (r2) & ~(0xff000000u);
    r2 = (r2) | ((r3 << 24u));
    r5 = (r2 >> 8u); _cfg_logic_f(r5, N, Z);
    if (!Z) { goto L_0014f204; }
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd8((r0 + 0x3u));
    r0 = (r0) + (0x4u);
    r2 = (r2) & ~(0xff000000u);
    r5 = (r2) | ((r3 << 24u)); _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_0014f304; }
L_0014f204:;
    { u32 _a = r0; u32 _wb = (r0 + 0x1u); r2 = _cfg_rd8(_a); r0 = _wb; }
    _cfg_logic_f((r2) & (0x80u), N, Z);
    r2 = (r2) & (0x7fu);
    if (Z) { goto L_0014f248; }
    r2 = (r2) + (0x3u);
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    { u32 _a = r0; u32 _wb = (r0 + 0x1u); r3 = _cfg_rd8(_a); r0 = _wb; }
    if (C && !Z) { r2 = r5; }
    r5 = (r5) - (r2);
    r2 = (r2) - (0x1u);
    (void)_cfg_add_f(r2, 0x80000001u, N, Z, C, V);
    _cfg_wr8(r1, r3);
    r1 = (r1 + 0x1u);
    if (!C || Z) { goto L_0014f2cc; }
L_0014f238:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr8(r1, r3);
    r1 = (r1 + 0x1u);
    if (!Z) { goto L_0014f238; }
    goto L_0014f2fc;
L_0014f248:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    { u32 _a = r0; u32 _wb = (r0 + 0x1u); r3 = _cfg_rd8(_a); r0 = _wb; }
    if (C && !Z) { r2 = r5; }
    r5 = (r5) - (r2);
    r2 = (r2) - (0x1u);
    (void)_cfg_add_f(r2, 0x80000001u, N, Z, C, V);
    _cfg_wr8(r1, r3);
    r1 = (r1 + 0x1u);
    if (!C || Z) { goto L_0014f280; }
L_0014f26c:;
    { u32 _a = r0; u32 _wb = (r0 + 0x1u); r3 = _cfg_rd8(_a); r0 = _wb; }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr8(r1, r3);
    r1 = (r1 + 0x1u);
    if (!Z) { goto L_0014f26c; }
    goto L_0014f2fc;
L_0014f280:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014f2fc; }
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r12 = (r0) - (0x1u);
    r3 = (r1) - (0x1u);
    if (Z) { goto L_0014f2a0; }
    { u32 _a = (r12 + 0x1u); u32 _wb = (r12 + 0x1u); r4 = _cfg_rd8(_a); r12 = _wb; }
    _cfg_wr8((r3 + 0x1u), r4);
    r3 = (r3 + 0x1u);
L_0014f2a0:;
    r4 = _cfg_asr32(r2, 1u); _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0014f2c0; }
L_0014f2a8:;
    r6 = _cfg_rd8((r12 + 0x1u));
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    _cfg_wr8((r3 + 0x1u), r6);
    { u32 _a = (r12 + 0x2u); u32 _wb = (r12 + 0x2u); r6 = _cfg_rd8(_a); r12 = _wb; }
    _cfg_wr8((r3 + 0x2u), r6);
    r3 = (r3 + 0x2u);
    if (!Z) { goto L_0014f2a8; }
L_0014f2c0:;
    r0 = (r0) + (r2);
    r1 = (r1) + (r2);
    goto L_0014f2fc;
L_0014f2cc:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014f2fc; }
    r12 = (r1) - (0x1u);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (!Z) { _cfg_wr8((r12 + 0x1u), r3); r12 = (r12 + 0x1u); }
    r4 = _cfg_asr32(r2, 1u); _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0014f2f8; }
L_0014f2e8:;
    _cfg_wr8((r12 + 0x1u), r3);
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    _cfg_wr8((r12 + 0x2u), r3);
    r12 = (r12 + 0x2u);
    if (!Z) { goto L_0014f2e8; }
L_0014f2f8:;
    r1 = (r1) + (r2);
L_0014f2fc:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014f204; }
L_0014f304:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00366070, 332)
extern "C" u32 __h18_lift_00366070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366070");
extern "C" u32 __h18_lift_00366070(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r4 = r0;
    r7 = 0x0u;
    r5 = r1;
    r0 = _cfg_rd8((r0 + 0x138u));
    r9 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036615c; }
    r0 = _cfg_rd32(r5);
    r6 = _cfg_rd32((r4 + 0x13cu));
    r2 = 0x4u;
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_00366108; }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r8 = r0; _cfg_logic_f(r8, N, Z);
    if (Z) { goto L_003661a8; }
    r0 = _cfg_rd32(r5);
    r1 = (((r6 << 2u)) >= 32u ? 0u : ((r1) << (((r6 << 2u)) & 31u)));
    r2 = 0x4u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00366144; }
    _cfg_wr32(r8, r5);
    _cfg_wr32((r8 + 0x8u), r1);
    _cfg_wr32((r8 + 0x4u), r5);
    _cfg_wr32((r8 + 0xcu), r1);
    r1 = _cfg_rd32((r8 + 0x10u));
    r9 = r8;
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) | (r6);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r8 + 0x10u), r1);
    goto L_003661a8;
L_00366108:;
    /* nop/hint */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003661a8; }
    r2 = 0x0u;
    _cfg_wr32(r0, r5);
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr32((r0 + 0xcu), r2);
    r2 = _cfg_rd32((r0 + 0x10u));
    r1 = (r0) + (0x4u);
    r2 = (r2) & (0xc0000000u);
    _cfg_wr32((r0 + 0x10u), r2);
    r2 = (r2) & ~(0xc0000000u);
    goto L_003661a0;
L_00366144:;
    r0 = _cfg_rd32(r5);
    r1 = r8;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_003661a8;
L_0036615c:;
    r0 = _cfg_rd32(r5);
    r2 = 0x4u;
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003661a8; }
    r1 = (r0) + (0x4u);
    _cfg_wr32(r0, r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
    _cfg_wr32((r0 + 0xcu), r9);
    r2 = _cfg_rd32((r0 + 0x10u));
    r2 = (r2) & (0xc0000000u);
    _cfg_wr32((r0 + 0x10u), r2);
    r2 = (r2) & ~(0xc0000000u);
    r2 = (r2) | (0x40000000u);
L_003661a0:;
    r9 = r0;
    _cfg_wr32((r1 + 0xcu), r2);
L_003661a8:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { r7 = (r7) | (0x80000000u); }
    r0 = r7;
    _cfg_wr32((r4 + 0x130u), r9);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014f070, 348)
extern "C" u32 __h18_lift_0014f070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014f070");
extern "C" u32 __h18_lift_0014f070(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd8((r0 + 0x3u));
    r12 = _cfg_rd8(r0);
    r2 = (r2) & ~(0xff000000u);
    _cfg_logic_f((r12) & (0xfu), N, Z);
    r3 = (r2) | ((r3 << 24u));
    if (!Z) { r7 = 0x1u; }
    r4 = (r3 >> 8u);
    if (Z) { r7 = 0x0u; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r12 = (r0) + (0x4u);
    if (!Z) { goto L_0014f0bc; }
    r0 = _cfg_rd32(r12);
    r2 = _cfg_rd8((r12 + 0x3u));
    r12 = (r12) + (0x4u);
    r0 = (r0) & ~(0xff000000u);
    r4 = (r0) | ((r2 << 24u)); _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0014f1c4; }
L_0014f0bc:;
    { u32 _a = r12; u32 _wb = (r12 + 0x1u); r6 = _cfg_rd8(_a); r12 = _wb; }
    r8 = 0x0u;
L_0014f0c4:;
    _cfg_logic_f((r6) & (0x80u), N, Z);
    if (Z) { goto L_0014f178; }
    r2 = _cfg_rd8(r12);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r0 = (r2 >> 4u);
    if (Z) { r5 = (r0) + (0x3u); }
    if (Z) { goto L_0014f0f4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0014f188; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0) + (0x1u); }
    if (Z) { goto L_0014f1ac; }
L_0014f0f4:;
    { u32 _a = r12; u32 _wb = (r12 + 0x1u); r0 = _cfg_rd8(_a); r12 = _wb; }
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    { u32 _a = r12; u32 _wb = (r12 + 0x1u); r2 = _cfg_rd8(_a); r12 = _wb; }
    if (C && !Z) { r5 = r4; }
    r0 = (r0 << 28u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = (r2) | ((r0 >> 20u));
    r0 = (r0) + (0x1u);
    r4 = (r4) - (r5);
    r0 = (r1) - (r0);
    if (Z) { goto L_0014f15c; }
    _cfg_logic_f((r5) & (0x1u), N, Z);
    r0 = (r0) - (0x1u);
    r2 = (r1) - (0x1u);
    if (Z) { goto L_0014f138; }
    { u32 _a = (r0 + 0x1u); u32 _wb = (r0 + 0x1u); r3 = _cfg_rd8(_a); r0 = _wb; }
    _cfg_wr8((r2 + 0x1u), r3);
    r2 = (r2 + 0x1u);
L_0014f138:;
    r3 = (r5 >> 1u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_0014f158; }
L_0014f140:;
    r9 = _cfg_rd8((r0 + 0x1u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    _cfg_wr8((r2 + 0x1u), r9);
    { u32 _a = (r0 + 0x2u); u32 _wb = (r0 + 0x2u); r9 = _cfg_rd8(_a); r0 = _wb; }
    _cfg_wr8((r2 + 0x2u), r9);
    r2 = (r2 + 0x2u);
    if (!Z) { goto L_0014f140; }
L_0014f158:;
    r1 = (r1) + (r5);
L_0014f15c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014f1c4; }
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x8u, N, Z, C, V);
    r6 = (r6 << 1u);
    if (N != V) { goto L_0014f0c4; }
    goto L_0014f0bc;
L_0014f178:;
    { u32 _a = r12; u32 _wb = (r12 + 0x1u); r0 = _cfg_rd8(_a); r12 = _wb; }
    r4 = (r4) - (0x1u);
    _cfg_wr8(r1, r0);
    r1 = (r1 + 0x1u);
    goto L_0014f15c;
L_0014f188:;
    r0 = (r2 << 28u);
    r2 = _cfg_rd8((r12 + 0x1u));
    { u32 _a = (r12 + 0x2u); u32 _wb = (r12 + 0x2u); r3 = _cfg_rd8(_a); r12 = _wb; }
    r0 = (r0 >> 16u);
    r0 = (r0) | ((r2 << 4u));
    r0 = (r0) | ((r3 >> 4u));
    r5 = (r0) + (0x100u);
    r5 = (r5) + (0x11u);
    goto L_0014f0f4;
L_0014f1ac:;
    r0 = (r2 << 28u);
    { u32 _a = (r12 + 0x1u); u32 _wb = (r12 + 0x1u); r2 = _cfg_rd8(_a); r12 = _wb; }
    r0 = (r0 >> 24u);
    r0 = (r0) | ((r2 >> 4u));
    r5 = (r0) + (0x11u);
    goto L_0014f0f4;
L_0014f1c4:;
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

// DECOMP_FUNC(0x0013bd80, 372)
extern "C" u32 __h18_lift_0013bd80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013bd80");
extern "C" u32 __h18_lift_0013bd80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 52u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, r9);
    _cfg_wr32(sp + 40u, r10);
    _cfg_wr32(sp + 44u, r11);
    _cfg_wr32(sp + 48u, lr);
    sp = (sp) - (0x4u);
    r12 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r3 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32(r3, r12);
    if (Z || (N != V)) { goto L_0013beec; }
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = 0x7u; }
    _cfg_wr32(sp, r2);
L_0013bda8:;
    r9 = _cfg_rd32((r0 + 0x10u));
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r4 = _cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r5 = r2;
    lr = r3;
    { u32 _a = (r0 + 0x8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r11 = r2;
    r10 = r3;
    if (!Z && (N == V)) { goto L_0013bdec; }
    if (!Z) { goto L_0013beec; }
    r2 = (r5) ^ (r11);
    r3 = (lr) ^ (r10);
    r2 = (r2) | (r3); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0013bdec; }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (N == V) { r4 = 0x7u; }
    if (N != V) { goto L_0013beec; }
L_0013bdec:;
    r3 = _cfg_rd32((sp + 0x38u));
    { u32 _a = r3; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r12 = _cfg_sub_f(r2, r5, N, Z, C, V);
    { u32 _sa = (r3), _sb = (lr), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r12 = static_cast<u32>(_sw); N = (r12 >> 31) != 0; Z = (r12 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r12)) >> 31) != 0); }
    if (N != V) { goto L_0013be10; }
    r2 = _cfg_rd32((sp + 0x3cu));
    r2 = _cfg_rd32(r2);
    r8 = (r4) - (r2);
    goto L_0013be3c;
L_0013be10:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (N != V) { r8 = (r4) + (0x1u); }
    if (N != V) { goto L_0013be3c; }
    r2 = _cfg_sub_f(r2, r11, N, Z, C, V);
    { u32 _sa = (r3), _sb = (r10), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r2 = static_cast<u32>(_sw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r2)) >> 31) != 0); }
    if (N != V) { r8 = _cfg_rd32(sp); }
    if (N != V) { goto L_0013be3c; }
    r2 = _cfg_rd32((sp + 0x3cu));
    r2 = _cfg_rd32(r2);
    r2 = (r4) - (r2);
    r8 = (r2) + (0x8u);
L_0013be3c:;
    r2 = _cfg_rd32(sp);
    r12 = 0x0u;
    (void)_cfg_sub_f(r8, r2, N, Z, C, V);
    if (!Z && (N == V)) { r8 = r2; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0013bea0; }
L_0013be54:;
    r2 = (r4) - (r12);
    r2 = (r2) + (0x8u);
    r3 = _cfg_asr32(r2, 31u);
    r3 = (r2) + ((r3 >> 29u));
    r3 = (r3) & ~(0x7u);
    r2 = (r2) - (r3);
    r3 = (r12) + ((r12 << 1u));
    r2 = (r2) + ((r2 << 1u));
    r6 = (r1) + ((r3 << 1u));
    r3 = (r0) + ((r2 << 1u));
    r12 = (r12) + (0x1u);
    r7 = _cfg_rd16((r3 + 0x20u));
    (void)_cfg_sub_f(r8, r12, N, Z, C, V);
    _cfg_wr16(r6, r7);
    r2 = _cfg_rd16((r3 + 0x22u));
    _cfg_wr16((r6 + 0x2u), r2);
    r2 = _cfg_rd16((r3 + 0x24u));
    _cfg_wr16((r6 + 0x4u), r2);
    if (!Z && (N == V)) { goto L_0013be54; }
L_0013bea0:;
    r12 = _cfg_rd32((r0 + 0x10u));
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x8u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r12, r9, N, Z, C, V);
    if (!Z) { goto L_0013bda8; }
    r2 = (r2) ^ (r5);
    r3 = (r3) ^ (lr);
    r2 = (r2) | (r3); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0013bda8; }
    r2 = (r6) ^ (r11);
    r3 = (r7) ^ (r10);
    r2 = (r2) | (r3); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0013bda8; }
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd32((sp + 0x38u));
    _cfg_wr32(r1, r8);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, lr);
    }
    r0 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr32(r0, r4);
L_0013beec:;
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x002abf28, 412)
extern "C" u32 __h18_lift_002abf28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_002abf28");
extern "C" u32 __h18_lift_002abf28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r4 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    r12 = _cfg_rd32((sp + 0x28u));
    if (Z) { r0 = _cfg_rd32((r4 + 0x18u)); }
    if (Z) { goto L_002abf64; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x1cu)); }
    if (Z) { goto L_002abf64; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x24u)); }
    if (Z) { goto L_002abf64; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x20u)); }
L_002abf64:;
    _cfg_wr32(sp, r12);
    r12 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r12 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r10 = r1;
    r1 = _cfg_rd32((r4 + 0x10u));
    r3 = _cfg_rd32((r4 + 0xcu));
    r2 = _cfg_rd32((r4 + 0x14u));
    r9 = r0;
    r3 = (r1) - (r3);
    r8 = 0x0u;
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, _cfg_asr32(r3, 4u), N, Z, C, V);
    r11 = r8;
    r0 = 0x1u;
    if (!Z && (N == V)) { goto L_002ac090; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    if (!Z) { r5 = (r1 << 1u); }
    r2 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (N == V) { goto L_002ac090; }
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002abfd8; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_002abfe0; }
L_002abfd8:;
    r0 = r11;
    goto L_002ac0b4;
L_002abfe0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r5 << 4u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = (r4) + (0xcu);
    r6 = r0;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r7 = 0x0u;
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z) { goto L_002ac058; }
L_002ac010:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac038; }
    r12 = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_rd32(r1);
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), r12);
    r12 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r12);
    r12 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r12);
L_002ac038:;
    r1 = (r1) + (0x10u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    r0 = (r0) + (0x10u);
    if (!Z) { goto L_002ac010; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r0, 4u);
L_002ac058:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac070; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002ac070:;
    r0 = (r6) + ((r7 << 4u));
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r4 + 0xcu), r6);
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = 0x1u;
L_002ac090:;
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac0a8; }
    r2 = (r1) + (0x8u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r11);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
L_002ac0a8:;
    r1 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) + (0x10u);
    _cfg_wr32((r4 + 0x10u), r1);
L_002ac0b4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { r0 = (r0) - (0x10u); }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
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

// DECOMP_FUNC(0x0012a758, 424)
extern "C" __attribute__((minsize)) u8* func_0012a758(
    u8* source, u8* output, s32 requested, s32* count_out,
    u64* cursor_out, u32* index_inout) {
    auto* const source_words = reinterpret_cast<volatile u32*>(source);
    auto* const output_bytes = reinterpret_cast<volatile u8*>(output);
    auto* const count = reinterpret_cast<volatile s32*>(count_out);
    auto* const cursor = reinterpret_cast<volatile u32*>(cursor_out);
    auto* const index = reinterpret_cast<volatile u32*>(index_inout);

    *count = 0;
    if (requested <= 0) return source;
    if (requested > 7) requested = 7;

    for (;;) {
        const s32 effective_index = static_cast<s32>(source_words[4]);
        const u32 pair0_low = source_words[0];
        const u32 pair0_high = source_words[1];
        const u32 pair1_low = source_words[2];
        const u32 pair1_high = source_words[3];
        s32 slot_index = effective_index;

        if (effective_index < 0) return source;
        if (effective_index == 0 && pair0_low == pair1_low &&
            pair0_high == pair1_high) {
            if (static_cast<s32>(pair0_high) < 0) return source;
            slot_index = 7;
        }

        const u32 cursor_low = cursor[0];
        const u32 cursor_high = cursor[1];
        const u64 cursor_bits = (static_cast<u64>(cursor_high) << 32) | cursor_low;
        const u64 pair0_bits = (static_cast<u64>(pair0_high) << 32) | pair0_low;
        const u64 pair1_bits = (static_cast<u64>(pair1_high) << 32) | pair1_low;
        const s64 cursor_value = static_cast<s64>(cursor_bits);
        const s64 pair0_value = static_cast<s64>(pair0_bits);
        const s64 pair1_value = static_cast<s64>(pair1_bits);
        const s32 input_index = static_cast<s32>(*index);

        s32 available;
        if (cursor_value >= pair0_value) {
            available = slot_index - input_index;
        } else if (static_cast<s32>(pair0_high) < 0) {
            available = slot_index + 1;
        } else if (cursor_value < pair1_value) {
            available = requested;
        } else {
            available = slot_index - input_index + 8;
        }
        if (available > requested) available = requested;

        if (available > 0) {
            for (s32 i = 0; i < available; ++i) {
                // For canonical indices 0..7 and i in 0..6, the original
                // signed remainder expression is nonnegative and equals & 7.
                const u32 ring_slot = static_cast<u32>(slot_index - i + 8) & 7u;
                volatile u8* const ring_record =
                    reinterpret_cast<volatile u8*>(source_words) +
                    (ring_slot << 4) + 0x28;
                volatile u8* const output_record = output_bytes +
                    (static_cast<u32>(i) << 4);
                auto* const ring_words = reinterpret_cast<volatile u32*>(ring_record);
                auto* const output_words = reinterpret_cast<volatile u32*>(output_record);
                auto* const ring_halfwords = reinterpret_cast<volatile u16*>(ring_record + 0x0C);
                auto* const output_halfwords = reinterpret_cast<volatile u16*>(output_record + 0x0C);
                output_words[0] = ring_words[0];
                output_words[1] = ring_words[1];
                output_words[2] = ring_words[2];
                output_halfwords[0] = ring_halfwords[0];
                output_halfwords[1] = ring_halfwords[1];
            }
        }

        const s32 check_index = static_cast<s32>(source_words[4]);
        const u32 check_pair0_low = source_words[0];
        const u32 check_pair0_high = source_words[1];
        const u32 check_pair1_low = source_words[2];
        const u32 check_pair1_high = source_words[3];
        if (check_index != effective_index || check_pair0_low != pair0_low ||
            check_pair0_high != pair0_high || check_pair1_low != pair1_low ||
            check_pair1_high != pair1_high) {
            continue;
        }

        *count = available;
        cursor[1] = pair0_high;
        cursor[0] = pair0_low;
        *index = static_cast<u32>(slot_index);
        return reinterpret_cast<u8*>(index_inout);
    }
}

// DECOMP_FUNC(0x002cfff8, 500)
extern "C" u32 __h18_lift_002cfff8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cfff8");
extern "C" u32 __h18_lift_002cfff8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) + (0x5400u);
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    r3 = (r3) + (0x358u);
    r12 = 0x0u;
    r5 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002d0080; }
    r2 = (r5) & (0x1u);
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r4 = 0x0u;
    if (!Z) { goto L_002d0030; }
    r6 = 0x5788u;
    r4 = 0x1u;
    _cfg_wr8((r6 + r0), r12);
L_002d0030:;
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_002d0080; }
L_002d0038:;
    r5 = (r4) + (0x1u);
    r6 = (r4) + ((r4 << 1u));
    r4 = (r6) + ((r4 << 3u));
    r6 = (r5) + ((r5 << 1u));
    r4 = (r0) + ((r4 << 2u));
    r6 = (r6) + ((r5 << 3u));
    r4 = (r4) + (0x5400u);
    r6 = (r0) + ((r6 << 2u));
    r4 = (r4) + (0x388u);
    r6 = (r6) + (0x5400u);
    r6 = (r6) + (0x388u);
    _cfg_wr8(r4, r12);
    r4 = (r5) + (0x1u);
    _cfg_wr8(r6, r12);
    r5 = _cfg_rd32(r3);
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002d0038; }
L_002d0080:;
    r4 = _cfg_rd32(r3);
    r8 = 0x1u;
    r2 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = _cfg_rd16(r1); }
    if (Z || (N != V)) { goto L_002d0138; }
L_002d0098:;
    r5 = (r2) + ((r2 << 1u));
    r7 = 0x5760u;
    r5 = (r5) + ((r2 << 3u));
    r5 = (r0) + ((r5 << 2u));
    r7 = _cfg_rd16((r7 + r5));
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    if (!Z) { goto L_002d012c; }
    r7 = (r5) + (0x5400u);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_rd32((r7 + 0x368u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_002d012c; }
    s[0] = _cfg_rd32((r7 + 0x36cu));
    s[1] = _cfg_rd32((r1 + 0xcu));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_002d012c; }
    s[0] = _cfg_rd32((r7 + 0x370u));
    s[1] = _cfg_rd32((r1 + 0x10u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_002d012c; }
    r3 = (r2) + ((r2 << 1u));
    r3 = (r3) + ((r2 << 3u));
    r2 = (r5) + (0x5700u);
    r0 = (r0) + ((r3 << 2u));
    r0 = (r0) + (0x5400u);
    r0 = (r0) + (0x378u);
    r5 = (r5) + (0x5400u);
    _cfg_wr8(r0, r8);
    r0 = _cfg_rd16((r1 + 0x6u));
    r5 = (r5) + (0x37cu);
    _cfg_wr16((r2 + 0x66u), r0);
    r0 = _cfg_rd32(r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002d012c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002d0098; }
L_002d0138:;
    r2 = (r4) + ((r4 << 1u));
    r2 = (r2) + ((r4 << 3u));
    r5 = _cfg_rd16(r1);
    r0 = (r0) + ((r2 << 2u));
    r2 = (r0) + (0x5700u);
    _cfg_wr16((r2 + 0x60u), r5);
    r5 = _cfg_rd16((r1 + 0x2u));
    _cfg_wr16((r2 + 0x62u), r5);
    r5 = _cfg_rd16((r1 + 0x4u));
    _cfg_wr16((r2 + 0x64u), r5);
    r5 = _cfg_rd16((r1 + 0x6u));
    _cfg_wr16((r2 + 0x66u), r5);
    r5 = _cfg_rd32((r1 + 0x8u));
    r2 = (r0) + (0x5400u);
    _cfg_wr32((r2 + 0x368u), r5);
    r5 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r2 + 0x36cu), r5);
    r5 = _cfg_rd32((r1 + 0x10u));
    _cfg_wr32((r2 + 0x370u), r5);
    r6 = _cfg_rd32((r1 + 0x14u));
    r5 = (r0) + (0x5400u);
    r1 = (r0) + (0x5400u);
    r5 = (r5) + (0x374u);
    r2 = (r0) + (0x5400u);
    r1 = (r1) + (0x378u);
    r2 = (r2) + (0x388u);
    r0 = (r0) + (0x5400u);
    _cfg_wr32(r5, r6);
    r0 = (r0) + (0x37cu);
    _cfg_wr8(r1, r8);
    _cfg_wr8(r2, r12);
    _cfg_wr32(r0, r4);
    r0 = _cfg_rd32(r3);
    r1 = (r0) + (0x1u);
    _cfg_wr32(r3, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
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

// DECOMP_FUNC(0x0035bd64, 552)
extern "C" u32 __h18_lift_0035bd64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035bd64");
extern "C" u32 __h18_lift_0035bd64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0035bda4; }
    r12 = _cfg_rd32(r1);
    r3 = 0x0u;
    r2 = 0x7bu;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr16((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = r3;
    return r0;
L_0035bda4:;
    r2 = (r0) + (0x10u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    _cfg_wr32((r0 + 0x10u), r2);
    if (Z) { goto L_0035bf54; }
    r12 = _cfg_rd32((r0 + 0xcu));
    r7 = (~(0x0u));
    r2 = (r12) + ((r2 << 1u));
    r2 = _cfg_rd16(r2);
    r2 = (r2) - (0x30u);
    (void)_cfg_sub_f(r2, 0xau, N, Z, C, V);
    if (!C) { r2 = 0x0u; }
    if (C) { goto L_0035bf54; }
L_0035bddc:;
    r5 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (Z) { goto L_0035be24; }
    r3 = (r12) + ((r5 << 1u));
    r3 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r3, 0x30u, N, Z, C, V);
    if (!C) { goto L_0035be24; }
    (void)_cfg_sub_f(r3, 0x39u, N, Z, C, V);
    if (C && !Z) { goto L_0035be24; }
    r2 = (r2) + ((r2 << 2u));
    r2 = (r2 << 1u);
    r2 = (r2) - (0x30u);
    r2 = (r2) + (r3);
    (void)_cfg_sub_f(r2, 0x10000u, N, Z, C, V);
    if (N != V) { r3 = (r5) + (0x1u); }
    if (N != V) { _cfg_wr32((r0 + 0x10u), r3); }
    if (N != V) { goto L_0035bddc; }
    goto L_0035bf54;
L_0035be24:;
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, r4, N, Z, C, V); }
    if (Z) { goto L_0035bf54; }
    r3 = (r12) + ((r5 << 1u));
    r8 = 0xeu;
    r3 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r3, 0x7du, N, Z, C, V);
    if (Z) { goto L_0035bee0; }
    (void)_cfg_sub_f(r3, 0x2cu, N, Z, C, V);
    if (!Z) { goto L_0035bf54; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    _cfg_wr32((r0 + 0x10u), r5);
    if (Z) { goto L_0035bf54; }
    r3 = (r12) + ((r5 << 1u));
    r3 = _cfg_rd16(r3);
    r3 = (r3) - (0x30u);
    (void)_cfg_sub_f(r3, 0xau, N, Z, C, V);
    if (!C) { r3 = 0x0u; }
    if (C) { goto L_0035beb4; }
L_0035be74:;
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (Z) { goto L_0035beb8; }
    r6 = (r12) + ((r5 << 1u));
    r6 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r6, 0x30u, N, Z, C, V);
    if (!C) { goto L_0035beb8; }
    (void)_cfg_sub_f(r6, 0x39u, N, Z, C, V);
    if (C && !Z) { goto L_0035beb8; }
    r3 = (r3) + ((r3 << 2u));
    r3 = (r3 << 1u);
    r3 = (r3) - (0x30u);
    r3 = (r3) + (r6);
    (void)_cfg_sub_f(r3, 0x10000u, N, Z, C, V);
    if (N != V) { r5 = (r5) + (0x1u); }
    if (N != V) { _cfg_wr32((r0 + 0x10u), r5); }
    if (N != V) { goto L_0035be74; }
L_0035beb4:;
    r3 = r7;
L_0035beb8:;
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (Z) { goto L_0035bf54; }
    (void)_cfg_add_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_0035bf44; }
    r12 = (r12) + ((r5 << 1u));
    r12 = _cfg_rd16(r12);
    (void)_cfg_sub_f(r12, 0x7du, N, Z, C, V);
    if (!Z) { goto L_0035bf54; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_0035bf08; }
L_0035bee0:;
    r3 = _cfg_rd32(r1);
    _cfg_wr16((r3 + 0xau), r2);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0x8u), r8);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x0u;
    return r0;
L_0035bf08:;
    /* nop/hint */
    if (N == V) { goto L_0035bf54; }
    r12 = _cfg_rd32(r1);
    r4 = 0x10u;
    _cfg_wr16((r12 + 0xau), r2);
    r2 = _cfg_rd32(r1);
    _cfg_wr16((r2 + 0xcu), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0x8u), r4);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x0u;
    return r0;
L_0035bf44:;
    r3 = (r12) + ((r5 << 1u));
    r3 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r3, 0x7du, N, Z, C, V);
    if (Z) { goto L_0035bf60; }
L_0035bf54:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x3u;
    return r0;
L_0035bf60:;
    r3 = _cfg_rd32(r1);
    r12 = 0xfu;
    _cfg_wr16((r3 + 0xau), r2);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0x8u), r12);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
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

// DECOMP_FUNC(0x003f6fe0, 608)
extern "C" u32 func_003f6fe0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r1 = r2;
    r3 = r2;
L_003f6ff0:;
    r12 = _cfg_rd8s((r0 + r3));
    (void)_cfg_sub_f(r12, 0x3au, N, Z, C, V);
    if (Z) { goto L_003f7024; }
    r5 = (((r1 << 8u)) >= 32u ? 0u : ((r5) << (((r1 << 8u)) & 31u)));
    r1 = (((r2 >> 24u)) >= 32u ? 0u : ((r1) >> (((r2 >> 24u)) & 31u)));
    r3 = (r3) + (0x1u);
    r1 = (r1) | (r5);
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    r2 = (r12) | ((r2 << 8u));
    r1 = (r1) | (_cfg_asr32(r12, 31u));
    if (N != V) { goto L_003f6ff0; }
    r2 = 0x0u;
    r1 = r2;
L_003f7024:;
    r0 = (r2) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r3 = 0x4d43e0u; }
    if (!Z) { r12 = 0x0u; }
    if (Z) { goto L_003f7090; }
L_003f7034:;
    r4 = (r3) + ((r12 << 4u));
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r6 = (r2) ^ (r0);
    r0 = (r1) ^ (r5);
    r0 = (r0) | (r6); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_003f7054; }
    r0 = (r3) + ((r12 << 4u));
    goto L_003f7074;
L_003f7054:;
    r5 = _cfg_rd32((r4 + 0x10u));
    r4 = (r4 + 0x10u);
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = (r2) ^ (r5);
    r0 = (r0) ^ (r1);
    r0 = (r0) | (r4); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_003f7084; }
    r0 = (r3) + ((r12 << 4u));
    r0 = (r0) + (0x10u);
L_003f7074:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { goto L_003f7094; }
    goto L_003f7090;
L_003f7084:;
    r12 = (r12) + (0x2u);
    (void)_cfg_sub_f(r12, 0x20u, N, Z, C, V);
    if (N != V) { goto L_003f7034; }
L_003f7090:;
    r0 = 0x0u;
L_003f7094:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002acd38, 1828)
extern "C" u32 __h18_lift_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002acd38");
extern "C" u32 __h18_lift_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
L_002acd38:;
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (C && !Z) { goto L_002ace00; }
    if (Z) { goto L_002acdec; }
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (C && !Z) { goto L_002acd84; }
    if (Z) { goto L_002acdb8; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!C) { goto L_002acd70; }
    if (Z) { goto L_002acdac; }
    { u32 _a = r1; u32 _wb = (r1 + 0x2u); r2 = _cfg_rd16(_a); r1 = _wb; }
    { u32 _a = r1; u32 _wb = (r1 + 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; }
    _cfg_wr16(r0, r2);
    r0 = (r0 + 0x2u);
    _cfg_wr8(r0, r3);
    r0 = (r0 + 0x1u);
    return r0;
L_002acd70:;
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!C) { goto L_002acd80; }
    { u32 _a = r1; u32 _wb = (r1 + 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; }
    _cfg_wr8(r0, r3);
    r0 = (r0 + 0x1u);
L_002acd80:;
    return r0;
L_002acd84:;
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    if (Z) { goto L_002acdd8; }
    if (!C) { goto L_002acdc4; }
    { u32 _a = r1; u32 _wb = (r1 + 0x4u); r2 = _cfg_rd32(_a); r1 = _wb; }
    { u32 _a = r1; u32 _wb = (r1 + 0x2u); r3 = _cfg_rd16(_a); r1 = _wb; }
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    { u32 _a = r1; u32 _wb = (r1 + 0x1u); r12 = _cfg_rd8(_a); r1 = _wb; }
    _cfg_wr16(r0, r3);
    r0 = (r0 + 0x2u);
    _cfg_wr8(r0, r12);
    r0 = (r0 + 0x1u);
    return r0;
L_002acdac:;
    { u32 _a = r1; u32 _wb = (r1 + 0x2u); r3 = _cfg_rd16(_a); r1 = _wb; }
    _cfg_wr16(r0, r3);
    r0 = (r0 + 0x2u);
    return r0;
L_002acdb8:;
    { u32 _a = r1; u32 _wb = (r1 + 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; }
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    return r0;
L_002acdc4:;
    { u32 _a = r1; u32 _wb = (r1 + 0x4u); r2 = _cfg_rd32(_a); r1 = _wb; }
    { u32 _a = r1; u32 _wb = (r1 + 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; }
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr8(r0, r3);
    r0 = (r0 + 0x1u);
    return r0;
L_002acdd8:;
    { u32 _a = r1; u32 _wb = (r1 + 0x4u); r2 = _cfg_rd32(_a); r1 = _wb; }
    { u32 _a = r1; u32 _wb = (r1 + 0x2u); r3 = _cfg_rd16(_a); r1 = _wb; }
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr16(r0, r3);
    r0 = (r0 + 0x2u);
    return r0;
L_002acdec:;
    { u32 _a = r1; u32 _wb = (r1 + 0x4u); r2 = _cfg_rd32(_a); r1 = _wb; }
    { u32 _a = r1; u32 _wb = (r1 + 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; }
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    return r0;
L_002ace00:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r2 = (r2) - (0x1u); }
    if (!Z) { { u32 _a = r1; u32 _wb = (r1 + 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8(r0, r3); r0 = (r0 + 0x1u); }
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { r2 = (r2) - (0x2u); }
    if (!Z) { { u32 _a = r1; u32 _wb = (r1 + 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { { u32 _a = r1; u32 _wb = (r1 + 0x1u); r12 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8(r0, r3); r0 = (r0 + 0x1u); }
    if (!Z) { _cfg_wr8(r0, r12); r0 = (r0 + 0x1u); }
    r3 = (r0) & (0x3u); _cfg_logic_f(r3, N, Z);
    if (!Z) { goto L_002ace98; }
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (!C) { goto L_002ace58; }
L_002ace3c:;
    { u32 _b = r1;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    r7 = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    { u32 _b = r1;
    r8 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    lr = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    /* nop/hint */
    r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r7);
    r0 = _b + 16u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    _cfg_wr32(_b + 12u, lr);
    r0 = _b + 16u;
    }
    if (C) { goto L_002ace3c; }
L_002ace58:;
    r12 = (r2 << 28u); _cfg_logic_f(r12, N, Z);
    if (C) { { u32 _b = r1; r3 = _cfg_rd32(_b + 0u); r4 = _cfg_rd32(_b + 4u); r12 = _cfg_rd32(_b + 8u); lr = _cfg_rd32(_b + 12u); r1 = _b + 16u; } }
    if (C) { { u32 _b = r0; _cfg_wr32(_b + 0u, r3); _cfg_wr32(_b + 4u, r4); _cfg_wr32(_b + 8u, r12); _cfg_wr32(_b + 12u, lr); r0 = _b + 16u; } }
    if (N) { { u32 _b = r1; r3 = _cfg_rd32(_b + 0u); r4 = _cfg_rd32(_b + 4u); r1 = _b + 8u; } }
    if (N) { { u32 _b = r0; _cfg_wr32(_b + 0u, r3); _cfg_wr32(_b + 4u, r4); r0 = _b + 8u; } }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r12 = (r2 << 30u); _cfg_logic_f(r12, N, Z);
    if (C) { { u32 _a = r1; u32 _wb = (r1 + 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; } }
    if (C) { _cfg_wr32(r0, r3); r0 = (r0 + 0x4u); }
    if (Z) { return r0; }
    r2 = (r2 << 31u); _cfg_logic_f(r2, N, Z);
    if (C) { { u32 _a = r1; u32 _wb = (r1 + 0x2u); r3 = _cfg_rd16(_a); r1 = _wb; } }
    if (N) { { u32 _a = r1; u32 _wb = (r1 + 0x1u); r2 = _cfg_rd8(_a); r1 = _wb; } }
    if (C) { _cfg_wr16(r0, r3); r0 = (r0 + 0x2u); }
    if (N) { _cfg_wr8(r0, r2); r0 = (r0 + 0x1u); }
    return r0;
L_002ace98:;
    r0 = (r0) & ~(0x3u);
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (Z) { goto L_002acf44; }
    if (C && !Z) { goto L_002acfe0; }
    r12 = _cfg_rd32(r0);
    r12 = (r12 << 24u);
    r12 = (r12 >> 24u);
    r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (N != V) { goto L_002acf14; }
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
L_002acec0:;
    if (N == V) { { u32 _b = r1; r4 = _cfg_rd32(_b + 0u); r5 = _cfg_rd32(_b + 4u); r6 = _cfg_rd32(_b + 8u); r7 = _cfg_rd32(_b + 12u); r8 = _cfg_rd32(_b + 16u); r9 = _cfg_rd32(_b + 20u); r10 = _cfg_rd32(_b + 24u); lr = _cfg_rd32(_b + 28u); r1 = _b + 32u; } }
    if (N == V) { r3 = (r4 >> 24u); }
    if (N == V) { r4 = (r12) | ((r4 << 8u)); }
    if (N == V) { r12 = (r5 >> 24u); }
    if (N == V) { r5 = (r3) | ((r5 << 8u)); }
    if (N == V) { r3 = (r6 >> 24u); }
    if (N == V) { r6 = (r12) | ((r6 << 8u)); }
    if (N == V) { r12 = (r7 >> 24u); }
    if (N == V) { r7 = (r3) | ((r7 << 8u)); }
    if (N == V) { r3 = (r8 >> 24u); }
    if (N == V) { r8 = (r12) | ((r8 << 8u)); }
    if (N == V) { r12 = (r9 >> 24u); }
    if (N == V) { r9 = (r3) | ((r9 << 8u)); }
    if (N == V) { r3 = (r10 >> 24u); }
    if (N == V) { r10 = (r12) | ((r10 << 8u)); }
    if (N == V) { r12 = (lr >> 24u); }
    if (N == V) { lr = (r3) | ((lr << 8u)); }
    if (N == V) { { u32 _b = r0; _cfg_wr32(_b + 0u, r4); _cfg_wr32(_b + 4u, r5); _cfg_wr32(_b + 8u, r6); _cfg_wr32(_b + 12u, r7); _cfg_wr32(_b + 16u, r8); _cfg_wr32(_b + 20u, r9); _cfg_wr32(_b + 24u, r10); _cfg_wr32(_b + 28u, lr); r0 = _b + 32u; } }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V); }
    if (N == V) { goto L_002acec0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
L_002acf14:;
    r2 = (r2) + (0x20u);
    r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V);
L_002acf1c:;
    if (N == V) { { u32 _a = r1; u32 _wb = (r1 + 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; } }
    if (N == V) { r12 = (r12) | ((r3 << 8u)); }
    if (N == V) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    if (N == V) { r12 = (r3 >> 24u); }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V); }
    if (N == V) { goto L_002acf1c; }
    r2 = (r2) + (0x4u);
    r1 = (r1) - (0x1u);
    r2 = (r2) + (0x1u);
    goto L_002ad078;
L_002acf44:;
    r12 = _cfg_rd32(r0);
    r12 = (r12 << 16u);
    r12 = (r12 >> 16u);
    r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (N != V) { goto L_002acfb0; }
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
L_002acf5c:;
    if (N == V) { { u32 _b = r1; r4 = _cfg_rd32(_b + 0u); r5 = _cfg_rd32(_b + 4u); r6 = _cfg_rd32(_b + 8u); r7 = _cfg_rd32(_b + 12u); r8 = _cfg_rd32(_b + 16u); r9 = _cfg_rd32(_b + 20u); r10 = _cfg_rd32(_b + 24u); lr = _cfg_rd32(_b + 28u); r1 = _b + 32u; } }
    if (N == V) { r3 = (r4 >> 16u); }
    if (N == V) { r4 = (r12) | ((r4 << 16u)); }
    if (N == V) { r12 = (r5 >> 16u); }
    if (N == V) { r5 = (r3) | ((r5 << 16u)); }
    if (N == V) { r3 = (r6 >> 16u); }
    if (N == V) { r6 = (r12) | ((r6 << 16u)); }
    if (N == V) { r12 = (r7 >> 16u); }
    if (N == V) { r7 = (r3) | ((r7 << 16u)); }
    if (N == V) { r3 = (r8 >> 16u); }
    if (N == V) { r8 = (r12) | ((r8 << 16u)); }
    if (N == V) { r12 = (r9 >> 16u); }
    if (N == V) { r9 = (r3) | ((r9 << 16u)); }
    if (N == V) { r3 = (r10 >> 16u); }
    if (N == V) { r10 = (r12) | ((r10 << 16u)); }
    if (N == V) { r12 = (lr >> 16u); }
    if (N == V) { lr = (r3) | ((lr << 16u)); }
    if (N == V) { { u32 _b = r0; _cfg_wr32(_b + 0u, r4); _cfg_wr32(_b + 4u, r5); _cfg_wr32(_b + 8u, r6); _cfg_wr32(_b + 12u, r7); _cfg_wr32(_b + 16u, r8); _cfg_wr32(_b + 20u, r9); _cfg_wr32(_b + 24u, r10); _cfg_wr32(_b + 28u, lr); r0 = _b + 32u; } }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V); }
    if (N == V) { goto L_002acf5c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
L_002acfb0:;
    r2 = (r2) + (0x20u);
    r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V);
L_002acfb8:;
    if (N == V) { { u32 _a = r1; u32 _wb = (r1 + 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; } }
    if (N == V) { r12 = (r12) | ((r3 << 16u)); }
    if (N == V) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    if (N == V) { r12 = (r3 >> 16u); }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V); }
    if (N == V) { goto L_002acfb8; }
    r2 = (r2) + (0x4u);
    r1 = (r1) - (0x2u);
    r2 = (r2) + (0x2u);
    goto L_002ad078;
L_002acfe0:;
    r12 = _cfg_rd32(r0);
    r12 = (r12 << 8u);
    r12 = (r12 >> 8u);
    r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (N != V) { goto L_002ad04c; }
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
L_002acff8:;
    if (N == V) { { u32 _b = r1; r4 = _cfg_rd32(_b + 0u); r5 = _cfg_rd32(_b + 4u); r6 = _cfg_rd32(_b + 8u); r7 = _cfg_rd32(_b + 12u); r8 = _cfg_rd32(_b + 16u); r9 = _cfg_rd32(_b + 20u); r10 = _cfg_rd32(_b + 24u); lr = _cfg_rd32(_b + 28u); r1 = _b + 32u; } }
    if (N == V) { r3 = (r4 >> 8u); }
    if (N == V) { r4 = (r12) | ((r4 << 24u)); }
    if (N == V) { r12 = (r5 >> 8u); }
    if (N == V) { r5 = (r3) | ((r5 << 24u)); }
    if (N == V) { r3 = (r6 >> 8u); }
    if (N == V) { r6 = (r12) | ((r6 << 24u)); }
    if (N == V) { r12 = (r7 >> 8u); }
    if (N == V) { r7 = (r3) | ((r7 << 24u)); }
    if (N == V) { r3 = (r8 >> 8u); }
    if (N == V) { r8 = (r12) | ((r8 << 24u)); }
    if (N == V) { r12 = (r9 >> 8u); }
    if (N == V) { r9 = (r3) | ((r9 << 24u)); }
    if (N == V) { r3 = (r10 >> 8u); }
    if (N == V) { r10 = (r12) | ((r10 << 24u)); }
    if (N == V) { r12 = (lr >> 8u); }
    if (N == V) { lr = (r3) | ((lr << 24u)); }
    if (N == V) { { u32 _b = r0; _cfg_wr32(_b + 0u, r4); _cfg_wr32(_b + 4u, r5); _cfg_wr32(_b + 8u, r6); _cfg_wr32(_b + 12u, r7); _cfg_wr32(_b + 16u, r8); _cfg_wr32(_b + 20u, r9); _cfg_wr32(_b + 24u, r10); _cfg_wr32(_b + 28u, lr); r0 = _b + 32u; } }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V); }
    if (N == V) { goto L_002acff8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
L_002ad04c:;
    r2 = (r2) + (0x20u);
    r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V);
L_002ad054:;
    if (N == V) { { u32 _a = r1; u32 _wb = (r1 + 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; } }
    if (N == V) { r12 = (r12) | ((r3 << 24u)); }
    if (N == V) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    if (N == V) { r12 = (r3 >> 8u); }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V); }
    if (N == V) { goto L_002ad054; }
    r2 = (r2) + (0x4u);
    r1 = (r1) - (0x3u);
    r2 = (r2) + (0x3u);
L_002ad078:;
    _cfg_logic_f((r2) & (0x4u), N, Z);
    if (!Z) { { u32 _a = r1; u32 _wb = (r1 + 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { { u32 _a = r1; u32 _wb = (r1 + 0x1u); r12 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8(r0, r3); r0 = (r0 + 0x1u); }
    if (!Z) { _cfg_wr8(r0, r12); r0 = (r0 + 0x1u); }
    if (!Z) { { u32 _a = r1; u32 _wb = (r1 + 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { { u32 _a = r1; u32 _wb = (r1 + 0x1u); r12 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8(r0, r3); r0 = (r0 + 0x1u); }
    if (!Z) { _cfg_wr8(r0, r12); r0 = (r0 + 0x1u); }
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { { u32 _a = r1; u32 _wb = (r1 + 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { { u32 _a = r1; u32 _wb = (r1 + 0x1u); r12 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8(r0, r3); r0 = (r0 + 0x1u); }
    if (!Z) { _cfg_wr8(r0, r12); r0 = (r0 + 0x1u); }
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (!Z) { { u32 _a = r1; u32 _wb = (r1 + 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8(r0, r3); r0 = (r0 + 0x1u); }
    return r0;
    r3 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!C || Z) { goto L_002acd38; }
    r0 = (r0) + (r2);
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (C && !Z) { goto L_002ad19c; }
    if (Z) { goto L_002ad188; }
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (C && !Z) { goto L_002ad120; }
    if (Z) { goto L_002ad154; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!C) { goto L_002ad10c; }
    if (Z) { goto L_002ad148; }
    { u32 _a = (r1 - 0x2u); u32 _wb = (r1 - 0x2u); r2 = _cfg_rd16(_a); r1 = _wb; }
    { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; }
    _cfg_wr16((r0 - 0x2u), r2);
    r0 = (r0 - 0x2u);
    _cfg_wr8((r0 - 0x1u), r3);
    r0 = (r0 - 0x1u);
    return r0;
L_002ad10c:;
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!C) { goto L_002ad11c; }
    { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; }
    _cfg_wr8((r0 - 0x1u), r3);
    r0 = (r0 - 0x1u);
L_002ad11c:;
    return r0;
L_002ad120:;
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    if (Z) { goto L_002ad174; }
    if (!C) { goto L_002ad160; }
    { u32 _a = (r1 - 0x4u); u32 _wb = (r1 - 0x4u); r2 = _cfg_rd32(_a); r1 = _wb; }
    { u32 _a = (r1 - 0x2u); u32 _wb = (r1 - 0x2u); r3 = _cfg_rd16(_a); r1 = _wb; }
    _cfg_wr32((r0 - 0x4u), r2);
    r0 = (r0 - 0x4u);
    { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r12 = _cfg_rd8(_a); r1 = _wb; }
    _cfg_wr16((r0 - 0x2u), r3);
    r0 = (r0 - 0x2u);
    _cfg_wr8((r0 - 0x1u), r12);
    r0 = (r0 - 0x1u);
    return r0;
L_002ad148:;
    { u32 _a = (r1 - 0x2u); u32 _wb = (r1 - 0x2u); r3 = _cfg_rd16(_a); r1 = _wb; }
    _cfg_wr16((r0 - 0x2u), r3);
    r0 = (r0 - 0x2u);
    return r0;
L_002ad154:;
    { u32 _a = (r1 - 0x4u); u32 _wb = (r1 - 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; }
    _cfg_wr32((r0 - 0x4u), r3);
    r0 = (r0 - 0x4u);
    return r0;
L_002ad160:;
    { u32 _a = (r1 - 0x4u); u32 _wb = (r1 - 0x4u); r2 = _cfg_rd32(_a); r1 = _wb; }
    { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; }
    _cfg_wr32((r0 - 0x4u), r2);
    r0 = (r0 - 0x4u);
    _cfg_wr8((r0 - 0x1u), r3);
    r0 = (r0 - 0x1u);
    return r0;
L_002ad174:;
    { u32 _a = (r1 - 0x4u); u32 _wb = (r1 - 0x4u); r2 = _cfg_rd32(_a); r1 = _wb; }
    { u32 _a = (r1 - 0x2u); u32 _wb = (r1 - 0x2u); r3 = _cfg_rd16(_a); r1 = _wb; }
    _cfg_wr32((r0 - 0x4u), r2);
    r0 = (r0 - 0x4u);
    _cfg_wr16((r0 - 0x2u), r3);
    r0 = (r0 - 0x2u);
    return r0;
L_002ad188:;
    { u32 _a = (r1 - 0x4u); u32 _wb = (r1 - 0x4u); r2 = _cfg_rd32(_a); r1 = _wb; }
    { u32 _a = (r1 - 0x4u); u32 _wb = (r1 - 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; }
    _cfg_wr32((r0 - 0x4u), r2);
    r0 = (r0 - 0x4u);
    _cfg_wr32((r0 - 0x4u), r3);
    r0 = (r0 - 0x4u);
    return r0;
L_002ad19c:;
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { r2 = (r2) - (0x2u); }
    if (!Z) { { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r12 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8((r0 - 0x1u), r3); r0 = (r0 - 0x1u); }
    if (!Z) { _cfg_wr8((r0 - 0x1u), r12); r0 = (r0 - 0x1u); }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r2 = (r2) - (0x1u); }
    if (!Z) { { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8((r0 - 0x1u), r3); r0 = (r0 - 0x1u); }
    r3 = (r0) & (0x3u); _cfg_logic_f(r3, N, Z);
    if (!Z) { goto L_002ad234; }
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (!C) { goto L_002ad1f4; }
L_002ad1d8:;
    { u32 _b = r1;
    r4 = _cfg_rd32(_b - 16u);
    r5 = _cfg_rd32(_b - 12u);
    r6 = _cfg_rd32(_b - 8u);
    r7 = _cfg_rd32(_b - 4u);
    r1 = _b - 16u;
    }
    { u32 _b = r1;
    r8 = _cfg_rd32(_b - 16u);
    r9 = _cfg_rd32(_b - 12u);
    r10 = _cfg_rd32(_b - 8u);
    lr = _cfg_rd32(_b - 4u);
    r1 = _b - 16u;
    }
    /* nop/hint */
    r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b - 16u, r4);
    _cfg_wr32(_b - 12u, r5);
    _cfg_wr32(_b - 8u, r6);
    _cfg_wr32(_b - 4u, r7);
    r0 = _b - 16u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b - 16u, r8);
    _cfg_wr32(_b - 12u, r9);
    _cfg_wr32(_b - 8u, r10);
    _cfg_wr32(_b - 4u, lr);
    r0 = _b - 16u;
    }
    if (C) { goto L_002ad1d8; }
L_002ad1f4:;
    r12 = (r2 << 28u); _cfg_logic_f(r12, N, Z);
    if (C) { { u32 _b = r1; r3 = _cfg_rd32(_b - 16u); r4 = _cfg_rd32(_b - 12u); r12 = _cfg_rd32(_b - 8u); lr = _cfg_rd32(_b - 4u); r1 = _b - 16u; } }
    if (C) { { u32 _b = r0; _cfg_wr32(_b - 16u, r3); _cfg_wr32(_b - 12u, r4); _cfg_wr32(_b - 8u, r12); _cfg_wr32(_b - 4u, lr); r0 = _b - 16u; } }
    if (N) { { u32 _b = r1; r3 = _cfg_rd32(_b - 8u); r4 = _cfg_rd32(_b - 4u); r1 = _b - 8u; } }
    if (N) { { u32 _b = r0; _cfg_wr32(_b - 8u, r3); _cfg_wr32(_b - 4u, r4); r0 = _b - 8u; } }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r12 = (r2 << 30u); _cfg_logic_f(r12, N, Z);
    if (C) { { u32 _a = (r1 - 0x4u); u32 _wb = (r1 - 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; } }
    if (C) { _cfg_wr32((r0 - 0x4u), r3); r0 = (r0 - 0x4u); }
    if (Z) { return r0; }
    r2 = (r2 << 31u); _cfg_logic_f(r2, N, Z);
    if (C) { { u32 _a = (r1 - 0x2u); u32 _wb = (r1 - 0x2u); r3 = _cfg_rd16(_a); r1 = _wb; } }
    if (N) { r2 = _cfg_rd8((r1 - 0x1u)); }
    if (C) { _cfg_wr16((r0 - 0x2u), r3); r0 = (r0 - 0x2u); }
    if (N) { _cfg_wr8((r0 - 0x1u), r2); }
    return r0;
L_002ad234:;
    r0 = (r0) & ~(0x3u);
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (Z) { goto L_002ad2e0; }
    if (C && !Z) { goto L_002ad37c; }
    r12 = _cfg_rd32(r0);
    r12 = (r12 >> 8u);
    r12 = (r12 << 8u);
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
L_002ad258:;
    if (N == V) { { u32 _b = r1; r4 = _cfg_rd32(_b - 32u); r5 = _cfg_rd32(_b - 28u); r6 = _cfg_rd32(_b - 24u); r7 = _cfg_rd32(_b - 20u); r8 = _cfg_rd32(_b - 16u); r9 = _cfg_rd32(_b - 12u); r10 = _cfg_rd32(_b - 8u); lr = _cfg_rd32(_b - 4u); r1 = _b - 32u; } }
    if (N == V) { r3 = (lr << 8u); }
    if (N == V) { lr = (r12) | ((lr >> 24u)); }
    if (N == V) { r12 = (r10 << 8u); }
    if (N == V) { r10 = (r3) | ((r10 >> 24u)); }
    if (N == V) { r3 = (r9 << 8u); }
    if (N == V) { r9 = (r12) | ((r9 >> 24u)); }
    if (N == V) { r12 = (r8 << 8u); }
    if (N == V) { r8 = (r3) | ((r8 >> 24u)); }
    if (N == V) { r3 = (r7 << 8u); }
    if (N == V) { r7 = (r12) | ((r7 >> 24u)); }
    if (N == V) { r12 = (r6 << 8u); }
    if (N == V) { r6 = (r3) | ((r6 >> 24u)); }
    if (N == V) { r3 = (r5 << 8u); }
    if (N == V) { r5 = (r12) | ((r5 >> 24u)); }
    if (N == V) { r12 = (r4 << 8u); }
    if (N == V) { r4 = (r3) | ((r4 >> 24u)); }
    if (N == V) { { u32 _b = r0; _cfg_wr32(_b - 28u, r4); _cfg_wr32(_b - 24u, r5); _cfg_wr32(_b - 20u, r6); _cfg_wr32(_b - 16u, r7); _cfg_wr32(_b - 12u, r8); _cfg_wr32(_b - 8u, r9); _cfg_wr32(_b - 4u, r10); _cfg_wr32(_b + 0u, lr); r0 = _b - 32u; } }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V); }
    if (N == V) { goto L_002ad258; }
    r2 = (r2) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V);
L_002ad2b4:;
    if (N == V) { { u32 _a = (r1 - 0x4u); u32 _wb = (r1 - 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; } }
    if (N == V) { r12 = (r12) | ((r3 >> 24u)); }
    if (N == V) { _cfg_wr32(r0, r12); r0 = (r0 - 0x4u); }
    if (N == V) { r12 = (r3 << 8u); }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V); }
    if (N == V) { goto L_002ad2b4; }
    r2 = (r2) + (0x4u);
    r0 = (r0) + (0x4u);
    r1 = (r1) + (0x3u);
    r2 = (r2) + (0x3u);
    goto L_002ad414;
L_002ad2e0:;
    r12 = _cfg_rd32(r0);
    r12 = (r12 >> 16u);
    r12 = (r12 << 16u);
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
L_002ad2f4:;
    if (N == V) { { u32 _b = r1; r4 = _cfg_rd32(_b - 32u); r5 = _cfg_rd32(_b - 28u); r6 = _cfg_rd32(_b - 24u); r7 = _cfg_rd32(_b - 20u); r8 = _cfg_rd32(_b - 16u); r9 = _cfg_rd32(_b - 12u); r10 = _cfg_rd32(_b - 8u); lr = _cfg_rd32(_b - 4u); r1 = _b - 32u; } }
    if (N == V) { r3 = (lr << 16u); }
    if (N == V) { lr = (r12) | ((lr >> 16u)); }
    if (N == V) { r12 = (r10 << 16u); }
    if (N == V) { r10 = (r3) | ((r10 >> 16u)); }
    if (N == V) { r3 = (r9 << 16u); }
    if (N == V) { r9 = (r12) | ((r9 >> 16u)); }
    if (N == V) { r12 = (r8 << 16u); }
    if (N == V) { r8 = (r3) | ((r8 >> 16u)); }
    if (N == V) { r3 = (r7 << 16u); }
    if (N == V) { r7 = (r12) | ((r7 >> 16u)); }
    if (N == V) { r12 = (r6 << 16u); }
    if (N == V) { r6 = (r3) | ((r6 >> 16u)); }
    if (N == V) { r3 = (r5 << 16u); }
    if (N == V) { r5 = (r12) | ((r5 >> 16u)); }
    if (N == V) { r12 = (r4 << 16u); }
    if (N == V) { r4 = (r3) | ((r4 >> 16u)); }
    if (N == V) { { u32 _b = r0; _cfg_wr32(_b - 28u, r4); _cfg_wr32(_b - 24u, r5); _cfg_wr32(_b - 20u, r6); _cfg_wr32(_b - 16u, r7); _cfg_wr32(_b - 12u, r8); _cfg_wr32(_b - 8u, r9); _cfg_wr32(_b - 4u, r10); _cfg_wr32(_b + 0u, lr); r0 = _b - 32u; } }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V); }
    if (N == V) { goto L_002ad2f4; }
    r2 = (r2) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V);
L_002ad350:;
    if (N == V) { { u32 _a = (r1 - 0x4u); u32 _wb = (r1 - 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; } }
    if (N == V) { r12 = (r12) | ((r3 >> 16u)); }
    if (N == V) { _cfg_wr32(r0, r12); r0 = (r0 - 0x4u); }
    if (N == V) { r12 = (r3 << 16u); }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V); }
    if (N == V) { goto L_002ad350; }
    r2 = (r2) + (0x4u);
    r0 = (r0) + (0x4u);
    r1 = (r1) + (0x2u);
    r2 = (r2) + (0x2u);
    goto L_002ad414;
L_002ad37c:;
    r12 = _cfg_rd32(r0);
    r12 = (r12 >> 24u);
    r12 = (r12 << 24u);
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
L_002ad390:;
    if (N == V) { { u32 _b = r1; r4 = _cfg_rd32(_b - 32u); r5 = _cfg_rd32(_b - 28u); r6 = _cfg_rd32(_b - 24u); r7 = _cfg_rd32(_b - 20u); r8 = _cfg_rd32(_b - 16u); r9 = _cfg_rd32(_b - 12u); r10 = _cfg_rd32(_b - 8u); lr = _cfg_rd32(_b - 4u); r1 = _b - 32u; } }
    if (N == V) { r3 = (lr << 24u); }
    if (N == V) { lr = (r12) | ((lr >> 8u)); }
    if (N == V) { r12 = (r10 << 24u); }
    if (N == V) { r10 = (r3) | ((r10 >> 8u)); }
    if (N == V) { r3 = (r9 << 24u); }
    if (N == V) { r9 = (r12) | ((r9 >> 8u)); }
    if (N == V) { r12 = (r8 << 24u); }
    if (N == V) { r8 = (r3) | ((r8 >> 8u)); }
    if (N == V) { r3 = (r7 << 24u); }
    if (N == V) { r7 = (r12) | ((r7 >> 8u)); }
    if (N == V) { r12 = (r6 << 24u); }
    if (N == V) { r6 = (r3) | ((r6 >> 8u)); }
    if (N == V) { r3 = (r5 << 24u); }
    if (N == V) { r5 = (r12) | ((r5 >> 8u)); }
    if (N == V) { r12 = (r4 << 24u); }
    if (N == V) { r4 = (r3) | ((r4 >> 8u)); }
    if (N == V) { { u32 _b = r0; _cfg_wr32(_b - 28u, r4); _cfg_wr32(_b - 24u, r5); _cfg_wr32(_b - 20u, r6); _cfg_wr32(_b - 16u, r7); _cfg_wr32(_b - 12u, r8); _cfg_wr32(_b - 8u, r9); _cfg_wr32(_b - 4u, r10); _cfg_wr32(_b + 0u, lr); r0 = _b - 32u; } }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x20u, N, Z, C, V); }
    if (N == V) { goto L_002ad390; }
    r2 = (r2) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V);
L_002ad3ec:;
    if (N == V) { { u32 _a = (r1 - 0x4u); u32 _wb = (r1 - 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; } }
    if (N == V) { r12 = (r12) | ((r3 >> 8u)); }
    if (N == V) { _cfg_wr32(r0, r12); r0 = (r0 - 0x4u); }
    if (N == V) { r12 = (r3 << 24u); }
    if (N == V) { r2 = _cfg_sub_f(r2, 0x4u, N, Z, C, V); }
    if (N == V) { goto L_002ad3ec; }
    r2 = (r2) + (0x4u);
    r0 = (r0) + (0x4u);
    r1 = (r1) + (0x1u);
    r2 = (r2) + (0x1u);
L_002ad414:;
    _cfg_logic_f((r2) & (0x4u), N, Z);
    if (!Z) { { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r12 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8((r0 - 0x1u), r3); r0 = (r0 - 0x1u); }
    if (!Z) { _cfg_wr8((r0 - 0x1u), r12); r0 = (r0 - 0x1u); }
    if (!Z) { { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r12 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8((r0 - 0x1u), r3); r0 = (r0 - 0x1u); }
    if (!Z) { _cfg_wr8((r0 - 0x1u), r12); r0 = (r0 - 0x1u); }
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r12 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8((r0 - 0x1u), r3); r0 = (r0 - 0x1u); }
    if (!Z) { _cfg_wr8((r0 - 0x1u), r12); r0 = (r0 - 0x1u); }
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (!Z) { { u32 _a = (r1 - 0x1u); u32 _wb = (r1 - 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; } }
    if (!Z) { _cfg_wr8((r0 - 0x1u), r3); r0 = (r0 - 0x1u); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c16c4, 76)
extern "C" u32 func_003c16c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    _cfg_wr32((r1 + 0x74u), r0);
    r3 = (r3) & ~(0xffu);
    _cfg_wr32((r1 + 0x70u), r2);
    _cfg_wr32((r1 + 0x84u), r3);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r1 + 0x64u));
    r0 = _cfg_rd32((r1 + 0x50u));
    r12 = (r2) & ~(0xffu);
    if (!Z) { r0 = (r0) | (0x1000u); }
    _cfg_wr32((r1 + 0x88u), r12);
    if (Z) { goto L_003c16fc; }
L_003c16f4:;
    _cfg_wr32((r1 + 0x50u), r0);
    return r0;
L_003c16fc:;
    r2 = (r2) & (0xffu);
    r2 = (r2) | (r3);
    r0 = (r0) & ~(0x1000u);
    _cfg_wr32((r1 + 0x64u), r2);
    goto L_003c16f4;
    return r0;
}

// DECOMP_FUNC(0x00249b54, 88)
extern "C" u32 func_00249b54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r12 = 0x0u;
    r3 = 0x4u;
    if (Z) { goto L_00249b84; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00249b8c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x3bu; }
    if (Z) { goto L_00249ba4; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x3fu; }
    if (Z) { goto L_00249ba4; }
L_00249b84:;
    _cfg_wr32(r1, r12);
    goto L_00249b9c;
L_00249b8c:;
    r0 = 0x37u;
    _cfg_wr32(r1, r0);
    _cfg_wr32(r2, r3);
    return r0;
L_00249b9c:;
    _cfg_wr32(r2, r3);
    return r0;
L_00249ba4:;
    _cfg_wr32(r1, r0);
    goto L_00249b9c;
    return r0;
}

// DECOMP_FUNC(0x0035c1a8, 104)
extern "C" u32 __h18_lift_0035c1a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c1a8");
extern "C" u32 __h18_lift_0035c1a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r0) + (0x10u);
    r1 = _cfg_rd32(r1);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x2u;
    r12 = (r12) - (0x1u);
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (Z) { goto L_0035c1d8; }
    r12 = _cfg_rd32((r0 + 0xcu));
    r2 = (r3) + ((r2 << 1u));
    r2 = _cfg_rd16((r12 + r2));
    (void)_cfg_sub_f(r2, 0x5eu, N, Z, C, V);
    if (Z) { goto L_0035c1fc; }
L_0035c1d8:;
    _cfg_wr8((r1 + 0x8u), r3);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
L_0035c1e4:;
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = 0x0u;
    return r0;
L_0035c1fc:;
    r2 = 0x3u;
    _cfg_wr8((r1 + 0x8u), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x2u);
    goto L_0035c1e4;
    return r0;
}

// DECOMP_FUNC(0x00366484, 128)
extern "C" u32 __h18_lift_00366484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366484");
extern "C" u32 __h18_lift_00366484(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32((r0 + 0x38u));
    r3 = _cfg_rd8s((r0 + 0x30u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003664ac; }
    r4 = _cfg_rd32((r2 + 0x38u));
    r12 = 0x1u;
    r12 = (r12) & ~(r4); _cfg_logic_f(r12, N, Z);
    if (!Z) { goto L_003664b8; }
L_003664ac:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) | (0x1u); }
    if (!Z) { goto L_003664bc; }
L_003664b8:;
    r1 = (r1) & ~(0x1u);
L_003664bc:;
    r1 = (r1) & ~(0x2u);
    _cfg_wr32((r0 + 0x38u), r1);
    r12 = _cfg_rd32((r0 + 0x88u));
    r3 = 0x800u;
    r3 = (r3) & ~(r12); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_003664fc; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003664ec; }
    r2 = _cfg_rd32((r2 + 0x38u));
    r3 = 0x2u;
    r2 = (r3) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_003664fc; }
L_003664ec:;
    r1 = (r1) & ~(0x2u);
L_003664f0:;
    _cfg_wr32((r0 + 0x38u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_003664fc:;
    r1 = (r1) | (0x2u);
    goto L_003664f0;
    return r0;
}

// DECOMP_FUNC(0x00225fa0, 140)
extern "C" u32 __h18_lift_00225fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225fa0");
extern "C" u32 __h18_lift_00225fa0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = s[0];
    r3 = (r0) + (0x40000000u);
    r3 = _cfg_add_f(r3, 0x800000u, N, Z, C, V);
    if (Z) { goto L_00226004; }
    s[1] = _cfg_rd32((r2 + 0xcu));
    s[2] = _cfg_rd32((r2 + 0x1cu));
    s[3] = _cfg_rd32((r2 + 0x2cu));
    r2 = _cfg_rd32((r1 + 0x3cu));
    r0 = 0x4u;
    r0 = (r0) & ~(r2); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00226008; }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[5] = _cfg_rd32((r1 + 0xcu));
    s[4] = _cfg_rd32((r1 + 0x1cu));
    s[6] = _cfg_rd32((r1 + 0x2cu));
    r0 = (r2) | (0x800u);
    s[1] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[3]));
    _cfg_wr32((r1 + 0xcu), s[1]);
    _cfg_wr32((r1 + 0x1cu), s[0]);
    _cfg_wr32((r1 + 0x2cu), s[2]);
L_00226000:;
    _cfg_wr32((r1 + 0x3cu), r0);
L_00226004:;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00226008:;
    s[4] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    r0 = (r2) & ~(0x4u);
    r0 = (r0) | (0x800u);
    _cfg_wr32((r1 + 0xcu), s[4]);
    _cfg_wr32((r1 + 0x1cu), s[1]);
    _cfg_wr32((r1 + 0x2cu), s[0]);
    goto L_00226000;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00355830, 152)
extern "C" u32 __h18_lift_00355830(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00355830");
extern "C" u32 __h18_lift_00355830(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    sp = (sp) - (0x8u);
    r4 = (sp) + (0x28u);
    { u32 _b = r4;
    r7 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r0) + (0xcu);
    r5 = _cfg_rd32((r0 + 0x8u));
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    r6 = _cfg_sub_f(r6, r5, N, Z, C, V);
    r8 = (r8) - (r4) - (C ? 0u : 1u);
    r10 = _cfg_add_f(r2, r12, N, Z, C, V);
    r9 = (r3) + (0x0u) + (C ? 1u : 0u);
    r10 = _cfg_sub_f(r6, r10, N, Z, C, V);
    { u32 _sa = (r8), _sb = (r9), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r8 = static_cast<u32>(_sw); N = (r8 >> 31) != 0; Z = (r8 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r8)) >> 31) != 0); }
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r8 = _cfg_rd32(_a); r0 = _wb; }
    if (N != V) { r12 = _cfg_sub_f(r6, r2, N, Z, C, V); }
    r6 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (N == V) { goto L_003558b0; }
    (void)_cfg_add_f(r6, 0x8u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N != V) { r0 = 0x0u; }
L_00355888:;
    r2 = _cfg_add_f(r2, r5, N, Z, C, V);
    r0 = (r8) + ((r0 << 2u));
    r3 = (r3) + (r4) + (C ? 1u : 0u);
    r0 = _cfg_rd32((r0 + 0xcu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r12);
    }
    r12 = _cfg_rd32(r0);
    r12 = _cfg_rd32(r12);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003558b0:;
    /* nop/hint */
    if (Z || (N != V)) { goto L_00355888; }
    (void)_cfg_sub_f(r6, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x3u; }
    if (!Z && (N == V)) { r0 = 0x4u; }
    goto L_00355888;
    return r0;
}

// DECOMP_FUNC(0x0013bcac, 212)
static inline u32 input_postprocess_bit8(u32 current, u32 previous) {
    const u32 current4 = (current >> 2) & 1u;
    const u32 current8 = (current >> 3) & 1u;
    const u32 previous4 = (previous >> 2) & 1u;
    const u32 previous8 = (previous >> 3) & 1u;
    const u32 set_bit8 = ((current4 & current8) |
                          (current4 & (previous8 ^ 1u)) |
                          (current8 & (previous4 ^ 1u))) << 3;
    return (current & ~0x08u) | set_bit8;
}

extern "C" u32 func_0013bcac(volatile u32* record) {
    auto* const word0 = record;
    auto* const word4 = record + 1;
    auto* const word8 = record + 2;

    const u32 current4 = *word4;
    const u32 previous_for4 = *word0;
    *word4 = input_postprocess_bit8(current4, previous_for4);
    const u32 current8 = *word8;
    const u32 previous_for8 = *word0;
    *word8 = input_postprocess_bit8(current8, previous_for8);

    const u32 previous = *word0;
    if ((previous & 0x04u) != 0) {
        *word0 = (previous & ~0x04u) | 0x08u;
    }

    *word4 &= ~0x04u;
    const u32 result = *word8 & ~0x04u;
    *word8 = result;
    return result;
}
// DECOMP_FUNC(0x003b03b0, 232)
extern "C" u32 __h18_lift_003b03b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b03b0");
extern "C" u32 __h18_lift_003b03b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (Z) { goto L_003b0440; }
    r12 = _cfg_rd8(r0);
    r0 = (r0 + 0x1u);
    r4 = (r4) + (0x1u);
    _cfg_wr32(r2, r4);
    _cfg_logic_f((r12) & (0x80u), N, Z);
    if (Z) { _cfg_wr32(r1, r12); }
    if (Z) { goto L_003b044c; }
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (Z) { goto L_003b0440; }
    r12 = (((r12 << 25u)) >= 32u ? 0u : ((r12) << (((r12 << 25u)) & 31u)));
    r12 = (((r12 >> 18u)) >= 32u ? 0u : ((r12) >> (((r12 >> 18u)) & 31u)));
    _cfg_wr32(r1, r12);
    r4 = _cfg_rd32(r2);
    r12 = _cfg_rd8(r0);
    r0 = (r0 + 0x1u);
    r4 = (r4) + (0x1u);
    _cfg_logic_f((r12) & (0x80u), N, Z);
    _cfg_wr32(r2, r4);
    if (Z) { goto L_003b0458; }
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (Z) { goto L_003b0440; }
    r4 = _cfg_rd32(r1);
    r12 = (r12) & (0x7fu);
    r12 = (r12) | (r4);
    r12 = (((r12 << 7u)) >= 32u ? 0u : ((r12) << (((r12 << 7u)) & 31u)));
    _cfg_wr32(r1, r12);
    r4 = _cfg_rd32(r2);
    r12 = _cfg_rd8(r0);
    r0 = (r0 + 0x1u);
    r4 = (r4) + (0x1u);
    _cfg_logic_f((r12) & (0x80u), N, Z);
    _cfg_wr32(r2, r4);
    if (Z) { goto L_003b0458; }
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (!Z) { goto L_003b0468; }
L_003b0440:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return r0;
L_003b044c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return r0;
L_003b0458:;
    r0 = _cfg_rd32(r1);
    r0 = (r0) | (r12);
    _cfg_wr32(r1, r0);
    goto L_003b044c;
L_003b0468:;
    r3 = _cfg_rd32(r1);
    r12 = (r12) & (0x7fu);
    r3 = (r3) | (r12);
    r3 = (((r3 << 7u)) >= 32u ? 0u : ((r3) << (((r3 << 7u)) & 31u)));
    _cfg_wr32(r1, r3);
    r0 = _cfg_rd8(r0);
    r0 = (r0) | (r3);
    _cfg_wr32(r1, r0);
    r0 = _cfg_rd32(r2);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r2, r0);
    goto L_003b044c;
    return r0;
}

// DECOMP_FUNC(0x0033868c, 300)
extern "C" u32 __h18_lift_0033868c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033868c");
extern "C" u32 __h18_lift_0033868c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    r10 = (r0) + (0x1c00u);
    r10 = (r10) + (0x3bcu);
    r1 = _cfg_rd32(r10);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033878c; }
    r11 = (r0) + (0x1c00u);
    r6 = 0x4u;
    r12 = 0x8u;
    r11 = (r11) + (0x298u);
L_003386b4:;
    r2 = (r6) + ((r6 << 2u));
    r1 = _cfg_rd32(r11);
    r2 = (r2) + ((r6 << 6u));
    r7 = (r1) + ((r2 << 2u));
    r1 = _cfg_rd32((r7 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (Z) { goto L_00338780; }
    r1 = 0x1fc0u;
    r5 = _cfg_rd16s((r7 + 0x62u));
    r8 = _cfg_rd32((r1 + r0));
    r9 = 0x0u;
    r3 = r9;
L_003386e8:;
    r1 = 0x0u;
    r2 = (r3) + ((r3 << 4u));
    r2 = (r2) + ((r3 << 6u));
    r4 = (r8) + ((r2 << 3u));
L_003386f8:;
    r2 = (r12) + ((r1 << 1u));
    r2 = _cfg_rd16s((r4 + r2));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033872c; }
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_00338720; }
    r1 = (r3) + ((r3 << 4u));
    r1 = (r1) + ((r3 << 6u));
    r9 = (r8) + ((r1 << 3u));
    goto L_00338738;
L_00338720:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003386f8; }
L_0033872c:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003386e8; }
L_00338738:;
    r3 = _cfg_rd32(r10);
    r4 = (r9) + (0xccu);
    r2 = 0x0u;
L_00338744:;
    r1 = (r2) + ((r2 << 1u));
    r1 = (r3) + ((r1 << 3u));
    r5 = _cfg_rd16s(r1);
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { r5 = _cfg_rd16s((r1 + 0x2u)); }
    if (Z) { (void)_cfg_add_f(r5, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00338774; }
    r5 = _cfg_rd16((r1 + 0x4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = _cfg_rd32((r1 + 0x8u)); }
    if (Z) { (void)_cfg_add_f(r5, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00338794; }
L_00338774:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x32u, N, Z, C, V);
    if (N != V) { goto L_00338744; }
L_00338780:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x36u, N, Z, C, V);
    if (N != V) { goto L_003386b4; }
L_0033878c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 32u;
    return r0;
L_00338794:;
    r2 = _cfg_rd16((r9 + 0x6eu));
    _cfg_wr16(r1, r2);
    r2 = _cfg_rd16((r7 + 0x62u));
    _cfg_wr16((r1 + 0x2u), r2);
    r2 = _cfg_rd16((r4 + 0x2u));
    _cfg_wr16((r1 + 0x4u), r2);
    r2 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r1 + 0x8u), r2);
    goto L_00338780;
    return r0;
}

// DECOMP_FUNC(0x00225824, 592)
extern "C" u32 __h18_lift_00225824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225824");
extern "C" u32 __h18_lift_00225824(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    r4 = r0;
    r6 = r2;
    r10 = r3;
    r7 = r1;
    r1 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r3 = _cfg_rd32(_a); r0 = _wb; }
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r0) - (r3);
    r0 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r3, 4u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00225944; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0 << 1u); }
    if (Z) { r5 = 0x1u; }
    r0 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    r11 = 0x1u;
    if (N == V) { goto L_00225944; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225974; }
    r2 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_00225974; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r5 << 4u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r3 = (r4) + (0xcu);
    r8 = r0;
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_00225908; }
L_002258c8:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002258e8; }
    { u32 _b = r0;
    r9 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r12);
    }
    r12 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r12);
    r12 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r1 + 0xcu), r12);
L_002258e8:;
    r0 = (r0) + (0x10u);
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    r1 = (r1) + (0x10u);
    if (!Z) { goto L_002258c8; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 4u);
L_00225908:;
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225924; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00225924:;
    r0 = (r8) + ((r9 << 4u));
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r4 + 0xcu), r8);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = r11;
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0x14u), r0);
L_00225944:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225968; }
    { u32 _a = r7; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = _cfg_rd32((r7 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r2);
    r2 = _cfg_rd32((r7 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r2);
L_00225968:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x10u);
    _cfg_wr32((r4 + 0x10u), r0);
L_00225974:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00225a0c; }
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = _cfg_rd8((r4 + 0x28u));
    r5 = (r1) - (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225a14; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_00225a44; }
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = 0x4u;
    r1 = _cfg_rd32((r1 + 0x2cu));
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00225a64; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { r0 = _cfg_rd32((r4 + 0x18u)); }
    if (Z) { goto L_002259d4; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x24u)); }
    if (Z) { goto L_002259d4; }
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x20u)); }
L_002259d4:;
    s[0] = s[16];
    r2 = r10;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = _cfg_rd32((r5 + 0x8u));
    { u32 _a = (r2 + 0x78u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x2cu));
    r1 = (r1) | (0x4u);
    _cfg_wr32((r0 + 0x2cu), r1);
L_00225a08:;
    r0 = r5;
L_00225a0c:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00225a14:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { r0 = _cfg_rd32((r4 + 0x18u)); }
    if (Z) { goto L_00225a48; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_00225a44; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x24u)); }
    if (Z) { goto L_00225a48; }
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x20u)); }
    goto L_00225a48;
L_00225a44:;
    r0 = _cfg_rd32((r4 + 0x1cu));
L_00225a48:;
    s[0] = s[16];
    r2 = r10;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    goto L_00225a6c;
L_00225a64:;
    r1 = _cfg_rd32((r5 + 0x8u));
    { u32 _a = (r1 + 0x78u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_00225a6c:;
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_00225a08;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x003719b0, 868)
extern "C" u32 __h18_lift_003719b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003719b0");
extern "C" u32 __h18_lift_003719b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r4 = r0;
    r7 = 0x0u;
    r8 = r1;
    r11 = 0x1u;
    r1 = _cfg_rd8((r0 + 0x1f7u));
    r6 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x2u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00371c50; }
    r5 = _cfg_rd32((r6 + 0xccu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371c48; }
    r3 = _cfg_rd32(r8);
    r0 = r8;
    r2 = 0x4u;
    r1 = (r5 << 3u);
    r3 = _cfg_rd32((r3 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = (r7) | (0x80000000u); }
    r1 = (r7) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00371c48; }
    r9 = r0;
    r0 = _cfg_rd32((r4 + 0x180u));
    r1 = _cfg_rd32((r4 + 0x17cu));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { r2 = (r0) - (r1); }
    r0 = (r0) - (r1);
    if (C && !Z) { r2 = (r2 << 28u); }
    r0 = (r11) + (_cfg_asr32(r0, 3u));
    if (C && !Z) { r2 = (r2 >> 31u); }
    if (!C || Z) { r2 = 0x0u; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_00371a50; }
L_00371a44:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00371a44; }
L_00371a50:;
    _cfg_wr32((r4 + 0x180u), r1);
    r0 = _cfg_rd32((r4 + 0x178u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00371a70; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00371a70:;
    r0 = _cfg_rd32((r4 + 0x184u));
    r1 = (r4) + (0x178u);
    r2 = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = (r0) & (0xc0000000u);
    r0 = (r1) | (r5);
    _cfg_wr32((r4 + 0x184u), r0);
    _cfg_wr32((r4 + 0x180u), r9);
    r1 = _cfg_rd32((r4 + 0x184u));
    r0 = 0xc0000000u;
    r0 = (r0) & ((r10 << 30u));
    r1 = (r1) & ~(0xc0000000u);
    r0 = (r0) | (r1);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = r2;
    _cfg_wr32((r4 + 0x184u), r0);
    if (Z || (N != V)) { goto L_00371b5c; }
L_00371ab4:;
    r3 = _cfg_rd32((r6 + 0xd0u));
    r0 = (r6) + (0xd0u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r2; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371ae4; }
    r0 = (r0) + ((r1 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r3 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r0 = r2; }
    if (!Z) { r0 = (r0) + (r3); }
L_00371ae4:;
    r3 = _cfg_rd32((r4 + 0x180u));
    { u32 _b = r0;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r12 = (r4) + (0x178u);
    r0 = (r3) + (0x8u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x180u), r0);
    if (!Z) { { u32 _b = r3; _cfg_wr32(_b + 0u, r9); _cfg_wr32(_b + 4u, r10); } }
    r0 = (r6) + (0xd0u);
    r3 = _cfg_rd32((r6 + 0xd0u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r2; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371b30; }
    r0 = (r0) + ((r1 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r3 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r0 = r2; }
    if (!Z) { r0 = (r0) + (r3); }
L_00371b30:;
    r3 = _cfg_rd32((r12 + 0x4u));
    r12 = _cfg_rd32(r0);
    r3 = (r3) + ((r1 << 3u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_add_f(r0, r12, N, Z, C, V); }
    if (!Z) { r0 = (r0) - (r3); }
    if (Z) { _cfg_wr32(r3, r2); }
    r1 = (r1) + (0x1u);
    if (!Z) { _cfg_wr32(r3, r0); }
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (N != V) { goto L_00371ab4; }
L_00371b5c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371c48; }
    r0 = _cfg_rd32(r8);
    r1 = r5;
    r2 = 0x4u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = (r7) | (0x80000000u); }
    r1 = (r7) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00371c48; }
    r1 = _cfg_rd32((r4 + 0x20cu));
    r9 = r0;
    _cfg_wr32((r4 + 0x210u), r1);
    r0 = _cfg_rd32((r4 + 0x208u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00371bb4; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00371bb4:;
    r0 = _cfg_rd32((r4 + 0x214u));
    r2 = (r4) + (0x208u);
    r1 = 0x0u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    }
    r2 = (r0) & (0xc0000000u);
    r0 = (r2) | (r5);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((r4 + 0x214u), r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r2 = r1;
    _cfg_wr32((r4 + 0x210u), r9);
    if (Z || (N != V)) { goto L_00371c48; }
L_00371be4:;
    r3 = _cfg_rd32((r6 + 0xd0u));
    r0 = (r6) + (0xd0u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r1; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371c14; }
    r0 = (r0) + ((r2 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r3 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r0 = r1; }
    if (!Z) { r0 = (r0) + (r3); }
L_00371c14:;
    r3 = (r4) + (0x208u);
    r0 = _cfg_rd8((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r3 + 0x8u));
    if (!Z) { r12 = 0x1u; }
    if (Z) { r12 = 0x0u; }
    r8 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r3 + 0x8u), r8);
    if (!Z) { _cfg_wr8(r0, r12); }
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (N != V) { goto L_00371be4; }
L_00371c48:;
    r0 = r7;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00371c50:;
    r0 = _cfg_rd32((r4 + 0x218u));
    r0 = _cfg_rd32((r0 + 0x18u));
    { u32 _a = (r0 + 0x17cu); u32 _wb = (r0 + 0x17cu); r9 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = (r1) - (r9);
    r5 = _cfg_asr32(r0, 3u);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r10 = r0;
    r0 = _cfg_rd32((r4 + 0x180u));
    r1 = _cfg_rd32((r4 + 0x17cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { r2 = (r0) - (r1); }
    r0 = (r0) - (r1);
    if (C && !Z) { r2 = (r2 << 28u); }
    r0 = (r11) + (_cfg_asr32(r0, 3u));
    if (C && !Z) { r2 = (r2 >> 31u); }
    if (!C || Z) { r2 = 0x0u; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_00371cb0; }
L_00371ca4:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00371ca4; }
L_00371cb0:;
    _cfg_wr32((r4 + 0x180u), r1);
    r0 = _cfg_rd32((r4 + 0x178u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00371cd0; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00371cd0:;
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r4 + 0x184u));
    r2 = (r4) + (0x178u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = (r0) & (0xc0000000u);
    r0 = (r1) | (r5);
    _cfg_wr32((r4 + 0x184u), r0);
    r1 = _cfg_rd32((r4 + 0x184u));
    r0 = 0xc0000000u;
    r0 = (r0) & ((r10 << 30u));
    r1 = (r1) & ~(0xc0000000u);
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x184u), r0);
    r1 = _cfg_rd32((r4 + 0x17cu));
    r0 = (r1) + ((r5 << 3u));
    _cfg_wr32((r4 + 0x180u), r0);
    goto L_00371b5c;
    return r0;
}
