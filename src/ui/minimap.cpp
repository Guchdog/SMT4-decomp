#include "ui/minimap.h"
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

extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_00269e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00269e54"); // 0x00269e54
extern "C" u32 __h18_call_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd258"); // 0x002bd258
extern "C" u32 __h18_call_00289044(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00289044"); // 0x00289044
extern "C" u32 __h18_call_002beae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002beae4"); // 0x002beae4
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_00262664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262664"); // 0x00262664
extern "C" u32 __h18_call_002bd3ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd3ec"); // 0x002bd3ec
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_00288b10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00288b10"); // 0x00288b10
extern "C" u32 __h18_call_002b7118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7118"); // 0x002b7118
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_00289010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00289010"); // 0x00289010
extern "C" u32 __h18_call_002be4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be4dc"); // 0x002be4dc
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002b0788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b0788"); // 0x002b0788
extern "C" u32 __h18_call_002941b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002941b4"); // 0x002941b4
extern "C" u32 __h18_call_0028f2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028f2ec"); // 0x0028f2ec
extern "C" u32 __h18_call_0026e910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026e910"); // 0x0026e910
extern "C" u32 __h18_call_002b2808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b2808"); // 0x002b2808
extern "C" u32 __h18_call_0029a504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a504"); // 0x0029a504
extern "C" u32 __h18_call_00288aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00288aac"); // 0x00288aac
extern "C" u32 __h18_call_002889f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002889f8"); // 0x002889f8
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_0028de4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028de4c"); // 0x0028de4c
extern "C" u32 __h18_call_002b6e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e10"); // 0x002b6e10
extern "C" u32 __h18_call_002b6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6d94"); // 0x002b6d94
extern "C" u32 __h18_call_002b6c80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b6c80"); // 0x002b6c80
extern "C" u32 __h18_call_002bd13c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd13c"); // 0x002bd13c
extern "C" u32 __h18_call_002b6a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b6a98"); // 0x002b6a98
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_00257890(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00257890"); // 0x00257890

namespace smt4::ui {

// DECOMP_FUNC(0x0025f8f0, 11004)
// Exact ARM-state image for the ledger-bounded body, including its inline literal pools.
// The former high-level sketch is retained below as an explicitly partial draft.

// Lifted from 0x0025f8f0 (11004 B) via tools/h18_autolift_cfg.py (H18 v98-batch16).
// DECOMP_FUNC(0x0025f8f0, 11004)
extern "C" u32 __h18_lift_0025f8f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_MiniMapRender");
extern "C" u32 __h18_lift_0025f8f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[360];
    _cfg_zero_sp(sp_buf, 360u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 360));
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0xe4u);
    r11 = r0;
    r0 = (r0) + (0x3000u);
    _cfg_wr32((sp + 0x8cu), r0);
    r0 = _cfg_rd8((r0 + 0x84u));
    s[17] = 0x3f800000u;
    s[18] = 0x3e124925u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((sp + 0x104u), r0); }
    r0 = (r3 << 3u);
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    _cfg_wr32((sp + 0x48u), r0);
    if (!Z && (N == V)) { r0 = 0x28u; }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x48u), r0); }
    r0 = 0x3884u;
    s[19] = 0x3e000000u;
    s[20] = 0x3f666666u;
    r1 = (r0) + (0x4u);
    r0 = _cfg_rd32((r0 + r11));
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd32((r1 + r11));
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = 0x0u;
    r5 = r0;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = (r11) + (0x3800u);
    _cfg_wr32((sp + 0x9cu), r0);
    r0 = (r11) + (0x800u);
    r0 = (r0) + (0x1f8u);
    _cfg_wr32((sp + 0x90u), r0);
    r0 = (r11) + (0x1000u);
    r0 = (r0) + (0x2b8u);
    _cfg_wr32((sp + 0xa0u), r0);
    r0 = _cfg_rd32((sp + 0x48u));
    r0 = (r0) + ((r0 >> 31u));
    _cfg_wr32((sp + 0xc8u), r0);
L_0025f994:;
    s[16] = s[17];
    r0 = _cfg_rd32((sp + 0x104u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025f9b4; }
    r0 = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { s[16] = 0x3f000000u; }
L_0025f9b4:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = (r5) + (0x36u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r11) + ((r0 << 2u));
    r7 = (r0) + (0x400u);
    r7 = (r7) + (0x33cu);
    _cfg_wr32((sp + 0x94u), r0);
    r0 = r7;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x8u));
    r6 = (r0) + (r1);
    r0 = r7;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r7 = (r0) + (r1);
    r0 = _cfg_rd32((sp + 0xa0u));
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r6 = (r6) + (r0);
    r0 = _cfg_rd32((sp + 0xa0u));
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r4 = (r11) + (r5);
    r1 = (r4) + (0x5900u);
    _cfg_wr32((sp + 0xccu), r1);
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd8((r1 + 0x25u));
    r0 = (r0) + (r7);
    r8 = (r6) + (r2);
    r2 = _cfg_rd32((sp + 0x3cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r6 = (r0) + (r2);
    if (Z) { goto L_0025fba0; }
    r1 = (r5) + (0x46u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = (r11) + ((r5 << 2u));
    r0 = (r0) + (0x5800u);
    r0 = (r0) + (0x12cu);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    if (N == V) { goto L_0025faa0; }
    s[0] = r2;
    r0 = _cfg_rd32((r9 + 0xcu));
    r1 = 0x4925u;
    s[1] = s[18];
    s[16] = s[17];
    r0 = _cfg_rd16((r0 + 0x2u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r0))) * (static_cast<s32>(static_cast<s16>(r1))));
    r1 = _cfg_asr32(r0, 17u);
    r0 = (r1) - (_cfg_asr32(r0, 31u));
    s[16] = _cfg_u32(_cfg_f32(s[16]) - (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    r6 = r6 + (r0 * r2);
    goto L_0025fb24;
L_0025faa0:;
    (void)_cfg_sub_f(r2, 0x16u, N, Z, C, V);
    if (N == V) { goto L_0025fabc; }
    r0 = _cfg_rd32((r9 + 0xcu));
    s[16] = 0x0u;
    r0 = _cfg_rd16s((r0 + 0x2u));
    r6 = (r6) + (r0);
    goto L_0025fb24;
L_0025fabc:;
    (void)_cfg_sub_f(r2, 0x1eu, N, Z, C, V);
    if (N == V) { goto L_0025fb24; }
    r0 = _cfg_rd32((sp + 0xccu));
    r3 = (0x16u) - (r2);
    r0 = _cfg_rd8((r0 + 0x4au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r9 + 0xcu));
    r0 = _cfg_rd16s((r0 + 0x2u));
    r1 = _cfg_asr32(r0, 31u);
    r1 = (r0) + ((r1 >> 29u));
    r1 = _cfg_asr32(r1, 3u);
    r0 = r0 + (r1 * r3);
    if (Z) { goto L_0025fb0c; }
    r6 = (r6) + (r0);
    r0 = (r2) - (0x16u);
    s[1] = r0;
    s[0] = s[19];
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[16] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    goto L_0025fb24;
L_0025fb0c:;
    r6 = (r6) - (r0);
    r0 = (r2) - (0x16u);
    s[0] = r0;
    s[1] = s[19];
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
L_0025fb24:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x3u;
    r0 = _cfg_rd32(r0);
    r7 = (r0) + (0x1000u);
    r7 = (r7) + (0x30cu);
    r0 = _cfg_rd32(r7);
    r1 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0025fb74; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_0025fb74:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r9 + 0xcu));
    r12 = _cfg_rd16s((r9 + 0x8u));
    r1 = _cfg_rd16s((r9 + 0xau));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = _cfg_rd32((sp + 0x48u));
    r3 = (r3) - (r0);
    r0 = r12;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
L_0025fba0:;
    r10 = (r4) + (0x3800u);
    r0 = _cfg_rd8((r10 + 0xd1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x100u));
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0025ff04; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025fdd8; }
    r1 = 0x3au;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = 0x44ea00u;
    r7 = r0;
    r2 = 0x3u;
    r0 = _cfg_rd32(r9);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0025fc18; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0025fc18:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((r7 + 0xcu));
    r12 = _cfg_rd32((sp + 0x48u));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = _cfg_rd16s((r2 + 0x2u));
    r2 = _cfg_rd16s(r2);
    r1 = (r1) + (r6);
    r0 = (r0) - (r12);
    r12 = (r3) + (r8);
    r3 = r0;
    r0 = r12;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r4 = _cfg_rd32(r9);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r2 = r0;
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (Z) { goto L_0025fca4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0025fca4:;
    r0 = 0x6u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = 0x3au;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    goto L_0025fcf8;
L_0025fcf8:;
    r4 = _cfg_rd32(r9);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0025fd38; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0025fd38:;
    r1 = 0x45u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = _cfg_rd16s((r0 + 0xau));
    r12 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = 0xbu;
    r1 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd16s(r0);
    r1 = (r1) + ((r1 >> 31u));
    r0 = (r0) + ((r0 >> 31u));
    r1 = (r6) + (_cfg_asr32(r1, 1u));
    r3 = (r3) + (r1);
    r1 = _cfg_rd32((sp + 0xc8u));
    r0 = (r8) + (_cfg_asr32(r0, 1u));
    r1 = (r3) - (_cfg_asr32(r1, 1u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd16s((r12 + 0x8u));
    r2 = 0x1bu;
    r3 = (r1) + (r0);
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32(r9);
    r0 = 0x0u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r1 = _cfg_rd32(r4);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00261500; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
    goto L_00261500;
L_0025fdd8:;
    r7 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r7);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r2 = r0;
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (Z) { goto L_0025fe30; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0025fe30:;
    r0 = 0x6u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = 0x0u;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = _cfg_rd32(r7);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r2 = r0;
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (Z) { goto L_0025fea4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0025fea4:;
    r1 = 0x35u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16((r0 + 0x6u));
    r1 = _cfg_rd16s((r0 + 0xau));
    r3 = r0;
    r2 = (r2) & ~(0x8000u);
    r0 = 0xbu;
    r2 = (r6) + ((r2 >> 1u));
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16((r3 + 0x4u));
    r1 = _cfg_rd16s((r3 + 0x8u));
    r2 = 0x1bu;
    r0 = (r0) & ~(0x8000u);
    r0 = (r8) + ((r0 >> 1u));
    r3 = (r1) + (r0);
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00261500;
L_0025ff04:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026026c; }
    r1 = 0x3au;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32((sp + 0xccu));
    r0 = _cfg_rd8((r0 + 0x25u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025ffa8; }
    r0 = 0x44ea00u;
    r2 = 0x3u;
    r0 = _cfg_rd32(r0);
    r7 = (r0) + (0x1000u);
    r7 = (r7) + (0x30cu);
    r0 = _cfg_rd32(r7);
    r0 = (r7) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r2);
    r0 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0025ff74; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_0025ff74:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r9 + 0xcu));
    r3 = _cfg_rd16s((r9 + 0x8u));
    r1 = _cfg_rd16s((r9 + 0xau));
    r2 = _cfg_rd16s(r0);
    r12 = (r3) + (r8);
    r0 = _cfg_rd16s((r0 + 0x2u));
    r3 = _cfg_rd32((sp + 0x48u));
    r1 = (r1) + (r6);
    r3 = (r0) - (r3);
    r0 = r12;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
L_0025ffa8:;
    r9 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r7 = _cfg_rd32(r9);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x2acu);
    r1 = _cfg_rd32(r7);
    r2 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0025fff8; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_0025fff8:;
    r0 = 0x6u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = 0x3au;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r7 = _cfg_rd32(r9);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x2acu);
    r1 = _cfg_rd32(r7);
    r2 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00260064; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_00260064:;
    r0 = _cfg_rd8((r10 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026017c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026015c; }
    r0 = _cfg_rd32((sp + 0x94u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x1f8u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026013c; }
    r1 = 0x45u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32((sp + 0x94u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x28u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r10 + 0xau));
    r0 = _cfg_rd32((r10 + 0xcu));
    r2 = 0x1fu;
    r3 = (r1) + (r6);
    r1 = _cfg_rd16s((r0 + 0x2u));
    r12 = _cfg_rd16s(r0);
    r0 = (r1) + ((r1 >> 31u));
    r1 = (r12) + ((r12 >> 31u));
    r0 = (r7) + (_cfg_asr32(r0, 1u));
    r0 = (r0) + (r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd16s((r10 + 0x8u));
    r10 = _cfg_rd32((sp + 0x14u));
    r2 = 0x1bu;
    r0 = (r0) + (r8);
    r1 = (r10) + (_cfg_asr32(r1, 1u));
    r3 = (r0) + (r1);
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_0026013c:;
    r0 = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002601a8;
L_0026015c:;
    r0 = _cfg_rd32((sp + 0x90u));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00260184;
L_0026017c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002601a8; }
L_00260184:;
    r0 = _cfg_rd32((sp + 0x9cu));
    r0 = _cfg_rd8((r0 + 0xd1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002601a8; }
    r0 = _cfg_rd32((sp + 0x90u));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_002601a8:;
    r7 = 0xbu;
    r3 = r8;
    r2 = 0x3bu;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x3cu;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x3du;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x48u));
    r3 = r8;
    r2 = 0x3eu;
    r0 = (r6) - (r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xccu));
    r0 = _cfg_rd8((r0 + 0x25u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002604c4; }
    r0 = _cfg_rd32(r9);
    r2 = 0x0u;
    r7 = (r0) + (0x1000u);
    r7 = (r7) + (0x30cu);
    r0 = _cfg_rd32(r7);
    r0 = (r7) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r2);
    r0 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002604c4; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
    goto L_002604c4;
L_0026026c:;
    r9 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r7 = _cfg_rd32(r9);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x2acu);
    r1 = _cfg_rd32(r7);
    r2 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002602bc; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_002602bc:;
    r0 = 0x6u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = 0x0u;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r7 = _cfg_rd32(r9);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x2acu);
    r1 = _cfg_rd32(r7);
    r2 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00260328; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_00260328:;
    r0 = _cfg_rd8((r10 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00260414; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026042c; }
    r0 = _cfg_rd32((sp + 0x94u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x1f8u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00260400; }
    r1 = 0x35u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32((sp + 0x94u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x28u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0xcu));
    r2 = _cfg_rd16s((r9 + 0xau));
    r1 = 0x1fu;
    r3 = _cfg_rd16s((r0 + 0x2u));
    r12 = _cfg_rd16s(r0);
    r2 = (r2) + (r6);
    r0 = (r3) + ((r3 >> 31u));
    r0 = (r7) + (_cfg_asr32(r0, 1u));
    r0 = (r0) + (r2);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r9 + 0x8u));
    r9 = _cfg_rd32((sp + 0xcu));
    r1 = (r12) + ((r12 >> 31u));
    r0 = (r0) + (r8);
    r1 = (r9) + (_cfg_asr32(r1, 1u));
    r3 = (r0) + (r1);
    r2 = 0x1bu;
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00260400:;
    r0 = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00260414:;
    r0 = _cfg_rd8((r10 + 0xd1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00260460; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026044c; }
    goto L_00260460;
L_0026042c:;
    r0 = _cfg_rd32((sp + 0x90u));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00260414;
L_0026044c:;
    r0 = _cfg_rd32((sp + 0x90u));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00260460:;
    r7 = 0xbu;
    r3 = r8;
    r2 = 0x1u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x2u;
    r3 = r8;
    r1 = 0x15u;
    r0 = r2;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x3u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x4u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_002604c4:;
    r7 = 0xeu;
    r3 = r8;
    r2 = 0x6u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x7u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x8u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x9u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x37bcu;
    r1 = (r11) + ((r5 << 1u));
    r10 = 0x0u;
    r9 = (r1) + (0x3800u);
    r0 = _cfg_rd8((r0 + r4));
    r7 = r10;
    _cfg_wr32((sp + 0xd0u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00260594; }
    r0 = (r11) + ((r5 << 2u));
    r1 = (r0) + (0x3400u);
    r0 = (r0) + (0x3400u);
    r4 = (r4) + (0x3800u);
    r1 = (r1) + (0x3c8u);
    r0 = (r0) + (0x3dcu);
    r4 = (r4) + (0x4u);
    r1 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd8(r4);
    r10 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r7 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00260594; }
    r0 = (0x0u) - (r10);
    r1 = (0x0u) - (r7);
    r10 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r7 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
L_00260594:;
    r2 = _cfg_rd16s((r9 + 0xeau));
    r1 = (0x2605a0u) + (0x3c8u);
    r0 = (sp) + (0xc0u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0xd4u), r0);
    if (Z) { goto L_002606c0; }
    r1 = _cfg_rd16s((r9 + 0xf4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00260630; }
    r0 = (r5) + ((r5 << 7u));
    r2 = 0x3946u;
    r0 = (r0) + ((r5 << 8u));
    r0 = (r11) + ((r0 << 2u));
    r2 = _cfg_rd16((r2 + r0));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00260710; }
    r4 = (r0) + (0x3900u);
    r0 = _cfg_rd16((r4 + 0x2au));
    _cfg_wr16((r9 + 0xd6u), r0);
    r0 = _cfg_rd16((r4 + 0x2cu));
    _cfg_wr16((r9 + 0xe0u), r0);
L_002605f0:;
    r0 = r4;
    r0 = __h18_call_00269e54(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd16s((r4 + 0x10u));
    _cfg_wr32((sp + 0x80u), r0);
    r0 = _cfg_rd16((r4 + 0x46u));
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x26061cu) + (0x354u);
    r0 = (sp) + (0x50u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x46u));
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = __h18_call_00289044(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xd4u), r0);
L_00260630:;
    r4 = (r11) + ((r5 << 2u));
    r0 = (r4) + (0x3000u);
    _cfg_wr32((sp + 0x84u), r4);
    r0 = (r0) + (0x460u);
    r1 = _cfg_rd32((sp + 0x34u));
    r2 = _cfg_rd32(r0);
    r4 = (r4) + (0x3000u);
    r4 = (r4) + (0x7f0u);
    _cfg_wr32((sp + 0x88u), r2);
    _cfg_wr32((sp + 0x4cu), r1);
    lr = _cfg_rd16s((r9 + 0xd6u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = 0x15u;
    _cfg_wr32((sp + 0x40u), lr);
    lr = _cfg_rd32(r4);
    r1 = 0x0u;
    r12 = 0xbu;
    _cfg_wr32((sp + 0x18u), r6);
    _cfg_wr32((sp + 0x14u), r8);
    if (Z) { goto L_00260764; }
    if (Z || (N != V)) { goto L_00260724; }
    { u32 _a = (sp + 0x1cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    lr = (sp) + (0x8u);
    r3 = 0xcu;
    r1 = 0xdu;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = 0xau;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = _cfg_rd32((sp + 0x4cu));
    r2 = _cfg_rd32((sp + 0x88u));
    r3 = 0x0u;
    r0 = __h18_call_002beae4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00260798;
L_002606c0:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_00262664(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd16s((r4 + 0x1eu));
    _cfg_wr32((sp + 0x80u), r0);
    r0 = __h18_call_002bd3ec(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2606f4u) + (0x27cu);
    r0 = (sp) + (0x50u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x34u));
    r1 = (~(0x0u));
    r0 = __h18_call_00289044(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xd4u), r0);
    /* nop/hint */
    goto L_00260630;
L_00260710:;
    r0 = r1;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    goto L_002605f0;
L_00260724:;
    { u32 _a = (sp + 0x1cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xdu;
    r3 = 0xau;
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = (sp) + (0xcu);
    r1 = 0xcu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = 0x0u;
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = _cfg_rd32((sp + 0x4cu));
    r2 = _cfg_rd32((sp + 0x88u));
    r0 = __h18_call_002beae4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00260798;
L_00260764:;
    { u32 _a = (sp + 0x1cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xdu;
    r3 = 0xau;
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = (sp) + (0xcu);
    r1 = 0xcu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = lr;
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = _cfg_rd32((sp + 0x4cu));
    r2 = r10;
    r0 = __h18_call_002beae4(r0, r1, r2, r3);
L_00260798:;
    r1 = _cfg_rd32((sp + 0x84u));
    r0 = (r1) + (0x3000u);
    r1 = _cfg_rd32((sp + 0x80u));
    r0 = (r0) + (0x470u);
    _cfg_wr32((sp + 0x20u), r1);
    r2 = _cfg_rd32(r0);
    r0 = 0x15u;
    _cfg_wr32((sp + 0x40u), r2);
    lr = _cfg_rd16s((r9 + 0xe0u));
    r4 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00260810; }
    s[0] = r6;
    _cfg_wr32((sp + 0x10u), r8);
    r1 = 0x0u;
    r2 = 0xfu;
    r12 = 0x10u;
    _cfg_wr32((sp + 0x14u), s[0]);
    r3 = 0xeu;
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0xcu), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = r1;
    r1 = _cfg_rd32((sp + 0x20u));
    r2 = _cfg_rd32((sp + 0x40u));
    r0 = lr;
    r0 = __h18_call_00288b10(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00260850;
L_00260810:;
    s[0] = r8;
    s[1] = r6;
    r2 = 0xfu;
    r1 = 0x0u;
    r12 = 0x10u;
    _cfg_wr32((sp + 0x10u), s[0]);
    _cfg_wr32((sp + 0x14u), s[1]);
    _cfg_wr32((sp + 0xcu), r2);
    r3 = 0xeu;
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = r4;
    r1 = _cfg_rd32((sp + 0x20u));
    r2 = r7;
    r0 = lr;
    r0 = __h18_call_00288b10(r0, r1, r2, r3);
L_00260850:;
    r0 = _cfg_rd16((r9 + 0xd6u));
    r1 = _cfg_rd16((r9 + 0xe0u));
    r0 = (r0) + (r10);
    r1 = (r1) + (r7);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32((sp + 0x34u));
    r7 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = (0x260874u) + (0xf4u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z && (N == V)) { r4 = r0; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    r2 = r4;
    r0 = (sp) + (0x78u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = (0x260898u) + (0xd0u);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!Z && (N == V)) { r7 = r0; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N != V) { r7 = 0x0u; }
    r2 = r7;
    r0 = (sp) + (0xb8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x1cu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0x1u;
    r0 = (sp) + (0x50u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0xcu));
    r2 = _cfg_rd16s((r7 + 0xau));
    s[4] = s[16];
    s[2] = s[20];
    r1 = _cfg_rd16s(r1);
    s[3] = 0x0u;
    r1 = (r1) - (r0);
    r1 = (r1) + ((r1 >> 31u));
    r3 = _cfg_asr32(r1, 1u);
    r1 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r8) + (r3);
    r0 = (r0) + (r1);
    r1 = (r2) + (r6);
    s[0] = r0;
    s[1] = r1;
    r2 = (sp) + (0x50u);
    r1 = (~(0x0u));
    r0 = 0x1u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x34u));
    r0 = r4;
    r0 = __h18_call_00289010(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xdc0f14ffu; }
    if (Z) { goto L_00260a08; }
L_00260938:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_0026093c:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = 0x20u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = r0;
    r4 = 0x4u;
    r7 = 0x10u;
    r0 = (sp) + (0x78u);
    goto L_0026097c;
L_0026097c:;
    _cfg_wr32((sp + 0x8u), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = _cfg_rd16s((r2 + 0xau));
    r0 = _cfg_rd16s((r2 + 0x8u));
    r3 = 0x1u;
    r2 = (r1) + (r6);
    r1 = (r0) + (r8);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r1 = 0x24u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0xb8u);
    _cfg_wr32((sp + 0x8u), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd16s((r1 + 0xau));
    r1 = _cfg_rd16s((r1 + 0x8u));
    r3 = 0x1u;
    r2 = (r0) + (r6);
    r1 = (r1) + (r8);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x100u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00260a1c; }
    r1 = 0x43u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x10u), r0);
    /* nop/hint */
    goto L_00260a2c;
L_00260a08:;
    r0 = _cfg_rd32((sp + 0xd4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x6ef0ffffu; }
    if (!Z) { goto L_00260938; }
    goto L_0026093c;
L_00260a1c:;
    r1 = 0x33u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x10u), r0);
L_00260a2c:;
    r0 = _cfg_rd32((sp + 0xccu));
    r0 = _cfg_rd8((r0 + 0x25u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00260b60; }
    r1 = (r5) + (0x46u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16s((r1 + 0xau));
    r2 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = (r1) + (r2);
    r0 = _cfg_rd16s((r0 + 0xau));
    r2 = (r0) + (r6);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_00260be0; }
    r3 = _cfg_rd32((sp + 0x10u));
    r10 = 0x44ea00u;
    r3 = _cfg_rd32((r3 + 0xcu));
    r4 = _cfg_rd16s((r3 + 0x2u));
    r3 = (r6) + (r4);
    r0 = (r0) + (r3);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r0 = _cfg_rd32(r10);
    if (!Z && (N == V)) { r4 = (r1) - (r2); }
    r2 = 0x0u;
    r7 = (r0) + (0x1000u);
    r7 = (r7) + (0x30cu);
    r0 = _cfg_rd32(r7);
    r1 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00260ad4; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_00260ad4:;
    r0 = _cfg_rd32(r10);
    r2 = 0x3u;
    r7 = (r0) + (0x1000u);
    r7 = (r7) + (0x30cu);
    r0 = _cfg_rd32(r7);
    r0 = (r7) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r2);
    r0 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00260b18; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_00260b18:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = _cfg_rd32((sp + 0x10u));
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r1 + 0x8u));
    r3 = (r4) - (r3);
    r0 = (r0) + (r6);
    r12 = (r1) + (r8);
    r1 = r0;
    r2 = _cfg_rd16s(r2);
    r0 = r12;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00260be0;
L_00260b60:;
    r0 = 0x44ea00u;
    r2 = 0x3u;
    r0 = _cfg_rd32(r0);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00260ba8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00260ba8:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) + (r6);
    r12 = (r3) + (r8);
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = _cfg_rd16s(r0);
    r0 = _cfg_rd16s((r0 + 0x2u));
    r3 = (r0) - (r3);
    r0 = r12;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
L_00260be0:;
    r0 = _cfg_rd32((sp + 0x84u));
    r0 = (r0) + (0x3800u);
    r0 = (r0) + (0x5cu);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00260c54; }
    r2 = _cfg_rd32((sp + 0x84u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r0 = (0xfu) - (r1);
    r4 = (r2) + (0x3800u);
    s[3] = r0;
    s[0] = _cfg_rd32((r4 + 0x70u));
    s[1] = 0x3fc90fdbu;
    s[2] = 0x3d888889u;
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x4222f983u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[0]));
    s[1] = 0x41000000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x70u), s[0]);
    goto L_00260c60;
L_00260c54:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r0);
L_00260c60:;
    r0 = _cfg_rd32((sp + 0x84u));
    r4 = 0x1u;
    r7 = 0x0u;
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x11cu);
    r10 = r4;
    _cfg_wr32((sp + 0x14u), r0);
L_00260c7c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_00260ce0; }
    r1 = _cfg_rd16s((r9 + 0xf4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00260ca0; }
    r0 = r1;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x44u));
L_00260ca0:;
    _cfg_logic_f((r0) & ((((r4 & 0xFFu) >= 32u) ? 0u : (r10 << (r4 & 31u)))), N, Z);
    if (Z) { goto L_00260cf4; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { r0 = (r7) + (0x1u); }
    if (!Z) { r7 = ((r0) & 0xFFFFu); }
    if (!Z) { goto L_00260cf4; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r0 = __h18_call_002b0788(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00260d00;
L_00260ce0:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    /* nop/hint */
    goto L_00260ca0;
L_00260cf4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_00260c7c; }
L_00260d00:;
    r1 = 0x44u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = r0;
    if (Z) { goto L_00260da0; }
    r4 = _cfg_rd32((sp + 0x84u));
    r4 = (r4) + (0x3400u);
    r4 = (r4) + (0xcu);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00260d7c; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r1 = 0x1u;
    r0 = __h18_call_002941b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00260d7c; }
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r10);
    r1 = _cfg_rd32((sp + 0xcu));
    r12 = (r6) + (r0);
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = _cfg_rd32(r4);
    r2 = _cfg_rd16s((r7 + 0xau));
    r1 = (r1) + (r8);
    r1 = (r1) + (r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r2 = (r2) + (r12);
    r3 = 0x15u;
L_00260d78:;
    r0 = __h18_call_0028f2ec(r0, r1, r2, r3);
L_00260d7c:;
    r0 = _cfg_rd32((sp + 0xd0u));
    r0 = (r0) + (0x5900u);
    _cfg_wr32((sp + 0x30u), r0);
    r0 = _cfg_rd16((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002612bc; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_00260dd0; }
    goto L_00261048;
L_00260da0:;
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r10);
    r1 = _cfg_rd32((sp + 0xcu));
    r3 = (r6) + (r0);
    r2 = _cfg_rd16s((r7 + 0xau));
    r0 = _cfg_rd16s((r7 + 0x8u));
    r1 = (r1) + (r8);
    r2 = (r2) + (r3);
    r1 = (r1) + (r0);
    r3 = 0x15u;
    r0 = (~(0x0u));
    goto L_00260d78;
L_00260dd0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_00261028; }
    r1 = _cfg_rd16s((r9 + 0xf4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00260df4; }
    r0 = r1;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x44u));
L_00260df4:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_0026103c; }
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r4 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00260e54; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00260e54:;
    r0 = 0x435e00u;
    r4 = 0x0u;
    r1 = _cfg_rd8((r0 + 0x1u));
    r12 = _cfg_rd8(r0);
    _cfg_wr32((sp + 0x18u), r1);
    r0 = _cfg_rd8((r0 + 0x2u));
    s[1] = r12;
    s[2] = r1;
    _cfg_wr32((sp + 0x14u), r0);
    r0 = 0x435e00u;
    s[5] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x14u));
    s[4] = _cfg_u32(static_cast<float>(s[2]));
    _cfg_wr32(sp, r4);
    s[3] = r0;
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[2]));
    s[1] = static_cast<u32>(_cfg_f32(s[3]));
    s[2] = static_cast<u32>(_cfg_f32(s[4]));
    r1 = s[1];
    r0 = s[0];
    r7 = (r1) & (0xffu);
    r0 = (r0) & (0xffu);
    r2 = s[2];
    r1 = (r2) & (0xffu);
    r2 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0x20u), r1);
    r1 = 0x435e00u;
    r3 = _cfg_rd16((r2 + 0x5au));
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = r12;
    r0 = __h18_call_0026e910(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32(sp, r4);
    r1 = _cfg_rd32((sp + 0x18u));
    r3 = _cfg_rd16((r0 + 0x5au));
    r0 = 0x435e00u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = r7;
    r0 = __h18_call_0026e910(r0, r1, r2, r3);
    r7 = (r0) & (0xffu);
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32(sp, r4);
    r1 = _cfg_rd32((sp + 0x14u));
    r3 = _cfg_rd16((r0 + 0x5au));
    r0 = 0x435e00u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((sp + 0x20u));
    r0 = __h18_call_0026e910(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = (r0) & (0xffu);
    r2 = (r1 << 24u);
    r1 = 0x435e00u;
    r2 = (r2) | ((r7 << 16u));
    r0 = (r2) | ((r0 << 8u));
    r1 = _cfg_rd8((r1 + 0x3u));
    r0 = (r0) | (r1);
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r1 = 0x43u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r3 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = (r6) + (r0);
    r0 = 0x1fu;
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd16s((r3 + 0x8u));
    r0 = (r0) + (r8);
    r2 = 0x7d0u;
    r3 = (r1) + (r0);
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    goto L_00260fd4;
L_00260fd4:;
    r7 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x2acu);
    r1 = _cfg_rd32(r7);
    r2 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00261014; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r7 + 0x18u), r4);
L_00261014:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00261048;
L_00261028:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    /* nop/hint */
    goto L_00260df4;
L_0026103c:;
    r1 = _cfg_rd32((sp + 0x30u));
    r0 = 0x0u;
    _cfg_wr16((r1 + 0x50u), r0);
L_00261048:;
    r0 = _cfg_rd32((sp + 0x94u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x3d0u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x100u));
    r1 = 0x1au;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = (r8) + (r0);
    if (Z) { goto L_002610a4; }
    r2 = 0x1c8u;
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002610b4;
L_002610a4:;
    r2 = 0x1c7u;
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_002610b4:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00261104; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00261104:;
    r0 = _cfg_rd32((sp + 0x100u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00261128; }
    r1 = 0x1cau;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x10u), r0);
    /* nop/hint */
    goto L_00261138;
L_00261128:;
    r1 = 0x1c9u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x10u), r0);
L_00261138:;
    r1 = _cfg_rd16((r0 + 0xau));
    r3 = _cfg_rd16((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x30u));
    r2 = _cfg_rd32((sp + 0x30u));
    r12 = _cfg_rd16((r0 + 0xa6u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd16((r2 + 0xb0u));
    r4 = (r6) + (r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (r1) + (r2);
    r2 = (r3) + (r12);
    r7 = (r8) + (r0);
    r0 = _cfg_rd32((sp + 0x94u));
    r1 = (r1) + (r4);
    r3 = (r2) + (r7);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r0 = (r0) + (0x1600u);
    _cfg_wr32((sp + 0x14u), r4);
    r0 = __h18_call_002b2808(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x94u));
    r0 = (r1) + (0x1600u);
    r0 = __h18_call_0029a504(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x94u));
    r1 = (r1) + (0x1800u);
    r1 = _cfg_rd8((r1 + 0xb5u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002612bc; }
    r1 = 0x44ea00u;
    r2 = 0x0u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r1);
    r1 = 0x1u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r2 = r0;
    r1 = _cfg_rd32(r4);
    r3 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r0);
    r3 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r2, N, Z, C, V); }
    if (Z) { goto L_00261200; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r1);
L_00261200:;
    r0 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd32((sp + 0x94u));
    r1 = _cfg_rd16((r0 + 0xau));
    r2 = (r2) + (0x1000u);
    r0 = _cfg_rd16((r0 + 0x8u));
    r2 = (r2) + (0x830u);
    _cfg_wr32(sp, r2);
    r4 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r7);
    r1 = (r1) + (r4);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002b2808(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x84u));
    r0 = (r0) + (0x5800u);
    s[0] = _cfg_rd32((r0 + 0x164u));
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x30u), s[0]);
    r0 = _cfg_rd32(sp);
    /* nop/hint */
    r0 = __h18_call_0029a504(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    /* nop/hint */
    r0 = __h18_call_0029a504(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r4 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r2 = r0;
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (Z) { goto L_002612bc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_002612bc:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x100u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00261344; }
    r0 = _cfg_rd32((sp + 0x48u));
    r1 = 0x1fu;
    r3 = r8;
    r0 = (r6) - (r0);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0x3fu;
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x42u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = r0;
    r2 = (sp) + (0xc0u);
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd16s((r3 + 0xau));
    r2 = _cfg_rd32((sp + 0x48u));
    r1 = _cfg_rd16s((r3 + 0x8u));
    r0 = (r0) + (r6);
    r2 = (r0) - (r2);
    r1 = (r1) + (r8);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002613a0;
L_00261344:;
    r0 = 0x1fu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = 0x5u;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x26u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = r0;
    r1 = 0x24u;
    r0 = 0x2u;
    r2 = (sp) + (0xc0u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd16s((r3 + 0xau));
    r1 = _cfg_rd16s((r3 + 0x8u));
    r3 = 0x1u;
    r2 = (r0) + (r6);
    r1 = (r1) + (r8);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_002613a0:;
    r7 = 0x0u;
    r4 = 0x1u;
L_002613a8:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_002613e8; }
    r1 = _cfg_rd16s((r9 + 0xf4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002613cc; }
    r0 = r1;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x44u));
L_002613cc:;
    r1 = 0x1u;
    _cfg_logic_f((r0) & ((((r4 & 0xFFu) >= 32u) ? 0u : (r1 << (r4 & 31u)))), N, Z);
    if (Z) { goto L_002614a8; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    r10 = 0x1u;
    if (Z) { goto L_002613fc; }
    goto L_00261444;
L_002613e8:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    /* nop/hint */
    goto L_002613cc;
L_002613fc:;
    r0 = _cfg_rd32((sp + 0xccu));
    r0 = _cfg_rd8((r0 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x27u;
    r1 = (r0) + ((r7 << 1u));
    if (Z) { r10 = 0x0u; }
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x8u));
    r2 = _cfg_rd32((sp + 0x30u));
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r1 = (r1) + (r8);
    _cfg_wr16((r2 + 0x92u), r1);
    r0 = _cfg_rd16((r0 + 0xau));
    r1 = _cfg_rd32((sp + 0x30u));
    r0 = (r0) + (r6);
    _cfg_wr16((r1 + 0x9cu), r0);
    if (Z) { goto L_00261498; }
L_00261444:;
    r0 = 0x28u;
    r1 = (r0) + ((r7 << 1u));
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = 0x24u;
    r1 = (r1) + (r6);
    r0 = (r0) + (r8);
    r0 = __h18_call_00288aac(r0, r1, r2, r3);
    r0 = 0x27u;
    r1 = (r0) + ((r7 << 1u));
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0x24u;
    r2 = (r1) + (r6);
    r1 = (r0) + (r8);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r0 = __h18_call_002889f8(r0, r1, r2, r3);
L_00261498:;
    r0 = (r7) + (0x1u);
    r7 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r7, 0x6u, N, Z, C, V);
    if (C) { goto L_002614b4; }
L_002614a8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_002613a8; }
L_002614b4:;
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002614f8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_002614f8:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
L_00261500:;
    r0 = _cfg_rd32((sp + 0xccu));
    r0 = _cfg_rd8((r0 + 0x25u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00261768; }
    r0 = (r11) + ((r5 << 2u));
    r0 = (r0) + (0x5800u);
    r0 = (r0) + (0x12cu);
    r0 = _cfg_rd32(r0);
    r0 = (r0) - (0x1du);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (C) { goto L_00261768; }
    s[0] = r0;
    s[1] = 0x3daaaaabu;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = (r5) + (0x52u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = 0x44ea00u;
    r4 = r0;
    r2 = 0x0u;
    r1 = 0x1u;
    r6 = _cfg_rd32(r8);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x2acu);
    r1 = _cfg_rd32(r6);
    r1 = (r6) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_002615a4; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
L_002615a4:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r7 = 0x2eu;
    r2 = 0x4fu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd32((sp + 0x48u));
    r2 = 0x4eu;
    r0 = (r0) - (r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32(r8);
    r0 = 0x3u;
    r6 = (r1) + (0x1000u);
    r6 = (r6) + (0x30cu);
    r1 = _cfg_rd32(r6);
    r1 = (r6) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00261628; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
L_00261628:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    r3 = _cfg_rd32((sp + 0x48u));
    r12 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd16s(r0);
    r3 = (r2) - (r3);
    r2 = r0;
    r0 = r12;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r6 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x2acu);
    r1 = _cfg_rd32(r6);
    r1 = (r6) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_002616a4; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
L_002616a4:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x50u;
    r1 = 0x15u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x51u;
    r1 = 0x15u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32(r8);
    r0 = 0x0u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0026171c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0026171c:;
    r4 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00261768; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00261768:;
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0025f994; }
    r0 = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    r0 = (r11) + (0x1000u);
    r0 = (r0) + (0x344u);
    _cfg_wr32((sp + 0x3cu), r0);
    if (Z) { goto L_002617ac; }
    r0 = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x3cu)); }
    if (!Z) { goto L_002617ec; }
L_002617ac:;
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = 0x33u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r0;
    r2 = (r1) + (0xd3u);
    r1 = 0xeu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_002617ec:;
    /* nop/hint */
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00261ed0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_00261ed0; }
    r0 = 0x386cu;
    r0 = _cfg_rd32((r0 + r11));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r6 = 0x0u; }
    if (Z || (N != V)) { r4 = r6; }
    if (Z || (N != V)) { goto L_00261894; }
    r1 = _cfg_rd32((sp + 0x9cu));
    s[0] = 0x3f000000u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r0 = (0xfu) - (r0);
    s[1] = _cfg_rd32((r1 + 0x80u));
    s[3] = 0x3fc90fdbu;
    s[2] = 0x3d888889u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = r0;
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = s[0];
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = 0x4222f983u;
    r6 = r4;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[0]));
    s[1] = 0x41000000u;
    r0 = _cfg_rd32((sp + 0x9cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x80u), s[0]);
L_00261894:;
    s[16] = s[17];
    r0 = _cfg_rd32((sp + 0x104u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002618b4; }
    r0 = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { s[16] = 0x3f000000u; }
L_002618b4:;
    r0 = _cfg_rd32((sp + 0x130u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[16] = 0x3f000000u; }
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002618fc;
L_002618fc:;
    r0 = _cfg_rd32((sp + 0x100u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00261920; }
    r1 = 0x71u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    goto L_00261930;
L_00261920:;
    r1 = 0x70u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
L_00261930:;
    r0 = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r0 + 0x40u));
    r0 = __h18_call_0028de4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026198c; }
    r0 = __h18_call_002b6e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026198c; }
    r0 = (r11) + (0x800u);
    r0 = (r0) + (0x16cu);
    r8 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r6);
    r6 = (r0) + (r1);
    r0 = r8;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = (r0) + (r4);
    r4 = (r0) + (r1);
    goto L_002619bc;
L_0026198c:;
    r0 = (r11) + (0x400u);
    r0 = (r0) + (0x3c8u);
    r8 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r6);
    r6 = (r0) + (r1);
    r0 = r8;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = (r0) + (r4);
    r4 = (r0) + (r1);
L_002619bc:;
    r0 = _cfg_rd32((sp + 0xa0u));
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = (r0) + (r6);
    r0 = _cfg_rd32((sp + 0xa0u));
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = 0x44ea00u;
    r8 = (r0) + (r4);
    r2 = 0x0u;
    r1 = 0x1u;
    r4 = _cfg_rd32(r6);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00261a24; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00261a24:;
    r0 = _cfg_rd32((sp + 0x48u));
    r9 = 0x38u;
    r3 = r7;
    r4 = (r8) - (r0);
    r2 = 0x5eu;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (Z) { goto L_00261a68; }
    r0 = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (!Z) { goto L_00261aa0; }
L_00261a68:;
    r0 = _cfg_rd32((sp + 0x3cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x5eu;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00261aa0:;
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r6 = _cfg_rd32(r0);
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
    if (Z) { goto L_00261af0; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
L_00261af0:;
    r6 = 0x3du;
    r3 = r7;
    r2 = 0x5fu;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x60u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x61u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x62u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x63u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r6 = 0x42u;
    r3 = r7;
    r2 = 0x64u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x65u;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x9cu));
    r0 = 0x37c0u;
    r9 = _cfg_rd16s((r5 + 0xeu));
    r0 = _cfg_rd8((r0 + r11));
    r10 = _cfg_rd16s((r1 + 0xdeu));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00261bf0; }
    r0 = 0x380du;
    r0 = _cfg_rd8((r0 + r11));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00261bdc; }
    r0 = 0x37d8u;
    r0 = _cfg_rd32((r0 + r11));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
L_00261bdc:;
    r0 = 0x3808u;
    r0 = _cfg_rd8((r0 + r11));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (0x0u) - (r2); }
    if (Z) { r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0))); }
L_00261bf0:;
    r0 = (sp) + (0x1cu);
    _cfg_wr32((sp + 0x18u), r4);
    r6 = 0x0u;
    r1 = 0x47u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r12 = 0x69u;
    r4 = 0x66u;
    r0 = 0x15u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = (sp) + (0xcu);
    r3 = 0x67u;
    r1 = 0x68u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r7);
    }
    r1 = r9;
    r0 = _cfg_rd32((sp + 0x9cu));
    r3 = _cfg_rd32(r0);
    r0 = r10;
    r0 = __h18_call_002beae4(r0, r1, r2, r3);
    r1 = 0x6fu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002b6e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r5 + 0x44u));
    r0 = (r0) & (0x2u);
    if (Z) { goto L_00261cec; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00261c7c; }
    r0 = 0x1u;
    r0 = __h18_call_002b0788(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_00261c7c:;
    r0 = (r5) + (0x600u);
    r1 = _cfg_rd16((r0 + 0x6u));
    r0 = _cfg_rd16s((r0 + 0x4u));
    r0 = __h18_call_002b6d94(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16((r0 + 0x5au));
    r3 = (r1) + (r8);
    r1 = (r2) + (r7);
    r2 = _cfg_rd32((sp + 0x48u));
    r2 = (r3) - (r2);
    r3 = 0x42u;
    r0 = __h18_call_002b6c80(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = (r0) + (0x600u);
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = __h18_call_002bd13c(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x50u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00261d54;
L_00261cec:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00261d08; }
    r0 = 0x1u;
    r0 = __h18_call_002b0788(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_00261d08:;
    _cfg_wr32(sp, r6);
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r5 + 0x46u));
    r2 = (r1) + (r8);
    r1 = _cfg_rd32((sp + 0x48u));
    r2 = (r2) - (r1);
    r1 = (r3) + (r7);
    r3 = 0x42u;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x46u));
    /* nop/hint */
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x50u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_00261d54:;
    r1 = 0x6eu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[18] = 0x0u;
    r2 = (r1) + (r8);
    r1 = _cfg_rd32((sp + 0x48u));
    r0 = (r0) + (r7);
    s[0] = r0;
    r1 = (r2) - (r1);
    s[1] = r1;
    s[4] = s[16];
    s[3] = s[18];
    r2 = (sp) + (0x50u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = 0xffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = 0x2u;
    s[2] = 0x3f390000u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b6e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00261ec8; }
    r0 = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (Z) { goto L_00261de0; }
    r0 = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (!Z) { goto L_00261ec8; }
L_00261de0:;
    r0 = _cfg_rd32((sp + 0x8cu));
    r9 = 0x5bu;
    r0 = _cfg_rd8((r0 + 0x81u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002620e4; }
    r0 = s[16];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N != V) { goto L_00261e14; }
    r0 = (r11) + (0xacu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00261e14:;
    r5 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r5);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00261e60; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00261e60:;
    r3 = 0x0u;
    r2 = 0xcu;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r4 = _cfg_rd32(r5);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00261ec0; }
L_00261eb4:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00261ec0:;
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00261ec8:;
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00261ed0:;
    r12 = 0x4012d0u;
    r5 = (sp) + (0xa4u);
    r7 = 0x44ea00u;
    r4 = 0x0u;
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    r10 = 0x1u;
    r9 = r4;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
L_00261ef0:;
    r0 = (r11) + (r4);
    r0 = (r0) + (0x3800u);
    r0 = _cfg_rd8((r0 + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002620b0; }
    r0 = (sp) + (0xa4u);
    r1 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r5 = _cfg_rd32(r7);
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
    if (Z) { goto L_00261f60; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_00261f60:;
    r0 = (r11) + ((r4 << 2u));
    r1 = (r0) + (0x3800u);
    r0 = (r0) + (0x3800u);
    r1 = (r1) + (0xa4u);
    r0 = (r0) + (0xb8u);
    r1 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00257890(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r5 = _cfg_rd32(r7);
    r0 = 0x3u;
    r8 = 0x7d0u;
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x30cu);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    r1 = _cfg_rd32(r5);
    if (Z) { r8 = (r8) | (_cfg_asr32(r8, 10u)); }
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00261fd4; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_00261fd4:;
    _cfg_wr32(sp, r10);
    r0 = _cfg_rd32((sp + 0x100u));
    r2 = _cfg_rd32((r6 + 0xcu));
    r1 = _cfg_rd16s((r6 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((sp + 0x48u)); }
    r3 = _cfg_rd16s((r2 + 0x2u));
    r0 = _cfg_rd16s((r6 + 0x8u));
    r2 = _cfg_rd16s(r2);
    if (!Z) { r3 = (r3) - (r12); }
    if (Z) { r3 = (r3) - (0x28u); }
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = 0xe7u;
    r2 = r8;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r5 = _cfg_rd32(r7);
    r0 = 0x0u;
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r1 = _cfg_rd32(r5);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00262060; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_00262060:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r5 = _cfg_rd32(r7);
    r2 = 0x0u;
    r1 = 0x7u;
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
    if (Z) { goto L_002620b0; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_002620b0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_00261ef0; }
    sp = (sp) + (0xe4u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    sp = (sp) + (0x10u);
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
L_002620e4:;
    r0 = _cfg_rd32((sp + 0x3cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
    _cfg_vcmp_f(s[16], s[18], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00261ec8; }
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    /* nop/hint */
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r8 = 0x44ea00u;
    r7 = r0;
    r2 = 0x0u;
    r1 = 0x1u;
    r4 = _cfg_rd32(r8);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00262160; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00262160:;
    r4 = 0x51u;
    r3 = r7;
    r2 = 0x1b4u;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x1b4u;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002621e4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002621e4:;
    r1 = 0x1b9u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32(r8);
    r5 = r0;
    r0 = 0x3u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00262230; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00262230:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r5 + 0xcu));
    r12 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r12) + (r7);
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r1 = 0x1bau;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = (r0) + (0x600u);
    r5 = _cfg_rd16((r0 + 0x6u));
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = (r0) + (0x600u);
    r1 = r5;
    r0 = _cfg_rd16s((r0 + 0x4u));
    r0 = __h18_call_002b6d94(r0, r1, r2, r3);
    _cfg_wr32(sp, r6);
    r3 = _cfg_rd16((r0 + 0x5au));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r2 = _cfg_rd16s((r4 + 0xau));
    r0 = (r3) + (0x1u);
    r1 = (r1) + (r7);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r3 = 0x54u;
    r0 = __h18_call_0028f2ec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r6);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002622e8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002622e8:;
    r0 = 0x56u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r7;
    r2 = 0xau;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = s[16];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N != V) { goto L_00262328; }
    r0 = (r11) + (0xacu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00262328:;
    r4 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00262370; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00262370:;
    r3 = 0x0u;
    r2 = 0xcu;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0xbu;
    r1 = 0x15u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r4 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00261ec0; }
    goto L_00261eb4;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

void Ui_MiniMapRender(UiMiniMapWork* work, void* draw_ctx) {
    (void)__h18_lift_0025f8f0(static_cast<u32>(reinterpret_cast<uintptr_t>(work)), static_cast<u32>(reinterpret_cast<uintptr_t>(draw_ctx)), 0u, 0u);
}

#if 0
// Partial semantic draft only; not compiled or evidence of behavioral equivalence.
void Ui_MiniMapRender_Draft(UiMiniMapWork* work, void* draw_ctx) {
    (void)draw_ctx;
    if (work == nullptr) {
        return;
    }

    // Touchscreen MiniMap Radar & 2D Projection Pipeline:
    // 1. Projects Flynn's 3D world position onto the 2D touchscreen raster plane (320x240 LCD).
    // 2. Applies compass rotation angle around center coordinate (160, 120).
    // 3. Renders dungeon floor discovery geometry, discovered pathways, and walls.
    // 4. Overlays interactive POI markers:
    //    - Demon Domains (red vortex blips)
    //    - Relic Discovery spots (yellow markers)
    //    - Terminal & Save spots (blue emblems)
    //    - Quest NPCs and exit doorways
}
#endif

} // namespace smt4::ui
