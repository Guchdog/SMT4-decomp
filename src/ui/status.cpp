#include "ui/status.h"
#include "engine/asd_texture.h"
#include <cstring>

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

extern "C" u32 __h18_call_0020fe84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020fe84"); // 0x0020fe84
extern "C" u32 __h18_call_00293ca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293ca8"); // 0x00293ca8
extern "C" u32 __h18_call_00293d04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293d04"); // 0x00293d04
extern "C" u32 __h18_call_00293d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsNotTransitioning"); // 0x00293d2c
extern "C" u32 __h18_call_00293d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_GetActiveMode"); // 0x00293d50
extern "C" u32 __h18_call_00293d64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_HandleLRPrompt"); // 0x00293d64
extern "C" u32 __h18_call_00293e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_GetStatusMode"); // 0x00293e30
extern "C" u32 __h18_call_00293e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_UpdateAffinityTable"); // 0x00293e4c
extern "C" u32 __h18_call_00294054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294054"); // 0x00294054
extern "C" u32 __h18_call_002940ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002940ac"); // 0x002940ac
extern "C" u32 __h18_call_0029411c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029411c"); // 0x0029411c
extern "C" u32 __h18_call_00294180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294180"); // 0x00294180
extern "C" u32 __h18_call_002941b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002941b4"); // 0x002941b4
extern "C" u32 __h18_call_0029423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029423c"); // 0x0029423c
extern "C" u32 __h18_call_00294334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294334"); // 0x00294334
extern "C" u32 __h18_call_00294568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00294568"); // 0x00294568
extern "C" u32 __h18_call_002946f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002946f4"); // 0x002946f4
extern "C" u32 __h18_call_00294848(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294848"); // 0x00294848
extern "C" u32 __h18_call_00294a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294a64"); // 0x00294a64
extern "C" u32 __h18_call_00294a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294a98"); // 0x00294a98
extern "C" u32 __h18_call_00294ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294ad8"); // 0x00294ad8
extern "C" u32 __h18_call_00295010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetCalculatedScale"); // 0x00295010
extern "C" u32 __h18_call_002950bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002950bc"); // 0x002950bc
extern "C" u32 __h18_call_00295208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295208"); // 0x00295208
extern "C" u32 __h18_call_00295284(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295284"); // 0x00295284
extern "C" u32 __h18_call_00295300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295300"); // 0x00295300
extern "C" u32 __h18_call_0029538c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029538c"); // 0x0029538c
extern "C" u32 __h18_call_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295b9c"); // 0x00295b9c
extern "C" u32 __h18_call_00296528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00296528"); // 0x00296528
extern "C" u32 __h18_call_00297920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297920"); // 0x00297920
extern "C" u32 __h18_call_0029b0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029b0fc"); // 0x0029b0fc
extern "C" u32 __h18_call_0029bc1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029bc1c"); // 0x0029bc1c
extern "C" u32 __h18_call_0029c70c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsNotState1"); // 0x0029c70c
extern "C" u32 __h18_call_0029c72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsNotState2"); // 0x0029c72c
extern "C" u32 __h18_call_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e468"); // 0x0029e468
extern "C" u32 __h18_call_0029ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ec6c"); // 0x0029ec6c
extern "C" u32 __h18_call_002a0c54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a0c54"); // 0x002a0c54
extern "C" u32 __h18_call_002a0dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0dd4"); // 0x002a0dd4
extern "C" u32 __h18_call_002a0de8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0de8"); // 0x002a0de8
extern "C" u32 __h18_call_002b0788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b0788"); // 0x002b0788
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b8adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8adc"); // 0x002b8adc
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c17d4"); // 0x002c17d4
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10


extern "C" u32 __h18_call_001b0a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001b0a94"); // 0x001b0a94
extern "C" u32 __h18_call_001ee3f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001ee3f8"); // 0x001ee3f8
extern "C" u32 __h18_call_002889f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002889f8"); // 0x002889f8
extern "C" u32 __h18_call_00288aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00288aac"); // 0x00288aac
extern "C" u32 __h18_call_00288ad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00288ad4"); // 0x00288ad4
extern "C" u32 __h18_call_00288b10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00288b10"); // 0x00288b10
extern "C" u32 __h18_call_00289010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00289010"); // 0x00289010
extern "C" u32 __h18_call_00289044(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00289044"); // 0x00289044
extern "C" u32 __h18_call_002890d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002890d0"); // 0x002890d0
extern "C" u32 __h18_call_00289158(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_Destroy"); // 0x00289158
extern "C" u32 __h18_call_00293d64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_HandleLRPrompt"); // 0x00293d64
extern "C" u32 __h18_call_0029ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ec6c"); // 0x0029ec6c
extern "C" u32 __h18_call_002b0908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0908"); // 0x002b0908
extern "C" u32 __h18_call_002b67f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b67f8"); // 0x002b67f8
extern "C" u32 __h18_call_002b68dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b68dc"); // 0x002b68dc
extern "C" u32 __h18_call_002b6f74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b6f74"); // 0x002b6f74
extern "C" u32 __h18_call_002b7118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7118"); // 0x002b7118
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcff0"); // 0x002bcff0
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd258"); // 0x002bd258
extern "C" u32 __h18_call_002bd3ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd3ec"); // 0x002bd3ec
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_002be4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be4dc"); // 0x002be4dc
extern "C" u32 __h18_call_002be548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be548"); // 0x002be548
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002beae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002beae4"); // 0x002beae4
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b94"); // 0x002c0b94
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002d84ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d84ac"); // 0x002d84ac
extern "C" u32 __h18_call_0033d62c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033d62c"); // 0x0033d62c


extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002c32f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c32f8"); // 0x002c32f8
extern "C" u32 __h18_call_002c3344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3344"); // 0x002c3344
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_002d931c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_Init"); // 0x002d931c



extern "C" u32 __h18_call_00293e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_UpdateAffinityTable"); // 0x00293e4c


namespace smt4::ui {

StatusManager g_StatusManager{0, {0, 0, 0}, nullptr}; // 0x0044E140

// External helpers referenced by Status.cpp
extern "C" {
    void* AsdMem_Alloc(u32 align, u32 line, u32 zero_flag, u32 size, u32 flag);     // 0x002c4b84
    void  AsdMem_Zero(void* ptr, u32 size);                                         // 0x002c4b30
    void* AsdTask_CreateCalc(const char* name, u32 prio, u32 a2, u32 a3,
                             void (*cb)(void*), u32 a5, u32 a6);                    // 0x002c5978
    void* AsdTask_CreateDraw(const char* name, u32 prio, u32 a2, u32 a3,
                             void (*cb)(void*), u32 a5, u32 a6, void* parent);      // 0x002c4c00
    s32   UiAnimSprite_GetPosX(const UiAnimSprite* sprite);                         // 0x002bef7c
    s32   UiAnimSprite_GetPosY(const UiAnimSprite* sprite);                         // 0x002bef70
    f32   UiGpu_TransformCoord(void* gpu_state, f32 scale);                         // 0x002ba46c
    void  UiGpu_BeginPass(void* gpu_state);                                         // 0x002c3ba8
    void* UiGpu_SetViewportParams(s32 a0, s32 a1);                                 // 0x002c5f7c
    void  UiGpu_SetAlphaBlend(f32 alpha);                                           // 0x002bf710
    void  UiSprite_DrawPanelDirect(s32 type, s32 id, s32 sub_id, s32 x, s32 y, s32 flag); // 0x002bf460
    void* UiGpu_SetRenderMode(s32 a0, s32 a1, s32 a2);                              // 0x002c5fa4
    void  UiSprite_DrawText(s32 a0, s32 a1, s32 a2, ...);                          // 0x002be77c
    void  UiGpu_EndPass1(void* gpu_state);                                          // 0x002c1b64
    void  UiGpu_EndPass2(void* gpu_state);                                          // 0x002c1abc
    void  UiAnimSprite_UpdateCalc(void* sprite);                                    // 0x002bf9f0
    void  UiStatus_UpdateLayout(void* ptr, s32 mode);                               // 0x0029538c
    void  UiCamp_UpdateNode(void* ptr, s32 mode);                                   // 0x002b9220
    void  UiStatus_SetPanelMode(void* ptr, s32 a1, s32 a2);                         // 0x00296528
    f32   UiStatus_CalcScaleRatio(s32 a0, s32 a1);                                  // 0x00293ca8
    s32   UiMath_ClampVal(s32 a0, s32 a1);                                          // 0x002c6c10
    f32   ui_func_00282f00(f32 a0, f32 a1, f32 a2);                                 // 0x00282f00
    void  engine_func_002c3b48(void* ptr, u32 size);                                // 0x002c3b48
    void  engine_func_002bc828(s32 a0, s32 a1, s32 a2, s32 a3);                     // 0x002bc828
    void  engine_func_002c2210(void* cam, s32 a1);                                  // 0x002c2210
    void  engine_func_002c20a8(void* cam, const f32* pos,
                               const f32* look_at, const f32* up);                  // 0x002c20a8
    void  ui_func_002c1ffc(void* cam, s32 a1, f32 near_z,
                           f32 fov, f32 aspect, f32 ratio);                         // 0x002c1ffc
    void  ui_func_00298fec(void* cam);                                              // 0x00298fec
    void  battle_func_002c1740(void* cam);                                          // 0x002c1740
    void  ui_func_002c1774(void* cam, f32 scale, f32 one);                          // 0x002c1774
    extern u8* g_AsdGpuState;                                                       // 0x0044ea00
}

// DECOMP_FUNC(0x0018f560, 4732)
extern "C" u32 __h18_lift_0018f560(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_CalcTaskCallback");
extern "C" u32 __h18_lift_0018f560(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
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
    r11 = 0x0u;
    r8 = 0x44e140u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x24u);
    r4 = _cfg_rd32((r8 + 0x4u));
    r6 = (r4) + (0x1000u);
    r0 = (r4) + (0x15cu);
    _cfg_wr8((r6 + 0x2ecu), r11);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x1e8u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r7 = (r4) + (0x1e00u);
    r0 = _cfg_rd8((r7 + 0xb4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018f5d4; }
    r0 = (r4) + (0x274u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x300u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x274u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018f5d4; }
    r0 = (r4) + (0x300u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1eb4u; }
    if (!Z) { _cfg_wr8((r0 + r4), r11); }
L_0018f5d4:;
    r0 = _cfg_rd32((r6 + 0x2dcu));
    s[17] = 0x3ccccccdu;
    s[16] = 0x0u;
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    r10 = 0x1u;
    if (!C) { switch (r0) { case 0u: goto L_00190570; case 1u: goto L_0018f614; case 2u: goto L_0018f670; case 3u: goto L_00190570; case 4u: goto L_0018f720; case 5u: goto L_0018fb30; case 6u: goto L_0018fb74; case 7u: goto L_0018fe1c; case 8u: goto L_0018fe78; default: break; } }
    goto L_00190570;
L_0018f614:;
    r0 = 0x1e67u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { _cfg_wr32((r6 + 0x2dcu), r11); }
    if (Z) { _cfg_wr8((r6 + 0x2f2u), r10); }
    if (Z) { goto L_001907bc; }
    r0 = (r4) + (0x400u);
    r1 = 0x1u;
    r0 = (r0) + (0x18u);
    r0 = __h18_call_0029538c(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r1 = 0x0u;
    r0 = (r0) + (0xa4u);
    r0 = __h18_call_0029538c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00190570; }
    r0 = (r4) + (0x530u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r6 + 0x2dcu), r11); }
    if (!Z) { _cfg_wr8((r6 + 0x2f2u), r10); }
    goto L_00190570;
L_0018f670:;
    r9 = 0x1u;
    r5 = 0x6u;
L_0018f678:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x44u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r9 = 0x0u; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x22u, N, Z, C, V);
    if (N != V) { goto L_0018f678; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00190570; }
    r0 = _cfg_rd8((r7 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018f6d0; }
    r0 = 0x1e74u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00295300(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1e7cu; }
    if (!Z) { _cfg_wr8((r0 + r4), r11); }
    if (Z) { goto L_00190570; }
L_0018f6d0:;
    r0 = _cfg_rd8((r7 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018f6f8; }
    r0 = 0x1e74u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00295284(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1e7du; }
    if (!Z) { _cfg_wr8((r0 + r4), r11); }
    if (Z) { goto L_00190570; }
L_0018f6f8:;
    r0 = 0x1e61u;
    r2 = 0x12dcu;
    r1 = (r0) - (0x1u);
    _cfg_wr8((r0 + r4), r11);
    _cfg_wr8((r1 + r4), r11);
    r0 = _cfg_rd32((r8 + 0x4u));
    r1 = 0x3u;
    _cfg_wr32((r0 + 0x10u), r11);
    _cfg_wr32((r2 + r0), r1);
    goto L_00190570;
L_0018f720:;
    r0 = 0x1e7du;
    r9 = (r4) + (0x1c00u);
    r9 = (r9) + (0x27cu);
    r7 = (r4) + (0x1200u);
    _cfg_wr8(r9, r11);
    _cfg_wr8((r0 + r4), r11);
    r0 = _cfg_rd32((r6 + 0x2e0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0xe60u);
    if (Z) { _cfg_wr8(r0, r11); }
    if (!Z) { _cfg_wr8(r0, r10); }
    r0 = _cfg_rd16s((r7 + 0xfcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018f768; }
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
    _cfg_wr16((r7 + 0xfcu), r11);
L_0018f768:;
    r0 = _cfg_rd16s((r7 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018f790; }
    r5 = (r4) + (0x1c00u);
    r5 = (r5) + (0x274u);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018f790; }
    r0 = __h18_call_00295208(r0, r1, r2, r3);
    _cfg_wr32(r5, r11);
L_0018f790:;
    r0 = 0x1e67u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_0018f7d8; }
    r5 = (r4) + (0x1300u);
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = _cfg_rd16(r5);
    _cfg_wr32(sp, r1);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018fa68; }
    r1 = _cfg_rd8((r0 + 0xa5u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0018fa68; }
    goto L_0018fa90;
L_0018f7d8:;
    r0 = 0x1ea0u;
    _cfg_wr32((r0 + r4), r11);
    r0 = 0x0u;
    r0 = __h18_call_002950bc(r0, r1, r2, r3);
    r0 = 0x1ea4u;
    _cfg_wr8((r0 + r4), r11);
    r0 = __h18_call_00295010(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f81c; }
    r0 = __h18_call_002b8adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f880; }
L_0018f81c:;
    s[2] = s[16];
    r0 = 0x96u;
    r2 = 0x82u;
    r1 = 0x1eu;
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r2);
    s[6] = s[2];
    s[5] = s[2];
    s[4] = s[2];
    s[3] = s[2];
    r2 = 0xc8u;
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    s[8] = 0x3fc00000u;
    s[7] = 0x41f00000u;
    s[1] = 0xbf000000u;
    s[0] = 0x42b40000u;
    r3 = 0x82u;
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00294ad8(r0, r1, r2, r3);
L_0018f880:;
    s[0] = 0x3c449ba6u;
    r0 = (r4) + (0x1c00u);
    s[1] = 0x43af0000u;
    _cfg_wr32((r0 + 0x29cu), s[0]);
    _cfg_wr32((r0 + 0x294u), s[1]);
    r0 = (r4) + (0x1c00u);
    s[2] = 0x3f99999au;
    s[3] = 0x40a9999au;
    s[4] = 0x3f000000u;
    r0 = (r0) + (0x284u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    }
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    r5 = (r4) + (0x1e80u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r5, r0);
    r0 = (~(0x0u));
    _cfg_wr16((r7 + 0xfeu), r0);
    if (Z) { goto L_0018f93c; }
    r0 = 0x0u;
    r0 = __h18_call_0029bc1c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_0029b0fc(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0x2u), r11);
    /* nop/hint */
    goto L_0018f990;
L_0018f93c:;
    r0 = 0x100u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018f95c; }
    r0 = __h18_call_00294a98(r0, r1, r2, r3);
    r1 = 0x420420u;
    _cfg_wr32(r0, r1);
L_0018f95c:;
    _cfg_wr32(r5, r0);
    r1 = 0x7u;
    _cfg_wr8((r8 + 0x2u), r10);
    r0 = __h18_call_00294a64(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018f990; }
    r1 = 0x0u;
    r0 = (0x18f990u) + (0x30cu);
    r0 = __h18_call_002a0c54(r0, r1, r2, r3);
L_0018f990:;
    s[0] = s[16];
    _cfg_wr32((r6 + 0x2f8u), r11);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    s[1] = s[0];
    r0 = __h18_call_0020fe84(r0, r1, r2, r3);
    r0 = 0x1ea8u;
    r1 = _cfg_rd32((r0 + r4));
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018f9d8; }
    r2 = ((r1) & 0xFFFFu);
    r3 = 0x7u;
    r1 = 0x0u;
    r0 = __h18_call_00294848(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018f9e4;
L_0018f9d8:;
    r2 = 0x7u;
    r1 = 0x0u;
    r0 = __h18_call_002946f4(r0, r1, r2, r3);
L_0018f9e4:;
    r0 = 0x1eacu;
    r1 = _cfg_rd32((r0 + r4));
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018fa14; }
    r2 = ((r1) & 0xFFFFu);
    r3 = 0x7u;
    r1 = 0x1u;
    r0 = __h18_call_00294848(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018fa20;
L_0018fa14:;
    r2 = 0x7u;
    r1 = 0x1u;
    r0 = __h18_call_002946f4(r0, r1, r2, r3);
L_0018fa20:;
    r0 = 0x1eb0u;
    r1 = _cfg_rd32((r0 + r4));
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018fa50; }
    r2 = ((r1) & 0xFFFFu);
    r3 = 0x7u;
    r1 = 0x2u;
    r0 = __h18_call_00294848(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018fae4;
L_0018fa50:;
    r2 = 0x7u;
    r1 = 0x2u;
    r0 = __h18_call_002946f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018fae4;
L_0018fa68:;
    r1 = _cfg_rd32(sp);
    r1 = (r1) + (0x1200u);
    r1 = _cfg_rd8((r1 + 0xedu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018fa9c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018fa90; }
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0018fa9c; }
L_0018fa90:;
    r0 = _cfg_rd16s(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0018fabc; }
L_0018fa9c:;
    r0 = _cfg_rd16s(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    _cfg_wr16((r7 + 0xfcu), r0);
    if (!Z) { r0 = __h18_call_00294568(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0018fae4;
L_0018fabc:;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xa6u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd16((r0 + 0x88u)); }
    if (Z || (N != V)) { _cfg_wr16((r7 + 0xfeu), r0); }
    if (!Z && (N == V)) { _cfg_wr16((r7 + 0xfeu), r1); }
    r0 = _cfg_rd16s((r7 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0018fafc; }
L_0018fae4:;
    r0 = _cfg_rd32((r8 + 0x4u));
    r2 = 0x12dcu;
    r1 = 0x6u;
    _cfg_wr32((r0 + 0x10u), r11);
    _cfg_wr32((r2 + r0), r1);
    goto L_00190570;
L_0018fafc:;
    r1 = 0x1u;
    r0 = __h18_call_00294334(r0, r1, r2, r3);
    r1 = 0x1e74u;
    r2 = (r1) + (0x4u);
    _cfg_wr32((r1 + r4), r0);
    _cfg_wr32((r2 + r4), r11);
    _cfg_wr8(r9, r10);
    r0 = _cfg_rd32((r8 + 0x4u));
    r2 = 0x12dcu;
    r1 = 0x5u;
    _cfg_wr32((r0 + 0x10u), r11);
    _cfg_wr32((r2 + r0), r1);
    goto L_00190570;
L_0018fb30:;
    r5 = (r4) + (0x1c00u);
    r5 = (r5) + (0x274u);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_00295300(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190570; }
    r0 = 0x1e7cu;
    r1 = (r0) | (_cfg_asr32(r0, 6u));
    _cfg_wr8((r0 + r4), r11);
    _cfg_wr8((r1 + r4), r10);
    r0 = _cfg_rd32(r5);
    r1 = 0x7u;
    r0 = __h18_call_0029423c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018fae4;
L_0018fb74:;
    r9 = (r4) + (0x1e00u);
    r9 = (r9) + (0x67u);
    r0 = _cfg_rd8(r9);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_0018fbb4; }
    r1 = (r4) + (0x1200u);
    r0 = _cfg_rd16s((r1 + 0xfcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018fc48; }
    r1 = 0x1u;
    r0 = __h18_call_002941b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190570; }
    goto L_0018fc84;
L_0018fbb4:;
    r5 = (r4) + (0x1e80u);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_00297920(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_00294180(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190570; }
    r0 = (r4) + (0x38cu);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    r7 = (r4) + (0x1c00u);
    r1 = sp;
    s[2] = _cfg_rd32((r7 + 0x284u));
    r0 = _cfg_rd32((r7 + 0x288u));
    s[1] = _cfg_rd32((r7 + 0x28cu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), s[1]);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0029411c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r7 + 0x29cu));
    r0 = _cfg_rd32(r5);
    s[2] = s[0];
    s[1] = s[0];
    r0 = __h18_call_002940ac(r0, r1, r2, r3);
    r1 = (r4) + (0x1000u);
    r0 = _cfg_rd32(r5);
    r1 = (r1) + (0xe90u);
    r0 = __h18_call_00294054(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018fc84;
L_0018fc48:;
    r0 = 0x1e74u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018fcc0; }
    r1 = _cfg_rd16s((r1 + 0xfeu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018fc74; }
    r0 = __h18_call_00295284(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190570; }
L_0018fc74:;
    r0 = 0x1e7cu;
    r1 = (r0) | (_cfg_asr32(r0, 6u));
    _cfg_wr8((r0 + r4), r11);
    _cfg_wr8((r1 + r4), r11);
L_0018fc84:;
    r0 = 0x12f2u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0018fce8; }
    goto L_0018fcd4;
L_0018fcc0:;
    r0 = 0x1e7cu;
    r1 = (r0) | (_cfg_asr32(r0, 6u));
    _cfg_wr8((r0 + r4), r11);
    _cfg_wr8((r1 + r4), r11);
    goto L_0018fd5c;
L_0018fcd4:;
    r0 = _cfg_rd8(r9);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0018fcfc; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_0018fcfc; }
L_0018fce8:;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x38cu);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x2f2u), r11);
L_0018fcfc:;
    r0 = _cfg_rd32((r6 + 0x2e0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018fd5c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_0018fd70; }
    r0 = _cfg_rd8(r9);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_0018fd90; }
    r0 = _cfg_rd32((r8 + 0x4u));
    r2 = 0x12dcu;
    r1 = 0x8u;
    _cfg_wr32((r0 + 0x10u), r11);
    _cfg_wr32((r2 + r0), r1);
L_0018fd34:;
    r0 = 0x1e66u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_0018fe08; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (Z) { goto L_0018fe08; }
    goto L_00190570;
L_0018fd5c:;
    r0 = _cfg_rd32((r8 + 0x4u));
    r1 = 0x12dcu;
    _cfg_wr32((r0 + 0x10u), r11);
    _cfg_wr32((r1 + r0), r11);
    goto L_00190570;
L_0018fd70:;
    r0 = _cfg_rd32((r8 + 0x4u));
    r2 = 0x12dcu;
    r1 = 0x4u;
    _cfg_wr32((r0 + 0x10u), r11);
    _cfg_wr32((r2 + r0), r1);
    r0 = 0x8u;
    _cfg_wr32((r6 + 0x2e0u), r0);
    goto L_00190570;
L_0018fd90:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r1 = 0x0u;
    r7 = r0;
    _cfg_wr8((r0 + 0x85u), r1);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x2d4u);
    r1 = 0x0u;
    r5 = r0;
    _cfg_wr8((r0 + 0x85u), r1);
    r1 = 0x0u;
    r0 = (r4) + (0x760u);
    _cfg_wr8((r0 + 0x85u), r1);
    r2 = 0x0u;
    r1 = 0x8u;
    r0 = r7;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x9u;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = (r4) + (0x760u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    r2 = 0x12dcu;
    r1 = 0x7u;
    _cfg_wr32((r0 + 0x10u), r11);
    _cfg_wr32((r2 + r0), r1);
    goto L_0018fd34;
L_0018fe08:;
    _cfg_wr32((r6 + 0x2e8u), r10);
    r0 = __h18_call_00293e4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00190570;
L_0018fe1c:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190570; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190570; }
    r0 = (r4) + (0x760u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190570; }
    r0 = _cfg_rd32((r8 + 0x4u));
    r2 = 0x12dcu;
    r1 = 0x8u;
    _cfg_wr32((r0 + 0x10u), r11);
    _cfg_wr32((r2 + r0), r1);
    goto L_00190570;
L_0018fe78:;
    r1 = 0x1e63u;
    r0 = (r4) + (0x1e00u);
    r0 = (r0) + (0x67u);
    _cfg_wr32(sp, r0);
    _cfg_wr8((r1 + r4), r11);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0018fea4; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_0018feb4; }
    goto L_00190090;
L_0018fea4:;
    r0 = _cfg_rd8((r7 + 0x65u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00190090; }
    goto L_0018fecc;
L_0018feb4:;
    r0 = _cfg_rd8((r7 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00190090; }
    r0 = _cfg_rd8((r7 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001904bc; }
L_0018fecc:;
    r0 = 0x12feu;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00190090; }
    r0 = 0xeu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    s[18] = 0x3a03126fu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018ff48; }
    r0 = (r4) + (0x1c00u);
    r2 = 0x3cf5c28fu;
    r1 = _cfg_rd32((r0 + 0x29cu));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N == V) { goto L_0018ff24; }
    s[0] = r1;
    r2 = (r4) + (0x1000u);
    r2 = (r2) + (0xea0u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    _cfg_wr32((r0 + 0x29cu), s[0]);
    r1 = _cfg_rd32(r2);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r2, r1);
L_0018ff24:;
    s[0] = _cfg_rd32((r0 + 0x29cu));
    r1 = 0x1e80u;
    s[2] = s[0];
    s[1] = s[0];
    r0 = _cfg_rd32((r1 + r4));
    r0 = __h18_call_002940ac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00295010(r0, r1, r2, r3);
L_0018ff48:;
    r0 = 0xfu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018ffb4; }
    r0 = (r4) + (0x1c00u);
    r2 = 0x3c449ba6u;
    r1 = _cfg_rd32((r0 + 0x29cu));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018ff90; }
    s[0] = r1;
    r2 = (r4) + (0x1000u);
    r2 = (r2) + (0xea0u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    _cfg_wr32((r0 + 0x29cu), s[0]);
    r1 = _cfg_rd32(r2);
    r1 = (r1) - (0x1u);
    _cfg_wr32(r2, r1);
L_0018ff90:;
    s[0] = _cfg_rd32((r0 + 0x29cu));
    r1 = 0x1e80u;
    s[2] = s[0];
    s[1] = s[0];
    r0 = _cfg_rd32((r1 + r4));
    r0 = __h18_call_002940ac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00295010(r0, r1, r2, r3);
L_0018ffb4:;
    r0 = 0xdu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    s[19] = 0x40a00000u;
    s[18] = 0x43b40000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018ffec; }
    r0 = (r4) + (0x1c00u);
    s[0] = _cfg_rd32((r0 + 0x294u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[19]));
    _cfg_wr32((r0 + 0x294u), s[0]);
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18])); }
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0x294u), s[0]); }
L_0018ffec:;
    r0 = 0xcu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190024; }
    r0 = (r4) + (0x1c00u);
    r2 = 0x43b40000u;
    s[0] = _cfg_rd32((r0 + 0x294u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[19]));
    r1 = s[0];
    _cfg_wr32((r0 + 0x294u), s[0]);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18])); }
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0x294u), s[0]); }
L_00190024:;
    r5 = (r4) + (0x1e80u);
    r1 = (r4) + (0x1000u);
    r0 = _cfg_rd32(r5);
    r1 = (r1) + (0xe90u);
    r0 = __h18_call_00294054(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a0de8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_00297920(r0, r1, r2, r3);
    r0 = (r4) + (0x38cu);
    /* nop/hint */
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    r0 = (r4) + (0x1c00u);
    r0 = (r0) + (0x284u);
    r1 = (sp) + (0x4u);
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0x8u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x4u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0029411c(r0, r1, r2, r3);
L_00190090:;
    r0 = _cfg_rd8((r7 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001904bc; }
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001904bc; }
    r0 = __h18_call_00293e30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r6 + 0x2ecu), r0);
    r1 = 0x100016cu;
    if (N != V) { r0 = (~(0x0u)); }
    if (!Z && (N == V)) { _cfg_wr32((r6 + 0x2e8u), r10); }
    r5 = (r4) + (0x1200u);
    if (N != V) { _cfg_wr32((r6 + 0x2e8u), r0); }
    if (Z) { goto L_001900d8; }
    r0 = r1;
    goto L_001902c0;
L_001900d8:;
    r0 = 0x2u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001901ec; }
    r0 = 0x100016du;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_00190174; }
    r0 = _cfg_rd16s((r5 + 0xfcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00190120; }
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0xfcu), r11);
L_00190120:;
    r0 = _cfg_rd16s((r5 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00190150; }
    r9 = (r4) + (0x1c00u);
    r9 = (r9) + (0x274u);
    r0 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00190150; }
    r0 = __h18_call_00295208(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32(r9, r11);
    _cfg_wr16((r5 + 0xfeu), r0);
L_00190150:;
    r0 = _cfg_rd8((r5 + 0xedu));
    r2 = 0x12dcu;
    r1 = 0x4u;
    r0 = (r0) ^ (0x1u);
    _cfg_wr8((r6 + 0x2edu), r0);
    r0 = _cfg_rd32((r8 + 0x4u));
    _cfg_wr32((r0 + 0x10u), r11);
    _cfg_wr32((r2 + r0), r1);
    goto L_001904bc;
L_00190174:;
    r2 = 0x407ca4u;
    s[0] = s[16];
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    s[1] = s[0];
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r6 + 0x2f8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    _cfg_wr32((r6 + 0x2f8u), r0);
    if (N == V) { _cfg_wr32((r6 + 0x2f8u), r11); }
    r1 = _cfg_rd32((r6 + 0x2f8u));
    r0 = 0x1e80u;
    r0 = _cfg_rd32((r0 + r4));
    r1 = _cfg_rd32((sp + (r1 << 2u)));
    r0 = __h18_call_0020fe84(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001904bc;
L_001901ec:;
    r9 = _cfg_rd32((r8 + 0x4u));
    r0 = (r9) + (0x1e00u);
    r1 = _cfg_rd8((r0 + 0x61u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001902c8; }
    r0 = _cfg_rd8((r0 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001902c8; }
    r0 = __h18_call_00293d64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001902c8; }
    r0 = __h18_call_00293d50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00190238; }
    r0 = _cfg_rd32((r9 + 0x14u));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (N != V) { goto L_001902c8; }
L_00190238:;
    /* nop/hint */
    r0 = __h18_call_0029c70c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001902c8; }
    r0 = __h18_call_0029c72c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001902c8; }
    r0 = __h18_call_00293d2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001902c8; }
    r0 = __h18_call_00293d04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001902c8; }
    r1 = 0x0u;
    r0 = 0x8u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001902c8; }
    r0 = __h18_call_00293d64(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x2e4u));
    r1 = (r1) - (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (r0) - (0x1u); }
    _cfg_wr32((r6 + 0x2e4u), r1);
    if (N != V) { _cfg_wr32((r6 + 0x2e4u), r0); }
    r0 = (~(0x0u));
    _cfg_wr32((r6 + 0x2e8u), r0);
    r0 = __h18_call_00293e4c(r0, r1, r2, r3);
    r0 = 0x100016fu;
L_001902c0:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_001904bc;
L_001902c8:;
    r9 = _cfg_rd32((r8 + 0x4u));
    r0 = (r9) + (0x1e00u);
    r1 = _cfg_rd8((r0 + 0x61u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x60u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00190398; }
    r0 = __h18_call_00293d64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00190398; }
    r0 = __h18_call_00293d50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00190310; }
    r0 = _cfg_rd32((r9 + 0x14u));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (N != V) { goto L_00190398; }
L_00190310:;
    /* nop/hint */
    r0 = __h18_call_0029c70c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190398; }
    r0 = __h18_call_0029c72c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190398; }
    r0 = __h18_call_00293d2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190398; }
    r0 = __h18_call_00293d04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00190398; }
    r1 = 0x0u;
    r0 = 0x7u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190398; }
    r0 = __h18_call_00293d64(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x2e4u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    _cfg_wr32((r6 + 0x2e4u), r1);
    if (N == V) { _cfg_wr32((r6 + 0x2e4u), r11); }
    _cfg_wr32((r6 + 0x2e8u), r10);
    r0 = __h18_call_00293e4c(r0, r1, r2, r3);
    r0 = 0x100016fu;
    /* nop/hint */
    goto L_001902c0;
L_00190398:;
    r9 = _cfg_rd32((r8 + 0x4u));
    r0 = (r9) + (0x1e00u);
    r1 = _cfg_rd8((r0 + 0x61u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x60u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00190460; }
    r0 = __h18_call_00293d64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00190460; }
    r0 = __h18_call_00293d50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001903e0; }
    r0 = _cfg_rd32((r9 + 0x14u));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (N != V) { goto L_00190460; }
L_001903e0:;
    /* nop/hint */
    r0 = __h18_call_0029c70c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190460; }
    r0 = __h18_call_0029c72c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190460; }
    r0 = __h18_call_00293d2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190460; }
    r0 = __h18_call_00293d04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00190460; }
    r0 = _cfg_rd32((r6 + 0x2e4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00190460; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190460; }
    _cfg_wr32((r6 + 0x2e8u), r10);
    _cfg_wr32((r6 + 0x2e4u), r11);
    r0 = __h18_call_00293e4c(r0, r1, r2, r3);
    r0 = 0x100016eu;
    /* nop/hint */
    goto L_001902c0;
L_00190460:;
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001904bc; }
    r1 = 0x1u;
    r0 = 0xau;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001904bc; }
    r0 = _cfg_rd8((r5 + 0xf0u));
    r2 = 0x0u;
    r1 = 0x7u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_wr8((r6 + 0x2f0u), r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1bcu);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    goto L_001902c0;
L_001904bc:;
    r0 = _cfg_rd8((r7 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00190570; }
    r0 = 0x1314u;
    r0 = _cfg_rd16((r0 + r4));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00190524; }
    r0 = 0x1u;
    r0 = __h18_call_002b0788(r0, r1, r2, r3);
    r5 = _cfg_rd32((r8 + 0x4u));
    r7 = r0;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00190570; }
    r0 = 0x1e66u;
    r0 = _cfg_rd8((r0 + r5));
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_00190570; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_00190564; }
    r0 = 0x1300u;
    r0 = _cfg_rd16((r0 + r5));
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190570; }
    goto L_00190564;
L_00190524:;
    r5 = _cfg_rd32((r8 + 0x4u));
    r7 = (~(0x0u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00190570; }
    r0 = 0x1e66u;
    r0 = _cfg_rd8((r0 + r5));
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_00190570; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_00190564; }
    r0 = 0x1300u;
    r0 = _cfg_rd16((r0 + r5));
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00190570; }
L_00190564:;
    r5 = (r5) + (0x1800u);
    r5 = (r5) + (0x98u);
    _cfg_wr32(r5, r7);
L_00190570:;
    r0 = 0x1e67u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x2dcu));
    if (Z) { goto L_001905b4; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00190654; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N != V) { goto L_001906f8; }
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0xd8u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001906f8; }
    goto L_00190634;
L_001905b4:;
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00190654; }
    r0 = (r4) + (0x400u);
    r1 = 0x1u;
    r0 = (r0) + (0x18u);
    r0 = __h18_call_0029538c(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r1 = 0x0u;
    r0 = (r0) + (0xa4u);
    r0 = __h18_call_0029538c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (N != V) { goto L_001905f8; }
    r0 = (r4) + (0x530u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x20u), r10); }
L_001905f8:;
    r0 = _cfg_rd8((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00190610; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x1cu), r0);
L_00190610:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N != V) { goto L_001906ac; }
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0xd8u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001906ac; }
L_00190634:;
    r0 = (r4) + (0x400u);
    r1 = 0x1u;
    r0 = (r0) + (0x3ecu);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = (r4) + (0xc00u);
    r1 = 0x0u;
    r0 = (r0) + (0x164u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
L_00190654:;
    r0 = _cfg_rd32((r6 + 0x2dcu));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (N != V) { goto L_001907bc; }
    r0 = (r4) + (0x44u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0xd0u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = 0x1300u;
    r0 = _cfg_rd16s((r0 + r4));
    r1 = (r0) - (0x100u);
    r1 = _cfg_sub_f(r1, 0x55u, N, Z, C, V);
    if (!Z) { r1 = (r0) - (0x100u); }
    if (!Z) { r1 = _cfg_sub_f(r1, 0x56u, N, Z, C, V); }
    if (!Z) { goto L_00190750; }
    r2 = 0x1u;
    r1 = r2;
    r0 = (r4) + (0x38cu);
    r0 = __h18_call_00296528(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00190760;
L_001906ac:;
    r5 = 0x0u;
L_001906b0:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N != V) { goto L_001906e8; }
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r7 = (r4) + ((r0 << 2u));
    r0 = (r7) + (0x400u);
    r0 = (r0) + (0x3ecu);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = (r7) + (0xc00u);
    r0 = (r0) + (0x164u);
    r1 = 0x0u;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
L_001906e8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (N != V) { goto L_001906b0; }
    goto L_00190740;
L_001906f8:;
    r5 = 0x0u;
L_001906fc:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N != V) { goto L_00190734; }
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r7 = (r4) + ((r0 << 2u));
    r0 = (r7) + (0x400u);
    r0 = (r0) + (0x3ecu);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = (r7) + (0xc00u);
    r0 = (r0) + (0x164u);
    r1 = 0x0u;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
L_00190734:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (N != V) { goto L_001906fc; }
L_00190740:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    goto L_00190654;
L_00190750:;
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0x38cu);
    r0 = __h18_call_00296528(r0, r1, r2, r3);
L_00190760:;
    r0 = 0x12feu;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001907b0; }
    r0 = 0x1e74u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001907b0; }
    r5 = (r4) + (0x1c00u);
    r5 = (r5) + (0x278u);
    r1 = _cfg_rd32(r5);
    r1 = (r1) + (0x2u);
    _cfg_wr32(r5, r1);
    r1 = 0x0u;
    r0 = __h18_call_00293ca8(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32(r5);
    r1 = s[0];
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    _cfg_wr32(r5, r1);
L_001907b0:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1bcu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
L_001907bc:;
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (0x1u);
    r1 = (r1) + (0x1u);
    { u32 _a = (r4 + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x24u);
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
#if 0
void Status_CalcTaskCallback(void* arg) {
    (void)arg;
    StatusWork* work = g_StatusManager.work;
    if (work == nullptr) {
        return;
    }

    work->sub_state_ec = 0;

    // Advance sprite animations
    UiAnimSprite_UpdateCalc(&work->raw_panels[0x15C - 0x18]);
    UiAnimSprite_UpdateCalc(&work->raw_panels[0x1E8 - 0x18]);

    const u8 flag_1eb4 = work->unk_1ea4[0x1EB4 - 0x1EA4];
    if (flag_1eb4 != 0) {
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x274 - 0x18]);
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x300 - 0x18]);
        const s8 s1 = *reinterpret_cast<const s8*>(&work->raw_panels[0x274 - 0x18 + 0x8A]);
        const s8 s2 = *reinterpret_cast<const s8*>(&work->raw_panels[0x300 - 0x18 + 0x8A]);
        if (s1 != 0 && s2 != 0) {
            work->unk_1ea4[0x1EB4 - 0x1EA4] = 0;
        }
    }

    u32* p_state = reinterpret_cast<u32*>(&work->raw_panels[0x12DC - 0x18]);
    const u32 state = *p_state;

    switch (state) {
    case 0: {
        // Initial setup and fade-in
        if (work->sub_menu_state == 9) {
            *p_state = 0;
            *reinterpret_cast<u8*>(&work->raw_panels[0x12F2 - 0x18]) = 1;
            break;
        }
        UiStatus_UpdateLayout(&work->raw_panels[0x418 - 0x18], 1);
        UiStatus_UpdateLayout(&work->raw_panels[0x4A4 - 0x18], 0);
        break;
    }
    case 1: {
        // Active view: demon stats, switching, input processing
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x44 - 0x18]);
        UiAnimSprite_UpdateCalc(&work->raw_panels[0xD0 - 0x18]);

        const s16 selected_demon = *reinterpret_cast<const s16*>(&work->unk_1300[0]);
        if (selected_demon == 0x155 || selected_demon == 0x156) {
            UiStatus_SetPanelMode(&work->raw_panels[0x38C - 0x18], 1, 1);
        } else {
            UiStatus_SetPanelMode(&work->raw_panels[0x38C - 0x18], 0, 0);
        }

        if (static_cast<s16>(work->field_12fe) > 0) {
            const u32 mode_1e74 = *reinterpret_cast<const u32*>(&work->unk_1e72[0x1E74 - 0x1E72]);
            if (mode_1e74 != 0) {
                u32* tick_ptr = reinterpret_cast<u32*>(&work->unk_1300[0x1E78 - 0x1300]);
                *tick_ptr += 2;
                const f32 ratio = UiStatus_CalcScaleRatio(0, 0);
                *tick_ptr = UiMath_ClampVal(*tick_ptr, static_cast<s32>(ratio));
            }
        }
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x5BC - 0x18]);
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6: {
        // Transition and affinity view animation steps
        for (s32 i = 0; i < 10; ++i) {
            const s32 offset = i * 140;
            UiCamp_UpdateNode(&work->raw_panels[0x400 - 0x18 + offset + 0x3EC], 1);
            UiCamp_UpdateNode(&work->raw_panels[0xC00 - 0x18 + offset + 0x164], 0);
        }
        break;
    }
    case 7: {
        // Fade out / exiting
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x44 - 0x18]);
        UiAnimSprite_UpdateCalc(&work->raw_panels[0xD0 - 0x18]);
        break;
    }
    case 8:
    default:
        break;
    }

    // Tick frame counters
    u32* p_tick10 = reinterpret_cast<u32*>(&work->unk_1300[0x1310 - 0x1300]);
    u32* p_tick14 = reinterpret_cast<u32*>(&work->unk_1300[0x1314 - 0x1300]);
    *p_tick10 += 1;
    *p_tick14 += 1;
}
#endif

// DECOMP_FUNC(0x001cddf8, 516)
void Status_DrawBackUp(void*) {
    struct BackPanelSpec {
        s32 panel_idx;
        u32 alpha_offset;
        s32 sub_id;
    };
    static constexpr BackPanelSpec kPanels[3] = {
        {9, 0x550, 0},
        {7, 0x438, 1},
        {8, 0x4C4, 2},
    };
    static constexpr f32 kScale = 0.35f;

    const StatusWork* const work = g_StatusManager.work;
    if (work->flag_1e61 == 0) {
        return;
    }
    if (work->sub_menu_state != 3 && work->sub_menu_state != 9) {
        return;
    }

    auto sync_viewport = [](u8* vp_stack, void* old_vp, void* target_vp) {
        if (vp_stack[0x18] != 0 || old_vp != target_vp) {
            using ViewportCb = void (*)(void*);
            (*reinterpret_cast<const ViewportCb*>(vp_stack + 0x1C))(target_vp);
            vp_stack[0x18] = 0;
        }
    };

    UiGpu_BeginPass(g_AsdGpuState);

    void* const new_vp = UiGpu_SetViewportParams(1, 0);
    auto* const vp_stack = g_AsdGpuState + 0x124C;
    auto* const vp_idx = reinterpret_cast<s32*>(vp_stack);
    auto* const vp_slots = reinterpret_cast<void**>(vp_stack + 0x08);
    const s32 push_idx = *vp_idx;
    void* const prev_vp = vp_slots[push_idx];
    *vp_idx = push_idx + 1;
    vp_slots[push_idx + 1] = new_vp;
    sync_viewport(vp_stack, prev_vp, new_vp);

    const auto* const work_bytes = reinterpret_cast<const u8*>(work);
    for (s32 i = 0; i < 3; ++i) {
        if (i > 0) {
            UiGpu_SetAlphaBlend(1.0f);
        }
        s32 x = 0;
        s32 y = 0;
        Status_Destroy(&x, &y, kPanels[i].panel_idx, kScale);
        UiGpu_SetAlphaBlend(*reinterpret_cast<const f32*>(work_bytes + kPanels[i].alpha_offset));
        UiSprite_DrawPanelDirect(2, 0x1A, kPanels[i].sub_id, x, y, 1);
    }

    auto* const pop_stack = g_AsdGpuState + 0x124C;
    auto* const pop_idx = reinterpret_cast<s32*>(pop_stack);
    auto* const pop_slots = reinterpret_cast<void**>(pop_stack + 0x08);
    const s32 cur_idx = *pop_idx;
    void* const popped_vp = pop_slots[cur_idx];
    *pop_idx = cur_idx - 1;
    void* const restored_vp = pop_slots[cur_idx - 1];
    sync_viewport(pop_stack, popped_vp, restored_vp);
}

// DECOMP_FUNC(0x001a310c, 15148)
extern "C" u32 __h18_lift_001a310c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_DrawUp");
extern "C" u32 __h18_lift_001a310c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44e140u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0xa4u);
    r0 = _cfg_rd32((r0 + 0x4u));
    s[18] = 0x3f800000u;
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = 0x0u;
    r6 = r0;
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = _cfg_rd32((sp + 0x3cu));
    r11 = (r0) + (0x1e00u);
    r0 = _cfg_rd8((r11 + 0x61u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a6c10; }
    r4 = 0x44ea00u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r1 = _cfg_rd32(r4);
    r2 = (r1) + (0x1u);
    r3 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a31ac; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001a31ac:;
    r0 = _cfg_rd32((sp + 0x3cu));
    s[17] = 0x3ea8f5c3u;
    s[19] = 0x3eb33333u;
    r0 = (r0) + (0x1e00u);
    r0 = (r0) + (0x67u);
    _cfg_wr32((sp + 0x98u), r0);
    r0 = _cfg_rd8(r0);
    s[16] = 0x0u;
    r9 = 0x81u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_001a344c; }
    s[0] = s[19];
    r2 = 0x9u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x530u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x0u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[18];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = s[19];
    r2 = 0x7u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x18u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x1u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    r4 = (r0) + (0x1200u);
    r0 = _cfg_rd8s((r4 + 0xefu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001a33f8; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0xb5u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    r2 = 0x8u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xf4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a3308; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r5 = 0x83u;
    r2 = 0xb6u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0xb7u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001a3308:;
    r0 = _cfg_rd8((r4 + 0xefu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001a3320; }
    r1 = (0x1a331cu) + (0x1c0u);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001a3320:;
    r0 = _cfg_rd8((r4 + 0xefu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001a3338; }
    r1 = (0x1a3334u) + (0x1b8u);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001a3338:;
    r0 = _cfg_rd8((r4 + 0xefu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001a3350; }
    r1 = (0x1a334cu) + (0x1a8u);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001a3350:;
    r0 = _cfg_rd8((r4 + 0xefu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001a3368; }
    r1 = (0x1a3364u) + (0x198u);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001a3368:;
    r0 = _cfg_rd8((r4 + 0xefu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_001a3380; }
    r1 = (0x1a337cu) + (0x188u);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001a3380:;
    r1 = 0xbau;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x2u;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    r3 = _cfg_rd32((sp + 0x24u));
    r2 = _cfg_rd16s((r4 + 0xau));
    s[2] = s[16];
    r1 = _cfg_rd16s(r1);
    s[4] = s[18];
    r0 = (r1) - (r0);
    r1 = _cfg_rd16s((r4 + 0x8u));
    r0 = (r0) + ((r0 >> 31u));
    s[3] = s[2];
    r0 = (r3) + (_cfg_asr32(r0, 1u));
    r1 = (r1) + (r0);
    s[1] = r1;
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0xffu;
    r0 = (r0) + (r2);
    s[0] = r0;
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r2 = (sp) + (0x40u);
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[5];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_001a33f8:;
    s[0] = s[18];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = s[19];
    r2 = 0x8u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0xa4u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x2u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = r2;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001a344c:;
    r0 = _cfg_rd8((r11 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a3824; }
    r10 = _cfg_rd32((sp + 0x3cu));
    r10 = (r10) + (0x1300u);
    r0 = _cfg_rd16(r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a3824; }
    r0 = __h18_call_00293d64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001a35d8; }
    s[0] = s[19];
    r2 = 0x8u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0xa4u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x3u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = 0x2u;
    goto L_001a350c;
L_001a350c:;
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x4u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x5u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x6u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293d64(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r5 = r0;
    if (Z) { goto L_001a3630; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_001a35d8; }
    r0 = (0x5u) - (r5);
    r7 = (r0) + ((r0 >> 31u));
    r0 = _cfg_rd32((sp + 0x3cu));
    r8 = (r0) + (0x1000u);
L_001a359c:;
    r0 = (r4) + (_cfg_asr32(r7, 1u));
    r6 = (r0) + (0x13u);
    r0 = _cfg_rd32((r8 + 0x2e4u));
    r1 = 0x1au;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x2cu));
    if (Z) { r6 = (r6) + (0x5u); }
    r2 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_001a359c; }
L_001a35d8:;
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x2dcu));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (N != V) { goto L_001a3824; }
    s[0] = s[17];
    r2 = 0x6u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r7 = _cfg_rd32((sp + 0x3cu));
    r0 = _cfg_rd32((sp + 0x3cu));
    r7 = (r7) + (0x1e00u);
    r7 = (r7) + (0x66u);
    r1 = (r0) + (0x1800u);
    r0 = _cfg_rd8(r7);
    r1 = (r1) + (0x98u);
    r4 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xau, N, Z, C, V); }
    if (!Z) { goto L_001a3698; }
    goto L_001a368c;
L_001a3630:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_001a35d8; }
    r0 = (0x6u) - (r5);
    r7 = (r0) + ((r0 >> 31u));
    r0 = _cfg_rd32((sp + 0x3cu));
    r8 = (r0) + (0x1000u);
L_001a364c:;
    r0 = (r4) + (_cfg_asr32(r7, 1u));
    r6 = (r0) + (0x7u);
    r0 = _cfg_rd32((r8 + 0x2e4u));
    r1 = 0x1au;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x2cu));
    if (Z) { r6 = (r6) + (0x6u); }
    r2 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_001a364c; }
    goto L_001a35d8;
L_001a368c:;
    r4 = 0x5a5a5affu;
    s[0] = 0x3f4ccccdu;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a3698:;
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (!Z) { goto L_001a36b0; }
    r4 = 0xffu;
    s[0] = 0x3e99999au;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a36b0:;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_001a37dc; }
    r0 = _cfg_rd32((sp + 0x3cu));
    r5 = (r0) + (0x1200u);
    r0 = _cfg_rd16((r5 + 0xfcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a3750; }
    r0 = _cfg_rd8((r5 + 0xedu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a3724; }
    r0 = _cfg_rd16s(r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001a3724; }
    r0 = r4;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x83u;
    r3 = _cfg_rd32((sp + 0x24u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0x7d0u;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a3748;
L_001a3724:;
    r0 = r4;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd16s((r5 + 0xfcu));
    r1 = _cfg_rd32((sp + 0x24u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r3 = 0x83u;
    r0 = __h18_call_001ee3f8(r0, r1, r2, r3);
L_001a3748:;
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    goto L_001a37dc;
L_001a3750:;
    r0 = _cfg_rd16s((r5 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001a37dc; }
    r0 = _cfg_rd32((sp + 0x3cu));
    s[0] = _cfg_rd32((sp + 0x24u));
    s[1] = _cfg_rd32((sp + 0x2cu));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x274u);
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = _cfg_rd32(r0);
    s[3] = 0x43960000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = 0x42400000u;
    r1 = _cfg_rd32((r1 + 0x10u));
    r2 = (sp) + (0xcu);
    r3 = (r4) | (0xffu);
    r1 = _cfg_rd16s((r1 + 0x12u));
    s[3] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x14u), s[16]);
    s[0] = r1;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    r1 = 0x0u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[1] = s[18];
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32((sp + 0x3cu));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x278u);
    s[0] = _cfg_rd32(r1);
    r1 = 0x0u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r0 = __h18_call_0033d62c(r0, r1, r2, r3);
L_001a37dc:;
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0xa4u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (!Z) { goto L_001a3824; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x8du;
    r2 = 0x1au;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd32((sp + 0x24u));
    r1 = r2;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_001a3824:;
    r0 = _cfg_rd32((sp + 0x98u));
    s[20] = 0x3ea3d70au;
    s[17] = 0x3ea147aeu;
    s[21] = 0x3e9c28f6u;
    r0 = _cfg_rd8(r0);
    s[19] = 0x3e9eb852u;
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_001a3d98; }
    r1 = _cfg_rd32((sp + 0x3cu));
    r1 = (r1) + (0x1300u);
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a3d98; }
    r1 = _cfg_rd8((r11 + 0x60u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001a386c; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001a697c; }
L_001a386c:;
    s[0] = s[17];
    r2 = 0xeu;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x2dcu));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (N != V) { goto L_001a3b08; }
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (!Z) { goto L_001a3b08; }
    s[0] = s[20];
    r2 = 0xbu;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0xc9u;
    r3 = _cfg_rd32((sp + 0x24u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xbbu;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    r2 = 0xcu;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0xceu;
    r3 = _cfg_rd32((sp + 0x24u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xbcu;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x2d4u);
    r4 = r0;
    r0 = _cfg_rd8s((r0 + 0x85u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a3b08; }
    r0 = r4;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a3b08; }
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
    if (Z) { goto L_001a3994; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001a3994:;
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x760u);
    r0 = _cfg_rd8s((r0 + 0x85u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0xd3u;
    if (Z) { goto L_001a3a48; }
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x760u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a3a48; }
    s[0] = s[17];
    r2 = 0xdu;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x1e8u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x1e8u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = 0xbdu;
    r0 = (r0) + (r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = 0x1au;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a3abc;
L_001a3a48:;
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x760u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = s[17];
    r2 = 0xdu;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0xbeu;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0xd4u;
    r3 = _cfg_rd32((sp + 0x24u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xbeu;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[18];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a3abc:;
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
    if (Z) { goto L_001a3b08; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001a3b08:;
    s[0] = s[19];
    r2 = 0xfu;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r7 = 0xd8u;
    r2 = 0x1fu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r9 = _cfg_rd32((sp + 0x3cu));
    r9 = (r9) + (0x1e00u);
    r9 = (r9) + (0x66u);
    r0 = _cfg_rd8(r9);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_001a3b88; }
    s[0] = s[20];
    r2 = 0xfu;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x0u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_001a3b88:;
    s[0] = s[17];
    r2 = 0x10u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x2du;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x2eu;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x38u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x39u;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[19];
    r2 = 0x11u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x4au;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = 0x0u;
    r8 = 0xddu;
L_001a3c44:;
    s[0] = s[17];
    r2 = (r4) + (0x12u);
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r1 = (r4) + (0x7bu);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x68u;
    r0 = (r0) + (r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = (r4) + (0x69u);
    r0 = (r0) + (r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd8((r11 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a3cf4; }
    r1 = (r4) + (0x85u);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = (r1) + (r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x24u));
    r2 = 0x80u;
    r3 = (r1) + (r0);
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001a3cf4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_001a3c44; }
    s[0] = s[17];
    r2 = 0x17u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd8((r11 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a697c; }
    r0 = _cfg_rd8(r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001a3da4; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x8au;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001a3d70; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a3d98; }
    goto L_001a3d7c;
L_001a3d70:;
    r0 = _cfg_rd8((r11 + 0xb9u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001a3d98; }
L_001a3d7c:;
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x8eu;
    r1 = 0x1au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001a3d98:;
    r0 = _cfg_rd8((r11 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a697c; }
L_001a3da4:;
    r8 = _cfg_rd32((sp + 0x3cu));
    r8 = (r8) + (0x1300u);
    r0 = _cfg_rd16(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a697c; }
    r7 = _cfg_rd32((sp + 0x3cu));
    r4 = 0x0u;
    r7 = (r7) + (0x1e00u);
    r7 = (r7) + (0x66u);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a3de0; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
L_001a3de0:;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_001a3e08; }
    r0 = _cfg_rd32((sp + 0x3cu));
    r10 = (r0) + (0x1200u);
    r0 = _cfg_rd8((r10 + 0xf3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a3ef0; }
    goto L_001a4008;
L_001a3e08:;
    s[0] = s[17];
    r2 = 0xeu;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0xddu;
    r3 = _cfg_rd32((sp + 0x24u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xc2u;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16((r11 + 0xb6u));
    /* nop/hint */
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0xc3u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0xe2u;
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r1 = 0xc4u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r3 = _cfg_rd16s((r4 + 0x8u));
    s[2] = s[16];
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    s[1] = r2;
    s[4] = s[18];
    r1 = (r1) + (r3);
    s[0] = r1;
    s[3] = s[2];
    r2 = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r1 = (~(0x0u));
    r0 = 0x3u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a697c;
L_001a3ef0:;
    s[0] = s[17];
    r2 = 0xeu;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a4064; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001a40b8; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1a3f2cu) + (0x398u);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001a3f30:;
    r0 = _cfg_rd16((r8 + 0x14u));
    r5 = (~(0x0u));
    r1 = 0x1eu;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r5 = 0xdc0f14ffu; }
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x2cu));
    s[4] = s[18];
    r0 = (r0) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    s[0] = r0;
    r0 = 0x3u;
    r1 = (r1) + (r2);
    s[2] = r1;
    r2 = (sp) + (0x40u);
    r1 = r5;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[16];
    s[3] = s[2];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a40d0; }
    r0 = _cfg_rd16(r4);
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1a3fb4u) + (0x310u);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001a3fb8:;
    r1 = 0x1du;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x2cu));
    s[4] = s[18];
    r0 = (r0) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    s[0] = r0;
    r0 = 0x3u;
    r1 = (r1) + (r2);
    s[2] = r1;
    r2 = (sp) + (0x40u);
    r1 = (~(0x0u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[16];
    s[3] = s[2];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_001a4008:;
    s[0] = s[19];
    r2 = 0xfu;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r4 = _cfg_rd16((r8 + 0x2u));
    r0 = 0xffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r0 = _cfg_rd8((r11 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a40f0; }
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x1800u);
    r4 = _cfg_rd16((r0 + 0xb2u));
    r0 = _cfg_rd16((r8 + 0x2u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (!Z && (N == V)) { r0 = 0x72e027ffu; }
    if (Z) { goto L_001a40e8; }
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a40f0;
L_001a4064:;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001a4094; }
    r0 = __h18_call_002bd3ec(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1a4084u) + (0x240u);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a3f30;
L_001a4094:;
    r0 = _cfg_rd32((sp + 0x3cu));
    r1 = (0x1a40a0u) + (0x224u);
    r2 = (r0) + (0x1800u);
    r2 = (r2) + (0x9cu);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a3f30;
L_001a40b8:;
    r1 = (0x1a40c0u) + (0x210u);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a3f30;
L_001a40d0:;
    r1 = (0x1a40d8u) + (0x1fcu);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a3fb8;
L_001a40e8:;
    r0 = 0xffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a40f0:;
    r1 = 0x21u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    r1 = (0x1a4108u) + (0x1dcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r5 = 0xddu;
    r2 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0x1u;
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x6u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = s[20];
    r2 = 0xfu;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_001a4228; }
    r0 = _cfg_rd32((sp + 0x3cu));
    r9 = (r0) + (0x1000u);
    r0 = 0x676767ffu;
    s[20] = _cfg_rd32((r9 + 0x304u));
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r0 = _cfg_rd8((r11 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a41d8; }
    r4 = _cfg_rd32((sp + 0x3cu));
    r0 = _cfg_rd32((sp + 0x3cu));
    r1 = _cfg_rd16((r8 + 0x2u));
    r4 = (r4) + (0x1800u);
    r4 = (r4) + (0xb4u);
    r0 = (r0) + (0x1800u);
    s[20] = _cfg_rd32(r4);
    r0 = _cfg_rd16((r0 + 0xb2u));
    r2 = 0x0u;
    r0 = __h18_call_001b0a94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001a41d8; }
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r9 + 0x304u));
    r2 = 0x0u;
    r0 = __h18_call_001b0a94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x676767ffu; }
    if (Z) { r0 = __h18_call_002be4dc(r0, r1, r2, r3); }
L_001a41d8:;
    r1 = 0x2cu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = (0x1a41ecu) + (0xf8u);
    r2 = 0x8u;
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((sp + 0xcu), s[20]);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0x1u;
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
L_001a4228:;
    /* nop/hint */
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    s[20] = s[17];
    r2 = 0x10u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    s[0] = s[20];
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd8(r7);
    r9 = _cfg_rd16s((r8 + 0x8u));
    r4 = _cfg_rd16s((r8 + 0xcu));
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001a4278; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001a427c; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001a427c; }
L_001a4278:;
    r9 = r4;
L_001a427c:;
    r0 = _cfg_rd8(r7);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x18u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_001a42b4; }
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001a42b4; }
    r1 = _cfg_rd16s(r8);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r0 = __h18_call_00289044(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x18u), r0);
L_001a42b4:;
    r0 = _cfg_rd8((r11 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a4350; }
    goto L_001a42ec;
L_001a42ec:;
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x1800u);
    r4 = _cfg_rd16s((r0 + 0xbcu));
    r9 = _cfg_rd16s((r0 + 0xb8u));
    r0 = _cfg_rd16s((r8 + 0xcu));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (Z) { r0 = (~(0x0u)); }
    if (Z || (N != V)) { goto L_001a4324; }
    r0 = 0x72e027ffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a4328;
L_001a4324:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a4328:;
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_001a4348; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_001a4360; }
L_001a4348:;
    r9 = r4;
    goto L_001a4360;
L_001a4350:;
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x6ef0ffffu; }
    if (!Z) { r0 = __h18_call_002be4dc(r0, r1, r2, r3); }
L_001a4360:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r9)));
    r0 = __h18_call_00289010(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xdc0f14ffu; }
    if (!Z) { r0 = __h18_call_002be4dc(r0, r1, r2, r3); }
    r1 = 0x37u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x80u), r0);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001a4464; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001a43b0; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a4464; }
L_001a43b0:;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8(r7); }
    if (Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_001a4464; }
    r0 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = (sp) + (0x8u);
    r1 = (0x1a43dcu) - (0xf8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = 0x1u;
    r0 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a4404:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r11 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a44a8; }
    r0 = _cfg_rd32((sp + 0x3cu));
    r1 = _cfg_rd16s((r8 + 0xcu));
    r0 = (r0) + (0x1800u);
    r0 = _cfg_rd16s((r0 + 0xbcu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (!Z && (N == V)) { r0 = 0x72e027ffu; }
L_001a4438:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a443c:;
    r1 = 0x32u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x80u), r0);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001a46ac; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001a44bc; }
    goto L_001a44d0;
L_001a4464:;
    r1 = (0x1a446cu) + (0x324u);
    r0 = 0x4u;
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r3 = 0x1u;
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a4404;
L_001a44a8:;
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x6ef0ffffu; }
    if (!Z) { goto L_001a4438; }
    goto L_001a443c;
L_001a44bc:;
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a46ac; }
L_001a44d0:;
    r0 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = (sp) + (0x8u);
    r1 = (0x1a44e4u) - (0x200u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0x1u;
    r0 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a450c:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r1 = 0x33u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = (0x1a4528u) + (0x26cu);
    r5 = 0xddu;
    r1 = 0x1u;
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0x0u;
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = r3;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x24u));
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = 0x0u;
    r3 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x14u), r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x46u;
    _cfg_wr32((sp + 0x10u), r0);
    r2 = 0x43u;
    r3 = 0x1au;
    r0 = (sp) + (0x8u);
    r12 = 0x44u;
    r1 = 0x45u;
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32(sp, r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = 0x0u;
    r0 = _cfg_rd32((sp + 0x3cu));
    r1 = r4;
    r5 = (r0) + (0x1c00u);
    r5 = (r5) + (0x268u);
    _cfg_wr32((sp + 0x8cu), r5);
    r2 = _cfg_rd32(r5);
    r0 = r9;
    r0 = __h18_call_002beae4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a4648; }
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0xd0u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x2cu));
    s[0] = _cfg_rd32((sp + 0x24u));
    r12 = (sp) + (0x14u);
    r1 = 0x1u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = 0xdeu;
    { u32 _a = (sp + 0x1cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0x46u;
    r1 = 0x1au;
    r12 = (sp) + (0x4u);
    r5 = 0x44u;
    r3 = 0x45u;
    r0 = 0x43u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x10u), r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r5);
    }
    r3 = 0x0u;
    r0 = _cfg_rd32((sp + 0x8cu));
    r1 = r4;
    r2 = _cfg_rd32(r0);
    r0 = r9;
    r0 = __h18_call_002beae4(r0, r1, r2, r3);
    s[0] = s[18];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a4648:;
    r0 = _cfg_rd8((r11 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a47f0; }
    r0 = _cfg_rd32((sp + 0x3cu));
    r1 = _cfg_rd16s((r8 + 0xcu));
    r0 = (r0) + (0x1800u);
    r0 = _cfg_rd16s((r0 + 0xbcu));
    r5 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001a47f0; }
    r1 = 0xceu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r9 = r0;
    if (N == V) { r4 = r5; }
    if (N != V) { r4 = (0x0u) - (r5); }
    r0 = (r4) - (0xau);
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (C) { goto L_001a46f4; }
    r1 = 0xcfu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    /* nop/hint */
    goto L_001a4730;
L_001a46ac:;
    r1 = (0x1a46b4u) + (0xdcu);
    r0 = 0x4u;
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r3 = 0x1u;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r1 + 0x8u));
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a450c;
L_001a46f4:;
    r0 = (r4) - (0x64u);
    (void)_cfg_sub_f(r0, 0x384u, N, Z, C, V);
    if (C) { goto L_001a4718; }
    r1 = 0xd0u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    /* nop/hint */
    goto L_001a4730;
L_001a4718:;
    (void)_cfg_sub_f(r4, 0x3e8u, N, Z, C, V);
    if (N != V) { goto L_001a4730; }
    r1 = 0xd1u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
L_001a4730:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001a47a8; }
    r0 = 0xfa282d00u;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r5 = (sp) + (0xcu);
    r1 = (0x1a474cu) + (0x50u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = (0x1a4754u) + (0x4cu);
    r2 = 0xddu;
    r0 = 0x3u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r3 = 0x0u;
    r1 = _cfg_rd16s((r9 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r9 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a47f0;
L_001a47a8:;
    r0 = 0x72e02700u;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r5 = (sp) + (0xcu);
    r1 = (0x1a47bcu) + (0x3a8u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = (0x1a47c4u) - (0x24u);
    r2 = 0xddu;
    r0 = 0x3u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r3 = 0x0u;
    r1 = _cfg_rd16s((r9 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r9 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a47f0:;
    r1 = _cfg_rd16s((r8 + 0xau));
    r0 = _cfg_rd8(r7);
    _cfg_wr32((sp + 0x38u), r1);
    r1 = _cfg_rd16s((r8 + 0xeu));
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    _cfg_wr32((sp + 0x28u), r1);
    if (Z) { goto L_001a4828; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001a4830; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001a4830; }
L_001a4828:;
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((sp + 0x38u), r0);
L_001a4830:;
    r0 = _cfg_rd8((r11 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a48a8; }
    r0 = _cfg_rd32((sp + 0x3cu));
    r1 = (r0) + (0x1800u);
    r0 = _cfg_rd16s((r1 + 0xbeu));
    r1 = _cfg_rd16s((r1 + 0xbau));
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x38u), r1);
    r1 = _cfg_rd16s((r8 + 0xeu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (Z) { r0 = (~(0x0u)); }
    if (Z || (N != V)) { goto L_001a487c; }
    r0 = 0x72e027ffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a4880;
L_001a487c:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a4880:;
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_001a48a0; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_001a48a8; }
L_001a48a0:;
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((sp + 0x38u), r0);
L_001a48a8:;
    r1 = 0x42u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001a4958; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001a48e0; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a4958; }
L_001a48e0:;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8(r7); }
    if (Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_001a4958; }
    r3 = _cfg_rd32((sp + 0x38u));
    r0 = 0x4u;
    r2 = (0x1a4908u) + (0x260u);
    r1 = 0xddu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r3 = 0x1u;
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a4930:;
    r1 = 0x3du;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001a4b6c; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001a4998; }
    goto L_001a49ac;
L_001a4958:;
    r2 = (0x1a4960u) - (0x1d0u);
    r1 = 0xddu;
    r0 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = 0x1u;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a4930;
L_001a4998:;
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a4b6c; }
L_001a49ac:;
    r3 = _cfg_rd32((sp + 0x28u));
    r0 = 0x4u;
    r2 = (0x1a49bcu) + (0x1acu);
    r1 = 0xddu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r3 = 0x1u;
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a49e4:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r1 = 0x3eu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = (0x1a4a00u) - (0x26cu);
    r4 = 0xddu;
    r1 = 0x1u;
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0x0u;
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = r3;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x1cu), r0);
    r3 = 0x1au;
    r0 = (sp) + (0x14u);
    r12 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32(sp, r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = (sp) + (0x4u);
    r9 = 0x48u;
    r5 = 0x49u;
    r2 = 0x47u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = 0x0u;
    r0 = _cfg_rd32((sp + 0x3cu));
    r1 = _cfg_rd32((sp + 0x28u));
    r4 = (r0) + (0x1c00u);
    r4 = (r4) + (0x26cu);
    r0 = _cfg_rd32((sp + 0x38u));
    r2 = _cfg_rd32(r4);
    r0 = __h18_call_00288b10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a4afc; }
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0xd0u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x2cu));
    s[0] = _cfg_rd32((sp + 0x24u));
    r1 = (sp) + (0x10u);
    r0 = 0x1u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r2 = 0xdeu;
    _cfg_wr32((sp + 0x1cu), r0);
    r12 = 0x1au;
    r0 = (sp) + (0x4u);
    r3 = 0x47u;
    _cfg_wr32((sp + 0x18u), r2);
    _cfg_wr32(sp, r12);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r9);
    }
    r3 = 0x0u;
    r2 = _cfg_rd32(r4);
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = _cfg_rd32((sp + 0x28u));
    r0 = __h18_call_00288b10(r0, r1, r2, r3);
    s[0] = s[18];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a4afc:;
    r0 = _cfg_rd8((r11 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a4c9c; }
    r0 = _cfg_rd32((sp + 0x3cu));
    r1 = _cfg_rd16s((r8 + 0xeu));
    r0 = (r0) + (0x1800u);
    r0 = _cfg_rd16s((r0 + 0xbeu));
    r5 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001a4c9c; }
    r1 = 0xd4u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r9 = r0;
    if (N == V) { r4 = r5; }
    if (N != V) { r4 = (0x0u) - (r5); }
    r0 = (r4) - (0xau);
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (C) { goto L_001a4bac; }
    r1 = 0xd5u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    /* nop/hint */
    goto L_001a4be8;
L_001a4b6c:;
    r2 = (0x1a4b74u) - (0x3e4u);
    r1 = 0xddu;
    r0 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = 0x1u;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a49e4;
L_001a4bac:;
    r0 = (r4) - (0x64u);
    (void)_cfg_sub_f(r0, 0x384u, N, Z, C, V);
    if (C) { goto L_001a4bd0; }
    r1 = 0xd6u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    /* nop/hint */
    goto L_001a4be8;
L_001a4bd0:;
    (void)_cfg_sub_f(r4, 0x3e8u, N, Z, C, V);
    if (N != V) { goto L_001a4be8; }
    r1 = 0xd7u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
L_001a4be8:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001a4c4c; }
    r0 = 0xfa282d00u;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r3 = 0x3u;
    r5 = (sp) + (0x4u);
    r2 = (0x1a4c08u) + (0x2f8u);
    r0 = 0xddu;
    _cfg_wr32(sp, r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (sp) + (0xcu);
    r1 = (0x1a4c1cu) + (0x2e0u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0x0u;
    r0 = _cfg_rd16s((r9 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd16s((r9 + 0x8u));
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a4c9c;
L_001a4c4c:;
    r0 = 0x72e02700u;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r3 = 0x3u;
    r5 = (sp) + (0x4u);
    r2 = (0x1a4c64u) + (0x29cu);
    r0 = 0xddu;
    _cfg_wr32(sp, r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (sp) + (0xcu);
    r1 = (0x1a4c78u) - (0x114u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0x0u;
    r0 = _cfg_rd16s((r9 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd16s((r9 + 0x8u));
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a4c9c:;
    s[17] = s[19];
    r2 = 0x11u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    s[0] = s[17];
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r4 = 0x0u;
L_001a4cc4:;
    r0 = _cfg_rd32((sp + 0x3cu));
    r1 = _cfg_rd8((r11 + 0x62u));
    r9 = (r0) + (r4);
    r0 = (r9) + (0x1000u);
    _cfg_wr32((sp + 0x4u), r0);
    r5 = _cfg_rd8((r0 + 0x332u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x18e2u; }
    if (!Z) { r5 = _cfg_rd8((r0 + r9)); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x50u; }
    if (Z) { goto L_001a4d2c; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { r6 = 0x4bu; }
    if (Z) { goto L_001a4d2c; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { r6 = 0x4fu; }
    if (Z) { goto L_001a4d2c; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z) { r6 = 0x4cu; }
    if (Z) { goto L_001a4d2c; }
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (Z) { r6 = 0x4du; }
    if (Z) { goto L_001a4d2c; }
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (Z) { r6 = 0x4eu; }
L_001a4d2c:;
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001a4d54; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001a4d58; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001a4d58; }
L_001a4d54:;
    r6 = 0x51u;
L_001a4d58:;
    r0 = _cfg_rd8((r11 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a4d90; }
    r0 = _cfg_rd32((sp + 0x4u));
    r9 = (r9) + (0x1800u);
    r9 = (r9) + (0xe2u);
    r1 = _cfg_rd8((r0 + 0x332u));
    r0 = _cfg_rd8(r9);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001a4d90; }
    r0 = __h18_call_00288ad4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = (r6) + (0x7u); }
    if (N != V) { r6 = (r6) + (0xeu); }
L_001a4d90:;
    r1 = (r4) + (0x60u);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r9 = 0xddu;
    r1 = (r1) + (r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x24u));
    r2 = r6;
    r3 = (r1) + (r0);
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001a4cc4; }
    s[19] = s[20];
    r0 = _cfg_rd32((sp + 0x3cu));
    r4 = 0x0u;
    r9 = (r0) + (0x1800u);
L_001a4de8:;
    r6 = 0x0u;
    r0 = 0xffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    s[0] = s[19];
    r2 = (r4) + (0x12u);
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r1 = (r4) + (0x7bu);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x80u), r0);
    r1 = 0x7au;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x10u), r0);
    if (Z) { goto L_001a4e54; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_001a4eb0; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { goto L_001a4f1c; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (Z) { goto L_001a4f78; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { goto L_001a4fd8; }
    goto L_001a5034;
L_001a4e54:;
    r5 = _cfg_rd16s((r8 + 0x1au));
    r0 = _cfg_rd8((r11 + 0x62u));
    r1 = _cfg_rd16s((r8 + 0x28u));
    r2 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x38u), r1);
    if (Z) { goto L_001a5034; }
    r5 = _cfg_rd16s((r9 + 0xcau));
    r0 = _cfg_rd16s((r9 + 0xd8u));
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    _cfg_wr32((sp + 0x38u), r0);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (Z) { r0 = 0xffu; }
    if (Z || (N != V)) { goto L_001a4ea0; }
    r0 = 0x72e027ffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a4ea4;
L_001a4ea0:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a4ea4:;
    r0 = _cfg_rd16s((r9 + 0xcau));
    r1 = _cfg_rd16s((r8 + 0x1au));
    goto L_001a4fd0;
L_001a4eb0:;
    r5 = _cfg_rd16s((r8 + 0x1cu));
    r0 = _cfg_rd8((r11 + 0x62u));
    r1 = _cfg_rd16s((r8 + 0x2au));
    r2 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x38u), r1);
    if (Z) { goto L_001a5034; }
    r5 = _cfg_rd16s((r9 + 0xccu));
    r0 = _cfg_rd16s((r9 + 0xdau));
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    _cfg_wr32((sp + 0x38u), r0);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (Z) { r0 = 0xffu; }
    if (Z || (N != V)) { goto L_001a4f0c; }
    r0 = 0x72e027ffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a4f10;
L_001a4f0c:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a4f10:;
    r0 = _cfg_rd16s((r9 + 0xccu));
    r1 = _cfg_rd16s((r8 + 0x1cu));
    goto L_001a4fd0;
L_001a4f1c:;
    r5 = _cfg_rd16s((r8 + 0x1eu));
    r0 = _cfg_rd8((r11 + 0x62u));
    r1 = _cfg_rd16s((r8 + 0x2cu));
    r2 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x38u), r1);
    if (Z) { goto L_001a5034; }
    r5 = _cfg_rd16s((r9 + 0xceu));
    r0 = _cfg_rd16s((r9 + 0xdcu));
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    _cfg_wr32((sp + 0x38u), r0);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (Z) { r0 = 0xffu; }
    if (Z || (N != V)) { goto L_001a4f68; }
    r0 = 0x72e027ffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a4f6c;
L_001a4f68:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a4f6c:;
    r0 = _cfg_rd16s((r9 + 0xceu));
    r1 = _cfg_rd16s((r8 + 0x1eu));
    goto L_001a4fd0;
L_001a4f78:;
    r5 = _cfg_rd16s((r8 + 0x20u));
    r0 = _cfg_rd8((r11 + 0x62u));
    r1 = _cfg_rd16s((r8 + 0x2eu));
    r2 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x38u), r1);
    if (Z) { goto L_001a5034; }
    r5 = _cfg_rd16s((r9 + 0xd0u));
    r0 = _cfg_rd16s((r9 + 0xdeu));
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    _cfg_wr32((sp + 0x38u), r0);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (Z) { r0 = 0xffu; }
    if (Z || (N != V)) { goto L_001a4fc4; }
    r0 = 0x72e027ffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a4fc8;
L_001a4fc4:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a4fc8:;
    r0 = _cfg_rd16s((r9 + 0xd0u));
    r1 = _cfg_rd16s((r8 + 0x20u));
L_001a4fd0:;
    r6 = (r0) - (r1);
    goto L_001a5034;
L_001a4fd8:;
    r5 = _cfg_rd16s((r8 + 0x22u));
    r0 = _cfg_rd8((r11 + 0x62u));
    r1 = _cfg_rd16s((r8 + 0x30u));
    r2 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x38u), r1);
    if (Z) { goto L_001a5034; }
    r5 = _cfg_rd16s((r9 + 0xd2u));
    r0 = _cfg_rd16s((r9 + 0xe0u));
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    _cfg_wr32((sp + 0x38u), r0);
    if (Z) { r0 = 0xffu; }
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (Z || (N != V)) { goto L_001a5024; }
    r0 = 0x72e027ffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a5028;
L_001a5024:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a5028:;
    r0 = _cfg_rd16s((r9 + 0xd2u));
    r1 = _cfg_rd16s((r8 + 0x22u));
    r6 = (r0) - (r1);
L_001a5034:;
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001a5138; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001a505c; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a5138; }
L_001a505c:;
    r1 = 0x3u;
    r3 = (sp) + (0x4u);
    r2 = (0x1a506cu) + (0x398u);
    r0 = 0xddu;
    _cfg_wr32(sp, r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r5);
    }
    r3 = 0x1u;
    r0 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r2 + 0xau));
    r1 = _cfg_rd16s((r1 + 0x8u));
    r0 = (r0) + (r2);
    r2 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r2);
    r2 = _cfg_rd32((sp + 0x2cu));
    r2 = (r2) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a50ac:;
    r0 = _cfg_rd8((r11 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a52b0; }
    r1 = (r4) + (0x85u);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x80u), r0);
    r1 = 0x84u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001a518c; }
    r3 = (0x1a50e8u) + (0x320u);
    r2 = 0xddu;
    r1 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32((sp + 0x80u));
    r3 = _cfg_rd16s((r2 + 0x8u));
    r1 = _cfg_rd16s((r1 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = (r0) + (r3);
    r3 = 0x1u;
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a51e0;
L_001a5138:;
    r2 = (0x1a5140u) + (0x2ccu);
    r1 = 0xddu;
    r0 = 0x3u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r1 + 0xau));
    r3 = _cfg_rd16s((r2 + 0x8u));
    r0 = (r0) + (r1);
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = (r0) + (r1);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r3) + (r0);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a50ac;
L_001a518c:;
    /* nop/hint */
    if (N == V) { goto L_001a51e0; }
    r3 = (0x1a519cu) - (0x2a0u);
    r2 = 0xddu;
    r1 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32((sp + 0x80u));
    r3 = _cfg_rd16s((r2 + 0x8u));
    r1 = _cfg_rd16s((r1 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = (r0) + (r3);
    r3 = 0x1u;
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a51e0:;
    r1 = 0x83u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r3 = r0;
    if (Z || (N != V)) { goto L_001a5258; }
    r1 = 0x3u;
    r12 = (sp) + (0x4u);
    r2 = (0x1a5208u) + (0x1fcu);
    r0 = 0xddu;
    _cfg_wr32(sp, r1);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r6);
    }
    r0 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd16s((r3 + 0xau));
    r3 = _cfg_rd16s((r3 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r2 + 0x8u));
    r0 = (r0) + (r1);
    r1 = (r2) + (r3);
    r2 = _cfg_rd32((sp + 0x2cu));
    r3 = 0x1u;
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a52b0;
L_001a5258:;
    /* nop/hint */
    if (N == V) { goto L_001a52b0; }
    r12 = (0x0u) - (r6);
    r2 = (0x1a526cu) + (0x198u);
    r0 = 0x3u;
    r1 = 0xddu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd16s((r3 + 0xau));
    r3 = _cfg_rd16s((r3 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r2 + 0x8u));
    r0 = (r0) + (r1);
    r1 = (r2) + (r3);
    r2 = _cfg_rd32((sp + 0x2cu));
    r3 = 0x1u;
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a52b0:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r1 = (r4) + (0x7bu);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x80u), r0);
    r1 = 0x6eu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001a5de0; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001a5300; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a5de0; }
L_001a5300:;
    (void)_cfg_sub_f(r5, 0xc8u, N, Z, C, V);
    if (N == V) { goto L_001a5c80; }
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = 0xc8u;
    r3 = 0x6eu;
    r0 = (r0) - (r6);
    _cfg_wr32((sp + 0x8u), r0);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr32(sp, r1);
    r1 = r3;
    r0 = 0x1au;
    _cfg_wr32((sp + 0x10u), r2);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0xcu), r2);
    r2 = _cfg_rd16s(r2);
    r0 = (r2 << 12u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = (r0) * (r2);
    r1 = _cfg_asr32(r1, 12u);
    _cfg_wr32((sp + 0x34u), r1);
    if (Z || (N != V)) { goto L_001a5370; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x1u; }
    if (Z || (N != V)) { _cfg_wr32((sp + 0x34u), r1); }
L_001a5370:;
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd16s((r1 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001a53ec; }
    r1 = (r5) - (r6);
    r0 = 0x6eu;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = 0xc8u;
    _cfg_wr32(sp, r1);
    r1 = r0;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd16s(r0);
    r0 = (r0 << 12u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r0) * (r1);
    r0 = _cfg_asr32(r0, 12u);
    _cfg_wr32((sp + 0x34u), r0);
    if (Z || (N != V)) { goto L_001a53e4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
    if (Z || (N != V)) { _cfg_wr32((sp + 0x34u), r0); }
L_001a53e4:;
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd16s((r0 + 0x2u));
L_001a53ec:;
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = (r1) + (r0);
    r0 = 0xddu;
    goto L_001a5410;
L_001a5410:;
    r3 = _cfg_rd32((sp + 0x34u));
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r2 = 0x6eu;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x38u));
    if (Z) { goto L_001a56e0; }
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x30u), r0);
    if (Z || (N != V)) { goto L_001a582c; }
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = 0xc8u;
    r2 = 0x6fu;
    r0 = (r5) - (r0);
    _cfg_wr32(sp, r1);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr32((sp + 0xcu), r0);
    r1 = r2;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0x8u), r0);
    r2 = _cfg_rd16s(r0);
    r0 = (r2 << 12u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = (r1) * (r0);
    r0 = _cfg_asr32(r1, 12u);
    _cfg_wr32((sp + 0x10u), r0);
    if (Z || (N != V)) { goto L_001a54c0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
    if (Z || (N != V)) { _cfg_wr32((sp + 0x10u), r0); }
L_001a54c0:;
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16s((r0 + 0x2u));
    _cfg_wr32((sp + 0x14u), r0);
    if (Z || (N != V)) { goto L_001a568c; }
    r1 = _cfg_rd8((r11 + 0xb8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a568c; }
    r1 = 0xc8u;
    r2 = 0x76u;
    _cfg_wr32(sp, r1);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r6)));
    r1 = r2;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0x8u), r0);
    r2 = _cfg_rd16s(r0);
    r0 = (r2 << 12u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = (r0) * (r6);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = _cfg_asr32(r1, 12u);
    _cfg_wr32((sp + 0x30u), r1);
    if (Z || (N != V)) { goto L_001a5534; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x1u; }
    if (Z || (N != V)) { _cfg_wr32((sp + 0x30u), r1); }
L_001a5534:;
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32((sp + 0x80u));
    r3 = _cfg_rd32((sp + 0x30u));
    r0 = _cfg_rd16s((r0 + 0x2u));
    _cfg_wr32((sp + 0x18u), r0);
    r1 = _cfg_rd16s((r1 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = 0xddu;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = (r1) + (r2);
    r2 = _cfg_rd32((sp + 0x18u));
    r0 = 0x2u;
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = _cfg_rd32((sp + 0x24u));
    r2 = _cfg_rd32((sp + 0x34u));
    r3 = (r1) + (r2);
    r2 = 0x76u;
    r1 = 0x1au;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x3cu));
    r0 = (r1) + (0x15cu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = 0x44ea00u;
    r2 = 0x0u;
    r0 = 0x6u;
    r6 = _cfg_rd32(r1);
    r1 = 0x1u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x2acu);
    r2 = r0;
    r1 = _cfg_rd32(r6);
    r3 = (r6) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r0);
    r3 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r2, N, Z, C, V); }
    if (Z) { goto L_001a55f4; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r1);
L_001a55f4:;
    r1 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r3 = _cfg_rd32((sp + 0x18u));
    r0 = 0xdeu;
    r1 = _cfg_rd16s((r1 + 0xau));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = 0x2u;
    r1 = (r1) + (r2);
    r2 = _cfg_rd32((sp + 0x30u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd32((sp + 0x24u));
    r2 = _cfg_rd32((sp + 0x34u));
    r3 = (r1) + (r2);
    r2 = 0x77u;
    r1 = 0x1au;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    r1 = 0x44ea00u;
    r2 = 0x0u;
    r0 = 0x6u;
    r6 = _cfg_rd32(r1);
    r1 = 0x7u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x2acu);
    r1 = _cfg_rd32(r6);
    r3 = (r6) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r0);
    r3 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001a5684; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r1);
L_001a5684:;
    s[0] = s[18];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a568c:;
    r1 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = 0xddu;
    r1 = _cfg_rd16s((r1 + 0xau));
    r1 = (r1) + (r2);
    r2 = (sp) + (0x10u);
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = 0x6fu;
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = _cfg_rd32((sp + 0x34u));
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x30u));
    r3 = (r1) + (r0);
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a5de0;
L_001a56e0:;
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_001a5784; }
    r1 = (r5) - (r0);
    r0 = 0x6fu;
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = 0xc8u;
    _cfg_wr32(sp, r1);
    r1 = r0;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd16s(r0);
    r0 = (r0 << 12u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r0) * (r6);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r2 = _cfg_asr32(r0, 12u);
    if (Z || (N != V)) { goto L_001a5738; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r2 = 0x1u; }
L_001a5738:;
    r0 = _cfg_rd32((sp + 0x8u));
    r3 = _cfg_rd32((sp + 0x2cu));
    r12 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = 0xddu;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = (r1) + (r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = 0x6fu;
    r0 = _cfg_rd32((sp + 0x34u));
    r1 = _cfg_rd32((sp + 0x24u));
    r3 = (r1) + (r0);
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a5de0;
L_001a5784:;
    /* nop/hint */
    if (N == V) { goto L_001a5de0; }
    r1 = (r0) - (r5);
    r0 = 0x71u;
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = 0xc8u;
    _cfg_wr32(sp, r1);
    r1 = r0;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd16s(r0);
    r0 = (r0 << 12u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r0) * (r6);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r3 = _cfg_asr32(r0, 12u);
    if (Z || (N != V)) { goto L_001a57dc; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r3 = 0x1u; }
L_001a57dc:;
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r12 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = 0xddu;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = (r1) + (r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = 0x71u;
    r0 = _cfg_rd32((sp + 0x34u));
    r1 = _cfg_rd32((sp + 0x24u));
    r0 = (r0) - (r3);
    r3 = (r0) + (r1);
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a5de0;
L_001a582c:;
    /* nop/hint */
    if (N == V) { goto L_001a5ac4; }
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = 0xc8u;
    r2 = 0x71u;
    r0 = (r0) - (r5);
    _cfg_wr32(sp, r1);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr32((sp + 0x8u), r0);
    r1 = r2;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0xcu), r0);
    r2 = _cfg_rd16s(r0);
    r0 = (r2 << 12u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = (r1) * (r0);
    r0 = _cfg_asr32(r1, 12u);
    _cfg_wr32((sp + 0x10u), r0);
    if (Z || (N != V)) { goto L_001a589c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
    if (Z || (N != V)) { _cfg_wr32((sp + 0x10u), r0); }
L_001a589c:;
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16s((r0 + 0x2u));
    _cfg_wr32((sp + 0x14u), r0);
    if (Z || (N != V)) { goto L_001a5a6c; }
    r1 = _cfg_rd8((r11 + 0xb8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a5a6c; }
    r1 = 0xc8u;
    r2 = 0x76u;
    _cfg_wr32(sp, r1);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r6)));
    r1 = r2;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0xcu), r0);
    r2 = _cfg_rd16s(r0);
    r0 = (r2 << 12u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = (r0) * (r6);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = _cfg_asr32(r1, 12u);
    _cfg_wr32((sp + 0x30u), r1);
    if (Z || (N != V)) { goto L_001a5910; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x1u; }
    if (Z || (N != V)) { _cfg_wr32((sp + 0x30u), r1); }
L_001a5910:;
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32((sp + 0x80u));
    r0 = _cfg_rd16s((r0 + 0x2u));
    _cfg_wr32((sp + 0x18u), r0);
    r1 = _cfg_rd16s((r1 + 0xau));
    { u32 _a = (sp + 0x2cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = 0xddu;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = (r1) + (r2);
    r2 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = _cfg_rd32((sp + 0x34u));
    r2 = 0x76u;
    r0 = (r1) - (r0);
    r1 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32((sp + 0x20u), r0);
    r3 = (r0) + (r1);
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x3cu));
    r0 = (r1) + (0x15cu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = 0x44ea00u;
    r2 = 0x0u;
    r0 = 0x6u;
    r6 = _cfg_rd32(r1);
    r1 = 0x1u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x2acu);
    r2 = r0;
    r1 = _cfg_rd32(r6);
    r3 = (r6) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r0);
    r3 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r2, N, Z, C, V); }
    if (Z) { goto L_001a59d8; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r1);
L_001a59d8:;
    r1 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r3 = _cfg_rd32((sp + 0x18u));
    r0 = 0xdeu;
    r1 = _cfg_rd16s((r1 + 0xau));
    _cfg_wr32((sp + 0xcu), r0);
    r1 = (r1) + (r2);
    r2 = _cfg_rd32((sp + 0x30u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = 0x77u;
    { u32 _a = (sp + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = (r0) + (r1);
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    r1 = 0x44ea00u;
    r2 = 0x0u;
    r0 = 0x6u;
    r6 = _cfg_rd32(r1);
    r1 = 0x7u;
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
    if (Z) { goto L_001a5a64; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r1);
L_001a5a64:;
    s[0] = s[18];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a5a6c:;
    r1 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = 0xddu;
    r1 = _cfg_rd16s((r1 + 0xau));
    _cfg_wr32((sp + 0xcu), r0);
    r1 = (r1) + (r2);
    { u32 _a = (sp + 0x10u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = 0x71u;
    r0 = _cfg_rd32((sp + 0x34u));
    r1 = _cfg_rd32((sp + 0x10u));
    r1 = (r0) - (r1);
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = (r0) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r3 = (r0) + (r1);
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a5de0;
L_001a5ac4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001a5de0; }
    r1 = 0xc8u;
    r0 = 0x76u;
    _cfg_wr32(sp, r1);
    r1 = r0;
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r6)));
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd16s(r0);
    r0 = (r0 << 12u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r0) * (r6);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = _cfg_asr32(r0, 12u);
    _cfg_wr32((sp + 0x30u), r0);
    if (Z || (N != V)) { goto L_001a5b20; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
    if (Z || (N != V)) { _cfg_wr32((sp + 0x30u), r0); }
L_001a5b20:;
    r0 = _cfg_rd32((sp + 0x8u));
    r3 = _cfg_rd32((sp + 0x30u));
    r2 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd32((sp + 0x80u));
    _cfg_wr32((sp + 0x18u), r2);
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r0 + 0xau));
    _cfg_wr32((sp + 0x8u), r2);
    r2 = 0x76u;
    r1 = (r1) + (r0);
    r0 = 0xddu;
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = _cfg_rd32((sp + 0x34u));
    r3 = (r0) + (r1);
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x15cu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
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
    if (Z) { goto L_001a5bd4; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
L_001a5bd4:;
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = _cfg_rd32((sp + 0x18u));
    r0 = _cfg_rd16s((r0 + 0xau));
    r3 = (r0) + (r1);
    r0 = 0xdeu;
    r1 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0x77u;
    r0 = _cfg_rd32((sp + 0x34u));
    r1 = _cfg_rd32((sp + 0x24u));
    r3 = (r1) + (r0);
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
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
    if (Z) { goto L_001a5c6c; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
L_001a5c6c:;
    s[0] = s[18];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a5de0;
L_001a5c80:;
    r0 = (r5) - (0x300u);
    r0 = _cfg_sub_f(r0, 0xe7u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32((sp + 0x2cu));
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = _cfg_rd16s((r0 + 0xau));
    r0 = (r0) + (r1);
    r1 = 0xddu;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    if (!Z) { goto L_001a5e24; }
    r2 = 0x74u;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd32((sp + 0x10u));
    r12 = _cfg_rd16s((r0 + 0xau));
    r6 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) + (r12);
    r12 = _cfg_rd32((sp + 0x2cu));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r12);
    r0 = (r0) + (r6);
    r0 = __h18_call_002b68dc(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r6 = _cfg_rd32(r0);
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
    if (Z) { goto L_001a5d40; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
L_001a5d40:;
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x44u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = (r1) + (r2);
    r6 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x44u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((sp + 0x24u));
    r0 = 0xddu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = (r1) + (r2);
    r2 = 0x75u;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
    if (!Z) { goto L_001a5f50; }
L_001a5dd8:;
    /* nop/hint */
    r0 = __h18_call_002b67f8(r0, r1, r2, r3);
L_001a5de0:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_001a4de8; }
    s[0] = s[19];
    r2 = 0x17u;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = 0xffu;
    /* nop/hint */
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a5f64; }
    goto L_001a651c;
L_001a5e24:;
    r2 = 0x72u;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd32((sp + 0x10u));
    r12 = _cfg_rd16s((r0 + 0xau));
    r6 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) + (r12);
    r12 = _cfg_rd32((sp + 0x2cu));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r12);
    r0 = (r0) + (r6);
    r0 = __h18_call_002b68dc(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r6 = _cfg_rd32(r0);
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
    if (Z) { goto L_001a5ebc; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
L_001a5ebc:;
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x44u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x80u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd16s((r1 + 0xau));
    r0 = (r0) + (r2);
    r6 = (r0) + (r1);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x44u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((sp + 0x24u));
    r0 = 0xddu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = (r1) + (r2);
    r2 = 0x73u;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
    if (Z) { goto L_001a5dd8; }
L_001a5f50:;
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
    goto L_001a5dd8;
L_001a5f64:;
    r0 = _cfg_rd8((r11 + 0x62u));
    r4 = _cfg_rd16s((r8 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a60d8; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0xddu;
    r3 = _cfg_rd32((sp + 0x24u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xe6u;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r9 + 0xc0u));
    r1 = _cfg_rd16s((r8 + 0x10u));
    r5 = (r0) - (r1);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r4 = (0x0u) - (r5); }
    if (!Z && (N == V)) { r4 = r5; }
    if (Z) { goto L_001a60a4; }
    r1 = 0xdbu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) - (0xau);
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (C) { goto L_001a5fe4; }
    r1 = 0xdau;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    goto L_001a6000;
L_001a5fe4:;
    r0 = (r4) - (0x64u);
    (void)_cfg_sub_f(r0, 0x384u, N, Z, C, V);
    if (C) { goto L_001a6000; }
    r1 = 0xd9u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
L_001a6000:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001a605c; }
    r0 = 0xfa282d00u;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r5 = (sp) + (0xcu);
    r1 = (0x1a601cu) + (0x308u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = (0x1a6024u) + (0x304u);
    r2 = 0xddu;
    r0 = 0x3u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r3 = 0x0u;
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r6 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a60a4;
L_001a605c:;
    r0 = 0x72e02700u;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r5 = (sp) + (0xcu);
    r1 = (0x1a6070u) + (0x2c4u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = (0x1a6078u) + (0x2b0u);
    r2 = 0xddu;
    r0 = 0x3u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r3 = 0x0u;
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r6 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a60a4:;
    r0 = _cfg_rd16s((r9 + 0xc0u));
    r1 = _cfg_rd16s((r8 + 0x10u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (Z) { r0 = 0xffu; }
    if (Z || (N != V)) { goto L_001a60d0; }
    r0 = 0x72e027ffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a60d4;
L_001a60d0:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a60d4:;
    r4 = _cfg_rd16s((r9 + 0xc0u));
L_001a60d8:;
    r1 = 0x8du;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = (sp) + (0x8u);
    r1 = (0x1a60f0u) + (0x250u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0xddu;
    r2 = 0x3u;
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0x1u;
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001a6344; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a651c; }
    r0 = _cfg_rd8((r11 + 0x62u));
    r4 = _cfg_rd16s((r8 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a62c8; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0xddu;
    r3 = _cfg_rd32((sp + 0x24u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xe7u;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r9 + 0xc2u));
    r1 = _cfg_rd16s((r8 + 0x12u));
    r5 = (r0) - (r1);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r4 = (0x0u) - (r5); }
    if (!Z && (N == V)) { r4 = r5; }
    if (Z) { goto L_001a6294; }
    r1 = 0xe1u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) - (0xau);
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (C) { goto L_001a61c4; }
    r1 = 0xe0u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    goto L_001a61e0;
L_001a61c4:;
    r0 = (r4) - (0x64u);
    (void)_cfg_sub_f(r0, 0x384u, N, Z, C, V);
    if (C) { goto L_001a61e0; }
    r1 = 0xdfu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
L_001a61e0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001a6244; }
    r0 = 0xfa282d00u;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r1 = (0x1a61f8u) + (0x130u);
    _cfg_wr32((sp + 0x8u), r1);
    r2 = 0xddu;
    r3 = 0x3u;
    r1 = (sp) + (0xcu);
    r0 = (0x1a620cu) + (0x118u);
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32(sp, r3);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0x0u;
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r6 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a6294;
L_001a6244:;
    r0 = 0x72e02700u;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r1 = (0x1a6254u) + (0xd4u);
    _cfg_wr32((sp + 0x8u), r1);
    r2 = 0xddu;
    r3 = 0x3u;
    r1 = (sp) + (0xcu);
    r0 = (0x1a6268u) + (0xccu);
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32(sp, r3);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0x0u;
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r6 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a6294:;
    r0 = _cfg_rd16s((r9 + 0xc2u));
    r1 = _cfg_rd16s((r8 + 0x12u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (Z) { r0 = 0xffu; }
    if (Z || (N != V)) { goto L_001a62c0; }
    r0 = 0x72e027ffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a62c4;
L_001a62c0:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a62c4:;
    r4 = _cfg_rd16s((r9 + 0xc2u));
L_001a62c8:;
    r1 = 0x91u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = 0x3u;
    r5 = (sp) + (0x4u);
    r2 = (0x1a62e4u) + (0x5cu);
    r1 = 0xddu;
    _cfg_wr32(sp, r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r4);
    }
    r3 = 0x1u;
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a651c;
L_001a6344:;
    r0 = _cfg_rd8((r11 + 0xb9u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001a651c; }
    r0 = _cfg_rd8((r11 + 0x62u));
    r4 = _cfg_rd16s((r8 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a64d4; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0xddu;
    r3 = _cfg_rd32((sp + 0x24u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xe7u;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r9 + 0xc2u));
    r1 = _cfg_rd16s((r8 + 0x12u));
    r5 = (r0) - (r1);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r4 = (0x0u) - (r5); }
    if (!Z && (N == V)) { r4 = r5; }
    if (Z) { goto L_001a64a0; }
    r1 = 0xe1u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) - (0xau);
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (C) { goto L_001a63d0; }
    r1 = 0xe0u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    goto L_001a63ec;
L_001a63d0:;
    r0 = (r4) - (0x64u);
    (void)_cfg_sub_f(r0, 0x384u, N, Z, C, V);
    if (C) { goto L_001a63ec; }
    r1 = 0xdfu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
L_001a63ec:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001a6450; }
    r0 = 0xfa282d00u;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r1 = (0x1a6404u) - (0xdcu);
    _cfg_wr32((sp + 0x8u), r1);
    r2 = 0xddu;
    r3 = 0x3u;
    r1 = (sp) + (0xcu);
    r0 = (0x1a6418u) - (0xf4u);
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32(sp, r3);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0x0u;
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r6 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a64a0;
L_001a6450:;
    r0 = 0x72e02700u;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r1 = (0x1a6460u) - (0x138u);
    _cfg_wr32((sp + 0x8u), r1);
    r2 = 0xddu;
    r3 = 0x3u;
    r1 = (sp) + (0xcu);
    r0 = (0x1a6474u) - (0x140u);
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32(sp, r3);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0x0u;
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r6 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a64a0:;
    r0 = _cfg_rd16s((r9 + 0xc2u));
    r1 = _cfg_rd16s((r8 + 0x12u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = 0xdc0f14ffu; }
    if (Z) { r0 = 0xffu; }
    if (Z || (N != V)) { goto L_001a64cc; }
    r0 = 0x72e027ffu;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a64d0;
L_001a64cc:;
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_001a64d0:;
    r4 = _cfg_rd16s((r9 + 0xc2u));
L_001a64d4:;
    r1 = 0x91u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = 0x3u;
    r5 = (sp) + (0x4u);
    r2 = (0x1a64f0u) - (0x1b0u);
    r1 = 0xddu;
    _cfg_wr32(sp, r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r4);
    }
    r3 = 0x1u;
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001a651c:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r11 + 0x62u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001a6558; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0xddu;
    r3 = _cfg_rd32((sp + 0x24u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0x93u;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001a6558:;
    r0 = _cfg_rd8((r11 + 0x71u));
    r5 = 0x0u;
    r4 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001a6594; }
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001a66a0; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001a6594; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a66a0; }
L_001a6594:;
    r3 = _cfg_rd16((r8 + 0x14u));
    r0 = 0x1u;
    r1 = 0x0u;
    r2 = 0x5u;
    r12 = r0;
L_001a65a8:;
    _cfg_logic_f((r3) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r12 << (r0 & 31u)))), N, Z);
    r0 = (r0) + (0x1u);
    if (!Z) { r4 = (r4) + (0x1u); }
    _cfg_logic_f((r3) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r12 << (r0 & 31u)))), N, Z);
    if (!Z) { r1 = (r1) + (0x1u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_001a65a8; }
    r0 = (r4) + (r1);
    r4 = 0x1u;
    r7 = (0x6u) - (r0);
L_001a65d4:;
    r1 = _cfg_rd16((r8 + 0x14u));
    r0 = 0x1u;
    _cfg_logic_f((r1) & ((((r4 & 0xFFu) >= 32u) ? 0u : (r0 << (r4 & 31u)))), N, Z);
    if (Z) { goto L_001a6694; }
    r0 = (0x1du) - (r5);
    s[0] = s[19];
    r2 = (r0) - (r7);
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r9 = (r7) + (r5);
    r1 = (r9) + (0xa9u);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r6 = r0;
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = _cfg_rd32((sp + 0x24u));
    r0 = (r0) + (r2);
    r2 = 0xd3u;
    r0 = __h18_call_00288aac(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r6 + 0xau));
    r0 = _cfg_rd32((sp + 0x2cu));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r2 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (r3) + (r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r3 = 0xd3u;
    r6 = r0;
    r0 = __h18_call_002889f8(r0, r1, r2, r3);
    r1 = (r9) + (0xafu);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0xd3u;
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = r6;
    r0 = __h18_call_002d84ac(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N == V) { goto L_001a66a0; }
L_001a6694:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_001a65d4; }
L_001a66a0:;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001a697c; }
    r0 = _cfg_rd8((r10 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a697c; }
    s[0] = s[21];
    r2 = 0xau;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    r5 = 0xddu;
    r2 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = _cfg_rd32((sp + 0x24u));
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r4 = 0x0u;
    /* nop/hint */
    goto L_001a6758;
L_001a66fc:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_001a6758; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_001a6764; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { goto L_001a6784; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (Z) { r9 = 0x12du; }
    if (Z) { r5 = _cfg_rd16((r8 + 0x40u)); }
    if (Z) { goto L_001a67a0; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { r9 = 0x1a5u; }
    if (Z) { r5 = _cfg_rd16((r8 + 0x42u)); }
    if (Z) { goto L_001a67a0; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (Z) { r9 = 0x21du; }
    if (Z) { r5 = _cfg_rd16((r8 + 0x44u)); }
    if (Z) { goto L_001a67a0; }
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (Z) { r9 = 0x295u; }
    if (Z) { r5 = _cfg_rd16((r8 + 0x46u)); }
    goto L_001a67a0;
L_001a6758:;
    r5 = _cfg_rd16((r8 + 0x3au));
    r9 = 0x3du;
    goto L_001a67a0;
L_001a6764:;
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x2u; }
    if (Z) { goto L_001a66fc; }
    r5 = _cfg_rd16((r8 + 0x3cu));
    r9 = 0xb5u;
    goto L_001a67a0;
L_001a6784:;
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x3u; }
    if (Z) { goto L_001a66fc; }
    r9 = 0x30du;
    r5 = _cfg_rd16((r8 + 0x3eu));
L_001a67a0:;
    s[0] = s[17];
    r2 = 0xau;
    r1 = (sp) + (0x2cu);
    r0 = (sp) + (0x24u);
    r0 = __h18_call_00289158(r0, r1, r2, r3);
    r1 = (r4) + (0xa2u);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8s((r10 + 0xeeu));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_001a680c; }
    r1 = _cfg_rd16s((r6 + 0xau));
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x3u;
    r0 = (r0) + (r1);
    r1 = 0xddu;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = _cfg_rd32((sp + 0x24u));
    r3 = (r0) + (r1);
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a683c;
L_001a680c:;
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x2u;
    r0 = (r0) + (r1);
    r1 = 0xddu;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd16s((r6 + 0x8u));
    r0 = _cfg_rd32((sp + 0x24u));
    r3 = (r1) + (r0);
    r1 = 0x1au;
    r0 = r2;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_001a683c:;
    r1 = 0xa0u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    r3 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r6 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = _cfg_rd16s((r6 + 0xau));
    r0 = (r0) + (r2);
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = (r1) + (r3);
    r3 = 0xe2u;
    r2 = (r2) + (r1);
    r1 = _cfg_rd32((sp + 0x24u));
    r1 = (r1) + (r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r9)));
    r0 = __h18_call_002be548(r0, r1, r2, r3);
    r1 = 0xa1u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = r0;
    if (Z || (N != V)) { goto L_001a6910; }
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (Z) { goto L_001a6970; }
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r7 + 0x8u));
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    r3 = (r3) + (r12);
    s[2] = s[16];
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x24u));
    s[1] = r1;
    s[4] = s[18];
    r0 = (r0) + (r3);
    s[0] = r0;
    s[3] = s[2];
    r1 = 0xffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = 0x2u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a6970;
L_001a6910:;
    r1 = (0x1a6918u) + (0x318u);
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = _cfg_rd16s((r7 + 0x8u));
    r2 = _cfg_rd16s((r6 + 0xau));
    r3 = _cfg_rd16s((r7 + 0xau));
    r0 = (r0) + (r1);
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = (r2) + (r3);
    s[4] = s[18];
    r1 = (r1) + (r2);
    r2 = _cfg_rd32((sp + 0x24u));
    s[0] = r1;
    r1 = 0xffu;
    r0 = (r0) + (r2);
    s[2] = r0;
    r2 = (sp) + (0x40u);
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[16];
    s[3] = s[2];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_001a6970:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (N != V) { goto L_001a66fc; }
L_001a697c:;
    r0 = _cfg_rd8((r11 + 0xb4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a6b58; }
    r5 = 0x44ea00u;
    s[0] = s[21];
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((sp + 0x24u), s[0]);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x274u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_001a6a7c; }
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r4 = _cfg_rd32(r5);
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
    if (Z) { goto L_001a6a08; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001a6a08:;
    r0 = 0xddu;
    r6 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = _cfg_rd32((sp + 0x24u));
    r2 = 0xc6u;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
    if (Z) { goto L_001a6a74; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_001a6a74:;
    s[0] = s[18];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a6a7c:;
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (0x300u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_001a6b58; }
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r4 = _cfg_rd32(r5);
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
    if (Z) { goto L_001a6ae4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001a6ae4:;
    r0 = 0xddu;
    r6 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = _cfg_rd32((sp + 0x24u));
    r2 = 0xc6u;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
    if (Z) { goto L_001a6b50; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_001a6b50:;
    s[0] = s[18];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a6b58:;
    s[0] = s[18];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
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
    if (Z) { goto L_001a6bac; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001a6bac:;
    r4 = _cfg_rd32(r5);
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
    if (Z) { goto L_001a6bf8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001a6bf8:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = 0x0u;
L_001a6c10:;
    sp = (sp) + (0xa4u);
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}
void Status_DrawUp(void* p) {
    __h18_lift_001a310c(static_cast<u32>(reinterpret_cast<uintptr_t>(p)), 0, 0, 0);
}

#if 0
void Status_DrawUp(void* arg) {
    (void)arg;
    StatusWork* work = g_StatusManager.work;
    if (work == nullptr || work->flag_1e61 == 0) {
        return;
    }

    UiGpu_BeginPass(g_AsdGpuState);
    UiGpu_SetViewportParams(1, 0);

    auto* layer = reinterpret_cast<u32*>(g_AsdGpuState + 0x124C);
    const u32 old_depth = *layer;
    *layer = old_depth + 1;
    auto* layer_entry = reinterpret_cast<u32*>(g_AsdGpuState + 0x124C + 8);
    layer_entry[*layer] = 1;

    const u8 state = work->sub_menu_state;
    if (state == 3 || state == 9) {
        // Detailed Affinity & Resistance View (Upper Screen)
        s32 out_x = 0;
        s32 out_y = 0;
        Status_Destroy(&out_x, &out_y, 9, 0.35f);
        UiSprite_DrawPanelDirect(2, 0x1A, 0x0A, out_x, out_y, 1);

        // Draw 8 elemental affinity icons and resistances
        for (s32 elem = 0; elem < 8; ++elem) {
            Status_Destroy(&out_x, &out_y, elem, 0.35f);
            UiSprite_DrawPanelDirect(2, 0x1A, 0x10 + elem, out_x, out_y, 1);
        }
    } else {
        // Main Status View (Upper Stereoscopic Screen)
        s32 base_x = 0;
        s32 base_y = 0;
        Status_Destroy(&base_x, &base_y, 0, 0.33f);

        // Frame and Demon Portrait Backdrop
        UiGpu_SetAlphaBlend(1.0f);
        UiSprite_DrawPanelDirect(2, 0x1A, 0x01, base_x, base_y, 1);

        // Parameters (St, Dx, Ma, Ag, Lu)
        for (s32 stat = 0; stat < 5; ++stat) {
            s32 px = 0;
            s32 py = 0;
            Status_Destroy(&px, &py, 1 + stat, 0.33f);
            UiSprite_DrawPanelDirect(2, 0x1A, 0x20 + stat, px, py, 1);
        }

        // Skill list slots (1..8)
        for (s32 slot = 0; slot < 8; ++slot) {
            s32 sx = 0;
            s32 sy = 0;
            Status_Destroy(&sx, &sy, 6 + slot, 0.33f);
            UiSprite_DrawPanelDirect(2, 0x1A, 0x30 + slot, sx, sy, 1);
        }

        // L/R shoulder prompts
        Status_HandleLRPrompt();
    }

    // Restore render state and finish stereoscopic pass
    if (*layer > 0) {
        *layer = *layer - 1;
    }
    UiGpu_EndPass1(g_AsdGpuState);
    UiGpu_EndPass2(g_AsdGpuState);
}
#endif


// DECOMP_FUNC(0x001ddaf8, 36)
extern "C" u32 Status_GetField1E64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x1ddb18u))) : (0x0u);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t1 + t0)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x001ddb1c, 36)
extern "C" u32 __h18_lift_001ddb1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_IsState8");
extern "C" u32 __h18_lift_001ddb1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e140u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x2dcu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00203338, 24)
void Status_SetActiveDemonId(u16 demon_id) {
    // Preserve the ROM's absolute manager-base load and +4 work-pointer read.
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    auto* active_region = reinterpret_cast<volatile u8*>(manager->work) + 0x1E00;
    asm volatile("" : "+r"(active_region));
    auto* active_id = reinterpret_cast<volatile u16*>(
        active_region + (offsetof(StatusWork, active_demon_id) - 0x1E00));
    *active_id = demon_id;
}

// DECOMP_FUNC(0x0022e694, 32)
extern "C" u32 Status_SetFlag1E65(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1e00u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((t1 + 0x65u)) : (t1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x0022e6b4, 24)
bool Status_IsActive() {
    // Pin this image's base literal; the empty barrier retains the +4 load.
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    return manager->work != nullptr;
}

// DECOMP_FUNC(0x0026abc0, 32)
extern "C" u32 Status_SetMode1E71(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1e00u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((t1 + 0x71u)) : (t1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x0026b810, 32)
extern "C" u32 Status_SetMode1EB9(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1e00u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((t1 + 0xb9u)) : (t1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x0026c8a8, 24)
extern "C" u32 __h18_lift_0026c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetFlag1E63");
extern "C" u32 __h18_lift_0026c8a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e140u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x1e00u);
    r0 = _cfg_rd8s((r0 + 0x63u));
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0026d8dc, 52)


//
extern "C" u32 __h18_lift_0026d8dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_ResetAffinityView");
extern "C" u32 __h18_lift_0026d8dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e140u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x0u;
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x12e4u;
    _cfg_wr32((r0 + r4), r5);
    r0 = __h18_call_00293e4c(r0, r1, r2, r3);
    r4 = (r4) + (0x1e00u);
    r4 = (r4) + (0x63u);
    _cfg_wr8(r4, r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00288408, 28)
u8 Status_GetSubMenuState() {
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    StatusWork* work = manager->work;
    auto* field = reinterpret_cast<u8*>(work) + 0x1E00;
    asm volatile("" : "+r"(field));
    field += 0x67;
    asm volatile("" : "+r"(field));
    return *field;
}
// DECOMP_FUNC(0x00289158, 112)


//
void Status_Destroy(s32* out_x, s32* out_y, s32 panel_idx, f32 scale) {
    const auto* sprite = reinterpret_cast<const UiAnimSprite*>(
        &g_StatusManager.work->raw_panels[(0x44 - 0x18) + panel_idx * 0x8C]);
    const s32 pos_x = UiAnimSprite_GetPosX(sprite);
    const f32 offset_x = UiGpu_TransformCoord(g_AsdGpuState, scale);
    *out_x = static_cast<s32>(offset_x) + pos_x;
    *out_y = UiAnimSprite_GetPosY(sprite);
}

// DECOMP_FUNC(0x0028c2a8, 1448)
// Verified ARM-state entry/exit and referenced local literal/table bytes.
extern "C" u32 __h18_lift_0028c2a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_Init");
extern "C" u32 __h18_lift_0028c2a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r8 = 0x44e140u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x1cu);
    r0 = _cfg_rd8s(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028c838; }
    r0 = _cfg_rd32((r8 + 0x4u));
    r5 = 0x1ebcu;
    r9 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028c300; }
    r1 = 0xaefu;
    r0 = (0x28c2e4u) + (0x3b4u);
    r0 = r0;
    r1 = 0x100u;
    r3 = r5;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x4u), r0);
L_0028c300:;
    r4 = r0;
    r1 = r5;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x18f560u;
    r5 = 0x0u;
    r3 = r5;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = r5;
    r1 = 0x2u;
    r0 = (0x28c32cu) + (0x3a0u);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r6 = 0x1cddf8u;
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x65u;
    r0 = (0x28c350u) + (0x38cu);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = 0xccu;
    r0 = (0x28c378u) + (0x37cu);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r6 = 0x1a310cu;
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x7du;
    r0 = (0x28c3a4u) + (0x36cu);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = 0xdbu;
    r0 = (0x28c3ccu) + (0x358u);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002d931c(r0, r1, r2, r3);
    r4 = _cfg_rd32((r8 + 0x4u));
    r12 = 0x1eb8u;
    r6 = (~(0x0u));
    r1 = (r4) + (0x1200u);
    r0 = (r4) + (0x1000u);
    _cfg_wr16((r1 + 0xfcu), r5);
    _cfg_wr16((r1 + 0xfeu), r6);
    _cfg_wr8((r0 + 0x2efu), r6);
    r3 = (r12) | (_cfg_asr32(r12, 12u));
    _cfg_wr8((r0 + 0x2f4u), r5);
    r2 = (r3) - (0x58u);
    _cfg_wr8((r12 + r4), r9);
    r1 = (r2) - (0x1u);
    _cfg_wr8((r8 + 0x2u), r5);
    _cfg_wr8((r3 + r4), r9);
    r12 = (r1) | (_cfg_asr32(r1, 11u));
    _cfg_wr8((r2 + r4), r9);
    _cfg_wr8((r1 + r4), r5);
    _cfg_wr8((r12 + r4), r5);
    r6 = (r1) | (_cfg_asr32(r1, 7u));
    _cfg_wr32((r0 + 0x2dcu), r9);
    r3 = (r1) + (0x1du);
    _cfg_wr8((r6 + r4), r5);
    r0 = (r4) + (0x24u);
    _cfg_wr8((r3 + r4), r5);
    r0 = __h18_call_002c3344(r0, r1, r2, r3);
    r1 = 0x40795cu;
    r0 = 0x348u;
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x14u), r1);
    r2 = 0x90u;
    _cfg_wr32((sp + 0xcu), r5);
    _cfg_wr32((sp + 0x10u), r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = (r1) - (0x90u);
    r2 = 0xb4u;
    r1 = (r3) - (0xb4u);
    r0 = (r4) + (0x24u);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c32f8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    s[0] = s[16];
    r1 = 0x17u;
    r0 = (r4) + (0x38cu);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x38cu);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x18u);
    r3 = (r4) + (0x24u);
    r2 = 0x1u;
    r1 = 0x1au;
    r5 = r0;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xa4u);
    r3 = (r4) + (0x24u);
    r2 = 0x2u;
    r1 = 0x1au;
    r5 = r0;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x530u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x530u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1bcu);
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r5 = r0;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0028c574:;
    s[0] = s[16];
    r0 = ((r5 << 3u)) - (r5);
    r3 = (r4) + (0x24u);
    r0 = (r0) + ((r0 << 2u));
    r2 = 0x0u;
    r6 = (r4) + ((r0 << 2u));
    r7 = (r6) + (0x400u);
    r7 = (r7) + (0x3ecu);
    r1 = 0x1au;
    r0 = r7;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = r7;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r6 = (r6) + (0xc00u);
    s[0] = s[16];
    r6 = (r6) + (0x164u);
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = r6;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (N != V) { goto L_0028c574; }
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x44u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x6u;
    r0 = (r4) + (0x44u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x15cu);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r4) + (0x15cu);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x1e8u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x6u;
    r0 = (r4) + (0x1e8u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x274u);
    goto L_0028c744;
L_0028c744:;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x7u;
    r0 = (r4) + (0x274u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x300u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x8u;
    r0 = (r4) + (0x300u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0xd0u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = (r4) + (0xd0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r5 = r0;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x8u;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x2d4u);
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r5 = r0;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x9u;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r4) + (0x24u);
    r2 = 0x0u;
    r1 = 0x1au;
    r0 = (r4) + (0x760u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = (r4) + (0x760u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
L_0028c838:;
    r0 = _cfg_rd8(r8);
    r0 = (r0) + (0x1u);
    _cfg_wr8(r8, r0);
    sp = (sp) + (0x1cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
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
#if 0
// Partial semantic draft retained for reconstruction; not compiled.
[[maybe_unused]] static void Status_Init_Draft() {
    if (g_StatusManager.ref_count > 0) {
        return;
    }

    StatusWork* work = g_StatusManager.work;
    if (work == nullptr) {
        work = static_cast<StatusWork*>(
            AsdMem_Alloc(0x100, 0xAEF, 0, sizeof(StatusWork), 1));
        g_StatusManager.work = work;
    }

    AsdMem_Zero(work, sizeof(StatusWork));

    work->calc_task = AsdTask_CreateCalc("Status Calc", 2, 0, 0,
                                         Status_CalcTaskCallback, 0, 0);
    work->draw_back_up_left = AsdTask_CreateDraw("Status DrawBackUpLeft", 0x65, 0, 0,
                                                 Status_DrawBackUp, 0, 0, work->calc_task);
    work->draw_back_up_right = AsdTask_CreateDraw("Status DrawBackUpRight", 0xCC, 0, 0,
                                                  Status_DrawBackUp, 0, 0, work->calc_task);
    work->draw_up_left = AsdTask_CreateDraw("Status DrawUpLeft", 0x7D, 0, 0,
                                            Status_DrawUp, 0, 0, work->calc_task);
    work->draw_up_right = AsdTask_CreateDraw("Status DrawUpRight", 0xDB, 0, 0,
                                             Status_DrawUp, 0, 0, work->calc_task);

    StatusDown_Init();

    StatusWork* w = g_StatusManager.work;
    w->field_12fc = 0;
    w->field_12fe = 0xFFFF;
    w->mode_1eb8 = 1;
}
#endif

// DECOMP_FUNC(0x00293d64, 204)
s32 Status_HandleLRPrompt() {
    const StatusWork* work = g_StatusManager.work;
    const u8 state = work->sub_menu_state;
    if (state == 3 || state == 5 || state == 6 || state == 8 || state == 9) {
        return 1;
    }

    const u8 mode = work->main_menu_id;
    if (mode == 6 || mode == 8 || mode == 9 || mode == 10 || mode == 11 || mode == 7) {
        return 3;
    }
    if (mode == 14) {
        return 1;
    }
    const u8 prompt_flag = *reinterpret_cast<const u8*>(
        reinterpret_cast<const u8*>(work) + 0x12F1);
    if (mode == 0) {
        return prompt_flag == 0 ? 3 : 2;
    }
    return prompt_flag == 0 ? 4 : 2;
}

// DECOMP_FUNC(0x00293e4c, 520)
void Status_UpdateAffinityTable() {
    StatusWork* work = g_StatusManager.work;
    work->field_14 = 0;
    work->flag_1e63 = 1;

    const u8 mode = work->main_menu_id;
    u8* const work_bytes = reinterpret_cast<u8*>(work);
    u32* const display_state = reinterpret_cast<u32*>(work_bytes + 0x12e4);
    const u8* const affinity_lock = work_bytes + 0x12f1;

    if (mode == 0) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(1);
        }
        if (*affinity_lock == 0 && *display_state == 2) {
            StatusDown_SetDisplayMode(2);
        }
        return;
    }

    if (mode == 6) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(1);
        }
        if (*display_state == 2) {
            StatusDown_SetDisplayMode(5);
        }
        return;
    }

    if (mode == 8 || mode == 9 || mode == 10 || mode == 11 || mode == 7) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(1);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(4);
        }
        if (*display_state == 2) {
            StatusDown_SetDisplayMode(5);
        }
        return;
    }

    if (mode == 14) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        return;
    }

    if (mode == 13) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(1);
        }
        if (*affinity_lock != 0) {
            return;
        }
        if (*display_state == 2) {
            StatusDown_SetDisplayMode(4);
        }
        if (*display_state == 3) {
            StatusDown_SetDisplayMode(5);
        }
        return;
    }

    if (work->sub_menu_state == 6) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(1);
        }
        return;
    }

    if (*display_state == 0) {
        StatusDown_SetDisplayMode(0);
    }
    if (*display_state == 1) {
        StatusDown_SetDisplayMode(1);
    }
    if (*affinity_lock != 0) {
        return;
    }
    if (*display_state == 2) {
        StatusDown_SetDisplayMode(4);
    }
    if (*display_state == 3) {
        StatusDown_SetDisplayMode(5);
    }
}

// DECOMP_FUNC(0x00295010, 172)
f32 Status_GetCalculatedScale() {
    static constexpr f32 kBaseScale = 6.3f;
    static constexpr f32 kMaxScale = 4.5f;

    const StatusWork* work = g_StatusManager.work;
    f32 scale = kBaseScale;
    if (work->scale_calc_val > 0) {
        const u8 mode = work->unk_1ea4[0];
        if (mode == 0) {
            scale += static_cast<f32>(work->scale_calc_val) * 0.08f;
        } else if (mode == 1) {
            scale += static_cast<f32>(work->scale_calc_val) * 0.105f;
        } else if (mode == 2) {
            scale += static_cast<f32>(work->scale_calc_val) * 0.01f;
        }
    }
    return ui_func_00282f00(0.0f, scale, kMaxScale);
}

// DECOMP_FUNC(0x0029af30, 28)
u8 Status_GetMainMenuId() {
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    StatusWork* work = manager->work;
    auto* field = reinterpret_cast<u8*>(work) + 0x1E00;
    asm volatile("" : "+r"(field));
    field += 0x66;
    asm volatile("" : "+r"(field));
    return *field;
}

// DECOMP_FUNC(0x0029af4c, 20)
const u16* Status_GetSelectedActorPtr() {
    // The target unconditionally returns work + 0x1300 (there is no null test).
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    StatusWork* work = manager->work;
    return reinterpret_cast<const u16*>(&work->unk_1300[0]);
}

// DECOMP_FUNC(0x0029b0e0, 28)
extern "C" u32 Status_GetSubState(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1200u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xecu)))) : (t1);
    return t2;
}

// ============================================================================
// StatusBustUp: Character & Demon BustUp Renderer (StatusBustUp.cpp)
// ============================================================================

StatusBustUpManager g_StatusBustUpManager = {0, {0, 0, 0}, nullptr, nullptr}; // 0x0044E158

// DECOMP_FUNC(0x00223a90, 248)
void StatusBustUp_Init() {
    static constexpr u32 kBuffer1Size = 0x266;
    static constexpr u32 kBuffer2Size = 0x81;

    StatusBustUpManager* const mgr = &g_StatusBustUpManager;
    if (mgr->ref_count <= 0) {
        engine::AsdTMTexTable_func_002c4e28(0x17);
        engine::AsdTMTexTable_func_002c5b04(0x23, 0);
        if (mgr->buffer1 == nullptr) {
            mgr->buffer1 = AsdMem_Alloc(0x100, 0x100, 0, kBuffer1Size, 1);
            engine_func_002c3b48(mgr->buffer1, kBuffer1Size);
        }
        if (mgr->buffer2 == nullptr) {
            mgr->buffer2 = AsdMem_Alloc(0x100, 0x100, 0, kBuffer2Size, 1);
            engine_func_002c3b48(mgr->buffer2, kBuffer2Size);
        }
    }
    ++mgr->ref_count;
}

// ============================================================================
// StatusCamera: Upper Screen Stereoscopic Camera (StatusCamera.cpp)
// ============================================================================

StatusCameraWork* g_StatusCamera = nullptr; // 0x0044E178

// DECOMP_FUNC(0x00258e38, 480)
void StatusCamera_Init(const f32* pos, const f32* target, const f32* up,
                       f32 fov, f32 aspect, f32 near_z, f32 far_z, f32 scale) {
    static constexpr f32 kDefaultRatio = 5.0f / 3.0f;

    StatusCameraWork* cam = g_StatusCamera;
    if (cam == nullptr) {
        cam = static_cast<StatusCameraWork*>(
            AsdMem_Alloc(0x100, 0x100, 0, sizeof(StatusCameraWork), 1));
        g_StatusCamera = cam;
    }
    AsdMem_Zero(cam, sizeof(StatusCameraWork));

    auto* const raw = cam->raw;
    auto* const pos_dst = reinterpret_cast<f32*>(raw + 0x508);
    auto* const target_dst = reinterpret_cast<f32*>(raw + 0x514);
    auto* const up_dst = reinterpret_cast<f32*>(raw + 0x520);

    for (s32 i = 0; i < 3; ++i) {
        pos_dst[i] = pos[i];
        target_dst[i] = target[i];
        up_dst[i] = up[i];
    }

    *reinterpret_cast<f32*>(raw + 0x52C) = far_z;
    *reinterpret_cast<f32*>(raw + 0x530) = near_z;
    *reinterpret_cast<f32*>(raw + 0x534) = fov;
    *reinterpret_cast<f32*>(raw + 0x538) = aspect;

    const f32 look_at[3] = {
        pos_dst[0] + target_dst[0] * far_z,
        pos_dst[1] + target_dst[1] * far_z,
        pos_dst[2] + target_dst[2] * far_z,
    };
    const f32 up_axis[3] = {0.0f, 1.0f, 0.0f};

    engine_func_002bc828(0xC8, 0, 0xC8, 0xF0);
    engine_func_002c2210(cam, 1);
    engine_func_002c20a8(cam, pos_dst, look_at, up_axis);
    ui_func_002c1ffc(cam, 1, near_z, fov, aspect, kDefaultRatio);
    ui_func_00298fec(cam);
    battle_func_002c1740(cam);
    ui_func_002c1774(cam, scale, 1.0f);
}

} // namespace smt4::ui
