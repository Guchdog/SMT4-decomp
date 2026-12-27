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


// DECOMP_FUNC(0x00259d6c, 28)
extern "C" u32 __h18_lift_00259d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259d6c");
extern "C" u32 __h18_lift_00259d6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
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
    r1 = (r1) + (0x20u);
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
    r0 = (r0) + (0x20u);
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
    return r0;
}

// DECOMP_FUNC(0x002a2570, 28)
extern "C" u32 __h18_lift_002a2570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2570");
extern "C" u32 __h18_lift_002a2570(u32 a0, u32 a1, u32 a2, u32 a3) {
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

// DECOMP_FUNC(0x002a3788, 28)
extern "C" u32 __h18_lift_002a3788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3788");
extern "C" u32 __h18_lift_002a3788(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    { u32 _b = r1;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[12]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[13]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[14]));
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
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b0418, 28)
extern "C" u32 engine_func_002b0418(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = (t0 == 0x0u) ? (0x1u) : (0x0u);
    if (t0 == 0x0u) { *reinterpret_cast<u32*>((a0 + 0x24u)) = static_cast<u32>(a1); }
    return t1;
}

// DECOMP_FUNC(0x0030c028, 28)
extern "C" u32 __h18_lift_0030c028(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030c028");
extern "C" u32 __h18_lift_0030c028(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4cu));
    r0 = r0;
    r0 = _cfg_rd32((r0 + 0x20u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r0) + (0x10u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034f8dc, 28)
extern "C" u32 __h18_lift_0034f8dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f8dc");
extern "C" u32 __h18_lift_0034f8dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = (r0) + (0x4u); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, r1); _cfg_wr32(_b + 4u, r2); } }
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a080, 28)
extern "C" u32 engine_func_0035a080(volatile u8* object, u32* optional_out, u32* first_out) {
    *first_out = *reinterpret_cast<volatile u32*>(object + 0x134);
    if (optional_out != 0) {
        *optional_out = *reinterpret_cast<volatile u32*>(object + 0x138);
    }
    return *reinterpret_cast<volatile u32*>(object + 0x138);
}

// DECOMP_FUNC(0x00383780, 28)
extern "C" u32 __h18_lift_00383780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00383780");
extern "C" u32 __h18_lift_00383780(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r0);
    r2 = 0x0u;
    r1 = (r1) | (0x1u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = 0x11u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a1a6c, 28)
extern "C" u32 __h18_lift_003a1a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a1a6c");
extern "C" u32 __h18_lift_003a1a6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r0);
    r2 = 0x0u;
    r1 = (r1) | (0x1u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = 0x13u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a80cc, 28)
extern "C" u32 __h18_lift_003a80cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a80cc");
extern "C" u32 __h18_lift_003a80cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x1u;
    _cfg_wr8((r0 + 0x10u), r3);
    r0 = (r0) + (0x14u);
    r1 = 0xdu;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a9644, 28)
extern "C" u32 __h18_lift_003a9644(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a9644");
extern "C" u32 __h18_lift_003a9644(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x1u;
    _cfg_wr8((r0 + 0x10u), r3);
    r0 = (r0) + (0x14u);
    r1 = 0x8u;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b0394, 28)
extern "C" u32 func_003b0394(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x18u)));
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t0);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x4u)));
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x8u)));
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(t2);
    return a0;
}

// DECOMP_FUNC(0x003bcb94, 28)
extern "C" u32 __h18_lift_003bcb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bcb94");
extern "C" u32 __h18_lift_003bcb94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r0) + ((r1 >> 3u));
    r1 = (r1) & (0x7u);
    r2 = _cfg_rd8((r2 + 0x4cu));
    r0 = 0x1u;
    r0 = (r2) & (((r1 >= 32u) ? 0u : (r0 << (r1 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e698c, 28)
extern "C" u32 __h18_lift_003e698c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e698c");
extern "C" u32 __h18_lift_003e698c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x8u));
    r2 = (r1) - (0x100u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = (r0) + (r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e69c0, 28)
extern "C" u32 __h18_lift_003e69c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e69c0");
extern "C" u32 __h18_lift_003e69c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x10u));
    r2 = (r1) - (0x100u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x14u)); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = (r0) + (r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d8c4, 32)
extern "C" void func_0011d8c4() {
    *reinterpret_cast<u8*>(0x44e380u + 0x1u) = static_cast<u8>(0x1u);
}

// DECOMP_FUNC(0x001246f4, 32)
extern "C" u32 func_001246f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x48u)));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x00145788, 32)
extern "C" u32 func_00145788(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((0x4e0d48u + a0)));
    return t0;
}

// DECOMP_FUNC(0x00146cf0, 32)
extern "C" u32 engine_func_00146cf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x36u)));
    u32 t1 = (a0 + 0x24u);
    u32 t2 = (a1 & 0x1u);
    u32 t3 = (t0 & 0x1u);
    u32 t4 = (t0 & ~(0x1u));
    u32 t5 = (t2 | t4);
    *reinterpret_cast<u16*>((t1 + 0x12u)) = static_cast<u16>(t5);
    return t3;
}

// DECOMP_FUNC(0x00147244, 32)
extern "C" u32 func_00147244(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x68u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x1eu)));
    u32 t2 = (a1 & 0x3u);
    u32 t3 = (t1 & ~(0x3u));
    u32 t4 = (t2 | t3);
    *reinterpret_cast<u16*>((t0 + 0x1eu)) = static_cast<u16>(t4);
    return t0;
}

// DECOMP_FUNC(0x00147288, 32)
extern "C" u32 __h18_lift_00147288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00147288");
extern "C" u32 __h18_lift_00147288(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((r0 + 0x64u), s[0]);
    r0 = _cfg_rd32((r0 + 0x68u));
    r0 = r0;
    r1 = _cfg_rd16((r0 + 0x6cu));
    _cfg_wr32((r0 + 0x68u), s[0]);
    r1 = (r1) | (0x1u);
    _cfg_wr16((r0 + 0x6cu), r1);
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

// DECOMP_FUNC(0x00207b78, 32)
extern "C" u32 func_00207b78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4cu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x24u)));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x20u)));
    u32 t3 = (t2 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0xb8u)))) : (t1);
    u32 t4 = (t2 == 0x0u) ? (0x0u) : (t3);
    u32 t5 = (t2 != 0x0u) ? ((t4 + t2)) : (t4);
    return t5;
}

// DECOMP_FUNC(0x0023d348, 32)
extern "C" u32 func_0023d348(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x10u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x4u)));
    u32 t2 = (static_cast<s32>(t1) > static_cast<s32>(a1)) ? (static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x14u)))) : (a0);
    u32 t3 = (static_cast<s32>(t1) > static_cast<s32>(a1)) ? ((t2 + (a1 << 0x5u))) : (t2);
    u32 t4 = (static_cast<s32>(t1) > static_cast<s32>(a1)) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x18u)))) : (t3);
    u32 t5 = (static_cast<s32>(t1) <= static_cast<s32>(a1)) ? (0x0u) : (t4);
    return t5;
}

// DECOMP_FUNC(0x0025c0f0, 32)
extern "C" u32 __h18_lift_0025c0f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c0f0");
extern "C" u32 __h18_lift_0025c0f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = (r0) + (0x4cu);
    r1 = (r0) + (0x30u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r1 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r1);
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

// DECOMP_FUNC(0x00287d54, 32)
extern "C" u32 __h18_lift_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54");
extern "C" u32 __h18_lift_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00296ef8, 32)
extern "C" void ui_func_00296ef8(volatile u8* block, u8 a1, u8 a2, u8 a3, u8 a4) {
    block[4] = a1;
    block[5] = a2;
    block[6] = a3;
    block[7] = a4;
    *reinterpret_cast<volatile u32*>(block + 8) = *reinterpret_cast<volatile u32*>(block + 4);
}

// DECOMP_FUNC(0x0029a2b0, 32)
extern "C" void engine_func_0029a2b0(void* part, u32 mode, f32 x, f32 y, f32 z) {
    (void)mode;
    u8* object = *reinterpret_cast<u8**>(static_cast<u8*>(part) + 0x2c);
    *reinterpret_cast<volatile f32*>(object + 0x58) = x;
    *reinterpret_cast<volatile f32*>(object + 0x68) = y;
    *reinterpret_cast<volatile f32*>(object + 0x78) = z;
    *reinterpret_cast<volatile u32*>(object + 0x88) |= 0x800;
}

// DECOMP_FUNC(0x002b2ccc, 32)
extern "C" void engine_func_002b2ccc(const u8* object, u32 unused, u32* result) {
    const u8* fields = *reinterpret_cast<const u8* const*>(object + 0x2c);
    result[0] = *reinterpret_cast<const u32*>(fields + 0x58);
    result[1] = *reinterpret_cast<const u32*>(fields + 0x68);
    result[2] = *reinterpret_cast<const u32*>(fields + 0x78);
}

// DECOMP_FUNC(0x002c00b4, 32)
extern "C" u32 __h18_lift_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4");
extern "C" u32 __h18_lift_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { return r0; }
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    r1 = _b + 24u;
    }
    r2 = r0;
    { u32 _b = r1;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    s[9] = _cfg_rd32(_b + 12u);
    s[10] = _cfg_rd32(_b + 16u);
    s[11] = _cfg_rd32(_b + 20u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    r2 = _b + 24u;
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[6]);
    _cfg_wr32(_b + 4u, s[7]);
    _cfg_wr32(_b + 8u, s[8]);
    _cfg_wr32(_b + 12u, s[9]);
    _cfg_wr32(_b + 16u, s[10]);
    _cfg_wr32(_b + 20u, s[11]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002df440, 32)
extern "C" u32 func_002df440(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x30u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x24u)));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x20u)));
    u32 t3 = (t2 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0xb8u)))) : (t1);
    u32 t4 = (t2 == 0x0u) ? (0x0u) : (t3);
    u32 t5 = (t2 != 0x0u) ? ((t4 + t2)) : (t4);
    return t5;
}

// DECOMP_FUNC(0x002f300c, 32)
extern "C" u32 __h18_lift_002f300c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f300c");
extern "C" u32 __h18_lift_002f300c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x9cu));
    r0 = _cfg_rd32((r0 + 0x24u));
    r1 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0xb8u)); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = (r0) + (r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00350804, 32)
extern "C" u32 __h18_lift_00350804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00350804");
extern "C" u32 __h18_lift_00350804(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r2 = _cfg_rd32((r0 + 0x484u)); }
    if (N == V) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (!Z && (N == V)) { r0 = (r0) + ((r1 << 4u)); }
    if (!Z && (N == V)) { r0 = (r0) + (0x400u); }
    if (Z || (N != V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { r0 = (r0) + (0xa8u); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00350824, 32)
extern "C" u32 __h18_lift_00350824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00350824");
extern "C" u32 __h18_lift_00350824(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r2 = _cfg_rd32((r0 + 0x2e8u)); }
    if (N == V) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (!Z && (N == V)) { r1 = (r1) + ((r1 << 2u)); }
    if (Z || (N != V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { r0 = (r0) + ((r1 << 3u)); }
    if (!Z && (N == V)) { r0 = (r0) + (0x30cu); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035ec08, 32)
extern "C" u32 __h18_lift_0035ec08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ec08");
extern "C" u32 __h18_lift_0035ec08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r3);
    r3 = (r0) + (0xcu);
    _cfg_wr32(r0, r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (r0) + (0x4u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}
