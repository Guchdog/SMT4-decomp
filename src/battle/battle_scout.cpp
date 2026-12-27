#include "battle/battle_scout.h"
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
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif

extern "C" u32 __h18_call_002564cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002564cc"); // 0x002564cc
extern "C" u32 __h18_call_0022a5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a5f8"); // 0x0022a5f8
extern "C" u32 __h18_call_003bc898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003bc898"); // 0x003bc898
extern "C" u32 __h18_call_0022a53c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a53c"); // 0x0022a53c
extern "C" u32 __h18_call_003bc164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003bc164"); // 0x003bc164
extern "C" u32 __h18_call_0022a5d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a5d8"); // 0x0022a5d8
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_003c3588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c3588"); // 0x003c3588
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_0024f1a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024f1a4"); // 0x0024f1a4
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_0025c7c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025c7c4"); // 0x0025c7c4
extern "C" u32 __h18_call_0025c550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdListBox_func_0025c550"); // 0x0025c550
extern "C" u32 __h18_call_0025c524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025c524"); // 0x0025c524
extern "C" u32 __h18_call_00262b40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00262b40"); // 0x00262b40
extern "C" u32 __h18_call_003c3c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c3c24"); // 0x003c3c24
extern "C" u32 __h18_call_003c42d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c42d4"); // 0x003c42d4
extern "C" u32 __h18_call_003c4cec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c4cec"); // 0x003c4cec
extern "C" u32 __h18_call_003c35f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c35f0"); // 0x003c35f0
extern "C" u32 __h18_call_003c4970(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c4970"); // 0x003c4970
extern "C" u32 __h18_call_003c5160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c5160"); // 0x003c5160
extern "C" u32 __h18_call_0022a594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a594"); // 0x0022a594
extern "C" u32 __h18_call_003c474c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c474c"); // 0x003c474c
extern "C" u32 __h18_call_003c481c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c481c"); // 0x003c481c
extern "C" u32 __h18_call_003c4be4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c4be4"); // 0x003c4be4
extern "C" u32 __h18_call_003c55ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c55ac"); // 0x003c55ac
extern "C" u32 __h18_call_003c5900(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c5900"); // 0x003c5900
extern "C" u32 __h18_call_003c3fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c3fcc"); // 0x003c3fcc
extern "C" u32 __h18_call_0022a4d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a4d8"); // 0x0022a4d8
extern "C" u32 __h18_call_003c5c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c5c24"); // 0x003c5c24
extern "C" u32 __h18_call_003c60d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c60d8"); // 0x003c60d8
extern "C" u32 __h18_call_003c6224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c6224"); // 0x003c6224
extern "C" u32 __h18_call_003c65d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c65d0"); // 0x003c65d0

namespace smt4::battle {

// Lifted from 0x003c6714 (4724 B) via tools/h18_autolift_cfg.py (H18 v97-batch15).
// DECOMP_FUNC(0x003c6714, 4724)
extern "C" u32 __h18_lift_003c6714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Btl_DemonNegotiationCalc");
extern "C" u32 __h18_lift_003c6714(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    r7 = 0x0u;
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0xcu);
    r6 = r1;
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    r5 = r7;
    if (!C) { switch (r0) { case 0u: goto L_003c67a8; case 1u: goto L_003c67bc; case 2u: goto L_003c6b58; case 3u: goto L_003c6e90; case 4u: goto L_003c6ee0; case 5u: goto L_003c7844; case 6u: goto L_003c7880; case 7u: goto L_003c73b4; case 8u: goto L_003c73c8; case 9u: goto L_003c6f80; case 10u: goto L_003c6f94; case 11u: goto L_003c6fb8; case 12u: goto L_003c7020; case 13u: goto L_003c7044; case 14u: goto L_003c70c0; case 15u: goto L_003c70e4; case 16u: goto L_003c70f8; case 17u: goto L_003c711c; case 18u: goto L_003c71f8; case 19u: goto L_003c721c; case 20u: goto L_003c7230; case 21u: goto L_003c7254; case 22u: goto L_003c7268; case 23u: goto L_003c728c; case 24u: goto L_003c7320; case 25u: goto L_003c7924; case 26u: goto L_003c7974; default: break; } }
    goto L_003c7968;
L_003c67a8:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x2u; }
    goto L_003c7964;
L_003c67bc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    r1 = r0;
    if (!C) { switch (r0) { case 0u: goto L_003c6810; case 1u: goto L_003c6894; case 2u: goto L_003c68a8; case 3u: goto L_003c68bc; case 4u: goto L_003c68d4; case 5u: goto L_003c68fc; case 6u: goto L_003c693c; case 7u: goto L_003c6964; case 8u: goto L_003c6978; case 9u: goto L_003c698c; case 10u: goto L_003c69a0; case 11u: goto L_003c6a48; case 12u: goto L_003c6a7c; case 13u: goto L_003c6aa4; case 14u: goto L_003c6ad8; default: break; } }
    goto L_003c6b08;
L_003c6810:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r7 = 0x434388u;
    r5 = _cfg_rd32(r0);
    r1 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c6860; }
    r0 = __h18_call_003bc898(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r0) - (0x1u);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r1;
    r2 = r5;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = (r6) + (0xc0u);
    r0 = (~(0x0u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
L_003c6858:;
    _cfg_wr32((r7 + 0x4u), r5);
    goto L_003c6b08;
L_003c6860:;
    /* nop/hint */
    r0 = __h18_call_003bc164(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r0) - (0x1u);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r1;
    r2 = r5;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r6 + 0xc4u), r0);
    _cfg_wr32((r6 + 0xc0u), r5);
    goto L_003c6858;
L_003c6894:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    r1 = 0x434388u;
    _cfg_wr8(r1, r0);
    goto L_003c6b08;
L_003c68a8:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x435dc0u;
    goto L_003c68cc;
L_003c68bc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x435dd8u;
L_003c68cc:;
    _cfg_wr32(r1, r0);
    goto L_003c6b08;
L_003c68d4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    r1 = (r6) + (0x4400u);
    r1 = (r1) + (0xa8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32(r1);
    if (!Z) { r2 = (r2) | (0x4000u); }
    if (Z) { r2 = (r2) & ~(0x4000u); }
L_003c68f4:;
    _cfg_wr32(r1, r2);
    goto L_003c6b08;
L_003c68fc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6928; }
    r0 = (r6) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r2 = _cfg_rd32(r0);
    r2 = (r2) | (0x8000u);
    _cfg_wr32(r0, r2);
    goto L_003c6b08;
L_003c6928:;
    r1 = (r6) + (0x4400u);
    r1 = (r1) + (0xa8u);
    r2 = _cfg_rd32(r1);
    r2 = (r2) & ~(0x8000u);
    goto L_003c68f4;
L_003c693c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r6) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r2 = _cfg_rd32(r0);
    if (!Z) { r2 = (r2) | (0x10000u); }
    if (Z) { r2 = (r2) & ~(0x10000u); }
L_003c695c:;
    _cfg_wr32(r0, r2);
    goto L_003c6b08;
L_003c6964:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r6 + 0x13cu), r0);
    goto L_003c6b08;
L_003c6978:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r6 + 0x140u), r0);
    goto L_003c6b08;
L_003c698c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    _cfg_wr8((r6 + 0x14cu), r0);
    goto L_003c6b08;
L_003c69a0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r5 = _cfg_rd32(r0);
    r1 = 0x2u;
    r0 = 0x1cu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r0 = r7;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r7 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r7;
    r2 = r5;
    r1 = 0xau;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r5 = (r5 << 16u);
    r5 = (r5 >> 16u); _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_003c6a2c; }
    r1 = 0x2u;
    r0 = 0x1cu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r0 = (r0) + ((r5 << 4u));
    r0 = _cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (Z) { goto L_003c6a2c; }
    r1 = 0x434388u;
    r0 = _cfg_rd16(r0);
    _cfg_wr16((r1 + 0x2u), r0);
    goto L_003c6a34;
L_003c6a2c:;
    r0 = 0x434388u;
    _cfg_wr16((r0 + 0x2u), r7);
L_003c6a34:;
    r0 = 0x434388u;
    r1 = _cfg_rd16s((r0 + 0x2u));
    r0 = 0x2f28u;
    _cfg_wr32((r0 + r6), r1);
    goto L_003c6b08;
L_003c6a48:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r6) + (0x4400u); }
    if (!Z) { r0 = (r0) + (0xa8u); }
    if (Z) { r1 = (r6) + (0x4400u); }
    if (!Z) { r2 = _cfg_rd32(r0); }
    if (Z) { r1 = (r1) + (0xa8u); }
    if (!Z) { r2 = (r2) | (0x20000000u); }
    if (Z) { r2 = _cfg_rd32(r1); }
    if (Z) { r2 = (r2) & ~(0x20000000u); }
    if (!Z) { goto L_003c695c; }
    goto L_003c68f4;
L_003c6a7c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    r1 = (r6) + (0x4400u);
    r1 = (r1) + (0xa8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r1 + 0x4u));
    if (!Z) { r2 = (r2) | (0x20u); }
    if (Z) { r2 = (r2) & ~(0x20u); }
    _cfg_wr32((r1 + 0x4u), r2);
    goto L_003c6b08;
L_003c6aa4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r6) + (0x4400u); }
    if (!Z) { r1 = (r1) + (0xa8u); }
    if (Z) { r0 = (r6) + (0x4400u); }
    if (!Z) { r2 = _cfg_rd32(r1); }
    if (Z) { r0 = (r0) + (0xa8u); }
    if (!Z) { r2 = (r2) | (0x100000u); }
    if (Z) { r2 = _cfg_rd32(r0); }
    if (Z) { r2 = (r2) & ~(0x100000u); }
    if (Z) { goto L_003c695c; }
    goto L_003c68f4;
L_003c6ad8:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    r1 = (r6) + (0x4400u);
    r1 = (r1) + (0xa8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32(r1); }
    if (!Z) { r2 = (r2) | (0x80000000u); }
    if (!Z) { goto L_003c68f4; }
    r0 = _cfg_rd32(r1);
    r2 = 0x0u;
    r0 = (r0) & ~(0x80000000u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
L_003c6b08:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6b34; }
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_003c3588(r0, r1, r2, r3);
    r0 = 0x1au;
    /* nop/hint */
    goto L_003c7964;
L_003c6b34:;
    r0 = 0x1u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c7968; }
    r1 = 0x16u;
    r0 = 0x1au;
    _cfg_wr32((r6 + 0x68u), r1);
    goto L_003c7964;
L_003c6b58:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = r5;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0xbu, N, Z, C, V);
    if (!C) { switch (r5) { case 0u: goto L_003c6ba8; case 1u: goto L_003c6bec; case 2u: goto L_003c6c3c; case 3u: goto L_003c6c84; case 4u: goto L_003c6cc8; case 5u: goto L_003c6d0c; case 6u: goto L_003c6d50; case 7u: goto L_003c6d94; case 8u: goto L_003c6dd8; case 9u: goto L_003c6e1c; case 10u: goto L_003c6e60; default: break; } }
    goto L_003c6e74;
L_003c6ba8:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e74; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6be4; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6be4:;
    r0 = 0x9u;
    goto L_003c6c7c;
L_003c6bec:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e74; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6c28; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6c28:;
    r0 = 0x1u;
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32(r4, r1);
    goto L_003c6e74;
L_003c6c3c:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e74; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6c78; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6c78:;
    r0 = 0x7u;
L_003c6c7c:;
    _cfg_wr32(r4, r0);
    goto L_003c6e74;
L_003c6c84:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e74; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6cc0; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6cc0:;
    r0 = 0xbu;
    goto L_003c6c7c;
L_003c6cc8:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e74; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6d04; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6d04:;
    r0 = 0xdu;
    goto L_003c6c7c;
L_003c6d0c:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e74; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6d48; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6d48:;
    r0 = 0xfu;
    goto L_003c6c7c;
L_003c6d50:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e74; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6d8c; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6d8c:;
    r0 = 0x11u;
    goto L_003c6c7c;
L_003c6d94:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e74; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6dd0; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6dd0:;
    r0 = 0x13u;
    goto L_003c6c7c;
L_003c6dd8:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e74; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e14; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6e14:;
    r0 = 0x15u;
    goto L_003c6c7c;
L_003c6e1c:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e74; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6e58; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6e58:;
    r0 = 0x17u;
    goto L_003c6c7c;
L_003c6e60:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1au; }
    if (!Z) { goto L_003c6c7c; }
L_003c6e74:;
    r0 = 0x1u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c7968; }
L_003c6e88:;
    r0 = 0x1au;
    goto L_003c7964;
L_003c6e90:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c6ed8; }
    r0 = _cfg_rd32((r1 + 0x5cu));
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x4357c8u;
    r2 = 0x2u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r1 = 0x4005a8u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
L_003c6ed8:;
    r0 = 0x4u;
    goto L_003c7964;
L_003c6ee0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0xcu), r0); }
    if (Z) { r7 = 0x5u; }
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6f3c; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6f34; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6f34:;
    _cfg_wr32(r4, r7);
    goto L_003c7968;
L_003c6f3c:;
    r0 = 0x1u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c7968; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c6f78; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c6f78:;
    r0 = 0x19u;
    goto L_003c7964;
L_003c6f80:;
    r0 = r4;
    r0 = __h18_call_003c3c24(r0, r1, r2, r3);
    r0 = 0xau;
    /* nop/hint */
    goto L_003c7964;
L_003c6f94:;
    r0 = r4;
    r0 = __h18_call_003c42d4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c6e88; }
    goto L_003c7968;
L_003c6fb8:;
    r0 = _cfg_rd32((r1 + 0x5cu));
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x434e28u;
    r2 = 0xdu;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r1 = 0x400598u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r0 = 0x6cu;
    r1 = 0x0u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (~(0x0u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = r3;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = 0xcu;
    goto L_003c7964;
L_003c7020:;
    r0 = r4;
    r0 = __h18_call_003c4cec(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c6e88; }
    goto L_003c7968;
L_003c7044:;
    r0 = _cfg_rd32((r1 + 0x5cu));
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x434fc8u;
    r2 = 0xfu;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r1 = 0x400588u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r5 = 0x0u;
    r0 = 0x6cu;
    r3 = (~(0x0u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = r3;
    r1 = r5;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x14u), r5);
    _cfg_wr8((r4 + 0x15u), r5);
    r0 = (~(0x0u));
    _cfg_wr8((r4 + 0x16u), r5);
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = 0xeu;
    _cfg_wr32((r4 + 0x18u), r5);
    goto L_003c7964;
L_003c70c0:;
    r0 = r4;
    r0 = __h18_call_003c35f0(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c6e88; }
    goto L_003c7968;
L_003c70e4:;
    r0 = r4;
    r0 = __h18_call_003c4970(r0, r1, r2, r3);
    r0 = 0x10u;
    /* nop/hint */
    goto L_003c7964;
L_003c70f8:;
    r0 = r4;
    r0 = __h18_call_003c5160(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c6e88; }
    goto L_003c7968;
L_003c711c:;
    r3 = 0x0u;
    r0 = _cfg_rd32((r6 + 0x5cu));
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x4353a8u;
    r2 = 0x5u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r1 = 0x400578u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r5 = (r6) + (0x4400u);
    r5 = (r5) + (0xa8u);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32(r5);
    r1 = (r1) & (0x1000u);
    r2 = (r1 >> 12u);
    r1 = 0x0u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) & (0x2000u);
    r2 = (r1 >> 13u);
    r1 = 0x1u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x258u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x2268u;
    r3 = r1;
    r1 = 0x2u;
    r2 = _cfg_rd32((r0 + r6));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r6 = (r6) + (0x4000u);
    r6 = (r6) + (0x4a0u);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32(r6);
    r1 = (r1) & (0x40000u);
    r2 = (r1 >> 18u);
    r1 = 0x3u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) & (0x200000u);
    r2 = (r1 >> 21u);
    r1 = 0x4u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = 0x12u;
    /* nop/hint */
    goto L_003c7964;
L_003c71f8:;
    r0 = r4;
    r0 = __h18_call_003c474c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c6e88; }
    goto L_003c7968;
L_003c721c:;
    r0 = r4;
    r0 = __h18_call_003c481c(r0, r1, r2, r3);
    r0 = 0x14u;
    /* nop/hint */
    goto L_003c7964;
L_003c7230:;
    r0 = r4;
    r0 = __h18_call_003c4be4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c6e88; }
    goto L_003c7968;
L_003c7254:;
    r0 = r4;
    r0 = __h18_call_003c55ac(r0, r1, r2, r3);
    r0 = 0x16u;
    /* nop/hint */
    goto L_003c7964;
L_003c7268:;
    r0 = r4;
    r0 = __h18_call_003c5900(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c6e88; }
    goto L_003c7968;
L_003c728c:;
    r3 = 0x0u;
    r0 = _cfg_rd32((r6 + 0x5cu));
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x435788u;
    r2 = 0x2u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r1 = 0x400558u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r6 = (r6) + (0x4400u);
    r6 = (r6) + (0xacu);
    r5 = 0x0u;
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = (r0) & (0x8u);
    r0 = (r0) | (r5); _cfg_logic_f(r0, N, Z);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x1u;
    r0 = (r0) & (0x10u);
    r0 = (r0) | (r5); _cfg_logic_f(r0, N, Z);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = 0x18u;
    /* nop/hint */
    goto L_003c7964;
L_003c7320:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c7340; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c739c; }
    goto L_003c7370;
L_003c7340:;
    r2 = _cfg_rd32((r4 + 0x10u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    r1 = (r6) + (0x4400u);
    r1 = (r1) + (0xa8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r1 + 0x4u));
    if (!Z) { r2 = (r2) | (0x8u); }
    if (Z) { r2 = (r2) & ~(0x8u); }
    _cfg_wr32((r1 + 0x4u), r2);
    goto L_003c739c;
L_003c7370:;
    r2 = _cfg_rd32((r4 + 0x10u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r6) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r2 = _cfg_rd32((r0 + 0x4u));
    if (!Z) { r2 = (r2) | (0x10u); }
    if (Z) { r2 = (r2) & ~(0x10u); }
    _cfg_wr32((r0 + 0x4u), r2);
L_003c739c:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c6e88; }
    goto L_003c7968;
L_003c73b4:;
    r0 = r4;
    r0 = __h18_call_003c3fcc(r0, r1, r2, r3);
    r0 = 0x8u;
    /* nop/hint */
    goto L_003c7964;
L_003c73c8:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003c7434; case 1u: goto L_003c744c; case 2u: goto L_003c74d8; case 3u: goto L_003c755c; case 4u: goto L_003c75e4; case 5u: goto L_003c75fc; case 6u: goto L_003c7614; case 7u: goto L_003c762c; case 8u: goto L_003c7648; case 9u: goto L_003c7664; case 10u: goto L_003c7680; case 11u: goto L_003c769c; case 12u: goto L_003c76b8; case 13u: goto L_003c76d4; case 14u: goto L_003c7750; case 15u: goto L_003c776c; case 16u: goto L_003c7788; case 17u: goto L_003c77a4; case 18u: goto L_003c77c0; case 19u: goto L_003c77dc; case 20u: goto L_003c77f8; case 21u: goto L_003c7814; default: break; } }
    goto L_003c782c;
L_003c7434:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x439ce8u;
    goto L_003c765c;
L_003c744c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r12 = 0x439cf8u;
    r1 = r0;
    r1 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r12);
    r3 = (r0) & (0xff0000u);
    r0 = (r0) & (0xff00u);
    r2 = (r1 << 24u);
    r1 = (r3 >> 16u);
    r0 = (r0 >> 8u);
    r1 = (r2) + ((r1 << 16u));
    r0 = (r1) + ((r0 << 8u));
    r0 = (r0) + (0xffu);
    r1 = (r6) + (0x1c00u);
    r1 = (r1) + (0x298u);
    _cfg_wr32(r12, r0);
L_003c7494:;
    r2 = _cfg_rd32(r1);
    r0 = (r5) + ((r5 << 2u));
    r0 = (r0) + ((r5 << 6u));
    r0 = (r2) + ((r0 << 2u));
    r2 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r2) & (0x2u), N, Z); }
    if (Z) { goto L_003c74c8; }
    r2 = _cfg_rd32(r12);
    _cfg_wr32((r0 + 0x64u), r2);
    r2 = _cfg_rd32(r12);
    _cfg_wr32((r0 + 0x68u), r2);
    _cfg_wr32((r0 + 0x6cu), r2);
L_003c74c8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003c7494; }
    goto L_003c782c;
L_003c74d8:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x2u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r12 = 0x439cf8u;
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r12);
    r3 = (r1) & (0xff00u);
    r0 = (r1 >> 24u);
    r1 = (r0 << 24u);
    r1 = (r1) + ((r2 << 16u));
    r0 = (r3 >> 8u);
    r2 = (r6) + (0x1c00u);
    r0 = (r1) + ((r0 << 8u));
    r0 = (r0) + (0xffu);
    r2 = (r2) + (0x298u);
    _cfg_wr32(r12, r0);
L_003c7518:;
    r1 = _cfg_rd32(r2);
    r0 = (r5) + ((r5 << 2u));
    r0 = (r0) + ((r5 << 6u));
    r0 = (r1) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x2u), N, Z); }
    if (Z) { goto L_003c754c; }
    r1 = _cfg_rd32(r12);
    _cfg_wr32((r0 + 0x64u), r1);
    r1 = _cfg_rd32(r12);
    _cfg_wr32((r0 + 0x68u), r1);
    _cfg_wr32((r0 + 0x6cu), r1);
L_003c754c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003c7518; }
    goto L_003c782c;
L_003c755c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x3u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r12 = 0x439cf8u;
    r1 = r0;
    r2 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r12);
    r1 = (r0) & (0xff0000u);
    r0 = (r0 >> 24u);
    r1 = (r1 >> 16u);
    r0 = (r0 << 24u);
    r0 = (r0) + ((r1 << 16u));
    r0 = (r0) + ((r2 << 8u));
    r0 = (r0) + (0xffu);
    r1 = (r6) + (0x1c00u);
    r1 = (r1) + (0x298u);
    _cfg_wr32(r12, r0);
L_003c75a0:;
    r2 = _cfg_rd32(r1);
    r0 = (r5) + ((r5 << 2u));
    r0 = (r0) + ((r5 << 6u));
    r0 = (r2) + ((r0 << 2u));
    r2 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r2) & (0x2u), N, Z); }
    if (Z) { goto L_003c75d4; }
    r2 = _cfg_rd32(r12);
    _cfg_wr32((r0 + 0x64u), r2);
    r2 = _cfg_rd32(r12);
    _cfg_wr32((r0 + 0x68u), r2);
    _cfg_wr32((r0 + 0x6cu), r2);
L_003c75d4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003c75a0; }
    goto L_003c782c;
L_003c75e4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x4u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x439ce0u;
    goto L_003c7640;
L_003c75fc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x5u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x439ce1u;
    goto L_003c7640;
L_003c7614:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x6u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x439ce2u;
    goto L_003c7640;
L_003c762c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x7u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x439ce3u;
L_003c7640:;
    _cfg_wr8(r1, r0);
    goto L_003c782c;
L_003c7648:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x8u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x439cf0u;
L_003c765c:;
    _cfg_wr32(r1, r0);
    goto L_003c782c;
L_003c7664:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x9u;
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r1 = 0x439cf4u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32(r1, r0);
    goto L_003c782c;
L_003c7680:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0xau;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16(r1, r0);
    goto L_003c782c;
L_003c769c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0xbu;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16((r1 + 0x4u), r0);
    goto L_003c782c;
L_003c76b8:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0xcu;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16((r1 + 0x2u), r0);
    goto L_003c782c;
L_003c76d4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0xdu;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16((r1 + 0x6u), r0);
    goto L_003c782c;
L_003c7750:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0xeu;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16((r1 + 0x8u), r0);
    goto L_003c782c;
L_003c776c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0xfu;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16((r1 + 0xcu), r0);
    goto L_003c782c;
L_003c7788:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x10u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16((r1 + 0xau), r0);
    goto L_003c782c;
L_003c77a4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x11u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16((r1 + 0xeu), r0);
    goto L_003c782c;
L_003c77c0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x12u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16((r1 + 0x10u), r0);
    goto L_003c782c;
L_003c77dc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x13u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16((r1 + 0x14u), r0);
    goto L_003c782c;
L_003c77f8:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x14u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16((r1 + 0x12u), r0);
    goto L_003c782c;
L_003c7814:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x15u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x439a50u;
    r0 = _cfg_rd32(r0);
    _cfg_wr16((r1 + 0x16u), r0);
L_003c782c:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c6e88; }
    goto L_003c7968;
L_003c7844:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c785c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c7968; }
    goto L_003c7870;
L_003c785c:;
    r0 = r4;
    r0 = __h18_call_003c5c24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003c7878;
L_003c7870:;
    r0 = r4;
    r0 = __h18_call_003c60d8(r0, r1, r2, r3);
L_003c7878:;
    r0 = 0x6u;
    goto L_003c7964;
L_003c7880:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c78a0; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c78cc; }
    goto L_003c78bc;
L_003c78a0:;
    r2 = r0;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_003c6224(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003c78cc;
L_003c78bc:;
    r2 = r0;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_003c65d0(r0, r1, r2, r3);
L_003c78cc:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c6e88; }
    r0 = 0x1u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c7968; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c791c; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003c791c:;
    r0 = 0x3u;
    goto L_003c7964;
L_003c7924:;
    r0 = _cfg_rd32((r1 + 0x5cu));
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x434588u;
    r2 = 0xbu;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r1 = 0x400534u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r0 = 0x0u;
L_003c7964:;
    _cfg_wr32(r4, r0);
L_003c7968:;
    sp = (sp) + (0xcu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_003c7974:;
    sp = (sp) + (0xcu);
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

s32 Btl_DemonNegotiationCalc(DemonScoutWork* work, u32 player_choice, u32 flynn_stats) {
    return static_cast<s32>(__h18_lift_003c6714(static_cast<u32>(reinterpret_cast<uintptr_t>(work)), player_choice, flynn_stats, 0u));
}

} // namespace smt4::battle
