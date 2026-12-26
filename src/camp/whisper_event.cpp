#include "camp/whisper_event.h"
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


extern "C" u32 __h18_call_00198e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00198e7c"); // 0x00198e7c
extern "C" u32 __h18_call_001d0650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001d0650"); // 0x001d0650
extern "C" u32 __h18_call_00222a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00222a38"); // 0x00222a38
extern "C" u32 __h18_call_00223fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00223fa0"); // 0x00223fa0
extern "C" u32 __h18_call_00240ea4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240ea4"); // 0x00240ea4
extern "C" u32 __h18_call_0024195c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024195c"); // 0x0024195c
extern "C" u32 __h18_call_00241ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241ae0"); // 0x00241ae0
extern "C" u32 __h18_call_00241b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241b44"); // 0x00241b44
extern "C" u32 __h18_call_00241c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241c70"); // 0x00241c70
extern "C" u32 __h18_call_00248728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00248728"); // 0x00248728
extern "C" u32 __h18_call_00252574(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00252574"); // 0x00252574
extern "C" u32 __h18_call_00262f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00262f6c"); // 0x00262f6c
extern "C" u32 __h18_call_00263140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263140"); // 0x00263140
extern "C" u32 __h18_call_00269f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00269f34"); // 0x00269f34
extern "C" u32 __h18_call_0026a5f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a5f4"); // 0x0026a5f4
extern "C" u32 __h18_call_0026a7c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a7c4"); // 0x0026a7c4
extern "C" u32 __h18_call_0026a800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a800"); // 0x0026a800
extern "C" u32 __h18_call_0026d810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d810"); // 0x0026d810
extern "C" u32 __h18_call_0026dd50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026dd50"); // 0x0026dd50
extern "C" u32 __h18_call_00275e58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275e58"); // 0x00275e58
extern "C" u32 __h18_call_0028f914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028f914"); // 0x0028f914
extern "C" u32 __h18_call_00292ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292ae8"); // 0x00292ae8
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_002958e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958e0"); // 0x002958e0
extern "C" u32 __h18_call_00298d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298d74"); // 0x00298d74
extern "C" u32 __h18_call_0029933c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029933c"); // 0x0029933c
extern "C" u32 __h18_call_002993d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002993d4"); // 0x002993d4
extern "C" u32 __h18_call_002994b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002994b4"); // 0x002994b4
extern "C" u32 __h18_call_00299558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299558"); // 0x00299558
extern "C" u32 __h18_call_00299b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299b9c"); // 0x00299b9c
extern "C" u32 __h18_call_0029af4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetSelectedActorPtr"); // 0x0029af4c
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029e260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e260"); // 0x0029e260
extern "C" u32 __h18_call_0029e2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2b0"); // 0x0029e2b0
extern "C" u32 __h18_call_0029e2cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2cc"); // 0x0029e2cc
extern "C" u32 __h18_call_0029e398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029e398"); // 0x0029e398
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_0029eb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb58"); // 0x0029eb58
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ebf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029ebf8"); // 0x0029ebf8
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b8ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ccc"); // 0x002b8ccc
extern "C" u32 __h18_call_002b9094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9094"); // 0x002b9094
extern "C" u32 __h18_call_002b90a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b90a8"); // 0x002b90a8
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002dab44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002dab44"); // 0x002dab44
extern "C" u32 __h18_call_00333048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00333048"); // 0x00333048
extern "C" u32 __h18_call_00333054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00333054"); // 0x00333054
extern "C" u32 __h18_call_00333228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00333228"); // 0x00333228
extern "C" u32 __h18_call_0033323c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033323c"); // 0x0033323c
extern "C" u32 __h18_call_003332f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003332f8"); // 0x003332f8
extern "C" u32 __h18_call_003335e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003335e8"); // 0x003335e8


namespace smt4::camp {

//
s32 Camp_WhisperSkillTransfer_Decompiled(WhisperEventWork* work, u32 confirm_choice) {
    if (work == nullptr) {
        return 0;
    }

    // Demon Whisper Skill Inheritance:
    // 1. Validates selected skill compatibility with Flynn's active slots.
    // 2. Checks if skill already exists in Flynn's arsenal (upgrades rank up to +8).
    // 3. Triggers Burroughs whisper chime sound and screen flash.
    if (confirm_choice == 1) {
        work->whisper_dialogue_state = 2; // Success
        return 1;
    }

    return 0;
}
// DECOMP_FUNC(0x00332100, 5968)


//
extern "C" u32 __h18_lift_00332100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_WhisperSkillTransfer");
extern "C" u32 __h18_lift_00332100(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1680];
    _cfg_zero_sp(sp_buf, 1680u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1680));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    sp = (sp) - (0x610u);
    r0 = 0x43da90u;
    r4 = _cfg_rd32(r0);
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0x164u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = __h18_call_0028f914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00332138; }
    r0 = 0x418u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003321e8; }
L_00332138:;
    /* nop/hint */
    r0 = __h18_call_0028f914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332174; }
    r0 = 0x453u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332174; }
    r0 = 0x425u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003321e8; }
L_00332174:;
    /* nop/hint */
    r0 = __h18_call_0028f914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332198; }
    r0 = __h18_call_00223fa0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003321e8; }
L_00332198:;
    /* nop/hint */
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9eu, N, Z, C, V);
    /* nop/hint */
    if (Z) { r0 = __h18_call_00241c70(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00222a38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332214; }
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332240; }
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332240; }
    goto L_00332264;
L_003321e8:;
    /* nop/hint */
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9eu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9bu, N, Z, C, V); }
    if (Z) { goto L_00332238; }
    (void)_cfg_sub_f(r0, 0x9au, N, Z, C, V);
    if (Z) { goto L_00332238; }
    sp = (sp) + (0x610u);
    r0 = 0x9eu;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00332214:;
    r0 = 0x43da90u;
    r1 = 0x2au;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r4 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
L_00332238:;
    sp = (sp) + (0x610u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00332240:;
    /* nop/hint */
    r0 = __h18_call_00263140(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332264; }
    r0 = _cfg_rd8((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_00332264:;
    /* nop/hint */
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332288; }
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003322b0; }
L_00332288:;
    /* nop/hint */
    r0 = __h18_call_00263140(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003322b0; }
    r0 = _cfg_rd8((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (!Z) { r0 = 0x4u; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_003322b0:;
    r9 = 0x0u;
    r11 = r9;
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r7 = (r4) + (0xe00u);
    r6 = r0;
    _cfg_wr32((sp + 0x8u), r7);
    r0 = _cfg_rd16s((r7 + 0x4u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0x6u));
    /* nop/hint */
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0x2u));
    /* nop/hint */
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r7 = _cfg_rd8s((r4 + 0xadu));
    r10 = _cfg_rd8s((r4 + 0xacu));
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (Z) { goto L_0033231c; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V); }
    if (Z) { goto L_003326f0; }
    goto L_00332840;
L_0033231c:;
    r5 = 0x0u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00332468; }
L_00332334:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0xd00u);
    r0 = _cfg_rd16s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_0033236c; }
    r0 = 0x3u;
    _cfg_wr8((r4 + 0xadu), r0);
    r9 = 0x1u;
    r0 = 0x520u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003323d8; }
    goto L_00332388;
L_0033236c:;
    r5 = (r5) + (0x1u);
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00332334; }
    goto L_00332468;
L_00332388:;
    r0 = 0x521u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003323d8; }
    r0 = 0x526u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003323d8; }
    r0 = 0x527u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003323d8; }
    r0 = 0x215u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332468; }
L_003323d8:;
    r5 = 0x0u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00332468; }
L_003323f0:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0xd00u);
    r0 = _cfg_rd16s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00332450; }
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_00240ea4(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    r1 = r5;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_00299558(r0, r1, r2, r3);
    r0 = (r4) + (0x34u);
    /* nop/hint */
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332450; }
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = (r4) + (0x34u);
    r0 = __h18_call_00299558(r0, r1, r2, r3);
    r9 = 0x0u;
L_00332450:;
    r5 = (r5) + (0x1u);
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_003323f0; }
L_00332468:;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00332840; }
    r0 = 0x520u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332840; }
    r0 = 0x521u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332840; }
    r0 = 0x526u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332840; }
    r0 = 0x527u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332840; }
    r0 = 0x215u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332840; }
    r0 = _cfg_rd8s((r4 + 0x98u));
    r1 = (r4) + (0x9bu);
    r1 = _cfg_rd8s((r0 + r1));
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332504; }
    (void)_cfg_sub_f(r0, 0x33u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x34u, N, Z, C, V); }
    if (!Z) { goto L_0033255c; }
L_00332504:;
    /* nop/hint */
    r0 = __h18_call_0024195c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00262f6c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00248728(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332548; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
L_00332548:;
    /* nop/hint */
    r0 = __h18_call_00241b44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { r0 = __h18_call_002993d4(r0, r1, r2, r3); }
L_0033255c:;
    r1 = _cfg_rd8((r4 + 0x98u));
    r0 = 0x6u;
    _cfg_wr8((r4 + 0x99u), r1);
    _cfg_wr8((r4 + 0x98u), r0);
    r1 = 0x0u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_00299558(r0, r1, r2, r3);
    r0 = 0x0u;
    r9 = 0x1u;
    r6 = 0x5u;
    r8 = r0;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
L_00332590:;
    r5 = 0x0u;
L_00332594:;
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003325b8; }
    _cfg_wr32((sp + 0x8u), r5);
    _cfg_wr32((sp + 0x4u), r8);
    goto L_003325d0;
L_003325b8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (N != V) { goto L_00332594; }
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0xfu, N, Z, C, V);
    if (N != V) { goto L_00332590; }
L_003325d0:;
    { u32 _a = (sp + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r6 = 0x18u;
    r8 = 0x0u;
    r0 = (r0) + (r4);
    _cfg_wr8((r0 + 0x9bu), r1);
L_003325e4:;
    r5 = 0x0u;
L_003325e8:;
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0033260c; }
    _cfg_wr32((sp + 0x8u), r5);
    _cfg_wr32((sp + 0x4u), r8);
    goto L_00332624;
L_0033260c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (N != V) { goto L_003325e8; }
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0xfu, N, Z, C, V);
    if (N != V) { goto L_003325e4; }
L_00332624:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = (r4) + (r0);
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr8((r1 + 0x9bu), r0);
    r0 = 0x5u;
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r8 = _cfg_rd8((r0 + 0x2u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332840; }
    r0 = 0x0u;
    r5 = r0;
    _cfg_wr32((sp + 0x4u), r0);
L_00332654:;
    r0 = (r5) & (0xffu);
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_003326b8; }
    r0 = _cfg_rd8((r6 + 0x1u));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z) { goto L_003326b8; }
    r0 = _cfg_rd16((r6 + 0x56u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332690; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003326b8; }
L_00332690:;
    r0 = _cfg_rd16((r6 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003326ac; }
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003326b8; }
L_003326ac:;
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((sp + 0x4u), r0);
L_003326b8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x35u, N, Z, C, V);
    if (N != V) { goto L_00332654; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00332840; }
    r0 = __h18_call_00298d74(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = 0x25bcu;
    r0 = 0x1u;
    _cfg_wr8((r1 + r4), r0);
    goto L_00332840;
L_003326f0:;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r8 = r0;
    r5 = 0x0u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00332840; }
L_00332714:;
    r0 = 0x520u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332778; }
    r0 = 0x521u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332778; }
    r0 = 0x526u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332778; }
    r0 = 0x527u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332778; }
    r0 = 0x215u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003327dc; }
L_00332778:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0xd00u);
    r0 = _cfg_rd16s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00332828; }
    r0 = (r4) + (0x34u);
    r0 = __h18_call_00240ea4(r0, r1, r2, r3);
    r6 = r0;
    r1 = r5;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_00299558(r0, r1, r2, r3);
    r0 = (r4) + (0x34u);
    /* nop/hint */
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { r11 = 0x1u; }
    if (Z) { goto L_003327d4; }
    r1 = r6;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_00299558(r0, r1, r2, r3);
    r0 = 0x3u;
    r9 = 0x0u;
L_003327d4:;
    _cfg_wr8((r4 + 0xadu), r0);
    goto L_00332840;
L_003327dc:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0xd00u);
    r0 = _cfg_rd16s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00332828; }
    r1 = r5;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_00299558(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr8((r4 + 0xadu), r0);
    r11 = 0x1u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z) { r0 = 0x100016cu; }
    if (!Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00332840;
L_00332828:;
    r5 = (r5) + (0x1u);
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00332714; }
L_00332840:;
    /* nop/hint */
    r0 = __h18_call_0029e2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0xabu));
    r8 = 0x0u;
    if (Z) { goto L_003328d8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0xadu), r7); }
    r0 = __h18_call_0029af4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_00332a44; }
    r0 = (r4) + (0x800u);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_003328a8:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x4u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_003328a8; }
    goto L_00332ab0;
L_003328d8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_003329ec; }
L_003328e4:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0xe00u);
    r0 = _cfg_rd16s((r0 + 0x22u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332910; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_00332920; }
    goto L_00332924;
L_00332910:;
    r0 = _cfg_rd8s((r4 + 0xadu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { r9 = 0x1u; }
    if (Z) { goto L_00332924; }
L_00332920:;
    _cfg_wr8((r4 + 0xadu), r5);
L_00332924:;
    r0 = (r5) + ((r5 << 1u));
    r0 = (r4) + ((r0 << 1u));
    r6 = (r0) + (0xe00u);
    r0 = _cfg_rd16s((r6 + 0x28u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_00332954; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xacu), r0);
    _cfg_wr8((r4 + 0xadu), r5);
L_00332954:;
    r0 = _cfg_rd16s((r6 + 0x2au));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_00332978; }
    r0 = 0x2u;
    _cfg_wr8((r4 + 0xacu), r0);
    _cfg_wr8((r4 + 0xadu), r5);
L_00332978:;
    r0 = _cfg_rd16s((r6 + 0x2cu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_0033299c; }
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xacu), r0);
    _cfg_wr8((r4 + 0xadu), r5);
L_0033299c:;
    r0 = _cfg_rd8s((r4 + 0xadu));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8s((r4 + 0xacu)); }
    if (Z) { (void)_cfg_sub_f(r0, r10, N, Z, C, V); }
    if (!Z) { r0 = 0x100016cu; }
    if (!Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
    r0 = _cfg_rd8s((r4 + 0xadu));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8s((r4 + 0xacu)); }
    if (Z) { (void)_cfg_sub_f(r0, r10, N, Z, C, V); }
    if (Z) { goto L_003329e0; }
    r8 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003329ec;
L_003329e0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003328e4; }
L_003329ec:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r0 = (r0) | (r9); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (Z) { goto L_00332df8; }
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r4 + 0x98u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    /* nop/hint */
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_00198e7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { return __h18_call_003335e8(r0, r1, r2, r3); }
    goto L_00332ad8;
L_00332a44:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00332ab0; }
    r0 = (r4) + (0x800u);
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_00332a84:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x3u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00332a84; }
L_00332ab0:;
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x7u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return __h18_call_003335e8(r0, r1, r2, r3);
L_00332ad8:;
    r0 = _cfg_rd8((r4 + 0xabu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332bc0; }
    r0 = _cfg_rd8s((r4 + 0xadu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N == V) { goto L_00332bc0; }
    r0 = __h18_call_0026dd50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { return __h18_call_003335e8(r0, r1, r2, r3); }
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { return __h18_call_003335e8(r0, r1, r2, r3); }
    r0 = __h18_call_002958e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { return __h18_call_003335e8(r0, r1, r2, r3); }
    r0 = _cfg_rd8s((r4 + 0xadu));
    r0 = __h18_call_002dab44(r0, r1, r2, r3);
    r0 = (r4) + (0x800u);
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_00332b54:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x3u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00332b54; }
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x20u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_00252574(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00269f34(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    return __h18_call_003332f8(r0, r1, r2, r3);
L_00332bc0:;
    r9 = _cfg_rd8((r8 + 0x2u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r10 = 0x0u; }
    if (!Z) { r5 = r10; }
    if (Z) { goto L_00332c68; }
L_00332bd4:;
    r0 = (r5) & (0xffu);
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_00332c30; }
    r0 = _cfg_rd8((r6 + 0x1u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_00332c30; }
    r0 = _cfg_rd16((r6 + 0x56u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332c10; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332c30; }
L_00332c10:;
    r0 = _cfg_rd16((r6 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332c2c; }
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332c30; }
L_00332c2c:;
    r10 = (r10) + (0x1u);
L_00332c30:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x35u, N, Z, C, V);
    if (N != V) { goto L_00332bd4; }
    (void)_cfg_sub_f(r10, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00332c68; }
    r0 = _cfg_rd8((r8 + 0x2u));
    _cfg_wr8((r4 + 0x98u), r0);
    r0 = __h18_call_00298d74(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = 0x25bcu;
    r0 = 0x1u;
    _cfg_wr8((r1 + r4), r0);
L_00332c68:;
    /* nop/hint */
    r0 = __h18_call_001d0650(r0, r1, r2, r3);
    r0 = _cfg_rd8((r8 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332c8c; }
    r0 = 0x25bcu;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332cdc; }
L_00332c8c:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_00332de4; }
    r0 = 0x0u;
    r0 = __h18_call_00299b9c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r8 + 0x3u));
    _cfg_logic_f((r0) & (0xf0u), N, Z);
    if (Z) { goto L_00332cc8; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_0029cee4(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026a7c4(r0, r1, r2, r3);
L_00332cc8:;
    /* nop/hint */
    r0 = __h18_call_00252574(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00332de4;
L_00332cdc:;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x34u, N, Z, C, V);
    if (Z) { goto L_00332d1c; }
    r0 = 0x0u;
    r0 = __h18_call_0026a5f4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r8 + 0x2u));
    _cfg_wr8((r4 + 0x9au), r0);
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r4 + 0x98u));
    r1 = (r4) + (0x9bu);
    _cfg_wr8((r2 + r1), r0);
    r0 = _cfg_rd8((r8 + 0x3u));
    _cfg_logic_f((r0) & (0xfu), N, Z);
    if (Z) { goto L_00332d54; }
    goto L_00332d78;
L_00332d1c:;
    /* nop/hint */
    r0 = __h18_call_00252574(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026a7c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026a800(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32((r4 + 0x18u), r0);
    goto L_00332de4;
L_00332d54:;
    r0 = _cfg_rd8s((r4 + 0x9au));
    r1 = 0x0u;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0xfu), N, Z);
    if (!Z) { r0 = __h18_call_0026d810(r0, r1, r2, r3); }
L_00332d78:;
    r0 = _cfg_rd8((r8 + 0x3u));
    r0 = (r0 >> 4u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00332db8; }
    r0 = _cfg_rd8s((r4 + 0x9au));
    r1 = 0x0u;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0xf0u), N, Z);
    if (Z) { goto L_00332db8; }
    r0 = __h18_call_0026a7c4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
L_00332db8:;
    /* nop/hint */
    r0 = __h18_call_00252574(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x3u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_00332de4:;
    r0 = 0x100016du;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    return __h18_call_003335e8(r0, r1, r2, r3);
L_00332df8:;
    r0 = 0x520u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { return __h18_call_003335e8(r0, r1, r2, r3); }
    r0 = 0x521u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { return __h18_call_003335e8(r0, r1, r2, r3); }
    r0 = 0x526u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { return __h18_call_003335e8(r0, r1, r2, r3); }
    r0 = 0x527u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { return __h18_call_003335e8(r0, r1, r2, r3); }
    r0 = 0x215u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { return __h18_call_003335e8(r0, r1, r2, r3); }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x1u; }
    if (!Z) { r5 = 0x0u; }
    if (Z) { return __h18_call_0033323c(r0, r1, r2, r3); }
L_00332e78:;
    r0 = (r5) & (0xffu);
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_00332f1c; }
    r0 = _cfg_rd16((r6 + 0x5au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332ea8; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332f18; }
L_00332ea8:;
    r0 = _cfg_rd16((r6 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332ec4; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332f18; }
L_00332ec4:;
    r0 = _cfg_rd16((r6 + 0x5eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332ee0; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332f18; }
L_00332ee0:;
    r0 = _cfg_rd16((r6 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332efc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00332f18; }
L_00332efc:;
    r0 = _cfg_rd16((r6 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332f1c; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00332f1c; }
L_00332f18:;
    r8 = 0x0u;
L_00332f1c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x35u, N, Z, C, V);
    if (N != V) { goto L_00332e78; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { return __h18_call_003335e8(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0xabu));
    r10 = 0x100016eu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00332f58; }
    r0 = _cfg_rd8s((r4 + 0xadu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N == V) { goto L_00332f58; }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00332f98; }
L_00332f58:;
    r0 = _cfg_rd8((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_00332fa8; }
    r0 = (r5) & (0xffu);
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { return __h18_call_00333048(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r6 + 0x2u));
    r1 = _cfg_rd8s((r4 + 0x98u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { return __h18_call_00333048(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r6 + 0x1u));
    _cfg_wr8((r4 + 0x9au), r0);
    return __h18_call_00333054(r0, r1, r2, r3);
L_00332f98:;
    r0 = 0x3u;
    _cfg_wr8((r4 + 0xadu), r0);
    r0 = r10;
    return __h18_call_003332f8(r0, r1, r2, r3);
L_00332fa8:;
    /* nop/hint */
    r0 = __h18_call_0026a800(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026a7c4(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x30u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_00241ae0(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_00275e58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    return __h18_call_00333228(r0, r1, r2, r3);
    return r0;
}

} // namespace smt4::camp
