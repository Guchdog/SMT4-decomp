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


// DECOMP_FUNC(0x0037b370, 20)
extern "C" u32 __h18_lift_0037b370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b370");
extern "C" u32 __h18_lift_0037b370(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { r0 = 0x3u; }
    if (Z) { goto L_0037b380; }
L_0037b380:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00138f44, 24)
extern "C" u32 __h18_lift_00138f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00138f44");
extern "C" u32 __h18_lift_00138f44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x1u;
L_00138f48:;
    r2 = _cfg_rd32(r0);
    _cfg_wr32(r0, r1); r3 = 0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00138f48; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00235ddc, 24)
extern "C" u32 func_00235ddc(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    *reinterpret_cast<u32*>((a0 + 0x12cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x130u)) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x003bcbe0, 24)
extern "C" u32 __h18_lift_003bcbe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bcbe0");
extern "C" u32 __h18_lift_003bcbe0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x46u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = 0x1u; }
    if (Z) { goto L_003bcbf4; }
L_003bcbf4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c9328, 28)
extern "C" u32 camp_func_003c9328(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((a0 + 0x132u)) = static_cast<u8>(a1);
    if (a2 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a2));
    u32 t1 = (a0 + 0x100u);
    *reinterpret_cast<u16*>((t1 + 0x34u)) = static_cast<u16>(t0);
    return t1;
}

// DECOMP_FUNC(0x00234a1c, 32)
extern "C" u32 func_00234a1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x45u)));
    u32 t1 = (t0 == 0x0u) ? (0x0u) : (a0);
    if (t0 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x48u)));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00235dbc, 32)
extern "C" u32 func_00235dbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const s8*>((a0 + 0x17u)));
    if (t0 == a1) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x20u)));
    *reinterpret_cast<u8*>((a0 + 0x17u)) = static_cast<u8>(a1);
    u32 t2 = (t1 | 0x2u);
    *reinterpret_cast<u16*>((a0 + 0x20u)) = static_cast<u16>(t2);
    return a0;
}

// DECOMP_FUNC(0x0024c5ec, 32)
extern "C" u32 engine_func_0024c5ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x28u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x20u)));
    if (t0 != 0x0u) return t1;
    u32 t2 = (t1 != 0x0u) ? ((t1 + a0)) : (t1);
    return t2;
}

// DECOMP_FUNC(0x0024c60c, 32)
extern "C" u32 engine_func_0024c60c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x10u)));
    if (t0 != 0x0u) return t1;
    u32 t2 = (t1 != 0x0u) ? ((t1 + a0)) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00295760, 32)
extern "C" u32 script_vm_func_00295760(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0xeu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x10u)));
    *reinterpret_cast<u16*>((a0 + 0x2au)) = static_cast<u16>(t0);
    *reinterpret_cast<u16*>((a0 + 0x2cu)) = static_cast<u16>(t1);
    return 0x1u;
}

// DECOMP_FUNC(0x002ae16c, 32)
extern "C" u32 __h18_lift_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c");
extern "C" u32 __h18_lift_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002ae188; }
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_002ae188:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c1a28, 32)
extern "C" u32 __h18_lift_002c1a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1a28");
extern "C" u32 __h18_lift_002c1a28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z) { goto L_002c1a40; }
    r0 = _cfg_rd32((r0 + 0x90u));
    r0 = (r0) & (0x2u);
    r1 = (r0 >> 1u);
L_002c1a40:;
    r0 = r1;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037b350, 32)
extern "C" u32 func_0037b350(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x8u)));
    if (t0 == 0x0u) return a0;
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x8u)) = static_cast<u8>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x0037c2d4, 32)
extern "C" u32 func_0037c2d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x2cu)));
    if (t0 == a1) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x20u)));
    *reinterpret_cast<u8*>((a0 + 0x2cu)) = static_cast<u8>(a1);
    u32 t2 = (t1 | 0x8u);
    *reinterpret_cast<u16*>((a0 + 0x20u)) = static_cast<u16>(t2);
    return a0;
}

// DECOMP_FUNC(0x0037c2f4, 32)
extern "C" u32 func_0037c2f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x2du)));
    if (t0 == a1) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x20u)));
    *reinterpret_cast<u8*>((a0 + 0x2du)) = static_cast<u8>(a1);
    u32 t2 = (t1 | 0x8u);
    *reinterpret_cast<u16*>((a0 + 0x20u)) = static_cast<u16>(t2);
    return a0;
}

// DECOMP_FUNC(0x003823c8, 32)
extern "C" u32 func_003823c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xda8u)));
    if (t0 == 0x0u) return 0x5u;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x6u) ? (0x4u) : (0x5u);
    return t2;
}

// DECOMP_FUNC(0x003abfa8, 32)
extern "C" u32 func_003abfa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x598u)));
    u32 t1 = (t0 == 0x0u) ? (0x0u) : (a0);
    if (t0 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x59cu)));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x003ad7dc, 32)
extern "C" u32 func_003ad7dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x598u)));
    u32 t1 = (t0 == 0x0u) ? (0x0u) : (a0);
    if (t0 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x59cu)));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x003e73fc, 32)
extern "C" u32 func_003e73fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x0u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x0u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00155808, 36)
extern "C" u32 __h18_lift_00155808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155808");
extern "C" u32 __h18_lift_00155808(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155824; }
    r0 = (r0) - (0x2000u);
    r0 = _cfg_sub_f(r0, 0x20cu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00155828; }
L_00155824:;
    r0 = 0x2u;
L_00155828:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00157348, 36)
extern "C" u32 __h18_lift_00157348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00157348");
extern "C" u32 __h18_lift_00157348(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = _cfg_rd32((r0 + 0x38u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00157368; }
    r1 = _cfg_rd16((r0 + 0x20u));
    _cfg_wr32((r0 + 0x38u), s[0]);
    r1 = (r1) | (0x10u);
    _cfg_wr16((r0 + 0x20u), r1);
L_00157368:;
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

// DECOMP_FUNC(0x001573b0, 36)
extern "C" u32 __h18_lift_001573b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001573b0");
extern "C" u32 __h18_lift_001573b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = _cfg_rd32((r0 + 0x34u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_001573d0; }
    r1 = _cfg_rd16((r0 + 0x20u));
    _cfg_wr32((r0 + 0x34u), s[0]);
    r1 = (r1) | (0x8u);
    _cfg_wr16((r0 + 0x20u), r1);
L_001573d0:;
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

// DECOMP_FUNC(0x0015743c, 36)
extern "C" u32 __h18_lift_0015743c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015743c");
extern "C" u32 __h18_lift_0015743c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = _cfg_rd32((r0 + 0x30u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_0015745c; }
    r1 = _cfg_rd16((r0 + 0x20u));
    _cfg_wr32((r0 + 0x30u), s[0]);
    r1 = (r1) | (0x8u);
    _cfg_wr16((r0 + 0x20u), r1);
L_0015745c:;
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

// DECOMP_FUNC(0x00157528, 36)
extern "C" u32 __h18_lift_00157528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00157528");
extern "C" u32 __h18_lift_00157528(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = _cfg_rd32((r0 + 0x28u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00157548; }
    r1 = _cfg_rd16((r0 + 0x20u));
    _cfg_wr32((r0 + 0x28u), s[0]);
    r1 = (r1) | (0x4u);
    _cfg_wr16((r0 + 0x20u), r1);
L_00157548:;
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

// DECOMP_FUNC(0x002273bc, 36)
extern "C" u32 func_002273bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x00246a74, 36)
extern "C" u32 __h18_lift_00246a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246a74");
extern "C" u32 __h18_lift_00246a74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x8cu));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00246a94; }
L_00246a84:;
    r1 = _cfg_rd32((r1 + 0xacu));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00246a84; }
L_00246a94:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00299558, 36)
extern "C" u32 engine_func_00299558(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x62u)));
    if (t0 != 0x0u) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x48u)));
    u32 t2 = (t1 != a1) ? (0x1u) : (t1);
    if (t1 != a1) { *reinterpret_cast<u8*>((a0 + 0x61u)) = static_cast<u8>(t2); }
    *reinterpret_cast<u32*>((a0 + 0x48u)) = static_cast<u32>(a1);
    return a0;
}

// DECOMP_FUNC(0x0029d8c0, 36)
extern "C" u32 camp_func_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x62u)));
    if (t0 != 0x0u) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x20u)));
    u32 t2 = (t1 != a1) ? (0x1u) : (t1);
    if (t1 != a1) { *reinterpret_cast<u8*>((a0 + 0x60u)) = static_cast<u8>(t2); }
    *reinterpret_cast<u32*>((a0 + 0x20u)) = static_cast<u32>(a1);
    return a0;
}

// DECOMP_FUNC(0x002f8174, 36)
extern "C" u32 func_002f8174(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    *reinterpret_cast<u32*>((a1 + 0x8u)) = static_cast<u32>(t0);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x14u)));
    *reinterpret_cast<u32*>(a1) = static_cast<u32>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x18u)));
    *reinterpret_cast<u32*>((a1 + 0x4u)) = static_cast<u32>(t2);
    return t2;
}

// DECOMP_FUNC(0x003505bc, 36)
extern "C" u32 __h18_lift_003505bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003505bc");
extern "C" u32 __h18_lift_003505bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003505dc; }
    r0 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = 0x2u; }
    if (!Z) { r0 = 0x1u; }
L_003505dc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003683e8, 36)
extern "C" u32 func_003683e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xa4u)));
    if (t0 == 0x8u) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x24u)));
    *reinterpret_cast<u32*>((t1 + (t0 << 0x2u))) = static_cast<u32>(a1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xa4u)));
    u32 t3 = (t2 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0xa4u)) = static_cast<u32>(t3);
    return a0;
}

// DECOMP_FUNC(0x0037bf28, 36)
extern "C" u32 func_0037bf28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0xcu)));
    if (t0 == 0x0u) return a0;
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xcu)) = static_cast<u8>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x003aaafc, 36)
extern "C" u32 __h18_lift_003aaafc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aaafc");
extern "C" u32 __h18_lift_003aaafc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd32((r1 + 0x8u));
    r3 = _cfg_rd32((r2 + 0x8u));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003aab1c; }
    r0 = _cfg_rd16(r2);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_003aab1c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aaea8, 36)
extern "C" u32 __h18_lift_003aaea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aaea8");
extern "C" u32 __h18_lift_003aaea8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_003aaec8; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r2);
    r0 = (r0) - (r1);
L_003aaec8:;
    return r0;
    return r0;
}
