#include "ui/quest_ui.h"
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

extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002523c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002523c0"); // 0x002523c0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_00251fd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00251fd8"); // 0x00251fd8
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_0025165c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025165c"); // 0x0025165c
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_001c35b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c35b8"); // 0x001c35b8
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002be4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be4dc"); // 0x002be4dc
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_00251504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00251504"); // 0x00251504
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_002513bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002513bc"); // 0x002513bc
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b1c"); // 0x002c0b1c
extern "C" u32 __h18_call_0029a504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a504"); // 0x0029a504
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc

namespace smt4::ui {

// DECOMP_FUNC(0x0021243c, 5820)

// Lifted from 0x0021243c (5820 B) via tools/h18_autolift_cfg.py (H18 v98-batch16).
// DECOMP_FUNC(0x0021243c, 5820)
extern "C" u32 __h18_lift_0021243c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_QuestCenterListRender");
extern "C" u32 __h18_lift_0021243c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[408];
    _cfg_zero_sp(sp_buf, 408u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 408));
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
    r0 = 0x43dcf0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x114u);
    r4 = _cfg_rd32(r0);
    s[17] = 0x3f800000u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002124d4; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (Z) { goto L_0021247c; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_002124d4; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_0021248c; }
    goto L_00212498;
L_0021247c:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002124d4; }
    goto L_00212498;
L_0021248c:;
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_002124d4; }
L_00212498:;
    r0 = (r4) + (0x298u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002124c0; }
    r0 = (r4) + (0x298u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002124e4; }
L_002124c0:;
    r0 = (r4) + (0x298u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002124e4; }
L_002124d4:;
    sp = (sp) + (0x114u);
    r0 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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
L_002124e4:;
    r5 = 0x44ea00u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r5 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r11 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00212544; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r11);
L_00212544:;
    r0 = _cfg_rd8((r4 + 0x42u));
    s[18] = 0x3f000000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002125c0; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xc8u);
    r6 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = 0x5bu;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r5;
    r2 = 0x3u;
    r1 = 0x19u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r5 = 0x0u;
L_00212590:;
    r0 = (r4) + (r5);
    s[16] = s[17];
    r0 = _cfg_rd8((r0 + 0x678u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[16] = s[18]; }
    r0 = _cfg_rd32((r4 + 0x6c8u));
    r0 = __h18_call_002523c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x0u; }
    if (!Z) { r7 = r8; }
    if (!Z) { goto L_002133c8; }
    goto L_002133b0;
L_002125c0:;
    r5 = 0x0u;
    r8 = (sp) + (0xcu);
    r9 = (sp) + (0x7cu);
L_002125cc:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x298u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r8 + (r5 << 2u)), r0);
    r0 = (r6) + (0x298u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    _cfg_wr32((r9 + (r5 << 2u)), r0);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002125cc; }
    s[16] = s[17];
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r6 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r5 = _cfg_rd32(r6);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00212654; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r11);
L_00212654:;
    r5 = 0x0u;
L_00212658:;
    r0 = (r4) + (r5);
    s[0] = s[17];
    r0 = _cfg_rd8((r0 + 0x678u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[18]; }
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00212680; }
    s[16] = s[0];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00212680:;
    r0 = (r4) + ((r5 << 2u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r3 = _cfg_rd32((r9 + (r5 << 2u)));
    r2 = _cfg_rd32((r8 + (r5 << 2u)));
    r1 = 0x0u;
    r0 = __h18_call_00251fd8(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00212658; }
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r5 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002126f4; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r11);
L_002126f4:;
    s[16] = s[17];
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[19] = s[17];
    s[17] = s[18];
    r5 = 0x0u;
L_0021270c:;
    r0 = (r4) + (r5);
    r0 = _cfg_rd8((r0 + 0x678u));
    s[0] = s[19];
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[17]; }
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00212734; }
    s[16] = s[0];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00212734:;
    r0 = (r4) + ((r5 << 2u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r3 = _cfg_rd32((r9 + (r5 << 2u)));
    r2 = _cfg_rd32((r8 + (r5 << 2u)));
    r1 = 0x1u;
    r0 = __h18_call_00251fd8(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0021270c; }
    s[16] = s[19];
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r5 = 0x0u;
L_0021276c:;
    r0 = (r4) + (r5);
    s[0] = s[19];
    r0 = _cfg_rd8((r0 + 0x678u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[17]; }
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00212794; }
    s[16] = s[0];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00212794:;
    r0 = (r4) + ((r5 << 2u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r3 = _cfg_rd32((r9 + (r5 << 2u)));
    r2 = _cfg_rd32((r8 + (r5 << 2u)));
    r1 = 0x2u;
    r0 = __h18_call_00251fd8(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0021276c; }
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[16] = s[19];
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r5 = 0x0u;
L_002127d0:;
    r0 = (r4) + (r5);
    s[0] = s[19];
    r0 = _cfg_rd8((r0 + 0x678u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[17]; }
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_002127f8; }
    s[16] = s[0];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_002127f8:;
    r0 = (r4) + ((r5 << 2u));
    goto L_00212810;
L_00212810:;
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r3 = _cfg_rd32((r9 + (r5 << 2u)));
    r2 = _cfg_rd32((r8 + (r5 << 2u)));
    r1 = 0x3u;
    r0 = __h18_call_00251fd8(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002127d0; }
    s[16] = s[19];
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[18] = s[19];
    r5 = 0x0u;
L_00212848:;
    r0 = (r4) + (r5);
    r0 = _cfg_rd8((r0 + 0x678u));
    s[0] = s[18];
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[17]; }
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00212870; }
    s[16] = s[0];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00212870:;
    r0 = (r4) + ((r5 << 2u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r3 = _cfg_rd32((r9 + (r5 << 2u)));
    r2 = _cfg_rd32((r8 + (r5 << 2u)));
    r1 = 0x4u;
    r0 = __h18_call_00251fd8(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00212848; }
    r5 = 0x0u;
L_0021289c:;
    r0 = (r4) + (r5);
    s[0] = s[18];
    r0 = _cfg_rd8((r0 + 0x678u));
    r2 = _cfg_rd32((r9 + (r5 << 2u)));
    r1 = _cfg_rd32((r8 + (r5 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[17]; }
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r0 = __h18_call_0025165c(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0021289c; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0) + ((r0 << 1u));
    r7 = (r0 << 2u);
    r5 = (r7) + (0xcu);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = 0x18u; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8((r0 + 0x10bu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_00212908; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r5 = _cfg_rd8((r0 + 0x10bu));
L_00212908:;
    r6 = r7;
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    if (N == V) { goto L_002129a4; }
L_00212914:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00212964; }
    r0 = _cfg_asr32(r6, 31u);
    r0 = (r6) + ((r0 >> 30u));
    r0 = (r0) & ~(0x3u);
    r0 = (r6) - (r0);
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r0) + ((r0 << 2u));
    r10 = (r4) + ((r0 << 2u));
    r0 = (r10) + (0x298u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r8 + (r6 << 2u)), r0);
    r0 = (r10) + (0x298u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    _cfg_wr32((r9 + (r6 << 2u)), r0);
L_00212954:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00212998; }
    goto L_00212984;
L_00212964:;
    r0 = (r4) + (0x180u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r8 + (r6 << 2u)), r0);
    r0 = (r4) + (0x180u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    _cfg_wr32((r9 + (r6 << 2u)), r0);
    /* nop/hint */
    goto L_00212954;
L_00212984:;
    /* nop/hint */
    r0 = __h18_call_001c35b8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + (r6 << 2u)));
    r0 = (r0) + (r1);
    _cfg_wr32((r8 + (r6 << 2u)), r0);
L_00212998:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (N != V) { goto L_00212914; }
L_002129a4:;
    s[16] = s[18];
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r10 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r6 = _cfg_rd32(r10);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x2acu);
    r1 = _cfg_rd32(r6);
    r2 = (r6) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002129fc; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x18u), r11);
L_002129fc:;
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r6 = r7;
    if (N == V) { goto L_00212a5c; }
L_00212a08:;
    r0 = (r4) + ((r6 << 3u));
    r0 = (r0) + (0x700u);
    s[0] = s[18];
    r0 = _cfg_rd16((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[17]; }
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00212a34; }
    s[16] = s[0];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00212a34:;
    r0 = (r4) + ((r6 << 2u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r3 = _cfg_rd32((r9 + (r6 << 2u)));
    r2 = _cfg_rd32((r8 + (r6 << 2u)));
    r1 = 0x0u;
    r0 = __h18_call_00251fd8(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (N != V) { goto L_00212a08; }
L_00212a5c:;
    r6 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x2acu);
    r1 = _cfg_rd32(r6);
    r2 = (r6) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00212aa4; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x18u), r11);
L_00212aa4:;
    s[16] = s[18];
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r6 = r7;
    if (N == V) { goto L_00212b10; }
L_00212abc:;
    r0 = (r4) + ((r6 << 3u));
    r0 = (r0) + (0x700u);
    s[0] = s[18];
    r0 = _cfg_rd16((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[17]; }
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00212ae8; }
    s[16] = s[0];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00212ae8:;
    r0 = (r4) + ((r6 << 2u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r3 = _cfg_rd32((r9 + (r6 << 2u)));
    r2 = _cfg_rd32((r8 + (r6 << 2u)));
    r1 = 0x1u;
    r0 = __h18_call_00251fd8(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (N != V) { goto L_00212abc; }
L_00212b10:;
    s[16] = s[18];
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r6 = r7;
    if (N == V) { goto L_00212b7c; }
L_00212b28:;
    r0 = (r4) + ((r6 << 3u));
    r0 = (r0) + (0x700u);
    s[0] = s[18];
    r0 = _cfg_rd16((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[17]; }
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00212b54; }
    s[16] = s[0];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00212b54:;
    r0 = (r4) + ((r6 << 2u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r3 = _cfg_rd32((r9 + (r6 << 2u)));
    r2 = _cfg_rd32((r8 + (r6 << 2u)));
    r1 = 0x2u;
    r0 = __h18_call_00251fd8(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (N != V) { goto L_00212b28; }
L_00212b7c:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[16] = s[18];
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r6 = r7;
    if (N == V) { goto L_00212bf0; }
L_00212b9c:;
    r0 = (r4) + ((r6 << 3u));
    r0 = (r0) + (0x700u);
    s[0] = s[18];
    r0 = _cfg_rd16((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[17]; }
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00212bc8; }
    s[16] = s[0];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00212bc8:;
    r0 = (r4) + ((r6 << 2u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r3 = _cfg_rd32((r9 + (r6 << 2u)));
    r2 = _cfg_rd32((r8 + (r6 << 2u)));
    r1 = 0x3u;
    r0 = __h18_call_00251fd8(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (N != V) { goto L_00212b9c; }
L_00212bf0:;
    s[16] = s[18];
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r6 = r7;
    if (N == V) { goto L_00212c5c; }
L_00212c08:;
    r0 = (r4) + ((r6 << 3u));
    r0 = (r0) + (0x700u);
    s[0] = s[18];
    r0 = _cfg_rd16((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[17]; }
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00212c34; }
    s[16] = s[0];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00212c34:;
    r0 = (r4) + ((r6 << 2u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r3 = _cfg_rd32((r9 + (r6 << 2u)));
    r2 = _cfg_rd32((r8 + (r6 << 2u)));
    r1 = 0x4u;
    r0 = __h18_call_00251fd8(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (N != V) { goto L_00212c08; }
L_00212c5c:;
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r6 = r7;
    if (N == V) { goto L_00212ca0; }
L_00212c68:;
    r0 = (r4) + ((r6 << 3u));
    r0 = (r0) + (0x700u);
    s[0] = s[18];
    r0 = _cfg_rd16((r0 + 0x3cu));
    r2 = _cfg_rd32((r9 + (r6 << 2u)));
    r1 = _cfg_rd32((r8 + (r6 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[17]; }
    r0 = (r4) + ((r6 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = __h18_call_0025165c(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (N != V) { goto L_00212c68; }
L_00212ca0:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { s[0] = s[17]; }
    if (Z) { r0 = __h18_call_002bf710(r0, r1, r2, r3); }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xc8u);
    r6 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r8 = r0;
    r0 = r6;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r9 = 0x97u;
    r3 = r8;
    r2 = 0x1eu;
    r1 = 0x19u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x1fu;
    r1 = 0x19u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x20u;
    r1 = 0x19u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x21u;
    r1 = 0x19u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x22u;
    r1 = 0x19u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x23u;
    r1 = 0x19u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r9 = 0x9cu;
    r3 = r8;
    r2 = 0x28u;
    r1 = 0x19u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0xf49800ffu;
    /* nop/hint */
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r1 = (0x212da8u) + (0x2e0u);
    r2 = _cfg_rd8((r0 + 0x10bu));
    r0 = (sp) + (0xe8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x2au;
    r0 = 0x19u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r10 = (sp) + (0xe8u);
    r1 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    }
    r3 = 0x0u;
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r1) + (r6);
    r1 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x28u));
    r1 = (0x212df0u) + (0x298u);
    r0 = (sp) + (0xe8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x2cu;
    r0 = 0x19u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    }
    r3 = 0x1u;
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r1) + (r6);
    r1 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00212ee0; }
    r10 = (r4) + (0x600u);
    r9 = 0x24u;
    r0 = _cfg_rd16s((r10 + 0xb4u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { r9 = 0x26u; }
    r0 = (r4) + (0x68u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = (r4) + (0x68u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r1 = 0xa6u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = r9;
    r1 = 0x19u;
    r3 = (r8) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r10 + 0xb6u));
    r9 = 0x25u;
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { r9 = 0x27u; }
    r0 = (r4) + (0xf4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r10 = r0;
    r0 = (r4) + (0xf4u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = (r6) + (r0);
    r0 = 0xa6u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = (r8) + (r10);
    r2 = r9;
    r1 = 0x19u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_00212ee0:;
    s[0] = s[18];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    r10 = 0x0u;
    r0 = __h18_call_002523c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213920; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00213920; case 1u: goto L_00213920; case 2u: goto L_00213920; case 3u: goto L_00213920; case 4u: goto L_00212f60; case 5u: goto L_00213920; case 6u: goto L_00212fe0; case 7u: goto L_00213920; case 8u: goto L_0021308c; case 9u: goto L_00213920; case 10u: goto L_00213224; case 11u: goto L_00213920; case 12u: goto L_00213920; case 13u: goto L_0021308c; case 14u: goto L_00213920; case 15u: goto L_00213920; case 16u: goto L_00213920; case 17u: goto L_00213920; case 18u: goto L_00213920; case 19u: goto L_002132d8; default: break; } }
    goto L_00213920;
L_00212f60:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_00212fc8; }
L_00212f78:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00212fbc; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00212fbc; }
    r2 = 0x0u;
    r3 = 0x79u;
    r1 = r2;
    r0 = r5;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_00251504(r0, r1, r2, r3);
L_00212fbc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00212f78; }
L_00212fc8:;
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0xdcu);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002131f0;
L_00212fe0:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (Z) { goto L_00212ffc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_00213050; }
L_00212ffc:;
    r5 = 0x0u;
L_00213000:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213044; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00213044; }
    r2 = 0x0u;
    r3 = 0x79u;
    r1 = r2;
    r0 = r5;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_00251504(r0, r1, r2, r3);
L_00213044:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00213000; }
L_00213050:;
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r5) + ((r0 << 2u));
    _cfg_wr32(sp, r1);
    r3 = 0xabu;
    r2 = 0x0u;
    r1 = r10;
    r0 = (r0) + (0x4u);
    goto L_0021321c;
L_0021308c:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { r9 = 0x0u; }
    if (Z) { r6 = r9; }
    if (!Z) { goto L_00213160; }
L_002130a4:;
    r8 = (r4) + ((r6 << 2u));
    r0 = _cfg_rd32((r8 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002130ec; }
    r0 = _cfg_rd32((r8 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002130ec; }
    r2 = 0x0u;
    r3 = 0x79u;
    r1 = r2;
    r0 = r6;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_00251504(r0, r1, r2, r3);
    r9 = 0x1u;
L_002130ec:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002130a4; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00213160; }
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r6 = r7;
    if (N == V) { goto L_00213160; }
L_0021310c:;
    r8 = (r4) + ((r6 << 2u));
    r0 = _cfg_rd32((r8 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213154; }
    r0 = _cfg_rd32((r8 + 0x6d8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00213154; }
    r0 = (r6) - (r7);
    r2 = 0x0u;
    r0 = (r0) + (0x4u);
    r3 = 0x79u;
    r1 = r2;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_00251504(r0, r1, r2, r3);
L_00213154:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (N != V) { goto L_0021310c; }
L_00213160:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_002131c8; }
L_00213178:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002131bc; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002131bc; }
    r2 = 0x0u;
    r3 = 0x79u;
    r1 = r2;
    r0 = r5;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_00251504(r0, r1, r2, r3);
L_002131bc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00213178; }
L_002131c8:;
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x208u);
    r5 = r0;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 2u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00213208; }
L_002131f0:;
    r1 = 0x1u;
    r2 = 0x0u;
    _cfg_wr32(sp, r1);
    r3 = 0xabu;
    r1 = r2;
    goto L_0021321c;
L_00213208:;
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r3 = 0xabu;
    r2 = 0x0u;
    r1 = r10;
L_0021321c:;
    r0 = __h18_call_00251504(r0, r1, r2, r3);
    goto L_00213920;
L_00213224:;
    r5 = 0x0u;
    r8 = 0x1u;
L_0021322c:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213270; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213270; }
    r2 = 0x0u;
    r3 = 0xabu;
    r1 = r2;
    r0 = r5;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_00251504(r0, r1, r2, r3);
L_00213270:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0021322c; }
    r5 = 0x0u;
L_00213280:;
    r0 = (r5) + (r7);
    r6 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002132c8; }
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002132c8; }
    r3 = 0xabu;
    r2 = 0x0u;
    r1 = r10;
    r0 = (r5) + (0x4u);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_00251504(r0, r1, r2, r3);
L_002132c8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V);
    if (N != V) { goto L_00213280; }
    goto L_00213920;
L_002132d8:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { r9 = 0x0u; }
    if (Z) { r6 = r9; }
    if (!Z) { goto L_00213a70; }
L_002132f0:;
    r8 = (r4) + ((r6 << 2u));
    r0 = _cfg_rd32((r8 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213338; }
    r0 = _cfg_rd32((r8 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00213338; }
    r2 = 0x0u;
    r3 = 0x79u;
    r1 = r2;
    r0 = r6;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_00251504(r0, r1, r2, r3);
    r9 = 0x1u;
L_00213338:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002132f0; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00213920; }
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r6 = r7;
    if (N == V) { goto L_00213920; }
L_00213358:;
    r8 = (r4) + ((r6 << 2u));
    r0 = _cfg_rd32((r8 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002133a0; }
    r0 = _cfg_rd32((r8 + 0x6d8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002133a0; }
    r0 = (r6) - (r7);
    r2 = 0x0u;
    r0 = (r0) + (0x4u);
    r3 = 0x79u;
    r1 = r2;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_00251504(r0, r1, r2, r3);
L_002133a0:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (N != V) { goto L_00213358; }
    goto L_00213920;
L_002133b0:;
    r0 = r6;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r8 = r0;
    r0 = r6;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = r0;
L_002133c8:;
    r0 = (r4) + ((r5 << 2u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r2 = r7;
    r1 = r8;
    r0 = __h18_call_0025165c(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00212590; }
    r5 = 0x0u;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8((r0 + 0x10bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00213484; }
L_00213404:;
    r0 = (r4) + ((r5 << 3u));
    r0 = (r0) + (0x700u);
    s[16] = s[17];
    r0 = _cfg_rd16((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_asr32(r5, 31u);
    if (Z) { s[16] = s[18]; }
    r0 = (r5) + ((r0 >> 30u));
    r0 = (r0) & ~(0x3u);
    r0 = (r5) - (r0);
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r0) + ((r0 << 2u));
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x298u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r6) + (0x298u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + ((r5 << 2u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r2 = r7;
    r1 = r8;
    r0 = __h18_call_0025165c(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8((r0 + 0x10bu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00213404; }
L_00213484:;
    r0 = _cfg_rd32((r4 + 0x6c8u));
    r0 = __h18_call_002523c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213920; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00213920; case 1u: goto L_00213920; case 2u: goto L_00213920; case 3u: goto L_00213920; case 4u: goto L_002134f8; case 5u: goto L_00213920; case 6u: goto L_00213584; case 7u: goto L_00213920; case 8u: goto L_00213634; case 9u: goto L_00213920; case 10u: goto L_002137a8; case 11u: goto L_00213920; case 12u: goto L_00213920; case 13u: goto L_00213634; case 14u: goto L_00213920; case 15u: goto L_00213920; case 16u: goto L_00213920; case 17u: goto L_00213920; case 18u: goto L_00213920; case 19u: goto L_00213858; default: break; } }
    goto L_00213920;
L_002134f8:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_00213560; }
L_00213510:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213554; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00213554; }
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    r0 = r5;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002513bc(r0, r1, r2, r3);
L_00213554:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00213510; }
L_00213560:;
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0xdcu);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    goto L_0021362c;
L_00213584:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (Z) { goto L_002135a0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_002135f4; }
L_002135a0:;
    r5 = 0x0u;
L_002135a4:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002135e8; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002135e8; }
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    r0 = r5;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002513bc(r0, r1, r2, r3);
L_002135e8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002135a4; }
L_002135f4:;
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x1a4u);
    r5 = r0;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r6) + ((r0 << 2u));
    _cfg_wr32(sp, r1);
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    r0 = (r0) + (0x4u);
L_0021362c:;
    r0 = __h18_call_002513bc(r0, r1, r2, r3);
    goto L_00213920;
L_00213634:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { r9 = 0x0u; }
    if (Z) { r5 = r9; }
    if (!Z) { goto L_002136fc; }
L_0021364c:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213694; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00213694; }
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    r0 = r5;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002513bc(r0, r1, r2, r3);
    r9 = 0x1u;
L_00213694:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0021364c; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_002136fc; }
L_002136ac:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002136f0; }
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002136f0; }
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    r0 = (r5) + (0x4u);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002513bc(r0, r1, r2, r3);
L_002136f0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_002136ac; }
L_002136fc:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_00213764; }
L_00213714:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213758; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00213758; }
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    r0 = r5;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002513bc(r0, r1, r2, r3);
L_00213758:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00213714; }
L_00213764:;
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x26cu);
    r5 = r0;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r0 = (r6) + ((r0 << 2u));
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    r0 = __h18_call_002513bc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00213920;
L_002137a8:;
    r5 = 0x0u;
    r9 = 0x1u;
L_002137b0:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002137f4; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002137f4; }
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    r0 = r5;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002513bc(r0, r1, r2, r3);
L_002137f4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002137b0; }
    r5 = 0x0u;
L_00213804:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213848; }
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213848; }
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    r0 = (r5) + (0x4u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002513bc(r0, r1, r2, r3);
L_00213848:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00213804; }
    goto L_00213920;
L_00213858:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { r9 = 0x0u; }
    if (Z) { r5 = r9; }
    if (!Z) { goto L_00213a70; }
L_00213870:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002138b8; }
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002138b8; }
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    r0 = r5;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002513bc(r0, r1, r2, r3);
    r9 = 0x1u;
L_002138b8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00213870; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_00213920; }
L_002138d0:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00213914; }
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00213914; }
    r3 = 0x79u;
    r2 = r7;
    r1 = r8;
    r0 = (r5) + (0x4u);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002513bc(r0, r1, r2, r3);
L_00213914:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_002138d0; }
L_00213920:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!Z) { goto L_00213a70; }
    r0 = _cfg_rd32((r4 + 0x18u));
    s[17] = 0x0u;
    s[1] = 0x3d99999au;
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N == V) { goto L_00213950; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    goto L_00213978;
L_00213950:;
    s[16] = 0x3f19999au;
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00213978; }
    r0 = (r0) - (0x20u);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) - (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_vcmp_f(s[16], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[16] = s[17]; }
L_00213978:;
    r6 = 0x44ea00u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[1] = 0x437f0000u;
    s[0] = s[17];
    s[3] = 0x43700000u;
    s[1] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[1]));
    s[4] = s[0];
    s[2] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = s[0];
    r0 = s[2];
    s[2] = 0x43a00000u;
    r3 = r0;
    r2 = r3;
    r1 = r2;
    r0 = __h18_call_002c0b1c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00213a70; }
    r5 = _cfg_rd32(r6);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00213a10; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r11);
L_00213a10:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x154u);
    r0 = __h18_call_0029a504(r0, r1, r2, r3);
    r0 = (r4) + (0x5e0u);
    /* nop/hint */
    r0 = __h18_call_0029a504(r0, r1, r2, r3);
    r4 = _cfg_rd32(r6);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_00213a70; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_00213a70:;
    r5 = 0x44ea00u;
    r0 = _cfg_rd32(r5);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = (r0) - (0x1u);
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32(r4, r0);
    r0 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd8((r4 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00213ab8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_00213ab8:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    sp = (sp) + (0x114u);
    r0 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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

void Ui_QuestCenterListRender(QuestCenterWork* work, void* draw_ctx) {
    (void)__h18_lift_0021243c(static_cast<u32>(reinterpret_cast<uintptr_t>(work)), static_cast<u32>(reinterpret_cast<uintptr_t>(draw_ctx)), 0u, 0u);
}
#if 0
// Original partial readable draft retained for reconstruction; not compiled.
void Ui_QuestCenterListRender(QuestCenterWork* work, void* draw_ctx) {
    (void)draw_ctx;
    if (work == nullptr) {
        return;
    }

    // Hunter Association Quest Board:
    // Renders challenge quest notices, delivery objectives, demon subjugation targets,
    // and Macca/Item reward summaries on the lower touch display.
}
#endif

} // namespace smt4::ui
