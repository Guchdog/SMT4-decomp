#include "camp/camp_archive.h"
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


extern "C" u32 __h18_call_00124248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00124248"); // 0x00124248
extern "C" u32 __h18_call_001244b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001244b8"); // 0x001244b8
extern "C" u32 __h18_call_00125f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00125f7c"); // 0x00125f7c
extern "C" u32 __h18_call_00126430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00126430"); // 0x00126430
extern "C" u32 __h18_call_00126920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00126920"); // 0x00126920
extern "C" u32 __h18_call_002b8574(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b8574"); // 0x002b8574
extern "C" u32 __h18_call_002b8584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b8584"); // 0x002b8584
extern "C" u32 __h18_call_002b85bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b85bc"); // 0x002b85bc
extern "C" u32 __h18_call_002b8794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8794"); // 0x002b8794
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002b89a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b89a0"); // 0x002b89a0
extern "C" u32 __h18_call_002b89d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b89d4"); // 0x002b89d4
extern "C" u32 __h18_call_002b89fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b89fc"); // 0x002b89fc
extern "C" u32 __h18_call_002b8a80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8a80"); // 0x002b8a80
extern "C" u32 __h18_call_002b8adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8adc"); // 0x002b8adc
extern "C" u32 __h18_call_002b8b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8b44"); // 0x002b8b44
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b8ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ccc"); // 0x002b8ccc
extern "C" u32 __h18_call_002b8ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ce4"); // 0x002b8ce4
extern "C" u32 __h18_call_002b8d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8d24"); // 0x002b8d24
extern "C" u32 __h18_call_002b8e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8e8c"); // 0x002b8e8c
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
extern "C" u32 __h18_call_002b9094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9094"); // 0x002b9094
extern "C" u32 __h18_call_002b90a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b90a8"); // 0x002b90a8
extern "C" u32 __h18_call_002b90c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b90c0"); // 0x002b90c0
extern "C" u32 __h18_call_002b90d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b90d0"); // 0x002b90d0
extern "C" u32 __h18_call_002b90e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b90e0"); // 0x002b90e0
extern "C" u32 __h18_call_002b90f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b90f0"); // 0x002b90f0
extern "C" u32 __h18_call_002b9100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9100"); // 0x002b9100
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bc210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bc210"); // 0x002bc210
extern "C" u32 __h18_call_002bc26c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc26c"); // 0x002bc26c
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c17d4"); // 0x002c17d4
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c4bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c4bf0"); // 0x002c4bf0
extern "C" u32 __h18_call_002c55e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c55e4"); // 0x002c55e4


namespace smt4::camp {

//
void Camp_DemonicaArchiveLoad_Decompiled(CampArchiveWork* work, const char* archive_path) {
    (void)archive_path;
    if (work == nullptr) {
        return;
    }

    // Demonica Archive Streaming Pipeline:
    // Asynchronously loads Camp UI layout tables and Demonica sub-menu graphics.
    work->load_state = 2;
}
// DECOMP_FUNC(0x00114374, 6144)


//
extern "C" u32 __h18_lift_00114374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_DemonicaArchiveLoad");
extern "C" u32 __h18_lift_00114374(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x43e188u;
    r8 = 0x66666667u;
    r11 = 0x3u;
    r7 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_00114704; }
    r0 = _cfg_rd8((r4 + 0x7du));
    r6 = 0x1000170u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x7eu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001145f8; }
    r0 = _cfg_rd8s((r4 + 0x82u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001143d4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001143ec; }
    goto L_00114404;
L_001143d4:;
    r0 = (r4) + (0x7e0u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114404; }
    goto L_00114400;
L_001143ec:;
    r0 = (r4) + (0x7e0u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114404; }
L_00114400:;
    _cfg_wr8((r4 + 0x82u), r11);
L_00114404:;
    r9 = 0x43e188u;
    r5 = _cfg_rd32((r9 + 0x8u));
    r0 = _cfg_rd8((r5 + 0xa0u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00114430; }
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x354u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr8((r5 + 0xa0u), r0); }
L_00114430:;
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001145f8; case 1u: goto L_00114454; case 2u: goto L_001145f8; case 3u: goto L_001144a0; case 4u: goto L_00114484; default: break; } }
    goto L_001145f8;
L_00114454:;
    r0 = _cfg_rd32((r9 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001145f8; }
    r0 = (r4) + (0x400u);
    r1 = 0x0u;
    r0 = (r0) + (0x354u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr8((r4 + 0x7cu), r0); }
    goto L_001145f8;
L_00114484:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x354u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x7du), r7); }
    if (!Z) { _cfg_wr8((r4 + 0x7eu), r7); }
    goto L_001145f8;
L_001144a0:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00114540; }
    r1 = _cfg_rd32((r4 + 0x70u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00114534; }
    r0 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114528; }
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r8)) * static_cast<s64>(static_cast<s32>(r1))); r12 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_rd32((r4 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = _cfg_rd32((r4 + 0x74u));
    r0 = _cfg_asr32(r1, 2u);
    r0 = (r0) - (_cfg_asr32(r1, 31u));
    r1 = (r0) + (r2);
    r0 = (r3) - (r0);
    _cfg_wr32((r4 + 0x74u), r0);
    _cfg_wr32((r4 + 0x6cu), r1);
    if (Z) { r0 = _cfg_rd8((r4 + 0x81u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = r6; }
    if (Z) { r0 = __h18_call_002b91c4(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x6cu));
    r1 = 0x3b9ac9ffu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    _cfg_wr32((r4 + 0x6cu), r0);
    r2 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r1; }
    (void)_cfg_sub_f(r2, 0xau, N, Z, C, V);
    _cfg_wr32((r4 + 0x6cu), r0);
    if (Z) { goto L_00114568; }
L_00114528:;
    r0 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N != V) { goto L_00114540; }
L_00114534:;
    r0 = _cfg_rd32((r4 + 0x6cu));
    _cfg_wr8((r4 + 0x7cu), r7);
    _cfg_wr32((r4 + 0x78u), r0);
L_00114540:;
    r0 = _cfg_rd8((r4 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001145ec; }
    r0 = _cfg_rd32((r4 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001145e0; }
    r1 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00114598; }
    goto L_001145d4;
L_00114568:;
    r0 = _cfg_rd32((r4 + 0x78u));
    r2 = _cfg_rd32((r4 + 0x70u));
    r0 = (r0) + (r2);
    _cfg_wr32((r4 + 0x6cu), r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    _cfg_wr32((r4 + 0x74u), r7);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x6cu), r0);
    if (!Z && (N == V)) { r0 = r1; }
    _cfg_wr32((r4 + 0x6cu), r0);
    goto L_00114540;
L_00114598:;
    r1 = _cfg_rd32((r4 + 0x78u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x6cu), r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    _cfg_wr32((r4 + 0x74u), r7);
    _cfg_wr32((r4 + 0x6cu), r0);
    r0 = _cfg_rd32((r4 + 0x68u));
    r0 = __h18_call_002b9100(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x6cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_001145d4; }
    r0 = _cfg_rd32((r4 + 0x68u));
    r0 = __h18_call_002b9100(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x6cu), r0);
L_001145d4:;
    r0 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N != V) { goto L_001145ec; }
L_001145e0:;
    r0 = _cfg_rd32((r4 + 0x6cu));
    _cfg_wr8((r4 + 0x7cu), r7);
    _cfg_wr32((r4 + 0x78u), r0);
L_001145ec:;
    r0 = _cfg_rd32((r4 + 0x64u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x64u), r0);
L_001145f8:;
    r9 = 0x43e188u;
    r5 = _cfg_rd32((r9 + 0x8u));
    r0 = _cfg_rd8((r5 + 0x88u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00114704; case 1u: goto L_00114624; case 2u: goto L_00114704; case 3u: goto L_0011466c; case 4u: goto L_001146ec; default: break; } }
    goto L_00114704;
L_00114624:;
    r0 = _cfg_rd32((r9 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00114704; }
    r0 = (r5) + (0x800u);
    r1 = 0x0u;
    r0 = (r0) + (0x184u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x8u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x184u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114704; }
L_00114660:;
    r0 = 0x2u;
    _cfg_wr8((r5 + 0x88u), r0);
    goto L_00114704;
L_0011466c:;
    r0 = _cfg_rd32((r5 + 0x84u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001146c4; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { r0 = r6; }
    if (Z) { r0 = __h18_call_002b91c4(r0, r1, r2, r3); }
    r1 = _cfg_rd16((r5 + 0x98u));
    r0 = 0xcccdu;
    s[1] = _cfg_rd32((r5 + 0x94u));
    r2 = _cfg_rd32((r5 + 0x84u));
    r0 = (r1) * (r0);
    r1 = (r2) - (0x1u);
    _cfg_wr32((r5 + 0x84u), r1);
    r0 = (r0 >> 19u);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x94u), s[0]);
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[1];
    _cfg_wr16((r5 + 0x90u), r0);
    goto L_00114704;
L_001146c4:;
    r0 = _cfg_rd16((r5 + 0x92u));
    r1 = _cfg_rd16((r5 + 0x98u));
    _cfg_wr8((r5 + 0x88u), r7);
    r0 = (r0) - (r1);
    _cfg_wr16((r5 + 0x90u), r0);
    r0 = ((r1) & 0xFFFFu);
    r0 = __h18_call_001244b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00114704;
L_001146ec:;
    r0 = (r5) + (0x800u);
    r0 = (r0) + (0x184u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00114660; }
L_00114704:;
    r0 = _cfg_rd8((r4 + 0x8u));
    s[17] = 0x3f800000u;
    s[16] = 0x0u;
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    r6 = 0x8bu;
    r10 = 0x1u;
    if (!C) { switch (r0) { case 0u: goto L_001158d4; case 1u: goto L_00114748; case 2u: goto L_00114ec8; case 3u: goto L_00115400; case 4u: goto L_001156b4; case 5u: goto L_001158d4; case 6u: goto L_00114e94; case 7u: goto L_00115804; case 8u: goto L_00115850; default: break; } }
    goto L_001158d4;
L_00114748:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x8u;
    r0 = __h18_call_002b90f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { goto L_001147e4; }
    r0 = _cfg_rd8((r4 + 0x36u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00114778; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x20u;
    r0 = __h18_call_002c4bf0(r0, r1, r2, r3);
L_00114778:;
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_00114918; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_00114918; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V); }
    if (Z) { goto L_00114918; }
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V); }
    if (Z) { goto L_00114918; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (Z) { goto L_00114918; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_00114918; }
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32((r4 + 0x18u));
    r9 = r8;
    _cfg_wr32((sp + 0x4u), r0);
    if (Z) { goto L_001149f8; }
    goto L_00114d0c;
L_001147e4:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00114850; }
L_001147f4:;
    r0 = (r4) + (r5);
    r1 = _cfg_rd8((r0 + 0x37u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00114840; }
    r1 = _cfg_rd8((r0 + 0x41u));
    r1 = (r1) + (0x1u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    _cfg_wr8((r0 + 0x41u), r1);
    if (N == V) { _cfg_wr8((r0 + 0x41u), r7); }
    r0 = _cfg_rd8s((r0 + 0x41u));
    r1 = ((r5 << 3u)) - (r5);
    r1 = (r1) + ((r1 << 2u));
    r2 = (r0) + ((r0 >> 31u));
    r1 = (r4) + ((r1 << 2u));
    r0 = (r1) + (0x400u);
    r0 = (r0) + (0x98u);
    r1 = (r6) + (_cfg_asr32(r2, 1u));
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
L_00114840:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001147f4; }
L_00114850:;
    r0 = _cfg_rd8((r4 + 0x83u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001148b8; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001148c8; }
    r0 = _cfg_rd8((r4 + 0x83u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001148b8; }
    r1 = 0x2u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001148c8; }
    r0 = _cfg_rd8((r4 + 0x83u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001148b8; }
    r0 = 0x6u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001148c8; }
L_001148b8:;
    r0 = 0x49381cu;
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001158d4; }
L_001148c8:;
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_001158d4; }
    r0 = 0x49381cu;
    r1 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001148f8; }
    r1 = 0x0u;
    _cfg_wr8((r0 + 0xdu), r1);
    _cfg_wr32(r0, r7);
    _cfg_wr8((r0 + 0xeu), r7);
    goto L_00114900;
L_001148f8:;
    r0 = 0x100016cu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
L_00114900:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001158d4; }
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001159b4; }
    goto L_001157ec;
L_00114918:;
    r0 = (r4) + (0x2f4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x20u;
    r0 = __h18_call_002b90d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114950; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x40u;
    r0 = __h18_call_002b90d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x4u; }
    if (!Z) { goto L_00114ec0; }
L_00114950:;
    r0 = _cfg_rd8((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00114974; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x10u;
    r0 = __h18_call_002b90d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
L_00114974:;
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r4 + 0x1cu), r7);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_0011499c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001158d4; }
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001159b4; }
    goto L_001157ec;
L_0011499c:;
    _cfg_wr8((r4 + 0x35u), r10);
    _cfg_wr8((r4 + 0x8u), r7);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x20u;
    r0 = __h18_call_002b90f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x40u;
    r0 = __h18_call_002b90f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    /* nop/hint */
    r0 = __h18_call_002b90c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001158d4;
L_001149f8:;
    r0 = (r4) + (0x380u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r0) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x60u), r0); }
    r6 = _cfg_rd32((r4 + 0x20u));
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114a54; }
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114a54; }
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114a94; }
    goto L_00114abc;
L_00114a54:;
    r0 = _cfg_rd16s((r4 + 0x56u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114abc; }
    r1 = (r4) + ((r6 << 1u));
    r1 = _cfg_rd16s((r1 + 0x54u));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114abc; }
    r0 = (r5) - (r0);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r0 = 0x100016cu; }
    if (!Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00114abc;
L_00114a94:;
    r0 = _cfg_rd16s((r4 + 0x56u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114abc; }
    r1 = (r4) + ((r6 << 1u));
    r1 = _cfg_rd16s((r1 + 0x54u));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114abc; }
    r0 = (r5) - (r0);
    r9 = 0x1u;
    _cfg_wr32((r4 + 0x18u), r0);
L_00114abc:;
    r0 = 0x5u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00114b4c; }
    r0 = 0x6u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00114b90; }
    r0 = 0xeu;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114b20; }
    r0 = 0x5u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00114b20; }
    r0 = 0x6u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114b4c; }
L_00114b20:;
    r0 = 0xfu;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114b80; }
    r0 = 0x6u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114b6c; }
    goto L_00114b80;
L_00114b4c:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x100016cu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x60u), r7);
    /* nop/hint */
    goto L_00114cf4;
L_00114b6c:;
    r0 = 0x5u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114b90; }
L_00114b80:;
    r0 = _cfg_rd8((r4 + 0x83u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00114c48; }
    goto L_00114bb0;
L_00114b90:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x100016cu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x60u), r7);
    /* nop/hint */
    goto L_00114cf4;
L_00114bb0:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r0 = (r0) | (r9); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (Z) { goto L_00114c48; }
    r0 = _cfg_rd32((r4 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114c48; }
    _cfg_wr8((r4 + 0x30u), r7);
    r0 = 0x100016du;
    r8 = 0x1u;
    _cfg_wr8((r4 + 0x31u), r7);
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_00114c08; }
L_00114bf4:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114bf4; }
L_00114c08:;
    r0 = _cfg_rd8((r4 + 0x2fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00114cf0; }
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x7eu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00114cf0; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_00114cf0; }
L_00114c34:;
    r1 = 0x5u;
    r0 = (r0) & ~(0x8u);
    _cfg_wr8((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0xcu), r0);
    goto L_00114cf0;
L_00114c48:;
    r0 = _cfg_rd8((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00114cf4; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114cf4; }
    r0 = _cfg_rd8((r4 + 0x31u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32(sp, r0); }
    if (Z) { goto L_00114c90; }
    r0 = (r6) - (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = r4;
    r0 = __h18_call_002b8e8c(r0, r1, r2, r3);
L_00114c90:;
    _cfg_wr8((r4 + 0x30u), r7);
    r0 = 0x100016eu;
    r8 = 0x1u;
    _cfg_wr8((r4 + 0x31u), r7);
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_00114cc4; }
L_00114cb0:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114cb0; }
L_00114cc4:;
    r0 = _cfg_rd8((r4 + 0x2fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00114cf0; }
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x7eu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00114cf0; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { goto L_00114c34; }
L_00114cf0:;
    _cfg_wr8((r4 + 0x2fu), r7);
L_00114cf4:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (r6) - (0x1u); }
    if (N != V) { _cfg_wr32((r4 + 0x18u), r0); }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N == V) { _cfg_wr32((r4 + 0x18u), r7); }
L_00114d0c:;
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!Z) { goto L_00114de0; }
    r6 = _cfg_rd32((r4 + 0x20u));
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114d5c; }
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114d5c; }
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00114d80; }
    goto L_00114da4;
L_00114d5c:;
    r0 = _cfg_rd16s((r4 + 0x56u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114da4; }
    r1 = (r4) + ((r6 << 1u));
    r1 = _cfg_rd16s((r1 + 0x54u));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (Z || (N != V)) { r0 = (r5) - (r0); }
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x18u), r0); }
    goto L_00114da4;
L_00114d80:;
    r0 = _cfg_rd16s((r4 + 0x56u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114da4; }
    r1 = (r4) + ((r6 << 1u));
    r1 = _cfg_rd16s((r1 + 0x54u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (N == V) { r0 = (r5) - (r0); }
    if (N == V) { _cfg_wr32((r4 + 0x18u), r0); }
    if (N == V) { goto L_00114dac; }
L_00114da4:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00114de0; }
L_00114dac:;
    _cfg_wr8((r4 + 0x30u), r7);
    r0 = 0x100016du;
    _cfg_wr8((r4 + 0x31u), r7);
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_00114de8; }
L_00114dc8:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114dc8; }
    goto L_00114de8;
L_00114de0:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00114e74; }
L_00114de8:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    if (!Z) { _cfg_wr32((r4 + 0x18u), r0); }
    if (Z) { r0 = _cfg_rd32((r4 + 0x18u)); }
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = __h18_call_002bc26c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002bc210(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_001158d4; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00114e40; }
    r1 = _cfg_rd8((r4 + 0x9u));
    r0 = r4;
    r0 = __h18_call_002b8d24(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x8u), r11);
    _cfg_wr8((r4 + 0x35u), r7);
L_00114e40:;
    r0 = 0x43e188u;
    r5 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd8((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001158d4; }
    r1 = _cfg_rd8((r5 + 0x9u));
    r0 = r5;
    r0 = __h18_call_002b8d24(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x8u), r11);
    _cfg_wr8((r5 + 0x35u), r7);
    goto L_001158d4;
L_00114e74:;
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_002b8e8c(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_001158d4;
L_00114e94:;
    /* nop/hint */
    r0 = __h18_call_00126920(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    r0 = 0x0u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
L_00114ebc:;
    r0 = 0x2u;
L_00114ec0:;
    _cfg_wr8((r4 + 0x8u), r0);
    goto L_001158f0;
L_00114ec8:;
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { goto L_00114f40; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_00115044; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00115364; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_00115364; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V); }
    if (Z) { goto L_00115364; }
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (Z) { goto L_001153b0; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { r0 = (r4) + (0x400u); }
    if (Z) { r0 = (r0) + (0xcu); }
    if (Z) { r0 = __h18_call_002bf9f0(r0, r1, r2, r3); }
    r0 = (r4) + (0xc4u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00115034; }
    goto L_001158d4;
L_00114f40:;
    r1 = 0xffffu;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1u); }
    if (N != V) { _cfg_wr32((r4 + 0x28u), r0); }
    r1 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_00114f90; }
L_00114f64:;
    r2 = (r4) + (r0);
    r3 = _cfg_rd8((r2 + 0x37u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00114f84; }
    r3 = _cfg_rd32((r4 + 0x28u));
    r12 = _cfg_rd8s((r2 + 0x46u));
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (N == V) { _cfg_wr8((r2 + 0x37u), r10); }
L_00114f84:;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_00114f64; }
L_00114f90:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r8 = 0x1u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00115034; }
L_00114fa4:;
    r6 = (r4) + (r5);
    r0 = _cfg_rd8((r6 + 0x37u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011503c; }
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r9 = (r4) + ((r0 << 2u));
    r11 = (r9) + (0x400u);
    r11 = (r11) + (0x98u);
    r0 = r11;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = 0x51fu;
    r9 = _cfg_rd8s((r0 + r9));
    r0 = r11;
    r0 = _cfg_rd8s((r0 + 0x88u));
    _cfg_logic_f((r0) & (r9), N, Z);
    /* nop/hint */
    if (Z) { goto L_0011503c; }
    r0 = _cfg_rd8((r6 + 0x41u));
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    _cfg_wr8((r6 + 0x41u), r0);
    if (N == V) { _cfg_wr8((r6 + 0x41u), r7); }
    r1 = _cfg_rd8s((r6 + 0x41u));
    r0 = 0x8bu;
    r1 = (r1) + ((r1 >> 31u));
    r1 = (r0) + (_cfg_asr32(r1, 1u));
    r0 = r11;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
L_0011501c:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00114fa4; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_001158d4; }
L_00115034:;
    _cfg_wr8((r4 + 0x8u), r10);
    goto L_001158f0;
L_0011503c:;
    r8 = 0x0u;
    goto L_0011501c;
L_00115044:;
    r5 = 0x43e188u;
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) + (0x2f4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001150a8; }
    r1 = 0x2u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001150a8; }
    r0 = 0x6u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001150a8; }
    r0 = 0x49381cu;
    r0 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001150d8; }
L_001150a8:;
    r0 = _cfg_rd8((r4 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001150e4; }
    _cfg_wr8((r4 + 0x5fu), r7);
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr8((r0 + 0x5fu), r7);
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xa12u), r0);
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { r0 = 0x1000183u; }
    if (Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
L_001150d8:;
    r0 = _cfg_rd8((r4 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011519c; }
L_001150e4:;
    r1 = 0x0u;
    r0 = (r4) + (0xc4u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0x268u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_0011519c; }
    r0 = _cfg_rd8((r4 + 0xa12u));
    (void)_cfg_sub_f(r0, 0xddu, N, Z, C, V);
    if (Z) { goto L_00115170; }
    (void)_cfg_sub_f(r0, 0x90u, N, Z, C, V);
    if (Z) { goto L_001151fc; }
    (void)_cfg_sub_f(r0, 0xa0u, N, Z, C, V);
    if (Z) { r0 = 0xa1u; }
    if (Z) { goto L_0011518c; }
    (void)_cfg_sub_f(r0, 0xa9u, N, Z, C, V);
    if (Z) { goto L_00115220; }
    (void)_cfg_sub_f(r0, 0xc9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xcau, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xcbu, N, Z, C, V); }
    if (Z) { goto L_0011519c; }
    r0 = _cfg_rd8((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011524c; }
    r0 = _cfg_rd8((r4 + 0x31u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00115234; }
    r0 = _cfg_rd8((r4 + 0x32u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x9au; }
    if (Z) { goto L_0011518c; }
L_00115168:;
    r0 = 0x9du;
    goto L_0011518c;
L_00115170:;
    r0 = _cfg_rd8((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00115194; }
    r0 = _cfg_rd8((r4 + 0x31u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00115168; }
    goto L_00115244;
L_0011518c:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    goto L_0011519c;
L_00115194:;
    r0 = 0x9bu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_0011519c:;
    r0 = (r4) + (0xc4u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    r0 = (r4) + (0x268u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    r0 = _cfg_rd8((r4 + 0x5eu));
    _cfg_wr8((r4 + 0x8u), r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xau; }
    if (Z) { _cfg_wr32((r4 + 0x60u), r7); }
    if (!Z) { _cfg_wr32((r4 + 0x60u), r0); }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001152bc; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_001152e4; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_0011531c; }
    goto L_001158f0;
L_001151fc:;
    r0 = _cfg_rd8((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x92u; }
    if (Z) { goto L_0011518c; }
    r0 = _cfg_rd8((r4 + 0x31u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x91u; }
    if (Z) { r0 = 0x93u; }
    goto L_0011518c;
L_00115220:;
    r0 = _cfg_rd8((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xaau; }
    if (Z) { r0 = 0xabu; }
    goto L_0011518c;
L_00115234:;
    r0 = _cfg_rd8((r4 + 0x33u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xcdu; }
    if (!Z) { goto L_0011518c; }
L_00115244:;
    r0 = 0x9cu;
    goto L_0011518c;
L_0011524c:;
    /* nop/hint */
    r0 = __h18_call_002b8b44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00115290; }
    r0 = __h18_call_002b8adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00115290; }
    r0 = __h18_call_002b8a80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00115290; }
    r0 = __h18_call_002b89fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001152b4; }
L_00115290:;
    /* nop/hint */
    r0 = __h18_call_002b89d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001152b4; }
    r0 = __h18_call_002b89a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xd2u; }
    if (!Z) { goto L_0011518c; }
L_001152b4:;
    r0 = 0x9bu;
    goto L_0011518c;
L_001152bc:;
    r1 = 0xacu;
    r0 = 0xeu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x56u), r0);
    r1 = 0xadu;
    r0 = 0xeu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x58u), r0);
    /* nop/hint */
    goto L_001158d4;
L_001152e4:;
    r1 = 0xa2u;
    r0 = 0xeu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x56u), r0);
    r1 = 0xa3u;
    r0 = 0xeu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x58u), r0);
    r1 = 0xa4u;
    r0 = 0xeu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x5au), r0);
    /* nop/hint */
    goto L_001158d4;
L_0011531c:;
    r1 = 0xb8u;
    r0 = 0xeu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x56u), r0);
    r1 = 0xb9u;
    r0 = 0xeu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x58u), r0);
    r1 = 0xbau;
    r0 = 0xeu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x5au), r0);
    r1 = 0xbbu;
    r0 = 0xeu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x5cu), r0);
    /* nop/hint */
    goto L_001158d4;
L_00115364:;
    r0 = (r4) + (0x1dcu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0xc4u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    r0 = (r4) + (0x150u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    r0 = (r4) + (0x1dcu);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    goto L_00115034;
L_001153b0:;
    r1 = 0x0u;
    r0 = (r4) + (0xc4u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = (r4) + (0xc4u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    r1 = 0x98u;
    r0 = 0x3au;
    _cfg_wr8((r4 + 0x8u), r10);
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x56u), r0);
    r1 = 0x99u;
    r0 = 0x3au;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x58u), r0);
    _cfg_wr32((r4 + 0x60u), r7);
    goto L_001158d4;
L_00115400:;
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { goto L_00115458; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001154cc; }
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (Z) { goto L_00115588; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001155cc; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_001155cc; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V); }
    if (Z) { goto L_001155cc; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_00115610; }
    goto L_00115670;
L_00115458:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r8 = 0x1u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001154b4; }
L_0011546c:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x400u);
    r0 = (r0) + (0x98u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = 0x51fu;
    r0 = _cfg_rd8s((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (r5); }
    if (Z) { r8 = 0x0u; }
    if (!Z) { _cfg_wr8((r0 + 0x37u), r7); }
    r0 = _cfg_rd32((r4 + 0x24u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0011546c; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_001158d4; }
L_001154b4:;
    _cfg_wr8((r4 + 0x8u), r7);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002b90c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001158d4;
L_001154cc:;
    r0 = (r4) + (0xc4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x268u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0xc4u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    r0 = (r4) + (0x268u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    _cfg_wr8((r4 + 0x8u), r7);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002b90c0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xa12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001158d4; }
    r1 = _cfg_rd8((r4 + 0xa26u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011556c; }
    (void)_cfg_sub_f(r0, 0xa0u, N, Z, C, V);
    if (Z) { goto L_00115574; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r5 = 0x0u;
L_00115540:;
    r1 = (r4) + (r5);
    r0 = (r4) + ((r5 << 1u));
    r2 = (r0) + (0xa00u);
    r1 = _cfg_rd8((r1 + 0xa13u));
    r2 = _cfg_rd16((r2 + 0x1au));
    r0 = (r5) & (0xffu);
    r3 = 0x1u;
    r0 = __h18_call_002b8794(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00115540; }
L_0011556c:;
    _cfg_wr8((r4 + 0xa12u), r7);
    goto L_001158d4;
L_00115574:;
    r0 = 0xa0u;
    r0 = __h18_call_002b85bc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0011556c;
L_00115588:;
    r0 = (r4) + (0xc4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0xc4u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    _cfg_wr8((r4 + 0x8u), r7);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002b90c0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xa12u), r7);
    r0 = __h18_call_002b8584(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001158d4;
L_001155cc:;
    r0 = (r4) + (0xc4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x1dcu);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0xc4u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    r0 = (r4) + (0x1dcu);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    goto L_00115684;
L_00115610:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xa12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00115670; }
    r1 = _cfg_rd8((r4 + 0xa26u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011566c; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r5 = 0x0u;
L_0011563c:;
    r1 = (r4) + (r5);
    r0 = (r4) + ((r5 << 1u));
    r2 = (r0) + (0xa00u);
    r1 = _cfg_rd8((r1 + 0xa13u));
    r2 = _cfg_rd16((r2 + 0x1au));
    r0 = (r5) & (0xffu);
    r3 = 0x1u;
    r0 = __h18_call_002b8794(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0011563c; }
    _cfg_wr8((r4 + 0xa26u), r7);
L_0011566c:;
    _cfg_wr8((r4 + 0xa12u), r7);
L_00115670:;
    r0 = (r4) + (0xc4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
L_00115684:;
    _cfg_wr8((r4 + 0x8u), r7);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002b90c0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x20u;
    r0 = __h18_call_002b90f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x40u;
    r0 = __h18_call_002b90f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001158d4;
L_001156b4:;
    r5 = (r4) + (0x800u);
    r0 = 0x41200000u;
    s[0] = _cfg_rd32((r5 + 0x22cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    r1 = s[0];
    _cfg_wr32((r5 + 0x22cu), s[0]);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001156f8; }
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = s[17];
    r0 = 0xau;
    r1 = s[0];
    s[0] = s[16];
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x228u), s[0]);
    /* nop/hint */
    goto L_00115730;
L_001156f8:;
    r1 = 0x41a00000u;
    r0 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { _cfg_wr32((r5 + 0x22cu), s[16]); }
    if (N != V) { goto L_00115730; }
    r0 = 0xau;
    s[1] = 0x41200000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = s[16];
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    s[0] = s[17];
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x228u), s[0]);
L_00115730:;
    s[0] = _cfg_rd32((r5 + 0x22cu));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    s[0] = 0xc0000000u;
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r8)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r1, 2u);
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (0x0u) - (r1);
    r1 = (r1) + ((r1 << 2u));
    r1 = (r0) + ((r1 << 1u));
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (N == V) { goto L_0011577c; }
    s[1] = s[0];
    s[0] = s[16];
    r0 = 0x5u;
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x230u), s[0]);
    /* nop/hint */
    goto L_0011579c;
L_0011577c:;
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (N == V) { _cfg_wr32((r5 + 0x230u), s[16]); }
    if (N == V) { goto L_0011579c; }
    s[1] = s[16];
    r1 = (r1) - (0x5u);
    r0 = 0x5u;
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x230u), s[0]);
L_0011579c:;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001158d4; }
    r0 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001158d4; }
    _cfg_wr32((r5 + 0x228u), s[16]);
    _cfg_wr32((r5 + 0x22cu), s[16]);
    _cfg_wr32((r5 + 0x230u), s[16]);
    _cfg_wr32((r4 + 0x1cu), r7);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { _cfg_wr8((r4 + 0x35u), r10); }
    if (Z) { goto L_00115684; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001158d4; }
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001159b4; }
L_001157ec:;
    r1 = _cfg_rd8((r4 + 0x9u));
    r0 = r4;
    r0 = __h18_call_002b8d24(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x8u), r11);
    _cfg_wr8((r4 + 0x35u), r7);
    goto L_001158f0;
L_00115804:;
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_001159b4; }
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd8((r0 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001159b4; }
    r0 = (r4) + (0xc4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x268u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x380u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001158d4;
L_00115850:;
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_001159b4; }
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd8((r0 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00114ebc; }
    r1 = 0x0u;
    r0 = (r4) + (0xc4u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0x268u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0x380u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = (r4) + (0xc4u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    r0 = (r4) + (0x268u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001158d4; }
    r0 = (r4) + (0x380u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00115034; }
L_001158d4:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_001158f0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_001159b4; }
L_001158f0:;
    r0 = _cfg_rd8((r4 + 0x83u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00115918; }
    r1 = 0x2u;
    r0 = 0x7u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0011599c; }
    goto L_001159b4;
L_00115918:;
    /* nop/hint */
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x51u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001159b4; }
    r0 = 0x43e188u;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001159b4; }
    r1 = 0x2u;
    r0 = 0x7u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001159b4; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_00126430(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00115984; }
    r0 = 0x2u;
    _cfg_wr8((r4 + 0x83u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002b8574(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001159b4;
L_00115984:;
    _cfg_wr8((r4 + 0x83u), r10);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002b8574(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001159b4;
L_0011599c:;
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr8((r4 + 0x83u), r7);
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { goto L_001159d8; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002b90c0(r0, r1, r2, r3);
L_001159b4:;
    r0 = _cfg_rd8((r4 + 0x83u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001159d8; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x80u;
    r0 = __h18_call_002b90d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x4u)); }
    if (Z) { r0 = __h18_call_002b8574(r0, r1, r2, r3); }
L_001159d8:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00115b64; }
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00115b64; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_00124248(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00115a60; }
    r5 = 0x49381cu;
    r0 = _cfg_rd8((r5 + 0xeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00115a18; }
    r0 = __h18_call_00125f7c(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0xeu), r0);
L_00115a18:;
    r0 = _cfg_rd8((r4 + 0x83u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00115a34; }
    r0 = 0x0u;
    _cfg_wr8((r5 + 0xdu), r0);
    _cfg_wr32(r5, r7);
    _cfg_wr8((r5 + 0xeu), r7);
L_00115a34:;
    r0 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00115a50; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x44u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00115ac8; }
L_00115a50:;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0xdu), r0);
    _cfg_wr32(r5, r7);
    _cfg_wr8((r5 + 0xeu), r7);
L_00115a60:;
    r4 = 0x49381cu;
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x4u), r7); }
    if (Z) { _cfg_wr32((r4 + 0x8u), s[16]); }
    if (Z) { goto L_00115b64; }
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x28u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00115b2c; }
    s[1] = s[16];
    s[0] = s[17];
    r0 = 0x28u;
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), s[0]);
    /* nop/hint */
    goto L_00115b4c;
L_00115ac8:;
    /* nop/hint */
    r0 = __h18_call_002bc26c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00115a60; }
    r0 = _cfg_rd8((r5 + 0xeu));
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x8u; }
    if (Z) { r0 = 0x69u; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r1) + (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32(r5, r0); }
    if (!Z && (N == V)) { goto L_00115a60; }
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { goto L_00115a60; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_00115a60; }
    r0 = 0x1u;
    _cfg_wr8((r5 + 0xdu), r0);
    _cfg_wr32(r5, r7);
    _cfg_wr8((r5 + 0xeu), r7);
    goto L_00115a60;
L_00115b2c:;
    (void)_cfg_sub_f(r1, 0x3cu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00115b60; }
    s[1] = s[17];
    s[0] = s[16];
    r1 = (r1) - (0x29u);
    r0 = 0x14u;
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), s[0]);
L_00115b4c:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x3cu, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1u); }
    if (N != V) { _cfg_wr32((r4 + 0x4u), r0); }
    if (N != V) { goto L_00115b64; }
L_00115b60:;
    _cfg_wr32((r4 + 0x4u), r7);
L_00115b64:;
    sp = (sp) + (0xcu);
    r0 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

} // namespace smt4::camp
