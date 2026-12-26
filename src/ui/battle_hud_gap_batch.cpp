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


extern "C" u32 __h18_call_00127e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00127e7c"); // 0x00127e7c
extern "C" u32 __h18_call_00225e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225e4c"); // 0x00225e4c
extern "C" u32 __h18_call_002c23e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c23e4"); // 0x002c23e4
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c5f50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c5f50"); // 0x002c5f50
extern "C" u32 __h18_call_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f58"); // 0x002c5f58
extern "C" u32 __h18_call_0034f648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0034f648"); // 0x0034f648
extern "C" u32 __h18_call_00351a88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00351a88"); // 0x00351a88
extern "C" u32 __h18_call_00377384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00377384"); // 0x00377384
extern "C" u32 __h18_call_003773f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003773f0"); // 0x003773f0
extern "C" u32 __h18_call_0037740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0037740c"); // 0x0037740c
extern "C" u32 __h18_call_003775e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003775e4"); // 0x003775e4
extern "C" u32 __h18_call_00378c64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00378c64"); // 0x00378c64
extern "C" u32 __h18_call_00378f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00378f90"); // 0x00378f90
extern "C" u32 __h18_call_00379484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00379484"); // 0x00379484


extern "C" u32 func_003613f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003613f4


extern "C" {
void engine_func_002c3b00(void* ptr);
void engine_func_00225e4c(void* ptr, u32 a1, u32 a2);
}

// Independently bounded ARM reset callbacks split from opaque HUD spans.
// Each naked wrapper preserves its code.bin bytes, including literal pools.
namespace smt4::ui {

// DECOMP_FUNC(0x003f142c, 44)
void func_003f142c() {
    u32* p = reinterpret_cast<u32*>(0x0044E630);
    p[2] = 0x07898BFF;
    p[3] = 0x00000574;
    p[0] = 0x43323000;
    p[1] = 0xFFFFFD21;
}

// DECOMP_FUNC(0x003f1464, 52)
void func_003f1464() {
    u32* p1 = reinterpret_cast<u32*>(0x004732F8);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x00473300);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x004732F0) = 0;
}

// DECOMP_FUNC(0x003f1498, 60)
void func_003f1498() {
    u32* p1 = reinterpret_cast<u32*>(0x00472160);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x00472168);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x00472158) = 0x00472260;
}

// DECOMP_FUNC(0x003f1558, 60)
void func_003f1558() {
    u32* p1 = reinterpret_cast<u32*>(0x004765B8);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x004765C0);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x004765B0) = 0x00472260;
}

// DECOMP_FUNC(0x003f1594, 48)
void func_003f1594() {
    u32* p = reinterpret_cast<u32*>(0x004EAC50);
    p[0] = 0;
    p[1] = 0;
    p[2] = 0xFFFFFFFF;
    engine_func_00225e4c(p, 0x003576B8, 0x00100000);
}

// DECOMP_FUNC(0x003f15c4, 56)
void func_003f15c4() {
    u32* p = reinterpret_cast<u32*>(0x004E6CC0);
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[0] = 0x0040B5C8;
    engine_func_00225e4c(p, 0x00394EE8, 0x00100000);
}

// DECOMP_FUNC(0x003f1730, 44)
void func_003f1730() {
    u8* p = reinterpret_cast<u8*>(0x004765D8);
    p[0] = 0x7F;
    p[1] = 0x7F;
    p[2] = 0x7F;
    p[3] = 0x7F;
    p[4] = 0x7F;
}

// DECOMP_FUNC(0x003f175c, 28)
void func_003f175c() {
    u32* p = reinterpret_cast<u32*>(0x004D4668);
    p[0] = 0xBE0;
    p[1] = 0xE60;
    p[2] = 0x820;
}

// DECOMP_FUNC(0x003f1778, 28)
void func_003f1778() {
    u32* p = reinterpret_cast<u32*>(0x004EAD04);
    p[0] = 0xBE0;
    p[1] = 0xE60;
    p[2] = 0x820;
}

// DECOMP_FUNC(0x003f1818, 56)
void func_003f1818() {
    u32* p1 = reinterpret_cast<u32*>(0x00465200);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x00465208);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x004651F8) = 0;
}

// DECOMP_FUNC(0x003f1a34, 180)
extern "C" u32 __h18_lift_003f1a34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f1a34");
extern "C" u32 __h18_lift_003f1a34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x434178u;
    r0 = (~(0x0u));
    r1 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x434188u;
    r1 = 0x0u;
    r2 = r1;
    s[0] = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = 0x1u;
    r0 = 0x490e4cu;
    r2 = 0x0u;
    r3 = 0xau;
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = (r0) + (0xcu);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x18u), r2);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
    r1 = 0x333fecu;
    r2 = 0x14u;
    r0 = (r0) + (0x28u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x3489d8u;
    r0 = 0x490f48u;
    r3 = 0x96u;
    r2 = 0x20u;
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x3489d8u;
    r0 = 0x492258u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r3 = 0x96u;
    r2 = 0x20u;
    return __h18_call_002c5f50(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003f1b98, 20)
void func_003f1b98() {
    *reinterpret_cast<u32*>(0x00472A34) = 0;
}

// DECOMP_FUNC(0x003f1cb4, 60)
void func_003f1cb4() {
    u32* p1 = reinterpret_cast<u32*>(0x0044E860);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x0044E868);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x0044E858) = 0x00472260;
}

// DECOMP_FUNC(0x003f1cf0, 20)
void func_003f1cf0() {
    *reinterpret_cast<u32*>(0x00472AB0) = 0;
}

// DECOMP_FUNC(0x003f1d30, 24)
void func_003f1d30() {
    *reinterpret_cast<u32*>(0x00473528) = 0x0047352C;
}

// DECOMP_FUNC(0x003f1df8, 20)
void func_003f1df8() {
    *reinterpret_cast<u32*>(0x00472AD8) = 0;
}

// DECOMP_FUNC(0x003f1e38, 24)
void func_003f1e38() {
    *reinterpret_cast<u32*>(0x00473564) = 0x00472338;
}

// DECOMP_FUNC(0x003f1e7c, 104)
extern "C" u32 __h18_lift_003f1e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f1e7c");
extern "C" u32 __h18_lift_003f1e7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x464c78u;
    r0 = (~(0x0u));
    r1 = r0;
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x464c80u;
    r1 = 0x0u;
    r2 = r1;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (r0) + (0x8u);
    r2 = 0xff00ff10u;
    r1 = 0x10u;
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r2);
    r2 = (r1) + (0x1f00u);
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = 0x76760000u;
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x18u), r1);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x20u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f1ee4, 284)
extern "C" u32 __h18_lift_003f1ee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f1ee4");
extern "C" u32 __h18_lift_003f1ee4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x464ff0u;
    r0 = (~(0x0u));
    r1 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x464ff8u;
    r1 = 0x0u;
    r2 = r1;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x4e1f68u;
    r0 = __h18_call_003773f0(r0, r1, r2, r3);
    r0 = (r0) + (0x184u);
    r0 = __h18_call_00378c64(r0, r1, r2, r3);
    r0 = (r0) + (0xc0u);
    r0 = __h18_call_003775e4(r0, r1, r2, r3);
    r1 = 0x3408c4u;
    r3 = 0x4u;
    r2 = 0x50u;
    r0 = (r0) + (0x278u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x348a94u;
    r3 = 0x2u;
    r2 = 0x3cu;
    r0 = (r0) + (0x140u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x349748u;
    r3 = 0x2u;
    r2 = 0x10u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x34752cu;
    r3 = 0x4u;
    r2 = 0x3cu;
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r0 = (r0) + (0xf0u);
    r0 = __h18_call_00377384(r0, r1, r2, r3);
    r1 = 0x376f24u;
    r3 = 0x10u;
    r2 = 0x84u;
    r0 = (r0) + (0x3cu);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x376b78u;
    r3 = 0x10u;
    r2 = 0x4u;
    r0 = (r0) + (0x840u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r0 = (r0) + (0x100u);
    r0 = __h18_call_0037740c(r0, r1, r2, r3);
    r0 = (r0) - (0x1100u);
    r1 = (r0) + (0x1000u);
    r1 = (r1) + (0x1ecu);
    r2 = 0x0u;
    _cfg_wr32((r1 + 0x8u), r2);
    r3 = (~(0x0u));
    { u32 _a = (r1 + 0xcu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = 0x100000u;
    r1 = 0x33b8a0u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00225e4c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003f22dc, 132)
extern "C" u32 __h18_lift_003f22dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f22dc");
extern "C" u32 __h18_lift_003f22dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4eabccu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x0u;
    r1 = 0x420b3cu;
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr32((r0 + 0x8u), r4);
    _cfg_wr32((r0 + 0xcu), r4);
    _cfg_wr32((r0 + 0x10u), r4);
    _cfg_wr32((r0 + 0x14u), r4);
    _cfg_wr32((r0 + 0x18u), r4);
    _cfg_wr32(r0, r1);
    r2 = 0x100000u;
    r1 = 0x3f7270u;
    _cfg_wr32((r0 + 0x54u), r4);
    r0 = r0;
    r0 = 0x4eac24u;
    r2 = 0x100000u;
    r1 = 0x3576bcu;
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr32((r0 + 0x8u), r4);
    _cfg_wr32((r0 + 0xcu), r4);
    _cfg_wr8((r0 + 0x10u), r4);
    _cfg_wr32((r0 + 0x14u), r4);
    _cfg_wr8((r0 + 0x18u), r4);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00225e4c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003f2360, 128)
extern "C" u32 __h18_lift_003f2360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f2360");
extern "C" u32 __h18_lift_003f2360(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4656d0u;
    r0 = (~(0x0u));
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r1 = r0;
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x4656e0u;
    r4 = 0x4e62a8u;
    r1 = 0x0u;
    r2 = r1;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r5 = r1;
    _cfg_wr32(r4, r1);
    r0 = r4;
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x3576b8u;
    r0 = r4;
    r0 = r0;
    r4 = (r4) + (0xcu);
    _cfg_wr32(r4, r5);
    r0 = r4;
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x100000u;
    r1 = 0x3576b8u;
    return __h18_call_00225e4c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003f24e8, 52)
void func_003f24e8() {
    u32* p1 = reinterpret_cast<u32*>(0x00472000);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x00472008);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x00471FF8) = 0;
}

// DECOMP_FUNC(0x003f25a0, 20)
void func_003f25a0() {
    *reinterpret_cast<u32*>(0x00472338) = 0;
}

// DECOMP_FUNC(0x003f2690, 168)
extern "C" u32 __h18_lift_003f2690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f2690");
extern "C" u32 __h18_lift_003f2690(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x433dc0u;
    r0 = (~(0x0u));
    r1 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x433dd0u;
    r1 = 0x0u;
    r2 = r1;
    r4 = r1;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x47e54cu;
    r1 = 0x42065cu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    r0 = _b + 8u;
    }
    r0 = __h18_call_00127e7c(r0, r1, r2, r3);
    r3 = (r0) - (0x8u);
    r0 = (r0) + (0x12800u);
    r0 = (r0) + (0xe8u);
    r2 = 0x2u;
    _cfg_wr8(r0, r4);
    r1 = 0xffu;
    _cfg_wr8((r0 + 0x1u), r2);
    _cfg_wr8((r0 + 0x2u), r1);
    _cfg_wr8((r0 + 0x3u), r1);
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = (r3) + (0x12800u);
    r0 = (r0) + (0xf8u);
    _cfg_wr8(r0, r4);
    _cfg_wr8((r0 + 0x1u), r2);
    _cfg_wr8((r0 + 0x2u), r1);
    _cfg_wr8((r0 + 0x3u), r1);
    _cfg_wr32((r0 + 0x4u), r4);
    r2 = 0x100000u;
    r1 = 0x34df94u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r3;
    return __h18_call_00225e4c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003f28f0, 60)
void func_003f28f0() {
    u32* p1 = reinterpret_cast<u32*>(0x00471F38);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x00471F40);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x00471F30) = 0x00471FF8;
}

// DECOMP_FUNC(0x003f2984, 60)
void func_003f2984() {
    u32* p1 = reinterpret_cast<u32*>(0x00473388);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x00473390);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x00473380) = 0x0044E858;
}

// DECOMP_FUNC(0x003f29c0, 56)
void func_003f29c0() {
    u32* p1 = reinterpret_cast<u32*>(0x004733C0);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x004733C8);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x00476624) = 0;
}

// DECOMP_FUNC(0x003f2a50, 52)
void func_003f2a50() {
    u32* p1 = reinterpret_cast<u32*>(0x00472268);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x00472270);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x00472260) = 0;
}

// DECOMP_FUNC(0x003f2a84, 60)
void func_003f2a84() {
    u32* p1 = reinterpret_cast<u32*>(0x004722D8);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x004722E0);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x004722D0) = 0x004732D8;
}

// DECOMP_FUNC(0x003f2b44, 68)
void func_003f2b44() {
    u32* p1 = reinterpret_cast<u32*>(0x0044E9F0);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x0044E9F8);
    p2[0] = 0;
    p2[1] = 0;

    void* target = reinterpret_cast<void*>(0x0044E9E8);
    *reinterpret_cast<u32*>(target) = 0;
    engine_func_00225e4c(target, 0x003578E8, 0x00100000);
}

// DECOMP_FUNC(0x003efc80, 92)
extern "C" u32 func_003efc80(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(0x4efb30u) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x4efb30u + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x4efb30u + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x4efb30u + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((0x4efb30u + 0x10u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>((0x4efb30u + 0x14u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((0x4efb30u + 0x18u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((0x4efb50u + 0x40u)) = static_cast<u8>(0xa5u);
    u32 t0 = (0x4efb50u + 0x44u);
    return func_003613f4(t0, 0x3577b0u, 0xa5u, a3);
}

// DECOMP_FUNC(0x003efd08, 120)
extern "C" u32 __h18_lift_003efd08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003efd08");
extern "C" u32 __h18_lift_003efd08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x447e10u;
    r0 = (~(0x0u));
    r1 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x447e20u;
    r1 = 0x0u;
    r2 = r1;
    r3 = 0x40u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0x44u;
    r0 = 0x4b765cu;
    r1 = 0x346d2cu;
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x346d28u;
    r3 = 0x9u;
    r2 = 0x2cu;
    r0 = (r0) + (0x1100u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x346d28u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r3 = 0x3u;
    r2 = 0x2cu;
    r0 = (r0) + (0x18cu);
    return __h18_call_002c5f50(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003efeb4, 248)
extern "C" u32 __h18_lift_003efeb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003efeb4");
extern "C" u32 __h18_lift_003efeb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44e0e0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = (~(0x0u));
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r1 = r0;
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x44e0f0u;
    r1 = 0x0u;
    r2 = r1;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x4c5484u;
    r0 = __h18_call_00378f90(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x379038u;
    r0 = r0;
    r0 = 0x4c54e4u;
    r1 = 0xfau;
    s[16] = 0x3ecccccdu;
    s[17] = 0x3f000000u;
    _cfg_wr32(r0, r1);
    r1 = (r0) + (0x4u);
    r4 = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr8((r0 + 0xcu), r4);
    r0 = (r0) + (0x10u);
    r0 = __h18_call_00379484(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x3795e8u;
    r0 = r0;
    r0 = 0x4c5604u;
    r1 = 0x3cu;
    r2 = 0xfa0u;
    r3 = 0x64u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = 0xe60u;
    r1 = 0x4d4668u;
    _cfg_wr32((r0 + 0xcu), s[17]);
    s[0] = 0x3f19999au;
    _cfg_wr32((r0 + 0x10u), s[16]);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[16]);
    _cfg_wr8((r0 + 0x20u), r4);
    _cfg_wr8((r0 + 0x21u), r4);
    r0 = (r0) + (0x24u);
    r1 = 0xbe0u;
    r3 = 0x820u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f0000, 48)
void func_003f0000() {
    u32* p = reinterpret_cast<u32*>(0x004EF9C0);
    u32 p_plus_4 = reinterpret_cast<u32>(p + 1);
    p[1] = p_plus_4;
    p[0] = 0;
    p[2] = p_plus_4;
    engine_func_00225e4c(p, 0x00361C5C, 0x00100000);
}

// DECOMP_FUNC(0x003f0138, 84)
extern "C" u32 __h18_lift_003f0138(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f0138");
extern "C" u32 __h18_lift_003f0138(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44ea80u;
    r0 = (~(0x0u));
    r1 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0xa8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x44eb30u;
    r1 = 0x0u;
    r2 = r1;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x4d91c0u;
    r0 = __h18_call_002c23e4(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x335038u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) - (0x4a0u);
    return __h18_call_00225e4c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003f018c, 836)
extern "C" u32 __h18_lift_003f018c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f018c");
extern "C" u32 __h18_lift_003f018c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44d020u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r0 = (~(0x0u));
    r1 = r0;
    { u32 _a = (r2 + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x44d040u;
    r1 = 0x0u;
    r2 = r1;
    r5 = r1;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x4c3828u;
    r4 = 0x420b3cu;
    r2 = 0x100000u;
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x54u), r1);
    r1 = 0x3f7270u;
    _cfg_wr32(r0, r4);
    r0 = r0;
    r0 = 0x4c3880u;
    r2 = 0x100000u;
    r1 = 0x3f7270u;
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr32((r0 + 0xcu), r5);
    _cfg_wr32((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr32((r0 + 0x18u), r5);
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0x54u), r5);
    r0 = r0;
    r0 = 0x4c38d8u;
    r2 = 0x100000u;
    r1 = 0x3f7270u;
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr32((r0 + 0xcu), r5);
    _cfg_wr32((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr32((r0 + 0x18u), r5);
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0x54u), r5);
    r0 = r0;
    r0 = 0x4c3930u;
    r2 = 0x100000u;
    r1 = 0x3f7270u;
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr32((r0 + 0xcu), r5);
    _cfg_wr32((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr32((r0 + 0x18u), r5);
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0x54u), r5);
    r0 = r0;
    r0 = 0x4c3988u;
    r2 = 0x100000u;
    r1 = 0x3f7270u;
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr32((r0 + 0xcu), r5);
    _cfg_wr32((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr32((r0 + 0x18u), r5);
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0x54u), r5);
    r0 = r0;
    r0 = 0x4c39e0u;
    r2 = 0x100000u;
    r1 = 0x3f7270u;
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr32((r0 + 0xcu), r5);
    _cfg_wr32((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr32((r0 + 0x18u), r5);
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0x54u), r5);
    r0 = r0;
    r0 = 0x4c3a38u;
    r4 = 0x420b24u;
    r2 = 0x100000u;
    r1 = (r0) - (0xb0u);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r4);
    _cfg_wr8((r0 + 0x8u), r5);
    _cfg_wr8((r0 + 0x9u), r5);
    r1 = 0x35ae40u;
    _cfg_wr8((r0 + 0xau), r5);
    r0 = r0;
    r0 = 0x4c3a44u;
    r2 = 0x100000u;
    r1 = (r0) - (0x64u);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r4);
    _cfg_wr8((r0 + 0x8u), r5);
    _cfg_wr8((r0 + 0x9u), r5);
    r1 = 0x35ae40u;
    _cfg_wr8((r0 + 0xau), r5);
    r0 = r0;
    r0 = 0x44d024u;
    r2 = 0x100000u;
    r1 = 0x351d60u;
    _cfg_wr32(r0, r5);
    r0 = r0;
    r0 = 0x44d030u;
    r1 = 0x4206b8u;
    _cfg_wr32(r0, r1);
    _cfg_wr8((r0 + 0x4u), r5);
    r0 = 0x4c3a50u;
    r0 = __h18_call_0034f648(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x34f694u;
    r0 = r0;
    r0 = 0x4c3af8u;
    r1 = 0x4206a0u;
    r4 = (~(0x0u));
    r2 = 0x100000u;
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r5);
    { u32 _a = (r0 + 0xcu); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    _cfg_wr8((r0 + 0x24u), r5);
    r1 = 0x34f8d8u;
    _cfg_wr8((r0 + 0x25u), r5);
    r0 = r0;
    r0 = 0x4c3b20u;
    r0 = __h18_call_00351a88(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x351b2cu;
    r0 = r0;
    r0 = 0x4c4080u;
    r6 = 0x0u;
    r7 = r6;
    r2 = r6;
    r3 = r6;
    lr = 0x1000u;
    { u32 _a = r0; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    { u32 _a = (r0 + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r0 + 0x10u), r6);
    _cfg_wr32((r0 + 0x20u), r5);
    r2 = (r0) + (0x28u);
    _cfg_wr32((r0 + 0x14u), r6);
    _cfg_wr32((r0 + 0x24u), r5);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, lr);
    }
    r2 = 0x1u;
    _cfg_wr32((r0 + 0x30u), r5);
    _cfg_wr8((r0 + 0x34u), r2);
    _cfg_wr32((r0 + 0x38u), r5);
    _cfg_wr32((r0 + 0x3cu), r5);
    _cfg_wr32((r0 + 0x40u), r5);
    _cfg_wr32((r0 + 0x48u), r4);
    _cfg_wr32((r0 + 0x44u), r5);
    _cfg_wr32((r0 + 0x4cu), r5);
    r2 = 0x100000u;
    r1 = 0x34e4bcu;
    _cfg_wr32((r0 + 0x50u), r5);
    r0 = r0;
    r0 = 0x4c40e0u;
    r3 = 0x420870u;
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr32((r0 + 0xcu), r5);
    _cfg_wr32((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0x14u), r5);
    r1 = _cfg_rd32(r3);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r1 - 0x30u));
    r2 = _cfg_rd32((r3 + 0xcu));
    _cfg_wr32((r0 + r1), r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r2 = 0x100000u;
    r1 = 0x2bb7bcu;
    return __h18_call_00225e4c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003f0580, 3272)
extern "C" u32 __h18_lift_003f0580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f0580");
extern "C" u32 __h18_lift_003f0580(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x446518u;
    r0 = (~(0x0u));
    r1 = r0;
    r3 = (0x3f0594u) + (0x314u);
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x446520u;
    r1 = 0x0u;
    r2 = r1;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0x1u;
    r0 = 0x49382cu;
    r12 = r2;
    _cfg_wr32(r0, r3);
    _cfg_wr8((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r3 = (0x3f05c4u) + (0x2fcu);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr8((r0 + 0x1cu), r12);
    _cfg_wr32((r0 + 0x14u), r1);
    r3 = (0x3f05d8u) + (0x300u);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr8((r0 + 0x2cu), r12);
    _cfg_wr32((r0 + 0x24u), r1);
    r12 = (0x3f05ecu) + (0x304u);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x30u), r12);
    r3 = 0x1u;
    _cfg_wr8((r0 + 0x3cu), r3);
    _cfg_wr32((r0 + 0x34u), r1);
    r3 = (0x3f0604u) + (0x308u);
    _cfg_wr32((r0 + 0x38u), r1);
    _cfg_wr32((r0 + 0x40u), r3);
    r12 = 0x1u;
    _cfg_wr8((r0 + 0x4cu), r12);
    _cfg_wr32((r0 + 0x44u), r1);
    r3 = (0x3f061cu) + (0x308u);
    _cfg_wr32((r0 + 0x48u), r1);
    _cfg_wr32((r0 + 0x50u), r3);
    _cfg_wr8((r0 + 0x5cu), r12);
    _cfg_wr32((r0 + 0x54u), r1);
    r12 = (0x3f0630u) + (0x30cu);
    _cfg_wr32((r0 + 0x58u), r1);
    _cfg_wr32((r0 + 0x60u), r12);
    r3 = 0x1u;
    _cfg_wr8((r0 + 0x6cu), r3);
    _cfg_wr32((r0 + 0x64u), r1);
    r3 = (0x3f0648u) + (0x30cu);
    _cfg_wr32((r0 + 0x68u), r1);
    _cfg_wr32((r0 + 0x70u), r3);
    r12 = 0x1u;
    _cfg_wr8((r0 + 0x7cu), r12);
    _cfg_wr32((r0 + 0x74u), r1);
    r12 = (0x3f0660u) + (0x310u);
    _cfg_wr32((r0 + 0x78u), r1);
    _cfg_wr32((r0 + 0x80u), r12);
    r3 = 0x1u;
    _cfg_wr8((r0 + 0x8cu), r3);
    _cfg_wr32((r0 + 0x84u), r1);
    r12 = (0x3f0678u) + (0x30cu);
    _cfg_wr32((r0 + 0x88u), r1);
    _cfg_wr32((r0 + 0x90u), r12);
    _cfg_wr8((r0 + 0x9cu), r3);
    _cfg_wr32((r0 + 0x94u), r1);
    r12 = (0x3f068cu) + (0x310u);
    _cfg_wr32((r0 + 0x98u), r1);
    _cfg_wr32((r0 + 0xa0u), r12);
    _cfg_wr8((r0 + 0xacu), r3);
    _cfg_wr32((r0 + 0xa4u), r1);
    r12 = (0x3f06a0u) + (0x318u);
    _cfg_wr32((r0 + 0xa8u), r1);
    _cfg_wr32((r0 + 0xb0u), r12);
    _cfg_wr8((r0 + 0xbcu), r3);
    _cfg_wr32((r0 + 0xb4u), r1);
    r3 = (0x3f06b4u) + (0x320u);
    _cfg_wr32((r0 + 0xb8u), r1);
    _cfg_wr32((r0 + 0xc0u), r3);
    r12 = 0x1u;
    _cfg_wr8((r0 + 0xccu), r12);
    _cfg_wr32((r0 + 0xc4u), r1);
    r3 = (0x3f06ccu) + (0x31cu);
    _cfg_wr32((r0 + 0xc8u), r1);
    _cfg_wr32((r0 + 0xd0u), r3);
    _cfg_wr8((r0 + 0xdcu), r1);
    _cfg_wr32((r0 + 0xd4u), r1);
    r3 = (0x3f06e0u) + (0x328u);
    _cfg_wr32((r0 + 0xd8u), r1);
    _cfg_wr32((r0 + 0xe0u), r3);
    _cfg_wr8((r0 + 0xecu), r1);
    _cfg_wr32((r0 + 0xe4u), r1);
    r3 = (0x3f06f4u) + (0x330u);
    _cfg_wr32((r0 + 0xe8u), r1);
    _cfg_wr32((r0 + 0xf0u), r3);
    _cfg_wr8((r0 + 0xfcu), r12);
    _cfg_wr32((r0 + 0xf4u), r1);
    r3 = (0x3f0708u) + (0x334u);
    _cfg_wr32((r0 + 0xf8u), r1);
    _cfg_wr32((r0 + 0x100u), r3);
    _cfg_wr8((r0 + 0x10cu), r12);
    _cfg_wr32((r0 + 0x104u), r1);
    r12 = (0x3f071cu) + (0x338u);
    _cfg_wr32((r0 + 0x108u), r1);
    _cfg_wr32((r0 + 0x110u), r12);
    r3 = 0x1u;
    _cfg_wr8((r0 + 0x11cu), r3);
    _cfg_wr32((r0 + 0x114u), r1);
    r12 = (0x3f0734u) + (0x33cu);
    _cfg_wr32((r0 + 0x118u), r1);
    _cfg_wr32((r0 + 0x120u), r12);
    _cfg_wr8((r0 + 0x12cu), r3);
    _cfg_wr32((r0 + 0x124u), r1);
    r12 = (0x3f0748u) + (0x344u);
    _cfg_wr32((r0 + 0x128u), r1);
    _cfg_wr32((r0 + 0x130u), r12);
    _cfg_wr8((r0 + 0x13cu), r3);
    _cfg_wr32((r0 + 0x134u), r1);
    r3 = (0x3f075cu) + (0x34cu);
    _cfg_wr32((r0 + 0x138u), r1);
    _cfg_wr32((r0 + 0x140u), r3);
    _cfg_wr8((r0 + 0x14cu), r1);
    _cfg_wr32((r0 + 0x144u), r1);
    r3 = (0x3f0770u) + (0x354u);
    _cfg_wr32((r0 + 0x148u), r1);
    _cfg_wr32((r0 + 0x150u), r3);
    _cfg_wr8((r0 + 0x15cu), r1);
    _cfg_wr32((r0 + 0x154u), r1);
    r3 = (0x3f0784u) + (0x358u);
    _cfg_wr32((r0 + 0x158u), r1);
    _cfg_wr32((r0 + 0x160u), r3);
    r12 = 0x1u;
    _cfg_wr8((r0 + 0x16cu), r12);
    _cfg_wr32((r0 + 0x164u), r1);
    r3 = (0x3f079cu) + (0x360u);
    _cfg_wr32((r0 + 0x168u), r1);
    _cfg_wr32((r0 + 0x170u), r3);
    _cfg_wr8((r0 + 0x17cu), r12);
    _cfg_wr32((r0 + 0x174u), r1);
    r3 = (0x3f07b0u) + (0x360u);
    _cfg_wr32((r0 + 0x178u), r1);
    _cfg_wr32((r0 + 0x180u), r3);
    _cfg_wr8((r0 + 0x18cu), r12);
    _cfg_wr32((r0 + 0x184u), r1);
    r12 = (0x3f07c4u) + (0x360u);
    _cfg_wr32((r0 + 0x188u), r1);
    _cfg_wr32((r0 + 0x190u), r12);
    r3 = 0x1u;
    _cfg_wr8((r0 + 0x19cu), r3);
    r12 = (0x3f07d8u) + (0x360u);
    _cfg_wr32((r0 + 0x194u), r1);
    _cfg_wr32((r0 + 0x198u), r1);
    _cfg_wr32((r0 + 0x1a0u), r12);
    _cfg_wr8((r0 + 0x1acu), r3);
    _cfg_wr32((r0 + 0x1a4u), r1);
    r3 = (0x3f07f0u) + (0x35cu);
    _cfg_wr32((r0 + 0x1a8u), r1);
    _cfg_wr32((r0 + 0x1b0u), r3);
    r12 = 0x1u;
    _cfg_wr8((r0 + 0x1bcu), r12);
    _cfg_wr32((r0 + 0x1b4u), r1);
    r3 = (0x3f0808u) + (0x360u);
    _cfg_wr32((r0 + 0x1b8u), r1);
    _cfg_wr32((r0 + 0x1c0u), r3);
    _cfg_wr8((r0 + 0x1ccu), r12);
    _cfg_wr32((r0 + 0x1c4u), r1);
    r12 = (0x3f081cu) + (0x36cu);
    _cfg_wr32((r0 + 0x1c8u), r1);
    _cfg_wr32((r0 + 0x1d0u), r12);
    r3 = 0x1u;
    _cfg_wr8((r0 + 0x1dcu), r3);
    _cfg_wr32((r0 + 0x1d4u), r1);
    r12 = (0x3f0834u) + (0x374u);
    _cfg_wr32((r0 + 0x1d8u), r1);
    _cfg_wr32((r0 + 0x1e0u), r12);
    _cfg_wr8((r0 + 0x1ecu), r3);
    _cfg_wr32((r0 + 0x1e4u), r1);
    r12 = (0x3f0848u) + (0x37cu);
    _cfg_wr32((r0 + 0x1e8u), r1);
    _cfg_wr32((r0 + 0x1f0u), r12);
    _cfg_wr8((r0 + 0x1fcu), r3);
    _cfg_wr32((r0 + 0x1f4u), r1);
    r12 = (0x3f085cu) + (0x37cu);
    _cfg_wr32((r0 + 0x1f8u), r1);
    _cfg_wr32((r0 + 0x200u), r12);
    _cfg_wr8((r0 + 0x20cu), r3);
    _cfg_wr32((r0 + 0x204u), r1);
    r3 = (0x3f0870u) + (0x380u);
    _cfg_wr32((r0 + 0x208u), r1);
    _cfg_wr32((r0 + 0x210u), r3);
    _cfg_wr8((r0 + 0x21cu), r1);
    _cfg_wr32((r0 + 0x214u), r1);
    r3 = (0x3f0884u) + (0x38cu);
    _cfg_wr32((r0 + 0x218u), r1);
    _cfg_wr32((r0 + 0x220u), r3);
    _cfg_wr8((r0 + 0x22cu), r1);
    r12 = (0x3f0894u) + (0x398u);
    r3 = 0x1u;
    _cfg_wr32((r0 + 0x224u), r1);
    goto L_003f0c48;
L_003f0c48:;
    _cfg_wr32((r0 + 0x228u), r1);
    _cfg_wr32((r0 + 0x230u), r12);
    _cfg_wr8((r0 + 0x23cu), r3);
    _cfg_wr32((r0 + 0x234u), r1);
    r3 = (0x3f0c60u) + (0x280u);
    _cfg_wr32((r0 + 0x238u), r1);
    _cfg_wr32((r0 + 0x240u), r3);
    _cfg_wr8((r0 + 0x24cu), r1);
    _cfg_wr32((r0 + 0x244u), r1);
    r3 = (0x3f0c74u) + (0x284u);
    _cfg_wr32((r0 + 0x248u), r1);
    _cfg_wr32((r0 + 0x250u), r3);
    _cfg_wr8((r0 + 0x25cu), r1);
    _cfg_wr32((r0 + 0x254u), r1);
    r3 = (0x3f0c88u) + (0x290u);
    _cfg_wr32((r0 + 0x258u), r1);
    _cfg_wr32((r0 + 0x260u), r3);
    _cfg_wr8((r0 + 0x26cu), r1);
    _cfg_wr32((r0 + 0x264u), r1);
    r3 = (0x3f0c9cu) + (0x2a4u);
    _cfg_wr32((r0 + 0x268u), r1);
    _cfg_wr32((r0 + 0x270u), r3);
    _cfg_wr8((r0 + 0x27cu), r1);
    _cfg_wr32((r0 + 0x274u), r1);
    r3 = (0x3f0cb0u) + (0x2b8u);
    _cfg_wr32((r0 + 0x278u), r1);
    _cfg_wr32((r0 + 0x280u), r3);
    _cfg_wr8((r0 + 0x28cu), r1);
    _cfg_wr32((r0 + 0x284u), r1);
    r3 = (0x3f0cc4u) + (0x2c4u);
    _cfg_wr32((r0 + 0x288u), r1);
    _cfg_wr32((r0 + 0x290u), r3);
    r12 = 0x1u;
    _cfg_wr8((r0 + 0x29cu), r12);
    _cfg_wr32((r0 + 0x294u), r1);
    r3 = (0x3f0cdcu) + (0x2c8u);
    _cfg_wr32((r0 + 0x298u), r1);
    _cfg_wr32((r0 + 0x2a0u), r3);
    _cfg_wr8((r0 + 0x2acu), r12);
    _cfg_wr32((r0 + 0x2a4u), r1);
    r3 = (0x3f0cf0u) + (0x2ccu);
    _cfg_wr32((r0 + 0x2a8u), r1);
    _cfg_wr32((r0 + 0x2b0u), r3);
    _cfg_wr8((r0 + 0x2bcu), r12);
    _cfg_wr32((r0 + 0x2b4u), r1);
    r3 = (0x3f0d04u) + (0x2d4u);
    _cfg_wr32((r0 + 0x2b8u), r1);
    _cfg_wr32((r0 + 0x2c0u), r3);
    _cfg_wr8((r0 + 0x2ccu), r12);
    _cfg_wr32((r0 + 0x2c4u), r1);
    r3 = (0x3f0d18u) + (0x2dcu);
    _cfg_wr32((r0 + 0x2c8u), r1);
    _cfg_wr32((r0 + 0x2d0u), r3);
    _cfg_wr8((r0 + 0x2dcu), r12);
    _cfg_wr32((r0 + 0x2d4u), r1);
    r12 = (0x3f0d2cu) + (0x2e0u);
    _cfg_wr32((r0 + 0x2d8u), r1);
    _cfg_wr32((r0 + 0x2e0u), r12);
    r3 = 0x1u;
    _cfg_wr8((r0 + 0x2ecu), r3);
    _cfg_wr32((r0 + 0x2e4u), r1);
    r12 = (0x3f0d44u) + (0x2e4u);
    _cfg_wr32((r0 + 0x2e8u), r1);
    _cfg_wr32((r0 + 0x2f0u), r12);
    _cfg_wr8((r0 + 0x2fcu), r3);
    _cfg_wr32((r0 + 0x2f4u), r1);
    r12 = (0x3f0d58u) + (0x2ecu);
    _cfg_wr32((r0 + 0x2f8u), r1);
    _cfg_wr32((r0 + 0x300u), r12);
    _cfg_wr8((r0 + 0x30cu), r3);
    _cfg_wr32((r0 + 0x304u), r1);
    r12 = (0x3f0d6cu) + (0x2f4u);
    _cfg_wr32((r0 + 0x308u), r1);
    _cfg_wr32((r0 + 0x310u), r12);
    _cfg_wr8((r0 + 0x31cu), r3);
    _cfg_wr32((r0 + 0x314u), r1);
    r3 = (0x3f0d80u) + (0x2fcu);
    _cfg_wr32((r0 + 0x318u), r1);
    _cfg_wr32((r0 + 0x320u), r3);
    r12 = 0x1u;
    _cfg_wr8((r0 + 0x32cu), r12);
    _cfg_wr32((r0 + 0x324u), r1);
    r3 = (0x3f0d98u) + (0x304u);
    _cfg_wr32((r0 + 0x328u), r1);
    _cfg_wr32((r0 + 0x330u), r3);
    _cfg_wr8((r0 + 0x33cu), r1);
    _cfg_wr32((r0 + 0x334u), r1);
    r3 = (0x3f0dacu) + (0x308u);
    _cfg_wr32((r0 + 0x338u), r1);
    _cfg_wr32((r0 + 0x340u), r3);
    _cfg_wr8((r0 + 0x34cu), r1);
    _cfg_wr32((r0 + 0x344u), r1);
    r3 = (0x3f0dc0u) + (0x314u);
    _cfg_wr32((r0 + 0x348u), r1);
    _cfg_wr32((r0 + 0x350u), r3);
    _cfg_wr8((r0 + 0x35cu), r1);
    _cfg_wr32((r0 + 0x354u), r1);
    r3 = (0x3f0dd4u) + (0x31cu);
    _cfg_wr32((r0 + 0x358u), r1);
    _cfg_wr32((r0 + 0x360u), r3);
    _cfg_wr8((r0 + 0x36cu), r1);
    _cfg_wr32((r0 + 0x364u), r1);
    r3 = (0x3f0de8u) + (0x320u);
    _cfg_wr32((r0 + 0x368u), r1);
    _cfg_wr32((r0 + 0x370u), r3);
    _cfg_wr8((r0 + 0x37cu), r1);
    _cfg_wr32((r0 + 0x374u), r1);
    r3 = (0x3f0dfcu) + (0x324u);
    _cfg_wr32((r0 + 0x378u), r1);
    _cfg_wr32((r0 + 0x380u), r3);
    _cfg_wr8((r0 + 0x38cu), r1);
    _cfg_wr32((r0 + 0x384u), r1);
    r3 = (0x3f0e10u) + (0x328u);
    _cfg_wr32((r0 + 0x388u), r1);
    _cfg_wr32((r0 + 0x390u), r3);
    _cfg_wr8((r0 + 0x39cu), r1);
    _cfg_wr32((r0 + 0x394u), r1);
    r3 = (0x3f0e24u) + (0x32cu);
    _cfg_wr32((r0 + 0x398u), r1);
    _cfg_wr32((r0 + 0x3a0u), r3);
    _cfg_wr8((r0 + 0x3acu), r1);
    _cfg_wr32((r0 + 0x3a4u), r1);
    r3 = (0x3f0e38u) + (0x330u);
    _cfg_wr32((r0 + 0x3a8u), r1);
    _cfg_wr32((r0 + 0x3b0u), r3);
    _cfg_wr8((r0 + 0x3bcu), r12);
    _cfg_wr32((r0 + 0x3b4u), r1);
    r3 = (0x3f0e4cu) + (0x340u);
    _cfg_wr32((r0 + 0x3b8u), r1);
    _cfg_wr32((r0 + 0x3c0u), r3);
    _cfg_wr8((r0 + 0x3ccu), r1);
    _cfg_wr32((r0 + 0x3c4u), r1);
    r3 = (0x3f0e60u) + (0x348u);
    _cfg_wr32((r0 + 0x3c8u), r1);
    _cfg_wr32((r0 + 0x3d0u), r3);
    _cfg_wr8((r0 + 0x3dcu), r1);
    _cfg_wr32((r0 + 0x3d4u), r1);
    r12 = (0x3f0e74u) + (0x354u);
    _cfg_wr32((r0 + 0x3d8u), r1);
    _cfg_wr32((r0 + 0x3e0u), r12);
    r3 = 0x1u;
    _cfg_wr8((r0 + 0x3ecu), r3);
    _cfg_wr32((r0 + 0x3e4u), r1);
    r12 = (0x3f0e8cu) + (0x35cu);
    _cfg_wr32((r0 + 0x3e8u), r1);
    _cfg_wr32((r0 + 0x3f0u), r12);
    _cfg_wr8((r0 + 0x3fcu), r3);
    _cfg_wr32((r0 + 0x3f4u), r1);
    r12 = (0x3f0ea0u) + (0x364u);
    _cfg_wr32((r0 + 0x3f8u), r1);
    _cfg_wr32((r0 + 0x400u), r12);
    _cfg_wr8((r0 + 0x40cu), r3);
    _cfg_wr32((r0 + 0x404u), r1);
    r3 = (0x3f0eb4u) + (0x364u);
    _cfg_wr32((r0 + 0x408u), r1);
    _cfg_wr32((r0 + 0x410u), r3);
    r12 = 0x1u;
    _cfg_wr8((r0 + 0x41cu), r12);
    _cfg_wr32((r0 + 0x414u), r1);
    r3 = (0x3f0eccu) + (0x360u);
    _cfg_wr32((r0 + 0x418u), r1);
    _cfg_wr32((r0 + 0x420u), r3);
    _cfg_wr8((r0 + 0x42cu), r12);
    _cfg_wr32((r0 + 0x424u), r1);
    _cfg_wr32((r0 + 0x428u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f2210, 68)
void func_003f2210() {
    u32* p1 = reinterpret_cast<u32*>(0x00465670);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x00465678);
    p2[0] = 0;
    p2[1] = 0;

    void* target = reinterpret_cast<void*>(0x00465668);
    *reinterpret_cast<u32*>(target) = 0;
    engine_func_00225e4c(target, 0x00357910, 0x00100000);
}

// DECOMP_FUNC(0x003f2254, 92)
void func_003f2254() {
    u32* p1 = reinterpret_cast<u32*>(0x0044E440);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x0044E448);
    p2[0] = 0;
    p2[1] = 0;

    void* target = reinterpret_cast<void*>(0x004C644C);
    *reinterpret_cast<u32*>(target) = 0;
    engine_func_002c3b00(target);
    engine_func_00225e4c(target, 0x003576B8, 0x00100000);
}

}  // namespace smt4::ui
