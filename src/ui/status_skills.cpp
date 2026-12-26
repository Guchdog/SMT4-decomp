#include "ui/status_skills.h"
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


extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001c897c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("saveLoadUI_DrawMain"); // 0x001c897c
extern "C" u32 __h18_call_001cfb18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001cfb18"); // 0x001cfb18
extern "C" u32 __h18_call_001cfb6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001cfb6c"); // 0x001cfb6c
extern "C" u32 __h18_call_001cfbb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001cfbb0"); // 0x001cfbb0
extern "C" u32 __h18_call_001cfc8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001cfc8c"); // 0x001cfc8c
extern "C" u32 __h18_call_001cfcfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001cfcfc"); // 0x001cfcfc
extern "C" u32 __h18_call_001cfdb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001cfdb0"); // 0x001cfdb0
extern "C" u32 __h18_call_002168b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002168b4"); // 0x002168b4
extern "C" u32 __h18_call_0026a9fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a9fc"); // 0x0026a9fc
extern "C" u32 __h18_call_0026b9a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b9a4"); // 0x0026b9a4
extern "C" u32 __h18_call_0026b9ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b9ec"); // 0x0026b9ec
extern "C" u32 __h18_call_0027e9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e9e4"); // 0x0027e9e4
extern "C" u32 __h18_call_0027ea24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ea24"); // 0x0027ea24
extern "C" u32 __h18_call_00295780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295780"); // 0x00295780
extern "C" u32 __h18_call_00295798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295798"); // 0x00295798
extern "C" u32 __h18_call_002958a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958a0"); // 0x002958a0
extern "C" u32 __h18_call_002958bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958bc"); // 0x002958bc
extern "C" u32 __h18_call_00295e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e74"); // 0x00295e74
extern "C" u32 __h18_call_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128"); // 0x00297128
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_0029ad98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ad98"); // 0x0029ad98
extern "C" u32 __h18_call_0029bfec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_Close"); // 0x0029bfec
extern "C" u32 __h18_call_0029c72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsNotState2"); // 0x0029c72c
extern "C" u32 __h18_call_0029cbec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cbec"); // 0x0029cbec
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029d080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d080"); // 0x0029d080
extern "C" u32 __h18_call_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8c0"); // 0x0029d8c0
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f278"); // 0x0029f278
extern "C" u32 __h18_call_0029f878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f878"); // 0x0029f878
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f88"); // 0x002a0f88
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e44"); // 0x002b6e44
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b8ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ccc"); // 0x002b8ccc
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002f6734(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("WhisperEffect_func_002f6734"); // 0x002f6734


namespace smt4::ui {

// DECOMP_FUNC(0x001ce98c, 5444)
extern "C" u32 __h18_lift_001ce98c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_StatusScreenSkills");
extern "C" u32 __h18_lift_001ce98c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = (r0) + (0xcc00u);
    r0 = (r0) + (0x378u);
    sp = (sp) - (0x4cu);
    r0 = _cfg_rd32(r0);
    r1 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r0 << 5u));
    r0 = (r5) + ((r0 << 5u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x254u);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd8s(r0);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r10 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x224u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r5) + (0x3400u);
    r0 = (r0) + (0x134u);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr8((sp + 0x34u), r1);
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x40u), r0);
    _cfg_wr32((sp + 0x48u), r0);
    r0 = (r5) + (0xd000u);
    r6 = (r5) + (0x3400u);
    r4 = (r5) + (0x3400u);
    r8 = (r5) + (0x3400u);
    r11 = (r5) + (0x3400u);
    r0 = (r0) + (0x114u);
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    r6 = (r6) + (0x168u);
    r4 = (r4) + (0x138u);
    r8 = (r8) + (0x144u);
    r11 = (r11) + (0x174u);
    r9 = (r5) + (0xd000u);
    _cfg_wr32((sp + 0x28u), r0);
    if (Z) { goto L_001cf684; }
    if (N == V) { goto L_001cea80; }
    r0 = (r5) + (0xd000u);
    r0 = (r0) + (0x134u);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = (r5) + (0xd000u);
    r0 = (r0) + (0x4cu);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = (r5) + (0xd000u);
    r0 = (r0) + (0xb0u);
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    _cfg_wr32((sp + 0x1cu), r0);
    if (!C) { switch (r1) { case 0u: goto L_001ceb1c; case 1u: goto L_001cebb0; case 2u: goto L_001ceed0; case 3u: goto L_001cf228; case 4u: goto L_001cf3d4; default: break; } }
    goto L_001cfaa8;
L_001cea80:;
    (void)_cfg_sub_f(r1, 0x63u, N, Z, C, V);
    if (Z) { return __h18_call_001cfb6c(r0, r1, r2, r3); }
    if (N == V) { goto L_001cead4; }
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (Z) { r8 = 0x1u; }
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_001cfa48; }
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    if (!Z) { goto L_001ceacc; }
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001ceacc; }
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = 0x1u;
    _cfg_wr32(r1, r0);
    r0 = 0xe1u;
L_001ceac8:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_001ceacc:;
    sp = (sp) + (0x4cu);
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
L_001cead4:;
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    if (Z) { return __h18_call_001cfbb0(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r1, 0x65u, N, Z, C, V);
    if (!Z) { goto L_001ceacc; }
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ceacc; }
    r0 = (r5) + (0xacu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ceacc; }
    r0 = __h18_call_002168b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ceacc; }
    goto L_001cfab4;
L_001ceb1c:;
    r0 = 0x1u;
    _cfg_wr8((r10 + 0x4bu), r0);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r5) + (0xacu);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r7 = (r7) + (0x34u);
    r0 = 0x0u;
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((r9 + 0x134u), r0);
    _cfg_wr32((r9 + 0x138u), r0);
    _cfg_wr32((r9 + 0x13cu), r0);
    _cfg_wr32((r9 + 0x140u), r0);
    _cfg_wr32((r9 + 0x124u), r0);
    _cfg_wr32((r9 + 0x128u), r0);
    _cfg_wr32((r9 + 0x12cu), r0);
    _cfg_wr32((r9 + 0x130u), r0);
    _cfg_wr32((r9 + 0x2c4u), r0);
    _cfg_wr32((r9 + 0x2c8u), r0);
    r9 = (r9) + (0x114u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { r0 = __h18_call_0029ccf8(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029bfec(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd16((r10 + 0x46u));
    r0 = __h18_call_002f6734(r0, r1, r2, r3);
    sp = (sp) + (0x4cu);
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
L_001cebb0:;
    r1 = 0x0u;
    r0 = (r5) + (0xacu);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ceacc; }
    r0 = __h18_call_0029c72c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ceacc; }
    r0 = __h18_call_002958a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cec00; }
    r0 = _cfg_rd16((r10 + 0x46u));
    r1 = 0x1u;
    r0 = __h18_call_00295798(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00295780(r0, r1, r2, r3);
L_001cec00:;
    r0 = 0x406u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x0u; }
    if (!Z) { r4 = r8; }
    if (Z) { goto L_001cec44; }
L_001cec18:;
    r6 = (r10) + ((r4 << 1u));
    r2 = _cfg_rd16((r6 + 0x34u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cecb0; }
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = 0x8u;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cecac; }
    goto L_001cec64;
L_001cec44:;
    r0 = _cfg_rd32(r6);
    r1 = 0x3u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x14u;
    _cfg_wr32(r0, r1);
    r0 = 0x9eu;
    goto L_001ceac8;
L_001cec64:;
    r2 = _cfg_rd16((r6 + 0x34u));
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = 0x8u;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cecac; }
    r1 = _cfg_rd32((r9 + 0x2c4u));
    r2 = _cfg_rd16((r6 + 0x34u));
    r1 = (r5) + ((r1 << 1u));
    r1 = (r1) + (0xd100u);
    _cfg_wr16((r1 + 0x34u), r2);
    r0 = _cfg_rd32((r9 + 0x2c4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x2c4u), r0);
    r0 = _cfg_rd32((r9 + 0x2c8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x2c8u), r0);
L_001cecac:;
    r8 = (r8) + (0x1u);
L_001cecb0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cec18; }
    r0 = __h18_call_0029ad98(r0, r1, r2, r3);
    r4 = 0x1u;
    r1 = r0;
    r2 = r0;
    _cfg_wr32((sp + 0x4u), r4);
    r0 = _cfg_rd32((sp + 0x18u));
    r3 = r4;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x1cu));
    r3 = 0x1u;
    r2 = 0x8u;
    r1 = r8;
    _cfg_wr32(sp, r4);
    _cfg_wr32((sp + 0x4u), r4);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x1cu));
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r10) + ((r0 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    r0 = __h18_call_0029cbec(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x18u));
    r4 = 0x0u;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = (r5) + (0x3500u);
    if (Z || (N != V)) { goto L_001ced68; }
L_001ced2c:;
    r1 = (r4) + (0xe4u);
    r0 = 0x28u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r5) + ((r4 << 1u));
    r1 = (r1) + (0x3500u);
    r4 = (r4) + (0x1u);
    _cfg_wr16((r1 + 0x7eu), r0);
    r0 = _cfg_rd16((r6 + 0x7cu));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r6 + 0x7cu), r0);
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001ced2c; }
L_001ced68:;
    r0 = _cfg_rd32((sp + 0x1cu));
    r4 = 0x0u;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001cedbc; }
L_001ced80:;
    r1 = (r4) + (0xecu);
    r0 = 0x28u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r5) + ((r4 << 1u));
    r1 = (r1) + (0x3500u);
    r4 = (r4) + (0x1u);
    _cfg_wr16((r1 + 0x8eu), r0);
    r0 = _cfg_rd16((r6 + 0x7cu));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r6 + 0x7cu), r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001ced80; }
L_001cedbc:;
    r0 = _cfg_rd32((r9 + 0x2c4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = 0x0u; }
    if (Z || (N != V)) { goto L_001ceea8; }
L_001cedcc:;
    r0 = (r5) + ((r11 << 1u));
    r4 = 0x0u;
    r6 = (r0) + (0xd100u);
L_001cedd8:;
    r1 = (r5) + ((r4 << 1u));
    r8 = (r1) + (0xd100u);
    r0 = _cfg_rd16((r6 + 0x34u));
    r1 = _cfg_rd16((r8 + 0x14u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001cee18; }
    r0 = ((r4 << 3u)) - (r4);
    r1 = 0x5u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x3c8u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd16((r8 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r8 + 0x24u), r0);
L_001cee18:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cedd8; }
    r4 = 0x0u;
L_001cee28:;
    r1 = _cfg_rd16((r6 + 0x34u));
    r0 = (r10) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001cee58; }
    r0 = ((r4 << 3u)) - (r4);
    r1 = 0x5u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
L_001cee58:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cee28; }
    r0 = _cfg_rd32((r9 + 0x2c4u));
    r11 = (r11) + (0x1u);
    (void)_cfg_sub_f(r11, r0, N, Z, C, V);
    if (N != V) { goto L_001cedcc; }
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = 0xau;
    _cfg_wr32(r1, r0);
    r0 = 0x356cu;
    r1 = 0xcau;
    r0 = _cfg_rd32((r0 + r5));
    r0 = __h18_call_0027ea24(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_0027e9e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cfaa8;
L_001ceea8:;
    r0 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32(r11);
    r1 = 0xeu;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    sp = (sp) + (0x4cu);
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
L_001ceed0:;
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = (r9) + (0x2c4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001cef00; }
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xe1u, N, Z, C, V);
    if (Z) { r0 = 0x6bu; }
    if (!Z) { goto L_001cef18; }
    goto L_001cef14;
L_001cef00:;
    /* nop/hint */
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6bu, N, Z, C, V);
    if (Z) { r0 = 0xe1u; }
    if (!Z) { goto L_001cef18; }
L_001cef14:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_001cef18:;
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r7 = r0;
    r1 = (~(0x0u));
    r0 = (sp) + (0x4u);
    r11 = 0x1u;
    r6 = 0x0u;
    r2 = (sp) + (0x34u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r11);
    }
    r3 = r1;
    r2 = (r5) + (0x3500u);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((sp + 0x1cu));
    r2 = (r2) + (0x8eu);
    r1 = r6;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cef7c; }
    r0 = _cfg_rd32((sp + 0x1cu));
    r1 = 0x0u;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cefac; }
L_001cef7c:;
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { r0 = 0x100016cu; }
    if (!Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
L_001cef90:;
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r10) + ((r0 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    r0 = __h18_call_0029cbec(r0, r1, r2, r3);
    sp = (sp) + (0x4cu);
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
L_001cefac:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r1 = _cfg_rd8s((sp + 0x34u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r6 = 0x0u; }
    if (!Z) { r4 = r6; }
    if (Z) { goto L_001cf174; }
L_001cefcc:;
    r0 = (r10) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cefe8; }
    r0 = __h18_call_0026a9fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
L_001cefe8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cefcc; }
    r0 = _cfg_rd32((r9 + 0x2c4u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_001ceacc; }
    r6 = (r10) + ((r7 << 1u));
    r0 = _cfg_rd16((r6 + 0x34u));
    r0 = __h18_call_0026a9fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ceacc; }
    r2 = _cfg_rd16((r6 + 0x34u));
    r1 = _cfg_rd32((r9 + 0x2c4u));
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001ceacc; }
    r1 = _cfg_rd32((r9 + 0x2c4u));
    r0 = _cfg_rd16((r6 + 0x34u));
    r1 = (r5) + ((r1 << 1u));
    r1 = (r1) + (0xd100u);
    _cfg_wr16((r1 + 0x34u), r0);
    r0 = _cfg_rd32((r9 + 0x2c4u));
    r1 = 0x8u;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x2c4u), r0);
    r2 = _cfg_rd16((r6 + 0x34u));
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf0e4; }
    r0 = ((r7 << 3u)) - (r7);
    r1 = 0x5u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r4 = 0x0u;
L_001cf090:;
    r1 = _cfg_rd16((r6 + 0x34u));
    r0 = (r5) + ((r4 << 1u));
    r7 = (r0) + (0xd100u);
    r0 = _cfg_rd16((r7 + 0x14u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001cf0c8; }
    r0 = ((r4 << 3u)) - (r4);
    r1 = 0x5u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x3c8u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    _cfg_wr16((r7 + 0x24u), r11);
L_001cf0c8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cf090; }
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = 0xau;
    _cfg_wr32(r1, r0);
    goto L_001cf110;
L_001cf0e4:;
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0xd100u);
    r0 = _cfg_rd16((r0 + 0x14u));
    r0 = __h18_call_0029cbec(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32(r0, r1);
L_001cf110:;
    /* nop/hint */
    r0 = __h18_call_0029ad98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_001cf144; }
L_001cf124:;
    r2 = (r5) + ((r1 << 1u));
    r2 = (r2) + (0xd100u);
    r2 = _cfg_rd16((r2 + 0x14u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cf154; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001cf124; }
L_001cf144:;
    r0 = 0x100016du;
L_001cf148:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    sp = (sp) + (0x4cu);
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
L_001cf154:;
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029cbec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cf144;
L_001cf174:;
    r1 = 0x1u;
    r0 = 0xau;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf1cc; }
L_001cf18c:;
    r0 = 0x100016eu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r0 = 0x9au;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd32(r0);
    r0 = 0x63u;
    _cfg_wr32(r4, r1);
    r1 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32(r1, r0);
    sp = (sp) + (0x4cu);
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
L_001cf1cc:;
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001ceacc; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ceacc; }
    r9 = (r9) + (0x2c4u);
    { u32 _b = r9;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001ceacc; }
    _cfg_wr32(r8, r6);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x5u;
    _cfg_wr32(r0, r1);
    r0 = 0x100016eu;
    goto L_001cf148;
L_001cf228:;
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = (r9) + (0x2c4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001cf258; }
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xe1u, N, Z, C, V);
    if (Z) { r0 = 0x6bu; }
    if (!Z) { goto L_001cf270; }
    goto L_001cf26c;
L_001cf258:;
    /* nop/hint */
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6bu, N, Z, C, V);
    if (Z) { r0 = 0xe1u; }
    if (!Z) { goto L_001cf270; }
L_001cf26c:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_001cf270:;
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0x1u;
    r3 = (sp) + (0x4u);
    r6 = 0x0u;
    r0 = (~(0x0u));
    r2 = (sp) + (0x34u);
    _cfg_wr32((sp + 0x10u), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r6);
    }
    r3 = r0;
    r2 = (r5) + (0x3500u);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x18u));
    r2 = (r2) + (0x7eu);
    r1 = r6;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cf2d8; }
    r0 = _cfg_rd32((sp + 0x18u));
    r1 = 0x0u;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf314; }
L_001cf2d8:;
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { r0 = 0x100016cu; }
    if (!Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x18u));
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0xd100u);
    r0 = _cfg_rd16((r0 + 0x14u));
    r0 = __h18_call_0029cbec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cf3c0;
L_001cf314:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r1 = _cfg_rd8s((sp + 0x34u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_001cf34c; }
    _cfg_wr32(r8, r6);
    r0 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32(r0, r1);
    r0 = 0x100016du;
    goto L_001cf3bc;
L_001cf34c:;
    r1 = 0x1u;
    r0 = 0xau;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cf18c; }
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cf3c0; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf3c0; }
    r0 = _cfg_rd32((r9 + 0x2c4u));
    r1 = 0x2u;
    r0 = (r0) - (0x1u);
    _cfg_wr32((r9 + 0x2c4u), r0);
    r2 = (r5) + ((r0 << 1u));
    r0 = 0xd134u;
    _cfg_wr16((r0 + r2), r6);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32(r0, r1);
    r0 = 0x100016eu;
L_001cf3bc:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
L_001cf3c0:;
    r0 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001ceacc; }
    goto L_001cef90;
L_001cf3d4:;
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001cf5d8; }
    r0 = (r5) + ((r11 << 1u));
    r6 = (r0) + (0xd100u);
    r3 = _cfg_rd16((r6 + 0x14u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cf548; }
    r2 = _cfg_rd32((r9 + 0x2c4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = (r5) + ((r2 << 1u));
    r1 = (r1) + (0xd100u);
    r4 = _cfg_rd16((r1 + 0x32u));
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_001cf49c; }
L_001cf41c:;
    r12 = (r5) + ((r1 << 1u));
    r12 = (r12) + (0xd100u);
    r12 = _cfg_rd16((r12 + 0x34u));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_001cf490; }
    r1 = (r5) + ((r1 << 1u));
    r1 = (r1) + (0xd100u);
    r2 = (r2) - (0x1u);
    r3 = 0x0u;
    _cfg_wr32((r9 + 0x2c4u), r2);
    _cfg_wr16((r1 + 0x34u), r3);
    _cfg_wr16((r6 + 0x24u), r3);
    r0 = _cfg_rd16((r6 + 0x14u));
    r0 = __h18_call_0026b9a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf49c; }
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r10) + ((r0 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    r0 = __h18_call_0026b9a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r9 + 0x2c8u)); }
    if (Z) { r0 = (r0) - (0x1u); }
    if (Z) { _cfg_wr32((r9 + 0x2c8u), r0); }
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((sp + 0x48u), r0); }
    goto L_001cf49c;
L_001cf490:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001cf41c; }
L_001cf49c:;
    r3 = 0x2c6dd8u;
    r0 = _cfg_rd32((sp + 0x24u));
    r2 = 0x2u;
    r1 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr16((r6 + 0x14u), r4);
    _cfg_wr16((r6 + 0x24u), r0);
    r0 = __h18_call_0029ad98(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cf4f4; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_001cf5b0; }
L_001cf4dc:;
    r2 = (r7) + ((r0 << 1u));
    r2 = _cfg_rd16((r2 + 0x34u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_001cf538; }
    r0 = 0x1u;
    goto L_001cf594;
L_001cf4f4:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_001cf5b0; }
L_001cf500:;
    r2 = (r7) + ((r0 << 1u));
    r2 = _cfg_rd16((r2 + 0x34u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_001cf528; }
    r0 = 0x1u;
    _cfg_wr16((r6 + 0x24u), r0);
    r0 = _cfg_rd32((r9 + 0x2c8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x2c8u), r0);
    goto L_001cf5b0;
L_001cf528:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001cf500; }
    goto L_001cf5b0;
L_001cf538:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001cf4dc; }
    goto L_001cf5b0;
L_001cf548:;
    r1 = _cfg_rd32((r9 + 0x2c4u));
    r0 = 0x0u;
    r4 = r0;
    r1 = (r5) + ((r1 << 1u));
    r1 = (r1) + (0xd100u);
    r1 = _cfg_rd16((r1 + 0x32u));
    _cfg_wr16((r6 + 0x14u), r1);
    _cfg_wr16((r6 + 0x24u), r0);
    r0 = __h18_call_0029ad98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001cf5b0; }
L_001cf578:;
    r1 = (r7) + ((r4 << 1u));
    r0 = _cfg_rd16((r6 + 0x14u));
    r1 = _cfg_rd16((r1 + 0x34u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001cf59c; }
    r0 = _cfg_rd16((r6 + 0x24u));
    r0 = (r0) + (0x1u);
L_001cf594:;
    _cfg_wr16((r6 + 0x24u), r0);
    goto L_001cf5b0;
L_001cf59c:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_0029ad98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001cf578; }
L_001cf5b0:;
    r1 = 0x6u;
    r0 = (r5) + (0x6b0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = ((r11 << 3u)) - (r11);
    r1 = 0x5u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x3c8u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
L_001cf5d8:;
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001cf670; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001cf604; }
    r0 = ((r11 << 3u)) - (r11);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x3c8u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
L_001cf604:;
    r0 = (r5) + (0x6b0u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf670; }
    r0 = ((r11 << 3u)) - (r11);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r4 = (r0) + (0x400u);
    r4 = (r4) + (0x3c8u);
    r0 = r4;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf670; }
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r3 = 0x2c6dd8u;
    r0 = _cfg_rd32((sp + 0x28u));
    r2 = 0x2u;
    r1 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = 0x2u;
    _cfg_wr32(r1, r0);
    goto L_001cef90;
L_001cf670:;
    r0 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001ceacc; }
    goto L_001cef90;
L_001cf684:;
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001cfa1c; }
    r6 = 0x0u;
    _cfg_wr32((r9 + 0x2d0u), r6);
    r0 = (~(0x0u));
    _cfg_wr32((r9 + 0x2d4u), r6);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r9 + 0x2c4u));
    r3 = r6;
    r4 = r6;
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0xd100u);
    r0 = _cfg_rd16((r0 + 0x32u));
L_001cf6bc:;
    r1 = (r5) + ((r3 << 1u));
    r1 = (r1) + (0xd100u);
    r1 = _cfg_rd16((r1 + 0x14u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001cf908; }
    r0 = (r7) + ((r3 << 1u));
    r1 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cf8e4; }
    r1 = (r5) + ((r3 << 1u));
    r12 = (r1) + (0xd100u);
    _cfg_wr32((sp + 0x24u), r12);
    _cfg_wr16((r12 + 0x24u), r6);
    r0 = _cfg_rd16((r0 + 0x34u));
    r2 = (r5) + (r3);
    _cfg_wr32((sp + 0x4u), r3);
    r3 = _cfg_rd16((r12 + 0x14u));
    r2 = (r2) + (0xd000u);
    r1 = 0x1u;
    _cfg_wr32((sp + 0x10u), r3);
    _cfg_wr16((r12 + 0x14u), r0);
    _cfg_wr8((r2 + 0x2d0u), r1);
    r1 = r0;
    _cfg_wr32((sp + 0x20u), r0);
    r0 = r10;
    r0 = __h18_call_0026b9ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf88c; }
    r0 = _cfg_rd32((r9 + 0x2c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001cf754; }
    r1 = _cfg_rd32((r9 + 0x2c4u));
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = (r5) + ((r1 << 1u));
    r1 = (r1) + (0xd100u);
    _cfg_wr16((r1 + 0x32u), r0);
    goto L_001cf858;
L_001cf754:;
    r2 = _cfg_rd32((r9 + 0x2c4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001cf7d4; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z) { goto L_001cf784; }
    r2 = (r5) + ((r2 << 1u));
    r2 = (r2) + (0xd100u);
    r1 = 0x1u;
    r12 = _cfg_rd16((r2 + 0x32u));
    _cfg_wr16((r2 + 0x34u), r12);
L_001cf784:;
    r2 = _cfg_rd32((r9 + 0x2c4u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_001cf7d4; }
L_001cf790:;
    r2 = (r2) - (r1);
    r1 = (r1) + (0x1u);
    r2 = (r5) + ((r2 << 1u));
    r2 = (r2) + (0xd100u);
    r0 = (r0) + (0x2u);
    r12 = _cfg_rd16((r2 + 0x32u));
    _cfg_wr16((r2 + 0x34u), r12);
    r2 = _cfg_rd32((r9 + 0x2c4u));
    r2 = (r2) - (r1);
    r1 = (r1) + (0x1u);
    r2 = (r5) + ((r2 << 1u));
    r2 = (r2) + (0xd100u);
    r12 = _cfg_rd16((r2 + 0x32u));
    _cfg_wr16((r2 + 0x34u), r12);
    r2 = _cfg_rd32((r9 + 0x2c4u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001cf790; }
L_001cf7d4:;
    r1 = r2;
    r2 = (0x8u) - (r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001cf84c; }
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    r12 = 0x0u;
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_001cf810; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001cf810; }
    r12 = (r5) + ((r1 << 1u));
    r4 = (r12) + (0xd100u);
    r12 = 0x1u;
    _cfg_wr16((r4 + 0x34u), r6);
L_001cf810:;
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_001cf84c; }
L_001cf818:;
    r4 = (r1) + (r12);
    r12 = (r12) + (0x1u);
    r11 = (r1) + (r12);
    r4 = (r5) + ((r4 << 1u));
    r11 = (r5) + ((r11 << 1u));
    r4 = (r4) + (0xd100u);
    r11 = (r11) + (0xd100u);
    r0 = (r0) + (0x2u);
    _cfg_wr16((r4 + 0x34u), r6);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    r12 = (r12) + (0x1u);
    _cfg_wr16((r11 + 0x34u), r6);
    if (!Z && (N == V)) { goto L_001cf818; }
L_001cf84c:;
    r1 = 0xd134u;
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr16((r1 + r5), r0);
L_001cf858:;
    r1 = _cfg_rd32((sp + 0x24u));
    r0 = 0x1u;
    _cfg_wr16((r1 + 0x24u), r0);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0026b9a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cf884; }
    r0 = _cfg_rd32((r9 + 0x2c8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x2c8u), r0);
L_001cf884:;
    r4 = 0x1u;
    goto L_001cf914;
L_001cf88c:;
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = r10;
    r0 = __h18_call_0026b9ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf8c4; }
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0026b9a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf8c4; }
    r0 = _cfg_rd32((r9 + 0x2c8u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r9 + 0x2c8u), r0);
L_001cf8c4:;
    r0 = _cfg_rd32((r9 + 0x2c4u));
    r4 = 0x1u;
    r0 = (r0) - (0x1u);
    _cfg_wr32((r9 + 0x2c4u), r0);
    r1 = (r5) + ((r0 << 1u));
    r0 = 0xd134u;
    _cfg_wr16((r0 + r1), r6);
    goto L_001cf914;
L_001cf8e4:;
    r0 = (r5) + ((r3 << 1u));
    r0 = (r0) + (0xd100u);
    r2 = (r5) + (r3);
    r2 = (r2) + (0xd000u);
    _cfg_wr16((r0 + 0x14u), r6);
    r1 = 0x1u;
    _cfg_wr16((r0 + 0x24u), r6);
    _cfg_wr8((r2 + 0x2d0u), r1);
    goto L_001cf914;
L_001cf908:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cf6bc; }
L_001cf914:;
    r3 = 0x2c6dd8u;
    r0 = _cfg_rd32((sp + 0x28u));
    r2 = 0x2u;
    r1 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cf94c; }
    r0 = _cfg_rd32((r9 + 0x2c4u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r9 + 0x2c4u), r0);
    r1 = (r5) + ((r0 << 1u));
    r1 = (r1) + (0xd100u);
    _cfg_wr16((r1 + 0x34u), r6);
L_001cf94c:;
    r3 = _cfg_rd32((sp + 0x4u));
    r2 = r7;
    r1 = r10;
    r0 = r5;
    r0 = __h18_call_001c897c(r0, r1, r2, r3);
    r3 = 0x2c6dd8u;
    r0 = _cfg_rd32((sp + 0x28u));
    r2 = 0x2u;
    r1 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    _cfg_wr32((r9 + 0x2c4u), r6);
    r4 = 0x0u;
    _cfg_wr32((r9 + 0x2c8u), r6);
L_001cf980:;
    r0 = (r5) + ((r4 << 1u));
    r6 = (r0) + (0xd100u);
    r0 = _cfg_rd16((r6 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cfa10; }
    r0 = __h18_call_0026b9a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf9d8; }
    r1 = _cfg_rd16((r6 + 0x14u));
    r0 = r10;
    r0 = __h18_call_0026b9ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cf9d8; }
    r0 = (r9) + (0x2c4u);
    r2 = (r9) + (0x2c4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x1u);
    r1 = (r1) + (0x1u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    goto L_001cfa10;
L_001cf9d8:;
    r0 = _cfg_rd16((r6 + 0x14u));
    r0 = __h18_call_0026b9a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cfa10; }
    r1 = _cfg_rd16((r6 + 0x14u));
    r0 = r10;
    r0 = __h18_call_0026b9ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cfa10; }
    r0 = _cfg_rd32((r9 + 0x2c4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x2c4u), r0);
L_001cfa10:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cf980; }
L_001cfa1c:;
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001ceacc; }
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = 0x2u;
    _cfg_wr32(r1, r0);
    r0 = 0x0u;
    _cfg_wr32((r9 + 0x2d0u), r0);
    _cfg_wr32((r9 + 0x2d4u), r0);
    sp = (sp) + (0x4cu);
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
L_001cfa48:;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r6 = (r5) + ((r0 << 2u));
    r0 = (r6) + (0x400u);
    r0 = (r0) + (0x3c8u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r6) + (0xc00u);
    if (Z) { r8 = 0x0u; }
    r0 = (r0) + (0x28u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r8 = 0x0u; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cfa48; }
    r0 = __h18_call_002b6e44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cfaa8; }
    r0 = __h18_call_00295e74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { return __h18_call_001cfb18(r0, r1, r2, r3); }
L_001cfaa8:;
    r0 = _cfg_rd32((sp + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ceacc; }
L_001cfab4:;
    r0 = _cfg_rd32((r9 + 0x2c4u));
    r11 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r5) + (0xd100u); }
    if (!Z && (N == V)) { r0 = (r0) + (0x32u); }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x1cu), r0); }
    if (Z || (N != V)) { return __h18_call_001cfdb0(r0, r1, r2, r3); }
    /* nop/hint */
    r0 = __h18_call_0029ad98(r0, r1, r2, r3);
    r10 = r0;
    r0 = (r5) + ((r11 << 1u));
    r8 = (r0) + (0xd100u);
    r0 = _cfg_rd16((r8 + 0x34u));
    r0 = __h18_call_0026b9a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { return __h18_call_001cfc8c(r0, r1, r2, r3); }
    return __h18_call_001cfcfc(r0, r1, r2, r3);
    return r0;
}
#if 0
// Original partial readable draft retained for reconstruction; not compiled.
void Ui_StatusScreenSkills(StatusSkillsWork* work, void* render_ctx) {
    (void)render_ctx;
    if (work == nullptr) {
        return;
    }

    // Status Screen Skill Inspector:
    // Formats and displays skill name, elemental badges, MP cost, and effect description.
}
#endif

} // namespace smt4::ui
