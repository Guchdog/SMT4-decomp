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


// Address-local leaf routines reconstructed from the original ARM code.
// DECOMP_FUNC(0x001ab894, 24)
extern "C" u32 __h18_lift_001ab894(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ab894");
extern "C" u32 __h18_lift_001ab894(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ab8a8; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001ab8a8:;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00100c74, 28)
extern "C" u16* crt_func_00100c74(u16* dst, const u16* src, u32 n) {
    u16* d = dst;
    while (n != 0u) {
        u16 ch = *src;
        *d++ = ch;
        if (ch != 0u) {
            ++src;
        }
        --n;
    }
    return dst;
}
// DECOMP_FUNC(0x001524e8, 36)
extern "C" u32 script_vm_func_001524e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return a0;
}
// DECOMP_FUNC(0x00379ba0, 40)
extern "C" u32 __h18_lift_00379ba0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379ba0");
extern "C" u32 __h18_lift_00379ba0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    r0 = _cfg_rd32(r0);
    r2 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00379bc4; }
    r1 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r1 + 0xcu));
    r1 = _cfg_rd32((r3 + 0xcu));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00379bc4:;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002396f8, 60)
extern "C" u32 func_002396f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
L_002396fc:;
    r2 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00239718; }
    r2 = (r0) + (r1);
    r2 = _cfg_rd8((r2 + 0x1u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00239720; }
L_00239718:;
    r0 = 0x0u;
    return r0;
L_00239720:;
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002396fc; }
    r0 = 0x1u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002c55e4, 64)
extern "C" u32 __h18_lift_002c55e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c55e4");
extern "C" u32 __h18_lift_002c55e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002c55fc; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002c5600; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002c5604; }
L_002c55fc:;
    s[0] = s[1];
L_002c5600:;
    return r0;
L_002c5604:;
    s[2] = r1;
    s[3] = r0;
    s[4] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[1])));
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00339404, 64)
extern "C" u32 __h18_lift_00339404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00339404");
extern "C" u32 __h18_lift_00339404(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
L_00339408:;
    r3 = (r0) + ((r2 << 2u));
    r3 = (r3) + (0x2000u);
    r3 = _cfg_rd32((r3 + 0x134u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00339430; }
    r3 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_00339430; }
    r0 = 0x1u;
    return r0;
L_00339430:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x2au, N, Z, C, V);
    if (N != V) { goto L_00339408; }
    r0 = 0x0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003b3564, 68)
extern "C" u32 func_003b3564(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_003b356c:;
    r3 = (r1) + (r2);
    r12 = (r0) + (r2);
    r4 = _cfg_rd8((r3 + 0xcu));
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r2, 0x14u, N, Z, C, V);
    _cfg_wr8((r12 + 0xcu), r4);
    r3 = _cfg_rd8((r3 + 0xdu));
    _cfg_wr8((r12 + 0xdu), r3);
    if (!C) { goto L_003b356c; }
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r0 + 0x4u), r2);
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0025a274, 72)
extern "C" u32 __h18_lift_0025a274(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025a274");
extern "C" u32 __h18_lift_0025a274(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0025a2ac; }
    r1 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025a2ac; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0025a2b4; }
    s[0] = _cfg_rd32((r1 + 0x38u));
    s[1] = _cfg_rd32((r1 + 0x48u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_0025a2b4; }
L_0025a2ac:;
    r0 = 0x1u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0025a2b4:;
    r0 = 0x0u;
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
// DECOMP_FUNC(0x0033692c, 72)
extern "C" u32 __h18_lift_0033692c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033692c");
extern "C" u32 __h18_lift_0033692c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x1fc0u);
    r1 = 0x4u;
    r3 = _cfg_rd32(r0);
L_00336938:;
    r0 = (r1) + ((r1 << 4u));
    r0 = (r0) + ((r1 << 6u));
    r0 = (r3) + ((r0 << 3u));
    r2 = _cfg_rd32(r0);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_00336960; }
    _cfg_logic_f((r2) & (0x40u), N, Z);
    if (!Z) { goto L_00336960; }
    _cfg_logic_f((r2) & (0x10u), N, Z);
    if (!Z) { goto L_00336970; }
L_00336960:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x36u, N, Z, C, V);
    if (N != V) { goto L_00336938; }
    r0 = 0x0u;
L_00336970:;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00368588, 72)
extern "C" u32 __h18_lift_00368588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00368588");
extern "C" u32 __h18_lift_00368588(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_003685cc; }
    r1 = (r1) + (0x164u);
    { u32 _b = r1;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_003685cc; }
L_003685ac:;
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_003685ac; }
L_003685cc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e8884, 72)
extern "C" u32 __h18_lift_003e8884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8884");
extern "C" u32 __h18_lift_003e8884(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x2u;
    r0 = r0;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r12 = 0x1u;
    r0 = (r2) + (0x8u);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    if (Z || (N != V)) { goto L_003e88c4; }
L_003e88a0:;
    r4 = _cfg_rd32((r2 + 0x4u));
    r4 = (r12) & ~(r4); _cfg_logic_f(r4, N, Z);
    if (Z) { r4 = _cfg_rd32(r0); }
    r12 = (r12 << 1u);
    r0 = (r0) + (0x4u);
    if (Z) { _cfg_wr32(r1, r4); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_003e88a0; }
L_003e88c4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00153160, 76)
extern "C" u32 func_00153160(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0xeu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015319c; }
    r1 = 0x4e8264u;
    r2 = _cfg_rd8((r1 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00153194; }
    r1 = _cfg_rd8((r1 + 0x19u));
    r0 = _cfg_rd8((r0 + 0xfu));
    r0 = (r1) - (r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015319c; }
L_00153194:;
    r0 = 0x0u;
    return r0;
L_0015319c:;
    r0 = 0x1u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0033a7d4, 76)
extern "C" u32 __h18_lift_0033a7d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033a7d4");
extern "C" u32 __h18_lift_0033a7d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x1fc0u);
    r3 = 0x0u;
    r0 = _cfg_rd32(r0);
    r1 = 0x4u;
L_0033a7e4:;
    r2 = (r1) + ((r1 << 4u));
    r2 = (r2) + ((r1 << 6u));
    r2 = _cfg_rd32((r0 + (r2 << 3u)));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_0033a810; }
    r1 = (r1) + (0x1u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    (void)_cfg_sub_f(r1, 0x36u, N, Z, C, V);
    if (N != V) { goto L_0033a7e4; }
    r0 = r3;
    return r0;
L_0033a810:;
    r2 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 6u));
    r0 = (r0) + ((r1 << 3u));
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00381ad8, 76)
extern "C" u32 __h18_lift_00381ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00381ad8");
extern "C" u32 __h18_lift_00381ad8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0x9u));
    r12 = 0x1u;
    _cfg_logic_f((r2) & (((r1 >= 32u) ? 0u : (r12 << (r1 & 31u)))), N, Z);
    r3 = r0;
    r0 = (~(0x0u));
    if (Z) { goto L_00381b18; }
    r1 = (r1) + ((r1 << 2u));
    r2 = 0x0u;
    r1 = (r3) + ((r1 << 4u));
L_00381afc:;
    r3 = (r1) + ((r2 << 2u));
    r3 = _cfg_rd32((r3 + 0x10u));
    (void)_cfg_add_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_00381b1c; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x14u, N, Z, C, V);
    if (N != V) { goto L_00381afc; }
L_00381b18:;
    return r0;
L_00381b1c:;
    r0 = r2;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x001408c0, 80)
extern "C" u32 func_001408c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr8((r0 + 0x14u), r1);
    _cfg_wr8((r0 + 0x15u), r1);
    _cfg_wr8((r0 + 0x16u), r1);
    _cfg_wr8((r0 + 0x17u), r1);
    _cfg_wr16((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x58u), r1);
    _cfg_wr32((r0 + 0x5cu), r1);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    return r0;
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0x1e8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014090c; }
    r0 = _cfg_rd32((r1 + 0x1ecu));
    r1 = _cfg_rd32((r1 + 0x1e8u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0014090c:;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0028c8d0, 80)
extern "C" u32 __h18_lift_0028c8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028c8d0");
extern "C" u32 __h18_lift_0028c8d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z || (N != V)) { goto L_0028c91c; }
    _cfg_wr32((r0 + 0x7cu), s[0]);
    s[1] = _cfg_rd32((r0 + 0x74u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    r2 = _cfg_rd32((r0 + 0x148u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028c91c; }
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x14cu));
    r3 = _cfg_rd32((r2 + 0x28u));
    r2 = _cfg_rd32((r2 + 0x1cu));
    r0 = r1 + (r0 * r3);
    r0 = _cfg_rd32((r2 + (r0 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x40u), s[0]); }
L_0028c91c:;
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
// DECOMP_FUNC(0x00139f84, 84)
extern "C" u32 func_00139f84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    r0 = r1;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = (0x0u) - (r2);
    r1 = (r12) - (r0);
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (N == V) { goto L_00139fb8; }
    r1 = (r1) + (r2);
    r1 = (r1) * (r3);
    r0 = (r0) + (_cfg_asr32(r1, 7u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
L_00139fb0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_00139fb8:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_00139fb0; }
    r1 = (r1) - (r2);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r1 = (r1) * (r3);
    r0 = (r0) + (_cfg_asr32(r1, 7u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002befdc, 84)
extern "C" u32 __h18_lift_002befdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002befdc");
extern "C" u32 __h18_lift_002befdc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + ((r1 << 5u));
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x1ecu);
    r0 = r2;
    r1 = _cfg_rd32(r4);
    r2 = (r1) + (0x1u);
    r3 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002bf02c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_002bf02c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00362f20, 84)
extern "C" u32 __h18_lift_00362f20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00362f20");
extern "C" u32 __h18_lift_00362f20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x34u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r5) + (0x10u);
    r6 = r4;
    { u32 _a = (r0 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    goto L_00362f64;
L_00362f50:;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
L_00362f64:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { goto L_00362f50; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00365998, 84)
extern "C" u32 __h18_lift_00365998(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00365998");
extern "C" u32 __h18_lift_00365998(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x1cu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r5) + (0x10u);
    r6 = r4;
    { u32 _a = (r0 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    goto L_003659dc;
L_003659c8:;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
L_003659dc:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { goto L_003659c8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00367c14, 84)
extern "C" u32 __h18_lift_00367c14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00367c14");
extern "C" u32 __h18_lift_00367c14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x38u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r5) + (0x10u);
    r6 = r4;
    { u32 _a = (r0 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    goto L_00367c58;
L_00367c44:;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
L_00367c58:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { goto L_00367c44; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00370550, 84)
extern "C" u32 __h18_lift_00370550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370550");
extern "C" u32 __h18_lift_00370550(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r5) + (0x10u);
    r6 = r4;
    { u32 _a = (r0 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    goto L_00370594;
L_00370580:;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
L_00370594:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { goto L_00370580; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003766b8, 84)
extern "C" u32 __h18_lift_003766b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003766b8");
extern "C" u32 __h18_lift_003766b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r5) + (0x10u);
    r6 = r4;
    { u32 _a = (r0 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    goto L_003766fc;
L_003766e8:;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
L_003766fc:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { goto L_003766e8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00337020, 88)
extern "C" u32 __h18_lift_00337020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00337020");
extern "C" u32 __h18_lift_00337020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    r3 = (r3) + (0x1c00u);
    r3 = (r3) + (0x298u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r12 = _cfg_rd32(r3);
    r0 = 0x0u;
    r2 = 0x4u;
L_0033703c:;
    r3 = (r2) + ((r2 << 2u));
    r3 = (r3) + ((r2 << 6u));
    r3 = (r12) + ((r3 << 2u));
    r4 = _cfg_rd32((r3 + 0x50u));
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r4) & (0x80u), N, Z); }
    if (Z) { goto L_00337064; }
    r3 = _cfg_rd8s((r3 + 0x44u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x1u); }
L_00337064:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x36u, N, Z, C, V);
    if (N != V) { goto L_0033703c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00396534, 88)
extern "C" u32 engine_func_00396534(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    r3 = r1;
    r2 = r1;
    _cfg_wr16((r0 + 0xa0u), r1);
L_00396558:;
    r12 = (r0) + ((r3 << 2u));
    r3 = (r3) + (0x1u);
    r2 = (r2) + (0x2u);
    r4 = (r0) + ((r3 << 2u));
    _cfg_wr32((r12 + 0x18u), r1);
    (void)_cfg_sub_f(r2, 0x20u, N, Z, C, V);
    r3 = (r3) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r1);
    if (N != V) { goto L_00396558; }
    _cfg_wr32((r0 + 0x98u), r1);
    _cfg_wr32((r0 + 0x9cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a89ec, 88)
extern "C" u32 __h18_lift_003a89ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a89ec");
extern "C" u32 __h18_lift_003a89ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x14u));
    r1 = (r0) + ((r1 << 3u));
    r2 = (r1) + (0xa400u);
    r2 = (r2) + (0x1b8u);
    r1 = (r1) + (0xa400u);
    r1 = (r1) + (0x1bcu);
    r2 = _cfg_rd32(r2);
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a8a24; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003a8a40; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a8a40; }
L_003a8a24:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    if (Z) { goto L_003a8a38; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + r2));
L_003a8a38:;
    /* nop/hint */
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003a8a40:;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003ac42c, 88)
extern "C" u32 __h18_lift_003ac42c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ac42c");
extern "C" u32 __h18_lift_003ac42c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x14u));
    r1 = (r0) + ((r1 << 3u));
    r2 = (r1) + (0xa400u);
    r2 = (r2) + (0x1b8u);
    r1 = (r1) + (0xa400u);
    r1 = (r1) + (0x1bcu);
    r2 = _cfg_rd32(r2);
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ac464; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003ac480; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ac480; }
L_003ac464:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    if (Z) { goto L_003ac478; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + r2));
L_003ac478:;
    /* nop/hint */
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003ac480:;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002629a8, 92)
extern "C" u32 __h18_lift_002629a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002629a8");
extern "C" u32 __h18_lift_002629a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
L_002629ac:;
    r3 = (r2) + ((r1 << 1u));
    r3 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002629d8; }
    r12 = _cfg_rd32((r0 + 0x178u));
    r12 = (r0) + ((r12 << 1u));
    r12 = (r12) + (0x100u);
    _cfg_wr16((r12 + 0x46u), r3);
    r3 = _cfg_rd32((r0 + 0x178u));
    r3 = (r3) + (0x1u);
    _cfg_wr32((r0 + 0x178u), r3);
L_002629d8:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002629ac; }
    r1 = _cfg_rd32((r0 + 0x178u));
    (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V);
    if (N == V) { goto L_00262a00; }
    r1 = (r0) + ((r1 << 1u));
    r1 = (r1) + (0x100u);
    r0 = 0x0u;
    _cfg_wr16((r1 + 0x46u), r0);
L_00262a00:;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0039611c, 92)
extern "C" u32 __h18_lift_0039611c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039611c");
extern "C" u32 __h18_lift_0039611c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (r0) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x58u), r1); }
    r0 = _cfg_rd32((r4 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0039614c; }
    r1 = _cfg_rd8((r4 + 0x8u));
    r1 = (r1) & ~(0x1u);
    _cfg_wr8((r4 + 0x8u), r1);
L_0039614c:;
    r0 = _cfg_rd32((r4 + 0x68u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00396164; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00396164:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    return r0;
}
// DECOMP_FUNC(0x00235eec, 96)
extern "C" u32 __h18_lift_00235eec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235eec");
extern "C" u32 __h18_lift_00235eec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    if (Z) { goto L_00235f0c; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00235f10; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32(r0); }
    if (!Z) { goto L_00235f10; }
L_00235f0c:;
    _cfg_wr32((r0 + 0x4u), r2);
L_00235f10:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00235f44; }
    r3 = _cfg_rd32((r0 + 0x4u));
    r2 = 0x0u;
    r3 = (r3) + (r1);
    r1 = _cfg_rd32(r0);
    r4 = _cfg_sub_f(r1, r3, N, Z, C, V);
    { u32 _sa = (r2), _sb = (r2), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r12 = static_cast<u32>(_sw); N = (r12 >> 31) != 0; Z = (r12 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r12)) >> 31) != 0); }
    if (N != V) { goto L_00235f40; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
    if (N == V) { r1 = r3; }
L_00235f40:;
    _cfg_wr32((r0 + 0x4u), r1);
L_00235f44:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002d56fc, 96)
extern "C" u32 __h18_lift_002d56fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d56fc");
extern "C" u32 __h18_lift_002d56fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x68u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002d5754; }
    r0 = _cfg_rd32((r0 + 0x2cu));
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x150u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d5754; }
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x154u));
    r3 = _cfg_rd32((r2 + 0x28u));
    r2 = _cfg_rd32((r2 + 0x1cu));
    r0 = r1 + (r0 * r3);
    r0 = _cfg_rd32((r2 + (r0 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d5754; }
    s[0] = _cfg_rd32((r0 + 0x38u));
    s[1] = _cfg_rd32((r0 + 0x48u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { r0 = 0x0u; }
    if (C && !Z) { goto L_002d5758; }
L_002d5754:;
    r0 = 0x1u;
L_002d5758:;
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
// DECOMP_FUNC(0x003eaf4c, 96)
extern "C" u32 func_003eaf4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) - (0xcu);
    r2 = _cfg_rd32((r0 + 0x218u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x21cu)); }
    if (!Z) { r2 = 0x1u; }
    if (Z) { goto L_003eaf7c; }
L_003eaf64:;
    r3 = (r0) + ((r2 << 3u));
    r12 = _cfg_rd32((r3 + 0x218u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_003eaf80; }
    r0 = (r0) + ((r2 << 3u));
    r0 = _cfg_rd32((r0 + 0x21cu));
L_003eaf7c:;
    return r0;
L_003eaf80:;
    r3 = _cfg_rd32((r3 + 0x220u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_003eaf98; }
    r0 = (r0) + ((r2 << 3u));
    r0 = _cfg_rd32((r0 + 0x224u));
    return r0;
L_003eaf98:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003eaf64; }
    r0 = 0x0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00377270, 100)
extern "C" u32 __h18_lift_00377270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377270");
extern "C" u32 __h18_lift_00377270(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r12 = 0x0u;
    r4 = _cfg_rd32((r2 + 0x18u));
    sp = (sp) - (0xcu);
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (!Z) { r12 = 0x1u; }
    _cfg_logic_f((r4) & (0x2u), N, Z);
    if (!Z) { r12 = (r12) | (0x2u); }
    _cfg_logic_f((r4) & (0x4u), N, Z);
    if (!Z) { r12 = (r12) | (0x4u); }
    _cfg_logic_f((r4) & (0x8u), N, Z);
    if (!Z) { r12 = (r12) | (0x8u); }
    _cfg_logic_f((r4) & (0x10u), N, Z);
    r4 = _cfg_rd8((r2 + 0x29u));
    if (!Z) { r12 = (r12) | (0x10u); }
    s[0] = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) | (0x20u); }
    _cfg_wr32(sp, r12);
    _cfg_wr32((sp + 0x4u), s[0]);
    r12 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r12 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0014cfd4, 108)
extern "C" u32 __h18_lift_0014cfd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014cfd4");
extern "C" u32 __h18_lift_0014cfd4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x6800u;
    r1 = r0;
    if (Z || (N != V)) { goto L_0014d024; }
L_0014cff8:;
    r4 = (r1) + ((r1 << 1u));
    r4 = (r3) + ((r4 << 2u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { goto L_0014d02c; }
    r1 = (r1) + ((r1 << 1u));
    r1 = _cfg_add_f(r3, (r1 << 2u), N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = (r1) + (r5); }
    if (Z) { goto L_0014d024; }
L_0014d024:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_0014d02c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0014cff8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00158e30, 108)
extern "C" u32 __h18_lift_00158e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158e30");
extern "C" u32 __h18_lift_00158e30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x5800u;
    r1 = r0;
    if (Z || (N != V)) { goto L_00158e80; }
L_00158e54:;
    r4 = (r1) + ((r1 << 1u));
    r4 = (r3) + ((r4 << 2u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { goto L_00158e88; }
    r1 = (r1) + ((r1 << 1u));
    r1 = _cfg_add_f(r3, (r1 << 2u), N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = (r1) + (r5); }
    if (Z) { goto L_00158e80; }
L_00158e80:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_00158e88:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00158e54; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0027e964, 108)
extern "C" u32 __h18_lift_0027e964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e964");
extern "C" u32 __h18_lift_0027e964(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x1fc0u);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r0 = _cfg_rd32(r0);
    r12 = 0x0u;
    r2 = r12;
L_0027e978:;
    r3 = (r2) + ((r2 << 4u));
    r3 = (r3) + ((r2 << 6u));
    r3 = _cfg_rd32((r0 + (r3 << 3u)));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r3) & (0x100u), N, Z); }
    if (Z) { goto L_0027e9b8; }
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_0027e9b8; }
    r3 = (r2) + ((r2 << 4u));
    r2 = (r3) + ((r2 << 6u));
    r1 = 0x6eu;
    r1 = (r1) + ((r2 << 3u));
    r0 = _cfg_rd16s((r0 + r1));
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_0027e9b8:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0027e978; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = (~(0x0u));
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e87d4, 108)
extern "C" u32 __h18_lift_003e87d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e87d4");
extern "C" u32 __h18_lift_003e87d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x7000u;
    r1 = r0;
    if (Z || (N != V)) { goto L_003e8824; }
L_003e87f8:;
    r4 = (r1) + ((r1 << 1u));
    r4 = (r3) + ((r4 << 2u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { goto L_003e882c; }
    r1 = (r1) + ((r1 << 1u));
    r1 = _cfg_add_f(r3, (r1 << 2u), N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = (r1) + (r5); }
    if (Z) { goto L_003e8824; }
L_003e8824:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_003e882c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003e87f8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002b780c, 112)
extern "C" u32 script_vm_func_002b780c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r1) - (r0);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r12 = _cfg_asr32(r12, (_cfg_asr32(r1, 2u)) >= 32u ? 31u : (_cfg_asr32(r1, 2u)));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002b7870; }
    r12 = (((r1 << 29u)) >= 32u ? 0u : ((r12) << (((r1 << 29u)) & 31u))); _cfg_logic_f(r12, N, Z);
    if (!N) { goto L_002b783c; }
    r12 = _cfg_rd32(r0);
    r4 = _cfg_rd32(r3);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { _cfg_wr32(r2, r12); r2 = (r2 + 0x4u); }
L_002b783c:;
    r1 = _cfg_asr32(r1, (_cfg_asr32(r1, 3u)) >= 32u ? 31u : (_cfg_asr32(r1, 3u))); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002b7870; }
L_002b7844:;
    r12 = _cfg_rd32(r0);
    r4 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { _cfg_wr32(r2, r12); r2 = (r2 + 0x4u); }
    r4 = _cfg_rd32(r3);
    r12 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { _cfg_wr32(r2, r12); r2 = (r2 + 0x4u); }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002b7844; }
L_002b7870:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = r2;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00138ac4, 116)
extern "C" u32 __h18_lift_00138ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138ac4");
extern "C" u32 __h18_lift_00138ac4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
L_00138acc:;
    r12 = (r0) + ((r3 << 1u));
    r12 = _cfg_rd16(r12);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00138b14; }
    r4 = (r12) - (0xff00u);
    r4 = (r4) - (0x1u);
    (void)_cfg_sub_f(r4, 0x5du, N, Z, C, V);
    if (!C || Z) { r12 = (r12) + (0x120u); }
    if (!C || Z) { r12 = ((r12) & 0xFFFFu); }
    if (!C || Z) { goto L_00138afc; }
    (void)_cfg_sub_f(r12, 0x3000u, N, Z, C, V);
    if (Z) { r12 = 0x20u; }
L_00138afc:;
    r4 = (r1) + ((r3 << 1u));
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr16(r4, r12);
    if (N != V) { goto L_00138acc; }
    r3 = (r3) - (0x1u);
L_00138b14:;
    r0 = 0x0u;
    r1 = (r1) + ((r3 << 1u));
    _cfg_wr16(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    r0 = _cfg_rd16(r0);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0028412c, 116)
extern "C" u32 func_0028412c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    if (Z) { goto L_00284144; }
    r3 = _cfg_rd32((r0 + 0x38u));
    _cfg_logic_f((r3) & (0x80000000u), N, Z);
    if (Z) { goto L_00284150; }
L_00284144:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return r0;
L_00284150:;
    r3 = (r1) - (0x1u);
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = 0x8u; }
    if (Z || (N != V)) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    r5 = 0x0u;
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_00284194; }
L_0028416c:;
    r4 = (r0) + ((r1 << 1u));
    r12 = _cfg_rd8((r4 + 0x58u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00284194; }
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (Z) { r12 = _cfg_rd8((r4 + 0x59u)); }
    r1 = (r1) + (0x1u);
    if (Z) { r5 = (r5) + (r12); }
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (N != V) { goto L_0028416c; }
L_00284194:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003ead9c, 116)
extern "C" u32 func_003ead9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003eae04; }
    r2 = _cfg_rd32((r1 + 0x8u));
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    if (!Z) { goto L_003eae04; }
L_003eadc4:;
    r12 = (r0) + (r2);
    r3 = (r1) + (r2);
    r4 = _cfg_rd8((r12 + 0xcu));
    r5 = _cfg_rd8((r3 + 0xcu));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_003eae04; }
    r12 = _cfg_rd8((r12 + 0xdu));
    r3 = _cfg_rd8((r3 + 0xdu));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_003eae04; }
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r2, 0x14u, N, Z, C, V);
    if (!C) { goto L_003eadc4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return r0;
L_003eae04:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00339488, 120)
extern "C" u32 __h18_lift_00339488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00339488");
extern "C" u32 __h18_lift_00339488(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x1c00u);
    r1 = 0x0u;
    r2 = 0x6du;
    r7 = 0x60u;
    r6 = 0x50u;
    r12 = (r0) + (0x1fc0u);
    r4 = (r4) + (0x298u);
L_003394a8:;
    r0 = (r1) + ((r1 << 2u));
    r3 = _cfg_rd32(r4);
    r5 = (r0) + ((r1 << 6u));
    r0 = (r7) + ((r5 << 2u));
    r0 = _cfg_rd16s((r3 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003394ec; }
    r8 = _cfg_rd32(r12);
    r9 = (r0) + ((r0 << 4u));
    r0 = (r9) + ((r0 << 6u));
    r0 = _cfg_rd32((r8 + (r0 << 3u)));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003394ec; }
    r0 = (r6) + ((r5 << 2u));
    r5 = _cfg_rd32((r3 + r0));
    r5 = (r5) & ~(0x4000u);
    _cfg_wr32((r3 + r0), r5);
L_003394ec:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_003394a8; }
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
// DECOMP_FUNC(0x002a213c, 124)
extern "C" u32 __h18_lift_002a213c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a213c");
extern "C" u32 __h18_lift_002a213c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r4 = r1;
    r8 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r7 = r3;
    r5 = 0x0u;
L_002a215c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a21b0; }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_002a21a0; }
    (void)_cfg_sub_f(r5, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002a21a0; }
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a21a0; }
    r0 = (r0) + (_cfg_asr32(r7, 1u));
    _cfg_logic_f((r7) & (0x1u), N, Z);
    if (!Z) { r1 = _cfg_rd32(r0); }
    s[0] = s[16];
    if (Z) { r1 = r8; }
    if (!Z) { r1 = _cfg_rd32((r1 + r8)); }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002a21a0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    r4 = (r4 >> 1u);
    if (N != V) { goto L_002a215c; }
L_002a21b0:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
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
// DECOMP_FUNC(0x0033faa4, 128)
extern "C" u32 __h18_lift_0033faa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033faa4");
extern "C" u32 __h18_lift_0033faa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    r12 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
L_0033fab0:;
    r4 = (r2) + (0x800u);
    r3 = (r4 >> 3u);
    r4 = (r4) & (0x7u);
    r5 = _cfg_rd8((r1 + r3));
    r4 = ((r4) >= 32u ? 0u : ((r12) << ((r4) & 31u)));
    _cfg_logic_f((r5) & (r4), N, Z);
    if (Z) { goto L_0033fad8; }
    r5 = _cfg_rd8((r0 + r3));
    r4 = (r4) | (r5);
    _cfg_wr8((r0 + r3), r4);
L_0033fad8:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0033fab0; }
    r2 = 0x0u;
L_0033fae8:;
    r4 = (r2) + (0x820u);
    r3 = (r4 >> 3u);
    r4 = (r4) & (0x7u);
    r5 = _cfg_rd8((r1 + r3));
    r4 = ((r4) >= 32u ? 0u : ((r12) << ((r4) & 31u)));
    _cfg_logic_f((r5) & (r4), N, Z);
    if (Z) { goto L_0033fb10; }
    r5 = _cfg_rd8((r0 + r3));
    r4 = (r4) | (r5);
    _cfg_wr8((r0 + r3), r4);
L_0033fb10:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x200u, N, Z, C, V);
    if (N != V) { goto L_0033fae8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0022c6f8, 136)
extern "C" u32 __h18_lift_0022c6f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c6f8");
extern "C" u32 __h18_lift_0022c6f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = (r0) + ((r1 << 4u));
    r6 = (r0) + ((r2 << 4u));
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (!C) { r7 = 0x0u; }
    if (C) { goto L_0022c77c; }
L_0022c714:;
    r4 = r5;
    r5 = (r5) + (0x10u);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_0022c758; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022c770; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_0022c770;
L_0022c758:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r4 + 0x8u), r7);
    _cfg_wr32((r4 + 0xcu), r7);
L_0022c770:;
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    _cfg_wr32((r4 + 0x4u), r7);
    if (!C) { goto L_0022c714; }
L_0022c77c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003729e8, 140)
extern "C" u32 __h18_lift_003729e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003729e8");
extern "C" u32 __h18_lift_003729e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00372a1c; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x80000000u), N, Z);
    if (!Z) { r4 = r0; }
    if (!Z) { goto L_00372a20; }
L_00372a1c:;
    r4 = 0x0u;
L_00372a20:;
    r0 = _cfg_rd32((r5 + 0x258u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00372a44; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x40000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_00372a44:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00372a5c; }
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r4 = (r4) + (0x8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
L_00372a58:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00372a5c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00372a58; }
    { u32 _b = r6;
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
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x001107f0, 148)
extern "C" u32 __h18_lift_001107f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001107f0");
extern "C" u32 __h18_lift_001107f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_rd32((r0 + 0x10u));
    r0 = _cfg_rd32(r4);
    { u32 _a = (r0 + 0x38u); u32 _wb = (r0 + 0x38u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r1) + (r0); }
    if (Z) { r6 = r7; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00110868; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r0 = (r6) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_add_f(r1, r0, N, Z, C, V); }
    if (!Z) { r0 = r5; }
    if (Z) { goto L_00110854; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00110854:;
    r1 = _cfg_rd32(r5);
    r0 = r5;
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00110868:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32(r4, r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003ad828, 152)
extern "C" u32 __h18_lift_003ad828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ad828");
extern "C" u32 __h18_lift_003ad828(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_003ad86c; }
    r2 = (r3) & (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = _cfg_rd16(r1); }
    r12 = 0x0u;
    if (Z || (N != V)) { goto L_003ad86c; }
L_003ad850:;
    r5 = (r0) + ((r12 << 5u));
    r5 = _cfg_rd16((r5 + 0x4u));
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (Z) { goto L_003ad8b8; }
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003ad850; }
L_003ad86c:;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N != V) { r12 = _cfg_rd16(r1); }
    if (N == V) { goto L_003ad89c; }
L_003ad878:;
    r4 = (r0) + ((r2 << 5u));
    r5 = _cfg_rd16((r4 + 0x4u));
    (void)_cfg_sub_f(r5, r12, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd16((r4 + 0x24u)); }
    if (!Z) { (void)_cfg_sub_f(r4, r12, N, Z, C, V); }
    if (Z) { goto L_003ad8b8; }
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003ad878; }
L_003ad89c:;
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
    r1 = (r0) + ((r3 << 5u));
    r1 = (r1) + (0x4u);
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
    r1 = _cfg_rd16(r0);
    r1 = (r1) + (0x1u);
    _cfg_wr16(r0, r1);
L_003ad8b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00370454, 156)
extern "C" u32 __h18_lift_00370454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370454");
extern "C" u32 __h18_lift_00370454(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    r6 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037049c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r5;
    r2 = (r4) + (0xcu);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r6; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0037049c:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r4) + (0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003704d8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r5;
    r2 = (r4) + (0x8u);
    if (!Z) { r6 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    r1 = r6;
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003704d8:;
    r0 = _cfg_rd32(r5);
    r1 = r4;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    return r0;
}
// DECOMP_FUNC(0x0023fc3c, 164)
extern "C" u32 func_0023fc3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r3 = r2;
    if (Z) { r3 = 0x4u; }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    if (Z) { goto L_0023fc80; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r2 = 0x4u; }
    if (Z) { r3 = 0x32u; }
    if (Z) { goto L_0023fc80; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r2 = 0x36u; }
    if (Z) { r3 = 0x1u; }
    if (Z) { goto L_0023fc80; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r2 = 0x43u; }
    if (Z) { r3 = 0x2au; }
L_0023fc80:;
    r3 = (r3) + (r2);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r0) + (0x1c00u); }
    if (!Z && (N == V)) { r0 = (r0) + (0x298u); }
    if (!Z && (N == V)) { r12 = _cfg_rd32(r0); }
    if (Z || (N != V)) { goto L_0023fcd4; }
L_0023fc98:;
    r0 = (r2) + ((r2 << 2u));
    r0 = (r0) + ((r2 << 6u));
    r0 = (r12) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (Z) { goto L_0023fcc8; }
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_0023fcc8; }
    r0 = _cfg_rd32((r0 + 0x54u));
    r0 = (r0) & (0x4u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0023fcd8; }
L_0023fcc8:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0023fc98; }
L_0023fcd4:;
    r0 = 0x1u;
L_0023fcd8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003f8f9c, 168)
extern "C" u32 __h18_lift_003f8f9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8f9c");
extern "C" u32 __h18_lift_003f8f9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z && (N == V)) { goto L_003f903c; }
    r2 = _cfg_rd16(r1);
    s[1] = s[0];
    r0 = (r1) + ((r2 << 3u));
    s[2] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f903c; }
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
    if (Z || (N != V)) { goto L_003f9024; }
L_003f900c:;
    r0 = (r0) - (0x8u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f900c; }
    goto L_003f903c;
L_003f9024:;
    r0 = (r0) + (0x8u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f9024; }
    r0 = (r0) - (0x8u);
L_003f903c:;
    s[0] = _cfg_rd32((r0 + 0x4u));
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
// DECOMP_FUNC(0x003f91ac, 172)
extern "C" u32 func_003f91ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = (r0) + (0x8u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f9250; }
    r2 = _cfg_rd16(r1);
    s[1] = s[0];
    r0 = (r1) + ((r2 << 4u));
    r0 = (r0) - (0x8u);
    s[2] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f9250; }
    r0 = (r2) - (0x1u);
    s[1] = r0;
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = s[1];
    r0 = (r1) + ((r0 << 4u));
    r0 = (r0) + (0x8u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003f9238; }
L_003f9220:;
    r0 = (r0) - (0x10u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f9220; }
    goto L_003f9250;
L_003f9238:;
    r0 = (r0) + (0x10u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f9238; }
    r0 = (r0) - (0x10u);
L_003f9250:;
    s[0] = _cfg_rd32((r0 + 0x4u));
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00372938, 176)
extern "C" u32 __h18_lift_00372938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00372938");
extern "C" u32 __h18_lift_00372938(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1; _cfg_logic_f(r4, N, Z);
    r5 = r0;
    if (Z) { goto L_003729e4; }
    r0 = (r1) + (0xc0u);
    r1 = _cfg_rd32((r1 + 0xc0u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037298c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r5;
    r2 = (r4) + (0xc0u);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r6; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xc0u), r6);
L_0037298c:;
    r1 = _cfg_rd32((r4 + 0xbcu));
    r0 = (r4) + (0xbcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003729cc; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r5;
    r2 = (r4) + (0xbcu);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r6; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xbcu), r6);
L_003729cc:;
    r0 = _cfg_rd32(r5);
    r1 = r4;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003729e4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002abe74, 180)
extern "C" u32 __h18_lift_002abe74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002abe74");
extern "C" u32 __h18_lift_002abe74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) + (0x8u);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = r12;
L_002abe84:;
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32(r3); }
    if (!Z) { (void)_cfg_sub_f(r4, r1, N, Z, C, V); }
    if (!Z) { r3 = (r3) + (0x4u); }
    if (!Z) { goto L_002abe84; }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    r2 = r3;
    if (Z) { goto L_002abefc; }
    r3 = (r2) + (0x4u);
    r12 = (r12) - (r3);
    r4 = _cfg_asr32(r12, 2u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002abefc; }
    r4 = (r12 << 29u); _cfg_logic_f(r4, N, Z);
    if (!N) { goto L_002abed0; }
    r4 = _cfg_rd32(r3);
    r3 = (r3) + (0x4u);
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z) { _cfg_wr32(r2, r4); r2 = (r2 + 0x4u); }
L_002abed0:;
    r12 = _cfg_asr32(r12, 3u); _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_002abefc; }
L_002abed8:;
    r4 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z) { _cfg_wr32(r2, r4); r2 = (r2 + 0x4u); }
    r4 = _cfg_rd32((r3 + 0x4u));
    r3 = (r3 + 0x4u);
    r3 = (r3) + (0x4u);
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z) { _cfg_wr32(r2, r4); r2 = (r2 + 0x4u); }
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002abed8; }
L_002abefc:;
    r3 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r2);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { r3 = 0x1u; }
    if (Z) { r3 = 0x0u; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r1 + 0xcu), r0); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = r3;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e8688, 180)
extern "C" u32 func_003e8688(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_003e8724; }
    r3 = (r12) - (0x6000u);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_003e86d8; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003e8724; }
    r0 = _cfg_rd8(r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { r3 = _cfg_rd8((r2 + 0x1u)); }
    if (!C || Z) { (void)_cfg_sub_f(r1, r3, N, Z, C, V); }
    if (C && !Z) { goto L_003e8720; }
    goto L_003e8728;
L_003e86d8:;
    r12 = _cfg_rd32(r2);
    r0 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003e8720; }
L_003e86e8:;
    r3 = (r2) + (r0);
    r3 = _cfg_rd8((r3 + 0x4u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C) { goto L_003e8714; }
    r1 = (r12) + (0x3u);
    r1 = (r1) & ~(0x3u);
    r0 = (r1) + ((r0 << 3u));
    r0 = (r0) + (0x4u);
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0x4u));
    goto L_003e8734;
L_003e8714:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (!C) { goto L_003e86e8; }
L_003e8720:;
    r0 = 0x0u;
L_003e8724:;
    return r0;
L_003e8728:;
    r0 = (r1) - (r0);
    r0 = (r2) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x8u));
L_003e8734:;
    r0 = (r0) + (r2);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x001ee114, 188)
extern "C" u32 func_001ee114(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) + (0x200u);
    r2 = 0x1u;
    r12 = _cfg_rd8s((r3 + 0xe4u));
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    if (N == V) { r12 = 0x4u; }
    if (N == V) { _cfg_wr8((r0 + 0x2e4u), r12); }
    r3 = _cfg_rd8s((r3 + 0xe4u));
    r12 = (r3) + (0x1u);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N == V) { return r0; }
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r5 = (r3) + ((r3 << 4u));
    r4 = (r1) + ((r5 << 2u));
L_001ee148:;
    r12 = (r3) + (r2);
    r6 = _cfg_rd32((r4 + 0x20u));
    r12 = (r12) + ((r12 << 4u));
    r12 = (r1) + ((r12 << 2u));
    r12 = _cfg_rd32((r12 + 0x20u));
    r12 = (r12) - (r6);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x320u), r12);
    if (Z || (N != V)) { goto L_001ee1b8; }
    r1 = (r3) + (r2);
    r3 = (r0) + ((r5 << 2u));
    r2 = (r1) + ((r1 << 4u));
    s[1] = _cfg_rd32((r3 + 0x40u));
    r2 = (r0) + ((r2 << 2u));
    r12 = _cfg_rd32((r3 + 0x20u));
    r3 = _cfg_rd32((r2 + 0x20u));
    s[0] = _cfg_rd32((r2 + 0x40u));
    r3 = (r3) - (r12);
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = r3;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x224u), s[0]);
    r2 = _cfg_rd32((r2 + 0x40u));
    _cfg_wr32((r0 + 0x250u), r2);
    _cfg_wr8((r0 + 0x2e4u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_001ee1b8:;
    r2 = (r2) + (0x1u);
    r12 = (r3) + (r2);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001ee148; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0012d8d4, 200)
extern "C" u32 __h18_lift_0012d8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012d8d4");
extern "C" u32 __h18_lift_0012d8d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = (r1) + (0xcu);
    r1 = _cfg_rd32((r1 + 0xcu));
    r6 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_add_f(r1, r0, N, Z, C, V); }
    if (!Z) { r0 = r4; }
    if (Z) { goto L_0012d908; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012d908:;
    r1 = _cfg_rd32((r5 + 0xc8u));
    r0 = (r5) + (0xc8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_add_f(r1, r0, N, Z, C, V); }
    if (!Z) { r0 = r4; }
    if (Z) { goto L_0012d92c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012d92c:;
    r1 = _cfg_rd32((r5 + 0xc4u));
    r0 = (r5) + (0xc4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_add_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0012d984; }
    { u32 _a = (r0 + 0x10u); u32 _wb = (r0 + 0x10u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_add_f(r1, r0, N, Z, C, V); }
    if (!Z) { r0 = r4; }
    if (Z) { goto L_0012d960; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012d960:;
    r2 = _cfg_rd32((r5 + 0xc4u));
    r0 = r4;
    r1 = (r5) + (0xc4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r2) + (r1); }
    r2 = _cfg_rd32(r0);
    r1 = r6;
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012d984:;
    r0 = _cfg_rd32(r4);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    return r0;
}
// DECOMP_FUNC(0x003cfab0, 200)
extern "C" u32 __h18_lift_003cfab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003cfab0");
extern "C" u32 __h18_lift_003cfab0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r7);
    r3 = 0x0u;
    r12 = 0x6du;
    r7 = 0x50u;
L_003cfac0:;
    r4 = _cfg_rd32(r0);
    r5 = r3;
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    r4 = (r4) + (0x1c00u);
    r6 = (r3) + ((r5 << 2u));
    r4 = (r4) + (0x298u);
    r5 = (r6) + ((r5 << 6u));
    r6 = _cfg_rd32(r4);
    r4 = (r7) + ((r5 << 2u));
    r3 = (r3) + (0x1u);
    r5 = _cfg_rd32((r6 + r4));
    r5 = (r5) & ~(0x4u);
    _cfg_wr32((r6 + r4), r5);
    r6 = (r5) & ~(0x8u);
    r5 = _cfg_rd32(r0);
    r5 = (r5) + (0x1c00u);
    r5 = (r5) + (0x298u);
    r5 = _cfg_rd32(r5);
    _cfg_wr32((r5 + r4), r6);
    if (!Z) { goto L_003cfac0; }
    r0 = _cfg_rd32(r0);
    r3 = 0x0u;
    r0 = (r0) + (0x1fc0u);
    r12 = _cfg_rd32(r0);
L_003cfb20:;
    r0 = (r3) + ((r3 << 4u));
    r0 = (r0) + ((r3 << 6u));
    r0 = (r12) + ((r0 << 3u));
    r4 = _cfg_rd32(r0);
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_003cfb60; }
    _cfg_logic_f((r4) & (0x40u), N, Z);
    if (!Z) { goto L_003cfb60; }
    r0 = _cfg_rd16s((r0 + 0x6eu));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_003cfb60; }
    r1 = (r1) + (r2);
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x38u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
L_003cfb60:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003cfb20; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x001316ec, 208)
extern "C" u32 __h18_lift_001316ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001316ec");
extern "C" u32 __h18_lift_001316ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x20u;
    r12 = _cfg_rd32((r0 + 0x3c0u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_00131748; }
    r2 = (r12) & (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = _cfg_rd32((r0 + 0x3c4u)); }
    r3 = 0x0u;
    if (Z || (N != V)) { goto L_00131748; }
L_00131718:;
    r6 = ((r3 << 4u)) - (r3);
    r6 = (r4) + ((r6 << 2u));
    r6 = _cfg_rd16((r5 + r6));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_0013173c; }
    r0 = ((r3 << 4u)) - (r3);
    r0 = (r5) + ((r0 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_0013173c:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00131718; }
L_00131748:;
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r0 + 0x3c4u)); }
    if (N != V) { r5 = 0x5cu; }
    if (N == V) { goto L_001317b0; }
L_00131758:;
    r3 = ((r2 << 4u)) - (r2);
    r6 = (r4) + ((r3 << 2u));
    r6 = _cfg_rd16((r0 + r6));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_0013177c; }
    r1 = ((r2 << 4u)) - (r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + ((r1 << 2u));
    return r0;
L_0013177c:;
    r3 = (r5) + ((r3 << 2u));
    r3 = _cfg_rd16((r0 + r3));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_001317a4; }
    r1 = ((r2 << 4u)) - (r2);
    r2 = 0x3cu;
    r1 = (r2) + ((r1 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + (r1);
    return r0;
L_001317a4:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00131758; }
L_001317b0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002915e4, 212)
extern "C" u32 __h18_lift_002915e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002915e4");
extern "C" u32 __h18_lift_002915e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r12 = 0x1u;
    r4 = _cfg_rd32(r1);
    r5 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { r4 = (r4) + (0x1u); }
    if (N != V) { (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V); }
    if (N == V) { goto L_00291694; }
L_00291604:;
    r4 = _cfg_rd32(r1);
    r6 = (r4) + (r12);
    r7 = (r4) + ((r4 << 1u));
    r4 = (r6) + ((r6 << 1u));
    r6 = (r0) + ((r7 << 3u));
    r4 = (r0) + ((r4 << 3u));
    r6 = _cfg_rd32((r6 + 0x48u));
    r4 = _cfg_rd32((r4 + 0x48u));
    r4 = (r4) - (r6);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32(r2, r4);
    if (Z || (N != V)) { goto L_0029169c; }
    r2 = _cfg_rd32(r1);
    r6 = (r2) + (r12);
    r4 = (r2) + ((r2 << 1u));
    r2 = (r6) + ((r6 << 1u));
    r4 = (r0) + ((r4 << 3u));
    r6 = (r0) + ((r2 << 3u));
    r2 = _cfg_rd32((r4 + 0x48u));
    s[0] = _cfg_rd32((r4 + 0x44u));
    r4 = _cfg_rd32((r6 + 0x48u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = (r4) - (r2);
    s[1] = r2;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    _cfg_wr32(r3, s[2]);
    r2 = _cfg_rd32(r1);
    r2 = (r2) + ((r2 << 1u));
    r0 = (r0) + ((r2 << 3u));
    s[0] = _cfg_rd32((r0 + 0x44u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32(r5, s[0]);
    r0 = _cfg_rd32(r1);
    r0 = (r0) + (r12);
    _cfg_wr32(r1, r0);
L_00291694:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
L_0029169c:;
    r4 = _cfg_rd32(r1);
    r12 = (r12) + (0x1u);
    r4 = (r4) + (r12);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00291604; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002af528, 220)
extern "C" u32 engine_func_002af528(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r5 = r1;
    r4 = r0;
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N == V) { goto L_002af564; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002af560; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_002af568; }
L_002af560:;
    r0 = 0x0u;
L_002af564:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002af568:;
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
    if (Z) { goto L_002af5c4; }
L_002af598:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_002af598; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r7, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_002af5c4:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002af5e0; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002af5e0:;
    r0 = (r6) + ((r7 << 2u));
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00140eb8, 228)
extern "C" u32 __h18_lift_00140eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00140eb8");
extern "C" u32 __h18_lift_00140eb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x50u;
    r12 = _cfg_rd32((r0 + 0x3b4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_00140f1c; }
    r2 = (r12) & (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = _cfg_rd32((r0 + 0x3b8u)); }
    r3 = 0x0u;
    if (Z || (N != V)) { goto L_00140f1c; }
L_00140ee4:;
    r6 = ((r3 << 3u)) - (r3);
    r6 = (r6) + ((r6 << 1u));
    r6 = (r4) + ((r6 << 3u));
    r6 = _cfg_rd16((r5 + r6));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_00140f10; }
    r0 = ((r3 << 3u)) - (r3);
    r0 = (r0) + ((r0 << 1u));
    r0 = (r5) + ((r0 << 3u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_00140f10:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00140ee4; }
L_00140f1c:;
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r0 + 0x3b8u)); }
    if (N != V) { r6 = 0xf8u; }
    if (N == V) { goto L_00140f90; }
L_00140f2c:;
    r3 = ((r2 << 3u)) - (r2);
    r3 = (r3) + ((r3 << 1u));
    r5 = (r4) + ((r3 << 3u));
    r5 = _cfg_rd16((r0 + r5));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z) { goto L_00140f58; }
    r1 = ((r2 << 3u)) - (r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r1 << 3u));
    return r0;
L_00140f58:;
    r3 = (r6) + ((r3 << 3u));
    r3 = _cfg_rd16((r0 + r3));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_00140f84; }
    r2 = ((r2 << 3u)) - (r2);
    r1 = 0xa8u;
    r2 = (r2) + ((r2 << 1u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r1 = (r1) + ((r2 << 3u));
    r0 = (r0) + (r1);
    return r0;
L_00140f84:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00140f2c; }
L_00140f90:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0023b17c, 228)
extern "C" u32 engine_func_0023b17c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    r0 = (r1) + ((r1 << 1u));
    r3 = 0x4u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = 0x6u;
    r1 = (r3) + ((r0 << 2u));
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    r3 = (r4) + ((r0 << 2u));
    if (Z) { goto L_0023b1b4; }
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    if (Z) { goto L_0023b20c; }
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0023b228; }
L_0023b1b4:;
    r4 = _cfg_rd32((r12 + 0x30u));
    r5 = 0x8u;
    r0 = (r5) + ((r0 << 2u));
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    r1 = _cfg_rd16((r4 + r1));
    r3 = _cfg_rd16((r4 + r3));
    r0 = _cfg_rd16((r4 + r0));
    r1 = (r1) + (r3);
    r3 = (r1) - (0x1u);
    r3 = (r3) + (r0);
    if (Z) { goto L_0023b220; }
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z || (N != V)) { r4 = _cfg_rd32((r12 + 0x2cu)); }
    r0 = 0x0u;
    if (!Z && (N == V)) { goto L_0023b228; }
L_0023b1f0:;
    r12 = (r1) + ((r1 << 1u));
    r12 = (r12) + ((r1 << 3u));
    r12 = (r4) + ((r12 << 3u));
    r12 = _cfg_rd32((r12 + 0x50u));
    (void)_cfg_sub_f(r12, 0x3f800000u, N, Z, C, V);
    if (!Z) { goto L_0023b238; }
    goto L_0023b230;
L_0023b20c:;
    r0 = _cfg_rd32((r12 + 0x30u));
    r1 = _cfg_rd16((r0 + r1));
    r0 = _cfg_rd16((r0 + r3));
    r2 = (r1) - (0x1u);
    r3 = (r0) + (r2);
L_0023b220:;
    r0 = (r3) - (r1);
    r0 = (r0) + (0x1u);
L_0023b228:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_0023b230:;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0023b24c; }
L_0023b238:;
    (void)_cfg_sub_f(r12, 0x3f800000u, N, Z, C, V);
    if (N == V) { goto L_0023b248; }
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    if (!Z) { goto L_0023b24c; }
L_0023b248:;
    r0 = (r0) + (0x1u);
L_0023b24c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_0023b1f0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002a247c, 244)
extern "C" u32 __h18_lift_002a247c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a247c");
extern "C" u32 __h18_lift_002a247c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r0);
    r12 = 0x0u;
    r1 = _cfg_rd32((r1 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = 0x0u;
L_002a2498:;
    r1 = _cfg_rd32(r0);
    { u32 _a = (r1 + 0x1cu); u32 _wb = (r1 + 0x1cu); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r4; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a24c8; }
    r1 = (r1) + ((r12 << 4u));
    { u32 _a = (r1 + 0x28u); u32 _wb = (r1 + 0x28u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = r4; }
    if (!Z) { r1 = (r1) + (r2); }
L_002a24c8:;
    r2 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    if (!Z) { goto L_002a251c; }
    r2 = _cfg_rd32((r1 + 0x10u));
    r3 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002a251c; }
L_002a24e4:;
    r5 = _cfg_rd32((r1 + 0x14u));
    r2 = (r1) + (0x14u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r5); }
    if (Z) { r2 = r4; }
    { u32 _a = (r2 + (r3 << 2u)); u32 _wb = (r2 + (r3 << 2u)); r5 = _cfg_rd32(_a); r2 = _wb; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r5); }
    if (Z) { r2 = r4; }
    _cfg_wr32((r2 + 0x1cu), r4);
    r2 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002a24e4; }
L_002a251c:;
    r1 = _cfg_rd32(r0);
    r12 = (r12) + (0x1u);
    r1 = _cfg_rd32((r1 + 0x18u));
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002a2498; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r9);
    _cfg_wr32(sp + 12u, r10);
    _cfg_wr32(sp + 16u, r11);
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
    return r0;
}
// DECOMP_FUNC(0x0014e648, 252)
extern "C" u32 __h18_lift_0014e648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014e648");
extern "C" u32 __h18_lift_0014e648(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    if (Z) { goto L_0014e73c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0014e73c; }
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr32(r0, r1); }
    if (Z || (N != V)) { goto L_0014e6b0; }
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014e6a4; }
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0014e6a4; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (0x0u) - (r3); }
    if (!Z) { (void)_cfg_sub_f(r2, r12, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_0014e6b8; }
    r2 = _cfg_rd32(r0);
    _cfg_wr32((r2 + 0x14u), r1);
    _cfg_wr32((r1 + 0x18u), r2);
    _cfg_wr32(r0, r1);
    goto L_0014e710;
L_0014e6a4:;
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r2 + 0x18u), r1);
    _cfg_wr32((r1 + 0x14u), r2);
L_0014e6b0:;
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_0014e710;
L_0014e6b8:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r2 = (r2) + (0x1u); }
    if (N != V) { r2 = (r2) + (r3); }
    r3 = _cfg_rd32(r0);
    r4 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014e6ec; }
L_0014e6d4:;
    r12 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (Z) { goto L_0014e6f0; }
    r3 = _cfg_rd32((r3 + 0x18u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014e6d4; }
L_0014e6ec:;
    r3 = r4;
L_0014e6f0:;
    r2 = _cfg_rd32((r3 + 0x14u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x14u), r2); }
    if (!Z) { _cfg_wr32((r2 + 0x18u), r1); }
    if (Z) { _cfg_wr32((r1 + 0x14u), r4); }
    if (Z) { _cfg_wr32(r0, r1); }
    _cfg_wr32((r1 + 0x18u), r3);
    _cfg_wr32((r3 + 0x14u), r1);
L_0014e710:;
    r1 = _cfg_rd32(r0);
    r2 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014e734; }
L_0014e720:;
    _cfg_wr32(r1, r2);
    r1 = _cfg_rd32((r1 + 0x18u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014e720; }
L_0014e734:;
    _cfg_wr32((r0 + 0x8u), r2);
    r0 = 0x1u;
L_0014e73c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00357190, 268)
extern "C" u32 __h18_lift_00357190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00357190");
extern "C" u32 __h18_lift_00357190(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (r1);
    r2 = _cfg_rd8((r6 + 0x154u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00357274; }
    r2 = (r1) + ((r1 << 2u));
    r5 = 0x0u;
    r2 = (r0) + ((r2 << 2u));
    _cfg_wr32(r0, r5);
    r3 = _cfg_rd8((r2 + 0x6a0u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r2 + 0x6a0u), r5); }
    if (Z) { r12 = 0x0u; }
    if (!Z) { _cfg_wr8((r6 + 0x154u), r5); }
    if (!Z) { goto L_00357274; }
L_003571cc:;
    r2 = ((r12 << 3u)) - (r12);
    r2 = (r0) + ((r2 << 4u));
    r3 = _cfg_rd32((r2 + 0x160u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { goto L_00357288; }
L_003571e4:;
    r4 = (r2) + ((r3 << 2u));
    r4 = _cfg_rd32((r4 + 0x1a0u));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z) { goto L_0035727c; }
    r1 = ((r12 << 3u)) - (r12);
    r1 = (r0) + ((r1 << 4u));
    r1 = (r1) + ((r3 << 2u));
    r0 = (~(0x0u));
    _cfg_wr32((r1 + 0x1a0u), r0);
    _cfg_wr8((r6 + 0x154u), r5);
    { u32 _a = (r2 + 0x160u); u32 _wb = (r2 + 0x160u); r0 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_00357274; }
L_0035721c:;
    r1 = (r2) + ((r0 << 2u));
    r3 = _cfg_rd32((r1 + 0x40u));
    (void)_cfg_add_f(r3, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r1 + 0x44u)); }
    if (Z) { (void)_cfg_add_f(r1, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00357274; }
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!C) { goto L_0035721c; }
    _cfg_wr32(r2, r5);
    _cfg_wr32((r2 + 0x10u), r5);
    _cfg_wr32((r2 + 0x14u), r5);
    _cfg_wr32((r2 + 0x18u), r5);
    _cfg_wr32((r2 + 0x1cu), r5);
    _cfg_wr32((r2 + 0x20u), r5);
    _cfg_wr32((r2 + 0x24u), r5);
    _cfg_wr32((r2 + 0x28u), r5);
    _cfg_wr32((r2 + 0x2cu), r5);
    _cfg_wr32((r2 + 0x30u), r5);
    _cfg_wr32((r2 + 0x34u), r5);
    _cfg_wr32((r2 + 0x38u), r5);
    _cfg_wr32((r2 + 0x3cu), r5);
L_00357274:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_0035727c:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0xcu, N, Z, C, V);
    if (!C) { goto L_003571e4; }
L_00357288:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0xcu, N, Z, C, V);
    if (!C) { goto L_003571cc; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034c7e0, 284)
extern "C" u32 __h18_lift_0034c7e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034c7e0");
extern "C" u32 __h18_lift_0034c7e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x14u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r1 + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r1 + 0x24u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r1 + 0x34u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r1 + 0x38u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r1 + 0x48u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r1 + 0x4cu), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x28u));
    _cfg_wr32((r1 + 0x5cu), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr32((r1 + 0x60u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x28u));
    _cfg_wr32((r1 + 0x70u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x34u));
    _cfg_wr32((r1 + 0x74u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x30u));
    _cfg_wr32((r1 + 0x84u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr32((r1 + 0x88u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x30u));
    _cfg_wr32((r1 + 0x98u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    r4 = (r4 + 0x4u);
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x34u));
    _cfg_wr32((r1 + 0x9cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0033a378, 288)
extern "C" u32 __h18_lift_0033a378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033a378");
extern "C" u32 __h18_lift_0033a378(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    lr = (r0) + (0x1c00u);
    lr = (lr) + (0x3bcu);
    r1 = _cfg_rd32(lr);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033a494; }
    r10 = (r0) + (0x1c00u);
    r7 = 0x4u;
    r12 = 0x8u;
    r10 = (r10) + (0x298u);
L_0033a3a0:;
    r2 = (r7) + ((r7 << 2u));
    r1 = _cfg_rd32(r10);
    r2 = (r2) + ((r7 << 6u));
    r8 = (r1) + ((r2 << 2u));
    r1 = _cfg_rd32((r8 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (Z) { goto L_0033a488; }
    r1 = 0x1fc0u;
    r3 = _cfg_rd16s((r8 + 0x62u));
    r6 = _cfg_rd32((r1 + r0));
    r9 = 0x0u;
    r2 = r9;
L_0033a3d4:;
    r1 = 0x0u;
    r4 = (r2) + ((r2 << 4u));
    r4 = (r4) + ((r2 << 6u));
    r5 = (r6) + ((r4 << 3u));
L_0033a3e4:;
    r4 = (r12) + ((r1 << 1u));
    r4 = _cfg_rd16s((r5 + r4));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033a418; }
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (!Z) { goto L_0033a40c; }
    r1 = (r2) + ((r2 << 4u));
    r1 = (r1) + ((r2 << 6u));
    r9 = (r6) + ((r1 << 3u));
    goto L_0033a424;
L_0033a40c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0033a3e4; }
L_0033a418:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0033a3d4; }
L_0033a424:;
    r5 = _cfg_rd32(lr);
    r6 = _cfg_rd16s((r9 + 0x6eu));
    r4 = (r9) + (0xccu);
    r2 = 0x0u;
L_0033a434:;
    r1 = (r2) + ((r2 << 1u));
    r1 = (r5) + ((r1 << 3u));
    r9 = _cfg_rd16s(r1);
    (void)_cfg_sub_f(r9, r6, N, Z, C, V);
    if (Z) { r9 = _cfg_rd16s((r1 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r9, r3, N, Z, C, V); }
    if (!Z) { goto L_0033a47c; }
    r9 = _cfg_rd16((r1 + 0x4u));
    r11 = _cfg_rd16((r4 + 0x2u));
    (void)_cfg_sub_f(r9, r11, N, Z, C, V);
    if (!Z) { goto L_0033a47c; }
    r9 = _cfg_rd32((r1 + 0x8u));
    r11 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r9, r11, N, Z, C, V);
    if (!Z) { goto L_0033a47c; }
    r2 = _cfg_rd32((r8 + 0xcu));
    _cfg_wr32((r1 + 0xcu), r2);
    goto L_0033a488;
L_0033a47c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0033a434; }
L_0033a488:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x36u, N, Z, C, V);
    if (N != V) { goto L_0033a3a0; }
L_0033a494:;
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
// DECOMP_FUNC(0x00236710, 292)
extern "C" u32 __h18_lift_00236710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236710");
extern "C" u32 __h18_lift_00236710(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z && (N == V)) { goto L_00236814; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1 << 1u); }
    if (Z) { r5 = 0x1u; }
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    r9 = 0x1u;
    if (N == V) { goto L_00236814; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00236774; }
    r2 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_0023677c; }
L_00236774:;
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
L_0023677c:;
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r5 << 2u);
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
    if (Z) { goto L_002367d8; }
L_002367ac:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_002367ac; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r0, 2u);
L_002367d8:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002367f4; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002367f4:;
    r0 = (r6) + ((r7 << 2u));
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = r9;
L_00236814:;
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
// DECOMP_FUNC(0x001442ac, 296)
extern "C" u32 __h18_lift_001442ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001442ac");
extern "C" u32 __h18_lift_001442ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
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
    r6 = (r0) + (0x10u);
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    sp = (sp) - (0x8u);
    if (Z) { goto L_001443c8; }
L_001442c8:;
    r5 = _cfg_rd32(r6);
    r12 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r6 + 0x4u));
    r4 = _cfg_rd32((r0 + 0x4u));
    r12 = _cfg_sub_f(r5, r12, N, Z, C, V);
    r2 = r6;
    { u32 _sa = (r3), _sb = (r4), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r12 = static_cast<u32>(_sw); N = (r12 >> 31) != 0; Z = (r12 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r12)) >> 31) != 0); }
    r4 = (r6) + (0x8u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    if (C) { goto L_0014436c; }
    r4 = (r2) - (r0);
    r12 = (r2) + (0x10u);
    r7 = _cfg_asr32(r4, 4u);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00144358; }
    r7 = (r4 << 27u); _cfg_logic_f(r7, N, Z);
    if (!N) { goto L_0014431c; }
    r2 = (r6) - (0x10u);
    r12 = (r12) - (0x10u);
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
L_0014431c:;
    r4 = _cfg_asr32(r4, 5u); _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00144358; }
L_00144324:;
    r7 = r12;
    s[2] = _cfg_rd32((r2 - 0x10u));
    s[3] = _cfg_rd32((r2 - 0xcu));
    s[4] = _cfg_rd32((r2 - 0x8u));
    s[5] = _cfg_rd32((r2 - 0x4u));
    r7 = (r7) - (0x10u);
    r2 = (r2) - (0x20u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    r12 = (r12) - (0x20u);
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    if (!Z) { goto L_00144324; }
L_00144358:;
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32(r0, r5);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    goto L_001443bc;
L_0014436c:;
    r12 = (r2) - (0x10u);
    { u32 _b = r12;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_sub_f(r5, r4, N, Z, C, V);
    { u32 _sa = (r3), _sb = (r7), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r4 = static_cast<u32>(_sw); N = (r4 >> 31) != 0; Z = (r4 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r4)) >> 31) != 0); }
    if (C) { goto L_001443b0; }
L_00144380:;
    s[3] = r7;
    s[2] = _cfg_rd32(r12);
    s[4] = _cfg_rd32((r12 + 0x8u));
    s[5] = _cfg_rd32((r12 + 0xcu));
    r4 = r2;
    r2 = r12;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    r12 = (r12) - (0x10u);
    { u32 _b = r12;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_sub_f(r5, r4, N, Z, C, V);
    { u32 _sa = (r3), _sb = (r7), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r4 = static_cast<u32>(_sw); N = (r4 >> 31) != 0; Z = (r4 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r4)) >> 31) != 0); }
    if (!C) { goto L_00144380; }
L_001443b0:;
    _cfg_wr32(r2, r5);
    r2 = (r2 + 0x4u);
    _cfg_wr32(r2, r3);
    r2 = (r2 + 0x4u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_001443bc:;
    r6 = (r6) + (0x10u);
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_001442c8; }
L_001443c8:;
    sp = (sp) + (0x8u);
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
// DECOMP_FUNC(0x00238c44, 320)
extern "C" u32 __h18_lift_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44");
extern "C" u32 __h18_lift_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = 0xa40u;
    r7 = r1;
    r2 = _cfg_rd32((r0 + 0x8u));
    r4 = _cfg_rd32(r0);
    r6 = 0x0u;
    (void)_cfg_sub_f(r2, 0xa40u, N, Z, C, V);
    r5 = 0x1u;
    if (C) { goto L_00238ce8; }
L_00238c68:;
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    r3 = 0x0u;
    if (C) { goto L_00238cd8; }
L_00238c74:;
    r8 = (r2) + (r3);
    r8 = _cfg_rd8((r4 + r8));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00238cd8; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_00238ccc; }
    r3 = r2;
    r1 = (r2) + (r7);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!C || Z) { goto L_00238cb0; }
L_00238ca0:;
    _cfg_wr8((r4 + r3), r5);
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C && !Z) { goto L_00238ca0; }
L_00238cb0:;
    r3 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = _cfg_add_f(r3, (r2 << 4u), N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (Z) { goto L_00238ce8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
L_00238ccc:;
    r8 = (r2) + (r3);
    (void)_cfg_sub_f(r8, r12, N, Z, C, V);
    if (!C) { goto L_00238c74; }
L_00238cd8:;
    r2 = (r2) + (r3);
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (!C) { goto L_00238c68; }
L_00238ce8:;
    r12 = _cfg_rd32((r0 + 0x8u));
    r4 = _cfg_rd32(r0);
    r1 = r7;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (!C || Z) { goto L_00238d78; }
L_00238d00:;
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    r3 = 0x0u;
    if (C) { goto L_00238d68; }
L_00238d0c:;
    r7 = (r2) + (r3);
    r7 = _cfg_rd8((r4 + r7));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00238d68; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_00238d5c; }
    r3 = r2;
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!C || Z) { goto L_00238d48; }
L_00238d38:;
    _cfg_wr8((r4 + r3), r5);
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C && !Z) { goto L_00238d38; }
L_00238d48:;
    r3 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = (r3) + ((r2 << 4u));
    return r0;
L_00238d5c:;
    r7 = (r2) + (r3);
    (void)_cfg_sub_f(r7, r12, N, Z, C, V);
    if (!C) { goto L_00238d0c; }
L_00238d68:;
    r2 = (r2) + (r3);
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (!C) { goto L_00238d00; }
L_00238d78:;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00376130, 332)
extern "C" u32 __h18_lift_00376130(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376130");
extern "C" u32 __h18_lift_00376130(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x3cu));
    r9 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037621c; }
    r0 = _cfg_rd32(r5);
    r6 = _cfg_rd32((r4 + 0x40u));
    r2 = 0x4u;
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_003761c8; }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r8 = r0; _cfg_logic_f(r8, N, Z);
    if (Z) { goto L_00376268; }
    r0 = _cfg_rd32(r5);
    r1 = (((r6 << 2u)) >= 32u ? 0u : ((r1) << (((r6 << 2u)) & 31u)));
    r2 = 0x4u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00376204; }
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
    goto L_00376268;
L_003761c8:;
    /* nop/hint */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00376268; }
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
    goto L_00376260;
L_00376204:;
    r0 = _cfg_rd32(r5);
    r1 = r8;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_00376268;
L_0037621c:;
    r0 = _cfg_rd32(r5);
    r2 = 0x4u;
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00376268; }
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
L_00376260:;
    r9 = r0;
    _cfg_wr32((r1 + 0xcu), r2);
L_00376268:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { r7 = (r7) | (0x80000000u); }
    r0 = r7;
    _cfg_wr32((r4 + 0x34u), r9);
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
// DECOMP_FUNC(0x002b1c8c, 368)
extern "C" u32 ui_func_002b1c8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r7);
    r1 = _cfg_rd8((r0 + 0x89u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b1d10; }
    r1 = _cfg_rd32((r0 + 0x70u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b1d10; }
    r2 = _cfg_rd16s((r0 + 0x74u));
    r3 = _cfg_rd16s((r0 + 0x76u));
    r12 = (r1) + ((r2 << 2u));
    r12 = _cfg_rd16((r12 + 0x2u));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (r3) + (0x1u); }
    if (!Z && (N == V)) { _cfg_wr16((r0 + 0x76u), r1); }
    if (!Z && (N == V)) { goto L_002b1d10; }
    r2 = (r2) + (0x1u);
    r12 = 0x0u;
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    _cfg_wr16((r0 + 0x76u), r12);
    r2 = (r1) + ((r3 << 2u));
    _cfg_wr16((r0 + 0x74u), r3);
    r2 = _cfg_rd16s(r2);
    r4 = (~(0x0u));
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_002b1d18; }
    (void)_cfg_add_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, r2); _cfg_wr32(_b + 4u, r4); } }
    if (!Z) { goto L_002b1d10; }
    _cfg_wr16((r0 + 0x74u), r12);
    r1 = _cfg_rd16s(r1);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
L_002b1d10:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
L_002b1d18:;
    r1 = _cfg_rd8((r0 + 0x84u));
    r2 = 0x1u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x78u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002b1df0; }
    r3 = _cfg_rd16s((r0 + 0x82u));
    r5 = 0x8u;
    r6 = ((r3 << 3u)) - (r3);
    r5 = (r5) + ((r6 << 2u));
    r5 = _cfg_rd32((r1 + r5));
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_002b1df0; }
    r3 = (r3) + (0x1u);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x82u), r3);
    r5 = ((r3 << 3u)) - (r3);
    r1 = (r1) + ((r5 << 2u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002b1df0; }
    r5 = _cfg_rd32((r0 + 0x48u));
    r3 = 0x0u;
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = r3;
    r6 = _cfg_rd16((r5 + 0x6u));
    (void)_cfg_sub_f(r3, (r6 >> 2u), N, Z, C, V);
    if (!C) { r5 = _cfg_rd32((r5 + 0x18u)); }
    if (C) { goto L_002b1dbc; }
L_002b1d90:;
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { goto L_002b1da0; }
    r1 = (r5) + ((r1 << 2u));
    goto L_002b1dc0;
L_002b1da0:;
    r7 = (r5) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r7 = _cfg_rd16s(r7);
    (void)_cfg_add_f(r7, 0x1u, N, Z, C, V);
    if (Z) { r3 = (r3) + (0x1u); }
    (void)_cfg_sub_f(r1, (r6 >> 2u), N, Z, C, V);
    if (!C) { goto L_002b1d90; }
L_002b1dbc:;
    r1 = r12;
L_002b1dc0:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x70u), r1);
    if (Z) { goto L_002b1d10; }
    _cfg_wr16((r0 + 0x74u), r12);
    _cfg_wr16((r0 + 0x76u), r12);
    _cfg_wr8((r0 + 0x89u), r12);
    _cfg_wr8((r0 + 0x8au), r12);
    r1 = _cfg_rd16s(r1);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
L_002b1df0:;
    _cfg_wr8((r0 + 0x89u), r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00123aac, 376)
extern "C" u32 __h18_lift_00123aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00123aac");
extern "C" u32 __h18_lift_00123aac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32((r5 + 0x8u));
    r6 = 0x44e334u;
    r0 = 0x2010000u;
    r7 = 0x102u;
    r1 = _cfg_rd32((r4 + 0x18u));
    r12 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r0 = (r1) - (r0);
    if (Z) { goto L_00123b48; }
    if (!Z && (N == V)) { goto L_00123af8; }
    r0 = (r1) + (0xff000000u);
    r0 = _cfg_sub_f(r0, 0x10000u, N, Z, C, V);
    if (Z) { goto L_00123b24; }
    (void)_cfg_sub_f(r0, 0x10000u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x20000u, N, Z, C, V); }
    if (Z) { goto L_00123b58; }
    goto L_00123b48;
L_00123af8:;
    (void)_cfg_sub_f(r0, 0x10000u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x20000u, N, Z, C, V); }
    if (!Z) { goto L_00123b48; }
    r3 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00123b48; }
    r2 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = r7;
    goto L_00123b44;
L_00123b24:;
    r3 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00123b48; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00123b48; }
L_00123b38:;
    r2 = _cfg_rd32(r5);
    r1 = r7;
    r0 = 0x10000u;
L_00123b44:;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00123b48:;
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00123b58:;
    r3 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00123b78; }
    r2 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00123b78:;
    r3 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r6); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00123b48; }
    goto L_00123b38;
    return r0;
}
// DECOMP_FUNC(0x0034c2fc, 412)
extern "C" u32 __h18_lift_0034c2fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034c2fc");
extern "C" u32 __h18_lift_0034c2fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x14u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_rd32((r1 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x10u));
    s[1] = _cfg_rd32((r1 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x10u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[1] = _cfg_rd32((r1 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x20u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[1] = _cfg_rd32((r1 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x24u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x34u));
    s[1] = _cfg_rd32((r1 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x34u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x38u));
    s[1] = _cfg_rd32((r1 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x38u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x48u));
    s[1] = _cfg_rd32((r1 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x48u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[1] = _cfg_rd32((r1 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4cu), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x5cu));
    s[1] = _cfg_rd32((r1 + 0x48u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x5cu), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x60u));
    s[1] = _cfg_rd32((r1 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x60u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x70u));
    s[1] = _cfg_rd32((r1 + 0x48u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x70u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x74u));
    s[1] = _cfg_rd32((r1 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x74u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x84u));
    s[1] = _cfg_rd32((r1 + 0x48u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x84u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x88u));
    s[1] = _cfg_rd32((r1 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x88u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x98u));
    s[1] = _cfg_rd32((r1 + 0x48u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x98u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = (r4 + 0x4u);
    r1 = _cfg_rd32((r4 + 0x18u));
    s[0] = _cfg_rd32((r0 + 0x9cu));
    s[1] = _cfg_rd32((r1 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x9cu), s[0]);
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
// DECOMP_FUNC(0x0026eb14, 440)
extern "C" u32 __h18_lift_0026eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026eb14");
extern "C" u32 __h18_lift_0026eb14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    sp = (sp) - (0x34u);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    { u32 _b = sp;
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
    if (Z) { r4 = (sp) + (0x24u); }
    r12 = sp;
    if (Z) { { u32 _b = r4; _cfg_wr32(_b + 0u, s[9]); _cfg_wr32(_b + 4u, s[10]); _cfg_wr32(_b + 8u, s[11]); } }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = (r1) - (0x1u);
    if (Z) { goto L_0026ebcc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0026ec48; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0026ebc0; }
    s[1] = s[0];
    s[0] = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    s[2] = s[0]; s[3] = s[1];
    if (Z || (N != V)) { goto L_0026ebb4; }
    s[2] = s[0];
    r0 = (r12) + (0xcu);
    r1 = (r12) + (0x10u);
L_0026eb6c:;
    s[4] = _cfg_rd32(r0);
    r0 = (r0) + (0xcu);
    _cfg_vcmp_f(s[4], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[5] = _cfg_rd32(r1);
    r1 = (r1) + (0xcu);
    if (!C) { s[1] = s[4]; }
    _cfg_vcmp_f(s[5], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    _cfg_vcmp_f(s[4], s[3], N, Z, C, V);
    if (!C) { s[2] = s[5]; }
    /* vmrs apsr_nzcv, fpscr */
    _cfg_vcmp_f(s[5], s[0], N, Z, C, V);
    if (!Z && (N == V)) { s[3] = s[4]; }
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[5]; }
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0026eb6c; }
L_0026ebb4:;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32(r3, s[3]);
    _cfg_wr32((r3 + 0x4u), s[0]);
L_0026ebc0:;
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_0026ebcc:;
    s[0] = s[2];
    s[2] = s[1];
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r12) + (0x10u); }
    if (!Z && (N == V)) { r1 = (r12) + (0x14u); }
    s[3] = s[0];
    if (Z || (N != V)) { goto L_0026ec30; }
L_0026ebe8:;
    s[5] = _cfg_rd32(r0);
    r0 = (r0) + (0xcu);
    _cfg_vcmp_f(s[5], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[4] = _cfg_rd32(r1);
    r1 = (r1) + (0xcu);
    if (!C) { s[1] = s[5]; }
    _cfg_vcmp_f(s[4], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    _cfg_vcmp_f(s[5], s[2], N, Z, C, V);
    if (!C) { s[0] = s[4]; }
    /* vmrs apsr_nzcv, fpscr */
    _cfg_vcmp_f(s[4], s[3], N, Z, C, V);
    if (!Z && (N == V)) { s[2] = s[5]; }
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[3] = s[4]; }
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0026ebe8; }
L_0026ec30:;
    _cfg_wr32(r2, s[1]);
    _cfg_wr32((r2 + 0x4u), s[0]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_0026ec48:;
    s[3] = s[0];
    s[1] = s[2];
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0026ecb0; }
    r0 = (r12) + (0xcu);
    s[0] = s[3];
    s[2] = s[1];
    r1 = (r12) + (0x14u);
L_0026ec68:;
    s[4] = _cfg_rd32(r0);
    r0 = (r0) + (0xcu);
    _cfg_vcmp_f(s[4], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[5] = _cfg_rd32(r1);
    r1 = (r1) + (0xcu);
    if (!C) { s[0] = s[4]; }
    _cfg_vcmp_f(s[5], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    _cfg_vcmp_f(s[4], s[3], N, Z, C, V);
    if (!C) { s[2] = s[5]; }
    /* vmrs apsr_nzcv, fpscr */
    _cfg_vcmp_f(s[5], s[1], N, Z, C, V);
    if (!Z && (N == V)) { s[3] = s[4]; }
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[1] = s[5]; }
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0026ec68; }
L_0026ecb0:;
    _cfg_wr32(r2, s[0]);
    _cfg_wr32((r2 + 0x4u), s[2]);
    _cfg_wr32(r3, s[3]);
    _cfg_wr32((r3 + 0x4u), s[1]);
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0022e9ac, 528)
extern "C" u32 shop_func_0022e9ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r2 = (r0) + (0x15c00u);
    r2 = (r2) + (0x13cu);
    r12 = 0x0u;
    r4 = (r0) + (0x15c00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r5 = 0x2u;
    r6 = 0x3u;
    r3 = 0x1u;
    r4 = (r4) + (0x12cu);
    _cfg_wr32(r2, r12);
    if (Z) { goto L_0022ea94; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0022eb4c; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0022ea8c; }
    r1 = _cfg_rd32((r0 + 0x9e4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(r4, r6); }
    if (!Z && (N == V)) { _cfg_wr32(r2, r3); }
    r1 = _cfg_rd32((r0 + 0xa58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022ea2c; }
    r1 = _cfg_rd32(r2);
    r3 = 0x4u;
    r1 = (r0) + ((r1 << 2u));
    r1 = (r1) + (0x15c00u);
    r1 = (r1) + (0x12cu);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd32(r2);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r2, r1);
L_0022ea2c:;
    r1 = _cfg_rd32((r0 + 0xaccu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022ea5c; }
    r1 = _cfg_rd32(r2);
    r3 = 0x5u;
    r1 = (r0) + ((r1 << 2u));
    r1 = (r1) + (0x15c00u);
    r1 = (r1) + (0x12cu);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd32(r2);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r2, r1);
L_0022ea5c:;
    r1 = _cfg_rd32((r0 + 0xb40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022ea8c; }
    r3 = _cfg_rd32(r2);
    r1 = 0x6u;
    r0 = (r0) + ((r3 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32(r2);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r2, r0);
L_0022ea8c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_0022ea94:;
    r1 = _cfg_rd32((r0 + 0x888u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = _cfg_rd32((r0 + 0x8fcu)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { r1 = _cfg_rd32((r0 + 0x970u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { _cfg_wr32(r4, r12); }
    if (!Z && (N == V)) { _cfg_wr32(r2, r3); }
    r1 = _cfg_rd32((r0 + 0x9e4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = _cfg_rd32((r0 + 0xa58u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_0022eadc; }
    r1 = _cfg_rd32((r0 + 0xaccu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = _cfg_rd32((r0 + 0xb40u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0022eafc; }
L_0022eadc:;
    r1 = _cfg_rd32(r2);
    r1 = (r0) + ((r1 << 2u));
    r1 = (r1) + (0x15c00u);
    r1 = (r1) + (0x12cu);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd32(r2);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r2, r1);
L_0022eafc:;
    r1 = _cfg_rd32((r0 + 0xbb4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32(r2);
    if (Z || (N != V)) { goto L_0022eb28; }
    r1 = (r0) + ((r1 << 2u));
    r1 = (r1) + (0x15c00u);
    r1 = (r1) + (0x12cu);
    _cfg_wr32(r1, r5);
    r1 = _cfg_rd32(r2);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r2, r1);
L_0022eb28:;
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    _cfg_wr32(r0, r6);
    r0 = _cfg_rd32(r2);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r2, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_0022eb4c:;
    r1 = _cfg_rd32((r0 + 0x888u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(r4, r12); }
    if (!Z && (N == V)) { _cfg_wr32(r2, r3); }
    r1 = _cfg_rd32((r0 + 0x8fcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022eb88; }
    r1 = _cfg_rd32(r2);
    r1 = (r0) + ((r1 << 2u));
    r1 = (r1) + (0x15c00u);
    r1 = (r1) + (0x12cu);
    _cfg_wr32(r1, r3);
    r1 = _cfg_rd32(r2);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r2, r1);
L_0022eb88:;
    r1 = _cfg_rd32((r0 + 0x970u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022ea8c; }
    r1 = _cfg_rd32(r2);
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    _cfg_wr32(r0, r5);
    r0 = _cfg_rd32(r2);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r2, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0012ce8c, 604)
extern "C" u32 __h18_lift_0012ce8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012ce8c");
extern "C" u32 __h18_lift_0012ce8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    r12 = _cfg_rd32((r1 + 0x30u));
    _cfg_wr32((r0 + 0x8u), r12);
    r12 = _cfg_rd32((r1 + 0x34u));
    _cfg_wr32((r0 + 0xcu), r12);
    r12 = _cfg_rd32((r1 + 0x38u));
    _cfg_wr32((r0 + 0x10u), r12);
    r12 = _cfg_rd32((r1 + 0x3cu));
    _cfg_wr32((r0 + 0x14u), r12);
    _cfg_wr32((r1 + 0x34u), r3);
    _cfg_wr32((r1 + 0x38u), r3);
    r2 = _cfg_rd32((r1 + 0x3cu));
    r12 = (r0) + (0x40u);
    r2 = (r2) & (0xc0000000u);
    _cfg_wr32((r1 + 0x3cu), r2);
    r2 = (r0) + (0x20u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32((r0 + 0x28u), r12);
    r12 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr32((r0 + 0x60u), r3);
    r12 = (r12) & (0xc0000000u);
    r12 = (r12) | (0x8u);
    r12 = (r12) & ~(0xc0000000u);
    r12 = (r12) | (0x80000000u);
    _cfg_wr32((r0 + 0x2cu), r12);
    _cfg_wr32((r0 + 0x64u), r3);
    r12 = _cfg_rd32(r1);
    _cfg_wr32((r0 + 0x68u), r12);
    r12 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r0 + 0x6cu), r12);
    r12 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r0 + 0x70u), r12);
    r12 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r0 + 0x74u), r12);
    _cfg_wr32((r1 + 0x4u), r3);
    _cfg_wr32((r1 + 0x8u), r3);
    r2 = _cfg_rd32((r1 + 0xcu));
    r12 = (~(0x0u));
    r2 = (r2) & (0xc0000000u);
    _cfg_wr32((r1 + 0xcu), r2);
    _cfg_wr32((r0 + 0x78u), r12);
    s[0] = _cfg_rd32((r1 + 0x10u));
    _cfg_wr32((r0 + 0x7cu), s[0]);
    s[0] = _cfg_rd32((r1 + 0x14u));
    _cfg_wr32((r0 + 0x80u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x18u));
    _cfg_wr32((r0 + 0x84u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x1cu));
    _cfg_wr32((r0 + 0x88u), s[0]);
    _cfg_wr32((r1 + 0x14u), r3);
    _cfg_wr32((r1 + 0x18u), r3);
    r2 = _cfg_rd32((r1 + 0x1cu));
    r2 = (r2) & (0xc0000000u);
    _cfg_wr32((r1 + 0x1cu), r2);
    s[0] = _cfg_rd32((r1 + 0x20u));
    _cfg_wr32((r0 + 0x8cu), s[0]);
    s[0] = _cfg_rd32((r1 + 0x24u));
    _cfg_wr32((r0 + 0x90u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x28u));
    _cfg_wr32((r0 + 0x94u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr32((r0 + 0x98u), s[0]);
    _cfg_wr32((r1 + 0x24u), r3);
    _cfg_wr32((r1 + 0x28u), r3);
    r2 = _cfg_rd32((r1 + 0x2cu));
    r2 = (r2) & (0xc0000000u);
    _cfg_wr32((r1 + 0x2cu), r2);
    _cfg_wr32((r0 + 0xa0u), r3);
    _cfg_wr32((r0 + 0x9cu), r12);
    r1 = 0x1u;
    _cfg_wr32((r0 + 0xa4u), r3);
    _cfg_wr8((r0 + 0xa8u), r1);
    _cfg_wr8((r0 + 0xa9u), r1);
    _cfg_wr8((r0 + 0xaau), r1);
    _cfg_wr8((r0 + 0xabu), r1);
    _cfg_wr8((r0 + 0xacu), r1);
    r1 = _cfg_rd32((r0 + 0x2cu));
    { u32 _a = (r0 + 0x24u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = (r1) & ~(0xc0000000u);
    r3 = (r3) - (r2);
    r1 = (r2) + ((r1 << 2u));
    _cfg_wr32((r0 + 0x28u), r1);
    r1 = _cfg_rd32((r0 + 0x14u));
    { u32 _a = (r0 + 0xcu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = (r1) & ~(0xc0000000u);
    r3 = (r3) - (r2);
    r1 = (r2) + ((r1 << 2u));
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = _cfg_rd32((r0 + 0x74u));
    r2 = (r1) & ~(0xc0000000u);
    r1 = (r0) + (0x6cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x0u;
    r2 = (r1) + ((r2 << 2u));
    _cfg_wr32((r0 + 0x70u), r2);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0012d044; }
    r12 = (r2 << 29u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr32(r1, r3); r1 = (r1 + 0x4u); }
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0012d044; }
L_0012d034:;
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_0012d034; }
L_0012d044:;
    r1 = _cfg_rd32((r0 + 0x88u));
    r2 = (r1) & ~(0xc0000000u);
    r1 = (r0) + (0x80u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x0u;
    r2 = (r1) + ((r2 << 2u));
    _cfg_wr32((r0 + 0x84u), r2);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0012d094; }
    r12 = (r2 << 29u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr32(r1, r3); r1 = (r1 + 0x4u); }
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0012d094; }
L_0012d084:;
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_0012d084; }
L_0012d094:;
    r1 = _cfg_rd32((r0 + 0x98u));
    r2 = (r1) & ~(0xc0000000u);
    r1 = (r0) + (0x90u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x0u;
    r2 = (r1) + ((r2 << 2u));
    _cfg_wr32((r0 + 0x94u), r2);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0012d0e4; }
    r12 = (r2 << 29u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr32(r1, r3); r1 = (r1 + 0x4u); }
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0012d0e4; }
L_0012d0d4:;
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_0012d0d4; }
L_0012d0e4:;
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
// DECOMP_FUNC(0x003791c0, 624)
extern "C" u32 __h18_lift_003791c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003791c0");
extern "C" u32 __h18_lift_003791c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    sp = (sp) - (0x5cu);
    r1 = _cfg_rd8((r0 + 0x10eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00379428; }
    r1 = _cfg_rd32(r2);
    r12 = 0x0u;
    r4 = r12;
    _cfg_wr32((sp + 0x30u), r1);
    r1 = _cfg_rd32((r2 + 0x4u));
    r5 = r12;
    r6 = r12;
    _cfg_wr32((sp + 0x34u), r1);
    r1 = _cfg_rd32((r2 + 0x8u));
    r7 = r12;
    _cfg_wr32((sp + 0x38u), r1);
    r1 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((sp + 0x3cu), r1);
    r2 = _cfg_rd8((r0 + 0x10du));
    r1 = r12;
    _cfg_wr32((sp + 0x54u), r12);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003793d4; }
L_00379220:;
    r2 = _cfg_rd32((sp + 0x70u));
    r1 = (r0) + ((r1 << 2u));
    _cfg_wr32((sp + 0x4cu), r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r1 + 0x44u));
    r5 = (r0) + (0xbcu);
    r8 = 0x0u;
    _cfg_wr32((sp + 0x48u), r2);
    { u32 _a = (r1 + 0x54u); u32 _wb = (r1 + 0x54u); r11 = _cfg_rd32(_a); r1 = _wb; }
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32((r0 + 0xb0u));
    r7 = _cfg_rd32((r0 + 0xd0u));
    r12 = _cfg_rd32((r0 + 0xa8u));
    r2 = _cfg_rd32((r1 + 0x84u));
    if (Z || (N != V)) { goto L_003793b4; }
    r3 = _cfg_rd32((sp + 0x54u));
    r9 = _cfg_rd32((sp + 0x54u));
    r1 = (sp) + (0x30u);
    r3 = (r0) + ((r3 << 3u));
    _cfg_wr32((sp + 0x58u), r3);
    r1 = _cfg_rd32((r1 + (r9 << 2u)));
    _cfg_wr32((sp + 0x20u), r1);
L_00379278:;
    r10 = _cfg_rd32((r1 + (r8 << 2u)));
    r1 = _cfg_rd32((sp + 0x48u));
    r3 = _cfg_rd32((r0 + 0xe8u));
    lr = _cfg_rd32((r1 + (r12 << 2u)));
    _cfg_wr32((r1 + (r12 << 2u)), r10);
    r9 = _cfg_rd32((r11 + (r4 << 2u)));
    _cfg_wr32((r11 + (r4 << 2u)), r10);
    r1 = _cfg_rd32((sp + 0x58u));
    r3 = (lr) * (r3);
    r10 = _cfg_rd32((r1 + 0x64u));
    r1 = _cfg_rd32((r10 + (r5 << 2u)));
    _cfg_wr32((sp + 0x50u), r3);
    r3 = _cfg_rd32((r0 + 0xc4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { lr = (0x0u) - (r1); }
    _cfg_wr32((sp + 0x24u), r1);
    if (N != V) { lr = (r3) * (lr); }
    if (N == V) { lr = (r3) * (r1); }
    lr = _cfg_asr32(lr, 7u);
    if (N != V) { lr = (0x0u) - (lr); }
    lr = (lr) + (r9);
    _cfg_wr32((r10 + (r5 << 2u)), lr);
    r1 = _cfg_rd32((sp + 0x58u));
    lr = _cfg_rd32((r1 + 0x68u));
    r1 = _cfg_rd32((r0 + 0xc8u));
    r10 = _cfg_rd32((lr + (r6 << 2u)));
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (N == V) { r1 = (r1) * (r10); }
    if (N == V) { r1 = _cfg_asr32(r1, 7u); }
    if (N == V) { goto L_00379300; }
    r3 = (0x0u) - (r10);
    r1 = (r1) * (r3);
    r1 = _cfg_asr32(r1, 7u);
    r1 = (0x0u) - (r1);
L_00379300:;
    r9 = (r9) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32((lr + (r6 << 2u)), r9);
    lr = _cfg_rd32((r0 + 0xd4u));
    r3 = (r1) - (r10);
    r1 = _cfg_rd32((sp + 0x4cu));
    r12 = (r12) + (0x1u);
    r4 = (r4) + (0x1u);
    r5 = (r5) + (0x1u);
    r1 = _cfg_rd32((r1 + 0x84u));
    r6 = (r6) + (0x1u);
    r9 = _cfg_rd32((r1 + (r7 << 2u)));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { r10 = (0x0u) - (r9); }
    if (N != V) { r10 = (r10) * (lr); }
    if (N == V) { r10 = (r9) * (lr); }
    r10 = _cfg_asr32(r10, 7u);
    if (N != V) { r10 = (0x0u) - (r10); }
    r10 = (r10) + (r3);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    _cfg_wr32((r1 + (r7 << 2u)), r10);
    if (N != V) { r1 = (0x0u) - (r10); }
    r7 = (r7) + (0x1u);
    if (N != V) { r1 = (r1) * (lr); }
    if (N == V) { r1 = (r10) * (lr); }
    r10 = _cfg_rd32((r0 + 0xf0u));
    r1 = _cfg_asr32(r1, 7u);
    if (N != V) { r1 = (0x0u) - (r1); }
    r1 = (r9) - (r1);
    r9 = _cfg_rd32((r0 + 0xf4u));
    r1 = (r10) * (r1);
    r10 = _cfg_rd32((r0 + 0xecu));
    r1 = r1 + (r2 * r9);
    r9 = _cfg_rd32((sp + 0x50u));
    r2 = _cfg_asr32(r1, 7u);
    r1 = (r10) * (r2);
    r1 = (r1) + (r9);
    r9 = _cfg_rd32((sp + 0x20u));
    r1 = _cfg_asr32(r1, 7u);
    _cfg_wr32((r9 + (r8 << 2u)), r1);
    r3 = _cfg_rd32((sp + 0x70u));
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, r3, N, Z, C, V);
    if (N != V) { r1 = _cfg_rd32((sp + 0x20u)); }
    if (N != V) { goto L_00379278; }
L_003793b4:;
    r1 = _cfg_rd32((sp + 0x4cu));
    _cfg_wr32((r1 + 0xd8u), r2);
    r1 = _cfg_rd32((sp + 0x54u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((sp + 0x54u), r1);
    r2 = _cfg_rd8((r0 + 0x10du));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { goto L_00379220; }
L_003793d4:;
    r2 = _cfg_rd32((r0 + 0xa4u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (!C || Z) { _cfg_wr32((r0 + 0xa8u), r1); }
    if (C && !Z) { _cfg_wr32((r0 + 0xa8u), r12); }
    r2 = _cfg_rd32((r0 + 0xacu));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!C || Z) { _cfg_wr32((r0 + 0xb0u), r1); }
    if (C && !Z) { _cfg_wr32((r0 + 0xb0u), r4); }
    r2 = _cfg_rd32((r0 + 0xb4u));
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!C || Z) { _cfg_wr32((r0 + 0xbcu), r1); }
    if (C && !Z) { _cfg_wr32((r0 + 0xbcu), r5); }
    r2 = _cfg_rd32((r0 + 0xb8u));
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!C || Z) { _cfg_wr32((r0 + 0xc0u), r1); }
    if (C && !Z) { _cfg_wr32((r0 + 0xc0u), r6); }
    r2 = _cfg_rd32((r0 + 0xccu));
    (void)_cfg_sub_f(r2, r7, N, Z, C, V);
    if (!C || Z) { _cfg_wr32((r0 + 0xd0u), r1); }
    if (C && !Z) { _cfg_wr32((r0 + 0xd0u), r7); }
L_00379428:;
    sp = (sp) + (0x74u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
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
// DECOMP_FUNC(0x002406ac, 76)
extern "C" u32 func_002406ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    _cfg_wr32((r1 + 0x7cu), r0);
    r3 = (r3) & (0xffu);
    _cfg_wr32((r1 + 0x78u), r2);
    _cfg_wr32((r1 + 0x84u), r3);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r1 + 0x64u));
    r0 = _cfg_rd32((r1 + 0x50u));
    r12 = (r2) & (0xffu);
    if (!Z) { r0 = (r0) | (0x2000u); }
    _cfg_wr32((r1 + 0x88u), r12);
    if (Z) { goto L_002406e4; }
L_002406dc:;
    _cfg_wr32((r1 + 0x50u), r0);
    return r0;
L_002406e4:;
    r2 = (r2) & ~(0xffu);
    r2 = (r2) | (r3);
    r0 = (r0) & ~(0x2000u);
    _cfg_wr32((r1 + 0x64u), r2);
    goto L_002406dc;
    return r0;
}
// DECOMP_FUNC(0x003e8a88, 76)
extern "C" u32 __h18_lift_003e8a88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_003e8a88");
extern "C" u32 __h18_lift_003e8a88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(sp);
    s[1] = _cfg_rd32((r3 + 0x8u));
    r3 = _cfg_rd32((r1 + 0x4u));
    r2 = 0x1u;
    s[0] = _cfg_rd32(r0);
    r2 = (r2) & ~(r3); _cfg_logic_f(r2, N, Z);
    r0 = (r1) + (0x8u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    if (Z) { goto L_003e8ac4; }
    _cfg_wr32(r0, s[0]);
    r0 = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) | (0x1u);
    _cfg_wr32((r1 + 0x4u), r0);
L_003e8abc:;
    r0 = 0x1u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003e8ac4:;
    s[1] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32(r0, s[0]);
    goto L_003e8abc;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}
// DECOMP_FUNC(0x003fc9a4, 100)
extern "C" u32 func_003fc9a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_003fc9c0; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { goto L_003fc9d4; }
    goto L_003fc9f8;
L_003fc9c0:;
    r0 = _cfg_rd16((r0 + 0x6u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003fc9d4; }
L_003fc9cc:;
    r0 = 0x1u;
    return r0;
L_003fc9d4:;
    r0 = 0x0u;
    return r0;
L_003fc9dc:;
    r12 = _cfg_rd16((r2 + 0x8u));
    r3 = (r2) + (0x8u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!C || Z) { r12 = _cfg_rd16((r3 + 0x2u)); }
    if (!C || Z) { (void)_cfg_sub_f(r1, r12, N, Z, C, V); }
    if (C && !Z) { r2 = _cfg_rd32((r2 + 0x4u)); }
    if (!C || Z) { goto L_003fc9cc; }
L_003fc9f8:;
    r3 = (r0) + (0x8u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003fc9dc; }
    goto L_003fc9d4;
    return r0;
}
// DECOMP_FUNC(0x003813d0, 108)
extern "C" u32 __h18_lift_003813d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003813d0");
extern "C" u32 __h18_lift_003813d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd8(r1);
    _cfg_logic_f((r2) & (0x80u), N, Z);
    if (Z) { r1 = (r1) + (0x1u); }
    if (Z) { _cfg_wr32(r0, r1); }
    if (Z) { goto L_0038141c; }
    r3 = (r2) & (0xe0u);
    (void)_cfg_sub_f(r3, 0xc0u, N, Z, C, V);
    if (Z) { goto L_00381424; }
    r3 = (((r2 << 12u)) >= 32u ? 0u : ((r3) << (((r2 << 12u)) & 31u)));
    r2 = _cfg_rd8((r1 + 0x1u));
    r2 = (r2) & (0x3fu);
    r3 = (r3) | ((r2 << 6u));
    r2 = _cfg_rd8((r1 + 0x2u));
    r1 = (r1) + (0x3u);
    r2 = (r2) & (0x3fu);
    r2 = (r2) | (r3);
    r2 = ((r2) & 0xFFFFu);
L_00381418:;
    _cfg_wr32(r0, r1);
L_0038141c:;
    r0 = r2;
    return r0;
L_00381424:;
    r3 = _cfg_rd8((r1 + 0x1u));
    r2 = (r2) & (0x1fu);
    r1 = (r1) + (0x2u);
    r3 = (r3) & (0x3fu);
    r2 = (r3) | ((r2 << 6u));
    goto L_00381418;
    return r0;
}
// DECOMP_FUNC(0x00237b34, 132)
extern "C" u32 __h18_lift_00237b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237b34");
extern "C" u32 __h18_lift_00237b34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r7);
    r6 = 0x1u;
L_00237b3c:;
    r5 = _cfg_rd32((r0 + 0x10u));
    r12 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00237ba8; }
L_00237b4c:;
    r2 = _cfg_rd8((r1 + r12));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00237b9c; }
    r2 = _cfg_rd32((r0 + 0x14u));
    r2 = _cfg_rd32((r2 + (r12 << 2u)));
    r2 = (r2) + (0x8u);
    r3 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (Z) { goto L_00237b9c; }
L_00237b70:;
    r4 = _cfg_rd8((r3 + 0xcu));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00237b90; }
    r4 = _cfg_rd32((r3 + 0x8u));
    r4 = _cfg_rd32((r4 + 0x14u));
    r7 = _cfg_rd8((r1 + r4));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00237bb0; }
L_00237b90:;
    r3 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { goto L_00237b70; }
L_00237b9c:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r5, r12, N, Z, C, V);
    if (C && !Z) { goto L_00237b4c; }
L_00237ba8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
L_00237bb0:;
    _cfg_wr8((r1 + r4), r6);
    goto L_00237b3c;
    return r0;
}
// DECOMP_FUNC(0x002c38d4, 148)
extern "C" u32 __h18_lift_002c38d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c38d4");
extern "C" u32 __h18_lift_002c38d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r2 = _cfg_rd32((r0 + 0x4u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32(r0, r1); }
    if (!Z) { r3 = _cfg_rd32(r1); }
    if (Z) { _cfg_wr32((r0 + 0x4u), r1); }
    if (Z) { _cfg_wr32((r1 + 0x8u), r4); }
    if (Z) { _cfg_wr32((r1 + 0xcu), r4); }
    if (Z) { goto L_002c3938; }
L_002c38fc:;
    r12 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (C && !Z) { goto L_002c3918; }
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c38fc; }
    goto L_002c394c;
L_002c3918:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c394c; }
    r3 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r2 + 0xcu), r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    { u32 _a = (r1 + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    if (Z) { _cfg_wr32((r0 + 0x4u), r1); }
    if (!Z) { _cfg_wr32((r3 + 0x8u), r1); }
L_002c3938:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_002c394c:;
    _cfg_wr32((r1 + 0x8u), r4);
    r2 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0xcu), r2);
    _cfg_wr32(r0, r1);
    r2 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r2 + 0x8u), r1);
    goto L_002c3938;
    return r0;
}
// DECOMP_FUNC(0x003e4450, 152)
extern "C" u32 __h18_lift_003e4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e4450");
extern "C" u32 __h18_lift_003e4450(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = s[0];
    r3 = (r0) + (0x40000000u);
    r3 = _cfg_add_f(r3, 0x800000u, N, Z, C, V);
    if (Z) { goto L_003e44c0; }
    r12 = _cfg_rd32((r1 + 0x3cu));
    r3 = 0x8u;
    r0 = (r1) + (0x30u);
    r3 = (r3) & ~(r12); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_003e44c4; }
    s[2] = _cfg_rd32((r2 + 0x30u));
    s[1] = _cfg_rd32((r2 + 0x34u));
    s[3] = _cfg_rd32((r2 + 0x38u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32(r0);
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32(r0, s[2]);
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
L_003e44ac:;
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = _cfg_rd32((r1 + 0x3cu));
    r0 = (r0) & ~(0x8u);
    r0 = (r0) | (0x800u);
    _cfg_wr32((r1 + 0x3cu), r0);
L_003e44c0:;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003e44c4:;
    s[1] = _cfg_rd32((r2 + 0x30u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r0, s[1]);
    s[1] = _cfg_rd32((r2 + 0x34u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r2 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    goto L_003e44ac;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}
// DECOMP_FUNC(0x00159370, 220)
extern "C" u32 __h18_lift_00159370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00159370");
extern "C" u32 __h18_lift_00159370(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N) { goto L_001593d4; }
L_00159378:;
    r7 = (r6 << 1u); _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_001593c8; }
L_00159380:;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r2);
    _cfg_wr32(sp + 4u, r3);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, lr);
    r7 = (C ? 0x80000000u : 0u) | ((r7) >> 1u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    r0 = 0x10u;
    r1 = 0x10u;
    r0 = 0x0u;
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r11 = (r11) + (0x1u);
    (void)_cfg_sub_f(r11, 0x1u, N, Z, C, V);
    if (Z) { r7 = 0u; _cfg_logic_f(r7, N, Z); }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    if (C) { r2 = _cfg_add_f(r2, 0x1u, N, Z, C, V); }
    if (C) { r1 = _cfg_add_f(r1, 0x1u, N, Z, C, V); }
    if (C) { r1 = 0x80000000u; }
    r3 = (r3) + (0x0u) + (C ? 1u : 0u);
L_001593bc:;
    r0 = (r0) & (0x80000000u);
    r0 = (r3) | (r0);
    return r0;
L_001593c8:;
    if (!C) { goto L_001593bc; }
    r7 = (r2 >> 1u); _cfg_logic_f(r7, N, Z);
    goto L_00159380;
L_001593d4:;
    r6 = (r6) | ((r6 << 16u));
    (void)_cfg_add_f(r3, 0x40u, N, Z, C, V);
    r6 = (r6 >> 16u);
    if (Z || (N != V)) { goto L_00159424; }
    (void)_cfg_add_f(r3, 0x20u, N, Z, C, V);
    if (Z || (N != V)) { r6 = (r6) | (r2); }
    if (Z || (N != V)) { r2 = r1; }
    if (Z || (N != V)) { r1 = 0x0u; }
    if (Z || (N != V)) { r3 = (r3) + (0x20u); }
    r3 = _cfg_sub_f(0x0u, r3, N, Z, C, V);
    if (Z) { goto L_00159378; }
    r6 = (r6) | ((r6 << 16u));
    r7 = (0x20u) - (r3);
    r6 = (r6 >> 16u);
    r6 = (r6) | ((((r7 & 0xFFu) >= 32u) ? 0u : (r2 << (r7 & 31u))));
    r2 = (((r3) & 0xFFu) >= 32u ? 0u : ((r2) >> ((r3) & 31u)));
    r2 = (r2) | ((((r7 & 0xFFu) >= 32u) ? 0u : (r1 << (r7 & 31u))));
    r1 = (((r3) & 0xFFu) >= 32u ? 0u : ((r1) >> ((r3) & 31u)));
    r3 = 0x0u;
    goto L_00159378;
L_00159424:;
    r6 = (r6) | (r2);
    r3 = 0x0u;
    r2 = 0x0u;
    r6 = (r6) | ((r6 << 16u));
    r6 = (r6 >> 16u);
    r6 = (r6) | (r1);
    r1 = 0x0u;
    if (N != V) { r6 = (r6) | ((r6 << 16u)); }
    if (N != V) { r6 = (r6 >> 16u); }
    goto L_00159378;
    return r0;
}
// DECOMP_FUNC(0x00337b34, 268)
extern "C" u32 func_00337b34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r12 = 0x0u;
    r4 = _cfg_rd32(r1);
L_00337b40:;
    r5 = (r0) + ((r12 << 3u));
    r3 = (r5) + (0x4400u);
    _cfg_logic_f((r4) & (0x2u), N, Z);
    r3 = (r3) + (0xb8u);
    if (Z) { goto L_00337b64; }
    r5 = _cfg_rd16s((r3 + 0x4u));
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_00337b8c; }
    goto L_00337b7c;
L_00337b64:;
    _cfg_logic_f((r4) & (0x38u), N, Z);
    if (Z) { goto L_00337b7c; }
    r5 = _cfg_rd16s((r3 + 0x4u));
    r6 = _cfg_rd16((r1 + 0xceu));
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (Z) { goto L_00337b8c; }
L_00337b7c:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x80u, N, Z, C, V);
    if (N != V) { goto L_00337b40; }
    goto L_00337b94;
L_00337b8c:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00337bec; }
L_00337b94:;
    r12 = 0x0u;
L_00337b98:;
    r3 = (r0) + ((r12 << 3u));
    r3 = (r3) + (0x4400u);
    r3 = (r3) + (0xb8u);
    r5 = _cfg_rd16s((r3 + 0x4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = _cfg_rd32(r3); }
    if (Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00337bcc; }
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x80u, N, Z, C, V);
    if (N != V) { goto L_00337b98; }
L_00337bc4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_00337bcc:;
    _cfg_logic_f((r4) & (0x2u), N, Z);
    if (Z) { goto L_00337c0c; }
    r1 = (~(0x0u));
    r0 = 0x2u;
    _cfg_wr16((r3 + 0x4u), r1);
L_00337be0:;
    _cfg_wr32(r3, r0);
L_00337be4:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00337bc4; }
L_00337bec:;
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { _cfg_wr8((r3 + 0x6u), r0); }
    if (Z) { goto L_00337bc4; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr8((r3 + 0x7u), r0); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_00337c0c:;
    r0 = _cfg_rd16((r1 + 0xceu));
    _cfg_wr16((r3 + 0x4u), r0);
    r0 = _cfg_rd32(r1);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { r0 = 0x8u; }
    if (!Z) { goto L_00337be0; }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r0 = 0x10u; }
    if (!Z) { goto L_00337be0; }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { r0 = 0x20u; }
    if (!Z) { goto L_00337be0; }
    goto L_00337be4;
    return r0;
}
// DECOMP_FUNC(0x002b4454, 420)
extern "C" u32 __h18_lift_002b4454(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_002b4454");
extern "C" u32 __h18_lift_002b4454(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    r6 = (r2) & (0xffu);
    r7 = (r2 << 16u);
    r5 = (r5) & ~(0xffu);
    r12 = _cfg_rd32((sp + 0x14u));
    r2 = _cfg_asr32(r7, 24u);
    r5 = (r5) | (r6);
    r2 = (r2 << 8u);
    r2 = (r2) & (0xff00u);
    r5 = (r5) & ~(0xff00u);
    r5 = (r5) | (r2);
    r6 = (r12 << 2u);
    r4 = _cfg_rd32((sp + 0x18u));
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = 0x20u;
    _cfg_wr32((r0 + 0x4u), r12);
    r7 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r7, 0x20u, N, Z, C, V);
    if (!C) { r7 = r12; }
    _cfg_wr32((r0 + 0x8u), r7);
    r7 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x4u), r2);
    r7 = (r7) + (0x1fu);
    r7 = (r7) & ~(0x1fu);
    r6 = (r6) + (r7);
    _cfg_wr32(r0, r6);
    r12 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (C) { r2 = r12; }
    _cfg_wr32((r0 + 0x8u), r2);
    r6 = _cfg_rd32((r0 + 0x4u));
    r7 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r12 = (r3 << 2u);
    r2 = r0;
    if (Z) { goto L_002b45e0; }
    r8 = (r7) + (r6);
    r7 = (r6) - (0x1u);
    r6 = (r8) - (0x1u);
    r6 = (r6) & ~(r7);
    r6 = (r6) + (0x14u);
    _cfg_wr32(r2, r6);
    r8 = _cfg_rd32((r2 + 0x4u));
    r6 = (r6) + (r8);
    r6 = (r6) - (0x1u);
    r6 = (r6) & ~(r7);
    r6 = (r6) + (r12);
L_002b4510:;
    r2 = (r5 << 16u);
    _cfg_wr32(r0, r6);
    r2 = _cfg_asr32(r2, 24u); _cfg_logic_f(r2, N, Z);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r2 = _cfg_rd32((r1 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002b4594; }
    r5 = _cfg_rd32((r0 + 0x4u));
    r6 = _cfg_rd32(r0);
    r4 = (r2) * (r4);
    r6 = (r6) + (r5);
    r5 = (r5) - (0x1u);
    r6 = (r6) - (0x1u);
    r5 = (r6) & ~(r5);
    r5 = (r5) + (0x2cu);
    r6 = (r2 << 2u);
    _cfg_wr32(r0, r5);
    r2 = _cfg_rd32((r0 + 0x4u));
    r1 = r0;
    r5 = (r5) + (r2);
    r2 = (r2) - (0x1u);
    r5 = (r5) - (0x1u);
    r2 = (r5) & ~(r2);
    r2 = (r2) + (r6);
    r5 = (r4 << 2u);
    _cfg_wr32(r1, r2);
    r4 = _cfg_rd32((r1 + 0x4u));
    r2 = (r2) + (r4);
    r4 = (r4) - (0x1u);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r4);
    r2 = (r2) + (r5);
    _cfg_wr32(r0, r2);
L_002b4594:;
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = (r2) + (r1);
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    r1 = (r2) & ~(r1);
    r1 = (r1) + (0x14u);
    if (Z) { goto L_002b45d4; }
    _cfg_wr32(r0, r1);
    r2 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) + (r2);
    r2 = (r2) - (0x1u);
    r1 = (r1) - (0x1u);
    r1 = (r1) & ~(r2);
    r1 = (r1) + (r12);
L_002b45d4:;
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
L_002b45e0:;
    r7 = (r7) + (r6);
    r6 = (r6) - (0x1u);
    r7 = (r7) - (0x1u);
    r6 = (r7) & ~(r6);
    r6 = (r6) + (0x14u);
    goto L_002b4510;
    return r0;
}
// DECOMP_FUNC(0x00370a18, 652)
extern "C" u32 __h18_lift_00370a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370a18");
extern "C" u32 __h18_lift_00370a18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r8 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x218u));
    r7 = r8;
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00370c04; }
    r6 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r5);
    r2 = 0x4u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    if (Z) { goto L_00370ab4; }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    if (Z) { r9 = r7; }
    if (Z) { goto L_00370b74; }
    r0 = _cfg_rd32(r5);
    r1 = (r6 << 2u);
    r2 = 0x4u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00370b5c; }
    _cfg_wr32(r9, r5);
    _cfg_wr32((r9 + 0x8u), r1);
    _cfg_wr32((r9 + 0x4u), r5);
    _cfg_wr32((r9 + 0xcu), r1);
    r1 = _cfg_rd32((r9 + 0x10u));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) | (r6);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r9 + 0x10u), r1);
    goto L_00370b74;
L_00370ab4:;
    /* nop/hint */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = r7; }
    if (Z) { goto L_00370af0; }
    r1 = r0;
    _cfg_wr32(r0, r5);
    r0 = (r0 + 0x4u);
    r2 = r5;
    r3 = 0x0u;
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r0 + 0x8u), r3);
    r2 = _cfg_rd32((r0 + 0xcu));
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0xcu), r2);
L_00370af0:;
    _cfg_wr32((r4 + 0x158u), r1);
    r0 = _cfg_rd32(r5);
    r2 = 0x4u;
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00370b40; }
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
    goto L_00370c98;
L_00370b40:;
    _cfg_wr32((r4 + 0x15cu), r7);
    r0 = _cfg_rd32((r4 + 0x158u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    if (Z) { r8 = (r8) | (0x80000000u); }
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00370b5c:;
    r0 = _cfg_rd32(r5);
    r1 = r9;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r9 = r7;
L_00370b74:;
    _cfg_wr32((r4 + 0x158u), r9);
    r0 = _cfg_rd32((r4 + 0x218u));
    r2 = 0x4u;
    r1 = 0x14u;
    r6 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r5);
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    if (Z) { goto L_00370b40; }
    r0 = _cfg_rd32(r5);
    r1 = (r6 << 2u);
    r2 = 0x4u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00370bec; }
    _cfg_wr32(r9, r5);
    _cfg_wr32((r9 + 0x8u), r1);
    _cfg_wr32((r9 + 0x4u), r5);
    _cfg_wr32((r9 + 0xcu), r1);
    r1 = _cfg_rd32((r9 + 0x10u));
    r7 = r9;
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) | (r6);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r9 + 0x10u), r1);
    goto L_00370b40;
L_00370bec:;
    r0 = _cfg_rd32(r5);
    r1 = r9;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_00370b40;
L_00370c04:;
    r0 = _cfg_rd32(r5);
    r2 = 0x4u;
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = r7; }
    if (Z) { goto L_00370c50; }
    r1 = r0;
    _cfg_wr32(r0, r5);
    r0 = (r0 + 0x4u);
    r2 = r5;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32((r0 + 0x8u), r7);
    r2 = _cfg_rd32((r0 + 0xcu));
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) & ~(0xc0000000u);
    r2 = (r2) | (0x40000000u);
    _cfg_wr32((r0 + 0xcu), r2);
L_00370c50:;
    _cfg_wr32((r4 + 0x158u), r1);
    r0 = _cfg_rd32(r5);
    r2 = 0x4u;
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00370b40; }
    r1 = (r0) + (0x4u);
    _cfg_wr32(r0, r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32((r0 + 0xcu), r7);
    r2 = _cfg_rd32((r0 + 0x10u));
    r2 = (r2) & (0xc0000000u);
    _cfg_wr32((r0 + 0x10u), r2);
    r2 = (r2) & ~(0xc0000000u);
    r2 = (r2) | (0x40000000u);
L_00370c98:;
    r7 = r0;
    _cfg_wr32((r1 + 0xcu), r2);
    goto L_00370b40;
    return r0;
}

// DECOMP_FUNC(0x00375d28, 1032)
extern "C" u32 __h18_lift_00375d28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00375d28");
extern "C" u32 __h18_lift_00375d28(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = 0x0u;
    r0 = _cfg_rd8((r0 + 0x3cu));
    sp = (sp) - (0x28u);
    r6 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x1u;
    r7 = r5;
    if (Z) { goto L_00376008; }
    r0 = _cfg_rd32((r4 + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00375ecc; }
    r1 = _cfg_rd32(r6);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r0 << 2u);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    if (Z) { r5 = (r5) | (0x80000000u); }
    r1 = (r5) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r5;
    if (N) { goto L_00375ec4; }
    r1 = _cfg_rd32((r4 + 0x44u));
    r12 = (sp) + (0x10u);
    r3 = 0x0u;
    _cfg_wr32((sp + 0x18u), r2);
    _cfg_wr32((sp + 0x1cu), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = (r4) + (0x14u);
    r2 = _cfg_rd32((sp + 0x20u));
    r2 = (r2) & (0xc0000000u);
    r1 = (r1) | (r2);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x20u), r1);
    _cfg_wr32((r4 + 0x10u), r3);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = sp;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((sp + 0x4u), r2);
    r2 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((sp + 0x18u), r7);
    _cfg_wr32((sp + 0x8u), r2);
    r2 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x1cu), r7);
    _cfg_wr32((sp + 0xcu), r2);
    r2 = (r2) & (0xc0000000u);
    _cfg_wr32((sp + 0x20u), r2);
    if (Z) { goto L_00375e20; }
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    s[4] = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((sp + 0x4u), s[4]);
    s[4] = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x8u), s[4]);
    s[4] = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0xcu), s[4]);
    s[4] = _cfg_rd32(r0);
    _cfg_wr32(sp, s[4]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_00375e20:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00375e50; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00375e50:;
    r3 = (sp) + (0x18u);
    r12 = (sp) + (0x10u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1u;
    r2 = (r2) - (r0);
    r3 = (r8) + (_cfg_asr32(r2, 2u));
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = (r8) + (_cfg_asr32(r2, 2u)); }
    if (Z || (N != V)) { goto L_00375e90; }
L_00375e74:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r7); }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00375e74; }
L_00375e90:;
    r1 = _cfg_rd32((r12 + 0x8u));
    r0 = (r12) + (0x4u);
    _cfg_wr32((r12 + 0xcu), r1);
    r2 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00375ec0; }
L_00375eb0:;
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00375ec0:;
    r0 = r5;
L_00375ec4:;
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00375ecc:;
    r0 = _cfg_rd32((sp + 0x20u));
    r2 = 0x0u;
    _cfg_wr32((sp + 0x10u), r2);
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x14u), r2);
    _cfg_wr32((sp + 0x18u), r2);
    _cfg_wr32((sp + 0x1cu), r2);
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((r4 + 0x10u), r7);
    r4 = (r4 + 0x10u);
    r1 = _cfg_rd32((sp + 0x14u));
    r4 = (r4) + (0x4u);
    r0 = sp;
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((sp + 0x18u), r7);
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x1cu), r7);
    _cfg_wr32((sp + 0xcu), r1);
    r1 = (r1) & (0xc0000000u);
    _cfg_wr32((sp + 0x20u), r1);
    if (Z) { goto L_00375f74; }
    r0 = (sp) + (0x4u);
    s[3] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_rd32(sp);
    r1 = (r4) + (0x4u);
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((sp + 0x4u), s[3]);
    s[3] = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x8u), s[3]);
    s[3] = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((sp + 0xcu), s[3]);
    s[3] = _cfg_rd32(r4);
    _cfg_wr32(sp, s[3]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32(r4, s[0]);
L_00375f74:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00375fa4; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00375fa4:;
    r3 = (sp) + (0x18u);
    r12 = (sp) + (0x10u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1u;
    r2 = (r2) - (r0);
    r3 = (r8) + (_cfg_asr32(r2, 2u));
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = (r8) + (_cfg_asr32(r2, 2u)); }
    if (Z || (N != V)) { goto L_00375fe4; }
L_00375fc8:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r7); }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00375fc8; }
L_00375fe4:;
    r1 = _cfg_rd32((r12 + 0x8u));
    r0 = (r12) + (0x4u);
    _cfg_wr32((r12 + 0xcu), r1);
    r2 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00375ec0; }
    goto L_00375eb0;
L_00376008:;
    r2 = (sp) + (0x10u);
    r0 = 0x0u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r7);
    }
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x1cu), r7);
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) & ~(0xc0000000u);
    r0 = (r0) | (0x40000000u);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r4 + 0x10u), r0);
    r4 = (r4 + 0x10u);
    r1 = _cfg_rd32((sp + 0x14u));
    r4 = (r4) + (0x4u);
    r0 = sp;
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((sp + 0x18u), r7);
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x1cu), r7);
    _cfg_wr32((sp + 0xcu), r1);
    r1 = (r1) & (0xc0000000u);
    _cfg_wr32((sp + 0x20u), r1);
    if (Z) { goto L_0037609c; }
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    s[4] = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x4u), s[4]);
    s[4] = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x8u), s[4]);
    s[4] = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((sp + 0xcu), s[4]);
    s[4] = _cfg_rd32(r4);
    _cfg_wr32(sp, s[4]);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_0037609c:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003760cc; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003760cc:;
    r3 = (sp) + (0x18u);
    r12 = (sp) + (0x10u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1u;
    r2 = (r2) - (r0);
    r3 = (r8) + (_cfg_asr32(r2, 2u));
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = (r8) + (_cfg_asr32(r2, 2u)); }
    if (Z || (N != V)) { goto L_0037610c; }
L_003760f0:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r7); }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003760f0; }
L_0037610c:;
    r1 = _cfg_rd32((r12 + 0x8u));
    r0 = (r12) + (0x4u);
    _cfg_wr32((r12 + 0xcu), r1);
    r2 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00375ec0; }
    goto L_00375eb0;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}
