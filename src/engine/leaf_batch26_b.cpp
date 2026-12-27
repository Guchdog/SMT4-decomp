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

extern "C" u32 __h18_call_002c2be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2be8"); // 0x002c2be8


extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60



extern "C" u32 __h18_call_0024c1cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c1cc"); // 0x0024c1cc
extern "C" u32 __h18_call_002bc9d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc9d8"); // 0x002bc9d8
extern "C" u32 __h18_call_002c3a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a44"); // 0x002c3a44


extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 script_vm_func_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027eb98


extern "C" u32 AsdSequence_func_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c59b8
extern "C" u32 EffectProcess_func_002217d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002217d8
extern "C" u32 Shake_func_00249f34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249f34
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_0024df00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024df00
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e60
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 btlActionReflect_func_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00226b2c
extern "C" u32 camp_func_00132894(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00132894
extern "C" u32 camp_func_0029b18c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029b18c
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4460(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4460
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 eventCommand_func_0025955c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025955c
extern "C" u32 func_001316a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001316a4
extern "C" u32 func_00246e5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00246e5c
extern "C" u32 func_002af630(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002af630
extern "C" u32 script_vm_func_0024c828(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c828
extern "C" u32 script_vm_func_00276c24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00276c24
extern "C" u32 script_vm_func_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7aa0
extern "C" u32 script_vm_func_003c09d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003c09d4
extern "C" u32 ui_func_00250368(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250368
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002a5058(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a5058
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Batch 26 B: complete ARM instruction coverage, explicit returns, and bounded literal tails.

// DECOMP_FUNC(0x002bb09c, 24)
extern "C" void engine_func_002bb09c(u32 base) {
    *reinterpret_cast<u32*>(base) = static_cast<u32>(0xe7e3ffffu);
    *reinterpret_cast<u32*>(base + 0x4u) = static_cast<u32>(0x0u);
}

// DECOMP_FUNC(0x002f80c8, 28)
extern "C" u32 ui_func_002f80c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = func_00246e5c(t0, 0x100003au, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002c584c, 32)
extern "C" u32 func_002c584c(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (static_cast<s32>(a0) >= static_cast<s32>(0x200u)) return a0;
    u32 t0 = (a1 != 0x0u) ? (0x1u) : (a1);
    *reinterpret_cast<u8*>((0x4e3d0cu + a0)) = static_cast<u8>(t0);
    return a0;
}

// DECOMP_FUNC(0x0024bd00, 36)
extern "C" u32 func_0024bd00(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = (t0 == 0x4e494246u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)))) : (a0);
    u32 t2 = (t0 != 0x4e494246u) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00263140, 36)
extern "C" u32 __h18_lift_00263140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263140");
extern "C" u32 __h18_lift_00263140(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x42u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = 0x1u; }
    if (Z) { goto L_0026315c; }
L_0026315c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282f00, 36)
extern "C" u32 __h18_lift_00282f00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282f00");
extern "C" u32 __h18_lift_00282f00(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e178u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00282f1c; }
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x108u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
L_00282f1c:;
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

// DECOMP_FUNC(0x0028796c, 36)
extern "C" u32 engine_func_0028796c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x287988u))) : (a0);
    if (a0 == 0x0u) return t0;
    u32 t1 = (t0 == 0x1u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x28798cu))) : (t0);
    u32 t2 = (t0 != 0x1u) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002d81ac, 36)
extern "C" u32 __h18_lift_002d81ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d81ac");
extern "C" u32 __h18_lift_002d81ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x433a58u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x6cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = 0x1u; }
    if (Z) { goto L_002d81c8; }
L_002d81c8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021edec, 40)
extern "C" u32 engine_func_0021edec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447600u));
    if (t0 == 0x0u) return t0;
    u32 t1 = engine_func_002c4360(t0, a1, a2, a3);
    *reinterpret_cast<u32*>(0x447600u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0023ebc8, 40)
extern "C" u32 script_vm_func_0023ebc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 >= 0x43u) ? (0x0u) : (a0);
    if (a0 >= 0x43u) return t0;
    u32 t1 = (0x49382cu + (t0 << 0x4u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x4u)));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00246874, 40)
extern "C" u32 engine_func_00246874(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x47e200u + 0x304u)));
    u32 t1 = (t0 == 0x4u) ? (0x1u) : (t0);
    if (t0 == 0x4u) return t1;
    u32 t2 = (t1 != 0x5u) ? (0x0u) : (t1);
    u32 t3 = (t1 == 0x5u) ? ((~(0x0u))) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002546c4, 40)
extern "C" u32 __h18_lift_002546c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002546c4");
extern "C" u32 __h18_lift_002546c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002546e0; }
    r1 = _cfg_rd32(r0);
    r2 = 0x52434254u;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (Z) { goto L_002546e4; }
L_002546e0:;
    r0 = 0x0u;
L_002546e4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026a004, 40)
extern "C" u32 camp_func_0026a004(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd68u));
    if (t0 == 0x0u) return a0;
    *reinterpret_cast<u8*>((t0 + 0x420u)) = static_cast<u8>(a0);
    *reinterpret_cast<u32*>((t0 + 0x400u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x3fcu)) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x0028c880, 40)
extern "C" u32 __h18_lift_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880");
extern "C" u32 __h18_lift_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[3] = 0x3c8efa35u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x2cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    r0 = (r0) + (0x4cu);
    r0 = __h18_call_0024c1cc(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028df70, 40)
extern "C" __attribute__((minsize)) uint32_t camp_func_0028df70(uint32_t index) {
    if (index >= 6u) return 0;
    const uint32_t manager = *reinterpret_cast<volatile uint32_t*>(0x0043da2cu);
    auto* const row_words = reinterpret_cast<volatile uint32_t*>(manager + 0x400u);
    auto* const selected_row = row_words + index;
#if defined(__arm__)
    register uint32_t result __asm__("r0");
    __asm__ volatile("ldrh %0, [%1, #0x96]"
                     : "=r"(result) : "r"(selected_row) : "memory");
#else
    uint32_t result = *reinterpret_cast<const volatile uint16_t*>(reinterpret_cast<const volatile uint8_t*>(selected_row) + 0x96u);
#endif
    return result;
}

// DECOMP_FUNC(0x00291154, 40)
extern "C" u32 __h18_lift_00291154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291154");
extern "C" u32 __h18_lift_00291154(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00291170; }
    r0 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00291174; }
L_00291170:;
    r0 = 0x0u;
L_00291174:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00293d04, 40)
extern "C" u32 ui_func_00293d04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x1cu)));
    u32 t2 = (t1 == 0x3u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x3u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x0029e2cc, 40)
extern "C" u32 camp_func_0029e2cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    if (t0 == 0x0u) return t0;
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x2e4u)));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x0029f0cc, 40)
extern "C" u32 __h18_lift_0029f0cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0cc");
extern "C" u32 __h18_lift_0029f0cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029f0e8; }
    r0 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0029f0ec; }
L_0029f0e8:;
    r0 = 0x0u;
L_0029f0ec:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ae474, 40)
extern "C" u32 __h18_lift_002ae474(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae474");
extern "C" u32 __h18_lift_002ae474(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e39e0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((r1 + 0xb8u)); }
    if (Z) { goto L_002ae494; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r1 + 0x130u)); }
    if (!Z) { r0 = 0x0u; }
L_002ae494:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ae49c, 40)
extern "C" u32 __h18_lift_002ae49c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae49c");
extern "C" u32 __h18_lift_002ae49c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e39e0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((r1 + 0xbcu)); }
    if (Z) { goto L_002ae4bc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r1 + 0x134u)); }
    if (!Z) { r0 = 0x0u; }
L_002ae4bc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b7354, 40)
extern "C" u32 func_002b7354(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4729e0u + 0x4u)));
    u32 t1 = (t0 << 0x2u);
    u32 t2 = func_002af630(t1, a1, a2, a3);
    *reinterpret_cast<u32*>(0x4729e0u) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x4729e0u + 0x4u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002b737c, 40)
extern "C" u32 __h18_lift_002b737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b737c");
extern "C" u32 __h18_lift_002b737c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r1 = sp;
    r0 = 0x208u;
    r0 = __h18_call_002bc9d8(r0, r1, r2, r3);
    r0 = 0x4729e0u;
    r1 = _cfg_rd32(sp);
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b89d4, 40)
extern "C" u32 script_vm_func_002b89d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43da90u));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x18u)));
    u32 t2 = (t1 == 0x36u) ? (0x0u) : (t1);
    u32 t3 = (t1 != 0x36u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002baaa4, 40)
extern "C" u32 func_002baaa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_00132894(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t2 = (t1 + 0x88u);
    u32 t3 = (t2 + (t0 << 0x2u));
    u32 t4 = (t3 + 0x1ec00u);
    u32 t5 = (t4 + 0x54u);
    return t5;
}

// DECOMP_FUNC(0x002c00e8, 40)
extern "C" u32 __h18_lift_002c00e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c00e8");
extern "C" u32 __h18_lift_002c00e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e3be0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8s(r1); }
    if (Z) { goto L_002c0108; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8s((r1 + 0x1u)); }
    if (!Z) { r0 = 0x0u; }
L_002c0108:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c1784, 40)
extern "C" u32 __h18_lift_002c1784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1784");
extern "C" u32 __h18_lift_002c1784(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e39e0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((r1 + 0x1cu)); }
    if (Z) { goto L_002c17a4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r1 + 0x74u)); }
    if (!Z) { r0 = 0x0u; }
L_002c17a4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c17ac, 40)
extern "C" u32 __h18_lift_002c17ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c17ac");
extern "C" u32 __h18_lift_002c17ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e39e0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((r1 + 0x18u)); }
    if (Z) { goto L_002c17cc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r1 + 0x70u)); }
    if (!Z) { r0 = 0x0u; }
L_002c17cc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cd934, 40)
extern "C" u32 engine_func_002cd934(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dee8u));
    if (t0 == 0x0u) return 0x0u;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t2 = (t1 == 0x2u) ? (0x1u) : (0x0u);
    return t2;
}

// DECOMP_FUNC(0x002cdc9c, 40)
extern "C" u32 func_002cdc9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44d1b0u));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x2u) ? (0x0u) : (t1);
    u32 t3 = (t1 != 0x2u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002d8568, 40)
extern "C" u32 engine_func_002d8568(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43ded0u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = engine_func_002c4460(t1, a0, a2, a3);
    *reinterpret_cast<u32*>((t0 + 0x30u)) = static_cast<u32>(a0);
    return t2;
}

// DECOMP_FUNC(0x002d874c, 40)
extern "C" u32 battle_func_002d874c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = EffectProcess_func_002217d8(0x1u, a1, a2, a3);
    *reinterpret_cast<u32*>((0x43e088u + 0x4u)) = static_cast<u32>(t0);
    u32 t1 = Shake_func_00249f34(t0, 0x43e088u, 0u, 0u);
    u32 t2 = battle_func_0024df00(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbe8c, 40)
extern "C" u32 script_vm_func_002dbe8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0027eb98(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x28u)));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s16*>((t2 + 0xe8u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f5ea0, 40)
extern "C" u32 func_002f5ea0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x48u)));
    if (t0 == 0x0u) return t0;
    u32 t1 = ui_func_00250368(t0, a1, a2, a3);
    *reinterpret_cast<u32*>((0x44ea80u + 0x48u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002fea08, 40)
extern "C" u32 engine_func_002fea08(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x49f91cu + 0x50u)) = static_cast<u32>(0x1u);
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    *reinterpret_cast<u32*>((0x49f91cu + 0x74u)) = static_cast<u32>(t0);
    return 0x1u;
}

// DECOMP_FUNC(0x0020cea8, 44)
extern "C" u32 __h18_lift_0020cea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020cea8");
extern "C" u32 __h18_lift_0020cea8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447600u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020cecc; }
    r0 = (r0) + (0x4u);
    r1 = 0x9u;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_0020cecc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00213af8, 44)
extern "C" u32 __h18_lift_00213af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00213af8");
extern "C" u32 __h18_lift_00213af8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00213b18; }
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00213b1c; }
L_00213b18:;
    r0 = 0x1u;
L_00213b1c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021f410, 44)
extern "C" u32 engine_func_0021f410(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = AsdSequence_func_002c59b8(0xdu, 0x432ce4u, 0x4u, a3);
    u32 t1 = (~(0x0u));
    *reinterpret_cast<u32*>((0x432ce0u + 0x4u)) = static_cast<u32>(t1);
    return t1;
}

// DECOMP_FUNC(0x002228c0, 44)
extern "C" u32 engine_func_002228c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_002c583c(0x0u, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x44cfb8u) = static_cast<u32>(t0);
    return 0x1u;
}

// DECOMP_FUNC(0x00222a38, 44)
extern "C" u32 __h18_lift_00222a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00222a38");
extern "C" u32 __h18_lift_00222a38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222a58; }
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00222a5c; }
L_00222a58:;
    r0 = 0x1u;
L_00222a5c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00224d48, 44)
extern "C" u32 engine_func_00224d48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0xdu, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0023c71c, 44)
extern "C" u32 battle_func_0023c71c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x2eu);
    return t2;
}

// DECOMP_FUNC(0x00248418, 44)
extern "C" u32 camp_func_00248418(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x23u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x3e4u)));
    u32 t4 = (t1 + t3);
    return t4;
}

// DECOMP_FUNC(0x0024abd0, 44)
extern "C" u32 func_0024abd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    if (t0 == 0x0u) return t0;
    u32 t1 = (~(0x0u));
    *reinterpret_cast<u16*>((t0 + 0x3cu)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u16*>((t0 + 0x40u)) = static_cast<u16>(t1);
    *reinterpret_cast<u16*>((t0 + 0x3eu)) = static_cast<u16>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x0024c538, 44)
extern "C" u32 script_vm_func_0024c538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x23u, 0x1u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x3ecu)));
    u32 t4 = (t1 + t3);
    return t4;
}

// DECOMP_FUNC(0x002546ec, 44)
extern "C" u32 __h18_lift_002546ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002546ec");
extern "C" u32 __h18_lift_002546ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00254710; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r2 = (0x0u) - (r2);
    s[2] = 0x0u;
    _cfg_wr16((r0 + 0x10u), r1);
    _cfg_wr16((r0 + 0x12u), r2);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32((r0 + 0xcu), s[2]);
L_00254710:;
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

// DECOMP_FUNC(0x00256ad8, 44)
extern "C" u32 battle_func_00256ad8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x19u);
    return t2;
}

// DECOMP_FUNC(0x002c8604, 44)
extern "C" u32 __h18_lift_002c8604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c8604");
extern "C" u32 __h18_lift_002c8604(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x447060u;
    r1 = _cfg_rd32(r1);
    r2 = _cfg_rd32((r1 + 0xccu));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_002c8628; }
    r3 = (r1) + (0xccu);
    r2 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r1 + 0xd4u), r2);
L_002c8628:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cfb54, 44)
extern "C" u32 engine_func_002cfb54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x7u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbeb4, 44)
extern "C" u32 engine_func_002dbeb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x7u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbf28, 44)
extern "C" u32 engine_func_002dbf28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x1bu, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbf54, 44)
extern "C" u32 engine_func_002dbf54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x14u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e1558, 44)
extern "C" u32 __h18_lift_002e1558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e1558");
extern "C" u32 __h18_lift_002e1558(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43dfc0u;
    r2 = _cfg_rd32(r1);
    r1 = (~(0x0u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1578; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C) { r0 = (r2) + ((r0 << 2u)); }
    if (!C) { r1 = _cfg_rd32((r0 + 0x630u)); }
L_002e1578:;
    r0 = r1;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e3a90, 44)
extern "C" u32 script_vm_func_002e3a90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0027eb98(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x28u)));
    u32 t3 = (t2 + 0x100u);
    *reinterpret_cast<u16*>((t3 + 0x4cu)) = static_cast<u16>(0x6u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3fb0, 44)
extern "C" u32 engine_func_002e3fb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x13u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3fdc, 44)
extern "C" u32 engine_func_002e3fdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0xeu, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e426c, 44)
extern "C" u32 script_vm_func_002e426c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x439b58u));
    u32 t2 = script_vm_func_003c09d4(t1, t0, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002f1058, 44)
extern "C" u32 engine_func_002f1058(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x11u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f1084, 44)
extern "C" u32 engine_func_002f1084(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x12u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f10b0, 44)
extern "C" u32 engine_func_002f10b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x8u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f25a4, 44)
extern "C" u32 __h18_lift_002f25a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f25a4");
extern "C" u32 __h18_lift_002f25a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x434210u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f25c8; }
    r1 = _cfg_rd32((r0 + 0x2f8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r0 + 0x308u)); }
    if (N != V) { r0 = 0x0u; }
    if (N == V) { r0 = ((r0) & 0xFFFFu); }
L_002f25c8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f64f8, 44)
extern "C" u32 camp_func_002f64f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    if (t0 == 0x0u) return t0;
    u32 t1 = (t0 + 0x600u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0xbcu)));
    u32 t3 = (static_cast<s32>(t2) <= static_cast<s32>(0x0u)) ? (0x0u) : (t2);
    u32 t4 = (static_cast<s32>(t2) > static_cast<s32>(0x0u)) ? (0x1u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x002f760c, 44)
extern "C" u32 engine_func_002f760c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x8u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f7638, 44)
extern "C" u32 engine_func_002f7638(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x18u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ffe70, 44)
extern "C" u32 engine_func_002ffe70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x17u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002034ac, 48)
extern "C" u32 __h18_lift_002034ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002034ac");
extern "C" u32 __h18_lift_002034ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd50u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V); }
    if (Z) { goto L_002034d0; }
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_002034d4; }
L_002034d0:;
    r0 = 0x0u;
L_002034d4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0020d660, 48)
extern "C" u32 engine_func_0020d660(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc10u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    u32 t4 = script_vm_func_002a7aa0(t3, a1, a2, a3);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00223cac, 48)
extern "C" u32 camp_func_00223cac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd68u));
    if (t0 == 0x0u) return 0x43dd68u;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = camp_func_0029b18c(t1, a1, a2, a3);
    u32 t3 = (t0 + 0x9400u);
    u32 t4 = (t3 + 0x64u);
    *reinterpret_cast<u32*>(t4) = static_cast<u32>(t2);
    return t2;
}

// DECOMP_FUNC(0x00241b44, 48)
extern "C" u32 camp_func_00241b44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002b6e60(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x46u)));
    if (t1 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e110u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x8u)));
    u32 t4 = (t3 != 0x0u) ? (0x1u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x00245bb8, 48)
extern "C" u32 func_00245bb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4e39e0u + 0x16cu)));
    u32 t1 = (t0 == 0x4e39e0u) ? (0x0u) : (0x4e39e0u);
    if (t0 == 0x4e39e0u) return t1;
    u32 t2 = (t0 == 0x4e3a0cu) ? (0x1u) : (0x4e3a0cu);
    u32 t3 = (t0 != 0x4e3a0cu) ? (0x2u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00248238, 48)
extern "C" u32 engine_func_00248238(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc30u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    u32 t4 = script_vm_func_002a7aa0(t3, a1, a2, a3);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0024aea4, 48)
extern "C" u32 engine_func_0024aea4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc50u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    u32 t4 = script_vm_func_002a7aa0(t3, a1, a2, a3);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00263164, 48)
extern "C" u32 __h18_lift_00263164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00263164");
extern "C" u32 __h18_lift_00263164(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x434210u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00263188; }
    r0 = (r0) + (0x20u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026318c; }
L_00263188:;
    r0 = 0x1u;
L_0026318c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00276b74, 48)
extern "C" u32 script_vm_func_00276b74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xcc00u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0xb8u)));
    if (t2 == 0x0u) return t1;
    *reinterpret_cast<u16*>((t1 + 0xb8u)) = static_cast<u16>(0x3u);
    *reinterpret_cast<u16*>((t1 + 0xbau)) = static_cast<u16>(0x0u);
    return t1;
}

// DECOMP_FUNC(0x0028753c, 48)
extern "C" u32 __h18_lift_0028753c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028753c");
extern "C" u32 __h18_lift_0028753c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x2f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00287560; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x2fcu));
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N == V) { goto L_00287564; }
L_00287560:;
    r0 = 0x0u;
L_00287564:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00299034, 48)
extern "C" u32 __h18_lift_00299034(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299034");
extern "C" u32 __h18_lift_00299034(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00299058; }
    r1 = 0x43e2a8u;
    r1 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x88u);
    r0 = (r1) + ((r0 << 3u));
    r1 = (r0) + (0x24800u);
    r1 = (r1) + (0x32cu);
L_00299058:;
    r0 = r1;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a7bd4, 48)
extern "C" u32 ui_func_002a7bd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e140u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = battle_func_002c45b8(t1, 0x0u, a2, a3);
    u32 t3 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43e140u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002a7dd8, 48)
extern "C" u32 __h18_lift_002a7dd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7dd8");
extern "C" u32 __h18_lift_002a7dd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x6801u;
    r2 = _cfg_rd16((r0 + 0x14u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x14u); }
    if (Z) { goto L_002a7dfc; }
    r2 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x20u); }
    if (!Z) { r0 = 0x0u; }
L_002a7dfc:;
    r0 = _cfg_rd32((r0 + 0x4u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002aa908, 48)
extern "C" u32 __h18_lift_002aa908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aa908");
extern "C" u32 __h18_lift_002aa908(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (C) { goto L_002aa92c; }
    r1 = 0x4655e8u;
    r1 = _cfg_rd32(r1);
    r0 = (r1) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x828u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r0); }
    if (!Z) { goto L_002aa930; }
L_002aa92c:;
    r0 = 0x0u;
L_002aa930:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bcff0, 48)
extern "C" u32 engine_func_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t1 = func_001316a4(t0, a0, a2, a3);
    u32 t2 = (t1 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x2bd01cu))) : (t1);
    u32 t3 = (t1 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t2 + (a0 << 0x2u))))) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002c2a2c, 48)
extern "C" u32 __h18_lift_002c2a2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c2a2c");
extern "C" u32 __h18_lift_002c2a2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x400u, N, Z, C, V);
    r1 = 0x4c6290u;
    if (!Z) { r2 = (r0) - (0x400u); }
    if (!Z) { r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V); }
    if (Z) { r0 = (r0) - (0x400u); }
    if (Z) { goto L_002c2a50; }
    (void)_cfg_sub_f(r2, 0xfu, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (!Z) { goto L_002c2a54; }
L_002c2a50:;
    _cfg_wr32((r1 + 0x124u), r0);
L_002c2a54:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ceca8, 48)
extern "C" u32 battle_func_002ceca8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e158u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = battle_func_002c45b8(t1, 0x0u, a2, a3);
    u32 t3 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43e158u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002d3dac, 48)
extern "C" u32 engine_func_002d3dac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xbf0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    u32 t4 = script_vm_func_002a7aa0(t3, a1, a2, a3);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002d8da8, 48)
extern "C" u32 __h18_lift_002d8da8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d8da8");
extern "C" u32 __h18_lift_002d8da8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd8((r0 + 0x7du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d8dcc; }
    r0 = _cfg_rd8((r0 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002d8dd0; }
L_002d8dcc:;
    r0 = 0x0u;
L_002d8dd0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002eff30, 48)
extern "C" u32 ui_func_002eff30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a5058(a0, a1, a2, a3);
    u32 t1 = ui_func_002c0ac8(a0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43df98u));
    u32 t3 = engine_func_002c4360(t2, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43df98u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00203b64, 52)
extern "C" u32 __h18_lift_00203b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00203b64");
extern "C" u32 __h18_lift_00203b64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x0u;
    sp = (sp) - (0x8u);
    r1 = r0;
    r12 = r4;
    r0 = 0x4c3828u;
    r2 = 0x4u;
    r3 = r4;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002c3a44(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00216880, 52)
extern "C" u32 __h18_lift_00216880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00216880");
extern "C" u32 __h18_lift_00216880(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd68u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x400u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002168a8; }
    r0 = (r0) + (0x9400u);
    r0 = _cfg_rd8((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002168ac; }
L_002168a8:;
    r0 = 0x0u;
L_002168ac:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002278e4, 52)
extern "C" u32 battle_func_002278e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x5u);
    *reinterpret_cast<u32*>((t2 + 0x28u)) = static_cast<u32>(a2);
    return t2;
}

// DECOMP_FUNC(0x002458d4, 52)
extern "C" u32 script_vm_func_002458d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 > 0x500u) ? (0x0u) : (a0);
    if (a0 > 0x500u) return t0;
    u32 t1 = (t0 + (t0 << 0x2u));
    u32 t2 = (t1 + (t0 << 0x3u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t4 = (t3 + (t2 << 0x2u));
    u32 t5 = (t4 + 0xc000u);
    u32 t6 = (t5 + 0x1f8u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((t6 + 0x2cu)));
    return t7;
}

// DECOMP_FUNC(0x00295e74, 52)
extern "C" u32 __h18_lift_00295e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e74");
extern "C" u32 __h18_lift_00295e74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e128u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_00295e9c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00295ea0; }
L_00295e9c:;
    r0 = 0x1u;
L_00295ea0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b89a0, 52)
extern "C" int32_t camp_func_002b89a0() {
    auto manager_slot = reinterpret_cast<const uint8_t* const*>(0x0044dc20);
    auto manager = *manager_slot;
    if (manager == nullptr) {
        return 1;
    }
    auto mode = *reinterpret_cast<const uint32_t*>(manager + 0x352c);
    return mode == 0x14 ? 1 : 0;
}

// DECOMP_FUNC(0x002c87d0, 52)
extern "C" u32 __h18_lift_002c87d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c87d0");
extern "C" u32 __h18_lift_002c87d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447a60u;
    r2 = 0x10u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    r1 = (r1) + (0x24u);
L_002c87e4:;
    r3 = _cfg_rd8(r1);
    r1 = (r1) + (0x3cu);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x1u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002c87e4; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cd720, 52)
extern "C" u32 __h18_lift_002cd720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002cd720");
extern "C" u32 __h18_lift_002cd720(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r1 = 0x43e188u;
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r2 + 0xa38u), r0);
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r2 + 0xa38u), r0);
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r1 + 0xa38u), r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d886c, 52)
extern "C" u32 engine_func_002d886c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = (t0 == 0x0u) ? (0xffu) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((~(0x0u))) : (t1);
    u32 t3 = 0x3f800000u; f32 f0; __builtin_memcpy(&f0, &t3, 4);
    u32 t4 = eventCommand_func_0025955c(t2, 0x0u, 0x1u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e143c, 52)
extern "C" u32 engine_func_002e143c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (0x4e1f68u + 0x400u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4e1f68u + 0x478u)));
    u32 t2 = (t0 + 0x78u);
    if (t1 == 0x0u) return t1;
    u32 t3 = engine_func_002c4360(t1, a1, a2, a3);
    *reinterpret_cast<u32*>(t2) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002e1b00, 52)
extern "C" u32 __h18_lift_002e1b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e1b00");
extern "C" u32 __h18_lift_002e1b00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x98u), r0);
    r2 = 0xau;
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x84u), r2);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x88u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ebbdc, 52)
extern "C" u32 script_vm_func_002ebbdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (~(0x0u));
    if (a0 >= 0x10u) return t0;
    if (0x4e26ecu == 0x0u) return t0;
    u32 t1 = (0x4e26ecu + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x87cu)));
    u32 t3 = (t2 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x9cu)))) : (t0);
    return t3;
}

// DECOMP_FUNC(0x002f503c, 52)
extern "C" u32 __h18_lift_002f503c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f503c");
extern "C" u32 __h18_lift_002f503c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    s[3] = 0x3f800000u;
    r0 = (r0) + (0xb8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0xb8u);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r1 + 0xc8u), r0);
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

// DECOMP_FUNC(0x002f6120, 52)
extern "C" u32 engine_func_002f6120(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = (~(0x0u));
    u32 t2 = script_vm_func_00276c24(0xc9u, t0, t1, 0u);
    *reinterpret_cast<u8*>((0x49f91cu + 0x2f8u)) = static_cast<u8>(0x0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002fc0ec, 52)
extern "C" u32 battle_func_002bf41c(void* task);

extern "C" __attribute__((used, noinline)) u32 ui_func_002fc0ec() {
    auto* const work = *reinterpret_cast<void* volatile*>(0x0044E2D0u);
    if (work == nullptr) {
        return 1;
    }

    const u32 registered = battle_func_002bf41c(*reinterpret_cast<void**>(work));
    return registered == 0 ? 1u : 0u;
}
