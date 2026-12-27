#include "camp/camp_inventory.h"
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
static inline u32 _cfg_ssub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) - ((b >> (i * 8u)) & 0xFFu)) & 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqsub16(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 2u; ++i) {
        u32 x = (a >> (i * 16u)) & 0xFFFFu;
        u32 y = (b >> (i * 16u)) & 0xFFFFu;
        r |= ((x > y ? (x - y) : 0u) << (i * 16u));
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


namespace smt4::camp {

//
void Camp_ItemInventorySort_Decompiled(ItemInventoryWork* work, u32 sort_mode) {
    if (work == nullptr || work->total_items == 0) {
        return;
    }

    // Demonica Item Pocket Sorter:
    // Sorts player consumable items and relics across categories.
    work->sort_order = sort_mode;
}
extern "C" u32 __h18_call_00262a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262a44"); // 0x00262a44
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_0029e080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e080"); // 0x0029e080
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_0029fa74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fa74"); // 0x0029fa74
extern "C" u32 __h18_call_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ebdc"); // 0x0029ebdc
extern "C" u32 __h18_call_0028d260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d260"); // 0x0028d260
extern "C" u32 __h18_call_0029ba58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ba58"); // 0x0029ba58
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002be4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be4dc"); // 0x002be4dc
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_0028f2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028f2ec"); // 0x0028f2ec
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd258"); // 0x002bd258
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_002b7118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7118"); // 0x002b7118
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed08"); // 0x0029ed08
extern "C" u32 __h18_call_002b6a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b6a98"); // 0x002b6a98
extern "C" u32 __h18_call_00258308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00258308"); // 0x00258308
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_00290c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00290c38"); // 0x00290c38
// DECOMP_FUNC(0x002d966c, 5336)
extern "C" u32 __h18_lift_002d966c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_ItemInventorySort");
extern "C" u32 __h18_lift_002d966c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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
    sp = (sp) - (0xa4u);
    r7 = r0;
    r6 = r1;
    r0 = __h18_call_00262a44(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_002dab2c; }
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r5 = (r0) + (0x1cu);
    r1 = (r4) + (0x6000u);
    r0 = 0x0u;
    r1 = (r1) + (0x214u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0xc4u));
    _cfg_wr32((sp + 0x7cu), r1);
    r1 = (r4) + (0x6000u);
    r1 = (r1) + (0x1b0u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x78u), r1);
    if (Z) { goto L_002d96d8; }
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x2d4u);
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x270u);
    _cfg_wr32((sp + 0x78u), r0);
L_002d96d8:;
    r0 = _cfg_rd8((r5 + 0x18u));
    r9 = 0x65u;
    r3 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d98e4; }
    r2 = 0x2u;
    r1 = 0x24u;
    r0 = r2;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0xf0u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0xf1u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0xf2u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_002d9748:;
    r3 = r7;
    r2 = 0xd0u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x4au;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x49u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r1 = (0x2d9790u) + (0x34cu);
    r0 = (sp) + (0x38u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0xau));
    r1 = _cfg_rd16s((r8 + 0x8u));
    s[17] = 0x3f800000u;
    r0 = (r0) + (r6);
    r1 = (r1) + (r7);
    s[1] = r0;
    s[0] = r1;
    s[16] = 0x0u;
    s[4] = s[17];
    r2 = (sp) + (0x38u);
    s[3] = s[16];
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = (~(0x0u));
    r0 = 0x2u;
    s[2] = 0x3f0ccccdu;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x4cu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r2 = (0x2d97f8u) + (0x314u);
    r1 = 0x2u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r8 + 0xau));
    r1 = _cfg_rd16s((r8 + 0x8u));
    r3 = 0x1u;
    r2 = (r0) + (r6);
    r1 = (r1) + (r7);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d9904; }
    r0 = _cfg_rd32((sp + 0x78u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = _cfg_rd32((sp + 0x78u));
    r9 = 0x0u;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = (r4) + (0x9300u); }
    if (Z || (N != V)) { goto L_002da4cc; }
L_002d9850:;
    r0 = _cfg_rd32((sp + 0xc8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d9870; }
    r0 = _cfg_rd32((sp + 0x78u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002da4b4; }
L_002d9870:;
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + (r9);
    r0 = (r4) + ((r0 << 1u));
    r8 = (r0) + (0x6200u);
    r0 = _cfg_rd16((r8 + 0x78u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32((sp + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x9cu), r0);
    if (Z) { goto L_002da1b4; }
    r0 = _cfg_rd16((r11 + 0x38u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002da198; }
L_002d98b0:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x1au));
    r1 = _cfg_rd16((r8 + 0x78u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002da188; }
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    _cfg_wr32((sp + 0x1cu), r0);
    goto L_002da198;
L_002d98e4:;
    r2 = 0x0u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002d9748;
L_002d9904:;
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32((sp + 0x7cu));
    r10 = 0x0u;
    r0 = __h18_call_0028d260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_002d9f24; }
    s[18] = s[16];
    s[19] = 0x3e99999au;
    s[20] = 0x3f4ccccdu;
    r11 = (r4) + (0x9300u);
L_002d9938:;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r10);
    r0 = (r4) + ((r0 << 1u));
    r8 = (r0) + (0x6200u);
    r0 = _cfg_rd16((r8 + 0x78u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = _cfg_rd32((sp + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x9cu), r0);
    if (Z) { goto L_002d99d8; }
    r0 = _cfg_rd16((r11 + 0x38u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002d99bc; }
L_002d9978:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x1au));
    r1 = _cfg_rd16((r8 + 0x78u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002d99ac; }
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    _cfg_wr32((sp + 0x1cu), r0);
    goto L_002d99bc;
L_002d99ac:;
    r0 = _cfg_rd16((r11 + 0x38u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002d9978; }
L_002d99bc:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x1cu));
    r2 = (sp) + (0x80u);
    r0 = __h18_call_0029ba58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0x9cu), r0); }
L_002d99d8:;
    r1 = (r10) + (0xe3u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r9 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r9 = (r9) + (0x1000u);
    r9 = (r9) + (0x2acu);
    r1 = _cfg_rd32(r9);
    r2 = (r9) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r9 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002d9a38; }
    r1 = _cfg_rd32((r9 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r9 + 0x18u), r0);
L_002d9a38:;
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = 0x65u;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) + (r6);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r2 = 0xd2u;
    r1 = 0x24u;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r9 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r9 = (r9) + (0x1000u);
    r9 = (r9) + (0x2acu);
    r1 = _cfg_rd32(r9);
    r2 = (r9) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r9 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002d9ab4; }
    r1 = _cfg_rd32((r9 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r9 + 0x18u), r0);
L_002d9ab4:;
    r0 = (~(0x0u));
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d9b1c; }
    r0 = 0xffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    s[0] = s[19];
    /* nop/hint */
    goto L_002d9b40;
L_002d9b1c:;
    /* nop/hint */
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = _cfg_rd8((r1 + 0x3u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_002d9b44; }
    r0 = 0x5a5a5affu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    s[0] = s[20];
L_002d9b40:;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_002d9b44:;
    r1 = 0xd2u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x28u), r0);
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x3u;
    r9 = (r1) + (0x1000u);
    r9 = (r9) + (0x30cu);
    r1 = _cfg_rd32(r9);
    r1 = (r9) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r9 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002d9b98; }
    r1 = _cfg_rd32((r9 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r9 + 0x18u), r0);
L_002d9b98:;
    r9 = 0x1u;
    _cfg_wr32(sp, r9);
    r0 = _cfg_rd32((sp + 0x28u));
    r2 = _cfg_rd32((sp + 0x28u));
    r12 = _cfg_rd32((sp + 0x28u));
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd16s((r2 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r12 = _cfg_rd16s((r12 + 0x8u));
    r1 = (r1) + (r2);
    r2 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd16s(r0);
    r3 = (r3) + (r12);
    r12 = (r3) + (r7);
    r3 = r2;
    r2 = r0;
    r1 = (r1) + (r6);
    r0 = r12;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r1 = 0xdau;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32(sp, r9);
    r3 = r0;
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r3 + 0xau));
    r2 = _cfg_rd16s((r5 + 0x8u));
    r3 = _cfg_rd16s((r3 + 0x8u));
    r0 = (r0) + (r1);
    r12 = _cfg_rd16s((r8 + 0x78u));
    r1 = (r2) + (r3);
    r2 = (r0) + (r6);
    r1 = (r1) + (r7);
    r3 = 0x68u;
    r0 = r12;
    r0 = __h18_call_0028f2ec(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    r8 = (r1) + (0x1000u);
    r8 = (r8) + (0x30cu);
    r1 = _cfg_rd32(r8);
    r2 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r8 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002d9c70; }
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r8 + 0x18u), r0);
L_002d9c70:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[16] = s[17];
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r8 = 0x6au;
    r2 = 0xcu;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d9ce0; }
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = 0x6fu;
    r2 = 0xd9u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_002d9ce0:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0xd8u;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x9cu));
    r9 = (~(0x0u));
    _cfg_wr32((sp + 0x8u), r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d9d30; }
    r1 = (0x2d9d20u) + (0x3a0u);
    r0 = (sp) + (0x38u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002d9d4c;
L_002d9d30:;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2d9d48u) + (0x37cu);
    r0 = (sp) + (0x38u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_002d9d4c:;
    /* nop/hint */
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = _cfg_rd8((r1 + 0x3u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_002d9d74; }
    r0 = 0xdc0f14ffu;
    r9 = 0x5a5a5affu;
    _cfg_wr32((sp + 0x8u), r0);
    goto L_002d9d88;
L_002d9d74:;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r9 = 0x5a5a5affu; }
L_002d9d88:;
    r1 = 0xdcu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0x1u;
    r0 = (sp) + (0x38u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0xcu));
    r2 = _cfg_rd16s((r8 + 0xau));
    s[17] = s[16];
    s[16] = s[18];
    r1 = _cfg_rd16s(r1);
    r0 = (r1) - (r0);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = (r0) + ((r0 >> 31u));
    s[4] = s[17];
    r1 = (r1) + (r2);
    r1 = (r1) + (r6);
    s[0] = r1;
    r1 = _cfg_rd16s((r5 + 0x8u));
    r2 = _cfg_rd16s((r8 + 0x8u));
    r0 = (r7) + (_cfg_asr32(r0, 1u));
    s[3] = s[16];
    r1 = (r1) + (r2);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = (r0) + (r1);
    s[0] = r0;
    s[2] = s[16];
    r2 = (sp) + (0x38u);
    r1 = r9;
    r0 = 0x1u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0xddu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = 0x0u;
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2d9e38u) + (0x28cu);
    r0 = (sp) + (0x38u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (sp) + (0x38u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0xcu));
    r2 = _cfg_rd16s((r8 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    s[4] = s[17];
    r1 = _cfg_rd16s(r1);
    s[3] = s[16];
    r0 = (r1) - (r0);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = (r0) + (r7);
    r1 = (r1) + (r2);
    r2 = _cfg_rd16s((r8 + 0x8u));
    r1 = (r1) + (r6);
    s[0] = r1;
    r2 = (r2) + (r3);
    r0 = (r0) + (r2);
    s[2] = r0;
    r2 = (sp) + (0x38u);
    r1 = (~(0x0u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x2u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[16];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0xdfu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x24u));
    r2 = (0x2d9ec8u) - (0x3bcu);
    r1 = 0x6fu;
    r0 = 0x2u;
    r3 = _cfg_rd8((r3 + 0x3u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r2 = _cfg_rd16s((r8 + 0xau));
    r0 = _cfg_rd16s((r8 + 0x8u));
    r1 = (r1) + (r2);
    r0 = (r0) + (r3);
    r2 = (r1) + (r6);
    r1 = (r0) + (r7);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x7cu));
    r10 = (r10) + (0x1u);
    r0 = __h18_call_0028d260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_002d9938; }
L_002d9f24:;
    r0 = _cfg_rd32((sp + 0xc8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002da018; }
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = (r0) + (0xe3u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = 0x44ea00u;
    r8 = r0;
    r2 = 0x0u;
    r1 = 0x1u;
    r5 = _cfg_rd32(r9);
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
    if (Z) { goto L_002d9f98; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_002d9f98:;
    r1 = _cfg_rd16s((r8 + 0xau));
    r0 = 0x79u;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) + (r6);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r8 + 0x8u));
    r2 = 0xdu;
    r1 = 0x24u;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r5 = _cfg_rd32(r9);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = r0;
    r0 = _cfg_rd32(r5);
    r2 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r1);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_002da018; }
    r2 = _cfg_rd32((r5 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_002da018:;
    r0 = _cfg_rd32((sp + 0x7cu));
    r5 = 0x0u;
    r0 = __h18_call_0028d260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = 0x83u; }
    if (Z || (N != V)) { goto L_002da0e0; }
L_002da030:;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r5);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x6200u);
    r0 = _cfg_rd16((r0 + 0x78u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r10 = r0;
    r1 = (r5) + (0xe3u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0xdbu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd16(r10);
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002da0b4; }
    r0 = _cfg_rd16s((r8 + 0xau));
    r1 = _cfg_rd16s((r9 + 0xau));
    r2 = 0x8u;
    r0 = (r0) + (r1);
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = _cfg_rd16s((r8 + 0x8u));
    r0 = _cfg_rd16s((r9 + 0x8u));
    r0 = (r0) + (r1);
    r3 = (r0) + (r7);
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_002da0b4:;
    r5 = (r5) + (0x1u);
    goto L_002da0cc;
L_002da0cc:;
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = __h18_call_0028d260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_002da030; }
L_002da0e0:;
    r5 = 0x8du;
    r3 = r7;
    r2 = 0xe7u;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0xe8u;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r8 = (sp) + (0x20u);
    r2 = _cfg_rd16s((r0 + 0x74u));
    r1 = _cfg_rd16s((r0 + 0x72u));
    r12 = 0x1u;
    r3 = 0x97u;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = 0xefu;
    r2 = 0xeau;
    r0 = _cfg_rd16s((r0 + 0x76u));
    _cfg_wr32((sp + 0x8u), r3);
    r4 = 0xebu;
    r9 = (sp) + (0x10u);
    _cfg_wr32((sp + 0xcu), r2);
    r5 = 0xe9u;
    r1 = 0xecu;
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x18u), r4);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r12 = 0xeeu;
    r8 = 0xedu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = _cfg_rd32((sp + 0x7cu));
    r3 = 0x24u;
    r2 = r6;
    r1 = r7;
    goto L_002dab28;
L_002da188:;
    r0 = _cfg_rd16((r11 + 0x38u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002d98b0; }
L_002da198:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x1cu));
    r2 = (sp) + (0x80u);
    r0 = __h18_call_0029ba58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0x9cu), r0); }
L_002da1b4:;
    r1 = (r9) + (0x2eu);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0xffu;
    _cfg_wr32((sp + 0x98u), r0);
    r0 = (~(0x0u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd8((r10 + 0x3u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_002da1f8; }
    r0 = 0x5a5a5affu;
    _cfg_wr32((sp + 0x98u), r0);
    r0 = 0xdc0f14ffu;
    _cfg_wr32((sp + 0x8u), r0);
    goto L_002da20c;
L_002da1f8:;
    r0 = _cfg_rd16(r10);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x5a5a5affu; }
    if (!Z) { _cfg_wr32((sp + 0x98u), r0); }
L_002da20c:;
    r1 = 0xf9u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16(r10);
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2da234u) - (0x170u);
    r0 = (sp) + (0x38u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (sp) + (0x38u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0xcu));
    r2 = _cfg_rd16s((r8 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r12 = _cfg_rd16s((r8 + 0x8u));
    r1 = _cfg_rd16s(r1);
    s[4] = s[17];
    r0 = (r1) - (r0);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = (r0) + ((r0 >> 31u));
    r1 = (r1) + (r2);
    r0 = (r7) + (_cfg_asr32(r0, 1u));
    r2 = (r3) + (r12);
    r1 = (r1) + (r6);
    r0 = (r0) + (r2);
    s[0] = r1;
    s[2] = r0;
    r1 = 0x7a4c00ffu;
    r2 = (sp) + (0x38u);
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[16];
    s[3] = s[2];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0xf8u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002da2d8; }
    r1 = (0x2da2c8u) - (0x208u);
    r0 = (sp) + (0x38u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002da2f0;
L_002da2d8:;
    r0 = _cfg_rd16(r10);
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2da2ecu) - (0x228u);
    r0 = (sp) + (0x38u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_002da2f0:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r2 = _cfg_rd16s((r5 + 0x8u));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r0 = (r0) + (r1);
    r0 = (r0) + (r6);
    r1 = (r2) + (r3);
    r1 = (r1) + (r7);
    s[1] = r0;
    s[0] = r1;
    s[2] = s[16];
    s[4] = s[17];
    r1 = _cfg_rd32((sp + 0x98u));
    r2 = (sp) + (0x38u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = s[2];
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0xf7u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r3 = _cfg_rd8((r10 + 0x3u));
    r2 = (0x2da360u) + (0x398u);
    r0 = 0x2u;
    r1 = 0x6fu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r2 = _cfg_rd16s((r5 + 0x8u));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r0 = (r0) + (r1);
    r1 = (r2) + (r3);
    r2 = (r0) + (r6);
    r1 = (r1) + (r7);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r1 = 0xf5u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    if (Z) { goto L_002da3fc; }
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r2 = _cfg_rd16s((r5 + 0x8u));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r0 = (r0) + (r1);
    r1 = (r2) + (r3);
    r2 = (r0) + (r6);
    r1 = (r1) + (r7);
    r3 = 0x6fu;
    r0 = 0x0u;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002da458;
L_002da3fc:;
    r1 = _cfg_rd16s((r5 + 0xau));
    r2 = _cfg_rd16s((r8 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r12 = _cfg_rd16s((r8 + 0x8u));
    r1 = (r1) + (r2);
    r0 = _cfg_rd16s(r10);
    r2 = (r3) + (r12);
    r12 = (r1) + (r6);
    r1 = (r2) + (r7);
    r3 = 0x6fu;
    r2 = r12;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r2 = _cfg_rd16s((r8 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r12 = _cfg_rd16s((r8 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r6);
    r3 = (r3) + (r12);
    r1 = (r3) + (r7);
    r0 = _cfg_rd16(r10);
    r3 = 0x74u;
    r0 = __h18_call_00258308(r0, r1, r2, r3);
L_002da458:;
    r1 = 0xfau;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16(r10);
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002da4b4; }
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r2 = 0x8u;
    r0 = (r0) + (r1);
    r0 = (r0) + (r6);
    r1 = 0x6fu;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r8 + 0x8u));
    r0 = (r0) + (r1);
    r3 = (r0) + (r7);
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_002da4b4:;
    r0 = _cfg_rd32((sp + 0x78u));
    r9 = (r9) + (0x1u);
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_002d9850; }
L_002da4cc:;
    r0 = _cfg_rd32((sp + 0x78u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r0) + (0x3fu);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x78u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x78u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    r0 = (r4) + ((r0 << 1u));
    r9 = (r0) + (0x6200u);
    r0 = _cfg_rd16((r9 + 0x78u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32((sp + 0xc8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002daabc; }
    r0 = _cfg_rd32((sp + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x9cu), r0);
    if (Z) { goto L_002da5a4; }
    r11 = (r4) + (0x9300u);
    r8 = 0x0u;
    r0 = _cfg_rd16((r11 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002da588; }
L_002da544:;
    r0 = (r4) + ((r8 << 1u));
    r0 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x1au));
    r1 = _cfg_rd16((r9 + 0x78u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002da578; }
    r0 = (r4) + ((r8 << 1u));
    r0 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    _cfg_wr32((sp + 0x1cu), r0);
    goto L_002da588;
L_002da578:;
    r0 = _cfg_rd16((r11 + 0x38u));
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002da544; }
L_002da588:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x1cu));
    r2 = (sp) + (0x80u);
    r0 = __h18_call_0029ba58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0x9cu), r0); }
L_002da5a4:;
    r0 = (r4) + (0x24u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r8 = 0x79u;
    r2 = 0x38u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x39u;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x3au;
    r1 = 0x24u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r8 = 0x7eu;
    r2 = 0x3bu;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x24u;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x78u));
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r0 + 0x38u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    r0 = _cfg_rd16s((r5 + 0xau));
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r7);
    if (Z) { goto L_002da8cc; }
    r2 = 0x3cu;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_002da6ac:;
    r1 = 0x3cu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r11 = 0x44ea00u;
    r9 = r0;
    r0 = 0x3u;
    r1 = _cfg_rd32(r11);
    r8 = (r1) + (0x1000u);
    r8 = (r8) + (0x30cu);
    r1 = _cfg_rd32(r8);
    r2 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r8 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002da70c; }
    goto L_002da6fc;
L_002da6fc:;
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r8 + 0x18u), r0);
L_002da70c:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r9 + 0xcu));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r9 + 0xau));
    r8 = _cfg_rd16s((r9 + 0x8u));
    r12 = _cfg_rd16s((r5 + 0x8u));
    r9 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r1) + (r3);
    r3 = (r12) + (r8);
    r1 = (r0) + (r6);
    r0 = (r3) + (r7);
    r3 = r9;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = (r4) + (0xb0u);
    /* nop/hint */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = (r0) + (r6);
    r8 = (r0) + (r1);
    r0 = (r4) + (0xb0u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0x8u));
    r2 = (r0) + (r7);
    r0 = 0x83u;
    r3 = (r2) + (r1);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x3eu;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32(r11);
    r0 = 0x0u;
    r8 = (r1) + (0x1000u);
    r8 = (r8) + (0x30cu);
    r1 = _cfg_rd32(r8);
    r2 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r8 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002da7d0; }
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r8 + 0x18u), r0);
L_002da7d0:;
    r9 = (~(0x0u));
    r11 = r9;
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd8((r10 + 0x3u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { r9 = 0x5a5a5affu; }
    if (!C) { r11 = 0xdc0f14ffu; }
    if (!C) { goto L_002da800; }
    r0 = _cfg_rd16(r10);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r9 = 0x5a5a5affu; }
L_002da800:;
    r1 = 0xffu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16(r10);
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2da828u) + (0x314u);
    r0 = (sp) + (0x38u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = (sp) + (0x38u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0xcu));
    r2 = _cfg_rd16s((r8 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r12 = _cfg_rd16s((r8 + 0x8u));
    r1 = _cfg_rd16s(r1);
    s[2] = s[16];
    s[4] = s[17];
    r0 = (r1) - (r0);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = (r0) + ((r0 >> 31u));
    r1 = (r1) + (r2);
    r0 = (r7) + (_cfg_asr32(r0, 1u));
    r2 = (r3) + (r12);
    r1 = (r1) + (r6);
    r0 = (r0) + (r2);
    s[1] = r1;
    s[0] = r0;
    s[3] = s[2];
    r2 = (sp) + (0x38u);
    r1 = (~(0x0u));
    r0 = 0x3u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0xfeu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002da8e8; }
    r1 = (0x2da8bcu) + (0x284u);
    r0 = (sp) + (0x38u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002da900;
L_002da8cc:;
    r2 = 0x3du;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002da6ac;
L_002da8e8:;
    r0 = _cfg_rd16(r10);
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2da8fcu) + (0x240u);
    r0 = (sp) + (0x38u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_002da900:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r2 = _cfg_rd16s((r5 + 0x8u));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r0 = (r0) + (r1);
    r0 = (r0) + (r6);
    r1 = (r2) + (r3);
    r1 = (r1) + (r7);
    s[1] = r0;
    s[0] = r1;
    s[2] = s[16];
    s[4] = s[17];
    r2 = (sp) + (0x38u);
    r1 = r9;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = s[2];
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0xfdu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = r11;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r2 = _cfg_rd8((r10 + 0x3u));
    r9 = 0x83u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = (sp) + (0x8u);
    r1 = (0x2da980u) - (0x288u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = _cfg_rd16s((r8 + 0xau));
    r1 = _cfg_rd16s((r5 + 0x8u));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r2 = (r2) + (r0);
    r2 = (r2) + (r6);
    r0 = (r1) + (r3);
    r1 = (r0) + (r7);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r1 = 0xfbu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd16s((r5 + 0xau));
    r2 = _cfg_rd16s((r8 + 0xau));
    if (Z) { goto L_002daa14; }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r6);
    r0 = (r0) + (r3);
    r1 = (r0) + (r7);
    r3 = 0x83u;
    r0 = 0x0u;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002daa64;
L_002daa14:;
    r3 = _cfg_rd16s((r5 + 0x8u));
    r12 = _cfg_rd16s((r8 + 0x8u));
    r2 = (r2) + (r1);
    r0 = _cfg_rd16s(r10);
    r1 = (r3) + (r12);
    r2 = (r2) + (r6);
    r1 = (r1) + (r7);
    r3 = 0x83u;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r8 + 0xau));
    r2 = _cfg_rd16s((r5 + 0x8u));
    r12 = _cfg_rd16s((r8 + 0x8u));
    r3 = (r3) + (r1);
    r0 = _cfg_rd16(r10);
    r1 = (r2) + (r12);
    r2 = (r3) + (r6);
    r1 = (r1) + (r7);
    r3 = 0x88u;
    r0 = __h18_call_00258308(r0, r1, r2, r3);
L_002daa64:;
    r1 = 0x100u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16(r10);
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002daabc; }
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r2 = 0x8u;
    r0 = (r0) + (r1);
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd16s((r8 + 0x8u));
    r0 = (r0) + (r1);
    r3 = (r0) + (r7);
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_002daabc:;
    r0 = (r4) + (0x400u);
    r5 = (sp) + (0x20u);
    r2 = _cfg_rd16s((r0 + 0x74u));
    r1 = _cfg_rd16s((r0 + 0x72u));
    r12 = 0x0u;
    r3 = 0x97u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = 0x21u;
    r3 = 0x1fu;
    r0 = _cfg_rd16s((r0 + 0x76u));
    r8 = 0x23u;
    r9 = (sp) + (0x14u);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0xcu), r3);
    _cfg_wr32((sp + 0x10u), r2);
    r4 = 0x22u;
    r1 = 0x20u;
    _cfg_wr32(sp, r8);
    r0 = (sp) + (0x4u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r5 = 0x24u;
    r12 = 0x25u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = r5;
    r0 = _cfg_rd32((sp + 0x78u));
    r2 = r6;
    r1 = r7;
L_002dab28:;
    r0 = __h18_call_00290c38(r0, r1, r2, r3);
L_002dab2c:;
    sp = (sp) + (0xa4u);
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}


} // namespace smt4::camp
