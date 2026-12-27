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


// DECOMP_FUNC(0x003b00b4, 44)
extern "C" void func_003b00b4(u32* destination, const u32* source) {
    destination[0x1c / 4] = source[0x1c / 4];
    destination[0x20 / 4] = source[0x20 / 4];
    destination[0x18 / 4] = source[0x18 / 4];
    destination[1] = source[1];
    destination[2] = source[2];
}

// DECOMP_FUNC(0x003e8ad4, 44)
extern "C" u32 __h18_lift_003e8ad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8ad4");
extern "C" u32 __h18_lift_003e8ad4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32(r2);
    r0 = (r1) + (0x8u);
    r12 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_add_f(r2, r3, N, Z, C, V); }
    if (!Z) { r2 = (r2) - (r0); }
    if (Z) { _cfg_wr32(r0, r12); }
    if (!Z) { _cfg_wr32(r0, r2); }
    r0 = 0x1u;
    _cfg_wr32((r1 + 0x4u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f8808, 44)
extern "C" u32 __h18_lift_003f8808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8808");
extern "C" u32 __h18_lift_003f8808(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(sp);
    r2 = (((r2 << 30u)) >= 32u ? 0u : ((r2) << (((r2 << 30u)) & 31u)));
    r12 = (((r0 << 24u)) >= 32u ? 0u : ((r12) << (((r0 << 24u)) & 31u)));
    r3 = (r12) | ((r3 << 13u));
    r2 = (r3) | ((r2 >> 8u));
    r0 = 0x0u;
    r3 = r0;
    r2 = (r2) | (0x200000u);
    r0 = (r0) | (r1);
    r1 = (r2) | (r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f88e4, 44)
extern "C" u32 __h18_lift_003f88e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f88e4");
extern "C" u32 __h18_lift_003f88e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(sp);
    r2 = (((r2 << 30u)) >= 32u ? 0u : ((r2) << (((r2 << 30u)) & 31u)));
    r12 = (((r0 << 24u)) >= 32u ? 0u : ((r12) << (((r0 << 24u)) & 31u)));
    r3 = (r12) | ((r3 << 13u));
    r2 = (r3) | ((r2 >> 8u));
    r0 = 0x0u;
    r3 = r0;
    r2 = (r2) | (0x200000u);
    r0 = (r0) | (r1);
    r1 = (r2) | (r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f89cc, 44)
extern "C" u32 __h18_lift_003f89cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f89cc");
extern "C" u32 __h18_lift_003f89cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(sp);
    r2 = (((r2 << 30u)) >= 32u ? 0u : ((r2) << (((r2 << 30u)) & 31u)));
    r12 = (((r0 << 24u)) >= 32u ? 0u : ((r12) << (((r0 << 24u)) & 31u)));
    r3 = (r12) | ((r3 << 13u));
    r2 = (r3) | ((r2 >> 8u));
    r0 = 0x0u;
    r3 = r0;
    r2 = (r2) | (0x200000u);
    r0 = (r0) | (r1);
    r1 = (r2) | (r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dd7b8, 48)
extern "C" u32 __h18_lift_001dd7b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dd7b8");
extern "C" u32 __h18_lift_001dd7b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44d198u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0xf0u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (!Z) { r1 = 0x0u; }
    r0 = (r1) ^ (0x1u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00227dc4, 48)
extern "C" u32 func_00227dc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 - 0x4u);
    u32 t1 = (t0 < 0x32u) ? (0x0u) : (t0);
    u32 t2 = (t0 >= 0x32u) ? (0x1u) : (t1);
    u32 t3 = (a1 - 0x4u);
    u32 t4 = (t3 < 0x32u) ? (0x0u) : (t3);
    u32 t5 = (t3 >= 0x32u) ? (0x1u) : (t4);
    u32 t6 = (t2 == t5) ? (0x1u) : (t2);
    u32 t7 = (t2 != t5) ? (0x0u) : (t6);
    return t7;
}

// DECOMP_FUNC(0x002a260c, 48)
extern "C" u32 __h18_lift_002a260c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a260c");
extern "C" u32 __h18_lift_002a260c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

// DECOMP_FUNC(0x002b49a0, 48)
extern "C" u32 __h18_lift_002b49a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b49a0");
extern "C" u32 __h18_lift_002b49a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x14u));
    r1 = (r0) + ((r1 << 4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = (r1) + (r3);
    if (!Z) { r3 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { _cfg_wr32(r2, r3); }
    r2 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x8u)); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = (r0) + (r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003811cc, 48)
extern "C" u32 __h18_lift_003811cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003811cc");
extern "C" u32 __h18_lift_003811cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x3cu));
    r12 = 0x180u;
    r12 = (r12) & ~(r1); _cfg_logic_f(r12, N, Z);
    r3 = (r2) & ~(0x7e0u);
    r2 = (r1) & ~(0x60u);
    if (Z) { r2 = (r2) | (0x40u); }
    r12 = 0x240u;
    r1 = (r12) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (Z) { r2 = (r2) | (0x20u); }
    r1 = (r3) | (r2);
    _cfg_wr32((r0 + 0x3cu), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015a2ec, 52)
extern "C" u32 __h18_lift_0015a2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a2ec");
extern "C" u32 __h18_lift_0015a2ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd8((r0 + 0x7u));
    if (!Z) { r1 = (r1) | (0x1u); }
    if (Z) { r1 = (r1) & ~(0x1u); }
    _cfg_wr8((r0 + 0x7u), r1);
    r0 = _cfg_rd32((r0 + 0x68u));
    r1 = (r1) & (0xffu);
    r0 = r0;
    r2 = _cfg_rd16((r0 + 0x6cu));
    _cfg_wr8((r0 + 0xfu), r1);
    r1 = (r2) | (0x4u);
    _cfg_wr16((r0 + 0x6cu), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a083c, 52)
extern "C" u32 __h18_lift_001a083c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001a083c");
extern "C" u32 __h18_lift_001a083c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r1 = _cfg_rd32((r0 + 0x18u));
    { u32 _a = (r0 + 0xb8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r12 = 0x2u;
    r4 = 0x18u;
    r1 = (r12) + ((r1 << 2u));
    r1 = _cfg_rd16((r3 + r1));
    r1 = (r4) + ((r1 << 5u));
    r1 = _cfg_rd32((r2 + r1));
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002263a0, 52)
extern "C" u32 __h18_lift_002263a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002263a0");
extern "C" u32 __h18_lift_002263a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r2;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    }
    s[6] = _cfg_rd32(r1);
    s[4] = _cfg_rd32((r2 + 0x8u));
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[5] = _cfg_rd32((r1 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[8]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[3]) * _cfg_f32(s[7])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[5]) * _cfg_f32(s[8])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[6]) * _cfg_f32(s[4])));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023d368, 52)
extern "C" u32 __h18_lift_0023d368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d368");
extern "C" u32 __h18_lift_0023d368(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[12]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[13]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[14]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[12]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[13]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[14]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[12]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[13]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[14]));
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

// DECOMP_FUNC(0x0023d39c, 52)
extern "C" u32 __h18_lift_0023d39c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d39c");
extern "C" u32 __h18_lift_0023d39c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[12])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[4]) * _cfg_f32(s[12])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[8]) * _cfg_f32(s[12])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[5]) * _cfg_f32(s[13])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[9]) * _cfg_f32(s[13])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[6]) * _cfg_f32(s[14])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[10]) * _cfg_f32(s[14])));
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

// DECOMP_FUNC(0x0023e55c, 52)
extern "C" u32 __h18_lift_0023e55c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023e55c");
extern "C" u32 __h18_lift_0023e55c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[12]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[13]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[14]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[12]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[13]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[14]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[12]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[13]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[14]));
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

// DECOMP_FUNC(0x002a1a08, 52)
extern "C" u32 __h18_lift_002a1a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1a08");
extern "C" u32 __h18_lift_002a1a08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32(r0, s[3]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32(r0, s[3]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a7060, 52)
extern "C" u32 __h18_lift_002a7060(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_002a7060");
extern "C" u32 __h18_lift_002a7060(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r12 = 0x0u;
    s[0] = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r0 + 0x10u), r12);
    _cfg_wr32((r0 + 0x14u), r12);
    r4 = 0x1u;
    _cfg_wr32((r0 + 0x18u), r12);
    _cfg_wr16((r0 + 0x2cu), r4);
    _cfg_wr16((r0 + 0x2eu), r4);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr32((r0 + 0xcu), s[0]);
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

// DECOMP_FUNC(0x002a8a58, 52)
extern "C" u32 __h18_lift_002a8a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8a58");
extern "C" u32 __h18_lift_002a8a58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[8] = _cfg_rd32(_b + 32u);
    }
    { u32 _b = r2;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    s[11] = _cfg_rd32(_b + 8u);
    }
    s[12] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[9]));
    s[13] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[9]));
    s[14] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[9]));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[1]) * _cfg_f32(s[10])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[4]) * _cfg_f32(s[10])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[7]) * _cfg_f32(s[10])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[2]) * _cfg_f32(s[11])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[5]) * _cfg_f32(s[11])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[8]) * _cfg_f32(s[11])));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[12]);
    _cfg_wr32(_b + 4u, s[13]);
    _cfg_wr32(_b + 8u, s[14]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035bbc4, 52)
extern "C" u32 __h18_lift_0035bbc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035bbc4");
extern "C" u32 __h18_lift_0035bbc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32(r1);
    r2 = 0x0u;
    _cfg_wr8((r3 + 0x8u), r2);
    { u32 _a = (r0 + 0xcu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32(r1);
    r2 = (r2) + ((r3 << 1u));
    r2 = _cfg_rd16(r2);
    _cfg_wr16((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035c00c, 52)
extern "C" u32 __h18_lift_0035c00c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c00c");
extern "C" u32 __h18_lift_0035c00c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32(r1);
    r2 = 0x0u;
    _cfg_wr8((r3 + 0x8u), r2);
    { u32 _a = (r0 + 0xcu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32(r1);
    r2 = (r2) + ((r3 << 1u));
    r2 = _cfg_rd16(r2);
    _cfg_wr16((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035c2f8, 52)
extern "C" u32 __h18_lift_0035c2f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c2f8");
extern "C" u32 __h18_lift_0035c2f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32(r0, r0);
    r2 = (r0) + (0xcu);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x4u), r0);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x10u), r2);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr8((r0 + 0x24u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014720c, 56)
extern "C" u32 __h18_lift_0014720c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014720c");
extern "C" u32 __h18_lift_0014720c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r3 = 0x0u;
    if (N != V) { r2 = r3; }
    _cfg_wr32((r0 + 0x18u), r2);
    r0 = _cfg_rd32((r0 + 0x68u));
    r0 = r0;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (N != V) { r1 = r2; }
    r2 = _cfg_rd16((r0 + 0x6cu));
    _cfg_wr32((r0 + 0x20u), r1);
    r2 = (r2) | (0x2u);
    _cfg_wr16((r0 + 0x6cu), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a0870, 56)
extern "C" u32 __h18_lift_001a0870(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001a0870");
extern "C" u32 __h18_lift_001a0870(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r1 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32((r0 + 0xbcu));
    r12 = 0x2u;
    r3 = _cfg_rd32((r0 + 0xb4u));
    r1 = (r12) + ((r1 << 2u));
    r4 = 0x18u;
    r1 = _cfg_rd16((r2 + r1));
    r1 = (r4) + ((r1 << 5u));
    r1 = _cfg_rd32((r3 + r1));
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023d5ac, 56)
extern "C" u32 camp_func_0023d5ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 != 0x0u) ? (0x100u) : (a0);
    u32 t1 = (a1 != 0x0u) ? (0x200u) : (a1);
    u32 t2 = (t0 | t1);
    u32 t3 = (a2 != 0x0u) ? (0x400u) : (t1);
    u32 t4 = (a2 == 0x0u) ? (0x0u) : (t3);
    u32 t5 = (t2 | t4);
    u32 t6 = (a3 != 0x0u) ? (0x800u) : (t4);
    u32 t7 = (a3 == 0x0u) ? (0x0u) : (t6);
    u32 t8 = (t5 | t7);
    return t8;
}
