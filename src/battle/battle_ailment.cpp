#include "battle/battle_ailment.h"
#include "ui/status_down.h"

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
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif

extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_0024f5ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024f5ec"); // 0x0024f5ec

namespace smt4::battle {

// Lifted from 0x0021c598 (5420 B) via tools/h18_autolift_cfg.py (H18 v97-batch15).
// DECOMP_FUNC(0x0021c598, 5420)
extern "C" u32 __h18_lift_0021c598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Btl_StatusEffectCalc");
extern "C" u32 __h18_lift_0021c598(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[416];
    _cfg_zero_sp(sp_buf, 416u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 416));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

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
    r7 = 0x0u;
    r10 = 0x447a28u;
    r1 = 0x4a0fe4u;
    r3 = 0x407fc0u;
    r2 = 0x47800000u;
    r9 = (r1) + (0x280u);
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    sp = (sp) - (0x11cu);
    r8 = (sp) + (0x70u);
    r11 = (sp) + (0x18u);
    r4 = _cfg_rd32(r10);
    s[0] = 0x3f360b61u;
    s[26] = 0xbf000000u;
    s[28] = 0x3f800000u;
    _cfg_wr32((r1 + (r4 << 2u)), r0);
    r1 = _cfg_rd32((r0 + 0x14u));
    s[27] = 0x3f000000u;
    s[3] = 0x47800000u;
    s[2] = 0x0u;
    r1 = _cfg_rd32((r1 + 0x1cu));
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (Z) { goto L_0021c604; }
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0021daa8; }
    goto L_0021d260;
L_0021c604:;
    r12 = _cfg_rd32((r0 + 0xcu));
    s[16] = _cfg_rd32((r1 + 0x8u));
    s[17] = _cfg_rd32((r1 + 0x4u));
    r5 = 0x0u;
    s[21] = _cfg_rd32((r12 + 0x10u));
    { u32 _b = r12;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    s[20] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[0]));
    r12 = 0x0u;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[31] = s[2];
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (!C) { r6 = 0x1u; }
    if (C) { r6 = 0x0u; }
    s[0] = s[31];
    r0 = s[1];
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N != V) { goto L_0021c65c; }
L_0021c64c:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r0 = s[1];
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { goto L_0021c64c; }
L_0021c65c:;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N != V) { goto L_0021c678; }
L_0021c668:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { goto L_0021c668; }
L_0021c678:;
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    s[22] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[26]));
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r2 = ((r0) & 0xFFFFu);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = ((r0) & 0xFFFFu);
    s[4] = r1;
    r1 = (r1) & (0xffu);
    r1 = (r3) + ((r1 << 4u));
    r0 = s[3];
    s[3] = r2;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r2 = (r2) & (0xffu);
    r0 = ((r0) & 0xFFFFu);
    s[5] = r0;
    r0 = (r0) & (0xffu);
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r2 = (r3) + ((r2 << 4u));
    r0 = (r3) + ((r0 << 4u));
    s[8] = _cfg_rd32((r2 + 0x8u));
    s[5] = _cfg_u32(static_cast<float>(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[9] = _cfg_rd32(r0);
    s[7] = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x8u);
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    { u32 _b = r0;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x40u);
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[6] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[0] = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    s[5] = _cfg_rd32(r2);
    s[10] = _cfg_rd32((r2 + 0xcu));
    { u32 _b = r1;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[8])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[11])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[6]) * _cfg_f32(s[13])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[6]) * _cfg_f32(s[14])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[12])));
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { s[9] = _cfg_u32((-_cfg_f32(s[9]))); }
    s[6] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[8] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[1]));
    s[12] = _cfg_u32((-_cfg_f32(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[9]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[9]));
    s[7] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[11] = s[3];
    s[1] = s[4];
    _cfg_wr32((sp + 0x54u), s[5]);
    _cfg_wr32((sp + 0x58u), s[2]);
    s[11] = _cfg_u32((-_cfg_f32(s[11])) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[6] = _cfg_u32((-_cfg_f32(s[6])) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x48u), s[6]);
    _cfg_wr32((sp + 0x38u), s[1]);
    _cfg_wr32((sp + 0x50u), s[12]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[7]);
    _cfg_wr32(_b + 4u, s[8]);
    }
    r0 = (sp) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[10]);
    _cfg_wr32(_b + 4u, s[11]);
    }
    _cfg_wr32((sp + 0x3cu), r7);
    _cfg_wr32((sp + 0x4cu), r7);
    _cfg_wr32((sp + 0x5cu), r7);
    _cfg_wr32((sp + 0x4u), s[22]);
    _cfg_wr32((sp + 0x8u), s[17]);
    _cfg_wr32((sp + 0xcu), s[31]);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = r8;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = 0x3f000000u;
    _cfg_wr32((sp + 0xcu), s[31]);
    r3 = (sp) + (0x4u);
    s[16] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r5 = r8;
    r0 = (r8) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), s[22]);
    _cfg_wr32((sp + 0x8u), s[31]);
    _cfg_wr32((sp + 0xcu), s[31]);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = (r5) + (0x18u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), s[16]);
    _cfg_wr32((sp + 0x8u), s[31]);
    _cfg_wr32((sp + 0xcu), s[31]);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = (r5) + (0x24u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = ((r4 << 4u)) - (r4);
    r0 = (r0) + ((r4 << 5u));
    r1 = 0x0u;
    r4 = (r9) + ((r0 << 3u));
L_0021c834:;
    r2 = (r1) + ((r1 << 1u));
    s[1] = s[18];
    r0 = (r5) + ((r2 << 2u));
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    r0 = _b + 4u;
    }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + ((r2 << 2u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = s[19];
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[0] = s[20];
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    if (N != V) { goto L_0021c834; }
    _cfg_wr32((r4 + 0x78u), s[21]);
    _cfg_wr32((sp + 0x4u), s[31]);
    _cfg_wr32((sp + 0x8u), s[31]);
    _cfg_wr32((sp + 0xcu), s[28]);
    r0 = (r4) + (0x6cu);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r6 = (r4) + (0xcu);
    s[26] = _cfg_rd32(r4);
    s[21] = _cfg_rd32((r4 + 0x4u));
    s[29] = _cfg_rd32((r4 + 0x8u));
    s[0] = s[26];
    { u32 _b = r6;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    s[7] = _cfg_rd32(_b + 16u);
    s[8] = _cfg_rd32(_b + 20u);
    }
    r6 = (r4) + (0x28u);
    s[2] = s[29];
    s[1] = s[21];
    s[27] = s[3];
    s[28] = s[5];
    s[16] = s[7];
    s[24] = s[8];
    s[25] = s[6];
    s[17] = s[4];
    { u32 _b = r6;
    s[22] = _cfg_rd32(_b + 0u);
    s[23] = _cfg_rd32(_b + 4u);
    }
    r5 = r11;
    s[30] = _cfg_rd32((r4 + 0x24u));
    r3 = (r11) + (0xcu);
    r2 = (r11) + (0x8u);
    r1 = (r11) + (0x4u);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x18u));
    r0 = (r4) + (0x18u);
    _cfg_wr32((r4 + 0x7cu), s[1]);
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[26]));
    s[0] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0x80u), s[0]);
    s[2] = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((r4 + 0x84u), s[2]);
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[0]) * _cfg_f32(s[21])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[29])));
    _cfg_wr32((r4 + 0xc4u), s[5]);
    s[5] = _cfg_rd32(r4);
    s[8] = _cfg_rd32((r4 + 0xcu));
    s[4] = _cfg_rd32((r4 + 0x4u));
    s[7] = _cfg_rd32((r4 + 0x10u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[8]));
    s[3] = _cfg_rd32((r4 + 0x8u));
    s[6] = _cfg_rd32((r4 + 0x14u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[7]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[6]));
    { u32 _b = r0;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x24u);
    s[5] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[7]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[8]));
    { u32 _b = r0;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[7]));
    s[7] = 0x3e800000u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[8]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    _cfg_wr32((r4 + 0xdcu), s[5]);
    _cfg_wr32((r4 + 0xe0u), s[4]);
    goto L_0021c9ac;
L_0021c9ac:;
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    _cfg_wr32((r4 + 0xe4u), s[3]);
    r0 = (r4) + (0x60u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    _cfg_wr32(_b + 8u, s[20]);
    }
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[3] = 0x41200000u;
    if (!Z && (N == V)) { _cfg_vcmp_f(s[1], s[2], N, Z, C, V); }
    if (!Z && (N == V)) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z || (N != V)) { goto L_0021ce04; }
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[22]));
    s[1] = _cfg_u32(_cfg_f32(s[21]) + _cfg_f32(s[17]));
    s[26] = s[3];
    s[2] = _cfg_u32(_cfg_f32(s[24]) + _cfg_f32(s[23]));
    s[3] = _cfg_u32(_cfg_f32(s[29]) + _cfg_f32(s[28]));
    s[18] = s[31];
    s[25] = s[29];
    s[4] = s[17];
    s[5] = s[28];
    r1 = 0x174u;
    s[30] = s[21];
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[6] = s[26];
    _cfg_wr16((r1 + r4), r7);
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    s[8] = s[5];
    s[3] = s[18];
    s[2] = s[25];
    r3 = (r5) + (0xcu);
    r2 = (r5) + (0x8u);
    r1 = (r5) + (0x4u);
    s[19] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[7]));
    s[1] = s[21];
    r0 = (sp) + (0x18u);
    s[20] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[7] = s[4];
    s[0] = s[18];
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[8] = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((r4 + 0x88u), s[8]);
    s[2] = s[8];
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[8]));
    s[7] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0x8cu), s[7]);
    s[4] = s[7];
    s[5] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[18]));
    s[6] = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((r4 + 0x90u), s[6]);
    s[1] = s[6];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[19]) * _cfg_f32(s[7])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[4]) * _cfg_f32(s[21])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[20]) * _cfg_f32(s[6])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[1]) * _cfg_f32(s[25])));
    _cfg_wr32((r4 + 0xc8u), s[5]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    _cfg_vcmp_f(s[0], s[18], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0021cac8; }
    s[2] = _cfg_u32((-_cfg_f32(s[6])));
    s[0] = _cfg_u32((-_cfg_f32(s[8])));
    s[1] = _cfg_u32((-_cfg_f32(s[7])));
    r0 = (r4) + (0x88u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = s[18];
    s[3] = _cfg_rd32((r4 + 0x88u));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[21])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[25])));
    _cfg_wr32((r4 + 0xc8u), s[0]);
L_0021cac8:;
    s[2] = _cfg_rd32(r4);
    s[5] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[4] = _cfg_rd32((r4 + 0x10u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[3] = _cfg_rd32((r4 + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[21] = 0x3f000000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[25] = s[18];
    s[27] = s[26];
    s[4] = s[16];
    s[8] = s[24];
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[7] = s[16];
    s[5] = s[24];
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[6] = s[27];
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[3] = s[25];
    r3 = (r5) + (0xcu);
    r2 = (r5) + (0x8u);
    _cfg_wr32((r4 + 0xe8u), s[2]);
    s[2] = s[29];
    r1 = (r5) + (0x4u);
    _cfg_wr32((r4 + 0xecu), s[1]);
    s[1] = s[30];
    _cfg_wr32((r4 + 0xf0u), s[0]);
    s[0] = s[25];
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[7] = _cfg_rd32((sp + 0x18u));
    s[3] = s[18];
    s[4] = s[18];
    s[1] = s[7];
    _cfg_wr32((r4 + 0x94u), s[7]);
    s[6] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0x98u), s[6]);
    s[2] = s[6];
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[5] = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((r4 + 0x9cu), s[5]);
    s[0] = s[5];
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[16])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[19]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[24])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[20]) * _cfg_f32(s[5])));
    _cfg_wr32((r4 + 0xccu), s[3]);
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    _cfg_vcmp_f(s[0], s[25], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0021cbd4; }
    s[2] = _cfg_u32((-_cfg_f32(s[5])));
    s[0] = _cfg_u32((-_cfg_f32(s[7])));
    s[1] = _cfg_u32((-_cfg_f32(s[6])));
    r0 = (r4) + (0x94u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[1] = s[18];
    s[0] = s[16];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    s[2] = s[24];
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[2])));
    _cfg_wr32((r4 + 0xccu), s[1]);
L_0021cbd4:;
    s[2] = _cfg_rd32(r4);
    s[5] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[4] = _cfg_rd32((r4 + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[3] = _cfg_rd32((r4 + 0x20u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[6] = s[27];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[8] = s[23];
    s[7] = s[22];
    s[5] = s[23];
    s[4] = s[22];
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[3] = s[25];
    r3 = (r5) + (0xcu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    r2 = (r5) + (0x8u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r1 = (r5) + (0x4u);
    r0 = (sp) + (0x18u);
    _cfg_wr32((r4 + 0xf4u), s[2]);
    s[2] = s[28];
    _cfg_wr32((r4 + 0xf8u), s[1]);
    s[1] = s[17];
    _cfg_wr32((r4 + 0xfcu), s[0]);
    s[0] = s[25];
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[6] = _cfg_rd32((sp + 0x18u));
    s[7] = s[18];
    _cfg_wr32((r4 + 0xa0u), s[6]);
    s[2] = s[6];
    s[5] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0xa4u), s[5]);
    s[1] = s[5];
    s[4] = _cfg_rd32((sp + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[26]));
    s[2] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    s[0] = s[4];
    _cfg_wr32((r4 + 0xa8u), s[4]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[22])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[19]) * _cfg_f32(s[5])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[23])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[20]) * _cfg_f32(s[4])));
    _cfg_wr32((r4 + 0xd0u), s[3]);
    s[0] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    _cfg_vcmp_f(s[0], s[25], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0021ccc8; }
    s[2] = _cfg_u32((-_cfg_f32(s[4])));
    s[0] = _cfg_u32((-_cfg_f32(s[6])));
    s[1] = _cfg_u32((-_cfg_f32(s[5])));
    r0 = (r4) + (0xa0u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = s[22]; s[1] = s[23];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[26]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r4 + 0xd0u), s[3]);
L_0021ccc8:;
    r1 = (r4) + (0x24u);
    s[2] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x10u));
    s[0] = _cfg_rd32((r4 + 0x14u));
    s[6] = s[27];
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r3 = (r5) + (0xcu);
    r2 = (r5) + (0x8u);
    r1 = (r5) + (0x4u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[4] = s[16];
    s[5] = s[24];
    s[3] = s[25];
    r0 = (sp) + (0x18u);
    s[7] = s[4];
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[8] = s[5];
    _cfg_wr32((r4 + 0x100u), s[2]);
    _cfg_wr32((r4 + 0x104u), s[1]);
    _cfg_wr32((r4 + 0x108u), s[0]);
    s[1] = s[22];
    s[2] = s[23];
    s[0] = s[25];
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[4] = _cfg_rd32((sp + 0x18u));
    s[1] = s[18];
    _cfg_wr32((r4 + 0xacu), s[4]);
    s[8] = s[4];
    s[3] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0xb0u), s[3]);
    s[5] = s[3];
    s[0] = _cfg_rd32((sp + 0x20u));
    s[7] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[6] = s[0];
    _cfg_wr32((r4 + 0xb4u), s[0]);
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[5]) * _cfg_f32(s[22])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[19]) * _cfg_f32(s[3])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[6]) * _cfg_f32(s[23])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[20]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0xd4u), s[7]);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[7]));
    _cfg_vcmp_f(s[1], s[25], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0021cdc4; }
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    s[1] = _cfg_u32((-_cfg_f32(s[4])));
    s[2] = _cfg_u32((-_cfg_f32(s[3])));
    _cfg_wr32((r4 + 0xb4u), s[0]);
    goto L_0021cda4;
L_0021cda4:;
    s[0] = s[1];
    r0 = (r4) + (0xacu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    s[1] = _cfg_rd32((r4 + 0xb4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[22])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[23])));
    _cfg_wr32((r4 + 0xd4u), s[0]);
L_0021cdc4:;
    s[0] = _cfg_rd32((r4 + 0x20u));
    s[4] = _cfg_rd32((r4 + 0x2cu));
    s[2] = _cfg_rd32((r4 + 0x1cu));
    s[3] = _cfg_rd32((r4 + 0x28u));
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[5] = _cfg_rd32((r4 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    r0 = (r4) + (0x10cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    _cfg_wr32((r4 + 0x114u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    goto L_0021daa8;
L_0021ce04:;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { _cfg_vcmp_f(s[0], s[2], N, Z, C, V); }
    if (!Z && (N == V)) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z || (N != V)) { goto L_0021ce28; }
    r1 = 0x174u;
    r0 = 0x1u;
    _cfg_wr16((r1 + r4), r0);
    goto L_0021daa8;
L_0021ce28:;
    s[23] = s[30];
    s[1] = _cfg_u32(_cfg_f32(s[26]) + _cfg_f32(s[27]));
    s[24] = s[3];
    s[2] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[22]));
    s[3] = _cfg_u32(_cfg_f32(s[21]) + _cfg_f32(s[17]));
    s[18] = s[31];
    s[0] = _cfg_u32(_cfg_f32(s[25]) + _cfg_f32(s[23]));
    s[4] = s[17];
    r1 = 0x174u;
    r0 = 0x2u;
    s[30] = s[26];
    s[29] = s[21];
    s[8] = s[24];
    s[5] = s[18];
    _cfg_wr16((r1 + r4), r0);
    r3 = (r5) + (0xcu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    s[3] = s[27];
    s[2] = s[18];
    r2 = (r5) + (0x8u);
    r1 = (r5) + (0x4u);
    r0 = (sp) + (0x18u);
    s[6] = s[3];
    s[19] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[7]));
    s[20] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[7] = s[4];
    s[1] = s[21];
    s[0] = s[26];
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[7] = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((r4 + 0x88u), s[7]);
    s[0] = s[7];
    s[6] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0x8cu), s[6]);
    s[1] = s[6];
    s[5] = _cfg_rd32((sp + 0x20u));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[26]));
    s[0] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[7]));
    s[3] = s[5];
    _cfg_wr32((r4 + 0x90u), s[5]);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[21])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[20]) * _cfg_f32(s[6])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[3]) * _cfg_f32(s[18])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[18]) * _cfg_f32(s[5])));
    _cfg_wr32((r4 + 0xc8u), s[4]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    _cfg_vcmp_f(s[0], s[18], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0021cf20; }
    s[2] = _cfg_u32((-_cfg_f32(s[5])));
    s[0] = _cfg_u32((-_cfg_f32(s[7])));
    s[1] = _cfg_u32((-_cfg_f32(s[6])));
    r0 = (r4) + (0x88u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = s[18];
    s[1] = _cfg_rd32((r4 + 0x88u));
    s[3] = _cfg_rd32((r4 + 0x8cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[26]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[21])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0xc8u), s[1]);
L_0021cf20:;
    s[2] = _cfg_rd32(r4);
    s[5] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[4] = _cfg_rd32((r4 + 0x10u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[3] = _cfg_rd32((r4 + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[21] = 0x3f000000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[26] = s[18];
    s[28] = s[24];
    s[3] = s[25];
    s[7] = s[16];
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[6] = s[25];
    s[5] = s[26];
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[8] = s[28];
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[4] = s[16];
    r3 = (r5) + (0xcu);
    r2 = (r5) + (0x8u);
    _cfg_wr32((r4 + 0xe8u), s[2]);
    s[2] = s[26];
    r1 = (r5) + (0x4u);
    _cfg_wr32((r4 + 0xecu), s[1]);
    s[1] = s[29];
    _cfg_wr32((r4 + 0xf0u), s[0]);
    s[0] = s[30];
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[7] = _cfg_rd32((sp + 0x18u));
    s[4] = s[18];
    _cfg_wr32((r4 + 0x94u), s[7]);
    s[1] = s[7];
    s[6] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0x98u), s[6]);
    s[2] = s[6];
    s[5] = _cfg_rd32((sp + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[25]));
    s[1] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[7]));
    s[0] = s[5];
    _cfg_wr32((r4 + 0x9cu), s[5]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[16])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[20]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[4])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[5])));
    _cfg_wr32((r4 + 0xccu), s[3]);
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    _cfg_vcmp_f(s[0], s[26], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0021d030; }
    s[0] = _cfg_u32((-_cfg_f32(s[7])));
    s[2] = _cfg_u32((-_cfg_f32(s[5])));
    s[1] = _cfg_u32((-_cfg_f32(s[6])));
    r0 = (r4) + (0x94u);
    s[3] = s[18];
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[1] = s[25];
    s[5] = s[0];
    s[2] = s[16];
    s[4] = _cfg_rd32((r4 + 0x98u));
    s[0] = _cfg_rd32((r4 + 0x9cu));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    _cfg_wr32((r4 + 0xccu), s[1]);
L_0021d030:;
    s[2] = _cfg_rd32(r4);
    s[5] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[4] = _cfg_rd32((r4 + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[3] = _cfg_rd32((r4 + 0x20u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[8] = s[28];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[3] = s[23];
    s[7] = s[22];
    s[6] = s[23];
    s[5] = s[26];
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[4] = s[22];
    r3 = (r5) + (0xcu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    r2 = (r5) + (0x8u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r1 = (r5) + (0x4u);
    r0 = (sp) + (0x18u);
    _cfg_wr32((r4 + 0xf4u), s[2]);
    s[2] = s[26];
    _cfg_wr32((r4 + 0xf8u), s[1]);
    s[1] = s[17];
    _cfg_wr32((r4 + 0xfcu), s[0]);
    s[0] = s[27];
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[6] = _cfg_rd32((sp + 0x18u));
    s[7] = s[18];
    _cfg_wr32((r4 + 0xa0u), s[6]);
    s[2] = s[6];
    s[5] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0xa4u), s[5]);
    s[1] = s[5];
    s[4] = _cfg_rd32((sp + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[23]));
    s[2] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[6]));
    s[0] = s[4];
    _cfg_wr32((r4 + 0xa8u), s[4]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[22])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[20]) * _cfg_f32(s[5])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[24])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[7]) * _cfg_f32(s[4])));
    _cfg_wr32((r4 + 0xd0u), s[3]);
    s[0] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    _cfg_vcmp_f(s[0], s[26], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0021d12c; }
    s[2] = _cfg_u32((-_cfg_f32(s[4])));
    s[0] = _cfg_u32((-_cfg_f32(s[6])));
    s[1] = _cfg_u32((-_cfg_f32(s[5])));
    r0 = (r4) + (0xa0u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = s[23];
    s[3] = _cfg_rd32((r4 + 0xa0u));
    s[2] = s[22];
    s[4] = _cfg_rd32((r4 + 0xa8u));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[24])));
    _cfg_wr32((r4 + 0xd0u), s[0]);
L_0021d12c:;
    r1 = (r4) + (0x24u);
    s[2] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x10u));
    s[0] = _cfg_rd32((r4 + 0x14u));
    s[8] = s[28];
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r3 = (r5) + (0xcu);
    r2 = (r5) + (0x8u);
    r1 = (r5) + (0x4u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[3] = s[25];
    s[4] = s[16];
    s[5] = s[26];
    r0 = (sp) + (0x18u);
    s[6] = s[3];
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[7] = s[4];
    _cfg_wr32((r4 + 0x100u), s[2]);
    _cfg_wr32((r4 + 0x104u), s[1]);
    _cfg_wr32((r4 + 0x108u), s[0]);
    s[0] = s[23];
    s[1] = s[22];
    s[2] = s[26];
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[4] = _cfg_rd32((sp + 0x18u));
    s[1] = s[18];
    _cfg_wr32((r4 + 0xacu), s[4]);
    s[7] = s[4];
    s[3] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0xb0u), s[3]);
    s[5] = s[3];
    s[2] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[23]));
    s[7] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[4]));
    s[6] = s[2];
    _cfg_wr32((r4 + 0xb4u), s[2]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[5]) * _cfg_f32(s[22])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[20]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[6]) * _cfg_f32(s[1])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r4 + 0xd4u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[0]));
    _cfg_vcmp_f(s[0], s[26], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0021d21c; }
    s[0] = _cfg_u32((-_cfg_f32(s[4])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    s[1] = _cfg_u32((-_cfg_f32(s[3])));
    r0 = (r4) + (0xacu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[23]));
    s[2] = s[1];
    s[1] = _cfg_rd32((r4 + 0xb4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[22])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[18])));
    _cfg_wr32((r4 + 0xd4u), s[0]);
L_0021d21c:;
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[5] = _cfg_rd32((r4 + 0x24u));
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[3] = _cfg_rd32((r4 + 0x28u));
    s[2] = _cfg_rd32((r4 + 0x20u));
    s[4] = _cfg_rd32((r4 + 0x2cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    _cfg_wr32((r4 + 0x10cu), s[1]);
    _cfg_wr32((r4 + 0x110u), s[0]);
    _cfg_wr32((r4 + 0x114u), s[2]);
    goto L_0021daa8;
L_0021d260:;
    r12 = _cfg_rd32((r0 + 0xcu));
    s[24] = _cfg_rd32((r1 + 0xcu));
    r1 = (r1) + (0x4u);
    r6 = 0x0u;
    s[25] = _cfg_rd32((r12 + 0x10u));
    { u32 _b = r12;
    s[21] = _cfg_rd32(_b + 0u);
    s[22] = _cfg_rd32(_b + 4u);
    s[23] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[0]));
    r12 = 0x0u;
    { u32 _b = r1;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[31] = s[2];
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (!C) { r5 = 0x1u; }
    if (C) { r5 = 0x0u; }
    s[0] = s[31];
    r0 = s[1];
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N != V) { goto L_0021d2bc; }
L_0021d2ac:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r0 = s[1];
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { goto L_0021d2ac; }
L_0021d2bc:;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N != V) { goto L_0021d2d8; }
L_0021d2c8:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { goto L_0021d2c8; }
L_0021d2d8:;
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    s[20] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[26]));
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r2 = ((r0) & 0xFFFFu);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = ((r0) & 0xFFFFu);
    s[4] = r1;
    r1 = (r1) & (0xffu);
    r1 = (r3) + ((r1 << 4u));
    r0 = s[3];
    s[3] = r2;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r2 = (r2) & (0xffu);
    r0 = ((r0) & 0xFFFFu);
    s[5] = r0;
    r2 = (r3) + ((r2 << 4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r0 = (r0) & (0xffu);
    s[8] = _cfg_rd32((r1 + 0x8u));
    r0 = (r3) + ((r0 << 4u));
    s[5] = _cfg_u32(static_cast<float>(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[9] = _cfg_rd32(r0);
    s[7] = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x8u);
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[12] = _cfg_rd32((r1 + 0xcu));
    s[6] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[5] = _cfg_rd32(r2);
    r2 = (r2) + (0x8u);
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[12])));
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[8])));
    { u32 _b = r0;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[10])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[11])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[6]) * _cfg_f32(s[13])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[6]) * _cfg_f32(s[14])));
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { s[9] = _cfg_u32((-_cfg_f32(s[9]))); }
    s[8] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[7]));
    s[6] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[1]));
    s[11] = _cfg_u32((-_cfg_f32(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[9]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[9]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x30u), s[7]);
    s[2] = s[3];
    s[10] = s[4];
    _cfg_wr32((sp + 0x40u), s[9]);
    _cfg_wr32((sp + 0x54u), s[5]);
    _cfg_wr32((sp + 0x58u), s[1]);
    s[2] = _cfg_u32((-_cfg_f32(s[2])) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[6] = _cfg_u32((-_cfg_f32(s[6])) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x34u), s[2]);
    _cfg_wr32((sp + 0x48u), s[6]);
    _cfg_wr32((sp + 0x38u), s[10]);
    _cfg_wr32((sp + 0x44u), s[8]);
    _cfg_wr32((sp + 0x50u), s[11]);
    _cfg_wr32((sp + 0x3cu), r7);
    _cfg_wr32((sp + 0x4cu), r7);
    s[18] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[27]));
    _cfg_wr32((sp + 0x5cu), r7);
    _cfg_wr32((sp + 0x4u), s[20]);
    _cfg_wr32((sp + 0x8u), s[16]);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = r8;
    _cfg_wr32((sp + 0xcu), s[18]);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[19] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[27]));
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r5 = r8;
    r0 = (r8) + (0xcu);
    _cfg_wr32((sp + 0x4u), s[19]);
    _cfg_wr32((sp + 0x8u), s[16]);
    _cfg_wr32((sp + 0xcu), s[18]);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[17] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[26]));
    _cfg_wr32((sp + 0x4u), s[20]);
    r3 = (sp) + (0x8u);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = (r5) + (0x18u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), s[19]);
    r3 = (sp) + (0x8u);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = (r5) + (0x24u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), s[20]);
    _cfg_wr32((sp + 0x8u), s[31]);
    _cfg_wr32((sp + 0xcu), s[18]);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = (r5) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), s[19]);
    _cfg_wr32((sp + 0x8u), s[31]);
    _cfg_wr32((sp + 0xcu), s[18]);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = (r5) + (0x3cu);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), s[20]);
    _cfg_wr32((sp + 0x8u), s[31]);
    _cfg_wr32((sp + 0xcu), s[17]);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = (r5) + (0x48u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), s[19]);
    _cfg_wr32((sp + 0x8u), s[31]);
    _cfg_wr32((sp + 0xcu), s[17]);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = (r5) + (0x54u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = ((r4 << 4u)) - (r4);
    r0 = (r0) + ((r4 << 5u));
    r1 = 0x0u;
    r4 = (r9) + ((r0 << 3u));
L_0021d508:;
    r0 = (r1) + ((r1 << 1u));
    s[2] = s[21];
    r2 = (r5) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (0x1u);
    s[3] = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[0] = s[22];
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = s[23];
    _cfg_wr32(r0, s[2]);
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x4u), s[1]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    if (N != V) { goto L_0021d508; }
    _cfg_wr32((r4 + 0x78u), s[25]);
    _cfg_wr32((sp + 0x4u), s[31]);
    _cfg_wr32((sp + 0x8u), s[31]);
    _cfg_wr32((sp + 0xcu), s[28]);
    r0 = (r4) + (0x6cu);
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0x30u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    { u32 _b = r4;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r6 = (r4) + (0xcu);
    r5 = r11;
    { u32 _b = r6;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    s[7] = _cfg_rd32(_b + 16u);
    s[8] = _cfg_rd32(_b + 20u);
    }
    s[0] = s[16];
    s[2] = s[18];
    s[1] = s[17];
    r3 = (r11) + (0xcu);
    r2 = (r11) + (0x8u);
    r1 = (r11) + (0x4u);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x18u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x7cu), s[0]);
    s[0] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x80u), s[0]);
    s[0] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x84u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x7cu));
    s[1] = _cfg_rd32((r4 + 0x80u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[1] = _cfg_rd32((r4 + 0x84u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[18])));
    _cfg_wr32((r4 + 0xc4u), s[0]);
    s[0] = _cfg_rd32(r4);
    s[5] = _cfg_rd32((r4 + 0xcu));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[4] = _cfg_rd32((r4 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[3] = _cfg_rd32((r4 + 0x14u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    s[5] = _cfg_rd32((r4 + 0x28u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x18u));
    s[4] = _cfg_rd32((r4 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x1cu));
    s[3] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[2] = _cfg_rd32((r4 + 0x20u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[2] = _cfg_rd32((r4 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[19] = 0x3e800000u;
    r0 = (r4) + (0xe0u);
    r6 = (r4) + (0xcu);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[19]));
    r3 = (r5) + (0xcu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r2 = (r5) + (0x8u);
    r1 = (r5) + (0x4u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[19]));
    _cfg_wr32((r4 + 0xdcu), s[2]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (sp) + (0x18u);
    { u32 _b = r6;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r6 = (r4) + (0x3cu);
    { u32 _b = r4;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    s[0] = s[16];
    s[2] = s[18];
    s[1] = s[17];
    { u32 _b = r6;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x18u));
    r0 = (r4) + (0x3cu);
    r6 = (r4) + (0x18u);
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r3 = (r5) + (0xcu);
    r2 = (r5) + (0x8u);
    r1 = (r5) + (0x4u);
    _cfg_wr32((r4 + 0x88u), s[0]);
    s[0] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x8cu), s[0]);
    s[0] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x90u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x88u));
    s[1] = _cfg_rd32((r4 + 0x8cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[1] = _cfg_rd32((r4 + 0x90u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[18])));
    _cfg_wr32((r4 + 0xc8u), s[0]);
    s[5] = _cfg_rd32((r4 + 0xcu));
    s[4] = _cfg_rd32((r4 + 0x10u));
    s[3] = _cfg_rd32((r4 + 0x14u));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x34u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x38u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xe8u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[19]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[19]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = (sp) + (0x18u);
    s[17] = _cfg_rd32(r4);
    s[16] = _cfg_rd32((r4 + 0x4u));
    s[18] = _cfg_rd32((r4 + 0x8u));
    s[0] = s[17];
    { u32 _b = r6;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r6 = (r4) + (0x30u);
    s[2] = s[18];
    s[1] = s[16];
    { u32 _b = r6;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x18u));
    r0 = (r4) + (0x98u);
    r6 = (r4) + (0x24u);
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r3 = (r5) + (0xcu);
    r2 = (r5) + (0x8u);
    r1 = (r5) + (0x4u);
    _cfg_wr32((r4 + 0x94u), s[0]);
    s[0] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x98u), s[0]);
    s[0] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x9cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x94u));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = (r4) + (0x48u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[18])));
    _cfg_wr32((r4 + 0xccu), s[0]);
    s[5] = _cfg_rd32((r4 + 0x18u));
    s[4] = _cfg_rd32((r4 + 0x1cu));
    s[3] = _cfg_rd32((r4 + 0x20u));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x34u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x38u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0x18u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[19]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[19]));
    _cfg_wr32((r4 + 0xf4u), s[0]);
    _cfg_wr32((r4 + 0xf8u), s[3]);
    _cfg_wr32((r4 + 0xfcu), s[1]);
    { u32 _b = r6;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r6 = (r4) + (0xcu);
    { u32 _b = r6;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r6 = (r4) + (0x54u);
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    { u32 _b = r6;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x18u));
    r0 = (r4) + (0x54u);
    r6 = (r4) + (0x18u);
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r3 = (r5) + (0xcu);
    r2 = (r5) + (0x8u);
    r1 = (r5) + (0x4u);
    _cfg_wr32((r4 + 0xa0u), s[0]);
    s[0] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0xa4u), s[0]);
    s[0] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0xa8u), s[0]);
    s[0] = _cfg_rd32((r4 + 0xa0u));
    s[1] = _cfg_rd32((r4 + 0xa4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[1] = _cfg_rd32((r4 + 0xa8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[18])));
    _cfg_wr32((r4 + 0xd0u), s[0]);
    s[2] = _cfg_rd32((r4 + 0xcu));
    s[5] = _cfg_rd32((r4 + 0x24u));
    s[1] = _cfg_rd32((r4 + 0x10u));
    s[3] = _cfg_rd32((r4 + 0x28u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[0] = _cfg_rd32((r4 + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[4] = _cfg_rd32((r4 + 0x2cu));
    s[3] = _cfg_rd32((r4 + 0x3cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x40u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x44u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0x18u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[19]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    _cfg_wr32((r4 + 0x100u), s[2]);
    _cfg_wr32((r4 + 0x104u), s[1]);
    _cfg_wr32((r4 + 0x108u), s[0]);
    { u32 _b = r6;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r6 = (r4) + (0x24u);
    { u32 _b = r6;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r6 = (r4) + (0x48u);
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    { u32 _b = r6;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x18u));
    r0 = (r4) + (0x54u);
    r6 = (r4) + (0x48u);
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r3 = (r5) + (0xcu);
    r2 = (r5) + (0x8u);
    r1 = (r5) + (0x4u);
    _cfg_wr32((r4 + 0xacu), s[0]);
    s[0] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0xb0u), s[0]);
    s[0] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0xb4u), s[0]);
    s[0] = _cfg_rd32((r4 + 0xacu));
    s[2] = _cfg_rd32((r4 + 0xb4u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_rd32((r4 + 0xb0u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[17])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[18])));
    _cfg_wr32((r4 + 0xd4u), s[1]);
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[5] = _cfg_rd32((r4 + 0x24u));
    s[1] = _cfg_rd32((r4 + 0x1cu));
    s[3] = _cfg_rd32((r4 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[2] = _cfg_rd32((r4 + 0x20u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[4] = _cfg_rd32((r4 + 0x2cu));
    s[3] = _cfg_rd32((r4 + 0x48u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x4cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x50u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x110u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[19]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[19]));
    _cfg_wr32((r4 + 0x10cu), s[3]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (sp) + (0x18u);
    { u32 _b = r6;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r6 = (r4) + (0x54u);
    { u32 _b = r6;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r6 = (r4) + (0x30u);
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    { u32 _b = r6;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0024f5ec(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x18u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0xb8u), s[0]);
    s[0] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0xbcu), s[0]);
    goto L_0021da10;
L_0021da10:;
    s[0] = _cfg_rd32((sp + 0x20u));
    r0 = (r4) + (0x118u);
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0xc0u), s[0]);
    s[0] = _cfg_rd32((r4 + 0xb8u));
    s[1] = _cfg_rd32((r4 + 0xbcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[1] = _cfg_rd32((r4 + 0xc0u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[18])));
    _cfg_wr32((r4 + 0xd8u), s[0]);
    s[2] = _cfg_rd32((r4 + 0x34u));
    s[3] = _cfg_rd32((r4 + 0x40u));
    s[1] = _cfg_rd32((r4 + 0x38u));
    s[4] = _cfg_rd32((r4 + 0x44u));
    s[0] = _cfg_rd32((r4 + 0x30u));
    s[5] = _cfg_rd32((r4 + 0x3cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[4] = _cfg_rd32((r4 + 0x4cu));
    s[3] = _cfg_rd32((r4 + 0x50u));
    s[5] = _cfg_rd32((r4 + 0x48u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r4 + 0x58u));
    s[4] = _cfg_rd32((r4 + 0x5cu));
    s[5] = _cfg_rd32((r4 + 0x54u));
    r4 = (r4) + (0x60u);
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[19]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[21]);
    _cfg_wr32(_b + 4u, s[22]);
    _cfg_wr32(_b + 8u, s[23]);
    }
L_0021daa8:;
    r0 = _cfg_rd32(r10);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r10, r0);
    sp = (sp) + (0x11cu);
    r0 = (r0) - (0x1u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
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

s32 Btl_StatusEffectCalc(StatusAilmentWork* work, u32 incoming_ailment, u32 luck_stat) {
    return static_cast<s32>(__h18_lift_0021c598(static_cast<u32>(reinterpret_cast<uintptr_t>(work)), incoming_ailment, luck_stat, 0u));
}

} // namespace smt4::battle
