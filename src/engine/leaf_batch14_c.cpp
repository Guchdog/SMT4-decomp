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


// DECOMP_FUNC(0x001765c4, 264)
extern "C" __attribute__((naked)) void func_001765c4() {
    asm volatile("push {r1, r2, r3, ip, lr}\nldr lr, [fp, #-0x100]\nldrb r3, [fp, #-0x101]\nand r1, lr, #0xff\nlsr r7, lr, #0x18\nadd r2, r3, r1\nadd r2, r2, #1\nasr r4, r2, #1\nlsl r2, lr, #0x10\nlsr r2, r2, #0x18\nadd ip, r1, r2\nadd ip, ip, #1\nasr r5, ip, #1\nlsl ip, lr, #8\nlsr ip, ip, #0x18\nadd r6, r2, ip\nadd r6, r6, #1\nadd lr, ip, r7\nadd lr, lr, #1\nasr r6, r6, #1\norr r8, r4, r5, lsl #8\norr r8, r8, r6, lsl #16\nasr lr, lr, #1\norr lr, r8, lr, lsl #24\nstr lr, [fp]\nldrb lr, [fp, #-1]\nadd sb, r3, r1, lsl #1\nadd sb, sb, r2\nadd r8, lr, r3, lsl #1\nadd r8, r8, r1\nadd r1, r1, r2, lsl #1\nadd r2, r2, ip, lsl #1\nadd r1, r1, ip\nadd r8, r8, #2\nadd sb, sb, #2\nasr sb, sb, #2\nasr r8, r8, #2\nadd r1, r1, #2\nadd r2, r2, r7\nadd r2, r2, #2\nasr r1, r1, #2\norr ip, r8, sb, lsl #8\norr ip, ip, r1, lsl #16\nasr r2, r2, #2\norr r2, ip, r2, lsl #24\nstr r2, [fp, #0x100]!\nldrb r2, [fp, #-1]\nadd r3, r3, lr, lsl #1\nadd r3, r3, r2\nadd r3, r3, #2\nasr r3, r3, #2\norr r3, r3, r4, lsl #8\norr r3, r3, r5, lsl #16\norr r3, r3, r6, lsl #24\nstr r3, [fp, #0x100]!\nldrb r3, [fp, #-1]\nadd r2, lr, r2, lsl #1\nadd r2, r2, r3\nadd r2, r2, #2\nasr r2, r2, #2\norr r2, r2, r8, lsl #8\norr r2, r2, sb, lsl #16\norr r1, r2, r1, lsl #24\nstr r1, [fp, #0x100]\nsub fp, fp, #0x200\npop {r1, r2, r3, ip, pc}\n");
}

// DECOMP_FUNC(0x0017cbc4, 264)
extern "C" __attribute__((naked)) void func_0017cbc4() {
    asm volatile("push {r1, r2, r3, ip, lr}\nldr lr, [fp, #-0x200]\nldrb r3, [fp, #-0x201]\nand r1, lr, #0xff\nlsr r7, lr, #0x18\nadd r2, r3, r1\nadd r2, r2, #1\nasr r4, r2, #1\nlsl r2, lr, #0x10\nlsr r2, r2, #0x18\nadd ip, r1, r2\nadd ip, ip, #1\nasr r5, ip, #1\nlsl ip, lr, #8\nlsr ip, ip, #0x18\nadd r6, r2, ip\nadd r6, r6, #1\nadd lr, ip, r7\nadd lr, lr, #1\nasr r6, r6, #1\norr r8, r4, r5, lsl #8\norr r8, r8, r6, lsl #16\nasr lr, lr, #1\norr lr, r8, lr, lsl #24\nstr lr, [fp]\nldrb lr, [fp, #-1]\nadd sb, r3, r1, lsl #1\nadd sb, sb, r2\nadd r8, lr, r3, lsl #1\nadd r8, r8, r1\nadd r1, r1, r2, lsl #1\nadd r2, r2, ip, lsl #1\nadd r1, r1, ip\nadd r8, r8, #2\nadd sb, sb, #2\nasr sb, sb, #2\nasr r8, r8, #2\nadd r1, r1, #2\nadd r2, r2, r7\nadd r2, r2, #2\nasr r1, r1, #2\norr ip, r8, sb, lsl #8\norr ip, ip, r1, lsl #16\nasr r2, r2, #2\norr r2, ip, r2, lsl #24\nstr r2, [fp, #0x200]!\nldrb r2, [fp, #-1]\nadd r3, r3, lr, lsl #1\nadd r3, r3, r2\nadd r3, r3, #2\nasr r3, r3, #2\norr r3, r3, r4, lsl #8\norr r3, r3, r5, lsl #16\norr r3, r3, r6, lsl #24\nstr r3, [fp, #0x200]!\nldrb r3, [fp, #-1]\nadd r2, lr, r2, lsl #1\nadd r2, r2, r3\nadd r2, r2, #2\nasr r2, r2, #2\norr r2, r2, r8, lsl #8\norr r2, r2, sb, lsl #16\norr r1, r2, r1, lsl #24\nstr r1, [fp, #0x200]\nsub fp, fp, #0x400\npop {r1, r2, r3, ip, pc}\n");
}

// DECOMP_FUNC(0x003e8d58, 268)
extern "C" u32 __h18_lift_003e8d58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8d58");
extern "C" u32 __h18_lift_003e8d58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (!C) { switch (r3) { case 0u: goto L_003e8d8c; case 1u: goto L_003e8d8c; case 2u: goto L_003e8d98; case 3u: goto L_003e8da4; case 4u: goto L_003e8dc4; case 5u: goto L_003e8df0; case 6u: goto L_003e8e0c; case 7u: goto L_003e8e44; default: break; } }
    return r0;
L_003e8d8c:;
    r0 = _cfg_rd32(r2);
L_003e8d90:;
    _cfg_wr32(r1, r0);
    return r0;
L_003e8d98:;
    r0 = _cfg_rd8(r2);
    _cfg_wr8(r1, r0);
    return r0;
L_003e8da4:;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { r3 = _cfg_rd32(r2); }
    if (Z) { _cfg_wr32(r1, r3); }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { r0 = _cfg_rd32((r2 + 0x4u)); }
    if (Z) { _cfg_wr32((r1 + 0x4u), r0); }
    return r0;
L_003e8dc4:;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { r3 = _cfg_rd32(r2); }
    if (Z) { _cfg_wr32(r1, r3); }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { r3 = _cfg_rd32((r2 + 0x4u)); }
    if (Z) { _cfg_wr32((r1 + 0x4u), r3); }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { r0 = _cfg_rd32((r2 + 0x8u)); }
    if (Z) { _cfg_wr32((r1 + 0x8u), r0); }
    return r0;
L_003e8df0:;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r2 = (r2) + (0x20u);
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
    r1 = (r1) + (0x20u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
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
    return r0;
L_003e8e0c:;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { r3 = _cfg_rd32(r2); }
    if (Z) { _cfg_wr32(r1, r3); }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { r3 = _cfg_rd32((r2 + 0x4u)); }
    if (Z) { _cfg_wr32((r1 + 0x4u), r3); }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { r3 = _cfg_rd32((r2 + 0x8u)); }
    if (Z) { _cfg_wr32((r1 + 0x8u), r3); }
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { r0 = _cfg_rd32((r2 + 0xcu)); }
    if (Z) { _cfg_wr32((r1 + 0xcu), r0); }
    return r0;
L_003e8e44:;
    r0 = _cfg_rd32(r2);
    r3 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_add_f(r0, r2, N, Z, C, V); }
    if (!Z) { r0 = (r0) - (r1); }
    if (Z) { _cfg_wr32(r1, r3); }
    if (!Z) { goto L_003e8d90; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002eafe4, 272)
extern "C" u32 __h18_lift_002eafe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002eafe4");
extern "C" u32 __h18_lift_002eafe4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x3du, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002eb0ec; case 1u: goto L_002eb0ec; case 2u: goto L_002eb0ec; case 3u: goto L_002eb0e4; case 4u: goto L_002eb0e4; case 5u: goto L_002eb0e4; case 6u: goto L_002eb0e4; case 7u: goto L_002eb0e4; case 8u: goto L_002eb0e4; case 9u: goto L_002eb0e4; case 10u: goto L_002eb0ec; case 11u: goto L_002eb0e4; case 12u: goto L_002eb0e4; case 13u: goto L_002eb0e4; case 14u: goto L_002eb0e4; case 15u: goto L_002eb0ec; case 16u: goto L_002eb0e4; case 17u: goto L_002eb0e4; case 18u: goto L_002eb0e4; case 19u: goto L_002eb0e4; case 20u: goto L_002eb0e4; case 21u: goto L_002eb0e4; case 22u: goto L_002eb0e4; case 23u: goto L_002eb0e4; case 24u: goto L_002eb0e4; case 25u: goto L_002eb0e4; case 26u: goto L_002eb0e4; case 27u: goto L_002eb0e4; case 28u: goto L_002eb0e4; case 29u: goto L_002eb0e4; case 30u: goto L_002eb0e4; case 31u: goto L_002eb0e4; case 32u: goto L_002eb0e4; case 33u: goto L_002eb0e4; case 34u: goto L_002eb0e4; case 35u: goto L_002eb0e4; case 36u: goto L_002eb0e4; case 37u: goto L_002eb0e4; case 38u: goto L_002eb0e4; case 39u: goto L_002eb0ec; case 40u: goto L_002eb0e4; case 41u: goto L_002eb0ec; case 42u: goto L_002eb0ec; case 43u: goto L_002eb0e4; case 44u: goto L_002eb0e4; case 45u: goto L_002eb0e4; case 46u: goto L_002eb0e4; case 47u: goto L_002eb0e4; case 48u: goto L_002eb0e4; case 49u: goto L_002eb0e4; case 50u: goto L_002eb0e4; case 51u: goto L_002eb0e4; case 52u: goto L_002eb0e4; case 53u: goto L_002eb0e4; case 54u: goto L_002eb0e4; case 55u: goto L_002eb0e4; case 56u: goto L_002eb0ec; case 57u: goto L_002eb0ec; case 58u: goto L_002eb0ec; case 59u: goto L_002eb0ec; case 60u: goto L_002eb0e4; default: break; } }
    goto L_002eb0ec;
L_002eb0e4:;
    r0 = 0x0u;
    return r0;
L_002eb0ec:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012d314, 304)
extern "C" u32 __h18_lift_0012d314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d314");
extern "C" u32 __h18_lift_0012d314(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32(r0);
    r3 = (r3) + (r2);
    r2 = (r2) - (0x1u);
    r3 = (r3) - (0x1u);
    r2 = (r3) & ~(r2);
    r3 = (r2) + (0x3cu);
    _cfg_wr32(r0, r3);
    r2 = _cfg_rd32((r1 + 0x20u));
    r2 = (r2) + ((r2 << 1u));
    r12 = (r2 << 2u);
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = (r3) + (r2);
    r2 = (r2) - (0x1u);
    r3 = (r3) - (0x1u);
    r2 = (r3) & ~(r2);
    r2 = (r2) + (r12);
    _cfg_wr32(r0, r2);
    r3 = _cfg_rd32((r1 + 0x24u));
    r2 = (r1) + (0x24u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    r3 = _cfg_rd32((r1 + 0x20u));
    if (Z) { r2 = r6; }
    r4 = (r2) + ((r3 << 2u));
    r3 = _cfg_rd32((r1 + 0x24u));
    r2 = (r1) + (0x24u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r6; }
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { r5 = (r12) - (0x1u); }
    if (Z) { goto L_0012d3f0; }
L_0012d3a4:;
    r8 = _cfg_rd32(r0);
    r3 = _cfg_rd32(r2);
    r8 = (r8) + (r12);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r8 = (r8) - (0x1u);
    if (!Z) { r3 = (r3) + (r2); }
    r8 = (r8) & ~(r5);
    if (Z) { r3 = r6; }
    r8 = (r8) + (0x80u);
    _cfg_wr32(r0, r8);
    r3 = _cfg_rd32((r3 + 0x4u));
    r8 = (r8) + (r12);
    r8 = (r8) - (0x1u);
    r8 = (r8) & ~(r5);
    r3 = (r8) + ((r3 << 2u));
    r2 = (r2) + (0x4u);
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    _cfg_wr32(r0, r3);
    if (!Z) { goto L_0012d3a4; }
L_0012d3f0:;
    r2 = _cfg_rd32((r1 + 0x18u));
    r12 = _cfg_rd32(r0);
    r3 = (r2 << 3u);
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (r3);
    _cfg_wr32(r0, r2);
    r1 = _cfg_rd32((r1 + 0x28u));
    r3 = (r1 << 3u);
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (r1);
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    r1 = (r2) & ~(r1);
    r1 = (r1) + (r3);
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014809c, 328)
extern "C" u32 __h18_lift_0014809c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014809c");
extern "C" u32 __h18_lift_0014809c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x1cu));
    r3 = 0x0u;
    r1 = r3;
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_001480cc; case 1u: goto L_001480d4; case 2u: goto L_001480dc; case 3u: goto L_001480dc; case 4u: goto L_001480dc; default: break; } }
    goto L_001480e0;
L_001480cc:;
    r1 = 0x4u;
    goto L_001480e0;
L_001480d4:;
    r1 = 0x3u;
    goto L_001480e0;
L_001480dc:;
    r1 = 0x2u;
L_001480e0:;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (C && !Z) { r1 = 0x3u; }
    r2 = 0x0u;
    r1 = (((r1 << 8u)) >= 32u ? 0u : ((r1) << (((r1 << 8u)) & 31u)));
    _cfg_wr32((r0 + 0x18u), r2);
    _cfg_wr32((r0 + 0x14u), r2);
    r2 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + ((r1 << 2u));
    r3 = (r3) + ((r1 << 6u));
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    r1 = 0x0u;
    if (!C) { switch (r2) { case 0u: goto L_00148128; case 1u: goto L_00148130; case 2u: goto L_00148138; case 3u: goto L_00148138; case 4u: goto L_00148138; default: break; } }
    goto L_0014813c;
L_00148128:;
    r1 = 0x4u;
    goto L_0014813c;
L_00148130:;
    r1 = 0x3u;
    goto L_0014813c;
L_00148138:;
    r1 = 0x2u;
L_0014813c:;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (C && !Z) { r12 = 0x3u; }
    if (!C || Z) { r12 = r1; }
    _cfg_wr32((r0 + 0xcu), r3);
    r4 = (((r12 << 8u)) >= 32u ? 0u : ((r4) << (((r12 << 8u)) & 31u)));
    _cfg_wr32((r0 + 0x8u), r3);
    r12 = _cfg_rd8((r0 + 0x4u));
    r5 = (r4) + ((r4 << 3u));
    r4 = (r5) + ((r4 << 4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r3 = (r3) + ((r4 << 4u));
    if (Z) { goto L_001481c4; }
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    r1 = 0x0u;
    if (!C) { switch (r2) { case 0u: goto L_00148190; case 1u: goto L_00148198; case 2u: goto L_001481a0; case 3u: goto L_001481a0; case 4u: goto L_001481a0; default: break; } }
    goto L_001481a4;
L_00148190:;
    r1 = 0x4u;
    goto L_001481a4;
L_00148198:;
    r1 = 0x3u;
    goto L_001481a4;
L_001481a0:;
    r1 = 0x2u;
L_001481a4:;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (C && !Z) { r2 = 0x3u; }
    if (!C || Z) { r2 = r1; }
    _cfg_wr32((r0 + 0xcu), r3);
    r2 = (((r2 << 8u)) >= 32u ? 0u : ((r2) << (((r2 << 8u)) & 31u)));
    r12 = (r2) + ((r2 << 3u));
    r2 = (r12) + ((r2 << 4u));
    r3 = (r3) + ((r2 << 4u));
L_001481c4:;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (C && !Z) { r1 = 0x3u; }
    r1 = (((r1 << 8u)) >= 32u ? 0u : ((r1) << (((r1 << 8u)) & 31u)));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r3) + ((r1 << 4u));
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015b33c, 348)
extern "C" u32 __h18_lift_0015b33c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015b33c");
extern "C" u32 __h18_lift_0015b33c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x90u));
    r2 = _cfg_rd32((r2 + (r1 << 2u)));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r0 + 0x9cu)); }
    if (!Z) { (void)_cfg_sub_f(r3, r1, N, Z, C, V); }
    if (Z) { { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; } }
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r5 = 0x1u;
    _cfg_wr32((r0 + 0x9cu), r1);
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z) { goto L_0015b394; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr8((r0 + 0xa9u), r5);
    if (Z) { goto L_0015b38c; }
    r1 = _cfg_rd32((r3 + 0x8u));
    r1 = _cfg_rd8((r1 + 0xb4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015b390; }
L_0015b38c:;
    r3 = 0x0u;
L_0015b390:;
    _cfg_wr32(r0, r3);
L_0015b394:;
    r3 = _cfg_rd32((r2 + 0x10u));
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z) { goto L_0015b3c8; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr8((r0 + 0xabu), r5);
    if (Z) { goto L_0015b3c0; }
    r1 = _cfg_rd32((r3 + 0x8u));
    r1 = _cfg_rd8((r1 + 0xb4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015b3c4; }
L_0015b3c0:;
    r3 = 0x0u;
L_0015b3c4:;
    _cfg_wr32((r0 + 0x4u), r3);
L_0015b3c8:;
    r7 = 0x0u;
    r3 = (r2) + (0x18u);
    _cfg_wr32((r0 + 0xa0u), r7);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    r4 = (r1) & ~(0xc0000000u);
    if (Z) { goto L_0015b434; }
L_0015b3e8:;
    r12 = _cfg_rd32((r0 + 0xa0u));
    _cfg_wr8((r0 + 0xaau), r5);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (Z) { goto L_0015b434; }
    r1 = _cfg_rd32(r3);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd8((r1 + 0xb4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015b428; }
    r1 = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_rd32(r3);
    r1 = (r1) + ((r12 << 2u));
    _cfg_wr32(r1, s[0]);
    r1 = _cfg_rd32((r0 + 0xa0u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0xa0u), r1);
L_0015b428:;
    r3 = (r3) + (0x4u);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (!Z) { goto L_0015b3e8; }
L_0015b434:;
    r2 = (r2) + (0x44u);
    _cfg_wr32((r0 + 0xa4u), r7);
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (Z) { goto L_0015b490; }
L_0015b448:;
    r2 = _cfg_rd32((r0 + 0xa4u));
    _cfg_wr8((r0 + 0xa8u), r5);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (Z) { goto L_0015b490; }
    r1 = _cfg_rd32(r3);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd8((r1 + 0xb4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015b484; }
    r1 = _cfg_rd32((r0 + 0x24u));
    r4 = _cfg_rd32(r3);
    _cfg_wr32((r1 + (r2 << 2u)), r4);
    r1 = _cfg_rd32((r0 + 0xa4u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0xa4u), r1);
L_0015b484:;
    r3 = (r3) + (0x4u);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z) { goto L_0015b448; }
L_0015b490:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x002b71f8, 348)
extern "C" u32 __h18_lift_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b71f8");
extern "C" u32 __h18_lift_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    { u32 _b = r2;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    s[19] = _cfg_rd32(_b + 12u);
    s[20] = _cfg_rd32(_b + 16u);
    s[21] = _cfg_rd32(_b + 20u);
    s[22] = _cfg_rd32(_b + 24u);
    s[23] = _cfg_rd32(_b + 28u);
    r2 = _b + 32u;
    }
    s[24] = _cfg_rd32(r1);
    s[25] = _cfg_rd32((r1 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[17]));
    s[2] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[18]));
    s[3] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[19]));
    s[24] = _cfg_rd32((r1 + 0x20u));
    s[4] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[16]));
    s[5] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[17]));
    s[6] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[18]));
    s[7] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[19]));
    s[25] = _cfg_rd32((r1 + 0x30u));
    s[8] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[16]));
    s[9] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[17]));
    s[10] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[18]));
    s[11] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[19]));
    s[24] = _cfg_rd32((r1 + 0x4u));
    s[12] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[16]));
    s[13] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[17]));
    s[14] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[18]));
    s[15] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[19]));
    s[25] = _cfg_rd32((r1 + 0x14u));
    { u32 _b = r2;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    s[19] = _cfg_rd32(_b + 12u);
    r2 = _b + 16u;
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[24]) * _cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[24]) * _cfg_f32(s[21])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[24]) * _cfg_f32(s[22])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[24]) * _cfg_f32(s[23])));
    s[24] = _cfg_rd32((r1 + 0x24u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[25]) * _cfg_f32(s[20])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[25]) * _cfg_f32(s[21])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[25]) * _cfg_f32(s[22])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[25]) * _cfg_f32(s[23])));
    s[25] = _cfg_rd32((r1 + 0x34u));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[24]) * _cfg_f32(s[20])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[24]) * _cfg_f32(s[21])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[24]) * _cfg_f32(s[22])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[24]) * _cfg_f32(s[23])));
    s[24] = _cfg_rd32((r1 + 0x8u));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[25]) * _cfg_f32(s[20])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[25]) * _cfg_f32(s[21])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[25]) * _cfg_f32(s[22])));
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[25]) * _cfg_f32(s[23])));
    s[25] = _cfg_rd32((r1 + 0x18u));
    { u32 _b = r2;
    s[20] = _cfg_rd32(_b + 0u);
    s[21] = _cfg_rd32(_b + 4u);
    s[22] = _cfg_rd32(_b + 8u);
    s[23] = _cfg_rd32(_b + 12u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[24]) * _cfg_f32(s[16])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[24]) * _cfg_f32(s[17])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[24]) * _cfg_f32(s[18])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[24]) * _cfg_f32(s[19])));
    s[24] = _cfg_rd32((r1 + 0x28u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[25]) * _cfg_f32(s[16])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[25]) * _cfg_f32(s[17])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[25]) * _cfg_f32(s[18])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[25]) * _cfg_f32(s[19])));
    s[25] = _cfg_rd32((r1 + 0x38u));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[24]) * _cfg_f32(s[16])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[24]) * _cfg_f32(s[17])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[24]) * _cfg_f32(s[18])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[24]) * _cfg_f32(s[19])));
    s[24] = _cfg_rd32((r1 + 0xcu));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[25]) * _cfg_f32(s[16])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[25]) * _cfg_f32(s[17])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[25]) * _cfg_f32(s[18])));
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[25]) * _cfg_f32(s[19])));
    s[25] = _cfg_rd32((r1 + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[24]) * _cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[24]) * _cfg_f32(s[21])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[24]) * _cfg_f32(s[22])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[24]) * _cfg_f32(s[23])));
    s[24] = _cfg_rd32((r1 + 0x2cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[25]) * _cfg_f32(s[20])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[25]) * _cfg_f32(s[21])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[25]) * _cfg_f32(s[22])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[25]) * _cfg_f32(s[23])));
    s[25] = _cfg_rd32((r1 + 0x3cu));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[24]) * _cfg_f32(s[20])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[24]) * _cfg_f32(s[21])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[24]) * _cfg_f32(s[22])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[24]) * _cfg_f32(s[23])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[25]) * _cfg_f32(s[20])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[25]) * _cfg_f32(s[21])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[25]) * _cfg_f32(s[22])));
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[25]) * _cfg_f32(s[23])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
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
    _cfg_wr32(_b + 48u, s[12]);
    _cfg_wr32(_b + 52u, s[13]);
    _cfg_wr32(_b + 56u, s[14]);
    _cfg_wr32(_b + 60u, s[15]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014dbf0, 372)
extern "C" u32 __h18_lift_0014dbf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014dbf0");
extern "C" u32 __h18_lift_0014dbf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    r3 = 0xcu;
    (void)_cfg_sub_f(r3, 0xcu, N, Z, C, V);
    if (!Z) { goto L_0014dcb0; }
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    s[12] = _cfg_rd32(_b + 8u);
    s[13] = _cfg_rd32(_b + 12u);
    s[14] = _cfg_rd32(_b + 16u);
    s[15] = _cfg_rd32(_b + 20u);
    r2 = _b + 24u;
    }
    s[16] = _cfg_rd32(r1);
    s[17] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[16]));
    s[16] = _cfg_rd32((r1 + 0x18u));
    s[3] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[17]));
    s[4] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[17]));
    s[5] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[17]));
    s[17] = _cfg_rd32((r1 + 0x4u));
    s[6] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[16]));
    s[7] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[16]));
    s[8] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[16]));
    s[16] = _cfg_rd32((r1 + 0x10u));
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    s[12] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[13]) * _cfg_f32(s[17])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[14]) * _cfg_f32(s[17])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[15]) * _cfg_f32(s[17])));
    s[17] = _cfg_rd32((r1 + 0x1cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[13]) * _cfg_f32(s[16])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[14]) * _cfg_f32(s[16])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[15]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32((r1 + 0x8u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[13]) * _cfg_f32(s[17])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[14]) * _cfg_f32(s[17])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[15]) * _cfg_f32(s[17])));
    s[17] = _cfg_rd32((r1 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[10]) * _cfg_f32(s[16])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[11]) * _cfg_f32(s[16])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[12]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32((r1 + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[10]) * _cfg_f32(s[17])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[11]) * _cfg_f32(s[17])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[12]) * _cfg_f32(s[17])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[10]) * _cfg_f32(s[16])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[11]) * _cfg_f32(s[16])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[12]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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
    }
    return r0;
L_0014dcb0:;
    sp -= 48u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    { u32 _b = r2;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    s[11] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    s[20] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[21] = _cfg_rd32(_b + 0u);
    s[22] = _cfg_rd32(_b + 4u);
    s[23] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    { u32 _b = r2;
    s[15] = _cfg_rd32(_b + 0u);
    s[16] = _cfg_rd32(_b + 4u);
    s[17] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[24] = _cfg_rd32(_b + 0u);
    s[25] = _cfg_rd32(_b + 4u);
    s[26] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[18]));
    s[1] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[18]));
    s[3] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[21]));
    s[4] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[21]));
    s[5] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[21]));
    s[6] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[24]));
    s[7] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[24]));
    s[8] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[24]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[12]) * _cfg_f32(s[19])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[13]) * _cfg_f32(s[19])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[14]) * _cfg_f32(s[19])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[12]) * _cfg_f32(s[22])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[13]) * _cfg_f32(s[22])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[14]) * _cfg_f32(s[22])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[12]) * _cfg_f32(s[25])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[13]) * _cfg_f32(s[25])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[14]) * _cfg_f32(s[25])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[15]) * _cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[16]) * _cfg_f32(s[20])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[17]) * _cfg_f32(s[20])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[15]) * _cfg_f32(s[23])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[16]) * _cfg_f32(s[23])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[17]) * _cfg_f32(s[23])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[15]) * _cfg_f32(s[26])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[16]) * _cfg_f32(s[26])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[17]) * _cfg_f32(s[26])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    sp += 48u;
    r1 = (r0) + (r3);
    r2 = (r1) + (r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[6]);
    _cfg_wr32(_b + 4u, s[7]);
    _cfg_wr32(_b + 8u, s[8]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022651c, 372)
extern "C" u32 __h18_lift_0022651c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022651c");
extern "C" u32 __h18_lift_0022651c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    r3 = 0x10u;
    (void)_cfg_sub_f(r3, 0xcu, N, Z, C, V);
    if (!Z) { goto L_002265dc; }
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    s[12] = _cfg_rd32(_b + 8u);
    s[13] = _cfg_rd32(_b + 12u);
    s[14] = _cfg_rd32(_b + 16u);
    s[15] = _cfg_rd32(_b + 20u);
    r2 = _b + 24u;
    }
    s[16] = _cfg_rd32(r1);
    s[17] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[16]));
    s[16] = _cfg_rd32((r1 + 0x18u));
    s[3] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[17]));
    s[4] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[17]));
    s[5] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[17]));
    s[17] = _cfg_rd32((r1 + 0x4u));
    s[6] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[16]));
    s[7] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[16]));
    s[8] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[16]));
    s[16] = _cfg_rd32((r1 + 0x10u));
    { u32 _b = r2;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    s[12] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[13]) * _cfg_f32(s[17])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[14]) * _cfg_f32(s[17])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[15]) * _cfg_f32(s[17])));
    s[17] = _cfg_rd32((r1 + 0x1cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[13]) * _cfg_f32(s[16])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[14]) * _cfg_f32(s[16])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[15]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32((r1 + 0x8u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[13]) * _cfg_f32(s[17])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[14]) * _cfg_f32(s[17])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[15]) * _cfg_f32(s[17])));
    s[17] = _cfg_rd32((r1 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[10]) * _cfg_f32(s[16])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[11]) * _cfg_f32(s[16])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[12]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32((r1 + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[10]) * _cfg_f32(s[17])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[11]) * _cfg_f32(s[17])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[12]) * _cfg_f32(s[17])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[10]) * _cfg_f32(s[16])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[11]) * _cfg_f32(s[16])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[12]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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
    }
    return r0;
L_002265dc:;
    sp -= 48u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    { u32 _b = r2;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    s[11] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    s[20] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[21] = _cfg_rd32(_b + 0u);
    s[22] = _cfg_rd32(_b + 4u);
    s[23] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (r3);
    r2 = (r2) + (r3);
    { u32 _b = r2;
    s[15] = _cfg_rd32(_b + 0u);
    s[16] = _cfg_rd32(_b + 4u);
    s[17] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    s[24] = _cfg_rd32(_b + 0u);
    s[25] = _cfg_rd32(_b + 4u);
    s[26] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[18]));
    s[1] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[18]));
    s[3] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[21]));
    s[4] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[21]));
    s[5] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[21]));
    s[6] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[24]));
    s[7] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[24]));
    s[8] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[24]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[12]) * _cfg_f32(s[19])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[13]) * _cfg_f32(s[19])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[14]) * _cfg_f32(s[19])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[12]) * _cfg_f32(s[22])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[13]) * _cfg_f32(s[22])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[14]) * _cfg_f32(s[22])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[12]) * _cfg_f32(s[25])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[13]) * _cfg_f32(s[25])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[14]) * _cfg_f32(s[25])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[15]) * _cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[16]) * _cfg_f32(s[20])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[17]) * _cfg_f32(s[20])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[15]) * _cfg_f32(s[23])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[16]) * _cfg_f32(s[23])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[17]) * _cfg_f32(s[23])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[15]) * _cfg_f32(s[26])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[16]) * _cfg_f32(s[26])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[17]) * _cfg_f32(s[26])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    sp += 48u;
    r1 = (r0) + (r3);
    r2 = (r1) + (r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[6]);
    _cfg_wr32(_b + 4u, s[7]);
    _cfg_wr32(_b + 8u, s[8]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a65a8, 372)
extern "C" __attribute__((naked)) void engine_func_002a65a8() {
    asm volatile("push {r4, r5, r6, r7, r8, sb}\nmov r7, #0\nldr r2, [r0]\nldr r3, [r2, #0x20]!\ncmp r3, #0\naddne r2, r2, r3\nldr r3, [r0]\nldr r0, [r0]\nmoveq r2, r7\ncmp r2, #0\nldr r3, [r3, #0x1c]\naddne r2, r2, #0x1c\nadd r6, r2, r3, lsl #4\nldr r2, [r0, #0x20]!\ncmp r2, #0\naddne r0, r0, r2\nmoveq r0, r7\ncmp r0, #0\naddne r5, r0, #0x1c\nmoveq r5, #0\ncmp r5, r6\nmovne r8, #0x10000001\nbeq .L_002a65a8_002a6714\n.L_002a65a8_002a6604:\nldr r2, [r5, #0xc]\nadd r0, r5, #0xc\ncmp r2, #0\naddne r0, r0, r2\nmoveq r0, r7\nadd r2, r0, #0xc8\nldr r3, [r0, #0xc8]\nldr r0, [r0, #0xc4]\ncmp r3, #0\naddne r2, r2, r3\nmoveq r2, r7\nadd r4, r2, r0, lsl #2\nldr r2, [r5, #0xc]\nadd r0, r5, #0xc\ncmp r2, #0\naddne r0, r0, r2\nmoveq r0, r7\nldr r2, [r0, #0xc8]!\ncmp r2, #0\naddne ip, r2, r0\nmoveq ip, r7\ncmp ip, r4\nbeq .L_002a65a8_002a6708\n.L_002a65a8_002a6660:\nldr r0, [ip]\ncmp r0, #0\naddne r0, r0, ip\nmoveq r0, r7\ncmp r0, #0\nbeq .L_002a65a8_002a6684\nldr r2, [r0]\nbics r2, r8, r2\nmovne r0, #0\n.L_002a65a8_002a6684:\ncmp r0, #0\nbeq .L_002a65a8_002a66fc\nadd r2, r0, #0x3c\nmov r3, r2\nldr r2, [r0, #0x3c]\ncmp r2, #0\naddne r2, r2, r3\nldr r3, [r0, #0x38]\nmoveq r2, r7\nadd r3, r2, r3, lsl #2\nldr r2, [r0, #0x3c]!\ncmp r2, #0\naddne r2, r2, r0\nmoveq r2, r7\ncmp r2, r3\nbeq .L_002a65a8_002a66fc\n.L_002a65a8_002a66c4:\nldr r0, [r2]\ncmp r0, #0\naddne r0, r0, r2\nmoveq r0, r7\ncmp r0, #0\nbeq .L_002a65a8_002a66e8\nldr sb, [r0]\ntst sb, #0x40000000\nmoveq r0, #0\n.L_002a65a8_002a66e8:\ncmp r0, #0\nadd r2, r2, #4\nstrne r1, [r0, #0x10]\ncmp r2, r3\nbne .L_002a65a8_002a66c4\n.L_002a65a8_002a66fc:\nadd ip, ip, #4\ncmp ip, r4\nbne .L_002a65a8_002a6660\n.L_002a65a8_002a6708:\nadd r5, r5, #0x10\ncmp r5, r6\nbne .L_002a65a8_002a6604\n.L_002a65a8_002a6714:\npop {r4, r5, r6, r7, r8, sb}\nbx lr\n");
}

// DECOMP_FUNC(0x0015a48c, 404)
extern "C" u32 __h18_lift_0015a48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a48c");
extern "C" u32 __h18_lift_0015a48c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x55555555u;
    r1 = 0x33333333u;
    r2 = (r2) & ((r0 >> 1u));
    r0 = (r0) - (r2);
    r2 = (r0) & (r1);
    r0 = (r1) & ((r0 >> 2u));
    r1 = 0xf0f0f0fu;
    r0 = (r0) + (r2);
    r0 = (r0) + ((r0 >> 4u));
    r0 = (r0) & (r1);
    r0 = (r0) + ((r0 >> 8u));
    r0 = (r0) + ((r0 >> 16u));
    r0 = (r0) & (0x3fu);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a1b98, 432)
extern "C" u32 __h18_lift_002a1b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1b98");
extern "C" u32 __h18_lift_002a1b98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    r1 = _b + 12u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    r1 = _b + 12u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    r1 = _b + 24u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x18u), s[4]);
    _cfg_wr32((r0 + 0x14u), s[5]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    r1 = _b + 24u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32((r0 + 0x20u), s[3]);
    _cfg_wr32((r0 + 0x1cu), s[4]);
    _cfg_wr32((r0 + 0x18u), s[5]);
    return r0;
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
    r1 = _b + 36u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x18u), s[4]);
    _cfg_wr32((r0 + 0x14u), s[5]);
    _cfg_wr32((r0 + 0x2cu), s[6]);
    _cfg_wr32((r0 + 0x28u), s[7]);
    _cfg_wr32((r0 + 0x24u), s[8]);
    return r0;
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
    r1 = _b + 36u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32((r0 + 0x20u), s[3]);
    _cfg_wr32((r0 + 0x1cu), s[4]);
    _cfg_wr32((r0 + 0x18u), s[5]);
    _cfg_wr32((r0 + 0x30u), s[6]);
    _cfg_wr32((r0 + 0x2cu), s[7]);
    _cfg_wr32((r0 + 0x28u), s[8]);
    return r0;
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
    r1 = _b + 48u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x30u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x18u), s[4]);
    _cfg_wr32((r0 + 0x14u), s[5]);
    _cfg_wr32((r0 + 0x2cu), s[6]);
    _cfg_wr32((r0 + 0x28u), s[7]);
    _cfg_wr32((r0 + 0x24u), s[8]);
    _cfg_wr32((r0 + 0x3cu), s[9]);
    _cfg_wr32((r0 + 0x38u), s[10]);
    _cfg_wr32((r0 + 0x34u), s[11]);
    return r0;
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
    r1 = _b + 48u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x34u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32((r0 + 0x20u), s[3]);
    _cfg_wr32((r0 + 0x1cu), s[4]);
    _cfg_wr32((r0 + 0x18u), s[5]);
    _cfg_wr32((r0 + 0x30u), s[6]);
    _cfg_wr32((r0 + 0x2cu), s[7]);
    _cfg_wr32((r0 + 0x28u), s[8]);
    _cfg_wr32((r0 + 0x40u), s[9]);
    _cfg_wr32((r0 + 0x3cu), s[10]);
    _cfg_wr32((r0 + 0x38u), s[11]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a1d48, 432)
extern "C" u32 __h18_lift_002a1d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1d48");
extern "C" u32 __h18_lift_002a1d48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    r1 = _b + 8u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    r1 = _b + 8u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x1cu), s[2]);
    _cfg_wr32((r0 + 0x18u), s[3]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x20u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    r1 = _b + 24u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x1cu), s[2]);
    _cfg_wr32((r0 + 0x18u), s[3]);
    _cfg_wr32((r0 + 0x2cu), s[4]);
    _cfg_wr32((r0 + 0x28u), s[5]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    r1 = _b + 24u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x20u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x30u), s[4]);
    _cfg_wr32((r0 + 0x2cu), s[5]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    r1 = _b + 32u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x30u), r3);
    _cfg_wr32((r0 + 0x34u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr32((r0 + 0x1cu), s[2]);
    _cfg_wr32((r0 + 0x18u), s[3]);
    _cfg_wr32((r0 + 0x2cu), s[4]);
    _cfg_wr32((r0 + 0x28u), s[5]);
    _cfg_wr32((r0 + 0x3cu), s[6]);
    _cfg_wr32((r0 + 0x38u), s[7]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    r1 = _b + 32u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x34u), r3);
    _cfg_wr32((r0 + 0x38u), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x20u), s[2]);
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x30u), s[4]);
    _cfg_wr32((r0 + 0x2cu), s[5]);
    _cfg_wr32((r0 + 0x40u), s[6]);
    _cfg_wr32((r0 + 0x3cu), s[7]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a1ef8, 432)
extern "C" u32 __h18_lift_002a1ef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1ef8");
extern "C" u32 __h18_lift_002a1ef8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = _cfg_rd32(r1);
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    return r0;
    s[0] = _cfg_rd32(r1);
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    r1 = _b + 8u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[1]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    r1 = _b + 8u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x1cu), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x20u), s[1]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    r1 = _b + 12u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[1]);
    _cfg_wr32((r0 + 0x2cu), s[2]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    r1 = _b + 12u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x1cu), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x2cu), r3);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x20u), s[1]);
    _cfg_wr32((r0 + 0x30u), s[2]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x30u), r3);
    _cfg_wr32((r0 + 0x34u), r3);
    _cfg_wr32((r0 + 0x38u), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[1]);
    _cfg_wr32((r0 + 0x2cu), s[2]);
    _cfg_wr32((r0 + 0x3cu), s[3]);
    return r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    r1 = _b + 16u;
    }
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x1cu), r3);
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x2cu), r3);
    _cfg_wr32((r0 + 0x34u), r3);
    _cfg_wr32((r0 + 0x38u), r3);
    _cfg_wr32((r0 + 0x3cu), r3);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[1]);
    _cfg_wr32((r0 + 0x2cu), s[2]);
    _cfg_wr32((r0 + 0x3cu), s[3]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b1fc0, 444)
extern "C" u32 __h18_lift_002b1fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1fc0");
extern "C" u32 __h18_lift_002b1fc0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8((r0 + 0x87u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b2020; }
    r1 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b2020; }
    r2 = _cfg_rd16s((r0 + 0x5cu));
    r3 = _cfg_rd16s((r0 + 0x5eu));
    r2 = (r2) + ((r2 << 1u));
    r1 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd16((r1 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b2124; }
    r3 = _cfg_rd8((r1 + 0xau));
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r3 = _cfg_rd8s((r0 + 0x60u));
    if (Z) { goto L_002b2028; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { r1 = _cfg_rd32(r1); }
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr16((r0 + 0x5eu), r2);
L_002b2020:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_002b2028:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32(r1); }
    if (Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    r3 = _cfg_rd8((r0 + 0x84u));
    r4 = 0x1u;
    _cfg_wr32((r0 + 0x20u), r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x78u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002b2118; }
    r3 = _cfg_rd16s((r0 + 0x7eu));
    r12 = 0xcu;
    r5 = ((r3 << 3u)) - (r3);
    r12 = (r12) + ((r5 << 2u));
    r12 = _cfg_rd32((r1 + r12));
    (void)_cfg_add_f(r12, 0x1u, N, Z, C, V);
    if (Z) { goto L_002b2118; }
    r3 = (r3) + (0x1u);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x7eu), r3);
    r12 = ((r3 << 3u)) - (r3);
    r12 = (r1) + ((r12 << 2u));
    r3 = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_add_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r3, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002b2118; }
    (void)_cfg_add_f(r3, 0x2u, N, Z, C, V);
    if (Z) { goto L_002b20d0; }
    r1 = _cfg_rd8s((r12 + 0x10u));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x5cu), r3);
    _cfg_wr16((r0 + 0x5eu), r2);
    _cfg_wr8((r0 + 0x60u), r1);
    _cfg_wr8((r0 + 0x8au), r2);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r3 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r2) + ((r2 << 1u));
    r1 = (r3) + ((r1 << 2u));
    if (Z) { goto L_002b2108; }
L_002b20c8:;
    r1 = _cfg_rd32((r1 + 0x4u));
    goto L_002b210c;
L_002b20d0:;
    _cfg_wr16((r0 + 0x7eu), r2);
    r3 = _cfg_rd32((r1 + 0xcu));
    r1 = _cfg_rd8s((r1 + 0x10u));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x5cu), r3);
    _cfg_wr16((r0 + 0x5eu), r2);
    _cfg_wr8((r0 + 0x60u), r1);
    _cfg_wr8((r0 + 0x8au), r2);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r3 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r2) + ((r2 << 1u));
    r1 = (r3) + ((r1 << 2u));
    if (!Z) { goto L_002b20c8; }
L_002b2108:;
    r1 = _cfg_rd32(r1);
L_002b210c:;
    _cfg_wr32((r0 + 0x20u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_002b2118:;
    _cfg_wr8((r0 + 0x87u), r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_002b2124:;
    r12 = _cfg_rd8((r0 + 0x60u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b2148; }
    s[0] = r2;
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    goto L_002b2160;
L_002b2148:;
    s[0] = r2;
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
L_002b2160:;
    s[1] = _cfg_rd32((r0 + 0x20u));
    r1 = (r3) + (0x1u);
    _cfg_wr16((r0 + 0x5eu), r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x20u), s[0]);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b1dfc, 452)
extern "C" u32 __h18_lift_002b1dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1dfc");
extern "C" u32 __h18_lift_002b1dfc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8((r0 + 0x88u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b1fb8; }
    r1 = _cfg_rd32((r0 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b1fb8; }
    r2 = _cfg_rd16s((r0 + 0x68u));
    r3 = _cfg_rd16s((r0 + 0x6au));
    r2 = (r2) + ((r2 << 1u));
    r1 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd16((r1 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b1f5c; }
    r3 = _cfg_rd8((r1 + 0xau));
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r3 = _cfg_rd8s((r0 + 0x6cu));
    if (Z) { goto L_002b1e60; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { r1 = _cfg_rd32(r1); }
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr16((r0 + 0x6au), r2);
    goto L_002b1fac;
L_002b1e60:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32(r1); }
    if (Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    r3 = _cfg_rd8((r0 + 0x84u));
    r4 = 0x1u;
    _cfg_wr32((r0 + 0x24u), r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x78u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002b1f08; }
    r3 = _cfg_rd16s((r0 + 0x80u));
    r12 = 0x14u;
    r5 = ((r3 << 3u)) - (r3);
    r12 = (r12) + ((r5 << 2u));
    r12 = _cfg_rd32((r1 + r12));
    (void)_cfg_add_f(r12, 0x1u, N, Z, C, V);
    if (Z) { goto L_002b1f08; }
    r3 = (r3) + (0x1u);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x80u), r3);
    r12 = ((r3 << 3u)) - (r3);
    r12 = (r1) + ((r12 << 2u));
    r3 = _cfg_rd32((r12 + 0x14u));
    (void)_cfg_add_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r3, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002b1f08; }
    (void)_cfg_add_f(r3, 0x2u, N, Z, C, V);
    if (Z) { goto L_002b1f10; }
    r1 = _cfg_rd8s((r12 + 0x18u));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x68u), r3);
    _cfg_wr16((r0 + 0x6au), r2);
    _cfg_wr8((r0 + 0x6cu), r1);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr8((r0 + 0x8au), r2);
    r2 = _cfg_rd32((r0 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r3) + ((r3 << 1u));
    r1 = (r2) + ((r1 << 2u));
    if (Z) { goto L_002b1f48; }
L_002b1f00:;
    r1 = _cfg_rd32((r1 + 0x4u));
    goto L_002b1f4c;
L_002b1f08:;
    _cfg_wr8((r0 + 0x88u), r4);
    goto L_002b1fac;
L_002b1f10:;
    _cfg_wr16((r0 + 0x80u), r2);
    r3 = _cfg_rd32((r1 + 0x14u));
    r1 = _cfg_rd8s((r1 + 0x18u));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16((r0 + 0x68u), r3);
    _cfg_wr16((r0 + 0x6au), r2);
    _cfg_wr8((r0 + 0x6cu), r1);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr8((r0 + 0x8au), r2);
    r2 = _cfg_rd32((r0 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r3) + ((r3 << 1u));
    r1 = (r2) + ((r1 << 2u));
    if (!Z) { goto L_002b1f00; }
L_002b1f48:;
    r1 = _cfg_rd32(r1);
L_002b1f4c:;
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    goto L_002b1fac;
L_002b1f5c:;
    r12 = _cfg_rd8((r0 + 0x6cu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b1f80; }
    s[0] = r2;
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    goto L_002b1f98;
L_002b1f80:;
    s[0] = r2;
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
L_002b1f98:;
    s[1] = _cfg_rd32((r0 + 0x24u));
    r1 = (r3) + (0x1u);
    _cfg_wr16((r0 + 0x6au), r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x24u), s[0]);
L_002b1fac:;
    r1 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
L_002b1fb8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00259b70, 508)
extern "C" u32 __h18_lift_00259b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259b70");
extern "C" u32 __h18_lift_00259b70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = _cfg_rd32(r1);
    s[5] = _cfg_rd32(r2);
    s[4] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r2 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[3] = _cfg_rd32((r2 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32(r1);
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[4] = _cfg_rd32((r2 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[2] = _cfg_rd32((r2 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32(r1);
    s[5] = _cfg_rd32((r2 + 0x8u));
    s[4] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_rd32((r2 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[3] = _cfg_rd32((r2 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x10u));
    s[5] = _cfg_rd32(r2);
    s[3] = _cfg_rd32((r1 + 0x14u));
    s[4] = _cfg_rd32((r2 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x18u));
    s[2] = _cfg_rd32((r2 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x10u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x10u));
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[4] = _cfg_rd32((r1 + 0x14u));
    s[3] = _cfg_rd32((r2 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[2] = _cfg_rd32((r1 + 0x18u));
    s[1] = _cfg_rd32((r2 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x14u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x10u));
    s[5] = _cfg_rd32((r2 + 0x8u));
    s[4] = _cfg_rd32((r1 + 0x14u));
    s[3] = _cfg_rd32((r2 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x18u));
    s[2] = _cfg_rd32((r2 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x18u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x20u));
    s[5] = _cfg_rd32(r2);
    s[3] = _cfg_rd32((r1 + 0x24u));
    s[4] = _cfg_rd32((r2 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x28u));
    s[2] = _cfg_rd32((r2 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x20u));
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[3] = _cfg_rd32((r1 + 0x24u));
    s[4] = _cfg_rd32((r2 + 0x14u));
    s[1] = _cfg_rd32((r1 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[2] = _cfg_rd32((r2 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x20u));
    s[5] = _cfg_rd32((r2 + 0x8u));
    s[3] = _cfg_rd32((r1 + 0x24u));
    s[4] = _cfg_rd32((r2 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r1 + 0x28u));
    s[2] = _cfg_rd32((r2 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x28u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x34u));
    s[6] = _cfg_rd32((r2 + 0x10u));
    s[2] = _cfg_rd32((r1 + 0x38u));
    s[3] = _cfg_rd32((r2 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[1] = _cfg_rd32((r2 + 0x30u));
    s[4] = _cfg_rd32((r1 + 0x30u));
    s[5] = _cfg_rd32(r2);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[5])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x34u));
    s[6] = _cfg_rd32((r2 + 0x14u));
    s[2] = _cfg_rd32((r1 + 0x38u));
    s[3] = _cfg_rd32((r2 + 0x24u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[0] = _cfg_rd32((r2 + 0x34u));
    s[4] = _cfg_rd32((r1 + 0x30u));
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[5])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x34u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x34u));
    s[5] = _cfg_rd32((r2 + 0x18u));
    s[2] = _cfg_rd32((r1 + 0x38u));
    s[4] = _cfg_rd32((r1 + 0x30u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r2 + 0x28u));
    s[0] = _cfg_rd32((r2 + 0x38u));
    s[6] = _cfg_rd32((r2 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[6])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x38u), s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a671c, 512)
extern "C" __attribute__((naked)) void engine_func_002a671c() {
    asm volatile("push {r4, r5, r6, r7, r8, sb, sl, fp, lr}\nmov r6, #0\nldr r2, [r0]\nldr r3, [r2, #0x20]!\ncmp r3, #0\naddne r2, r2, r3\nldr r3, [r0]\nldr r0, [r0]\nmoveq r2, r6\ncmp r2, #0\nldr r3, [r3, #0x1c]\naddne r2, r2, #0x1c\nadd lr, r2, r3, lsl #4\nldr r2, [r0, #0x20]!\ncmp r2, #0\naddne r0, r0, r2\nmoveq r0, r6\ncmp r0, #0\naddne r0, r0, #0x1c\ncmp r0, lr\nbeq .L_002a671c_002a6918\n.L_002a671c_002a6770:\nmov fp, r0\nldr r2, [r0, #0xc]!\ncmp r2, #0\naddne r0, r0, r2\nmoveq r0, r6\nadd r2, r0, #0xc8\nldr r3, [r0, #0xc8]\nldr r0, [r0, #0xc4]\ncmp r3, #0\naddne r2, r2, r3\nmoveq r2, r6\nadd sb, r2, r0, lsl #2\nldr r2, [fp, #0xc]\nadd r0, fp, #0xc\ncmp r2, #0\naddne r0, r0, r2\nmoveq r0, r6\nldr r2, [r0, #0xc8]!\ncmp r2, #0\naddne r7, r2, r0\nmoveq r7, r6\ncmp r7, sb\nbeq .L_002a671c_002a690c\n.L_002a671c_002a67cc:\nldr r0, [r7]\ncmp r0, #0\naddne r0, r0, r7\nmoveq r0, r6\nadd r2, r0, #0x30\nldr r3, [r0, #0x30]\nldr r0, [r0, #0x2c]\ncmp r3, #0\naddne r2, r2, r3\nmoveq r2, r6\nadd r8, r2, r0, lsl #2\nldr r0, [r7]\ncmp r0, #0\naddne r0, r0, r7\nmoveq r0, r6\nldr r2, [r0, #0x30]!\ncmp r2, #0\naddne r4, r2, r0\nmoveq r4, r6\ncmp r4, r8\nbeq .L_002a671c_002a6900\n.L_002a671c_002a6820:\nldr r0, [r4]\ncmp r0, #0\naddne r0, r0, r4\nmoveq r0, r6\nadd r2, r0, #0x10\nldr r3, [r0, #0x10]\nldr r0, [r0, #0xc]\ncmp r3, #0\naddne r2, r2, r3\nmoveq r2, r6\nadd r5, r2, r0, lsl #2\nldr r0, [r4]\ncmp r0, #0\naddne r0, r0, r4\nmoveq r0, r6\nldr r2, [r0, #0x10]!\ncmp r2, #0\naddne r3, r2, r0\nmoveq r3, r6\ncmp r3, r5\nbeq .L_002a671c_002a68f4\n.L_002a671c_002a6874:\nldr r0, [r3]\ncmp r0, #0\naddne r0, r0, r3\nmoveq r0, r6\nadd r2, r0, #4\nldr ip, [r0, #4]\nldr r0, [r0]\ncmp ip, #0\naddne r2, r2, ip\nmoveq r2, r6\nadd ip, r2, r0, lsl #2\nldr r0, [r3]\ncmp r0, #0\naddne r0, r0, r3\nmoveq r0, r6\nldr r2, [r0, #4]!\ncmp r2, #0\naddne r0, r0, r2\nmoveq r0, r6\ncmp r0, ip\nbeq .L_002a671c_002a68e8\n.L_002a671c_002a68c8:\nldr r2, [r0]\ncmp r2, #0\naddne r2, r2, r0\nmoveq r2, r6\nadd r0, r0, #4\ncmp r0, ip\nstr r1, [r2, #0x14]\nbne .L_002a671c_002a68c8\n.L_002a671c_002a68e8:\nadd r3, r3, #4\ncmp r3, r5\nbne .L_002a671c_002a6874\n.L_002a671c_002a68f4:\nadd r4, r4, #4\ncmp r4, r8\nbne .L_002a671c_002a6820\n.L_002a671c_002a6900:\nadd r7, r7, #4\ncmp r7, sb\nbne .L_002a671c_002a67cc\n.L_002a671c_002a690c:\nadd r0, fp, #0x10\ncmp r0, lr\nbne .L_002a671c_002a6770\n.L_002a671c_002a6918:\npop {r4, r5, r6, r7, r8, sb, sl, fp, pc}\n");
}

// DECOMP_FUNC(0x0016f5bc, 568)
extern "C" __attribute__((naked)) void func_0016f5bc() {
    asm volatile("push {r0, r1, r2, r3, sl, ip, lr}\nsub sp, sp, #4\nldr r6, [fp, #-0x400]\nldrb r5, [fp, #-1]\nldrb r4, [fp, #-0x401]\nand r3, r6, #0xff\nlsl r2, r6, #0x10\nlsr ip, r2, #0x18\nadd r2, r4, ip\nadd r1, r5, r3\nadd r2, r2, r3, lsl #1\nlsl lr, r6, #8\nlsr lr, lr, #0x18\nadd r3, r3, lr\nadd r3, r3, ip, lsl #1\nlsr r6, r6, #0x18\nadd r1, r1, r4, lsl #1\nadd r1, r1, #2\nadd ip, ip, r6\nadd r2, r2, #2\nasr r2, r2, #2\nadd ip, ip, lr, lsl #1\nasr r1, r1, #2\nadd r3, r3, #2\nasr r3, r3, #2\norr r8, r1, r2, lsl #8\nadd ip, ip, #2\nasr ip, ip, #2\norr r8, r8, r3, lsl #16\norr r8, r8, ip, lsl #24\nstr r8, [sp]\nstr r8, [fp]\nsub r7, fp, #0x400\nldr r7, [r7, #4]\norr r0, r3, ip, lsl #8\nand r8, r7, #0xff\nlsl sb, r7, #0x10\nlsr sb, sb, #0x18\nadd lr, lr, r8\nadd lr, lr, r6, lsl #1\nlsl sl, r7, #8\nlsr sl, sl, #0x18\nadd r6, r6, sb\nadd r6, r6, r8, lsl #1\nadd r8, r8, sl\nadd r7, sb, r7, lsr #24\nadd lr, lr, #2\nasr lr, lr, #2\nadd r7, r7, sl, lsl #1\nadd r8, r8, sb, lsl #1\nadd r6, r6, #2\nasr r6, r6, #2\nadd r8, r8, #2\nasr r8, r8, #2\norr sb, lr, r6, lsl #8\nadd r7, r7, #2\nasr r7, r7, #2\norr sb, sb, r8, lsl #16\norr r7, sb, r7, lsl #24\nstr r7, [fp, #4]\nldrb r7, [fp, #0x3ff]\norr sl, ip, lr, lsl #8\norr sl, sl, r6, lsl #16\nadd r4, r7, r4\nadd r4, r4, r5, lsl #1\nadd r4, r4, #2\nasr r4, r4, #2\norr sb, r4, r1, lsl #8\norr sb, sb, r2, lsl #16\norr r8, sl, r8, lsl #24\nstr r8, [fp, #0x404]\norr sb, sb, r3, lsl #24\nstr sb, [fp, #0x400]!\nldrb r8, [fp, #0x3ff]\norr r0, r0, lr, lsl #16\norr r6, r0, r6, lsl #24\nadd r5, r8, r5\nadd r5, r5, r7, lsl #1\nadd r5, r5, #2\nasr r5, r5, #2\norr sl, r5, r4, lsl #8\norr sl, sl, r1, lsl #16\norr sl, sl, r2, lsl #24\nstr r6, [fp, #0x404]\nstr sl, [fp, #0x400]!\nldrb r6, [fp, #0x3ff]\norr r2, r2, r3, lsl #8\norr r2, r2, ip, lsl #16\nadd r7, r6, r7\nadd r7, r7, r8, lsl #1\nadd r7, r7, #2\nasr r7, r7, #2\norr r0, r7, r5, lsl #8\norr r0, r0, r4, lsl #16\norr r1, r0, r1, lsl #24\norr r2, r2, lr, lsl #24\nadd fp, fp, #0x400\nstm fp, {r1, r2}\nldrb r2, [fp, #0x3ff]\nadd r3, r2, r8\nadd r3, r3, r6, lsl #1\nadd r3, r3, #2\nasr r3, r3, #2\norr ip, r3, r7, lsl #8\norr ip, ip, r5, lsl #16\norr ip, ip, r4, lsl #24\nstr ip, [fp, #0x400]!\nldr r8, [sp]\nstr r8, [fp, #4]\nldrb ip, [fp, #0x3ff]\nadd lr, ip, r6\nadd lr, lr, r2, lsl #1\nadd lr, lr, #2\nasr lr, lr, #2\norr r4, lr, r3, lsl #8\norr r4, r4, r7, lsl #16\norr r4, r4, r5, lsl #24\nadd fp, fp, #0x400\nstm fp, {r4, sb}\nldrb r4, [fp, #0x3ff]\nadd fp, fp, #0x400\nadd r2, r4, r2\nadd r2, r2, ip, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\norr r5, r2, lr, lsl #8\norr r5, r5, r3, lsl #16\norr r5, r5, r7, lsl #24\nstm fp, {r5, sl}\nldrb r5, [fp, #0x3ff]\nadd ip, r5, ip\nadd ip, ip, r4, lsl #1\nadd ip, ip, #2\nasr ip, ip, #2\norr r2, ip, r2, lsl #8\norr r2, r2, lr, lsl #16\norr r2, r2, r3, lsl #24\nstr r2, [fp, #0x400]\nstr r1, [fp, #0x404]\nsub fp, fp, #0x1800\nadd sp, sp, #4\npop {r0, r1, r2, r3, sl, ip, pc}\n");
}

// DECOMP_FUNC(0x00175bbc, 568)
extern "C" __attribute__((naked)) void func_00175bbc() {
    asm volatile("push {r0, r1, r2, r3, sl, ip, lr}\nsub sp, sp, #4\nldr r6, [fp, #-0x100]\nldrb r5, [fp, #-1]\nldrb r4, [fp, #-0x101]\nand r3, r6, #0xff\nlsl r2, r6, #0x10\nlsr ip, r2, #0x18\nadd r2, r4, ip\nadd r1, r5, r3\nadd r2, r2, r3, lsl #1\nlsl lr, r6, #8\nlsr lr, lr, #0x18\nadd r3, r3, lr\nadd r3, r3, ip, lsl #1\nlsr r6, r6, #0x18\nadd r1, r1, r4, lsl #1\nadd r1, r1, #2\nadd ip, ip, r6\nadd r2, r2, #2\nasr r2, r2, #2\nadd ip, ip, lr, lsl #1\nasr r1, r1, #2\nadd r3, r3, #2\nasr r3, r3, #2\norr r8, r1, r2, lsl #8\nadd ip, ip, #2\nasr ip, ip, #2\norr r8, r8, r3, lsl #16\norr r8, r8, ip, lsl #24\nstr r8, [sp]\nstr r8, [fp]\nsub r7, fp, #0x100\nldr r7, [r7, #4]\norr r0, r3, ip, lsl #8\nand r8, r7, #0xff\nlsl sb, r7, #0x10\nlsr sb, sb, #0x18\nadd lr, lr, r8\nadd lr, lr, r6, lsl #1\nlsl sl, r7, #8\nlsr sl, sl, #0x18\nadd r6, r6, sb\nadd r6, r6, r8, lsl #1\nadd r8, r8, sl\nadd r7, sb, r7, lsr #24\nadd lr, lr, #2\nasr lr, lr, #2\nadd r7, r7, sl, lsl #1\nadd r8, r8, sb, lsl #1\nadd r6, r6, #2\nasr r6, r6, #2\nadd r8, r8, #2\nasr r8, r8, #2\norr sb, lr, r6, lsl #8\nadd r7, r7, #2\nasr r7, r7, #2\norr sb, sb, r8, lsl #16\norr r7, sb, r7, lsl #24\nstr r7, [fp, #4]\nldrb r7, [fp, #0xff]\norr sl, ip, lr, lsl #8\norr sl, sl, r6, lsl #16\nadd r4, r7, r4\nadd r4, r4, r5, lsl #1\nadd r4, r4, #2\nasr r4, r4, #2\norr sb, r4, r1, lsl #8\norr sb, sb, r2, lsl #16\norr r8, sl, r8, lsl #24\nstr r8, [fp, #0x104]\norr sb, sb, r3, lsl #24\nstr sb, [fp, #0x100]!\nldrb r8, [fp, #0xff]\norr r0, r0, lr, lsl #16\norr r6, r0, r6, lsl #24\nadd r5, r8, r5\nadd r5, r5, r7, lsl #1\nadd r5, r5, #2\nasr r5, r5, #2\norr sl, r5, r4, lsl #8\norr sl, sl, r1, lsl #16\norr sl, sl, r2, lsl #24\nstr r6, [fp, #0x104]\nstr sl, [fp, #0x100]!\nldrb r6, [fp, #0xff]\norr r2, r2, r3, lsl #8\norr r2, r2, ip, lsl #16\nadd r7, r6, r7\nadd r7, r7, r8, lsl #1\nadd r7, r7, #2\nasr r7, r7, #2\norr r0, r7, r5, lsl #8\norr r0, r0, r4, lsl #16\norr r1, r0, r1, lsl #24\norr r2, r2, lr, lsl #24\nadd fp, fp, #0x100\nstm fp, {r1, r2}\nldrb r2, [fp, #0xff]\nadd r3, r2, r8\nadd r3, r3, r6, lsl #1\nadd r3, r3, #2\nasr r3, r3, #2\norr ip, r3, r7, lsl #8\norr ip, ip, r5, lsl #16\norr ip, ip, r4, lsl #24\nstr ip, [fp, #0x100]!\nldr r8, [sp]\nstr r8, [fp, #4]\nldrb ip, [fp, #0xff]\nadd lr, ip, r6\nadd lr, lr, r2, lsl #1\nadd lr, lr, #2\nasr lr, lr, #2\norr r4, lr, r3, lsl #8\norr r4, r4, r7, lsl #16\norr r4, r4, r5, lsl #24\nadd fp, fp, #0x100\nstm fp, {r4, sb}\nldrb r4, [fp, #0xff]\nadd fp, fp, #0x100\nadd r2, r4, r2\nadd r2, r2, ip, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\norr r5, r2, lr, lsl #8\norr r5, r5, r3, lsl #16\norr r5, r5, r7, lsl #24\nstm fp, {r5, sl}\nldrb r5, [fp, #0xff]\nadd ip, r5, ip\nadd ip, ip, r4, lsl #1\nadd ip, ip, #2\nasr ip, ip, #2\norr r2, ip, r2, lsl #8\norr r2, r2, lr, lsl #16\norr r2, r2, r3, lsl #24\nstr r2, [fp, #0x100]\nstr r1, [fp, #0x104]\nsub fp, fp, #0x600\nadd sp, sp, #4\npop {r0, r1, r2, r3, sl, ip, pc}\n");
}

// DECOMP_FUNC(0x0017c1bc, 568)
extern "C" __attribute__((naked)) void func_0017c1bc() {
    asm volatile("push {r0, r1, r2, r3, sl, ip, lr}\nsub sp, sp, #4\nldr r6, [fp, #-0x200]\nldrb r5, [fp, #-1]\nldrb r4, [fp, #-0x201]\nand r3, r6, #0xff\nlsl r2, r6, #0x10\nlsr ip, r2, #0x18\nadd r2, r4, ip\nadd r1, r5, r3\nadd r2, r2, r3, lsl #1\nlsl lr, r6, #8\nlsr lr, lr, #0x18\nadd r3, r3, lr\nadd r3, r3, ip, lsl #1\nlsr r6, r6, #0x18\nadd r1, r1, r4, lsl #1\nadd r1, r1, #2\nadd ip, ip, r6\nadd r2, r2, #2\nasr r2, r2, #2\nadd ip, ip, lr, lsl #1\nasr r1, r1, #2\nadd r3, r3, #2\nasr r3, r3, #2\norr r8, r1, r2, lsl #8\nadd ip, ip, #2\nasr ip, ip, #2\norr r8, r8, r3, lsl #16\norr r8, r8, ip, lsl #24\nstr r8, [sp]\nstr r8, [fp]\nsub r7, fp, #0x200\nldr r7, [r7, #4]\norr r0, r3, ip, lsl #8\nand r8, r7, #0xff\nlsl sb, r7, #0x10\nlsr sb, sb, #0x18\nadd lr, lr, r8\nadd lr, lr, r6, lsl #1\nlsl sl, r7, #8\nlsr sl, sl, #0x18\nadd r6, r6, sb\nadd r6, r6, r8, lsl #1\nadd r8, r8, sl\nadd r7, sb, r7, lsr #24\nadd lr, lr, #2\nasr lr, lr, #2\nadd r7, r7, sl, lsl #1\nadd r8, r8, sb, lsl #1\nadd r6, r6, #2\nasr r6, r6, #2\nadd r8, r8, #2\nasr r8, r8, #2\norr sb, lr, r6, lsl #8\nadd r7, r7, #2\nasr r7, r7, #2\norr sb, sb, r8, lsl #16\norr r7, sb, r7, lsl #24\nstr r7, [fp, #4]\nldrb r7, [fp, #0x1ff]\norr sl, ip, lr, lsl #8\norr sl, sl, r6, lsl #16\nadd r4, r7, r4\nadd r4, r4, r5, lsl #1\nadd r4, r4, #2\nasr r4, r4, #2\norr sb, r4, r1, lsl #8\norr sb, sb, r2, lsl #16\norr r8, sl, r8, lsl #24\nstr r8, [fp, #0x204]\norr sb, sb, r3, lsl #24\nstr sb, [fp, #0x200]!\nldrb r8, [fp, #0x1ff]\norr r0, r0, lr, lsl #16\norr r6, r0, r6, lsl #24\nadd r5, r8, r5\nadd r5, r5, r7, lsl #1\nadd r5, r5, #2\nasr r5, r5, #2\norr sl, r5, r4, lsl #8\norr sl, sl, r1, lsl #16\norr sl, sl, r2, lsl #24\nstr r6, [fp, #0x204]\nstr sl, [fp, #0x200]!\nldrb r6, [fp, #0x1ff]\norr r2, r2, r3, lsl #8\norr r2, r2, ip, lsl #16\nadd r7, r6, r7\nadd r7, r7, r8, lsl #1\nadd r7, r7, #2\nasr r7, r7, #2\norr r0, r7, r5, lsl #8\norr r0, r0, r4, lsl #16\norr r1, r0, r1, lsl #24\norr r2, r2, lr, lsl #24\nadd fp, fp, #0x200\nstm fp, {r1, r2}\nldrb r2, [fp, #0x1ff]\nadd r3, r2, r8\nadd r3, r3, r6, lsl #1\nadd r3, r3, #2\nasr r3, r3, #2\norr ip, r3, r7, lsl #8\norr ip, ip, r5, lsl #16\norr ip, ip, r4, lsl #24\nstr ip, [fp, #0x200]!\nldr r8, [sp]\nstr r8, [fp, #4]\nldrb ip, [fp, #0x1ff]\nadd lr, ip, r6\nadd lr, lr, r2, lsl #1\nadd lr, lr, #2\nasr lr, lr, #2\norr r4, lr, r3, lsl #8\norr r4, r4, r7, lsl #16\norr r4, r4, r5, lsl #24\nadd fp, fp, #0x200\nstm fp, {r4, sb}\nldrb r4, [fp, #0x1ff]\nadd fp, fp, #0x200\nadd r2, r4, r2\nadd r2, r2, ip, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\norr r5, r2, lr, lsl #8\norr r5, r5, r3, lsl #16\norr r5, r5, r7, lsl #24\nstm fp, {r5, sl}\nldrb r5, [fp, #0x1ff]\nadd ip, r5, ip\nadd ip, ip, r4, lsl #1\nadd ip, ip, #2\nasr ip, ip, #2\norr r2, ip, r2, lsl #8\norr r2, r2, lr, lsl #16\norr r2, r2, r3, lsl #24\nstr r2, [fp, #0x200]\nstr r1, [fp, #0x204]\nsub fp, fp, #0xc00\nadd sp, sp, #4\npop {r0, r1, r2, r3, sl, ip, pc}\n");
}

// DECOMP_FUNC(0x0016f010, 600)
extern "C" __attribute__((naked)) void func_0016f010() {
    asm volatile("push {r0, r1, r2, r3, sl, ip, lr}\nsub r0, fp, #0x400\nldm r0, {r3, ip}\nadd r0, r0, #0x400\nldrb r1, [r0, #-1]\nldrb r2, [r0, #-0x401]\nadd r4, r1, r2\nadd r4, r4, #1\nasr lr, r4, #1\nand r7, r3, #0xff\nadd r4, r7, r1\nadd r4, r4, r2, lsl #1\nadd r4, r4, #2\nasr r5, r4, #2\nlsl r4, r3, #0x10\nlsr r4, r4, #0x18\nadd r6, r2, r4\nlsl r8, r3, #8\nadd r6, r6, r7, lsl #1\nlsr sb, r8, #0x18\nadd r7, r7, sb\nadd r7, r7, r4, lsl #1\nadd r6, r6, #2\nlsr r3, r3, #0x18\nadd r4, r4, r3\nasr r6, r6, #2\nadd r7, r7, #2\norr r8, lr, r5, lsl #8\norr r8, r8, r6, lsl #16\nasr r7, r7, #2\nadd r4, r4, sb, lsl #1\nadd r4, r4, #2\norr fp, r8, r7, lsl #24\nasr r8, r4, #2\nand r4, ip, #0xff\nlsl sl, ip, #0x10\nlsr sl, sl, #0x18\nadd sb, sb, r4\nadd sb, sb, r3, lsl #1\nlsl ip, ip, #8\nadd ip, r4, ip, lsr #24\nadd r3, r3, sl\nadd r3, r3, r4, lsl #1\nadd sb, sb, #2\nasr sb, sb, #2\nadd r3, r3, #2\nadd ip, ip, sl, lsl #1\nadd ip, ip, #2\nasr r3, r3, #2\norr r4, r8, sb, lsl #8\norr r3, r4, r3, lsl #16\nasr ip, ip, #2\norr ip, r3, ip, lsl #24\nstm r0, {fp, ip}\nldrb ip, [r0, #0x3ff]\nadd r2, r2, ip\nadd r2, r2, r1, lsl #1\nadd r3, ip, r1\nadd r3, r3, #1\nadd r2, r2, #2\nasr r2, r2, #2\nasr r3, r3, #1\norr r4, r3, r2, lsl #8\norr r4, r4, lr, lsl #16\norr lr, r6, r7, lsl #8\norr lr, lr, r8, lsl #16\norr lr, lr, sb, lsl #24\norr r4, r4, r5, lsl #24\nadd r0, r0, #0x400\nstm r0, {r4, lr}\nldrb lr, [r0, #0x3ff]\nadd r1, r1, lr\nadd r1, r1, ip, lsl #1\nadd r5, lr, ip\nadd r5, r5, #1\nadd r1, r1, #2\nasr r1, r1, #2\nasr r5, r5, #1\norr r6, r5, r1, lsl #8\norr r3, r6, r3, lsl #16\norr r2, r3, r2, lsl #24\nadd r6, r0, #0x400\nstm r6, {r2, fp}\nldrb r3, [r0, #0x7ff]\nadd ip, ip, r3\nadd ip, ip, lr, lsl #1\nadd r6, r3, lr\nadd r6, r6, #1\nadd ip, ip, #2\nasr ip, ip, #2\nasr r6, r6, #1\norr r7, r6, ip, lsl #8\norr r5, r7, r5, lsl #16\norr r1, r5, r1, lsl #24\nadd r0, r0, #0x800\nstm r0, {r1, r4}\nldrb r4, [r0, #0x3ff]\nstr r2, [r0, #0x404]\nadd lr, lr, r4\nadd lr, lr, r3, lsl #1\nadd r5, r4, r3\nadd r5, r5, #1\nadd lr, lr, #2\nasr lr, lr, #2\nasr r5, r5, #1\norr r7, r5, lr, lsl #8\norr r6, r7, r6, lsl #16\norr ip, r6, ip, lsl #24\nstr ip, [r0, #0x400]!\nldrb r2, [r0, #0x3ff]\nstr r1, [r0, #0x404]\nadd r3, r3, r2\nadd r3, r3, r4, lsl #1\nadd r6, r2, r4\nadd r6, r6, #1\nadd r3, r3, #2\nasr r3, r3, #2\nasr r6, r6, #1\norr r7, r6, r3, lsl #8\norr r5, r7, r5, lsl #16\norr lr, r5, lr, lsl #24\nstr lr, [r0, #0x400]!\nldrb r1, [r0, #0x3ff]\nstr ip, [r0, #0x404]\nadd r4, r4, r1\nadd r4, r4, r2, lsl #1\nadd r5, r1, r2\nadd r5, r5, #1\nadd r4, r4, #2\nasr r4, r4, #2\nasr r5, r5, #1\norr r7, r5, r4, lsl #8\norr r6, r7, r6, lsl #16\norr r3, r6, r3, lsl #24\nstr r3, [r0, #0x400]\nldrb ip, [r0, #0x7ff]\nadd r3, ip, r1\nadd r2, r2, ip\nadd r1, r2, r1, lsl #1\nadd r1, r1, #2\nadd r3, r3, #1\nasr r3, r3, #1\nasr r1, r1, #2\norr r1, r3, r1, lsl #8\norr r1, r1, r5, lsl #16\norr r1, r1, r4, lsl #24\nadd r2, r0, #0x800\nstm r2, {r1, lr}\nsub fp, r0, #0x1400\npop {r0, r1, r2, r3, sl, ip, pc}\n");
}

// DECOMP_FUNC(0x00175610, 600)
extern "C" __attribute__((naked)) void func_00175610() {
    asm volatile("push {r0, r1, r2, r3, sl, ip, lr}\nsub r0, fp, #0x100\nldm r0, {r3, ip}\nadd r0, r0, #0x100\nldrb r1, [r0, #-1]\nldrb r2, [r0, #-0x101]\nadd r4, r1, r2\nadd r4, r4, #1\nasr lr, r4, #1\nand r7, r3, #0xff\nadd r4, r7, r1\nadd r4, r4, r2, lsl #1\nadd r4, r4, #2\nasr r5, r4, #2\nlsl r4, r3, #0x10\nlsr r4, r4, #0x18\nadd r6, r2, r4\nlsl r8, r3, #8\nadd r6, r6, r7, lsl #1\nlsr sb, r8, #0x18\nadd r7, r7, sb\nadd r7, r7, r4, lsl #1\nadd r6, r6, #2\nlsr r3, r3, #0x18\nadd r4, r4, r3\nasr r6, r6, #2\nadd r7, r7, #2\norr r8, lr, r5, lsl #8\norr r8, r8, r6, lsl #16\nasr r7, r7, #2\nadd r4, r4, sb, lsl #1\nadd r4, r4, #2\norr fp, r8, r7, lsl #24\nasr r8, r4, #2\nand r4, ip, #0xff\nlsl sl, ip, #0x10\nlsr sl, sl, #0x18\nadd sb, sb, r4\nadd sb, sb, r3, lsl #1\nlsl ip, ip, #8\nadd ip, r4, ip, lsr #24\nadd r3, r3, sl\nadd r3, r3, r4, lsl #1\nadd sb, sb, #2\nasr sb, sb, #2\nadd r3, r3, #2\nadd ip, ip, sl, lsl #1\nadd ip, ip, #2\nasr r3, r3, #2\norr r4, r8, sb, lsl #8\norr r3, r4, r3, lsl #16\nasr ip, ip, #2\norr ip, r3, ip, lsl #24\nstm r0, {fp, ip}\nldrb ip, [r0, #0xff]\nadd r2, r2, ip\nadd r2, r2, r1, lsl #1\nadd r3, ip, r1\nadd r3, r3, #1\nadd r2, r2, #2\nasr r2, r2, #2\nasr r3, r3, #1\norr r4, r3, r2, lsl #8\norr r4, r4, lr, lsl #16\norr lr, r6, r7, lsl #8\norr lr, lr, r8, lsl #16\norr lr, lr, sb, lsl #24\norr r4, r4, r5, lsl #24\nadd r0, r0, #0x100\nstm r0, {r4, lr}\nldrb lr, [r0, #0xff]\nadd r1, r1, lr\nadd r1, r1, ip, lsl #1\nadd r5, lr, ip\nadd r5, r5, #1\nadd r1, r1, #2\nasr r1, r1, #2\nasr r5, r5, #1\norr r6, r5, r1, lsl #8\norr r3, r6, r3, lsl #16\norr r2, r3, r2, lsl #24\nadd r6, r0, #0x100\nstm r6, {r2, fp}\nldrb r3, [r0, #0x1ff]\nadd ip, ip, r3\nadd ip, ip, lr, lsl #1\nadd r6, r3, lr\nadd r6, r6, #1\nadd ip, ip, #2\nasr ip, ip, #2\nasr r6, r6, #1\norr r7, r6, ip, lsl #8\norr r5, r7, r5, lsl #16\norr r1, r5, r1, lsl #24\nadd r0, r0, #0x200\nstm r0, {r1, r4}\nldrb r4, [r0, #0xff]\nstr r2, [r0, #0x104]\nadd lr, lr, r4\nadd lr, lr, r3, lsl #1\nadd r5, r4, r3\nadd r5, r5, #1\nadd lr, lr, #2\nasr lr, lr, #2\nasr r5, r5, #1\norr r7, r5, lr, lsl #8\norr r6, r7, r6, lsl #16\norr ip, r6, ip, lsl #24\nstr ip, [r0, #0x100]!\nldrb r2, [r0, #0xff]\nstr r1, [r0, #0x104]\nadd r3, r3, r2\nadd r3, r3, r4, lsl #1\nadd r6, r2, r4\nadd r6, r6, #1\nadd r3, r3, #2\nasr r3, r3, #2\nasr r6, r6, #1\norr r7, r6, r3, lsl #8\norr r5, r7, r5, lsl #16\norr lr, r5, lr, lsl #24\nstr lr, [r0, #0x100]!\nldrb r1, [r0, #0xff]\nstr ip, [r0, #0x104]\nadd r4, r4, r1\nadd r4, r4, r2, lsl #1\nadd r5, r1, r2\nadd r5, r5, #1\nadd r4, r4, #2\nasr r4, r4, #2\nasr r5, r5, #1\norr r7, r5, r4, lsl #8\norr r6, r7, r6, lsl #16\norr r3, r6, r3, lsl #24\nstr r3, [r0, #0x100]\nldrb ip, [r0, #0x1ff]\nadd r3, ip, r1\nadd r2, r2, ip\nadd r1, r2, r1, lsl #1\nadd r1, r1, #2\nadd r3, r3, #1\nasr r3, r3, #1\nasr r1, r1, #2\norr r1, r3, r1, lsl #8\norr r1, r1, r5, lsl #16\norr r1, r1, r4, lsl #24\nadd r2, r0, #0x200\nstm r2, {r1, lr}\nsub fp, r0, #0x500\npop {r0, r1, r2, r3, sl, ip, pc}\n");
}

// DECOMP_FUNC(0x0017bc10, 600)
extern "C" __attribute__((naked)) void func_0017bc10() {
    asm volatile("push {r0, r1, r2, r3, sl, ip, lr}\nsub r0, fp, #0x200\nldm r0, {r3, ip}\nadd r0, r0, #0x200\nldrb r1, [r0, #-1]\nldrb r2, [r0, #-0x201]\nadd r4, r1, r2\nadd r4, r4, #1\nasr lr, r4, #1\nand r7, r3, #0xff\nadd r4, r7, r1\nadd r4, r4, r2, lsl #1\nadd r4, r4, #2\nasr r5, r4, #2\nlsl r4, r3, #0x10\nlsr r4, r4, #0x18\nadd r6, r2, r4\nlsl r8, r3, #8\nadd r6, r6, r7, lsl #1\nlsr sb, r8, #0x18\nadd r7, r7, sb\nadd r7, r7, r4, lsl #1\nadd r6, r6, #2\nlsr r3, r3, #0x18\nadd r4, r4, r3\nasr r6, r6, #2\nadd r7, r7, #2\norr r8, lr, r5, lsl #8\norr r8, r8, r6, lsl #16\nasr r7, r7, #2\nadd r4, r4, sb, lsl #1\nadd r4, r4, #2\norr fp, r8, r7, lsl #24\nasr r8, r4, #2\nand r4, ip, #0xff\nlsl sl, ip, #0x10\nlsr sl, sl, #0x18\nadd sb, sb, r4\nadd sb, sb, r3, lsl #1\nlsl ip, ip, #8\nadd ip, r4, ip, lsr #24\nadd r3, r3, sl\nadd r3, r3, r4, lsl #1\nadd sb, sb, #2\nasr sb, sb, #2\nadd r3, r3, #2\nadd ip, ip, sl, lsl #1\nadd ip, ip, #2\nasr r3, r3, #2\norr r4, r8, sb, lsl #8\norr r3, r4, r3, lsl #16\nasr ip, ip, #2\norr ip, r3, ip, lsl #24\nstm r0, {fp, ip}\nldrb ip, [r0, #0x1ff]\nadd r2, r2, ip\nadd r2, r2, r1, lsl #1\nadd r3, ip, r1\nadd r3, r3, #1\nadd r2, r2, #2\nasr r2, r2, #2\nasr r3, r3, #1\norr r4, r3, r2, lsl #8\norr r4, r4, lr, lsl #16\norr lr, r6, r7, lsl #8\norr lr, lr, r8, lsl #16\norr lr, lr, sb, lsl #24\norr r4, r4, r5, lsl #24\nadd r0, r0, #0x200\nstm r0, {r4, lr}\nldrb lr, [r0, #0x1ff]\nadd r1, r1, lr\nadd r1, r1, ip, lsl #1\nadd r5, lr, ip\nadd r5, r5, #1\nadd r1, r1, #2\nasr r1, r1, #2\nasr r5, r5, #1\norr r6, r5, r1, lsl #8\norr r3, r6, r3, lsl #16\norr r2, r3, r2, lsl #24\nadd r6, r0, #0x200\nstm r6, {r2, fp}\nldrb r3, [r0, #0x3ff]\nadd ip, ip, r3\nadd ip, ip, lr, lsl #1\nadd r6, r3, lr\nadd r6, r6, #1\nadd ip, ip, #2\nasr ip, ip, #2\nasr r6, r6, #1\norr r7, r6, ip, lsl #8\norr r5, r7, r5, lsl #16\norr r1, r5, r1, lsl #24\nadd r0, r0, #0x400\nstm r0, {r1, r4}\nldrb r4, [r0, #0x1ff]\nstr r2, [r0, #0x204]\nadd lr, lr, r4\nadd lr, lr, r3, lsl #1\nadd r5, r4, r3\nadd r5, r5, #1\nadd lr, lr, #2\nasr lr, lr, #2\nasr r5, r5, #1\norr r7, r5, lr, lsl #8\norr r6, r7, r6, lsl #16\norr ip, r6, ip, lsl #24\nstr ip, [r0, #0x200]!\nldrb r2, [r0, #0x1ff]\nstr r1, [r0, #0x204]\nadd r3, r3, r2\nadd r3, r3, r4, lsl #1\nadd r6, r2, r4\nadd r6, r6, #1\nadd r3, r3, #2\nasr r3, r3, #2\nasr r6, r6, #1\norr r7, r6, r3, lsl #8\norr r5, r7, r5, lsl #16\norr lr, r5, lr, lsl #24\nstr lr, [r0, #0x200]!\nldrb r1, [r0, #0x1ff]\nstr ip, [r0, #0x204]\nadd r4, r4, r1\nadd r4, r4, r2, lsl #1\nadd r5, r1, r2\nadd r5, r5, #1\nadd r4, r4, #2\nasr r4, r4, #2\nasr r5, r5, #1\norr r7, r5, r4, lsl #8\norr r6, r7, r6, lsl #16\norr r3, r6, r3, lsl #24\nstr r3, [r0, #0x200]\nldrb ip, [r0, #0x3ff]\nadd r3, ip, r1\nadd r2, r2, ip\nadd r1, r2, r1, lsl #1\nadd r1, r1, #2\nadd r3, r3, #1\nasr r3, r3, #1\nasr r1, r1, #2\norr r1, r3, r1, lsl #8\norr r1, r1, r5, lsl #16\norr r1, r1, r4, lsl #24\nadd r2, r0, #0x400\nstm r2, {r1, lr}\nsub fp, r0, #0xa00\npop {r0, r1, r2, r3, sl, ip, pc}\n");
}

// DECOMP_FUNC(0x0015944c, 612)
extern "C" __attribute__((naked)) void engine_func_0015944c() {
    asm volatile("bic r7, r0, #0xff000000\neor r0, r0, r3\nbic ip, r3, #0xff000000\nadd r3, r7, ip\nsub r3, r3, #0x3f00\nand r0, r0, #0x80000000\nsub r3, r3, #0xfe\nteq r2, #0\nbeq .L_0015944c_001595e8\nteq r5, #0\nbeq .L_0015944c_00159570\npush {r0, r8, fp, lr}\nlsr r0, r1, #0x10\nlsr r6, r4, #0x10\nbic r8, r1, r0, lsl #16\nmul ip, r0, r6\nbic r7, r4, r6, lsl #16\nmul r6, r8, r6\nmul r8, r7, r8\nmul r7, r0, r7\nadds r8, r8, r6, lsl #16\nadc ip, ip, r6, lsr #16\nlsr fp, r2, #0x10\nadds r8, r8, r7, lsl #16\nlsr r6, r5, #0x10\nadc r0, ip, r7, lsr #16\nbic lr, r2, fp, lsl #16\nmul ip, fp, r6\nbic r7, r5, r6, lsl #16\nmul r6, lr, r6\nmul lr, r7, lr\nmul r7, fp, r7\nadds lr, lr, r6, lsl #16\nadc ip, ip, r6, lsr #16\nmov r6, #0\nadds lr, lr, r7, lsl #16\nadc fp, ip, r7, lsr #16\nadds r8, r8, fp\nadc r0, r0, #0\nadds fp, r8, lr\nadcs r8, r8, r0\nadc r0, r0, #0\nsubs r7, r1, r2\nmov r1, #0\nmvnlo r1, r1\nsublo r6, r4, r5\nsubsne ip, r5, r4\nlsr r4, r7, #0x10\nmoveq r1, #0\nsublo r6, r6, r7\nbic r5, r7, r4, lsl #16\nlsr r7, ip, #0x10\nmvnlo r1, r1\nmla r2, r4, r7, r6\nbic ip, ip, r7, lsl #16\nmul r7, r5, r7\nmul r6, ip, r5\nmul ip, r4, ip\nadds r6, r6, r7, lsl #16\nadc r2, r2, r7, lsr #16\nadds r6, r6, ip, lsl #16\nadc r2, r2, ip, lsr #16\nadds r6, fp, r6\norr lr, lr, lr, lsl #2\nadcs r2, r8, r2\nadcs r1, r0, r1\norr r6, r6, lr, lsr #2\npopmi {r0, r8, fp, pc}\nadds r6, r6, r6\nadcs r2, r2, r2\nadc r1, r1, r1\nsub r3, r3, #1\npop {r0, r8, fp, pc}\n.L_0015944c_00159570:\nlsr r5, r4, #0x10\nlsr r7, r1, #0x10\nbic r6, r4, r5, lsl #16\nbic ip, r1, r7, lsl #16\nmul r4, r5, r7\nmul r7, r6, r7\nmul r1, ip, r6\nmul ip, r5, ip\nadds r1, r1, r7, lsl #16\nadc r4, r4, r7, lsr #16\nlsr r7, r2, #0x10\nadds r1, r1, ip, lsl #16\nadc r4, r4, ip, lsr #16\nbic ip, r2, r7, lsl #16\nmul r2, r5, r7\nmul r7, r6, r7\nmul r6, ip, r6\nmul ip, r5, ip\nadds r6, r6, r7, lsl #16\nadc r2, r2, r7, lsr #16\nadds r6, r6, ip, lsl #16\nadc r5, r2, ip, lsr #16\nadds r2, r5, r1\nadcs r1, r4, #0\nbxmi lr\nadds r6, r6, r6\nadcs r2, r2, r2\nadc r1, r1, r1\nsub r3, r3, #1\nbx lr\n.L_0015944c_001595e8:\nteq r5, #0\nbeq .L_0015944c_00159668\nlsr r2, r1, #0x10\nlsr r7, r4, #0x10\nbic r6, r1, r2, lsl #16\nbic ip, r4, r7, lsl #16\nmul r1, r2, r7\nmul r7, r6, r7\nmul r4, ip, r6\nmul ip, r2, ip\nadds r4, r4, r7, lsl #16\nadc r1, r1, r7, lsr #16\nlsr r7, r5, #0x10\nadds r4, r4, ip, lsl #16\nadc r1, r1, ip, lsr #16\nbic ip, r5, r7, lsl #16\nmul r5, r2, r7\nmul r7, r6, r7\nmul r6, ip, r6\nmul ip, r2, ip\nadds r6, r6, r7, lsl #16\nadc r5, r5, r7, lsr #16\nadds r6, r6, ip, lsl #16\nadc r2, r5, ip, lsr #16\nadds r2, r2, r4\nadcs r1, r1, #0\nbxmi lr\nadds r6, r6, r6\nadcs r2, r2, r2\nadc r1, r1, r1\nsub r3, r3, #1\nbx lr\n.L_0015944c_00159668:\nlsr r5, r4, #0x10\nlsr r7, r1, #0x10\nbic r6, r4, r5, lsl #16\nbic ip, r1, r7, lsl #16\nmul r1, r5, r7\nmul r7, r6, r7\nmul r2, ip, r6\nmov r6, #0\nmul ip, r5, ip\nadds r2, r2, r7, lsl #16\nadc r1, r1, r7, lsr #16\nadds r2, r2, ip, lsl #16\nadcs r1, r1, ip, lsr #16\nbxmi lr\nadds r2, r2, r2\nadc r1, r1, r1\nsub r3, r3, #1\nbx lr\n");
}

// DECOMP_FUNC(0x0016f268, 852)
extern "C" __attribute__((naked)) void func_0016f268() {
    asm volatile("push {r0, r1, r2, r3, sl, ip, lr}\nsub r0, fp, #0x400\nldm r0, {r2, r7}\nldrb r3, [r0, #-1]\nand sb, r2, #0xff\nsub sp, sp, #0x34\nadd r1, r3, sb\nadd r1, r1, #1\nstr r3, [sp, #0x30]\nasr r3, r1, #1\nlsl r1, r2, #0x10\nlsr sl, r1, #0x18\nadd r1, sb, sl\nadd r1, r1, #1\nstr r3, [sp, #0x2c]\nasr r3, r1, #1\nlsl r1, r2, #8\nstr r3, [sp, #0x28]\nlsr r1, r1, #0x18\nadd r3, sl, r1\nadd r3, r3, #1\nasr lr, r3, #1\nlsr r2, r2, #0x18\nadd r3, r1, r2\nadd r3, r3, #1\nasr r4, r3, #1\nldr r3, [sp, #0x2c]\nldr fp, [sp, #0x28]\norr r3, r3, fp, lsl #8\norr r3, r3, lr, lsl #16\norr r3, r3, r4, lsl #24\nstr r3, [r0, #0x400]!\nand r3, r7, #0xff\nadd ip, r2, r3\nadd ip, ip, #1\nasr r5, ip, #1\nlsl ip, r7, #0x10\nlsr ip, ip, #0x18\nadd r6, r3, ip\nadd r6, r6, #1\nasr r8, r6, #1\nlsl r6, r7, #8\nlsr r6, r6, #0x18\nstr r8, [sp, #0x24]\nadd r8, ip, r6\nadd r8, r8, #1\nasr fp, r8, #1\nadd r8, sp, #0x1c\nlsr r7, r7, #0x18\nstm r8, {r7, fp}\nldr r8, [sp, #0x24]\nadd r7, r6, r7\nadd r7, r7, #1\norr r8, r5, r8, lsl #8\norr r8, r8, fp, lsl #16\nasr r7, r7, #1\norr r7, r8, r7, lsl #24\nstr r7, [r0, #4]\nldrb r7, [r0, #-1]\nldr r8, [sp, #0x30]\nstr r7, [sp, #0x18]\nadd r7, r7, sb\nadd r7, r7, r8, lsl #1\nadd r8, r8, sl\nadd r8, r8, sb, lsl #1\nadd sb, sb, r1\nadd sb, sb, sl, lsl #1\nadd sl, sl, r2\nadd sl, sl, r1, lsl #1\nadd r1, r1, r3\nadd r8, r8, #2\nadd r7, r7, #2\nasr r7, r7, #2\nasr r8, r8, #2\nadd r1, r1, r2, lsl #1\nadd sb, sb, #2\nasr sb, sb, #2\nadd r2, r2, ip\norr fp, r7, r8, lsl #8\nadd sl, sl, #2\nasr sl, sl, #2\norr fp, fp, sb, lsl #16\nadd r2, r2, r3, lsl #1\nadd r2, r2, #2\norr fp, fp, sl, lsl #24\nstr fp, [r0, #0x400]!\nasr r2, r2, #2\nstr r2, [sp, #0x14]\nadd r2, r3, r6\nadd r2, r2, ip, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nstr r2, [sp, #0x10]\nldr r2, [sp, #0x1c]\nadd r1, r1, #2\nadd r2, ip, r2\nadd r2, r2, r6, lsl #1\nadd r2, r2, #2\nasr r3, r2, #2\nldr r2, [sp, #0x14]\nasr r1, r1, #2\norr ip, r1, r2, lsl #8\nldr r2, [sp, #0x10]\norr r6, sl, r1, lsl #8\norr r2, ip, r2, lsl #16\norr r2, r2, r3, lsl #24\nstr r2, [r0, #4]\nldrb r2, [r0, #-1]\nldr r3, [sp, #0x30]\nstr r2, [sp, #0xc]\nadd r2, r2, r3\nldr r3, [sp, #0x18]\nadd r2, r2, r3, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nldr r3, [sp, #0x2c]\nstr r2, [sp, #8]\norr r2, r2, r3, lsl #8\nldr r3, [sp, #0x28]\norr r2, r2, r3, lsl #16\norr r2, r2, lr, lsl #24\nstr r2, [r0, #0x400]!\nldr r3, [sp, #0x24]\norr r2, r4, r5, lsl #8\nldr fp, [sp, #0x20]\norr r2, r2, r3, lsl #16\norr r2, r2, fp, lsl #24\nstr r2, [r0, #4]\nldrb r3, [r0, #-1]\nldr r2, [sp, #0x18]\nadd ip, r3, r2\nldr r2, [sp, #0xc]\nadd r2, ip, r2, lsl #1\nadd r2, r2, #2\nasr ip, r2, #2\norr r2, ip, r7, lsl #8\norr r2, r2, r8, lsl #16\norr r2, r2, sb, lsl #24\nstr r2, [r0, #0x400]!\nldr r2, [sp, #0x14]\norr r6, r6, r2, lsl #16\nldr r2, [sp, #0x10]\norr r2, r6, r2, lsl #24\nstr r2, [r0, #4]\nldrb r6, [r0, #-1]\nldr r2, [sp, #0xc]\nldr fp, [sp, #8]\nadd r2, r6, r2\nadd r2, r2, r3, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nstr r2, [sp, #4]\norr r2, r2, fp, lsl #8\nldr fp, [sp, #0x2c]\norr r2, r2, fp, lsl #16\nldr fp, [sp, #0x28]\norr r2, r2, fp, lsl #24\nstr r2, [r0, #0x400]!\norr r2, lr, r4, lsl #8\nldr fp, [sp, #0x24]\norr r2, r2, r5, lsl #16\norr r2, r2, fp, lsl #24\nstr r2, [r0, #4]\nldrb fp, [r0, #-1]\nadd r2, fp, r3\nadd r2, r2, r6, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nstr r2, [sp]\norr r2, r2, ip, lsl #8\norr r2, r2, r7, lsl #16\norr r2, r2, r8, lsl #24\nstr r2, [r0, #0x400]!\norr r2, sb, sl, lsl #8\norr r3, r2, r1, lsl #16\nldr r2, [sp, #0x14]\norr r2, r3, r2, lsl #24\nstr r2, [r0, #4]\nldrb r2, [r0, #-1]\nadd r3, r2, r6\nadd r3, r3, fp, lsl #1\nadd r3, r3, #2\nldr r6, [sp, #4]\nasr r3, r3, #2\norr r3, r3, r6, lsl #8\nldr r6, [sp, #8]\norr r3, r3, r6, lsl #16\nldr r6, [sp, #0x2c]\norr r3, r3, r6, lsl #24\nstr r3, [r0, #0x400]!\nldr r3, [sp, #0x28]\norr r3, r3, lr, lsl #8\norr r3, r3, r4, lsl #16\norr r3, r3, r5, lsl #24\nstr r3, [r0, #4]\nldrb r3, [r0, #-1]\nadd r3, r3, fp\nadd r2, r3, r2, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nldr r3, [sp]\norr r2, r2, r3, lsl #8\norr r2, r2, ip, lsl #16\norr r2, r2, r7, lsl #24\nadd r0, r0, #0x400\nstr r2, [r0]\norr r2, r8, sb, lsl #8\norr r2, r2, sl, lsl #16\norr r1, r2, r1, lsl #24\nstr r1, [r0, #4]\nadd sp, sp, #0x34\nsub fp, r0, #0x1c00\npop {r0, r1, r2, r3, sl, ip, pc}\n");
}

// DECOMP_FUNC(0x00175868, 852)
extern "C" __attribute__((naked)) void func_00175868() {
    asm volatile("push {r0, r1, r2, r3, sl, ip, lr}\nsub r0, fp, #0x100\nldm r0, {r2, r7}\nldrb r3, [r0, #-1]\nand sb, r2, #0xff\nsub sp, sp, #0x34\nadd r1, r3, sb\nadd r1, r1, #1\nstr r3, [sp, #0x30]\nasr r3, r1, #1\nlsl r1, r2, #0x10\nlsr sl, r1, #0x18\nadd r1, sb, sl\nadd r1, r1, #1\nstr r3, [sp, #0x2c]\nasr r3, r1, #1\nlsl r1, r2, #8\nstr r3, [sp, #0x28]\nlsr r1, r1, #0x18\nadd r3, sl, r1\nadd r3, r3, #1\nasr lr, r3, #1\nlsr r2, r2, #0x18\nadd r3, r1, r2\nadd r3, r3, #1\nasr r4, r3, #1\nldr r3, [sp, #0x2c]\nldr fp, [sp, #0x28]\norr r3, r3, fp, lsl #8\norr r3, r3, lr, lsl #16\norr r3, r3, r4, lsl #24\nstr r3, [r0, #0x100]!\nand r3, r7, #0xff\nadd ip, r2, r3\nadd ip, ip, #1\nasr r5, ip, #1\nlsl ip, r7, #0x10\nlsr ip, ip, #0x18\nadd r6, r3, ip\nadd r6, r6, #1\nasr r8, r6, #1\nlsl r6, r7, #8\nlsr r6, r6, #0x18\nstr r8, [sp, #0x24]\nadd r8, ip, r6\nadd r8, r8, #1\nasr fp, r8, #1\nadd r8, sp, #0x1c\nlsr r7, r7, #0x18\nstm r8, {r7, fp}\nldr r8, [sp, #0x24]\nadd r7, r6, r7\nadd r7, r7, #1\norr r8, r5, r8, lsl #8\norr r8, r8, fp, lsl #16\nasr r7, r7, #1\norr r7, r8, r7, lsl #24\nstr r7, [r0, #4]\nldrb r7, [r0, #-1]\nldr r8, [sp, #0x30]\nstr r7, [sp, #0x18]\nadd r7, r7, sb\nadd r7, r7, r8, lsl #1\nadd r8, r8, sl\nadd r8, r8, sb, lsl #1\nadd sb, sb, r1\nadd sb, sb, sl, lsl #1\nadd sl, sl, r2\nadd sl, sl, r1, lsl #1\nadd r1, r1, r3\nadd r8, r8, #2\nadd r7, r7, #2\nasr r7, r7, #2\nasr r8, r8, #2\nadd r1, r1, r2, lsl #1\nadd sb, sb, #2\nasr sb, sb, #2\nadd r2, r2, ip\norr fp, r7, r8, lsl #8\nadd sl, sl, #2\nasr sl, sl, #2\norr fp, fp, sb, lsl #16\nadd r2, r2, r3, lsl #1\nadd r2, r2, #2\norr fp, fp, sl, lsl #24\nstr fp, [r0, #0x100]!\nasr r2, r2, #2\nstr r2, [sp, #0x14]\nadd r2, r3, r6\nadd r2, r2, ip, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nstr r2, [sp, #0x10]\nldr r2, [sp, #0x1c]\nadd r1, r1, #2\nadd r2, ip, r2\nadd r2, r2, r6, lsl #1\nadd r2, r2, #2\nasr r3, r2, #2\nldr r2, [sp, #0x14]\nasr r1, r1, #2\norr ip, r1, r2, lsl #8\nldr r2, [sp, #0x10]\norr r6, sl, r1, lsl #8\norr r2, ip, r2, lsl #16\norr r2, r2, r3, lsl #24\nstr r2, [r0, #4]\nldrb r2, [r0, #-1]\nldr r3, [sp, #0x30]\nstr r2, [sp, #0xc]\nadd r2, r2, r3\nldr r3, [sp, #0x18]\nadd r2, r2, r3, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nldr r3, [sp, #0x2c]\nstr r2, [sp, #8]\norr r2, r2, r3, lsl #8\nldr r3, [sp, #0x28]\norr r2, r2, r3, lsl #16\norr r2, r2, lr, lsl #24\nstr r2, [r0, #0x100]!\nldr r3, [sp, #0x24]\norr r2, r4, r5, lsl #8\nldr fp, [sp, #0x20]\norr r2, r2, r3, lsl #16\norr r2, r2, fp, lsl #24\nstr r2, [r0, #4]\nldrb r3, [r0, #-1]\nldr r2, [sp, #0x18]\nadd ip, r3, r2\nldr r2, [sp, #0xc]\nadd r2, ip, r2, lsl #1\nadd r2, r2, #2\nasr ip, r2, #2\norr r2, ip, r7, lsl #8\norr r2, r2, r8, lsl #16\norr r2, r2, sb, lsl #24\nstr r2, [r0, #0x100]!\nldr r2, [sp, #0x14]\norr r6, r6, r2, lsl #16\nldr r2, [sp, #0x10]\norr r2, r6, r2, lsl #24\nstr r2, [r0, #4]\nldrb r6, [r0, #-1]\nldr r2, [sp, #0xc]\nldr fp, [sp, #8]\nadd r2, r6, r2\nadd r2, r2, r3, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nstr r2, [sp, #4]\norr r2, r2, fp, lsl #8\nldr fp, [sp, #0x2c]\norr r2, r2, fp, lsl #16\nldr fp, [sp, #0x28]\norr r2, r2, fp, lsl #24\nstr r2, [r0, #0x100]!\norr r2, lr, r4, lsl #8\nldr fp, [sp, #0x24]\norr r2, r2, r5, lsl #16\norr r2, r2, fp, lsl #24\nstr r2, [r0, #4]\nldrb fp, [r0, #-1]\nadd r2, fp, r3\nadd r2, r2, r6, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nstr r2, [sp]\norr r2, r2, ip, lsl #8\norr r2, r2, r7, lsl #16\norr r2, r2, r8, lsl #24\nstr r2, [r0, #0x100]!\norr r2, sb, sl, lsl #8\norr r3, r2, r1, lsl #16\nldr r2, [sp, #0x14]\norr r2, r3, r2, lsl #24\nstr r2, [r0, #4]\nldrb r2, [r0, #-1]\nadd r3, r2, r6\nadd r3, r3, fp, lsl #1\nadd r3, r3, #2\nldr r6, [sp, #4]\nasr r3, r3, #2\norr r3, r3, r6, lsl #8\nldr r6, [sp, #8]\norr r3, r3, r6, lsl #16\nldr r6, [sp, #0x2c]\norr r3, r3, r6, lsl #24\nstr r3, [r0, #0x100]!\nldr r3, [sp, #0x28]\norr r3, r3, lr, lsl #8\norr r3, r3, r4, lsl #16\norr r3, r3, r5, lsl #24\nstr r3, [r0, #4]\nldrb r3, [r0, #-1]\nadd r3, r3, fp\nadd r2, r3, r2, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nldr r3, [sp]\norr r2, r2, r3, lsl #8\norr r2, r2, ip, lsl #16\norr r2, r2, r7, lsl #24\nadd r0, r0, #0x100\nstr r2, [r0]\norr r2, r8, sb, lsl #8\norr r2, r2, sl, lsl #16\norr r1, r2, r1, lsl #24\nstr r1, [r0, #4]\nadd sp, sp, #0x34\nsub fp, r0, #0x700\npop {r0, r1, r2, r3, sl, ip, pc}\n");
}

// DECOMP_FUNC(0x0017be68, 852)
extern "C" __attribute__((naked)) void func_0017be68() {
    asm volatile("push {r0, r1, r2, r3, sl, ip, lr}\nsub r0, fp, #0x200\nldm r0, {r2, r7}\nldrb r3, [r0, #-1]\nand sb, r2, #0xff\nsub sp, sp, #0x34\nadd r1, r3, sb\nadd r1, r1, #1\nstr r3, [sp, #0x30]\nasr r3, r1, #1\nlsl r1, r2, #0x10\nlsr sl, r1, #0x18\nadd r1, sb, sl\nadd r1, r1, #1\nstr r3, [sp, #0x2c]\nasr r3, r1, #1\nlsl r1, r2, #8\nstr r3, [sp, #0x28]\nlsr r1, r1, #0x18\nadd r3, sl, r1\nadd r3, r3, #1\nasr lr, r3, #1\nlsr r2, r2, #0x18\nadd r3, r1, r2\nadd r3, r3, #1\nasr r4, r3, #1\nldr r3, [sp, #0x2c]\nldr fp, [sp, #0x28]\norr r3, r3, fp, lsl #8\norr r3, r3, lr, lsl #16\norr r3, r3, r4, lsl #24\nstr r3, [r0, #0x200]!\nand r3, r7, #0xff\nadd ip, r2, r3\nadd ip, ip, #1\nasr r5, ip, #1\nlsl ip, r7, #0x10\nlsr ip, ip, #0x18\nadd r6, r3, ip\nadd r6, r6, #1\nasr r8, r6, #1\nlsl r6, r7, #8\nlsr r6, r6, #0x18\nstr r8, [sp, #0x24]\nadd r8, ip, r6\nadd r8, r8, #1\nasr fp, r8, #1\nadd r8, sp, #0x1c\nlsr r7, r7, #0x18\nstm r8, {r7, fp}\nldr r8, [sp, #0x24]\nadd r7, r6, r7\nadd r7, r7, #1\norr r8, r5, r8, lsl #8\norr r8, r8, fp, lsl #16\nasr r7, r7, #1\norr r7, r8, r7, lsl #24\nstr r7, [r0, #4]\nldrb r7, [r0, #-1]\nldr r8, [sp, #0x30]\nstr r7, [sp, #0x18]\nadd r7, r7, sb\nadd r7, r7, r8, lsl #1\nadd r8, r8, sl\nadd r8, r8, sb, lsl #1\nadd sb, sb, r1\nadd sb, sb, sl, lsl #1\nadd sl, sl, r2\nadd sl, sl, r1, lsl #1\nadd r1, r1, r3\nadd r8, r8, #2\nadd r7, r7, #2\nasr r7, r7, #2\nasr r8, r8, #2\nadd r1, r1, r2, lsl #1\nadd sb, sb, #2\nasr sb, sb, #2\nadd r2, r2, ip\norr fp, r7, r8, lsl #8\nadd sl, sl, #2\nasr sl, sl, #2\norr fp, fp, sb, lsl #16\nadd r2, r2, r3, lsl #1\nadd r2, r2, #2\norr fp, fp, sl, lsl #24\nstr fp, [r0, #0x200]!\nasr r2, r2, #2\nstr r2, [sp, #0x14]\nadd r2, r3, r6\nadd r2, r2, ip, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nstr r2, [sp, #0x10]\nldr r2, [sp, #0x1c]\nadd r1, r1, #2\nadd r2, ip, r2\nadd r2, r2, r6, lsl #1\nadd r2, r2, #2\nasr r3, r2, #2\nldr r2, [sp, #0x14]\nasr r1, r1, #2\norr ip, r1, r2, lsl #8\nldr r2, [sp, #0x10]\norr r6, sl, r1, lsl #8\norr r2, ip, r2, lsl #16\norr r2, r2, r3, lsl #24\nstr r2, [r0, #4]\nldrb r2, [r0, #-1]\nldr r3, [sp, #0x30]\nstr r2, [sp, #0xc]\nadd r2, r2, r3\nldr r3, [sp, #0x18]\nadd r2, r2, r3, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nldr r3, [sp, #0x2c]\nstr r2, [sp, #8]\norr r2, r2, r3, lsl #8\nldr r3, [sp, #0x28]\norr r2, r2, r3, lsl #16\norr r2, r2, lr, lsl #24\nstr r2, [r0, #0x200]!\nldr r3, [sp, #0x24]\norr r2, r4, r5, lsl #8\nldr fp, [sp, #0x20]\norr r2, r2, r3, lsl #16\norr r2, r2, fp, lsl #24\nstr r2, [r0, #4]\nldrb r3, [r0, #-1]\nldr r2, [sp, #0x18]\nadd ip, r3, r2\nldr r2, [sp, #0xc]\nadd r2, ip, r2, lsl #1\nadd r2, r2, #2\nasr ip, r2, #2\norr r2, ip, r7, lsl #8\norr r2, r2, r8, lsl #16\norr r2, r2, sb, lsl #24\nstr r2, [r0, #0x200]!\nldr r2, [sp, #0x14]\norr r6, r6, r2, lsl #16\nldr r2, [sp, #0x10]\norr r2, r6, r2, lsl #24\nstr r2, [r0, #4]\nldrb r6, [r0, #-1]\nldr r2, [sp, #0xc]\nldr fp, [sp, #8]\nadd r2, r6, r2\nadd r2, r2, r3, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nstr r2, [sp, #4]\norr r2, r2, fp, lsl #8\nldr fp, [sp, #0x2c]\norr r2, r2, fp, lsl #16\nldr fp, [sp, #0x28]\norr r2, r2, fp, lsl #24\nstr r2, [r0, #0x200]!\norr r2, lr, r4, lsl #8\nldr fp, [sp, #0x24]\norr r2, r2, r5, lsl #16\norr r2, r2, fp, lsl #24\nstr r2, [r0, #4]\nldrb fp, [r0, #-1]\nadd r2, fp, r3\nadd r2, r2, r6, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nstr r2, [sp]\norr r2, r2, ip, lsl #8\norr r2, r2, r7, lsl #16\norr r2, r2, r8, lsl #24\nstr r2, [r0, #0x200]!\norr r2, sb, sl, lsl #8\norr r3, r2, r1, lsl #16\nldr r2, [sp, #0x14]\norr r2, r3, r2, lsl #24\nstr r2, [r0, #4]\nldrb r2, [r0, #-1]\nadd r3, r2, r6\nadd r3, r3, fp, lsl #1\nadd r3, r3, #2\nldr r6, [sp, #4]\nasr r3, r3, #2\norr r3, r3, r6, lsl #8\nldr r6, [sp, #8]\norr r3, r3, r6, lsl #16\nldr r6, [sp, #0x2c]\norr r3, r3, r6, lsl #24\nstr r3, [r0, #0x200]!\nldr r3, [sp, #0x28]\norr r3, r3, lr, lsl #8\norr r3, r3, r4, lsl #16\norr r3, r3, r5, lsl #24\nstr r3, [r0, #4]\nldrb r3, [r0, #-1]\nadd r3, r3, fp\nadd r2, r3, r2, lsl #1\nadd r2, r2, #2\nasr r2, r2, #2\nldr r3, [sp]\norr r2, r2, r3, lsl #8\norr r2, r2, ip, lsl #16\norr r2, r2, r7, lsl #24\nadd r0, r0, #0x200\nstr r2, [r0]\norr r2, r8, sb, lsl #8\norr r2, r2, sl, lsl #16\norr r1, r2, r1, lsl #24\nstr r1, [r0, #4]\nadd sp, sp, #0x34\nsub fp, r0, #0xe00\npop {r0, r1, r2, r3, sl, ip, pc}\n");
}

// DECOMP_FUNC(0x002a263c, 1008)
extern "C" u32 __h18_lift_002a263c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a263c");
extern "C" u32 __h18_lift_002a263c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

// DECOMP_FUNC(0x00207554, 1572)
extern "C" u32 __h18_lift_00207554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00207554");
extern "C" u32 __h18_lift_00207554(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = (r0) + (0x10u);
    r1 = 0x4ea81cu;
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    { u32 _b = r4;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    r3 = (r1) + (0x100u);
    r2 = (r1) + (0x110u);
    r12 = (r1) + (0x110u);
    s[1] = 0x3f000000u;
    s[2] = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    r3 = r2;
    s[10] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    r2 = (r1) + (0x100u);
    s[5] = _cfg_rd32(r3);
    s[4] = _cfg_rd32((r1 + 0x100u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r3 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r3 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r3 + 0xcu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    r3 = r2;
    r2 = (r1) + (0x120u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x10cu), s[4]);
    { u32 _b = r3;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    r2 = (r0) + (0x20u);
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    r2 = (r0) + (0x10u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    r2 = (r1) + (0x100u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    s[5] = _cfg_rd32((r1 + 0x110u));
    s[4] = _cfg_rd32((r1 + 0x100u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r1 + 0x114u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r12 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r12 + 0xcu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r2 + 0xcu), s[4]);
    s[5] = _cfg_rd32((r1 + 0x120u));
    s[4] = _cfg_rd32((r1 + 0x100u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r1 + 0x124u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r1 + 0x128u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r1 + 0x12cu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x10cu), s[4]);
    _cfg_wr32(r12, s[1]);
    _cfg_wr32((r12 + 0x4u), s[1]);
    _cfg_wr32((r12 + 0x8u), s[1]);
    _cfg_wr32((r12 + 0xcu), s[2]);
    s[4] = _cfg_rd32((r1 + 0x100u));
    s[5] = _cfg_rd32(r12);
    r2 = (r1) + (0x100u);
    r3 = r12;
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    r4 = (r0) + (0x20u);
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r12 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r12 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r12 + 0xcu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    r12 = (r2) + (0x4u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x10cu), s[4]);
    s[12] = _cfg_rd32((r0 + 0x2cu));
    s[11] = _cfg_rd32(r2);
    s[9] = _cfg_rd32((r2 + 0xcu));
    { u32 _b = r4;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r4 = (r0) + (0x10u);
    { u32 _b = r12;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    }
    r12 = (r1) + (0x110u);
    _cfg_wr32((r2 + 0xcu), s[12]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[12] = _cfg_rd32((r0 + 0x1cu));
    { u32 _b = r4;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r3 + 0xcu), s[12]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[5] = s[4];
    s[4] = _cfg_rd32(r2);
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32(r2, s[4]);
    s[4] = _cfg_rd32((r2 + 0x4u));
    s[5] = _cfg_rd32((r3 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r2 + 0x4u), s[4]);
    s[4] = _cfg_rd32((r2 + 0x8u));
    s[5] = _cfg_rd32((r3 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r2 + 0x8u), s[4]);
    s[5] = _cfg_rd32((r3 + 0xcu));
    s[4] = _cfg_rd32((r2 + 0xcu));
    r3 = r2;
    r4 = (r3) + (0x4u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r2 + 0xcu), s[4]);
    s[12] = _cfg_rd32(r3);
    r2 = (r1) + (0x124u);
    { u32 _b = r4;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r1 + 0x120u), s[12]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    r2 = (r0) + (0x30u);
    s[12] = _cfg_rd32((r0 + 0x3cu));
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r2 = (r0) + (0x20u);
    _cfg_wr32((r3 + 0xcu), s[12]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[12] = _cfg_rd32((r0 + 0x2cu));
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r2 = (r1) + (0x100u);
    _cfg_wr32((r1 + 0x11cu), s[12]);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[5] = _cfg_rd32(r12);
    s[4] = _cfg_rd32((r1 + 0x100u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r12 + 0x4u));
    s[13] = s[10];
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r12 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r12 + 0xcu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    _cfg_wr32((r2 + 0xcu), s[4]);
    s[5] = _cfg_rd32((r1 + 0x120u));
    s[4] = _cfg_rd32((r1 + 0x100u));
    r2 = (r12) + (0x4u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x100u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[5] = _cfg_rd32((r1 + 0x124u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x104u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x108u));
    s[5] = _cfg_rd32((r1 + 0x128u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x108u), s[4]);
    s[5] = _cfg_rd32((r1 + 0x12cu));
    s[4] = _cfg_rd32((r1 + 0x10cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    s[5] = s[1];
    _cfg_wr32((r1 + 0x10cu), s[4]);
    s[4] = s[1];
    _cfg_wr32(r12, s[1]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    r2 = (r1) + (0x100u);
    _cfg_wr32((r12 + 0xcu), s[2]);
    s[1] = _cfg_rd32((r1 + 0x100u));
    s[2] = _cfg_rd32(r12);
    s[4] = 0x40400000u;
    s[5] = 0x3f800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    r4 = r2;
    r3 = r2;
    r2 = (r1) + (0x110u);
    _cfg_wr32((r1 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x104u));
    s[2] = _cfg_rd32((r12 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x108u));
    s[2] = _cfg_rd32((r12 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x108u), s[1]);
    s[2] = _cfg_rd32((r12 + 0xcu));
    s[1] = _cfg_rd32((r1 + 0x10cu));
    r12 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = 0x40000000u;
    s[12] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[2]));
    s[13] = _cfg_u32(_cfg_f32(s[13]) - (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[10]) - _cfg_f32(s[3]));
    _cfg_wr32((r1 + 0x10cu), s[1]);
    s[1] = 0xc0000000u;
    s[6] = _cfg_rd32(r4);
    s[1] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[1]));
    s[12] = _cfg_u32(_cfg_f32(s[12]) - (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[13]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r4 + 0x4u));
    s[5] = _cfg_rd32((r4 + 0x8u));
    s[4] = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r3, s[12]);
    _cfg_wr32((r3 + 0x4u), s[12]);
    _cfg_wr32((r3 + 0x8u), s[12]);
    _cfg_wr32((r3 + 0xcu), r12);
    r3 = (r0) + (0x14u);
    s[10] = _cfg_rd32((r0 + 0x10u));
    { u32 _b = r3;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    r3 = (r2) + (0x4u);
    _cfg_wr32((r1 + 0x110u), s[10]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[12]);
    _cfg_wr32(_b + 4u, s[13]);
    _cfg_wr32(_b + 8u, s[14]);
    }
    r3 = r2;
    s[12] = _cfg_rd32(r2);
    s[10] = _cfg_rd32(r4);
    r2 = r4;
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[12]));
    _cfg_wr32(r4, s[10]);
    s[10] = _cfg_rd32((r4 + 0x4u));
    s[12] = _cfg_rd32((r3 + 0x4u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[12]));
    _cfg_wr32((r4 + 0x4u), s[10]);
    s[10] = _cfg_rd32((r4 + 0x8u));
    s[12] = _cfg_rd32((r3 + 0x8u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[12]));
    _cfg_wr32((r4 + 0x8u), s[10]);
    s[12] = _cfg_rd32((r3 + 0xcu));
    goto L_00207950;
L_00207950:;
    s[10] = _cfg_rd32((r4 + 0xcu));
    r2 = (r2) + (0x4u);
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[12]));
    _cfg_wr32((r4 + 0xcu), s[10]);
    s[10] = _cfg_rd32(r4);
    s[14] = _cfg_rd32((r4 + 0xcu));
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    }
    r2 = (r1) + (0x124u);
    _cfg_wr32((r1 + 0x120u), s[10]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[12]);
    _cfg_wr32(_b + 4u, s[13]);
    _cfg_wr32(_b + 8u, s[14]);
    }
    r2 = (r3) + (0x4u);
    _cfg_wr32(r4, s[0]);
    _cfg_wr32((r4 + 0x4u), s[0]);
    _cfg_wr32((r4 + 0x8u), s[0]);
    _cfg_wr32((r4 + 0xcu), r12);
    _cfg_wr32(r3, s[11]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[7]);
    _cfg_wr32(_b + 4u, s[8]);
    }
    r2 = r4;
    _cfg_wr32((r3 + 0xcu), s[9]);
    s[7] = _cfg_rd32(r3);
    s[0] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    _cfg_wr32(r4, s[0]);
    s[0] = _cfg_rd32((r4 + 0x4u));
    s[7] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    _cfg_wr32((r4 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[7] = _cfg_rd32((r3 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[7] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_rd32((r4 + 0xcu));
    r3 = r2;
    r2 = (r1) + (0x110u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    _cfg_wr32((r4 + 0xcu), s[0]);
    s[7] = _cfg_rd32(r3);
    s[0] = _cfg_rd32((r1 + 0x120u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[7]));
    _cfg_wr32((r1 + 0x120u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x124u));
    s[7] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[7]));
    _cfg_wr32((r1 + 0x124u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x128u));
    s[7] = _cfg_rd32((r3 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[7]));
    _cfg_wr32((r1 + 0x128u), s[0]);
    s[7] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_rd32((r1 + 0x12cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[7]));
    _cfg_wr32((r1 + 0x12cu), s[0]);
    _cfg_wr32(r3, s[2]);
    _cfg_wr32((r3 + 0x4u), s[2]);
    _cfg_wr32((r3 + 0x8u), s[2]);
    _cfg_wr32((r3 + 0xcu), r12);
    _cfg_wr32((r1 + 0x110u), s[6]);
    _cfg_wr32((r1 + 0x114u), s[3]);
    _cfg_wr32((r1 + 0x118u), s[5]);
    _cfg_wr32((r1 + 0x11cu), s[4]);
    r3 = r2;
    s[0] = _cfg_rd32(r4);
    s[2] = _cfg_rd32(r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32(r4, s[0]);
    s[0] = _cfg_rd32((r4 + 0x4u));
    s[2] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[2] = _cfg_rd32((r3 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[2] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_rd32((r4 + 0xcu));
    r3 = r4;
    r2 = r3;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    r0 = (r0) + (0x20u);
    r3 = (r1) + (0x110u);
    _cfg_wr32((r4 + 0xcu), s[0]);
    s[0] = _cfg_rd32((r1 + 0x120u));
    s[2] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x120u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x124u));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x124u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x128u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x128u), s[0]);
    s[2] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32((r1 + 0x12cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0x12cu), s[0]);
    _cfg_wr32(r2, s[1]);
    _cfg_wr32((r2 + 0x4u), s[1]);
    _cfg_wr32((r2 + 0x8u), s[1]);
    _cfg_wr32((r2 + 0xcu), r12);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[1] = _cfg_rd32((r1 + 0x110u));
    s[0] = _cfg_rd32((r1 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x11cu));
    s[0] = _cfg_rd32((r1 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x10cu), s[0]);
    s[1] = _cfg_rd32((r1 + 0x120u));
    s[0] = _cfg_rd32((r1 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x124u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x128u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x12cu));
    s[0] = _cfg_rd32((r1 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x10cu), s[0]);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00162ba4, 2344)
extern "C" __attribute__((naked)) void func_00162ba4() {
    asm volatile("push {r0, lr}\nldr r1, [r0]\nldr r2, [r0, #4]\nldr r3, [r0, #8]\nmov ip, #4\n.L_00162ba4_00162bb8:\npld [r1, #0x20]\nldrd sl, fp, [r1, #0x18]\nldrd r8, sb, [r1, #0x10]\nldrd r6, r7, [r1, #8]\nldrd r4, r5, [r1], #0x20\nstrd sl, fp, [r2, #0x18]\nstrd r8, sb, [r2, #0x10]\nstrd r6, r7, [r2, #8]\nstrd r4, r5, [r2], #0x20\nsubs r3, r3, #0x20\nbgt .L_00162ba4_00162bb8\nadd r1, r1, r3\nadd r2, r2, r3\nldr r3, [r0, #8]\nadd r1, r1, #0x400\nadd r2, r2, #0x400\nsub r1, r1, r3\nsub r2, r2, r3\nsubs ip, ip, #1\nbne .L_00162ba4_00162bb8\nldr r4, [r0, #0xc]\nldr r1, [r0]\nldr r2, [r0, #4]\nsub r4, r4, #4\nldr r3, [r0, #8]\nadd r1, r1, r4, lsl #10\nadd r2, r2, r4, lsl #10\nmov ip, #4\n.L_00162ba4_00162c28:\npld [r1, #0x20]\nldrd sl, fp, [r1, #0x18]\nldrd r8, sb, [r1, #0x10]\nldrd r6, r7, [r1, #8]\nldrd r4, r5, [r1], #0x20\nstrd sl, fp, [r2, #0x18]\nstrd r8, sb, [r2, #0x10]\nstrd r6, r7, [r2, #8]\nstrd r4, r5, [r2], #0x20\nsubs r3, r3, #0x20\nbgt .L_00162ba4_00162c28\nadd r1, r1, r3\nadd r2, r2, r3\nldr r3, [r0, #8]\nadd r1, r1, #0x400\nadd r2, r2, #0x400\nsub r1, r1, r3\nsub r2, r2, r3\nsubs ip, ip, #1\nbne .L_00162ba4_00162c28\nldr r8, [r0, #0x10]\nldr sb, [r0, #0x14]\nldr r2, [r0, #8]\nldr r3, [r0, #0xc]\norr r8, r8, r8, lsl #8\norr r8, r8, r8, lsl #16\nstr r8, [sp, #-4]!\nldr r8, [r0, #4]\nldr r0, [r0]\nsub r3, r3, #8\nsub r2, r2, #0x18\nstrd r2, r3, [sp, #-8]!\nldr ip, [pc, #-0xf68]\nldr lr, [pc, #-0xf68]\nadd r0, r0, #0x2000\nadd r8, r8, #0x2000\nstr r2, [sp, #-4]!\norr sb, sb, sb, lsl #8\norr sb, sb, sb, lsl #16\n.L_00162ba4_00162cc4:\npld [r0, #-0xfc0]\nldr fp, [r0, #0xc00]\nldr r7, [r0, #0x800]\nldr r4, [r0, #0x400]\nldr r3, [r0], #-0x400\nstr fp, [r8, #0xc00]\nstr r7, [r8, #0x800]\nstr r4, [r8, #0x400]\nsub r8, r8, #0x400\nldr sl, [r0, #-0xc00]\nldr r6, [r0, #-0x800]\nldr r1, [r0, #-0x400]\nldr r2, [r0], #0x404\nstr sl, [r8, #-0xc00]\nstr r6, [r8, #-0x800]\nstr r1, [r8, #-0x400]\nadd r8, r8, #0x400\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x400]\nstr fp, [r8]\npld [r0, #-0xbc0]\nldr fp, [r0, #0xc00]\nldr r7, [r0, #0x800]\nldr r4, [r0, #0x400]\nldr r3, [r0], #-0x400\nstr fp, [r8, #0xc04]\nstr r7, [r8, #0x804]\nstr r4, [r8, #0x404]\nsub r8, r8, #0x400\nldr sl, [r0, #-0xc00]\nldr r6, [r0, #-0x800]\nldr r1, [r0, #-0x400]\nldr r2, [r0], #0x404\nstr sl, [r8, #-0xbfc]\nstr r6, [r8, #-0x7fc]\nstr r1, [r8, #-0x3fc]\nadd r8, r8, #0x400\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x3fc]\nstr fp, [r8, #4]\npld [r0, #-0x7c0]\nldr fp, [r0, #0xc00]\nldr r7, [r0, #0x800]\nldr r4, [r0, #0x400]\nldr r3, [r0], #-0x400\nstr fp, [r8, #0xc08]\nstr r7, [r8, #0x808]\nstr r4, [r8, #0x408]\nsub r8, r8, #0x400\nldr sl, [r0, #-0xc00]\nldr r6, [r0, #-0x800]\nldr r1, [r0, #-0x400]\nldr r2, [r0], #0x404\nstr sl, [r8, #-0xbf8]\nstr r6, [r8, #-0x7f8]\nstr r1, [r8, #-0x3f8]\nadd r8, r8, #0x400\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x3f8]\nstr fp, [r8, #8]\npld [r0, #-0x3c0]\nldr fp, [r0, #0xc00]\nldr r7, [r0, #0x800]\nldr r4, [r0, #0x400]\nldr r3, [r0], #-0x400\nstr fp, [r8, #0xc0c]\nstr r7, [r8, #0x80c]\nstr r4, [r8, #0x40c]\nsub r8, r8, #0x400\nldr sl, [r0, #-0xc00]\nldr r6, [r0, #-0x800]\nldr r1, [r0, #-0x400]\nldr r2, [r0], #0x404\nstr sl, [r8, #-0xbf4]\nstr r6, [r8, #-0x7f4]\nstr r1, [r8, #-0x3f4]\nadd r8, r8, #0x400\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x3f4]\nstr fp, [r8, #0xc]\npld [r0, #0x40]\nldr fp, [r0, #0xc00]\nldr r7, [r0, #0x800]\nldr r4, [r0, #0x400]\nldr r3, [r0], #-0x400\nstr fp, [r8, #0xc10]\nstr r7, [r8, #0x810]\nstr r4, [r8, #0x410]\nsub r8, r8, #0x400\nldr sl, [r0, #-0xc00]\nldr r6, [r0, #-0x800]\nldr r1, [r0, #-0x400]\nldr r2, [r0], #0x404\nstr sl, [r8, #-0xbf0]\nstr r6, [r8, #-0x7f0]\nstr r1, [r8, #-0x3f0]\nadd r8, r8, #0x400\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x3f0]\nstr fp, [r8, #0x10]\npld [r0, #0x440]\nldr fp, [r0, #0xc00]\nldr r7, [r0, #0x800]\nldr r4, [r0, #0x400]\nldr r3, [r0], #-0x400\nstr fp, [r8, #0xc14]\nstr r7, [r8, #0x814]\nstr r4, [r8, #0x414]\nsub r8, r8, #0x400\nldr sl, [r0, #-0xc00]\nldr r6, [r0, #-0x800]\nldr r1, [r0, #-0x400]\nldr r2, [r0], #0x404\nstr sl, [r8, #-0xbec]\nstr r6, [r8, #-0x7ec]\nstr r1, [r8, #-0x3ec]\nadd r8, r8, #0x400\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x3ec]\nstr fp, [r8, #0x14]\npld [r0, #0x840]\nldr fp, [r0, #0xc00]\nldr r7, [r0, #0x800]\nldr r4, [r0, #0x400]\nldr r3, [r0], #-0x400\nstr fp, [r8, #0xc18]\nstr r7, [r8, #0x818]\nstr r4, [r8, #0x418]\nsub r8, r8, #0x400\nldr sl, [r0, #-0xc00]\nldr r6, [r0, #-0x800]\nldr r1, [r0, #-0x400]\nldr r2, [r0], #0x404\nstr sl, [r8, #-0xbe8]\nstr r6, [r8, #-0x7e8]\nstr r1, [r8, #-0x3e8]\nadd r8, r8, #0x400\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x3e8]\nstr fp, [r8, #0x18]\npld [r0, #0xc40]\nldr fp, [r0, #0xc00]\nldr r7, [r0, #0x800]\nldr r4, [r0, #0x400]\nldr r3, [r0], #-0x400\nstr fp, [r8, #0xc1c]\nstr r7, [r8, #0x81c]\nstr r4, [r8, #0x41c]\nsub r8, r8, #0x400\nldr sl, [r0, #-0xc00]\nldr r6, [r0, #-0x800]\nldr r1, [r0, #-0x400]\nldr r2, [r0], #0x404\nstr sl, [r8, #-0xbe4]\nstr r6, [r8, #-0x7e4]\nstr r1, [r8, #-0x3e4]\nadd r8, r8, #0x400\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x3e4]\nstr fp, [r8, #0x1c]\nldr r1, [sp]\nadd r8, r8, #0x20\nsubs r1, r1, #0x20\nstrgt r1, [sp]\nbgt .L_00162ba4_00162cc4\nadds r1, r1, #0x18\nbeq .L_00162ba4_00163498\nstr r1, [sp]\n.L_00162ba4_00163304:\nldr fp, [r0, #0xc00]\nldr r7, [r0, #0x800]\nldr r4, [r0, #0x400]\nldr r3, [r0], #-0x400\nstr fp, [r8, #0xc00]\nstr r7, [r8, #0x800]\nstr r4, [r8, #0x400]\nsub r8, r8, #0x400\nldr sl, [r0, #-0xc00]\nldr r6, [r0, #-0x800]\nldr r1, [r0, #-0x400]\nldr r2, [r0], #0x404\nstr sl, [r8, #-0xc00]\nstr r6, [r8, #-0x800]\nstr r1, [r8, #-0x400]\nadd r8, r8, #0x400\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x400]\nstr fp, [r8]\nldr fp, [r0, #0xc00]\nldr r7, [r0, #0x800]\nldr r4, [r0, #0x400]\nldr r3, [r0], #-0x400\nstr fp, [r8, #0xc04]\nstr r7, [r8, #0x804]\nstr r4, [r8, #0x404]\nsub r8, r8, #0x400\nldr sl, [r0, #-0xc00]\nldr r6, [r0, #-0x800]\nldr r1, [r0, #-0x400]\nldr r2, [r0], #0x404\nstr sl, [r8, #-0xbfc]\nstr r6, [r8, #-0x7fc]\nstr r1, [r8, #-0x3fc]\nadd r8, r8, #0x400\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x3fc]\nstr fp, [r8, #4]\nldr r1, [sp]\nadd r8, r8, #8\nsubs r1, r1, #8\nstrgt r1, [sp]\nbgt .L_00162ba4_00163304\n.L_00162ba4_00163498:\nldrd r2, r3, [sp, #4]\nadd r0, r0, #0x2000\nadd r8, r8, #0x2000\nsub r0, r0, #0x18\nsub r8, r8, #0x18\nsubs r3, r3, #8\nsubne r0, r0, r2\nsubne r8, r8, r2\nstrne r2, [sp]\nstrne r3, [sp, #8]\nbne .L_00162ba4_00162cc4\nadd sp, sp, #0x10\npop {r0, pc}\n");
}

// DECOMP_FUNC(0x0016691c, 2344)
extern "C" __attribute__((naked)) void func_0016691c() {
    asm volatile("push {r0, lr}\nldr r1, [r0]\nldr r2, [r0, #4]\nldr r3, [r0, #8]\nmov ip, #4\n.L_0016691c_00166930:\npld [r1, #0x20]\nldrd sl, fp, [r1, #0x18]\nldrd r8, sb, [r1, #0x10]\nldrd r6, r7, [r1, #8]\nldrd r4, r5, [r1], #0x20\nstrd sl, fp, [r2, #0x18]\nstrd r8, sb, [r2, #0x10]\nstrd r6, r7, [r2, #8]\nstrd r4, r5, [r2], #0x20\nsubs r3, r3, #0x20\nbgt .L_0016691c_00166930\nadd r1, r1, r3\nadd r2, r2, r3\nldr r3, [r0, #8]\nadd r1, r1, #0x100\nadd r2, r2, #0x100\nsub r1, r1, r3\nsub r2, r2, r3\nsubs ip, ip, #1\nbne .L_0016691c_00166930\nldr r4, [r0, #0xc]\nldr r1, [r0]\nldr r2, [r0, #4]\nsub r4, r4, #4\nldr r3, [r0, #8]\nadd r1, r1, r4, lsl #8\nadd r2, r2, r4, lsl #8\nmov ip, #4\n.L_0016691c_001669a0:\npld [r1, #0x20]\nldrd sl, fp, [r1, #0x18]\nldrd r8, sb, [r1, #0x10]\nldrd r6, r7, [r1, #8]\nldrd r4, r5, [r1], #0x20\nstrd sl, fp, [r2, #0x18]\nstrd r8, sb, [r2, #0x10]\nstrd r6, r7, [r2, #8]\nstrd r4, r5, [r2], #0x20\nsubs r3, r3, #0x20\nbgt .L_0016691c_001669a0\nadd r1, r1, r3\nadd r2, r2, r3\nldr r3, [r0, #8]\nadd r1, r1, #0x100\nadd r2, r2, #0x100\nsub r1, r1, r3\nsub r2, r2, r3\nsubs ip, ip, #1\nbne .L_0016691c_001669a0\nldr r8, [r0, #0x10]\nldr sb, [r0, #0x14]\nldr r2, [r0, #8]\nldr r3, [r0, #0xc]\norr r8, r8, r8, lsl #8\norr r8, r8, r8, lsl #16\nstr r8, [sp, #-4]!\nldr r8, [r0, #4]\nldr r0, [r0]\nsub r3, r3, #8\nsub r2, r2, #0x18\nstrd r2, r3, [sp, #-8]!\nldr ip, [pc, #-0xf68]\nldr lr, [pc, #-0xf68]\nadd r0, r0, #0x800\nadd r8, r8, #0x800\nstr r2, [sp, #-4]!\norr sb, sb, sb, lsl #8\norr sb, sb, sb, lsl #16\n.L_0016691c_00166a3c:\npld [r0, #-0x3c0]\nldr fp, [r0, #0x300]\nldr r7, [r0, #0x200]\nldr r4, [r0, #0x100]\nldr r3, [r0], #-0x100\nstr fp, [r8, #0x300]\nstr r7, [r8, #0x200]\nstr r4, [r8, #0x100]\nsub r8, r8, #0x100\nldr sl, [r0, #-0x300]\nldr r6, [r0, #-0x200]\nldr r1, [r0, #-0x100]\nldr r2, [r0], #0x104\nstr sl, [r8, #-0x300]\nstr r6, [r8, #-0x200]\nstr r1, [r8, #-0x100]\nadd r8, r8, #0x100\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x100]\nstr fp, [r8]\npld [r0, #-0x2c0]\nldr fp, [r0, #0x300]\nldr r7, [r0, #0x200]\nldr r4, [r0, #0x100]\nldr r3, [r0], #-0x100\nstr fp, [r8, #0x304]\nstr r7, [r8, #0x204]\nstr r4, [r8, #0x104]\nsub r8, r8, #0x100\nldr sl, [r0, #-0x300]\nldr r6, [r0, #-0x200]\nldr r1, [r0, #-0x100]\nldr r2, [r0], #0x104\nstr sl, [r8, #-0x2fc]\nstr r6, [r8, #-0x1fc]\nstr r1, [r8, #-0xfc]\nadd r8, r8, #0x100\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0xfc]\nstr fp, [r8, #4]\npld [r0, #-0x1c0]\nldr fp, [r0, #0x300]\nldr r7, [r0, #0x200]\nldr r4, [r0, #0x100]\nldr r3, [r0], #-0x100\nstr fp, [r8, #0x308]\nstr r7, [r8, #0x208]\nstr r4, [r8, #0x108]\nsub r8, r8, #0x100\nldr sl, [r0, #-0x300]\nldr r6, [r0, #-0x200]\nldr r1, [r0, #-0x100]\nldr r2, [r0], #0x104\nstr sl, [r8, #-0x2f8]\nstr r6, [r8, #-0x1f8]\nstr r1, [r8, #-0xf8]\nadd r8, r8, #0x100\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0xf8]\nstr fp, [r8, #8]\npld [r0, #-0xc0]\nldr fp, [r0, #0x300]\nldr r7, [r0, #0x200]\nldr r4, [r0, #0x100]\nldr r3, [r0], #-0x100\nstr fp, [r8, #0x30c]\nstr r7, [r8, #0x20c]\nstr r4, [r8, #0x10c]\nsub r8, r8, #0x100\nldr sl, [r0, #-0x300]\nldr r6, [r0, #-0x200]\nldr r1, [r0, #-0x100]\nldr r2, [r0], #0x104\nstr sl, [r8, #-0x2f4]\nstr r6, [r8, #-0x1f4]\nstr r1, [r8, #-0xf4]\nadd r8, r8, #0x100\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0xf4]\nstr fp, [r8, #0xc]\npld [r0, #0x40]\nldr fp, [r0, #0x300]\nldr r7, [r0, #0x200]\nldr r4, [r0, #0x100]\nldr r3, [r0], #-0x100\nstr fp, [r8, #0x310]\nstr r7, [r8, #0x210]\nstr r4, [r8, #0x110]\nsub r8, r8, #0x100\nldr sl, [r0, #-0x300]\nldr r6, [r0, #-0x200]\nldr r1, [r0, #-0x100]\nldr r2, [r0], #0x104\nstr sl, [r8, #-0x2f0]\nstr r6, [r8, #-0x1f0]\nstr r1, [r8, #-0xf0]\nadd r8, r8, #0x100\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0xf0]\nstr fp, [r8, #0x10]\npld [r0, #0x140]\nldr fp, [r0, #0x300]\nldr r7, [r0, #0x200]\nldr r4, [r0, #0x100]\nldr r3, [r0], #-0x100\nstr fp, [r8, #0x314]\nstr r7, [r8, #0x214]\nstr r4, [r8, #0x114]\nsub r8, r8, #0x100\nldr sl, [r0, #-0x300]\nldr r6, [r0, #-0x200]\nldr r1, [r0, #-0x100]\nldr r2, [r0], #0x104\nstr sl, [r8, #-0x2ec]\nstr r6, [r8, #-0x1ec]\nstr r1, [r8, #-0xec]\nadd r8, r8, #0x100\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0xec]\nstr fp, [r8, #0x14]\npld [r0, #0x240]\nldr fp, [r0, #0x300]\nldr r7, [r0, #0x200]\nldr r4, [r0, #0x100]\nldr r3, [r0], #-0x100\nstr fp, [r8, #0x318]\nstr r7, [r8, #0x218]\nstr r4, [r8, #0x118]\nsub r8, r8, #0x100\nldr sl, [r0, #-0x300]\nldr r6, [r0, #-0x200]\nldr r1, [r0, #-0x100]\nldr r2, [r0], #0x104\nstr sl, [r8, #-0x2e8]\nstr r6, [r8, #-0x1e8]\nstr r1, [r8, #-0xe8]\nadd r8, r8, #0x100\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0xe8]\nstr fp, [r8, #0x18]\npld [r0, #0x340]\nldr fp, [r0, #0x300]\nldr r7, [r0, #0x200]\nldr r4, [r0, #0x100]\nldr r3, [r0], #-0x100\nstr fp, [r8, #0x31c]\nstr r7, [r8, #0x21c]\nstr r4, [r8, #0x11c]\nsub r8, r8, #0x100\nldr sl, [r0, #-0x300]\nldr r6, [r0, #-0x200]\nldr r1, [r0, #-0x100]\nldr r2, [r0], #0x104\nstr sl, [r8, #-0x2e4]\nstr r6, [r8, #-0x1e4]\nstr r1, [r8, #-0xe4]\nadd r8, r8, #0x100\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0xe4]\nstr fp, [r8, #0x1c]\nldr r1, [sp]\nadd r8, r8, #0x20\nsubs r1, r1, #0x20\nstrgt r1, [sp]\nbgt .L_0016691c_00166a3c\nadds r1, r1, #0x18\nbeq .L_0016691c_00167210\nstr r1, [sp]\n.L_0016691c_0016707c:\nldr fp, [r0, #0x300]\nldr r7, [r0, #0x200]\nldr r4, [r0, #0x100]\nldr r3, [r0], #-0x100\nstr fp, [r8, #0x300]\nstr r7, [r8, #0x200]\nstr r4, [r8, #0x100]\nsub r8, r8, #0x100\nldr sl, [r0, #-0x300]\nldr r6, [r0, #-0x200]\nldr r1, [r0, #-0x100]\nldr r2, [r0], #0x104\nstr sl, [r8, #-0x300]\nstr r6, [r8, #-0x200]\nstr r1, [r8, #-0x100]\nadd r8, r8, #0x100\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x100]\nstr fp, [r8]\nldr fp, [r0, #0x300]\nldr r7, [r0, #0x200]\nldr r4, [r0, #0x100]\nldr r3, [r0], #-0x100\nstr fp, [r8, #0x304]\nstr r7, [r8, #0x204]\nstr r4, [r8, #0x104]\nsub r8, r8, #0x100\nldr sl, [r0, #-0x300]\nldr r6, [r0, #-0x200]\nldr r1, [r0, #-0x100]\nldr r2, [r0], #0x104\nstr sl, [r8, #-0x2fc]\nstr r6, [r8, #-0x1fc]\nstr r1, [r8, #-0xfc]\nadd r8, r8, #0x100\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0xfc]\nstr fp, [r8, #4]\nldr r1, [sp]\nadd r8, r8, #8\nsubs r1, r1, #8\nstrgt r1, [sp]\nbgt .L_0016691c_0016707c\n.L_0016691c_00167210:\nldrd r2, r3, [sp, #4]\nadd r0, r0, #0x800\nadd r8, r8, #0x800\nsub r0, r0, #0x18\nsub r8, r8, #0x18\nsubs r3, r3, #8\nsubne r0, r0, r2\nsubne r8, r8, r2\nstrne r2, [sp]\nstrne r3, [sp, #8]\nbne .L_0016691c_00166a3c\nadd sp, sp, #0x10\npop {r0, pc}\n");
}

// DECOMP_FUNC(0x0016a694, 2344)
extern "C" __attribute__((naked)) void func_0016a694() {
    asm volatile("push {r0, lr}\nldr r1, [r0]\nldr r2, [r0, #4]\nldr r3, [r0, #8]\nmov ip, #4\n.L_0016a694_0016a6a8:\npld [r1, #0x20]\nldrd sl, fp, [r1, #0x18]\nldrd r8, sb, [r1, #0x10]\nldrd r6, r7, [r1, #8]\nldrd r4, r5, [r1], #0x20\nstrd sl, fp, [r2, #0x18]\nstrd r8, sb, [r2, #0x10]\nstrd r6, r7, [r2, #8]\nstrd r4, r5, [r2], #0x20\nsubs r3, r3, #0x20\nbgt .L_0016a694_0016a6a8\nadd r1, r1, r3\nadd r2, r2, r3\nldr r3, [r0, #8]\nadd r1, r1, #0x200\nadd r2, r2, #0x200\nsub r1, r1, r3\nsub r2, r2, r3\nsubs ip, ip, #1\nbne .L_0016a694_0016a6a8\nldr r4, [r0, #0xc]\nldr r1, [r0]\nldr r2, [r0, #4]\nsub r4, r4, #4\nldr r3, [r0, #8]\nadd r1, r1, r4, lsl #9\nadd r2, r2, r4, lsl #9\nmov ip, #4\n.L_0016a694_0016a718:\npld [r1, #0x20]\nldrd sl, fp, [r1, #0x18]\nldrd r8, sb, [r1, #0x10]\nldrd r6, r7, [r1, #8]\nldrd r4, r5, [r1], #0x20\nstrd sl, fp, [r2, #0x18]\nstrd r8, sb, [r2, #0x10]\nstrd r6, r7, [r2, #8]\nstrd r4, r5, [r2], #0x20\nsubs r3, r3, #0x20\nbgt .L_0016a694_0016a718\nadd r1, r1, r3\nadd r2, r2, r3\nldr r3, [r0, #8]\nadd r1, r1, #0x200\nadd r2, r2, #0x200\nsub r1, r1, r3\nsub r2, r2, r3\nsubs ip, ip, #1\nbne .L_0016a694_0016a718\nldr r8, [r0, #0x10]\nldr sb, [r0, #0x14]\nldr r2, [r0, #8]\nldr r3, [r0, #0xc]\norr r8, r8, r8, lsl #8\norr r8, r8, r8, lsl #16\nstr r8, [sp, #-4]!\nldr r8, [r0, #4]\nldr r0, [r0]\nsub r3, r3, #8\nsub r2, r2, #0x18\nstrd r2, r3, [sp, #-8]!\nldr ip, [pc, #-0xf68]\nldr lr, [pc, #-0xf68]\nadd r0, r0, #0x1000\nadd r8, r8, #0x1000\nstr r2, [sp, #-4]!\norr sb, sb, sb, lsl #8\norr sb, sb, sb, lsl #16\n.L_0016a694_0016a7b4:\npld [r0, #-0x7c0]\nldr fp, [r0, #0x600]\nldr r7, [r0, #0x400]\nldr r4, [r0, #0x200]\nldr r3, [r0], #-0x200\nstr fp, [r8, #0x600]\nstr r7, [r8, #0x400]\nstr r4, [r8, #0x200]\nsub r8, r8, #0x200\nldr sl, [r0, #-0x600]\nldr r6, [r0, #-0x400]\nldr r1, [r0, #-0x200]\nldr r2, [r0], #0x204\nstr sl, [r8, #-0x600]\nstr r6, [r8, #-0x400]\nstr r1, [r8, #-0x200]\nadd r8, r8, #0x200\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x200]\nstr fp, [r8]\npld [r0, #-0x5c0]\nldr fp, [r0, #0x600]\nldr r7, [r0, #0x400]\nldr r4, [r0, #0x200]\nldr r3, [r0], #-0x200\nstr fp, [r8, #0x604]\nstr r7, [r8, #0x404]\nstr r4, [r8, #0x204]\nsub r8, r8, #0x200\nldr sl, [r0, #-0x600]\nldr r6, [r0, #-0x400]\nldr r1, [r0, #-0x200]\nldr r2, [r0], #0x204\nstr sl, [r8, #-0x5fc]\nstr r6, [r8, #-0x3fc]\nstr r1, [r8, #-0x1fc]\nadd r8, r8, #0x200\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x1fc]\nstr fp, [r8, #4]\npld [r0, #-0x3c0]\nldr fp, [r0, #0x600]\nldr r7, [r0, #0x400]\nldr r4, [r0, #0x200]\nldr r3, [r0], #-0x200\nstr fp, [r8, #0x608]\nstr r7, [r8, #0x408]\nstr r4, [r8, #0x208]\nsub r8, r8, #0x200\nldr sl, [r0, #-0x600]\nldr r6, [r0, #-0x400]\nldr r1, [r0, #-0x200]\nldr r2, [r0], #0x204\nstr sl, [r8, #-0x5f8]\nstr r6, [r8, #-0x3f8]\nstr r1, [r8, #-0x1f8]\nadd r8, r8, #0x200\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x1f8]\nstr fp, [r8, #8]\npld [r0, #-0x1c0]\nldr fp, [r0, #0x600]\nldr r7, [r0, #0x400]\nldr r4, [r0, #0x200]\nldr r3, [r0], #-0x200\nstr fp, [r8, #0x60c]\nstr r7, [r8, #0x40c]\nstr r4, [r8, #0x20c]\nsub r8, r8, #0x200\nldr sl, [r0, #-0x600]\nldr r6, [r0, #-0x400]\nldr r1, [r0, #-0x200]\nldr r2, [r0], #0x204\nstr sl, [r8, #-0x5f4]\nstr r6, [r8, #-0x3f4]\nstr r1, [r8, #-0x1f4]\nadd r8, r8, #0x200\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x1f4]\nstr fp, [r8, #0xc]\npld [r0, #0x40]\nldr fp, [r0, #0x600]\nldr r7, [r0, #0x400]\nldr r4, [r0, #0x200]\nldr r3, [r0], #-0x200\nstr fp, [r8, #0x610]\nstr r7, [r8, #0x410]\nstr r4, [r8, #0x210]\nsub r8, r8, #0x200\nldr sl, [r0, #-0x600]\nldr r6, [r0, #-0x400]\nldr r1, [r0, #-0x200]\nldr r2, [r0], #0x204\nstr sl, [r8, #-0x5f0]\nstr r6, [r8, #-0x3f0]\nstr r1, [r8, #-0x1f0]\nadd r8, r8, #0x200\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x1f0]\nstr fp, [r8, #0x10]\npld [r0, #0x240]\nldr fp, [r0, #0x600]\nldr r7, [r0, #0x400]\nldr r4, [r0, #0x200]\nldr r3, [r0], #-0x200\nstr fp, [r8, #0x614]\nstr r7, [r8, #0x414]\nstr r4, [r8, #0x214]\nsub r8, r8, #0x200\nldr sl, [r0, #-0x600]\nldr r6, [r0, #-0x400]\nldr r1, [r0, #-0x200]\nldr r2, [r0], #0x204\nstr sl, [r8, #-0x5ec]\nstr r6, [r8, #-0x3ec]\nstr r1, [r8, #-0x1ec]\nadd r8, r8, #0x200\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x1ec]\nstr fp, [r8, #0x14]\npld [r0, #0x440]\nldr fp, [r0, #0x600]\nldr r7, [r0, #0x400]\nldr r4, [r0, #0x200]\nldr r3, [r0], #-0x200\nstr fp, [r8, #0x618]\nstr r7, [r8, #0x418]\nstr r4, [r8, #0x218]\nsub r8, r8, #0x200\nldr sl, [r0, #-0x600]\nldr r6, [r0, #-0x400]\nldr r1, [r0, #-0x200]\nldr r2, [r0], #0x204\nstr sl, [r8, #-0x5e8]\nstr r6, [r8, #-0x3e8]\nstr r1, [r8, #-0x1e8]\nadd r8, r8, #0x200\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x1e8]\nstr fp, [r8, #0x18]\npld [r0, #0x640]\nldr fp, [r0, #0x600]\nldr r7, [r0, #0x400]\nldr r4, [r0, #0x200]\nldr r3, [r0], #-0x200\nstr fp, [r8, #0x61c]\nstr r7, [r8, #0x41c]\nstr r4, [r8, #0x21c]\nsub r8, r8, #0x200\nldr sl, [r0, #-0x600]\nldr r6, [r0, #-0x400]\nldr r1, [r0, #-0x200]\nldr r2, [r0], #0x204\nstr sl, [r8, #-0x5e4]\nstr r6, [r8, #-0x3e4]\nstr r1, [r8, #-0x1e4]\nadd r8, r8, #0x200\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x1e4]\nstr fp, [r8, #0x1c]\nldr r1, [sp]\nadd r8, r8, #0x20\nsubs r1, r1, #0x20\nstrgt r1, [sp]\nbgt .L_0016a694_0016a7b4\nadds r1, r1, #0x18\nbeq .L_0016a694_0016af88\nstr r1, [sp]\n.L_0016a694_0016adf4:\nldr fp, [r0, #0x600]\nldr r7, [r0, #0x400]\nldr r4, [r0, #0x200]\nldr r3, [r0], #-0x200\nstr fp, [r8, #0x600]\nstr r7, [r8, #0x400]\nstr r4, [r8, #0x200]\nsub r8, r8, #0x200\nldr sl, [r0, #-0x600]\nldr r6, [r0, #-0x400]\nldr r1, [r0, #-0x200]\nldr r2, [r0], #0x204\nstr sl, [r8, #-0x600]\nstr r6, [r8, #-0x400]\nstr r1, [r8, #-0x200]\nadd r8, r8, #0x200\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x200]\nstr fp, [r8]\nldr fp, [r0, #0x600]\nldr r7, [r0, #0x400]\nldr r4, [r0, #0x200]\nldr r3, [r0], #-0x200\nstr fp, [r8, #0x604]\nstr r7, [r8, #0x404]\nstr r4, [r8, #0x204]\nsub r8, r8, #0x200\nldr sl, [r0, #-0x600]\nldr r6, [r0, #-0x400]\nldr r1, [r0, #-0x200]\nldr r2, [r0], #0x204\nstr sl, [r8, #-0x5fc]\nstr r6, [r8, #-0x3fc]\nstr r1, [r8, #-0x1fc]\nadd r8, r8, #0x200\nmvn r6, r4\nuhadd8 r6, r6, r1\nuhadd8 r5, r2, r3\nuhadd8 r6, r6, ip\nuqsub8 fp, r1, r2\nuhadd8 r6, r6, ip\nuqsub8 r1, r2, r1\nuqsub8 r7, r6, lr\nuqsub8 r6, lr, r6\nuqadd8 sl, r5, r7\nuadd8 r1, r1, fp\nuqsub8 sl, sl, r6\nuqsub8 fp, r5, r7\nuqsub8 r5, r3, r4\nuqadd8 fp, fp, r6\nuqsub8 r4, r4, r3\nldr r7, [sp, #0xc]\nssub8 r1, r1, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r4, r4, r5\nuqsub8 r5, r2, r3\nuqsub8 r6, r3, r2\nssub8 r4, r4, sb\nsel sl, r2, sl\nsel fp, r3, fp\nuadd8 r5, r5, r6\nssub8 r5, r5, r7\nsel sl, r2, sl\nsel fp, r3, fp\nstr sl, [r8, #-0x1fc]\nstr fp, [r8, #4]\nldr r1, [sp]\nadd r8, r8, #8\nsubs r1, r1, #8\nstrgt r1, [sp]\nbgt .L_0016a694_0016adf4\n.L_0016a694_0016af88:\nldrd r2, r3, [sp, #4]\nadd r0, r0, #0x1000\nadd r8, r8, #0x1000\nsub r0, r0, #0x18\nsub r8, r8, #0x18\nsubs r3, r3, #8\nsubne r0, r0, r2\nsubne r8, r8, r2\nstrne r2, [sp]\nstrne r3, [sp, #8]\nbne .L_0016a694_0016a7b4\nadd sp, sp, #0x10\npop {r0, pc}\n");
}
