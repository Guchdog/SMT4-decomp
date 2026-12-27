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


// Batch 10, group C: candidates 68-100 from tools/find_candidates.py.

// DECOMP_FUNC(0x002a2db4, 40)
extern "C" u32 __h18_lift_002a2db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2db4");
extern "C" u32 __h18_lift_002a2db4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r1);
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1 + 0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = 0x0u; }
    r2 = _cfg_rd32((r1 + 0x48u));
    r1 = (r1) + (0x10u);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c3344, 40)
extern "C" void camp_func_002c3344(u32* object) {
    for (u32 i = 0; i < 8; ++i) {
        object[i] = 0;
    }
}

// DECOMP_FUNC(0x002c5f7c, 40)
extern "C" u32 ui_func_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 == 0x1u) ? (0x0u) : (0x1u);
    u32 t1 = (t0 | (a0 << 0x4u));
    u32 t2 = (a1 != 0x0u) ? (0x1000u) : (a0);
    u32 t3 = (a1 == 0x0u) ? (0x0u) : (t2);
    u32 t4 = (t3 | t1);
    u32 t5 = (t4 | 0xf00u);
    return t5;
}

// DECOMP_FUNC(0x003105b4, 40)
extern "C" u32 __h18_lift_003105b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003105b4");
extern "C" u32 __h18_lift_003105b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = _cfg_rd32((sp + 0x8u));
    r12 = _cfg_rd32((sp + 0x4u));
    r12 = (r12) | ((r4 << 8u));
    r0 = (r12) | ((r0 << 16u));
    r0 = (r0) | ((r1 << 20u));
    r0 = (r0) | ((r2 << 24u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = (r0) | ((r3 << 28u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00337c40, 40)
extern "C" void camp_func_00337c40(volatile u8* object, u32 first, u32 second) {
    volatile u32* const count = reinterpret_cast<volatile u32*>(object + 0x3f0);
    volatile u32* const record = reinterpret_cast<volatile u32*>(object + (*count << 3));
    record[0x1f0 / 4] = second;
    volatile u32* const next_record = reinterpret_cast<volatile u32*>(object + (*count << 3));
    next_record[0x1f4 / 4] = first;
    *count = *count + 1;
}

// DECOMP_FUNC(0x0034dd44, 40)
extern "C" u32 __h18_lift_0034dd44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034dd44");
extern "C" u32 __h18_lift_0034dd44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r3 = (r1) + ((r1 << 2u));
    r1 = (r3) + ((r1 << 6u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r2 = 0x5au;
    r0 = _cfg_rd32(r0);
    r1 = (r2) + ((r1 << 2u));
    r0 = _cfg_rd16((r0 + r1));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035d9d0, 40)
extern "C" u32 __h18_lift_0035d9d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d9d0");
extern "C" u32 __h18_lift_0035d9d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    r1 = (r0) + (0x4u);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x10u), r2);
    _cfg_wr32((r0 + 0x14u), r2);
    _cfg_wr32((r0 + 0x18u), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00385d6c, 40)
extern "C" void func_00385d6c() {
    
}

// DECOMP_FUNC(0x003eb258, 40)
extern "C" u32 __h18_lift_003eb258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eb258");
extern "C" u32 __h18_lift_003eb258(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r0) + (0x10u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = (r0) + (0x1cu);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r1 + 0x14u), r12);
    { u32 _a = (r1 + 0xcu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r1 + 0x1cu), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027f170, 44)
extern "C" u32 __h18_lift_0027f170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f170");
extern "C" u32 __h18_lift_0027f170(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[6]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[7]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[3], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { r0 = 0x1u; }
    if (N != V) { r0 = 0x0u; }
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

// DECOMP_FUNC(0x002a4600, 44)
extern "C" u32 __h18_lift_002a4600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a4600");
extern "C" u32 __h18_lift_002a4600(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0 << 1u);
    r0 = (r1 << 8u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x4u; }
    r2 = (r1 >> 24u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = (r0) | (0x1u); }
    r2 = 0xff000000u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = (r0) | (0x2u); }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x5u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b777c, 44)
extern "C" u32 __h18_lift_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c");
extern "C" u32 __h18_lift_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r12 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32(r3, r0);
    r3 = _cfg_rd32(r2);
    r3 = (r3) - (0x1u);
    _cfg_wr32(r2, r3);
    _cfg_wr32(r1, r12);
    _cfg_wr32((r1 + 0x4u), r12);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034dd6c, 44)
extern "C" u32 __h18_lift_0034dd6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034dd6c");
extern "C" u32 __h18_lift_0034dd6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r3 = (r1) + ((r1 << 2u));
    r1 = (r3) + ((r1 << 6u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r2 = 0x40u;
    r0 = _cfg_rd32(r0);
    r1 = (r2) + ((r1 << 2u));
    r0 = (r0) + (r1);
    s[0] = _cfg_rd32(r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b6fc, 44)
extern "C" u32 __h18_lift_0035b6fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b6fc");
extern "C" u32 __h18_lift_0035b6fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x11u;
    r2 = 0x4u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b728, 44)
extern "C" u32 __h18_lift_0035b728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b728");
extern "C" u32 __h18_lift_0035b728(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x11u;
    r2 = 0x3u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b754, 44)
extern "C" u32 __h18_lift_0035b754(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b754");
extern "C" u32 __h18_lift_0035b754(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x8u;
    r2 = 0x1u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b814, 44)
extern "C" u32 __h18_lift_0035b814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b814");
extern "C" u32 __h18_lift_0035b814(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x8u;
    r2 = 0x2u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b840, 44)
extern "C" u32 __h18_lift_0035b840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b840");
extern "C" u32 __h18_lift_0035b840(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x8u;
    r2 = 0x3u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b86c, 44)
extern "C" u32 __h18_lift_0035b86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b86c");
extern "C" u32 __h18_lift_0035b86c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x11u;
    r2 = 0x6u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b898, 44)
extern "C" u32 __h18_lift_0035b898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b898");
extern "C" u32 __h18_lift_0035b898(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x0u;
    r2 = 0x7u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr16((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = r3;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b8c4, 44)
extern "C" u32 __h18_lift_0035b8c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b8c4");
extern "C" u32 __h18_lift_0035b8c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x11u;
    r2 = 0x2u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b95c, 44)
extern "C" u32 __h18_lift_0035b95c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b95c");
extern "C" u32 __h18_lift_0035b95c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x7u;
    r2 = 0x1u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b988, 44)
extern "C" u32 __h18_lift_0035b988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b988");
extern "C" u32 __h18_lift_0035b988(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x0u;
    r2 = 0x1bu;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr16((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = r3;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b9b4, 44)
extern "C" u32 __h18_lift_0035b9b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b9b4");
extern "C" u32 __h18_lift_0035b9b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x0u;
    r2 = 0xcu;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr16((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = r3;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035b9e0, 44)
extern "C" u32 __h18_lift_0035b9e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b9e0");
extern "C" u32 __h18_lift_0035b9e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x0u;
    r2 = 0xau;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr16((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = r3;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035baa0, 44)
extern "C" u32 __h18_lift_0035baa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035baa0");
extern "C" u32 __h18_lift_0035baa0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x0u;
    r2 = 0xdu;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr16((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = r3;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035bacc, 44)
extern "C" u32 __h18_lift_0035bacc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035bacc");
extern "C" u32 __h18_lift_0035bacc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x7u;
    r2 = 0x2u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035baf8, 44)
extern "C" u32 __h18_lift_0035baf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035baf8");
extern "C" u32 __h18_lift_0035baf8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x0u;
    r2 = 0x9u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr16((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = r3;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035bb48, 44)
extern "C" u32 __h18_lift_0035bb48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035bb48");
extern "C" u32 __h18_lift_0035bb48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x7u;
    r2 = 0x3u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035bb98, 44)
extern "C" u32 __h18_lift_0035bb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035bb98");
extern "C" u32 __h18_lift_0035bb98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(r1);
    r3 = 0x11u;
    r2 = 0x5u;
    _cfg_wr8((r12 + 0x8u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0xau), r2);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035c210, 44)
extern "C" u32 __h18_lift_0035c210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c210");
extern "C" u32 __h18_lift_0035c210(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r1);
    r1 = 0x4u;
    _cfg_wr8((r2 + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) - (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00379ad0, 44)
extern "C" u32 __h18_lift_00379ad0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379ad0");
extern "C" u32 __h18_lift_00379ad0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x70u));
    r2 = _cfg_rd32((r0 + 0x6cu));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { r1 = (r1) + (0x1u); }
    if (N != V) { _cfg_wr32((r0 + 0x70u), r1); }
    r1 = _cfg_rd32((r0 + 0xacu));
    r2 = _cfg_rd32((r0 + 0xa8u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { r1 = (r1) + (0x1u); }
    if (N != V) { _cfg_wr32((r0 + 0xacu), r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00380884, 44)
extern "C" u32 __h18_lift_00380884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380884");
extern "C" u32 __h18_lift_00380884(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x190u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    return r0;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr32((r3 + 0x450u), r1); }
    _cfg_wr8((r3 + 0x45cu), r0);
    if (!Z) { _cfg_wr32((r3 + 0x454u), r2); }
    return r0;
    return r0;
}
