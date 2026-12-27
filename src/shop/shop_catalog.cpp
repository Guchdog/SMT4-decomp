#include "shop/shop_catalog.h"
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

extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b0788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b0788"); // 0x002b0788
extern "C" u32 __h18_call_002be4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be4dc"); // 0x002be4dc
extern "C" u32 __h18_call_0031ed1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0031ed1c"); // 0x0031ed1c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_00288aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00288aac"); // 0x00288aac
extern "C" u32 __h18_call_002889f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002889f8"); // 0x002889f8
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd258"); // 0x002bd258
extern "C" u32 __h18_call_002b7118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7118"); // 0x002b7118
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bd3ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd3ec"); // 0x002bd3ec
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_002961cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002961cc"); // 0x002961cc
extern "C" u32 __h18_call_00295f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295f04"); // 0x00295f04
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002b0908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0908"); // 0x002b0908
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002be548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be548"); // 0x002be548
extern "C" u32 __h18_call_0025b920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b920"); // 0x0025b920
extern "C" u32 __h18_call_002b2808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b2808"); // 0x002b2808

namespace smt4::shop {

// DECOMP_FUNC(0x003b35a8, 5656)

// Lifted from 0x003b35a8 (5656 B) via tools/h18_autolift_cfg.py (H18 v98-batch16).
// DECOMP_FUNC(0x003b35a8, 5656)
extern "C" u32 __h18_lift_003b35a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_ShopInventoryCatalog");
extern "C" u32 __h18_lift_003b35a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[368];
    _cfg_zero_sp(sp_buf, 368u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 368));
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
    sp -= 48u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, r6);
    _cfg_wr32(sp + 24u, r7);
    _cfg_wr32(sp + 28u, r8);
    _cfg_wr32(sp + 32u, r9);
    _cfg_wr32(sp + 36u, r10);
    _cfg_wr32(sp + 40u, r11);
    _cfg_wr32(sp + 44u, lr);
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0xf0u);
    r7 = r0;
    r0 = 0x28u;
    s[21] = 0x3ea3d70au;
    r10 = 0x44ea00u;
    _cfg_wr32((sp + 0x2cu), r0);
    s[0] = s[21];
    r6 = r2;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = 0x0u;
    r5 = r0;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = _cfg_rd32((sp + 0x10cu));
    s[16] = 0x3f800000u;
    r0 = s[0];
    r11 = (r0) + (r1);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x14u), r0);
    r8 = 0x65u;
    r3 = r11;
    r2 = 0x0u;
    r1 = 0x28u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r4 = (r7) + (0x3000u);
    r4 = (r4) + (0x560u);
    r9 = 0x6au;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003b367c; }
    r3 = r11;
    r2 = 0x1u;
    r1 = 0x28u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r11;
    r2 = 0x3cu;
    r1 = 0x28u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r11;
    r2 = 0x4u;
    r1 = 0x28u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_003b367c:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003b36d0; }
    r3 = r11;
    r2 = 0x1u;
    r1 = 0x28u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r11;
    r2 = 0x3du;
    r1 = 0x28u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r11;
    r2 = 0x5u;
    r1 = 0x28u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_003b36d0:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003b370c; }
    r3 = r11;
    r2 = 0x1u;
    r1 = 0x28u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r11;
    r2 = 0x6u;
    r1 = 0x28u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_003b370c:;
    r4 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r11 = 0x0u;
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_003b3758; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_003b3758:;
    r0 = (r7) + ((r5 << 1u));
    r1 = (r7) + (r5);
    r0 = (r0) + (0xd400u);
    s[17] = 0x3e9eb852u;
    s[18] = 0x3e99999au;
    r1 = (r1) + (0xd500u);
    _cfg_wr32((sp + 0x24u), r0);
    r4 = 0x0u;
    r8 = (sp) + (0x50u);
    _cfg_wr32((sp + 0x10u), r1);
L_003b3780:;
    r0 = 0x0u;
    _cfg_wr8((r8 + r4), r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = (r4) + (0x30u);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r9 = (~(0x0u)); }
    r5 = r0;
    if (Z) { r10 = r9; }
    if (Z) { goto L_003b37cc; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r4);
    r9 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r9 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003b3890; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r10 = _cfg_rd16((r0 + 0x46u));
    r9 = _cfg_rd8s((r9 + 0x7u));
L_003b37cc:;
    r11 = 0x44ea00u;
    s[0] = s[17];
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = _cfg_rd32((sp + 0x10cu));
    r2 = _cfg_rd16s((r0 + 0x9au));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = s[0];
    r0 = (r0) + (r1);
    if (!Z && (N == V)) { goto L_003b3810; }
    r1 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd8s((r1 + 0x30u));
    r1 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_003b382c; }
L_003b3810:;
    s[0] = s[18];
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = _cfg_rd32((sp + 0x10cu));
    r0 = s[0];
    r0 = (r0) + (r1);
L_003b382c:;
    r2 = 0x1u;
    _cfg_wr8((r8 + r4), r2);
    r2 = (sp) + (0x58u);
    r12 = (sp) + (0x40u);
    _cfg_wr32((r2 + (r4 << 2u)), r0);
    r2 = (sp) + (0x68u);
    r3 = 0x6au;
    _cfg_wr32((r2 + (r4 << 2u)), r6);
    r1 = _cfg_rd16s((r5 + 0x8u));
    r2 = (sp) + (0x30u);
    _cfg_wr32((r2 + (r4 << 2u)), r1);
    r2 = _cfg_rd16s((r5 + 0xau));
    r5 = (r2) + (r6);
    _cfg_wr32((r12 + (r4 << 2u)), r2);
    r2 = (sp) + (0xc0u);
    _cfg_wr32((r2 + (r4 << 2u)), r9);
    r2 = (sp) + (0xd8u);
    _cfg_wr32((r2 + (r4 << 2u)), r10);
    _cfg_wr32((sp + 0x4u), r3);
    r3 = (r1) + (r0);
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x7u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_003b3890:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b3780; }
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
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
    if (Z) { goto L_003b38ec; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_003b38ec:;
    r4 = 0x0u;
    r11 = (sp) + (0x30u);
    r9 = (sp) + (0x40u);
L_003b38f8:;
    r0 = _cfg_rd8((r8 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b3978; }
    r0 = (sp) + (0x68u);
    r1 = (sp) + (0x58u);
    r6 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r5 = _cfg_rd32((r1 + (r4 << 2u)));
    r10 = 0x6au;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd32((r11 + (r4 << 2u)));
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x8u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r2 = 0x9u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd32((r11 + (r4 << 2u)));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    goto L_003b3970;
L_003b3970:;
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_003b3978:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b38f8; }
    r0 = 0x0u;
    _cfg_wr32((sp + 0xb8u), r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x7u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xd4u), r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x1du;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = 0x0u;
    r10 = 0x1u;
    _cfg_wr32((sp + 0x18u), r0);
L_003b39b4:;
    r0 = _cfg_rd8((r8 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b3ad8; }
    r0 = (sp) + (0x58u);
    r1 = (r7) + ((r4 << 2u));
    r9 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = (sp) + (0x68u);
    r1 = (r1) + (0xd000u);
    r6 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = (sp) + (0xd8u);
    r1 = (r1) + (0x570u);
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    r11 = (~(0x0u));
    _cfg_wr32((sp + 0x54u), r0);
    r0 = (sp) + (0xc0u);
    r5 = _cfg_rd32(r1);
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003b3a10; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r2 = _cfg_rd16((r0 + 0x72u));
    /* nop/hint */
    goto L_003b3a1c;
L_003b3a10:;
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r2 = _cfg_rd16((r0 + 0x44u));
L_003b3a1c:;
    r1 = 0x0u;
    r0 = 0x1u;
L_003b3a24:;
    _cfg_logic_f((r2) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r10 << (r0 & 31u)))), N, Z);
    if (Z) { goto L_003b3a4c; }
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x1u); }
    if (!Z) { goto L_003b3a4c; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_002b0788(r0, r1, r2, r3);
    r11 = r0;
    /* nop/hint */
    goto L_003b3a58;
L_003b3a4c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (N != V) { goto L_003b3a24; }
L_003b3a58:;
    r0 = _cfg_rd32((sp + 0xb8u));
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    if (Z) { goto L_003b3a70; }
    r0 = r11;
    _cfg_wr32((sp + 0xb8u), r11);
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_003b3a70:;
    r0 = _cfg_rd32((sp + 0xd4u));
    r1 = (sp) + (0x30u);
    r1 = _cfg_rd32((r1 + (r4 << 2u)));
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = (sp) + (0x40u);
    r5 = (r1) + (r9);
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    r3 = _cfg_rd16s((r2 + 0x2u));
    r2 = _cfg_rd16s(r2);
    _cfg_wr32(sp, r10);
    r12 = (r0) + (r6);
    { u32 _a = (sp + 0xcu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = (sp) + (0x4u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = _cfg_rd32((sp + 0x18u));
    r3 = _cfg_rd32((sp + 0x18u));
    r2 = _cfg_rd16s((r2 + 0xau));
    r3 = _cfg_rd16s((r3 + 0x8u));
    r0 = (r0) + (r2);
    r2 = (r0) + (r6);
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = (r1) + (r3);
    r1 = (r1) + (r9);
    r3 = 0x6du;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0031ed1c(r0, r1, r2, r3);
L_003b3ad8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b39b4; }
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[20] = 0x3e947ae1u;
    r11 = 0x0u;
L_003b3af0:;
    r0 = (sp) + (0x50u);
    r0 = _cfg_rd8((r0 + r11));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b3c3c; }
    r0 = (sp) + (0xc0u);
    s[0] = s[20];
    r8 = _cfg_rd32((r0 + (r11 << 2u)));
    r0 = (sp) + (0x68u);
    r6 = _cfg_rd32((r0 + (r11 << 2u)));
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = (sp) + (0x30u);
    r3 = _cfg_rd32((sp + 0x10cu));
    r2 = _cfg_rd32((r0 + (r11 << 2u)));
    r0 = (sp) + (0x40u);
    r5 = 0x0u;
    r1 = _cfg_rd32((r0 + (r11 << 2u)));
    r4 = 0x1u;
    r0 = s[0];
    r10 = (r1) + (r6);
    r0 = (r0) + (r3);
    r9 = (r0) + (r2);
L_003b3b50:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003b3b68; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    /* nop/hint */
    goto L_003b3b74;
L_003b3b68:;
    r0 = r8;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x44u));
L_003b3b74:;
    r1 = 0x1u;
    _cfg_logic_f((r0) & ((((r4 & 0xFFu) >= 32u) ? 0u : (r1 << (r4 & 31u)))), N, Z);
    if (Z) { goto L_003b3be4; }
    r0 = 0x11eu;
    r1 = (r0) + ((r5 << 1u));
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = 0x24u;
    r1 = (r1) + (r10);
    r0 = (r0) + (r9);
    r0 = __h18_call_00288aac(r0, r1, r2, r3);
    r0 = 0x11du;
    r1 = (r0) + ((r5 << 1u));
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0x24u;
    r2 = (r1) + (r10);
    r1 = (r0) + (r9);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r0 = __h18_call_002889f8(r0, r1, r2, r3);
    r0 = (r5) + (0x1u);
    r5 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (C) { goto L_003b3bf0; }
L_003b3be4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_003b3b50; }
L_003b3bf0:;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!C || Z) { goto L_003b3c3c; }
    r8 = (r7) + ((r11 << 2u));
    r4 = (r8) + (0xd000u);
    r4 = (r4) + (0x560u);
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x30u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (N != V) { goto L_003b3c3c; }
    r8 = (r8) + (0xd000u);
    r8 = (r8) + (0x570u);
    r1 = r5;
    r0 = _cfg_rd32(r8);
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r8, r1);
    _cfg_wr32(r4, r0);
L_003b3c3c:;
    r11 = (r11) + (0x1u);
    (void)_cfg_sub_f(r11, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b3af0; }
    r4 = 0x0u;
    r11 = (sp) + (0x30u);
    r9 = (sp) + (0x40u);
    r10 = (sp) + (0x50u);
    r8 = (sp) + (0x58u);
L_003b3c5c:;
    r0 = _cfg_rd8((r10 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b3c9c; }
    r0 = (sp) + (0x68u);
    r1 = _cfg_rd32((r9 + (r4 << 2u)));
    r6 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r8 + (r4 << 2u)));
    r2 = 0x6fu;
    r1 = (r1) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32((r11 + (r4 << 2u)));
    r2 = 0x2u;
    r3 = (r1) + (r0);
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = r2;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_003b3c9c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b3c5c; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x1eu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[17] = 0x3f0ccccdu;
    s[19] = 0x0u;
    r5 = r0;
    r4 = 0x0u;
L_003b3cc4:;
    r0 = _cfg_rd8((r10 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b3d84; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b3ed4; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    /* nop/hint */
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x3b3d04u) + (0x1b8u);
    r0 = (sp) + (0x78u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_003b3d08:;
    r0 = (sp) + (0x58u);
    r1 = 0x1u;
    r8 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = (sp) + (0x68u);
    r6 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = (sp) + (0x78u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0xcu));
    r2 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r12 = _cfg_rd32((r11 + (r4 << 2u)));
    r1 = _cfg_rd16s(r1);
    s[4] = s[16];
    s[3] = s[19];
    r0 = (r1) - (r0);
    r1 = _cfg_rd32((r9 + (r4 << 2u)));
    r0 = (r0) + ((r0 >> 31u));
    s[2] = s[17];
    r1 = (r1) + (r2);
    r0 = (r8) + (_cfg_asr32(r0, 1u));
    r2 = (r12) + (r3);
    r1 = (r1) + (r6);
    r0 = (r0) + (r2);
    s[1] = r1;
    s[0] = r0;
    r2 = (sp) + (0x78u);
    r1 = (~(0x0u));
    r0 = 0x1u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_003b3d84:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b3cc4; }
    r4 = 0x0u;
L_003b3d94:;
    r0 = _cfg_rd8((r10 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b3f58; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b3ef8; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r4);
    r5 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r5 + 0x7u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r5 + 0x7u));
    r0 = _cfg_rd8((r0 + 0x48u));
    r8 = (r1) + (0x1u);
L_003b3dc8:;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = (sp) + (0x68u);
    r2 = 0x10u;
    r6 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = (sp) + (0x58u);
    r5 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r1 = (r0) + (r6);
    r0 = 0x74u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r11 + (r4 << 2u)));
    r1 = _cfg_rd32((sp + 0x2cu));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32((r9 + (r4 << 2u)));
    r0 = 0x74u;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) + (r6);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r11 + (r4 << 2u)));
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = 0xfu;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r7) + ((r8 << 1u));
    r0 = (r0) + (0xd400u);
    r0 = _cfg_rd16s((r0 + 0x9au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003b3e60; }
    r0 = (r7) + (r8);
    r0 = (r0) + (0xd500u);
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = _cfg_rd8s((r0 + 0x30u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003b3f0c; }
L_003b3e60:;
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r8 = 0x74u;
    r2 = 0x18u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd32((r11 + (r4 << 2u)));
    r1 = _cfg_rd32((sp + 0x2cu));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r2 = 0x19u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd32((r11 + (r4 << 2u)));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    goto L_003b3ec0;
L_003b3ec0:;
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b3f58;
L_003b3ed4:;
    /* nop/hint */
    r0 = __h18_call_002bd3ec(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x3b3ee8u) - (0x2cu);
    r0 = (sp) + (0x78u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b3d08;
L_003b3ef8:;
    r8 = 0x0u;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x76u));
    /* nop/hint */
    goto L_003b3dc8;
L_003b3f0c:;
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r8 = 0x74u;
    r2 = 0x16u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd32((r11 + (r4 << 2u)));
    r1 = _cfg_rd32((sp + 0x2cu));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r2 = 0x17u;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd32((r11 + (r4 << 2u)));
    r1 = _cfg_rd32((sp + 0x2cu));
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_003b3f58:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b3d94; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x27u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0xffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r4 = 0x0u;
    r8 = 0x2u;
L_003b3f84:;
    r0 = _cfg_rd8((r10 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b401c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b409c; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r4);
    r6 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r6 + 0x7u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r6 + 0x7u));
    r0 = _cfg_rd8((r0 + 0x48u));
    r6 = (r1) + (0x1u);
L_003b3fb8:;
    r3 = 0xd49au;
    r1 = (r7) + ((r6 << 1u));
    r6 = (sp) + (0x68u);
    r12 = (0x3b3fccu) + (0x2ccu);
    r3 = _cfg_rd16s((r1 + r3));
    r1 = (sp) + (0x58u);
    r6 = _cfg_rd32((r6 + (r4 << 2u)));
    r1 = _cfg_rd32((r1 + (r4 << 2u)));
    r0 = (r0) + (r3);
    r3 = (sp) + (0x4u);
    r2 = 0x79u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32(sp, r8);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r12 = _cfg_rd32((r11 + (r4 << 2u)));
    r0 = (r0) + (r2);
    r3 = (r3) + (r12);
    r2 = (r0) + (r6);
    r1 = (r1) + (r3);
    r3 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_003b401c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b3f84; }
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x25u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x72e027ffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r4 = 0x0u;
    r8 = (r7) + (0xd400u);
    r9 = (r7) + (0xd000u);
L_003b4050:;
    r0 = _cfg_rd8((r10 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b4180; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b40b0; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r4);
    r6 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r6 + 0x7u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r6 + 0x7u));
    r6 = (r1) + (0x1u);
    r1 = (r7) + (r6);
    r1 = (r1) + (0xd400u);
    r1 = _cfg_rd8((r1 + 0xfeu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b40ec; }
L_003b4094:;
    r0 = 0x0u;
    goto L_003b4124;
L_003b409c:;
    r6 = 0x0u;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x76u));
    /* nop/hint */
    goto L_003b3fb8;
L_003b40b0:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd8((r8 + 0xfeu));
    r0 = _cfg_rd8((r0 + 0x76u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003b4094; }
    r1 = _cfg_rd16s((r8 + 0x9au));
    r0 = (r0) + (r1);
    r0 = __h18_call_002961cc(r0, r1, r2, r3);
    r1 = (r9) + (0x3a0u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 >> 12u);
    r1 = (r1) | ((r2 << 20u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    goto L_003b4124;
L_003b40ec:;
    r2 = (r7) + ((r6 << 1u));
    r2 = (r2) + (0xd400u);
    r1 = _cfg_rd8((r0 + 0x48u));
    r2 = _cfg_rd16s((r2 + 0x9au));
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = (r1) + (r2);
    r0 = __h18_call_00295f04(r0, r1, r2, r3);
    r1 = (r7) + ((r6 << 3u));
    r2 = (r1) + (0xd000u);
    r2 = (r2) + (0x3a0u);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1 >> 12u);
    r1 = (r1) | ((r2 << 20u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
L_003b4124:;
    r2 = (sp) + (0x68u);
    r1 = (sp) + (0x58u);
    r6 = _cfg_rd32((r2 + (r4 << 2u)));
    r1 = _cfg_rd32((r1 + (r4 << 2u)));
    r3 = 0x7u;
    lr = (sp) + (0x4u);
    _cfg_wr32((sp + 0xcu), r0);
    r12 = (0x3b4148u) + (0x150u);
    r2 = 0x79u;
    _cfg_wr32(sp, r3);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (sp) + (0x40u);
    r2 = _cfg_rd16s((r5 + 0xau));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    r3 = _cfg_rd32((r11 + (r4 << 2u)));
    r12 = _cfg_rd16s((r5 + 0x8u));
    r0 = (r0) + (r2);
    r2 = (r0) + (r6);
    r3 = (r3) + (r12);
    r1 = (r1) + (r3);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_003b4180:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b4050; }
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x11u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[18] = s[16];
    s[17] = 0x3e000000u;
    r4 = 0x0u;
    _cfg_wr32((sp + 0x18u), r0);
L_003b41ac:;
    r0 = _cfg_rd8((r10 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b4340; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_003b41d8; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    r5 = (r0) + (0x1u);
L_003b41d8:;
    r0 = (r7) + (r5);
    r9 = (r0) + (0xd400u);
    r0 = (sp) + (0x68u);
    r1 = (sp) + (0x58u);
    r6 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd8((r9 + 0xfeu));
    r8 = _cfg_rd32((r1 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b42a8; }
    r1 = (sp) + (0x40u);
    r0 = 0x79u;
    r1 = _cfg_rd32((r1 + (r4 << 2u)));
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x14u;
    r1 = (r1) + (r6);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r11 + (r4 << 2u)));
    r1 = _cfg_rd32((sp + 0x2cu));
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r7) + ((r5 << 1u));
    r0 = (r0) + (0xd400u);
    r0 = _cfg_rd16s((r0 + 0xccu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N == V) { goto L_003b4250; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_003b4250:;
    r0 = (sp) + (0x40u);
    r2 = 0x15u;
    r1 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = 0x7eu;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) + (r6);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r11 + (r4 << 2u)));
    r1 = _cfg_rd32((sp + 0x2cu));
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[18];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b42f8;
L_003b42a8:;
    r0 = _cfg_rd32((sp + 0x18u));
    r2 = (r7) + ((r5 << 1u));
    r2 = (r2) + (0xd400u);
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (sp) + (0x40u);
    r2 = _cfg_rd16s((r2 + 0x68u));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    r1 = _cfg_rd16s((r1 + 0x2u));
    _cfg_wr32((sp + 0x4u), r2);
    r3 = (r0) + (r6);
    r0 = 0x79u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32(sp, r3);
    r0 = _cfg_rd32((r11 + (r4 << 2u)));
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x11u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
L_003b42f8:;
    r0 = _cfg_rd8((r9 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003b4340; }
    r0 = (sp) + (0x40u);
    r1 = 0x7eu;
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    r2 = 0x3u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r7) + ((r5 << 1u));
    r0 = (r0) + (0xd400u);
    r1 = _cfg_rd32((r11 + (r4 << 2u)));
    r0 = _cfg_rd16s((r0 + 0x68u));
    r0 = (r0) + (r1);
    r3 = (r0) + (r8);
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_003b4340:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b41ac; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x11u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = 0x0u;
L_003b435c:;
    r0 = (sp) + (0x50u);
    r0 = _cfg_rd8((r0 + r9));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b43f4; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003b438c; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r9);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    r0 = (r0) + (0x1u);
L_003b438c:;
    r1 = (sp) + (0x58u);
    r0 = (r7) + ((r0 << 2u));
    r10 = _cfg_rd32((r1 + (r9 << 2u)));
    r8 = (r0) + (0x3400u);
    r5 = 0x0u;
    r4 = 0x1u;
    r8 = (r8) + (0x1b4u);
    r11 = ((r9 << 3u)) - (r9);
L_003b43ac:;
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C) { goto L_003b43dc; }
    s[0] = r10;
    r0 = (r11) + (r5);
    r0 = (r0) + (0x1eu);
    r0 = ((r0 << 3u)) - (r0);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = (r0) + ((r0 << 2u));
    r0 = (r7) + ((r0 << 2u));
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_003b43dc:;
    r0 = 0xf4240u;
    r1 = (r4) + ((r4 << 2u));
    r5 = (r5) + (0x1u);
    r4 = (r1 << 1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N != V) { goto L_003b43ac; }
L_003b43f4:;
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r9, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b435c; }
    r8 = 0x0u;
    r4 = r8;
    r9 = (sp) + (0x50u);
L_003b440c:;
    r0 = _cfg_rd8((r9 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b44d0; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_003b4438; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    r5 = (r0) + (0x1u);
L_003b4438:;
    r0 = (r7) + (r5);
    r0 = (r0) + (0xd400u);
    r1 = (sp) + (0x58u);
    r0 = _cfg_rd8((r0 + 0xfeu));
    r10 = _cfg_rd32((r1 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b44d0; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003b44ac; }
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r11 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r11 = (r11) + (0x1000u);
    r11 = (r11) + (0x2acu);
    r1 = _cfg_rd32(r11);
    r1 = (r11) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r11 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_003b44ac; }
    r1 = _cfg_rd32((r11 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r11 + 0x18u), r0);
L_003b44ac:;
    s[0] = r10;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r7) + ((r0 << 2u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x3d8u);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r8 = (r8) + (0x1u);
L_003b44d0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b440c; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b4534; }
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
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
    if (Z) { goto L_003b4534; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_003b4534:;
    r4 = 0x0u;
    r11 = 0xceu;
L_003b453c:;
    r0 = _cfg_rd8((r9 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b4664; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = (r4) + (0x30u);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r5 = r0;
    if (Z) { goto L_003b48a4; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r4);
    r8 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r8 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003b4664; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r8 + 0x7u));
    r0 = _cfg_rd8((r0 + 0x48u));
    r8 = (r1) + (0x1u);
L_003b4588:;
    r1 = (sp) + (0x68u);
    r2 = (r7) + ((r8 << 1u));
    r6 = _cfg_rd32((r1 + (r4 << 2u)));
    r1 = (r2) + (0xd400u);
    r2 = _cfg_rd16s((r1 + 0x9au));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003b45b8; }
    r2 = (r7) + (r8);
    r2 = (r2) + (0xd500u);
    r2 = _cfg_rd8s((r2 + 0x30u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_003b4664; }
L_003b45b8:;
    r0 = _cfg_rd16s((r1 + 0xccu));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003b48b8; }
    r0 = (r7) + (r8);
    r0 = (r0) + (0xd400u);
    r0 = _cfg_rd8((r0 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[16] = s[19]; }
    if (Z) { goto L_003b48f0; }
L_003b45e0:;
    s[0] = s[16];
L_003b45e4:;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    s[0] = s[20];
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = _cfg_rd32((sp + 0x10cu));
    r10 = (r10) + (r6);
    r0 = (r0) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = s[0];
    r8 = (r1) + (r2);
    r3 = (r0) + (r8);
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x1bu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0x1cu;
    r0 = (r0) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32((sp + 0x2cu));
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[18];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_003b4664:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b453c; }
    r0 = 0x44ea00u;
    s[0] = s[21];
    r11 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = _cfg_rd32((sp + 0x10cu));
    s[20] = s[18];
    s[17] = s[19];
    s[21] = 0x3d800000u;
    r5 = (r7) + (0x3400u);
    r4 = 0x0u;
    r5 = (r5) + (0x12cu);
    r0 = s[0];
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = (r7) + (0x3400u);
    r0 = (r0) + (0x144u);
    _cfg_wr32((sp + 0x54u), r0);
L_003b46bc:;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003b49e4; }
    if (!Z) { goto L_003b46dc; }
    r0 = _cfg_rd32((sp + 0x54u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_003b49d8; }
L_003b46dc:;
    r9 = (r7) + ((r4 << 2u));
    _cfg_wr32((sp + 0xe8u), r9);
    r9 = (r9) + (0x3400u);
    r9 = (r9) + (0x218u);
    r0 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b49d8; }
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r7) + ((r0 << 2u));
    r8 = (r0) + (0x2c00u);
    r8 = (r8) + (0x184u);
    _cfg_wr32((sp + 0xecu), r0);
    r0 = r8;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r10 = r0;
    r0 = r8;
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[18] = s[0];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = (r4) + (0x47u);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x1cu));
    r1 = 0x6au;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r10 = (r10) + (r2);
    r1 = _cfg_rd32((sp + 0x2cu));
    r3 = (r0) + (r10);
    r2 = 0x3eu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x3b4788u) + (0x2b0u);
    r0 = (sp) + (0x78u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x43u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r6);
    r0 = (r0) + (r3);
    r0 = (r0) + (r10);
    s[1] = r1;
    s[0] = r0;
    s[2] = s[17];
    s[4] = s[18];
    r1 = 0x323232ffu;
    r2 = (sp) + (0x78u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = s[2];
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x42u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd16s((r8 + 0xau));
    r1 = _cfg_rd16s((r3 + 0xau));
    r2 = _cfg_rd16s((r8 + 0x8u));
    r3 = _cfg_rd16s((r3 + 0x8u));
    r0 = (r0) + (r1);
    r12 = _cfg_rd32(r9);
    r1 = (r2) + (r3);
    r2 = (r0) + (r6);
    r1 = (r1) + (r10);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r3 = 0x6fu;
    r0 = __h18_call_002be548(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x46u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xe8u));
    r3 = (0x3b4844u) + (0x1fcu);
    r2 = 0x6fu;
    r1 = (r1) + (0x3000u);
    r1 = (r1) + (0x630u);
    s[0] = _cfg_rd32(r1);
    r1 = 0x3u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr32((sp + 0xcu), s[0]);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r6);
    r0 = (r0) + (r3);
    r1 = (r0) + (r10);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    /* nop/hint */
    r0 = __h18_call_0025b920(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003b4908; }
    goto L_003b49d4;
L_003b48a4:;
    r8 = 0x0u;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x76u));
    /* nop/hint */
    goto L_003b4588;
L_003b48b8:;
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N == V) { goto L_003b48f0; }
    s[0] = r0;
    r2 = (0x0u) - (r0);
    r1 = 0x14u;
    r10 = (r1) + ((r2 << 1u));
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (N != V) { r10 = 0x0u; }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = s[16];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { goto L_003b48f4; }
    goto L_003b45e0;
L_003b48f0:;
    s[16] = s[18];
L_003b48f4:;
    r0 = (r7) + (0x3f4u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    goto L_003b45e4;
L_003b4908:;
    r0 = _cfg_rd32((sp + 0xecu));
    r0 = (r0) + (0x3100u);
    r0 = _cfg_rd16s((r0 + 0xb6u));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (N != V) { goto L_003b49d4; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = (r4) + (0x4du);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0xe8u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x148u);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_asr32(r0, 31u);
    r1 = (r0) + ((r1 >> 27u));
    r1 = (r1) & ~(0x1fu);
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003b4964; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    goto L_003b4978;
L_003b4964:;
    r0 = (r0) - (0x10u);
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[20];
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[21])));
L_003b4978:;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0xau));
    r1 = 0x74u;
    r2 = 0x3fu;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r1 = _cfg_rd32((sp + 0x2cu));
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0xau));
    r1 = 0x79u;
    r2 = 0x40u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r1 = _cfg_rd32((sp + 0x2cu));
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_003b49d4:;
    r11 = (r11) + (0x1u);
L_003b49d8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_003b46bc; }
L_003b49e4:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003b4bac; }
    r9 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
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
    if (Z) { goto L_003b4a58; }
    goto L_003b4a48;
L_003b4a48:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_003b4a58:;
    r1 = 0x119u;
    r0 = _cfg_rd32((sp + 0x2cu));
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r11 = r0;
    r4 = 0x0u;
L_003b4a6c:;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003b4b58; }
    if (!Z) { goto L_003b4a8c; }
    r0 = _cfg_rd32((sp + 0x54u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_003b4b4c; }
L_003b4a8c:;
    r0 = (r7) + ((r4 << 2u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x218u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b4b4c; }
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r8 = (r7) + ((r0 << 2u));
    r0 = (r8) + (0x2c00u);
    r0 = (r0) + (0x184u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r10 = r0;
    r0 = (r8) + (0x3000u);
    r0 = (r0) + (0x158u);
    _cfg_wr32(sp, r0);
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = (r4) + (0x47u);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r11 + 0xcu));
    r2 = (r8) + (0x3000u);
    r3 = _cfg_rd32((sp + 0x1cu));
    s[1] = _cfg_rd32((r2 + 0x17cu));
    r1 = _cfg_rd16s((r1 + 0x2u));
    r2 = _cfg_rd16((r0 + 0xau));
    s[1] = _cfg_u32(_cfg_f32(s[20]) - _cfg_f32(s[1]));
    s[0] = r1;
    r0 = _cfg_rd16((r0 + 0x8u));
    r3 = (r3) + (r10);
    r0 = (r0) + (r3);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    r1 = (r1) + (r6);
    r1 = (r1) + (r2);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002b2808(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = s[17];
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_003b4b4c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_003b4a6c; }
L_003b4b58:;
    s[0] = s[20];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r4 = _cfg_rd32(r9);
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
    if (Z) { goto L_003b4bac; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_003b4bac:;
    sp = (sp) + (0xf0u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    sp = (sp) + (0xcu);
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

s32 Ui_ShopInventoryCatalog(ShopCatalogWork* work, u32 confirm_buy) {
    return static_cast<s32>(__h18_lift_003b35a8(static_cast<u32>(reinterpret_cast<uintptr_t>(work)), confirm_buy, 0u, 0u));
}
#if 0
// Original partial readable draft retained for reconstruction; not compiled.
s32 Ui_ShopInventoryCatalog(ShopCatalogWork* work, u32 confirm_buy) {
    if (work == nullptr) {
        return 0;
    }

    // Shop Catalog Transaction Calculator:
    // 1. Applies Burroughs Haggler discount multipliers.
    // 2. Verifies player Macca reserves against total cost.
    // 3. Executes transfer of purchased goods into inventory pockets.
    u32 total_cost = work->discounted_price * work->quantity_to_buy;
    if (confirm_buy == 1) {
        if (work->player_macca >= total_cost) {
            work->player_macca -= total_cost;
            return 1; // Purchase completed
        }
        return 0; // Not enough Macca
    }

    return 0;
}
#endif

} // namespace smt4::shop
