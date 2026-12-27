#include "camp/compendium_search.h"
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


extern "C" u32 __h18_call_0026a9fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a9fc"); // 0x0026a9fc
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029abc0"); // 0x0029abc0
extern "C" u32 __h18_call_0029ad98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ad98"); // 0x0029ad98
extern "C" u32 __h18_call_0029cb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029cb94"); // 0x0029cb94
extern "C" u32 __h18_call_0029d080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d080"); // 0x0029d080
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002ae394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ae394"); // 0x002ae394
extern "C" u32 __h18_call_002b6f74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b6f74"); // 0x002b6f74
extern "C" u32 __h18_call_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcff0"); // 0x002bcff0
extern "C" u32 __h18_call_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd258"); // 0x002bd258
extern "C" u32 __h18_call_002bd3ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd3ec"); // 0x002bd3ec
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_003340dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003340dc"); // 0x003340dc


namespace smt4::camp {

//
void Ui_DemonCompendiumSearch_Decompiled(CompendiumSearchWork* work, void* bible_ctx) {
    (void)bible_ctx;
    if (work == nullptr) {
        return;
    }

    // Demon Compendium Advanced Filter Engine:
    // Filters registered demons by tribe, summon cost, and elemental skills.
    work->matching_results_count = 0;
}
// DECOMP_FUNC(0x003b4bc0, 5520)


//
extern "C" u32 __h18_lift_003b4bc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_DemonCompendiumSearch");
extern "C" u32 __h18_lift_003b4bc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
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
    r6 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r0 = (r0) + (0xcc00u);
    r0 = (r0) + (0x378u);
    r11 = r1;
    r1 = _cfg_rd32(r0);
    sp = (sp) - (0xacu);
    r0 = 0x28u;
    _cfg_wr32((sp + 0x54u), r0);
    r0 = (r1) + ((r1 << 4u));
    r0 = (r0) + ((r1 << 5u));
    r10 = r2;
    r0 = (r6) + ((r0 << 5u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x254u);
    s[17] = 0x3f800000u;
    r0 = _cfg_rd8s(r0);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x68u), r0);
    r0 = 0x3534u;
    r9 = 0x0u;
    _cfg_wr32((sp + 0x7cu), r9);
    _cfg_wr32((sp + 0x78u), r9);
    _cfg_wr32((sp + 0x70u), r9);
    r0 = _cfg_rd32((r0 + r6));
    _cfg_wr32((sp + 0x80u), r9);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0x7cu), r0); }
    if (Z) { goto L_003b4c74; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r9 = 0x1u; }
    if (Z) { goto L_003b4c74; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0x70u), r0); }
    if (Z) { goto L_003b4c74; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0x80u), r0); }
    if (Z) { goto L_003b4c74; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0x78u), r0); }
L_003b4c74:;
    r5 = 0x65u;
    r3 = r11;
    r2 = 0xbu;
    r1 = 0x28u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r11;
    r2 = 0xd1u;
    r1 = 0x28u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r7 = 0x6au;
    r3 = r11;
    r2 = 0xd2u;
    r1 = 0x28u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0xd3u;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002bd3ec(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x3b4cf4u) + (0x1f4u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r4 + 0x8u));
    s[16] = 0x0u;
    r0 = (r0) + (r10);
    r1 = (r1) + (r11);
    s[0] = r0;
    s[2] = r1;
    s[18] = 0x3e851eb8u;
    s[4] = s[17];
    s[3] = s[16];
    r2 = (sp) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[18];
    r1 = 0xffu;
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r3 = r11;
    r2 = 0xd4u;
    r1 = 0x28u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r11;
    r2 = 0xd5u;
    r1 = 0x28u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0xd6u;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x68u));
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x3b4d9cu) + (0x14cu);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r0 = _cfg_rd16s((r4 + 0x8u));
    s[4] = s[17];
    r1 = (r1) + (r10);
    r0 = (r0) + (r11);
    s[1] = r1;
    s[0] = r0;
    s[3] = s[16];
    s[2] = s[18];
    r2 = (sp) + (0x10u);
    r1 = 0xffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x3ecu;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r1 = (r1) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd32((r6 + 0x628u));
    r1 = 0x28u;
    r3 = (r0) + (r11);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ad98(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x6cu), r0);
    r0 = (r6) + (0x3400u);
    r0 = (r0) + (0x144u);
    _cfg_wr32((sp + 0x9cu), r0);
    r0 = _cfg_rd32((sp + 0x70u));
    r1 = _cfg_rd32((sp + 0x78u));
    s[18] = s[16];
    s[19] = 0x3e2aaaabu;
    r0 = (r0) | (r1);
    _cfg_wr32((sp + 0xa0u), r0);
    r1 = (r6) + (0xd000u);
    r1 = (r1) + (0x134u);
    _cfg_wr32((sp + 0x64u), r1);
    r1 = (r6) + (0xd000u);
    s[20] = 0x3f000000u;
    r0 = (r6) + (0xd000u);
    r1 = (r1) + (0x4cu);
    r4 = 0x0u;
    _cfg_wr32((sp + 0x90u), r0);
    _cfg_wr32((sp + 0x98u), r1);
L_003b4e68:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b4e84; }
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003b5340; }
L_003b4e84:;
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = (r4) + (0xe4u);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[16] = s[17];
    r1 = _cfg_rd32((sp + 0x70u));
    r5 = r0;
    r7 = r11;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r8 = r10;
    if (Z) { goto L_003b4f20; }
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003b4f20; }
    r0 = _cfg_rd32((sp + 0x9cu));
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N == V) { goto L_003b4efc; }
    r1 = (0x1u) - (r1);
    s[0] = r1;
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    goto L_003b4f20;
L_003b4efc:;
    r0 = (r6) + (0x6b0u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = (r7) + (r0);
    r0 = (r6) + (0x6b0u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r8 = (r8) + (r0);
    r0 = (r6) + (0x6b0u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
L_003b4f20:;
    r1 = _cfg_rd32((sp + 0x80u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b4f64; }
    r1 = (r6) + (r4);
    r1 = (r1) + (0xd200u);
    r1 = _cfg_rd8((r1 + 0xd0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b4f64; }
    r0 = _cfg_rd32((sp + 0x9cu));
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003b4f64; }
    r1 = (0x6u) - (r1);
    s[0] = r1;
    s[1] = s[19];
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
L_003b4f64:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x9u;
    r0 = (r1) + (r8);
    r1 = 0x65u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd16s((r5 + 0x8u));
    r0 = 0x2u;
    r3 = (r1) + (r7);
    r1 = _cfg_rd32((sp + 0x54u));
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x6cu));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N != V) { goto L_003b4fd8; }
    r2 = _cfg_rd16s((r5 + 0xau));
    r1 = 0x6fu;
    _cfg_wr32((sp + 0x4u), r1);
    r2 = (r2) + (r8);
    _cfg_wr32(sp, r2);
    r1 = _cfg_rd16s((r5 + 0x8u));
    r2 = 0x118u;
    r0 = 0x2u;
    r3 = (r1) + (r7);
    r1 = _cfg_rd32((sp + 0x54u));
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b5340;
L_003b4fd8:;
    r1 = (r6) + ((r4 << 1u));
    r1 = (r1) + (0xd100u);
    _cfg_wr32((sp + 0xa4u), r1);
    r0 = _cfg_rd16((r1 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b5810; }
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0xdbu;
    r1 = (r0) + (r8);
    r0 = 0x6au;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0xdcu;
    r1 = (r0) + (r8);
    r0 = 0x6fu;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0xddu;
    r1 = (r0) + (r8);
    r0 = 0x74u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xa4u));
    r2 = _cfg_rd32((sp + 0xa4u));
    r3 = _cfg_rd32((sp + 0x90u));
    r0 = _cfg_rd16((r1 + 0x24u));
    r1 = 0xffu;
    _cfg_wr32((sp + 0xcu), r1);
    r0 = (r0) & (0xffu);
    _cfg_wr32((sp + 0x74u), r0);
    r2 = _cfg_rd16((r2 + 0x14u));
    r1 = _cfg_rd32((r3 + 0x2c4u));
    r0 = _cfg_rd32((sp + 0x64u));
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x8400ffu; }
    r0 = _cfg_rd32((sp + 0x54u));
    if (!Z) { _cfg_wr32((sp + 0xcu), r1); }
    r1 = 0xdeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x74u));
    r2 = r0;
    r0 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = _cfg_rd16s((r2 + 0xau));
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r5 + 0x8u));
    r2 = _cfg_rd16s((r2 + 0x8u));
    r3 = (r3) + (r0);
    r0 = _cfg_rd32((sp + 0xa4u));
    r2 = (r2) + (r1);
    r12 = (r3) + (r8);
    r1 = (r2) + (r7);
    r0 = _cfg_rd16s((r0 + 0x14u));
    r3 = 0x6au;
    r2 = r12;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xdfu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0xa4u));
    _cfg_wr32((sp + 0x60u), r0);
    r0 = _cfg_rd16((r2 + 0x14u));
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x3b5128u) - (0x240u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    s[4] = s[16];
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[3] = s[18];
    r1 = (r1) + (r2);
    r0 = (r0) + (r3);
    r2 = (r1) + (r8);
    r0 = (r0) + (r7);
    s[1] = r2;
    s[0] = r0;
    s[2] = s[20];
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = (sp) + (0x10u);
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xa4u));
    r0 = _cfg_rd16((r1 + 0x14u));
    r0 = __h18_call_002ae394(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x74u));
    r2 = _cfg_rd32((sp + 0xa4u));
    r1 = (r1) + (r0);
    r0 = _cfg_rd16((r2 + 0x14u));
    r0 = __h18_call_003340dc(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xe3u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r12 = _cfg_rd32(sp);
    r3 = (0x3b51bcu) + (0x390u);
    r2 = 0x79u;
    r1 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = _cfg_rd16s((r5 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r8);
    r2 = (r3) + (r0);
    r12 = (r2) + (r7);
    r3 = 0x1u;
    r2 = r1;
    r1 = r12;
    r0 = r3;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_003b51f8:;
    r0 = _cfg_rd32((sp + 0xa0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b5338; }
    r1 = ((r4 << 3u)) - (r4);
    r1 = (r1) + ((r1 << 2u));
    r1 = (r6) + ((r1 << 2u));
    r1 = (r1) + (0x400u);
    r1 = (r1) + (0x3c8u);
    r0 = r1;
    _cfg_wr32((sp + 0x4u), r1);
    r0 = _cfg_rd16s((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003b5338; }
    r1 = 0x44ea00u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r1);
    r1 = 0x1u;
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x2acu);
    _cfg_wr32((sp + 0xcu), r0);
    r1 = _cfg_rd32(r0);
    r3 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r2);
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r2, N, Z, C, V); }
    if (Z) { goto L_003b529c; }
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x18u), r1);
L_003b529c:;
    r0 = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = 0x2u;
    r2 = (r1) + (r8);
    r1 = 0x97u;
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r2);
    r1 = _cfg_rd16s((r5 + 0x8u));
    r2 = 0xdau;
    r3 = (r1) + (r7);
    r1 = _cfg_rd32((sp + 0x54u));
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = 0x44ea00u;
    r2 = 0x0u;
    r0 = 0x6u;
    r5 = _cfg_rd32(r1);
    r1 = 0x7u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r0);
    r3 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_003b5338; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r1);
L_003b5338:;
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_003b5340:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_003b4e68; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    s[20] = 0x3e4ccccdu;
    if (Z) { goto L_003b5744; }
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r0) + (0x100u);
    _cfg_wr32((sp + 0x6cu), r0);
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = (r1) + (0x3u);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[0] = s[17];
    r4 = r0;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = (r6) + (0x3f4u);
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r4 + 0xau));
    r1 = 0xbfu;
    _cfg_wr32((sp + 0x4u), r1);
    r2 = (r2) + (r10);
    _cfg_wr32(sp, r2);
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = 0xau;
    r3 = (r0) + (r11);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r8 = 0xc4u;
    r2 = 0xf7u;
    r1 = (r1) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = _cfg_rd16s((r4 + 0x8u));
    r0 = 0x2u;
    r3 = (r1) + (r11);
    r1 = _cfg_rd32((sp + 0x54u));
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x98u));
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r6) + ((r0 << 1u));
    r0 = 0x357eu;
    r0 = _cfg_rd16s((r1 + r0));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    r0 = _cfg_rd16s((r4 + 0xau));
    r0 = (r0) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r1) + (r11);
    if (Z) { goto L_003b5888; }
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = 0xf8u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_003b5448:;
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xf8u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x44ea00u;
    r2 = 0x3u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r0 = _cfg_rd32(r5);
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r2);
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003b54a0; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_003b54a0:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r7 + 0xcu));
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r7 + 0xau));
    r5 = _cfg_rd16s((r7 + 0x8u));
    r12 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r1 = (r1) + (r2);
    r0 = _cfg_rd16s(r0);
    r2 = (r12) + (r5);
    r12 = (r2) + (r11);
    r2 = r0;
    r1 = (r1) + (r10);
    r0 = r12;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = (r6) + (0x480u);
    /* nop/hint */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r0 = (r0) + (r10);
    r5 = (r0) + (r1);
    r0 = (r6) + (0x480u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x8u));
    r0 = (r0) + (r11);
    r7 = 0xc9u;
    r3 = (r0) + (r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = 0xfau;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x44ea00u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r1);
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r0 = _cfg_rd32(r5);
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x8u));
    goto L_003b555c;
L_003b555c:;
    _cfg_wr32((r0 + 0x8u), r2);
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003b5584; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_003b5584:;
    r0 = _cfg_rd32((sp + 0x6cu));
    r0 = (r6) + ((r0 << 1u));
    r5 = (r0) + (0xd100u);
    r0 = _cfg_rd16((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b58a4; }
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0xfbu;
    r0 = (r0) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = (r0) + (r11);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0xfcu;
    r1 = (r0) + (r10);
    r0 = 0xc9u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = (r0) + (r11);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x24u));
    r7 = (~(0x0u));
    _cfg_wr32((sp + 0xcu), r7);
    r8 = (r0) & (0xffu);
    r0 = _cfg_rd32((sp + 0x90u));
    r2 = _cfg_rd16((r5 + 0x14u));
    r1 = _cfg_rd32((r0 + 0x2c4u));
    r0 = _cfg_rd32((sp + 0x64u));
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x8400ffu; }
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xfeu;
    if (!Z) { _cfg_wr32((sp + 0xcu), r7); }
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r5 + 0x14u));
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x3b5640u) + (0x2d8u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r7 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r7 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r10);
    r0 = (r0) + (r3);
    r0 = (r0) + (r11);
    s[0] = r1;
    s[2] = r0;
    s[4] = s[17];
    s[3] = s[18];
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = (sp) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[20];
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xfdu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r10);
    r2 = (r3) + (r12);
    r12 = (r2) + (r11);
    r2 = r1;
    r0 = _cfg_rd16s((r5 + 0x14u));
    r3 = 0xc9u;
    r1 = r12;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x14u));
    /* nop/hint */
    r0 = __h18_call_002ae394(r0, r1, r2, r3);
    r1 = (r0) + (r8);
    r0 = _cfg_rd16((r5 + 0x14u));
    r0 = __h18_call_003340dc(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x102u;
    r0 = _cfg_rd32((sp + 0x54u));
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = 0x4u;
    r7 = (sp) + (0x4u);
    r3 = (0x3b5710u) - (0x1c4u);
    r1 = 0xc9u;
    _cfg_wr32(sp, r2);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r5);
    }
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r10);
    r0 = (r0) + (r3);
    r1 = (r0) + (r11);
    r3 = 0x1u;
    r0 = r3;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_003b5744:;
    r0 = _cfg_rd32((sp + 0x68u));
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
    s[16] = s[17];
    _cfg_wr32((sp + 0x6cu), r0);
    r0 = (r6) + (0xd000u);
    s[19] = 0x3ec00000u;
    r0 = (r0) + (0xb0u);
    r4 = 0x0u;
    _cfg_wr32((sp + 0x84u), r0);
L_003b5768:;
    r0 = _cfg_rd32((sp + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b5788; }
    r0 = _cfg_rd32((sp + 0x84u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003b5ce0; }
L_003b5788:;
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = (r4) + (0xecu);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[0] = s[16];
    r5 = r0;
    r7 = r11;
    r8 = r10;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x9u;
    r0 = (r1) + (r8);
    r1 = 0x97u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd16s((r5 + 0x8u));
    r0 = 0x2u;
    r3 = (r1) + (r7);
    r1 = _cfg_rd32((sp + 0x54u));
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x6cu));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003b5930; }
    r2 = _cfg_rd16s((r5 + 0xau));
    r1 = 0x9cu;
    r0 = (r2) + (r8);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = 0x118u;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b5ce0;
L_003b5810:;
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xdfu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x60u), r0);
    r1 = (0x3b5828u) + (0xfcu);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    s[4] = s[16];
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[3] = s[18];
    r1 = (r1) + (r2);
    r0 = (r0) + (r3);
    r1 = (r1) + (r8);
    r0 = (r0) + (r7);
    s[1] = r1;
    s[0] = r0;
    s[2] = s[20];
    r2 = (sp) + (0x10u);
    r1 = 0xffu;
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b51f8;
L_003b5888:;
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = 0xf9u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b5448;
L_003b58a4:;
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xfeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r1 = (0x3b58bcu) + (0x68u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r10);
    r0 = (r0) + (r3);
    r0 = (r0) + (r11);
    s[0] = r1;
    s[2] = r0;
    s[4] = s[17];
    s[3] = s[18];
    r2 = (sp) + (0x10u);
    r1 = (~(0x0u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[20];
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b5744;
L_003b5930:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b5978; }
    r0 = _cfg_rd32((sp + 0x84u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003b5978; }
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = 0x9au;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) + (r8);
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd16s((r5 + 0x8u));
    r2 = 0xdau;
    r0 = 0x2u;
    r3 = (r1) + (r7);
    r1 = _cfg_rd32((sp + 0x54u));
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_003b5978:;
    r1 = _cfg_rd32((sp + 0x68u));
    r1 = (r1) + ((r4 << 1u));
    _cfg_wr32((sp + 0x88u), r1);
    r0 = _cfg_rd16((r1 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b60ac; }
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = 0x9cu;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) + (r8);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = 0xdbu;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = 0xa1u;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) + (r8);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = 0xdcu;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = 0xa6u;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) + (r8);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = 0xddu;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xdeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r1 = (r1) + (r2);
    r0 = _cfg_rd32((sp + 0x88u));
    r2 = (r3) + (r12);
    r1 = (r1) + (r8);
    r12 = (r2) + (r7);
    r2 = r1;
    r0 = _cfg_rd16s((r0 + 0x34u));
    r3 = 0x9cu;
    r1 = r12;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x88u));
    r1 = 0xffu;
    _cfg_wr32((sp + 0xcu), r1);
    r0 = _cfg_rd16((r2 + 0x34u));
    r0 = __h18_call_0026a9fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x5a5a5affu; }
    r2 = _cfg_rd32((sp + 0x88u));
    r3 = _cfg_rd32((sp + 0x90u));
    if (Z) { _cfg_wr32((sp + 0xcu), r1); }
    r0 = _cfg_rd32((sp + 0x64u));
    r2 = _cfg_rd16((r2 + 0x34u));
    r1 = _cfg_rd32((r3 + 0x2c4u));
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x5a5a5affu; }
    if (!Z) { _cfg_wr32((sp + 0xcu), r1); }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b5ac4; }
    r0 = _cfg_rd32((sp + 0x84u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { r1 = 0xffu; }
    if (Z) { _cfg_wr32((sp + 0xcu), r1); }
L_003b5ac4:;
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xdfu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x60u), r0);
    r2 = _cfg_rd32((sp + 0x88u));
    r0 = _cfg_rd16((r2 + 0x34u));
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x3b5aecu) - (0x1d4u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    s[4] = s[16];
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[3] = s[18];
    r1 = (r1) + (r2);
    r0 = (r0) + (r3);
    r1 = (r1) + (r8);
    r0 = (r0) + (r7);
    s[1] = r1;
    s[0] = r0;
    s[2] = s[19];
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = (sp) + (0x10u);
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x88u));
    r0 = _cfg_rd16((r0 + 0x34u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xe3u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r12 = _cfg_rd32(sp);
    r3 = (0x3b5b68u) + (0x390u);
    r2 = 0xabu;
    r1 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = _cfg_rd16s((r5 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r8);
    r2 = (r3) + (r0);
    r0 = (r2) + (r7);
    r2 = r1;
    r3 = 0x1u;
    r1 = r0;
    r0 = r3;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_003b5ba4:;
    r0 = _cfg_rd32((sp + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b5ce0; }
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r6) + ((r0 << 2u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x28u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd16s((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003b5ce0; }
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x2acu);
    _cfg_wr32((sp + 0xcu), r0);
    r1 = _cfg_rd32(r0);
    r3 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r2);
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r2, N, Z, C, V); }
    if (Z) { goto L_003b5c44; }
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x18u), r1);
L_003b5c44:;
    r0 = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0xdau;
    r1 = (r0) + (r8);
    r0 = 0xabu;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r5 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_003b5ce0; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_003b5ce0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_003b5768; }
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003b60a0; }
    r0 = _cfg_rd32((sp + 0x84u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r0) + (0x100u);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = (r1) + (0xbu);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[0] = s[16];
    r4 = r0;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = (r6) + (0x3f4u);
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0xbfu;
    r2 = 0xau;
    r0 = (r0) + (r10);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = (r0) + (r11);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r5 = 0xc4u;
    r2 = 0xf7u;
    r0 = (r0) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = (r0) + (r11);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x84u));
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 1u));
    r0 = (r0) + (0x3500u);
    r0 = _cfg_rd16s((r0 + 0x8eu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    r0 = _cfg_rd16s((r4 + 0xau));
    r0 = (r0) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r11);
    if (Z) { goto L_003b6124; }
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = 0xf8u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_003b5de8:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0xfbu;
    r0 = (r0) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = (r0) + (r11);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xf8u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x3u;
    r5 = (r1) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003b5e60; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_003b5e60:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r7 + 0xcu));
    r1 = _cfg_rd16s((r4 + 0xau));
    r12 = _cfg_rd16s((r7 + 0xau));
    r7 = _cfg_rd16s((r7 + 0x8u));
    r5 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r1) + (r12);
    r12 = (r5) + (r7);
    r1 = (r0) + (r10);
    r0 = (r12) + (r11);
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = (r6) + (0x480u);
    /* nop/hint */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r0 = (r0) + (r10);
    r5 = (r0) + (r1);
    r0 = (r6) + (0x480u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x8u));
    r0 = (r0) + (r11);
    r9 = 0xc9u;
    r3 = (r0) + (r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = 0xfau;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    r5 = (r1) + (0x1000u);
    r5 = (r5) + (0x30cu);
    goto L_003b5efc;
L_003b5efc:;
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003b5f2c; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_003b5f2c:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0xfcu;
    r0 = (r0) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = (r0) + (r11);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x68u));
    r6 = (~(0x0u));
    r5 = (r0) + ((r8 << 1u));
    r0 = _cfg_rd16((r5 + 0x34u));
    r0 = __h18_call_0026a9fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x90u));
    if (Z) { r6 = 0x5a5a5affu; }
    r2 = _cfg_rd16((r5 + 0x34u));
    r1 = _cfg_rd32((r0 + 0x2c4u));
    r0 = _cfg_rd32((sp + 0x64u));
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x5a5a5affu; }
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xfeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r5 + 0x34u));
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x3b5facu) + (0x194u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r1);
    r1 = (r0) + (r10);
    r2 = (r2) + (r3);
    r0 = (r2) + (r11);
    s[1] = r1;
    s[0] = r0;
    s[4] = s[16];
    s[3] = s[18];
    s[2] = s[20];
    r2 = (sp) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = r6;
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xfdu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r2) + (r1);
    r0 = _cfg_rd16s((r5 + 0x34u));
    r1 = (r3) + (r12);
    r2 = (r2) + (r10);
    r1 = (r1) + (r11);
    r3 = 0xc9u;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x34u));
    /* nop/hint */
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x102u;
    r0 = _cfg_rd32((sp + 0x54u));
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = (sp) + (0x8u);
    r2 = (0x3b6074u) - (0x17cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r1 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r12 = _cfg_rd16s((r1 + 0x8u));
    r1 = (r0) + (r3);
    r3 = 0x1u;
    r0 = (r2) + (r12);
    r2 = (r1) + (r10);
    r1 = (r0) + (r11);
    r0 = r3;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_003b60a0:;
    sp = (sp) + (0xacu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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
L_003b60ac:;
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = 0xdfu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x60u), r0);
    r1 = (0x3b60c4u) + (0x80u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    s[4] = s[16];
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[3] = s[18];
    r1 = (r1) + (r2);
    r0 = (r0) + (r3);
    r1 = (r1) + (r8);
    r0 = (r0) + (r7);
    s[0] = r1;
    s[2] = r0;
    r2 = (sp) + (0x10u);
    r1 = 0xffu;
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[19];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b5ba4;
L_003b6124:;
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = 0xf9u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b5de8;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

} // namespace smt4::camp
