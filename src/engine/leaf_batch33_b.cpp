#include "types.h"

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

extern "C" u32 __h18_call_0023a774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a774"); // 0x0023a774
extern "C" u32 __h18_call_0023a690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023a690"); // 0x0023a690
extern "C" u32 __h18_call_00351040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00351040"); // 0x00351040
extern "C" u32 __h18_call_002c37b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c37b4"); // 0x002c37b4
extern "C" u32 __h18_call_002abb68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002abb68"); // 0x002abb68


extern "C" u32 __h18_call_0014720c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014720c"); // 0x0014720c
extern "C" u32 __h18_call_00147244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147244"); // 0x00147244
extern "C" u32 __h18_call_00147264(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147264"); // 0x00147264
extern "C" u32 __h18_call_001ae2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ae2f0"); // 0x001ae2f0
extern "C" u32 __h18_call_001ae304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ae304"); // 0x001ae304
extern "C" u32 __h18_call_00237f10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237f10"); // 0x00237f10
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44
extern "C" u32 __h18_call_00238e18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00238e18"); // 0x00238e18
extern "C" u32 __h18_call_0023953c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023953c"); // 0x0023953c
extern "C" u32 __h18_call_0023963c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023963c"); // 0x0023963c
extern "C" u32 __h18_call_00269404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effBehavior_func_00269404"); // 0x00269404
extern "C" u32 __h18_call_00269594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269594"); // 0x00269594
extern "C" u32 __h18_call_002a2268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2268"); // 0x002a2268
extern "C" u32 __h18_call_002b4ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4ddc"); // 0x002b4ddc
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c423c"); // 0x002c423c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c6c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c6c00"); // 0x002c6c00
extern "C" u32 __h18_call_00302494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00302494"); // 0x00302494
extern "C" u32 __h18_call_003603d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003603d4"); // 0x003603d4
extern "C" u32 __h18_call_003735f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003735f4"); // 0x003735f4
extern "C" u32 __h18_call_003f74e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f74e0"); // 0x003f74e0


extern "C" u32 __h18_call_002820a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002820a4"); // 0x002820a4


extern "C" u32 __h18_call_002b9cf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9cf8"); // 0x002b9cf8


extern "C" u32 __h18_call_0021a610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0021a610"); // 0x0021a610
extern "C" u32 __h18_call_0024b990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024b990"); // 0x0024b990
extern "C" u32 __h18_call_0024ba44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ba44"); // 0x0024ba44
extern "C" u32 __h18_call_0024f800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024f800"); // 0x0024f800
extern "C" u32 __h18_call_0024f9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f9e8"); // 0x0024f9e8
extern "C" u32 __h18_call_0024fa94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024fa94"); // 0x0024fa94
extern "C" u32 __h18_call_0024faa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024faa4"); // 0x0024faa4
extern "C" u32 __h18_call_00267fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00267fb0"); // 0x00267fb0


extern "C" u32 __h18_call_0014bda4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014bda4"); // 0x0014bda4
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774
extern "C" u32 __h18_call_0034e520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034e520"); // 0x0034e520
extern "C" u32 __h18_call_0034f8dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f8dc"); // 0x0034f8dc


extern "C" u32 __h18_call_00239dec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239dec"); // 0x00239dec
extern "C" u32 __h18_call_0024f15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024f15c"); // 0x0024f15c
extern "C" u32 __h18_call_00275c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275c2c"); // 0x00275c2c
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_002a337c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a337c"); // 0x002a337c
extern "C" u32 __h18_call_002adb54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002adb54"); // 0x002adb54
extern "C" u32 __h18_call_002adb84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002adb84"); // 0x002adb84
extern "C" u32 __h18_call_002aed40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aed40"); // 0x002aed40
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b5d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5d0c"); // 0x002b5d0c
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002c153c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c153c"); // 0x002c153c
extern "C" u32 __h18_call_002c1570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c1570"); // 0x002c1570
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c4160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c4160"); // 0x002c4160
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_00360ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360ae8"); // 0x00360ae8
extern "C" u32 __h18_call_003e0aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0aa0"); // 0x003e0aa0
extern "C" u32 __h18_call_003f8c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8c24"); // 0x003f8c24
extern "C" u32 __h18_call_003fc5e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fc5e4"); // 0x003fc5e4


extern "C" u32 __h18_call_0015b5b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015b5b8"); // 0x0015b5b8
extern "C" u32 __h18_call_0015b79c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015b79c"); // 0x0015b79c
extern "C" u32 __h18_call_0015b8f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015b8f8"); // 0x0015b8f8
extern "C" u32 __h18_call_001df688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001df688"); // 0x001df688
extern "C" u32 __h18_call_00235794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235794"); // 0x00235794
extern "C" u32 __h18_call_0023afb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023afb4"); // 0x0023afb4
extern "C" u32 __h18_call_0023bc5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023bc5c"); // 0x0023bc5c
extern "C" u32 __h18_call_0023bcfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023bcfc"); // 0x0023bcfc
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_00295e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e74"); // 0x00295e74
extern "C" u32 __h18_call_002a337c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a337c"); // 0x002a337c
extern "C" u32 __h18_call_002b6e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e44"); // 0x002b6e44
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002dacf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002dacf0"); // 0x002dacf0
extern "C" u32 __h18_call_0036ed00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036ed00"); // 0x0036ed00
extern "C" u32 __h18_call_003eb334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eb334"); // 0x003eb334
extern "C" u32 __h18_call_003f8aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8aa8"); // 0x003f8aa8


extern "C" u32 __h18_call_00239f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00239f84"); // 0x00239f84
extern "C" u32 __h18_call_002b5d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5d0c"); // 0x002b5d0c
extern "C" u32 __h18_call_003569dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003569dc"); // 0x003569dc
extern "C" u32 __h18_call_00356bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356bd4"); // 0x00356bd4


extern "C" u32 __h18_call_0023abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023abc0"); // 0x0023abc0
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002b90e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b90e0"); // 0x002b90e0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4


extern "C" u32 __h18_call_00239b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239b54"); // 0x00239b54
extern "C" u32 __h18_call_00239b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239b84"); // 0x00239b84
extern "C" u32 __h18_call_00245318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245318"); // 0x00245318
extern "C" u32 __h18_call_00247344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00247344"); // 0x00247344
extern "C" u32 __h18_call_0026c120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0026c120"); // 0x0026c120
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002ad470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad470"); // 0x002ad470
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002bb0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb0b4"); // 0x002bb0b4
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002bb360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb360"); // 0x002bb360
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c3628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3628"); // 0x002c3628
extern "C" u32 __h18_call_00354d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00354d80"); // 0x00354d80
extern "C" u32 __h18_call_0035532c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0035532c"); // 0x0035532c
extern "C" u32 __h18_call_0036edd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036edd0"); // 0x0036edd0
extern "C" u32 __h18_call_00379660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379660"); // 0x00379660
extern "C" u32 __h18_call_00379c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379c24"); // 0x00379c24
extern "C" u32 __h18_call_0037a3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037a3fc"); // 0x0037a3fc
extern "C" u32 __h18_call_0037b350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b350"); // 0x0037b350
extern "C" u32 __h18_call_0037bc48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bc48"); // 0x0037bc48
extern "C" u32 __h18_call_0037c4a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c4a4"); // 0x0037c4a4


extern "C" u32 __h18_call_0015f714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015f714"); // 0x0015f714
extern "C" u32 __h18_call_0022ad74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022ad74"); // 0x0022ad74
extern "C" u32 __h18_call_0023e500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023e500"); // 0x0023e500
extern "C" u32 __h18_call_00249950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249950"); // 0x00249950
extern "C" u32 __h18_call_00249a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249a44"); // 0x00249a44
extern "C" u32 __h18_call_0024a964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a964"); // 0x0024a964
extern "C" u32 __h18_call_00250614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250614"); // 0x00250614
extern "C" u32 __h18_call_00252520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00252520"); // 0x00252520
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_002ae464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae464"); // 0x002ae464
extern "C" u32 __h18_call_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b48dc"); // 0x002b48dc
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f58"); // 0x002c5f58
extern "C" u32 __h18_call_00389738(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00389738"); // 0x00389738
extern "C" u32 __h18_call_0038992c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0038992c"); // 0x0038992c



extern "C" u32 EftLoadFile_func_00249fac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249fac
extern "C" u32 PlaceWin_SetVisible(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002638fc
extern "C" u32 PlaceWin_ShowMessage(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00263978
extern "C" u32 battle_func_0023d460(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023d460
extern "C" u32 battle_func_002934d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002934d4
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_0024ec64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024ec64
extern "C" u32 camp_func_0029c49c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c49c
extern "C" u32 camp_func_0029c6dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c6dc
extern "C" u32 camp_func_0029d100(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029d100
extern "C" u32 camp_func_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0f68
extern "C" u32 camp_func_002b9364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9364
extern "C" u32 camp_func_002e30dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e30dc
extern "C" u32 crt_func_00100c74(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00100c74
extern "C" u32 engine_func_00130340(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00130340
extern "C" u32 engine_func_0023077c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023077c
extern "C" u32 engine_func_00246908(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00246908
extern "C" u32 engine_func_0024a80c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024a80c
extern "C" u32 engine_func_0024bd24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024bd24
extern "C" u32 engine_func_00286928(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00286928
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002a2414(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a2414
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aea7c
extern "C" u32 engine_func_002b2520(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2520
extern "C" u32 engine_func_002b4fe4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4fe4
extern "C" u32 engine_func_002bd630(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd630
extern "C" u32 engine_func_002c25f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c25f0
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002c5468(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5468
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 engine_func_00348c20(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00348c20
extern "C" u32 engine_func_0037e8cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037e8cc
extern "C" u32 engine_func_003db5d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003db5d0
extern "C" u32 engine_func_003dbe48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003dbe48
extern "C" u32 engine_func_003dc504(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003dc504
extern "C" u32 engine_func_003dcf3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003dcf3c
extern "C" u32 func_001311d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001311d8
extern "C" u32 func_00149a1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00149a1c
extern "C" u32 func_00149a44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00149a44
extern "C" u32 func_00220bf8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00220bf8
extern "C" u32 func_0022673c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022673c
extern "C" u32 func_00231318(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00231318
extern "C" u32 func_00232974(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00232974
extern "C" u32 func_00235a08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00235a08
extern "C" u32 func_00235ddc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00235ddc
extern "C" u32 func_00236420(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00236420
extern "C" u32 func_00236454(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00236454
extern "C" u32 func_002364b0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002364b0
extern "C" u32 func_0028686c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028686c
extern "C" u32 func_002892a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002892a0
extern "C" u32 func_002a2404(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a2404
extern "C" u32 func_002a49d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a49d0
extern "C" u32 func_002b540c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b540c
extern "C" u32 func_002b7770(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b7770
extern "C" u32 func_003613d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003613d4
extern "C" u32 func_00361adc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00361adc
extern "C" u32 func_00361bac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00361bac
extern "C" u32 func_0036a54c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036a54c
extern "C" u32 func_00379eb4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00379eb4
extern "C" u32 func_0037e488(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037e488
extern "C" u32 func_0037e5e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037e5e0
extern "C" u32 func_003823c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003823c8
extern "C" u32 nn_sdk_func_002bce50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bce50
extern "C" u32 scrScriptProcess_func_002972f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002972f8
extern "C" u32 script_vm_func_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0019dfbc
extern "C" u32 script_vm_func_0022b1f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022b1f8
extern "C" u32 script_vm_func_0022ebbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022ebbc
extern "C" u32 script_vm_func_00240b9c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00240b9c
extern "C" u32 script_vm_func_0024bd4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024bd4c
extern "C" u32 script_vm_func_002738b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002738b4
extern "C" u32 script_vm_func_0027390c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027390c
extern "C" u32 script_vm_func_00273958(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00273958
extern "C" u32 script_vm_func_00276170(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00276170
extern "C" u32 script_vm_func_0027dd94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027dd94
extern "C" u32 script_vm_func_0027e9e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027e9e4
extern "C" u32 script_vm_func_0027ea24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027ea24
extern "C" u32 script_vm_func_00287afc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00287afc
extern "C" u32 script_vm_func_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289ae8
extern "C" u32 script_vm_func_0028f15c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028f15c
extern "C" u32 script_vm_func_002971e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002971e4
extern "C" u32 script_vm_func_00297674(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297674
extern "C" u32 script_vm_func_00297704(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297704
extern "C" u32 script_vm_func_0029923c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029923c
extern "C" u32 script_vm_func_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0f88
extern "C" u32 script_vm_func_002a755c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a755c
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aeb2c
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 script_vm_func_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8b78
extern "C" u32 script_vm_func_002bd3ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd3ec
extern "C" u32 script_vm_func_002bd9ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd9ec
extern "C" u32 script_vm_func_002bfdfc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bfdfc
extern "C" u32 script_vm_func_002bff9c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bff9c
extern "C" u32 script_vm_func_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ba8
extern "C" u32 script_vm_func_00349068(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00349068
extern "C" u32 script_vm_func_003b84e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003b84e4
extern "C" u32 script_vm_func_003bbcc8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003bbcc8
extern "C" u32 shop_func_002313d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002313d4
extern "C" u32 shop_func_002333d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002333d4
extern "C" u32 shop_func_002337a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002337a0
extern "C" u32 shop_func_002356d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002356d4
extern "C" u32 shop_func_00297178(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297178
extern "C" u32 shop_func_002bef70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bef70
extern "C" u32 ui_func_00235ac4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00235ac4
extern "C" u32 ui_func_0025a318(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025a318
extern "C" u32 ui_func_0026b7cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026b7cc
extern "C" u32 ui_func_002879c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002879c0
extern "C" u32 ui_func_002891c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002891c8
extern "C" u32 ui_func_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df3c
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a63f8
extern "C" u32 ui_func_002b85bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b85bc
extern "C" u32 ui_func_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002be7fc
extern "C" u32 ui_func_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bef7c
extern "C" u32 ui_func_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9f0
extern "C" u32 ui_func_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0b94
extern "C" u32 ui_func_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b00
extern "C" u32 ui_func_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5f58
extern "C" u32 ui_func_003bb570(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003bb570


// Batch 33 B: raw ARM/Thumb encodings with explicit bounded return/data tails.

// DECOMP_FUNC(0x0030bcb4, 160)
extern "C" u32 __h18_lift_0030bcb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030bcb4");
extern "C" u32 __h18_lift_0030bcb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x10u);
    r0 = _cfg_rd16(r0);
    r4 = r1;
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r2 = _cfg_rd16((r5 + 0x26u));
    r1 = r0;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r2);
    r1 = _cfg_rd16((r1 + 0x26u));
    _cfg_wr32((sp + 0xcu), r0);
    r6 = sp;
    r5 = (sp) + (0x8u);
    r0 = r2;
    _cfg_wr32((sp + 0x8u), r1);
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x63u; }
    if (!Z) { goto L_0030bd1c; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_00250614(r0, r1, r2, r3);
    r4 = r0;
L_0030bd1c:;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x8u)); }
    if (!Z) { r0 = 0x63u; }
    if (Z) { r0 = __h18_call_00250614(r0, r1, r2, r3); }
    r0 = _cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0030bd4c; }
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_00249950(r0, r1, r2, r3);
L_0030bd4c:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eb06c, 160)
extern "C" u32 __h18_lift_003eb06c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eb06c");
extern "C" u32 __h18_lift_003eb06c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = (r0) - (0x44u);
    r6 = r1;
    r0 = _cfg_rd8((r0 - 0x38u));
    r7 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003eb098; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003eb090:;
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003eb0d0; }
L_003eb098:;
    r1 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + 0x8cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003eb0d0; }
    r1 = _cfg_rd32((r1 + 0x1cu));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (C && !Z) { goto L_003eb0d0; }
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (C && !Z) { goto L_003eb0d0; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_003eb0dc;
L_003eb0d0:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N != V) { goto L_003eb090; }
L_003eb0dc:;
    r5 = 0x0u;
L_003eb0e0:;
    r0 = (r5) + ((r5 << 1u));
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x130u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!C || Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (!C || Z) { r0 = (r1) + (0x130u); }
    if (!C || Z) { r0 = __h18_call_0037b350(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (!C) { goto L_003eb0e0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036e5a0, 164)
extern "C" u32 __h18_lift_0036e5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0036e5a0");
extern "C" u32 __h18_lift_0036e5a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r0 = r1;
    r1 = _cfg_rd32(r1);
    r7 = 0x0u;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0xccu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0036e638; }
    r5 = _cfg_rd32((r6 + 0x8u));
    r8 = (r4) + (0x20u);
    r0 = (r5) + (0x20u);
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = (r5) + (0x30u);
    r1 = (r5) + (0x54u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r4) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = _cfg_rd32((r5 + 0x50u));
    _cfg_wr32((r4 + 0x50u), r0);
    r0 = (r4) + (0x54u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = (r4) + (0x84u);
    r1 = (r5) + (0x84u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = (r5) + (0xb4u);
    r8 = (r4) + (0xb4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = _cfg_rd32((r5 + 0xc4u));
    _cfg_wr32((r4 + 0xc4u), r0);
    r0 = _cfg_rd32((r5 + 0xc8u));
    _cfg_wr32((r4 + 0xc8u), r0);
L_0036e638:;
    r0 = r7;
    _cfg_wr32((r6 + 0x168u), r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00376b98, 164)
extern "C" u32 __h18_lift_00376b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00376b98");
extern "C" u32 __h18_lift_00376b98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r1;
    r1 = _cfg_rd8((r1 + 0x98u));
    r2 = _cfg_rd32((r5 + 0x50u));
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x24u));
    r1 = (r1) + (r2);
    { s32 _sv = static_cast<s32>(r1); r6 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00376bf8; }
L_00376bc0:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00376c0c; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = _cfg_sub_f(r0, 0xe4u, N, Z, C, V);
    if (Z) { goto L_00376bf8; }
    r1 = _cfg_rd8((r0 + 0x98u));
    r2 = _cfg_rd32((r0 + 0x50u));
    r1 = (r1) + (r2);
    { s32 _sv = static_cast<s32>(r1); r1 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (N == V) { goto L_00376bfc; }
    r0 = 0x0u;
L_00376bf8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00376bfc:;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_00376bc0;
L_00376c0c:;
    r0 = r4;
    r1 = (r4) + (0x4u);
    r2 = (r5) + (0xdcu);
    r0 = __h18_call_002bf774(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_0014bda4(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037e9cc, 164)
extern "C" u32 func_0037e9cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = engine_func_0037e8cc(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r4 + 0x50u), r1);
    _cfg_wr8((r4 + 0x51u), r1);
    _cfg_wr8((r4 + 0x53u), r1);
    _cfg_wr8((r4 + 0x54u), r1);
    _cfg_wr8((r4 + 0x55u), r1);
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    _cfg_wr8((r4 + 0x52u), r1);
    r2 = r1;
    r3 = 0x7fu;
    r12 = 0x40u;
    _cfg_wr32((r4 + 0x58u), r1);
L_0037ea0c:;
    r0 = (r4) + ((r2 << 5u));
    r0 = (r0) + (0x1800u);
    r0 = (r0) + (0x2d8u);
    r2 = (r2) + (0x1u);
    _cfg_wr8((r0 + 0xdu), r3);
    _cfg_wr8((r0 + 0xeu), r12);
    _cfg_wr32((r0 + 0x14u), s[1]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr8(r0, r1);
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    _cfg_wr8((r0 + 0xcu), r1);
    if (!C) { goto L_0037ea0c; }
    r0 = 0x0u;
L_0037ea44:;
    r2 = (r0) + ((r0 << 2u));
    r2 = (r2) + ((r0 << 3u));
    r0 = (r0) + (0x1u);
    r2 = (r4) + ((r2 << 6u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    _cfg_wr32((r2 + 0xd8u), r1);
    _cfg_wr32((r2 + 0x108u), r1);
    if (!C) { goto L_0037ea44; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00380348, 164)
extern "C" u32 ui_func_00380348(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r3 = 0x4u;
    r1 = 0x1531a8u;
    r2 = 0x18u;
    r0 = ui_func_002c5f58(r0, r1, r2, r3);
    r2 = r0;
    r1 = (r0) + (0x80u);
    r6 = 0x0u;
    _cfg_wr32((r0 + 0x84u), r6);
    r0 = (r0 + 0x84u);
    _cfg_wr32((r0 + 0x4u), r6);
    r0 = 0x421b28u;
    _cfg_wr32(r1, r0);
    r1 = (r1 + 0xcu);
    r0 = (r2) + (0x90u);
    _cfg_wr32(r1, r2);
    r0 = func_00379eb4(r0, r1, r2, r3);
    r4 = (r0) - (0x90u);
    r5 = (r0) + (0x1cu);
    r0 = r5;
    r0 = func_002a49d0(r0, r1, r2, r3);
    s[0] = 0x0u;
    _cfg_wr32((r5 + 0x10u), r6);
    _cfg_wr32((r5 + 0x14u), s[0]);
    _cfg_wr8((r4 + 0xc5u), r6);
    _cfg_wr8((r4 + 0xc6u), r6);
    _cfg_wr8((r4 + 0xc7u), r6);
    r0 = (r4) + (0x110u);
    _cfg_wr8((r4 + 0x110u), r6);
    _cfg_wr8((r4 + 0x111u), r6);
    _cfg_wr16((r0 + 0x2u), r6);
    _cfg_wr16((r0 + 0x4u), r6);
    _cfg_wr32((r4 + 0x134u), r6);
    _cfg_wr32((r4 + 0x13cu), r6);
    _cfg_wr32((r4 + 0x140u), r6);
    r0 = engine_func_002a2414(r0, r1, r2, r3);
    r1 = (r4) + (0x80u);
    r0 = func_002a2404(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038b664, 164)
extern "C" u32 nn_sdk_func_0038b664(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x24u);
    r4 = r0;
    r0 = func_003613d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0038b6f0; }
    _cfg_wr32((sp + 0x20u), r4);
    r1 = _cfg_rd32((r4 + 0x94u));
    r0 = (r4) + (0x88u);
    r4 = 0x4u;
    _cfg_wr32((sp + 0x10u), r4);
    r4 = 0x3f7140u;
    r3 = 0x11u;
    r12 = (~(0x1u));
    _cfg_wr32((sp + 0x14u), r4);
    r4 = 0x3f7234u;
    r2 = 0x38b618u;
    _cfg_wr32((sp + 0x18u), r4);
    r4 = 0x3f71e8u;
    _cfg_wr32((sp + 0x1cu), r4);
    r5 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r4 = 0x0u;
    _cfg_wr32((sp + 0xcu), r4);
    r1 = (r1) + (r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = (sp) + (0x20u);
    r1 = (sp) + (0x10u);
    r0 = nn_sdk_func_002bce50(r0, r1, r2, r3);
    r1 = (r0) & (0x7e00000u);
    (void)_cfg_sub_f(r1, 0x600000u, N, Z, C, V);
    if (!Z) { r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z); }
    if (!Z) { r0 = engine_func_002c5468(r0, r1, r2, r3); }
    r0 = 0x1u;
L_0038b6f0:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039768c, 164)
extern "C" u32 script_vm_func_0039768c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd8((r0 + 0x658u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00397704; }
    r0 = func_00220bf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = PlaceWin_SetVisible(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x654u));
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0039772c; }
    r0 = script_vm_func_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003976f4; }
    r0 = _cfg_rd32((r4 + 0xc2u));
    _cfg_wr32((r4 + 0xb0u), r0);
    r0 = _cfg_rd32((r4 + 0xc6u));
    _cfg_wr32((r4 + 0xb4u), r0);
    r0 = _cfg_rd32((r4 + 0xcau));
    _cfg_wr32((r4 + 0xb8u), r0);
    r0 = _cfg_rd32((r4 + 0xceu));
    _cfg_wr32((r4 + 0xbcu), r0);
    r0 = _cfg_rd16((r4 + 0xd2u));
    _cfg_wr16((r4 + 0xc0u), r0);
L_003976f4:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x2u;
    return shop_func_00297178(r0, r1, r2, r3);
L_00397704:;
    /* nop */
    r0 = script_vm_func_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0039772c; }
    r0 = _cfg_rd32((r4 + 0x654u));
    r1 = 0x3u;
    r0 = script_vm_func_002971e4(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x658u), r0);
L_0039772c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b8c88, 164)
extern "C" u32 script_vm_func_003b8c88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = (r0) + (0xc00u);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xda8u));
    r5 = (r5) + (0x1a8u);
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003b8d28; }
    r0 = _cfg_rd32((r4 + 0xda8u));
    r0 = script_vm_func_002a755c(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32(r5, r6);
    r0 = _cfg_rd32((r4 + 0xda0u));
    r5 = (r4) + (0xda0u);
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
    r5 = (r4) + (0xc00u);
    r0 = _cfg_rd32((r4 + 0xda4u));
    r5 = (r5) + (0x1a4u);
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
    _cfg_wr32(r5, r6);
    r0 = script_vm_func_0027e9e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd5cu));
    r5 = (r4) + (0xc00u);
    r5 = (r5) + (0x15cu);
    r1 = _cfg_rd8((r0 + 0x3fu));
    r0 = _cfg_rd32((r4 + 0xd80u));
    r0 = script_vm_func_0027ea24(r0, r1, r2, r3);
    r1 = (r4) + (0x28u);
    r0 = 0x5u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr8((r4 + 0x6ccu), r6);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x2u);
    r0 = PlaceWin_ShowMessage(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return engine_func_0023077c(r0, r1, r2, r3);
L_003b8d28:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eb118, 164)
extern "C" u32 func_003eb118(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = (r0) - (0x50u);
    r0 = _cfg_rd8((r0 - 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0xdu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003eb188; }
    r0 = _cfg_rd8((r4 + 0xeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003eb1a0; }
    r0 = _cfg_rd8((r4 + 0x5cu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003eb18c; }
    r0 = _cfg_rd32((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003eb1a0; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xfu), r0);
    r0 = _cfg_rd8((r4 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003eb188; }
L_003eb170:;
    /* nop */
    r0 = engine_func_002bd630(r0, r1, r2, r3);
    r1 = (r4) + (0x50u);
    /* nop */
    r0 = func_002b7770(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xdu), r5);
L_003eb188:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003eb18c:;
    r0 = r4;
    r0 = func_0037e488(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003eb1ac; }
L_003eb1a0:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return func_0037e5e0(r0, r1, r2, r3);
L_003eb1ac:;
    r0 = _cfg_rd8((r4 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003eb170; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031bd14, 168)
extern "C" u32 __h18_lift_0031bd14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0031bd14");
extern "C" u32 __h18_lift_0031bd14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0xb4u);
    r5 = r0;
    r6 = 0x433158u;
    _cfg_wr16((sp + 0x8u), r0);
    r7 = 0x144968u;
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x368u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031bd70; }
    r2 = _cfg_rd32((r0 + 0x364u));
    r3 = 0xa8u;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0031bd70; }
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r0 = __h18_call_0038992c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { goto L_0031bdac; }
L_0031bd70:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0;
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0xa8u;
    r1 = r5;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_0031bdac:;
    sp = (sp) + (0xb4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034db1c, 168)
extern "C" u32 __h18_lift_0034db1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034db1c");
extern "C" u32 __h18_lift_0034db1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r1) + ((r1 << 2u));
    r1 = (r2) + ((r1 << 6u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r3 = (r4) + (0x8u);
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0xcu);
    r5 = (r0) + ((r1 << 2u));
    r0 = (r5) + (0xcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r5 + 0x48u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0034db90; }
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = (r5) + (0x100u);
    r0 = __h18_call_0023abc0(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[2] = _cfg_rd32(sp);
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x8u), s[1]);
    s[1] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xcu), s[0]);
L_0034db90:;
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[2] = _cfg_rd32((r5 + 0xbcu));
    s[1] = 0x3e800000u;
    r0 = (r4) + (0x8u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[2] = _cfg_rd32((r5 + 0xbcu));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r4 + 0xcu), s[0]);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360608, 168)
extern "C" u32 __h18_lift_00360608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00360608");
extern "C" u32 __h18_lift_00360608(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r4 = 0x471ba8u;
    r6 = r1;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_00360698; }
    r0 = __h18_call_002c1570(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = r6;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0x1u;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002c153c(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (!N) { goto L_0036066c; }
    r1 = 0xd0401834u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00360694; }
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
L_0036066c:;
    /* nop/hint */
    r0 = __h18_call_00360ae8(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (!N) { goto L_0036069c; }
    r0 = _cfg_rd32(r5);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
L_00360694:;
    r0 = 0x0u;
L_00360698:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0036069c:;
    r0 = 0x1u;
    _cfg_wr8(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00368310, 168)
extern "C" u32 __h18_lift_00368310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00368310");
extern "C" u32 __h18_lift_00368310(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x420fd4u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r0) + (0x30u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x34u));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00368348; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368348:;
    r4 = (r4) - (0x10u);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r1);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00368370; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368370:;
    r0 = 0x420c4cu;
    _cfg_wr32((r4 - 0x20u), r0);
    r4 = (r4 - 0x20u);
    r0 = (r4) + (0x10u);
    r1 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r4 + 0x18u), r1);
    r2 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003683a8; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_003683a8:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00378f90, 168)
extern "C" u32 ui_func_00378f90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    r2 = 0x4216a8u;
    r3 = 0xfau;
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32(r0, r2);
    s[0] = 0x3ecccccdu;
    s[1] = 0x3f000000u;
    r3 = (r0) + (0x10u);
    r12 = (r0) + (0x4cu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r3 = 0x10000u;
    _cfg_wr8((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x48u), r1);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r2 = 0x4u;
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr8((r0 + 0x5du), r2);
    _cfg_wr8((r0 + 0x5eu), r1);
    r3 = _cfg_rd8((r0 + 0x5du));
    r2 = 0x0u;
L_00378ff0:;
    r12 = (r0) + ((r2 << 2u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r12 + 0x24u), r1);
    if (!Z) { goto L_00378ff0; }
    r2 = _cfg_rd8((r0 + 0x5du));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { goto L_00379028; }
L_00379014:;
    r12 = (r0) + ((r3 << 2u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r3 = (r3) + (0x1u);
    _cfg_wr32((r12 + 0x34u), r1);
    if (!Z) { goto L_00379014; }
L_00379028:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c04bc, 168)
extern "C" u32 __h18_lift_003c04bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c04bc");
extern "C" u32 __h18_lift_003c04bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = 0x435d78u;
    r0 = _cfg_rd32(r6);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c0558; }
L_003c04d4:;
    r0 = 0x2a2u;
    r5 = _cfg_rd32((r4 + 0x2a4u));
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003c0504; }
    r0 = _cfg_rd16((r4 + 0x2u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c0504; }
    r0 = __h18_call_00295e74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00295e48(r0, r1, r2, r3); }
L_003c0504:;
    r2 = _cfg_rd32((r4 + 0x2a8u));
    r0 = r4;
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x2a4u)); }
    if (!Z) { r3 = _cfg_rd32((r0 + 0x2a4u)); }
    if (Z) { _cfg_wr32(r1, r2); }
    if (!Z) { _cfg_wr32((r2 + 0x2a4u), r3); }
    r2 = _cfg_rd32((r0 + 0x2a4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x2a8u)); }
    if (!Z) { r3 = _cfg_rd32((r0 + 0x2a8u)); }
    if (Z) { _cfg_wr32((r1 + 0x4u), r2); }
    if (!Z) { _cfg_wr32((r2 + 0x2a8u), r3); }
    r2 = _cfg_rd32((r1 + 0x8u));
    r2 = (r2) - (0x1u);
    _cfg_wr32((r1 + 0x8u), r2);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r4 = r5; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (!Z) { goto L_003c04d4; }
L_003c0558:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e4218, 168)
extern "C" u32 func_003e4218(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = (r1) + (0x8u);
    r0 = r4;
    r0 = func_0036a54c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x3cu));
    r5 = r0;
    r1 = 0x8u;
    r1 = (r1) & ~(r2); _cfg_logic_f(r1, N, Z);
    r0 = r4;
    if (Z) { goto L_003e4288; }
    r2 = (r2) & ~(0x600u);
    _cfg_wr32((r0 + 0x3cu), r2);
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[0] = _cfg_rd32((r0 + 0x30u));
    r1 = (r0) + (0x30u);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003e4288; }
    s[1] = _cfg_rd32((r1 + 0x8u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003e4288; }
    r2 = (r2) | (0x400u);
    _cfg_wr32((r0 + 0x3cu), r2);
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (Z) { r1 = (r2) | (0x200u); }
    if (Z) { _cfg_wr32((r4 + 0x3cu), r1); }
L_003e4288:;
    /* nop */
    r0 = func_002364b0(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = func_00236454(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = func_00236420(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x3cu));
    r0 = (r0) | (0x800u);
    r0 = (r0) | (0x1u);
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00310794, 172)
extern "C" u32 __h18_lift_00310794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00310794");
extern "C" u32 __h18_lift_00310794(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r9 = 0x43e188u;
    r7 = 0x1u;
    r6 = r0;
    r5 = 0x0u;
    r4 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr8((r4 + 0x7du), r7);
    _cfg_wr8((r4 + 0x7cu), r7);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r8 = 0x0u;
    r3 = (r4) + (0xa4u);
    _cfg_wr32((r4 + 0x6cu), r0);
    _cfg_wr32((r4 + 0x78u), r0);
    _cfg_wr8((r4 + 0x7fu), r5);
    _cfg_wr8((r4 + 0x80u), r8);
    r0 = 0xbu;
    _cfg_wr8((r4 + 0xa1u), r8);
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x354u);
    s[0] = 0x3f800000u;
    r2 = (~(0x0u));
    r1 = 0xeu;
    r4 = r0;
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x6u;
    r0 = r4;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr8((r0 + 0x81u), r8);
    _cfg_wr32((r0 + 0x70u), r6);
    _cfg_wr32((r0 + 0x74u), r6);
    _cfg_wr8((r0 + 0x80u), r7);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00321d8c, 172)
extern "C" u32 __h18_lift_00321d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00321d8c");
extern "C" u32 __h18_lift_00321d8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r9 = 0x43e188u;
    r7 = 0x1u;
    r6 = r0;
    r5 = 0x0u;
    r4 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr8((r4 + 0x7du), r7);
    _cfg_wr8((r4 + 0x7cu), r7);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r8 = 0x0u;
    r3 = (r4) + (0xa4u);
    _cfg_wr32((r4 + 0x6cu), r0);
    _cfg_wr32((r4 + 0x78u), r0);
    _cfg_wr8((r4 + 0x7fu), r5);
    _cfg_wr8((r4 + 0x80u), r8);
    r0 = 0xbu;
    _cfg_wr8((r4 + 0xa1u), r8);
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x354u);
    s[0] = 0x3f800000u;
    r2 = (~(0x0u));
    r1 = 0xeu;
    r4 = r0;
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x6u;
    r0 = r4;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr8((r0 + 0x81u), r8);
    _cfg_wr32((r0 + 0x70u), r6);
    _cfg_wr32((r0 + 0x74u), r6);
    _cfg_wr8((r0 + 0x80u), r7);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00349f34, 172)
extern "C" u32 __h18_lift_00349f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00349f34");
extern "C" u32 __h18_lift_00349f34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = r1;
    r1 = _cfg_rd32((r12 + 0x8u));
    r4 = _cfg_rd32((r1 + (r2 << 2u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00349fd0; }
    r2 = 0x490e3eu;
    r1 = r3;
    r3 = 0xf02c0u;
    r6 = (r4) + (0x7a0u);
    r2 = _cfg_rd8(r2);
    r2 = (r2) | (0x80000000u);
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r0 + 0x8u);
    r2 = 0xbf02c1u;
    r5 = r0;
    r0 = __h18_call_0023afb4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r4 = (r4 + 0x10u);
    r5 = (r5) + (0x38u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00349fa4; }
    r0 = r4;
    r1 = (r4) + (0x4u);
    r0 = __h18_call_0023bcfc(r0, r1, r2, r3);
    r0 = (r0) - (r4);
    r0 = (r0) - (0x4u);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
    _cfg_wr32(r4, r1);
L_00349fa4:;
    r0 = _cfg_rd32(r4);
    r1 = (r4) + (0x4u);
    r2 = (((r0 << 2u)) >= 32u ? 0u : ((r2) << (((r0 << 2u)) & 31u)));
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r2 = r6;
    r1 = (r5) + ((r0 << 2u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0023bc5c(r0, r1, r2, r3);
L_00349fd0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00349fe0, 172)
extern "C" u32 __h18_lift_00349fe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00349fe0");
extern "C" u32 __h18_lift_00349fe0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = r1;
    r1 = _cfg_rd32((r12 + 0x4u));
    r4 = _cfg_rd32((r1 + (r2 << 2u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034a07c; }
    r2 = 0x490e3eu;
    r1 = r3;
    r3 = 0xf02c0u;
    r6 = (r4) + (0x7a0u);
    r2 = _cfg_rd8(r2);
    r2 = (r2) | (0x80000000u);
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r0 + 0x8u);
    r2 = 0xbf02c1u;
    r5 = r0;
    r0 = __h18_call_0023afb4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r4 = (r4 + 0x10u);
    r5 = (r5) + (0x38u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0034a050; }
    r0 = r4;
    r1 = (r4) + (0x4u);
    r0 = __h18_call_0023bcfc(r0, r1, r2, r3);
    r0 = (r0) - (r4);
    r0 = (r0) - (0x4u);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
    _cfg_wr32(r4, r1);
L_0034a050:;
    r0 = _cfg_rd32(r4);
    r1 = (r4) + (0x4u);
    r2 = (((r0 << 2u)) >= 32u ? 0u : ((r2) << (((r0 << 2u)) & 31u)));
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r2 = r6;
    r1 = (r5) + ((r0 << 2u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0023bc5c(r0, r1, r2, r3);
L_0034a07c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034a08c, 172)
extern "C" u32 __h18_lift_0034a08c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0034a08c");
extern "C" u32 __h18_lift_0034a08c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = r1;
    r1 = _cfg_rd32((r12 + 0xcu));
    r4 = _cfg_rd32((r1 + (r2 << 2u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034a128; }
    r2 = 0x490e3eu;
    r1 = r3;
    r3 = 0xf02c0u;
    r6 = (r4) + (0x7a0u);
    r2 = _cfg_rd8(r2);
    r2 = (r2) | (0x80000000u);
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r0 + 0x8u);
    r2 = 0xbf02c1u;
    r5 = r0;
    r0 = __h18_call_0023afb4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r4 = (r4 + 0x10u);
    r5 = (r5) + (0x38u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0034a0fc; }
    r0 = r4;
    r1 = (r4) + (0x4u);
    r0 = __h18_call_0023bcfc(r0, r1, r2, r3);
    r0 = (r0) - (r4);
    r0 = (r0) - (0x4u);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
    _cfg_wr32(r4, r1);
L_0034a0fc:;
    r0 = _cfg_rd32(r4);
    r1 = (r4) + (0x4u);
    r2 = (((r0 << 2u)) >= 32u ? 0u : ((r2) << (((r0 << 2u)) & 31u)));
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r2 = r6;
    r1 = (r5) + ((r0 << 2u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0023bc5c(r0, r1, r2, r3);
L_0034a128:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034f698, 172)
extern "C" u32 __h18_lift_0034f698(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f698");
extern "C" u32 __h18_lift_0034f698(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = r2;
    r7 = _cfg_rd32((sp + 0x18u));
    r6 = r3;
    r0 = __h18_call_0034f8dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034f720; }
    { u32 _a = (r5 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) * (r1);
    r0 = (r0) * (r6);
    r1 = (r0 << 1u);
    _cfg_wr32((r4 + 0x14u), r1);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32(r2);
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z) { goto L_0034f720; }
    { u32 _a = (r5 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = r7;
    r0 = __h18_call_0034e520(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r5 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r0);
    if (Z) { goto L_0034f724; }
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x18u), r1);
    r4 = (r4 + 0x18u);
    r4 = (r4) + (0x4u);
    r0 = r1;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x1u;
L_0034f720:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0034f724:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x10u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00381cf0, 172)
extern "C" u32 script_vm_func_00381cf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x0u;
    r6 = r0;
    r4 = r5;
L_00381d00:;
    r1 = 0x0u;
    r0 = ((r4) & 0xFFFFu);
    r0 = script_vm_func_0029923c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00381d6c; }
    r0 = ((r4) & 0xFFFFu);
    r0 = script_vm_func_00240b9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00381d6c; }
    r0 = ((r4) & 0xFFFFu);
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00381d6c; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00381d6c; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00381d6c; }
    r0 = ((r4) & 0xFFFFu);
    r0 = engine_func_00348c20(r0, r1, r2, r3);
    r5 = 0x1u;
    r0 = 0x0u;
    r0 = engine_func_002c583c(r0, r1, r2, r3);
L_00381d6c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x190u, N, Z, C, V);
    if (!C) { goto L_00381d00; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r6; }
    if (!Z) { r0 = script_vm_func_00349068(r0, r1, r2, r3); }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) - (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003da23c, 172)
extern "C" u32 engine_func_003da23c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r7 = r0;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = battle_func_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_003da2e4; }
L_003da258:;
    r0 = ((r4 << 3u)) - (r4);
    r1 = (r0) + ((r0 << 2u));
    r0 = (r7) + ((r1 << 2u));
    r6 = (r0) + (0x25c0u);
    r5 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x56u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x45u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((r5 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x52u, N, Z, C, V); }
    if (!Z) { goto L_003da2a0; }
    r0 = (r6) + (0x8u);
    r0 = engine_func_0024a80c(r0, r1, r2, r3);
    r1 = r5;
    _cfg_wr8(r6, r0);
    r0 = EftLoadFile_func_00249fac(r0, r1, r2, r3);
    _cfg_wr8(r6, r0);
L_003da2a0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_003da258; }
    r0 = r7;
    r0 = engine_func_003dbe48(r0, r1, r2, r3);
    r0 = r7;
    /* nop */
    r0 = engine_func_003db5d0(r0, r1, r2, r3);
    r0 = r7;
    /* nop */
    r0 = engine_func_003dc504(r0, r1, r2, r3);
    r0 = r7;
    /* nop */
    r0 = engine_func_003dcf3c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    /* nop */
    return engine_func_00246908(r0, r1, r2, r3);
L_003da2e4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003562cc, 176)
extern "C" u32 __h18_lift_003562cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003562cc");
extern "C" u32 __h18_lift_003562cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r0;
    r0 = _cfg_rd32((r2 + 0x8u));
    sp = (sp) - (0x18u);
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x200u, N, Z, C, V);
    if (C && !Z) { r0 = 0xe0e046bfu; }
    r4 = r2;
    if (C && !Z) { goto L_00356364; }
    r0 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = r6;
    r0 = __h18_call_00239f84(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x10u), r0);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = (r6) + (0x8u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (sp) + (0xcu);
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = (sp) + (0x10u);
    r0 = __h18_call_003569dc(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00356364; }
    r0 = 0x4d4394u;
    r0 = __h18_call_002b5d0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00356348; }
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = 0x4209d8u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r2);
L_00356348:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r5, r0);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00356364; }
    r0 = _cfg_rd32((sp + 0xcu));
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0xd8604659u;
L_00356364:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003603f4, 176)
extern "C" u32 ui_func_003603f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    s[0] = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x58u), s[0]);
    _cfg_wr32((r0 + 0x48u), s[0]);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr32((r0 + 0x5cu), s[0]);
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x3cu), s[0]);
    _cfg_wr32((r0 + 0x60u), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    _cfg_wr32((r0 + 0x40u), s[0]);
    _cfg_wr32((r0 + 0x64u), s[0]);
    _cfg_wr32((r0 + 0x54u), s[0]);
    r4 = r0;
    _cfg_wr32((r0 + 0x44u), s[0]);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x70u), r0);
    r1 = (r4) + (0x74u);
    r2 = (~(0x0u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (r4) + (0x70u);
    r0 = ui_func_002c3b00(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr16((r4 + 0x4u), r0);
    r0 = _cfg_rd16((r4 + 0x6cu));
    r0 = (r0) | (0x8000u);
    _cfg_wr16((r4 + 0x6cu), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00370170, 176)
extern "C" u32 __h18_lift_00370170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370170");
extern "C" u32 __h18_lift_00370170(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r3 = r1;
    r5 = r0;
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    r7 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r7; }
    r4 = r1;
    r0 = r3;
    r0 = __h18_call_0036ed00(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00370218; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x20000004u, N, Z, C, V);
    if (!Z) { r1 = r4; }
    if (Z) { goto L_003701e8; }
L_003701b8:;
    r0 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x20000009u, N, Z, C, V);
    if (Z) { goto L_00370210; }
    r0 = (r0) - (0x10u);
    r0 = _cfg_sub_f(r0, 0x20000001u, N, Z, C, V);
    if (Z) { goto L_003701fc; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (Z) { r0 = r5; }
    if (Z) { r0 = __h18_call_0015b8f8(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00370218;
L_003701e8:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r4 = (r4 + 0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r0) + (r4); }
    r1 = r7;
    goto L_003701b8;
L_003701fc:;
    r0 = r5;
    r0 = __h18_call_0015b79c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00370218;
L_00370210:;
    r0 = r5;
    r0 = __h18_call_0015b5b8(r0, r1, r2, r3);
L_00370218:;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00374040, 176)
extern "C" u32 __h18_lift_00374040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00374040");
extern "C" u32 __h18_lift_00374040(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r0 = 0x4214b0u;
    _cfg_wr32(r6, r0);
    r7 = _cfg_rd32((r6 + 0x4u));
    { u32 _a = (r6 + 0x10u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_00374078; }
L_00374060:;
    r1 = _cfg_rd32(r4);
    r0 = r7;
    r0 = __h18_call_003735f4(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_00374060; }
L_00374078:;
    r4 = (r6) + (0xcu);
    { u32 _a = (r6 + 0x10u); u32 _wb = (r6 + 0x10u); r1 = _cfg_rd32(_a); r6 = _wb; }
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { r3 = 0x0u; }
    if (!C || Z) { goto L_0037409c; }
    r2 = (r0) - (r1);
    r2 = (r2 << 29u);
    r3 = (r2 >> 31u);
L_0037409c:;
    r2 = (r0) - (r1);
    r12 = 0x1u;
    r0 = (r3) + (0x1u);
    r3 = (r12) + (_cfg_asr32(r2, 2u));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r12) + (_cfg_asr32(r2, 2u)); }
    if (Z || (N != V)) { goto L_003740c4; }
L_003740b8:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003740b8; }
L_003740c4:;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003740e4; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003740e4:;
    r0 = (r4) - (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00394d28, 176)
extern "C" u32 script_vm_func_00394d28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1f00u);
    s[16] = 0x3f34fdf4u;
    r0 = _cfg_rd16s((r0 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00394d70; }
    r0 = script_vm_func_002bff9c(r0, r1, r2, r3);
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = r0;
    r1 = 0x7a576u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r3 = 0x4u;
    s[1] = s[0];
    r0 = 0x1u;
    return script_vm_func_002bfdfc(r0, r1, r2, r3);
L_00394d70:;
    /* nop */
    r0 = script_vm_func_002bff9c(r0, r1, r2, r3);
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = r0;
    r1 = 0x7a5d0u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r3 = 0x4u;
    s[1] = s[0];
    r0 = 0x1u;
    return script_vm_func_002bfdfc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003f686c, 176)
extern "C" u32 __h18_lift_003f686c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003f686c");
extern "C" u32 __h18_lift_003f686c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = 0x4d4674u;
    r6 = r1;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x38u));
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C) { goto L_003f68a0; }
    r0 = 0x4d4674u;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003f68a0:;
    r5 = _cfg_rd32((r4 + 0x30u));
    r0 = 0x4d4674u;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_001df688(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x28u));
    _cfg_wr32((r1 + (r5 << 2u)), r0);
    r0 = r4;
    r0 = __h18_call_002dacf0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r1 + (r5 << 2u)), r0);
    r0 = 0x4d4674u;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x30u));
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x30u), r1);
    r1 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr32((r4 + 0x30u), r0); }
    r0 = _cfg_rd32((r4 + 0x38u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = 0x4d4674u;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f89f8, 176)
extern "C" u32 __h18_lift_003f89f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f89f8");
extern "C" u32 __h18_lift_003f89f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    s[2] = 0x3f000000u;
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    s[3] = _cfg_rd32((r0 + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    r0 = __h18_call_002a337c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = _cfg_rd8((r4 + 0x14u));
    r0 = (r4) + (0x14u);
    r1 = s[0];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8a84; }
    r2 = _cfg_rd16(r4);
    r0 = (r4) + ((r2 << 2u));
    r3 = _cfg_rd8((r0 + 0x10u));
    r0 = (r0 + 0x10u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C) { goto L_003f8a84; }
    r0 = (r2) - (0x1u);
    s[0] = r0;
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd8((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8a8c; }
L_003f8a78:;
    r2 = _cfg_rd8((r0 - 0x4u));
    r0 = (r0 - 0x4u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8a78; }
L_003f8a84:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003f8a8c:;
    r2 = _cfg_rd8((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8a8c; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) - (0x4u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x0031f434, 180)
extern "C" u32 __h18_lift_0031f434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031f434");
extern "C" u32 __h18_lift_0031f434(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    r4 = 0x0u;
    if (!C) { switch (r0) { case 0u: goto L_0031f478; case 1u: goto L_0031f480; case 2u: goto L_0031f488; case 3u: goto L_0031f490; case 4u: goto L_0031f4b4; case 5u: goto L_0031f4b0; case 6u: goto L_0031f4a8; case 7u: goto L_0031f4a0; case 8u: goto L_0031f498; default: break; } }
    goto L_0031f4b4;
L_0031f478:;
    r4 = 0x17u;
    goto L_0031f4b4;
L_0031f480:;
    r4 = 0x16u;
    goto L_0031f4b4;
L_0031f488:;
    r4 = 0x15u;
    goto L_0031f4b4;
L_0031f490:;
    r4 = 0x14u;
    goto L_0031f4b4;
L_0031f498:;
    r4 = 0x13u;
    goto L_0031f4b4;
L_0031f4a0:;
    r4 = 0x12u;
    goto L_0031f4b4;
L_0031f4a8:;
    r4 = 0x11u;
    goto L_0031f4b4;
L_0031f4b0:;
    r4 = 0x10u;
L_0031f4b4:;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r2 = 0x1u;
    r3 = 0x0u;
    r1 = r0;
    _cfg_wr32(sp, r2);
    r2 = r4;
    r0 = r3;
    r0 = __h18_call_0026c120(r0, r1, r2, r3);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003473fc, 180)
extern "C" u32 func_003473fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = r1;
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_003474ac; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r5) & (0x1u), N, Z); }
    if (Z) { goto L_00347434; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r0 << 1u));
    r1 = (((r0 << 2u)) >= 32u ? 0u : ((r1) << (((r0 << 2u)) & 31u)));
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = engine_func_002c25f0(r0, r1, r2, r3);
L_00347434:;
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { _cfg_logic_f((r5) & (0x2u), N, Z); }
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { r1 = (((r0 << 4u)) >= 32u ? 0u : ((r1) << (((r0 << 4u)) & 31u))); }
    if (!Z) { r0 = _cfg_rd32((r4 + 0x34u)); }
    if (!Z) { r0 = engine_func_002c25f0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { _cfg_logic_f((r5) & (0x20u), N, Z); }
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { r1 = (((r0 << 2u)) >= 32u ? 0u : ((r1) << (((r0 << 2u)) & 31u))); }
    if (!Z) { r0 = _cfg_rd32((r4 + 0x38u)); }
    if (!Z) { r0 = engine_func_002c25f0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { _cfg_logic_f((r5) & (0x4u), N, Z); }
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { r1 = (((r0 << 3u)) >= 32u ? 0u : ((r1) << (((r0 << 3u)) & 31u))); }
    if (!Z) { r0 = _cfg_rd32((r4 + 0x3cu)); }
    if (!Z) { r0 = engine_func_002c25f0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { _cfg_logic_f((r5) & (0x80u), N, Z); }
    if (Z) { goto L_003474ac; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = (((r0 << 1u)) >= 32u ? 0u : ((r1) << (((r0 << 1u)) & 31u)));
    r0 = _cfg_rd32((r4 + 0x48u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return engine_func_002c25f0(r0, r1, r2, r3);
L_003474ac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00347c0c, 180)
extern "C" u32 __h18_lift_00347c0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00347c0c");
extern "C" u32 __h18_lift_00347c0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x14u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32((r4 + 0x4u));
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r1 + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r1 + 0x24u), r0);
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r1 + 0x34u), r0);
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r1 + 0x38u), r0);
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r1 + 0x48u), r0);
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r4 = (r4) + (0x58u);
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r1 + 0x4cu), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x0039c564, 180)
extern "C" u32 ui_func_0039c564(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039c5dc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0039c610; }
    r5 = (r4) + (0x224u);
    r0 = r5;
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039c5b4; }
    r0 = ui_func_0026b7cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039c5b4; }
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r4 + 0x10u), r0);
L_0039c5b4:;
    r0 = r5;
    r0 = shop_func_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = ui_func_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0x164u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return shop_func_002313d4(r0, r1, r2, r3);
L_0039c5dc:;
    r1 = 0x1u;
    r0 = (r4) + (0x178u);
    r0 = shop_func_002333d4(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x251u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1bu; }
    if (Z) { r0 = ui_func_002b85bc(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x1000000u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r0);
L_0039c610:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039cd50, 180)
extern "C" u32 ui_func_0039cd50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039cdc8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0039cdfc; }
    r5 = (r4) + (0x224u);
    r0 = r5;
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039cda0; }
    r0 = ui_func_0026b7cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039cda0; }
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r4 + 0x10u), r0);
L_0039cda0:;
    r0 = r5;
    r0 = shop_func_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = ui_func_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0x164u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return shop_func_002313d4(r0, r1, r2, r3);
L_0039cdc8:;
    r1 = 0x1u;
    r0 = (r4) + (0x178u);
    r0 = shop_func_002333d4(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x251u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1bu; }
    if (Z) { r0 = ui_func_002b85bc(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x1000000u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r0);
L_0039cdfc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acfa8, 180)
extern "C" u32 camp_func_003acfa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd16(r0);
    r5 = r1;
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x16u));
    r1 = _cfg_rd16((r6 + 0x16u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003ad008; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003ad008; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_003ad008:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r0 = 0x43d990u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x18u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e439c, 180)
extern "C" u32 __h18_lift_003e439c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e439c");
extern "C" u32 __h18_lift_003e439c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[0];
    r0 = s[16];
    r1 = (r0) + (0x40000000u);
    r1 = _cfg_add_f(r1, 0x800000u, N, Z, C, V);
    if (Z) { goto L_003e4448; }
    s[0] = _cfg_rd32((r2 + 0x34u));
    s[1] = _cfg_rd32((r2 + 0x30u));
    s[19] = _cfg_rd32((r2 + 0x38u));
    s[18] = s[0];
    s[0] = s[1];
    r0 = __h18_call_003eb334(r0, r1, r2, r3);
    s[17] = s[0];
    s[0] = s[18];
    r0 = __h18_call_003eb334(r0, r1, r2, r3);
    s[18] = s[0];
    s[0] = s[19];
    r0 = __h18_call_003eb334(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[16]));
    r2 = _cfg_rd32((r4 + 0x3cu));
    r1 = 0x8u;
    r0 = (r4) + (0x30u);
    r1 = (r1) & ~(r2); _cfg_logic_f(r1, N, Z);
    if (Z) { _cfg_wr32((r0 + 0x8u), s[0]); }
    if (Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, s[1]); _cfg_wr32(_b + 4u, s[2]); } }
    if (Z) { goto L_003e4438; }
    s[3] = _cfg_rd32(r0);
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32(r0, s[1]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[0]);
L_003e4438:;
    r0 = _cfg_rd32((r4 + 0x3cu));
    r0 = (r0) & ~(0x8u);
    r0 = (r0) | (0x800u);
    _cfg_wr32((r4 + 0x3cu), r0);
L_003e4448:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x0034a138, 184)
extern "C" u32 __h18_lift_0034a138(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034a138");
extern "C" u32 __h18_lift_0034a138(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x10u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0034a1b4; }
L_0034a150:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034a16c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0034a16c:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034a188; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0034a188:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034a1a4; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0034a1a4:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0034a150; }
L_0034a1b4:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    _cfg_wr32((r5 + 0x10u), r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c6c00(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c6c00(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c6c00(r0, r1, r2, r3); }
    _cfg_wr32((r5 + 0x8u), r4);
    _cfg_wr32((r5 + 0x4u), r4);
    _cfg_wr32((r5 + 0xcu), r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035074c, 184)
extern "C" u32 __h18_lift_0035074c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035074c");
extern "C" u32 __h18_lift_0035074c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r6 = r0;
    r0 = (r0) + (0x158u);
    r0 = __h18_call_0023a774(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00350784; }
    r0 = (r6) + (0x158u);
    r0 = __h18_call_0023a690(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035077c; }
    r1 = 0x7u;
    _cfg_wr32((r6 + 0xcu), r1);
L_0035077c:;
    r0 = r6;
    r0 = __h18_call_00351040(r0, r1, r2, r3);
L_00350784:;
    r7 = 0x0u;
    r8 = r7;
L_0035078c:;
    r5 = (r6) + ((r7 << 2u));
    r0 = _cfg_rd32((r5 + 0x46cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003507f4; }
    r0 = (r6) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003507ec; }
L_003507c4:;
    r0 = _cfg_rd32((r5 + 0x46cu));
    r0 = (r6) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003507c4; }
L_003507ec:;
    _cfg_wr32((r5 + 0x474u), r8);
    _cfg_wr32((r5 + 0x47cu), r8);
L_003507f4:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0035078c; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036d8b8, 184)
extern "C" u32 __h18_lift_0036d8b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036d8b8");
extern "C" u32 __h18_lift_0036d8b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = 0x420fd4u;
    _cfg_wr32(r4, r0);
    r1 = _cfg_rd32((r4 + 0x34u));
    r0 = (r4) + (0x30u);
    _cfg_wr32((r4 + 0x38u), r1);
    r2 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036d8f8; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0036d8f8:;
    r1 = _cfg_rd32((r4 + 0x24u));
    r2 = _cfg_rd32((r4 + 0x20u));
    r0 = (r4) + (0x20u);
    _cfg_wr32((r4 + 0x28u), r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036d928; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0036d928:;
    r1 = 0x420c4cu;
    r0 = (r4) + (0x10u);
    _cfg_wr32(r4, r1);
    r1 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r4 + 0x18u), r1);
    r2 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036d960; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0036d960:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f8b6c, 184)
extern "C" u32 __h18_lift_003f8b6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8b6c");
extern "C" u32 __h18_lift_003f8b6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    s[2] = 0x3f000000u;
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    s[3] = _cfg_rd32((r0 + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    r0 = __h18_call_002a337c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = _cfg_rd8((r4 + 0x14u));
    r0 = (r4) + (0x14u);
    r1 = s[0];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8c00; }
    r2 = _cfg_rd16(r4);
    r0 = (r2) + ((r2 << 1u));
    r0 = (r4) + ((r0 << 1u));
    r3 = _cfg_rd8((r0 + 0xeu));
    r0 = (r0 + 0xeu);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C) { goto L_003f8c00; }
    r0 = (r2) - (0x1u);
    s[0] = r0;
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r0 << 1u));
    r2 = _cfg_rd8((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8c08; }
L_003f8bf4:;
    r2 = _cfg_rd8((r0 - 0x6u));
    r0 = (r0 - 0x6u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8bf4; }
L_003f8c00:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003f8c08:;
    r2 = _cfg_rd8((r0 + 0x6u));
    r0 = (r0 + 0x6u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8c08; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) - (0x6u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x003421c0, 188)
extern "C" u32 engine_func_003421c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r5 = (r0) + (0x10u);
    r1 = 0x420378u;
    r7 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x10u), r7);
    r0 = (r0 + 0x10u);
    r1 = 0x150u;
    r0 = (r0) + (0x4u);
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    s[16] = 0x0u;
    r4 = 0x0u;
L_003421f4:;
    r0 = (r5) + (r4);
    _cfg_wr8((r0 + 0x154u), r7);
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r5) + ((r0 << 4u));
    r0 = (r0) + (0x160u);
    r0 = battle_func_0023d460(r0, r1, r2, r3);
    r0 = (r4) + ((r4 << 2u));
    r4 = (r4) + (0x1u);
    r0 = (r5) + ((r0 << 2u));
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    _cfg_wr8((r0 + 0x6a0u), r7);
    r0 = (r0 + 0x6a0u);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0xcu), s[16]);
    _cfg_wr32((r0 + 0x10u), s[16]);
    if (!C) { goto L_003421f4; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0xcu));
    /* nop */
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return engine_func_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00356874, 188)
extern "C" u32 __h18_lift_00356874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356874");
extern "C" u32 __h18_lift_00356874(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x20u);
    r8 = r0;
    r7 = 0x44e650u;
    r3 = 0x1u;
    r2 = (sp) + (0x14u);
    r0 = (sp) + (0x14u);
    _cfg_wr32((sp + 0x10u), r3);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r2 = r1;
    r0 = _cfg_rd32((r7 + 0x10u));
    r1 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x14u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_002adb84(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00356918; }
    { u32 _a = (sp + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = 0x4d431cu;
    r6 = _cfg_rd32((r7 + 0x10u));
    r0 = __h18_call_002b5d0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003568e8; }
    r1 = 0x4209f8u;
    _cfg_wr32(r0, r1);
    { u32 _a = (r0 + 0x8u); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    _cfg_wr32((r0 + 0x4u), r6);
L_003568e8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0xd8604659u; }
    if (!Z) { r4 = 0x0u; }
    _cfg_wr32(r8, r0);
    r0 = (r4 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00356918; }
    r0 = _cfg_rd32((r7 + 0x10u));
    { u32 _a = (sp + 0x8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_002adb54(r0, r1, r2, r3);
    r0 = r4;
L_00356918:;
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c09d4, 188)
extern "C" u32 script_vm_func_003c09d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r1;
    r1 = _cfg_rd8((r0 + 0xc5u));
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp = (sp) - (0x80u);
    r6 = 0x0u;
    if (Z) { goto L_003c0a0c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r4 + 0xc5u), r6); }
    if (Z) { goto L_003c0a18; }
    goto L_003c0a14;
L_003c0a0c:;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003c0a20; }
L_003c0a14:;
    r0 = 0x0u;
L_003c0a18:;
    sp = (sp) + (0x80u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c0a20:;
    r0 = _cfg_rd32((r4 + 0xc8u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003c0a18; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c0a44; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r6);
L_003c0a44:;
    r0 = 0x439b70u;
    _cfg_wr32((r4 + 0xc8u), r5);
    r1 = 0x401810u;
    r2 = _cfg_rd32((r0 + (r5 << 2u)));
    r0 = sp;
    r0 = ui_func_002be7fc(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (r4) + (0x14u);
    r0 = sp;
    r0 = script_vm_func_00297704(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xc5u), r0);
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x18u), r0);
    sp = (sp) + (0x80u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e07a4, 188)
extern "C" u32 __h18_lift_003e07a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e07a4");
extern "C" u32 __h18_lift_003e07a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r6 = r0;
    r5 = r1; _cfg_logic_f(r5, N, Z);
    sp = (sp) - (0x14u);
    if (Z) { r7 = _cfg_rd32((r6 + 0x210u)); }
    if (!Z) { r7 = _cfg_rd32((r6 + 0x3c0u)); }
    r9 = r2;
    r4 = 0x0u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003e082c; }
L_003e07cc:;
    r8 = (sp) + (0x8u);
    r0 = r6;
    r1 = r5;
    r2 = r4;
    r0 = __h18_call_0023963c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r0, 0x20u, N, Z, C, V); }
    if (Z) { goto L_003e0838; }
    r1 = (r0) + (0x20u);
    r0 = r8;
    r0 = __h18_call_00238e18(r0, r1, r2, r3);
L_003e07f8:;
    r1 = (sp) + (0x8u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = sp;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0x8u;
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c1a49u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003e0850; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r7, r4, N, Z, C, V);
    if (C && !Z) { goto L_003e07cc; }
L_003e082c:;
    sp = (sp) + (0x14u);
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_003e0838:;
    r1 = 0x4656f1u;
    r0 = r8;
    r0 = __h18_call_0023953c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e07f8;
L_003e0850:;
    sp = (sp) + (0x14u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00309fdc, 192)
extern "C" u32 engine_func_00309fdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[276];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 276));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = func_002892a0(r0, r1, r2, r3);
    r0 = func_003823c8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) & (0xffu);
    r0 = r0;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    sp = (sp) - (0xcu);
    r0 = 0x0u;
    r0 = ui_func_0028df3c(r0, r1, r2, r3);
    r0 = engine_func_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0030a02c; }
    r0 = 0x43e188u;
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r0 + 0x30u), r1); }
    _cfg_wr8((r0 + 0x31u), r1);
L_0030a02c:;
    r5 = r4;
    r4 = 0x1u;
    r0 = func_0028686c(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = engine_func_00289640(r0, r1, r2, r3);
    r1 = 0x0u;
    r2 = r0;
    _cfg_wr32((sp + 0x4u), r1);
    r3 = r5;
    r1 = r6;
    r0 = r7;
    _cfg_wr32(sp, r4);
    r0 = engine_func_00286928(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031c234, 192)
extern "C" u32 engine_func_0031c234(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r4 = 0x0u;
    r10 = r4;
    r8 = 0x43dee8u;
    r9 = (r8) + (0x18u);
    r7 = _cfg_rd32(r8);
L_0031c24c:;
    r6 = (r4) + ((r4 << 1u));
    r5 = (r9) + ((r6 << 2u));
    r0 = _cfg_rd8((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031c288; }
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r9 + (r6 << 2u)));
    r0 = ui_func_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0031c284; }
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r9 + (r6 << 2u)));
    r0 = script_vm_func_002aeb2c(r0, r1, r2, r3);
L_0031c284:;
    _cfg_wr8((r5 + 0x8u), r10);
L_0031c288:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0031c24c; }
    r4 = 0x0u;
L_0031c298:;
    r5 = (r4) + ((r4 << 1u));
    r6 = (r9) + ((r5 << 2u));
    r0 = _cfg_rd8((r6 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031c2c4; }
    r0 = _cfg_rd32((r9 + (r5 << 2u)));
    r0 = engine_func_0024bd24(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r9 + (r5 << 2u))); }
    if (!Z) { r0 = engine_func_002aea7c(r0, r1, r2, r3); }
    _cfg_wr8((r6 + 0x9u), r10);
L_0031c2c4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0031c298; }
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
    r0 = r7;
    /* nop */
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r8, r10);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00361a08, 192)
extern "C" u32 func_00361a08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r6 = r1;
    sp = (sp) - (0x8u);
    r4 = r2;
    r0 = 0x4d4618u;
    r9 = 0x44e7d0u;
    r7 = r3;
    r5 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00361a8c; }
    r8 = 0x0u;
    _cfg_wr32(sp, r8);
    r1 = _cfg_rd32((r2 + 0x144u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32(r9);
    r1 = (r1) + (r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00361a8c; }
    r10 = (r4) + (0x100u);
    r0 = sp;
    r2 = _cfg_rd16((r10 + 0x48u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (!Z) { r1 = _cfg_rd32(sp); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { _cfg_wr16((r10 + 0x50u), r8); }
    if (Z) { goto L_00361a8c; }
    r2 = 0x100u;
    r0 = (r4) + (0x150u);
    r0 = crt_func_00100c74(r0, r1, r2, r3);
    r0 = 0x350u;
    _cfg_wr16((r0 + r4), r8);
L_00361a8c:;
    r1 = 0x44e368u;
    _cfg_wr32((r4 + 0x14cu), r5);
    r0 = _cfg_rd32((r9 + 0x8u));
    r2 = r7;
    r3 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r9 + 0xcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = r4;
    r0 = r6;
    r0 = func_00361adc(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00364f78, 192)
extern "C" u32 func_00364f78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = r1;
    r8 = 0x1u;
    r0 = (r8) & ~(r5); _cfg_logic_f(r0, N, Z);
    r7 = 0x0u;
    r0 = 0x2u;
    if (Z) { _cfg_wr32((r4 + 0x1cu), r7); }
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    r0 = 0x4u;
    if (Z) { _cfg_wr32((r4 + 0x20u), r7); }
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    r0 = 0x8u;
    if (Z) { _cfg_wr32((r4 + 0x24u), r7); }
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    r6 = r2;
    if (!Z) { goto L_00364fc8; }
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0xb8u), r0);
    _cfg_wr32((r4 + 0xa4u), r7);
L_00364fc8:;
    r0 = 0x10u;
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    r0 = 0x20u;
    if (Z) { _cfg_wr32((r4 + 0x28u), r7); }
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = (r4) + (0x40u); }
    if (Z) { r0 = func_00149a44(r0, r1, r2, r3); }
    r0 = 0x40u;
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00365004; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr8((r0 + 0x10u), r7);
    _cfg_wr32((r0 + 0xcu), r7);
    _cfg_wr32((r0 + 0x8u), r7);
    _cfg_wr8((r4 + 0x13u), r8);
L_00365004:;
    r0 = 0x80u;
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = func_00149a1c(r0, r1, r2, r3); }
    r0 = 0x100u;
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00365028; }
    r1 = r6;
    r0 = (r4) + (0x100u);
    r0 = func_002b540c(r0, r1, r2, r3);
L_00365028:;
    r0 = 0x200u;
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    if (Z) { _cfg_wr8((r4 + 0x12u), r8); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00377968, 192)
extern "C" u32 __h18_lift_00377968(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00377968");
extern "C" u32 __h18_lift_00377968(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    s[1] = s[0];
    r5 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[3] = _cfg_rd32((r1 + 0x4cu));
    s[16] = 0x3f800000u;
    s[17] = _cfg_rd32((r0 + 0x1cu));
    _cfg_vcmp_f(s[1], s[3], N, Z, C, V);
    s[0] = s[16];
    s[4] = _cfg_rd32((r1 + 0x50u));
    s[2] = _cfg_rd32((r2 + 0x24u));
    r4 = _cfg_rd32((sp + 0x18u));
    r0 = _cfg_rd8((r2 + 0x28u));
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003779f8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003779b8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003779f8; }
    goto L_003779d4;
L_003779b8:;
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[4]));
    s[0] = s[2];
    r0 = __h18_call_002b9cf8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003779f8;
L_003779d4:;
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[2]));
    s[1] = 0x0u;
    s[3] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[4]));
    s[0] = s[16];
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = s[1]; }
L_003779f8:;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[17])));
    _cfg_wr32(r5, s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (0x0u) - (r0);
    _cfg_wr32(r4, r0);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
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

// DECOMP_FUNC(0x0037b208, 192)
extern "C" u32 __h18_lift_0037b208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037b208");
extern "C" u32 __h18_lift_0037b208(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = (r0) + (0x500u);
    r1 = _cfg_rd8((r0 + 0x55u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037b2c4; }
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x555u), r5);
    r0 = _cfg_rd8((r0 + 0x54u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0037b248; }
    r0 = __h18_call_002bb360(r0, r1, r2, r3);
    r1 = (r4) + (0x268u);
    r0 = __h18_call_0037a3fc(r0, r1, r2, r3);
    r0 = (r4) + (0x274u);
    r0 = __h18_call_002c3628(r0, r1, r2, r3);
L_0037b248:;
    _cfg_wr32((r4 + 0x52cu), r5);
    _cfg_wr32((r4 + 0x530u), r5);
    _cfg_wr32((r4 + 0x540u), r5);
    _cfg_wr8((r4 + 0x550u), r5);
    _cfg_wr32((r4 + 0x534u), r5);
    _cfg_wr32((r4 + 0x544u), r5);
    _cfg_wr8((r4 + 0x551u), r5);
    _cfg_wr32((r4 + 0x538u), r5);
    _cfg_wr32((r4 + 0x548u), r5);
    _cfg_wr8((r4 + 0x552u), r5);
    _cfg_wr32((r4 + 0x53cu), r5);
    _cfg_wr32((r4 + 0x54cu), r5);
    r0 = r4;
    _cfg_wr8((r4 + 0x553u), r5);
    r0 = __h18_call_00379c24(r0, r1, r2, r3);
    r0 = (r4) + (0x2c4u);
    /* nop/hint */
    r0 = __h18_call_0037bc48(r0, r1, r2, r3);
    r5 = _cfg_rd32((r4 + 0x258u));
    r1 = (r4) + (0xd4u);
    r0 = (r5) + (0x8u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = (r5) + (0x14u);
    r1 = (r5) + (0x18u);
    r2 = (r4) + (0xd4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bf774(r0, r1, r2, r3);
L_0037b2c4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d038c, 192)
extern "C" u32 __h18_lift_003d038c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003d038c");
extern "C" u32 __h18_lift_003d038c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1000];
    _cfg_zero_sp(sp_buf, 1000u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1000));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    sp = (sp) - (0x368u);
    r0 = _cfg_rd32(r0);
    r4 = r1;
    r1 = 0x0u;
    r0 = (r0) + (0x1fc0u);
    r12 = 0x6du;
    r0 = _cfg_rd32(r0);
    r6 = sp;
    r2 = (r0) + (0x6eu);
    r3 = (r0) + (0x1b4u);
L_003d03bc:;
    r7 = _cfg_rd32(r0);
    _cfg_logic_f((r7) & (0x400u), N, Z);
    if (Z) { goto L_003d03e0; }
    r8 = _cfg_rd16s(r2);
    r7 = (r6) + ((r1 << 3u));
    r1 = (r1) + (0x1u);
    _cfg_wr32(r7, r8);
    r8 = _cfg_rd16s(r3);
    _cfg_wr32((r7 + 0x4u), r8);
L_003d03e0:;
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x288u);
    r2 = (r2) + (0x288u);
    r3 = (r3) + (0x288u);
    if (!Z) { goto L_003d03bc; }
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    r7 = 0x1u;
    if (N != V) { goto L_003d042c; }
    r3 = 0x32af58u;
    r2 = 0x8u;
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = (r6) + ((r4 << 3u));
    r0 = (r0) + (0x38u);
    r1 = _cfg_rd32((r1 - 0x8u));
    goto L_003d043c;
L_003d042c:;
    r0 = r5;
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = (r0) + (0x38u);
L_003d043c:;
    _cfg_wr8((r1 + r0), r7);
    sp = (sp) + (0x368u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003137c4, 196)
extern "C" u32 __h18_lift_003137c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effObjectParticle_func_003137c4");
extern "C" u32 __h18_lift_003137c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r7 = r0;
    r0 = _cfg_rd32((r0 + 0x9cu));
    r4 = r1;
    r5 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00269594(r0, r1, r2, r3); }
    r0 = ((r4) & 0xFFFFu);
    r1 = _cfg_rd32(r7);
    r2 = r5;
    r0 = __h18_call_00269404(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r7 + 0xa4u));
    _cfg_wr32((r7 + 0x9cu), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r7 + 0x9cu));
    r1 = 0x223u;
    r6 = _cfg_rd32((r0 + 0x8u));
    r0 = ((r6 << 3u)) - (r6);
    r4 = (r0 << 2u);
    r0 = 0x41011cu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0xa4u), r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = r0;
    r4 = 0x0u;
    _cfg_wr32((r7 + 0xa0u), r0);
    if (!C || Z) { goto L_00313878; }
L_0031385c:;
    r1 = r5;
    r0 = r7;
    r0 = __h18_call_00302494(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    r5 = (r5) + (0x1cu);
    if (C && !Z) { goto L_0031385c; }
L_00313878:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00377860, 196)
extern "C" u32 __h18_lift_00377860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00377860");
extern "C" u32 __h18_lift_00377860(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    s[3] = s[0];
    r4 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[19] = s[1];
    r5 = r2;
    s[16] = 0x0u;
    _cfg_vcmp_f(s[3], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[17] = s[16]; }
    if (Z) { s[18] = s[16]; }
    if (Z) { goto L_003778f0; }
    s[2] = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[16]) * _cfg_f32(s[16])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[4])));
    _cfg_vcmp_f(s[1], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003778c0; }
    s[4] = _cfg_u32(_cfg_f32(s[19]) / _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
L_003778c0:;
    s[4] = _cfg_rd32(r0);
    s[18] = s[16];
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[2] = s[16];
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[16] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
    s[17] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[3]));
L_003778f0:;
    s[0] = s[16];
    s[1] = _cfg_u32((-_cfg_f32(s[17])));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    _cfg_wr32(r4, s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[18]) * _cfg_f32(s[18])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[17]) * _cfg_f32(s[17])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[19]));
    _cfg_wr32(r5, s[0]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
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

// DECOMP_FUNC(0x00379f64, 196)
extern "C" u32 __h18_lift_00379f64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00379f64");
extern "C" u32 __h18_lift_00379f64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r5) + (0x4u);
    r0 = __h18_call_002ad470(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00379fac; }
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002bb0b4(r0, r1, r2, r3);
    r0 = (r5) + (0x4u);
    r0 = __h18_call_002c3628(r0, r1, r2, r3);
L_00379fac:;
    r0 = r4;
    r0 = __h18_call_00379660(r0, r1, r2, r3);
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0xd50u);
    r0 = __h18_call_0037c4a4(r0, r1, r2, r3);
    r0 = 0x297cu;
    r3 = 0x0u;
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
    r1 = r3;
    r2 = 0x1u;
    _cfg_wr32((r0 + r4), r3);
L_00379fdc:;
    r0 = (r4) + ((r1 << 4u));
    r0 = (r0) + (0x2800u);
    r0 = (r0) + (0x184u);
    s[2] = s[1];
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r2);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    _cfg_wr32((r0 + 0x4u), s[2]);
    if (N != V) { goto L_00379fdc; }
    r4 = (r4) + (0x2b00u);
    r4 = (r4) + (0xcau);
    _cfg_wr8(r4, r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037df4c, 196)
extern "C" u32 func_0037df4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    r5 = r0;
    if (Z) { _cfg_wr8((r0 + 0x48u), r6); }
    if (Z) { goto L_0037e00c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r7 = 0x1u;
    if (Z) { _cfg_wr8((r0 + 0x48u), r7); }
    if (Z) { goto L_0037e00c; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0037dfb4; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0037e00c; }
    r4 = _cfg_rd32((r5 + 0xc4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037e004; }
L_0037df90:;
    r0 = r4;
    r0 = func_00235ddc(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = func_001311d8(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037df90; }
    goto L_0037e004;
L_0037dfb4:;
    /* nop */
    r0 = ui_func_00235ac4(r0, r1, r2, r3);
    r4 = _cfg_rd32((r5 + 0xc4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037dfe4; }
L_0037dfc8:;
    r0 = _cfg_rd8((r4 + 0xc6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = func_00235a08(r0, r1, r2, r3); }
    r4 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037dfc8; }
L_0037dfe4:;
    r4 = _cfg_rd32((r5 + 0xc4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037e004; }
L_0037dff0:;
    r0 = r4;
    r0 = func_00235ddc(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037dff0; }
L_0037e004:;
    _cfg_wr32((r5 + 0xc4u), r6);
    _cfg_wr8((r5 + 0x48u), r7);
L_0037e00c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037f2d4, 196)
extern "C" u32 __h18_lift_0037f2d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f2d4");
extern "C" u32 __h18_lift_0037f2d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r0 = _cfg_rd8((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f394; }
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x52u), r0);
    r0 = _cfg_rd32((r5 + 0xd0u));
    r7 = 0x0u;
    r4 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037f338; }
L_0037f304:;
    r0 = (r4) + ((r4 << 2u));
    r1 = (r0) + ((r4 << 3u));
    r6 = (r5) + ((r1 << 6u));
    r1 = _cfg_rd32((r6 + 0xd8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f328; }
    r0 = _cfg_rd32((r5 + 0x64u));
    r0 = __h18_call_002a2268(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0xd8u), r7);
L_0037f328:;
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_0037f304; }
L_0037f338:;
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037f37c; }
L_0037f348:;
    r0 = (r4) + ((r4 << 2u));
    r1 = (r0) + ((r4 << 3u));
    r0 = (r5) + ((r1 << 6u));
    r6 = (r0) + (0xd8u);
    r0 = _cfg_rd32((r0 + 0x108u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f36c; }
    r0 = __h18_call_002b4ddc(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x30u), r7);
L_0037f36c:;
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_0037f348; }
L_0037f37c:;
    _cfg_wr32((r5 + 0x64u), r7);
    _cfg_wr8((r5 + 0xcu), r7);
    r0 = r5;
    _cfg_wr8((r5 + 0x50u), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c423c(r0, r1, r2, r3);
L_0037f394:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037f480, 196)
extern "C" u32 func_0037f480(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = engine_func_0037e8cc(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xdu), r0);
    _cfg_wr8((r4 + 0xeu), r0);
    _cfg_wr8((r4 + 0x5cu), r0);
    s[0] = 0x3f800000u;
    s[1] = 0x0u;
    lr = (r4) + (0x64u);
    _cfg_wr8((r4 + 0xcu), r0);
    r1 = 0x78u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r2 = 0x30u;
    _cfg_wr32((r4 + 0x6cu), r0);
    _cfg_wr32((r4 + 0x70u), s[1]);
    _cfg_wr32((r4 + 0x60u), s[0]);
    r3 = 0x7fu;
    r12 = 0x40u;
    _cfg_wr32((r4 + 0xecu), r0);
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x88u), r0);
    _cfg_wr16((r4 + 0x78u), r1);
    _cfg_wr8((r4 + 0x76u), r2);
    _cfg_wr8((r4 + 0x74u), r3);
    _cfg_wr8((r4 + 0x75u), r12);
    r1 = 0x0u;
    r2 = (~(0x0u));
    _cfg_wr32((r4 + 0x7cu), r0);
L_0037f4f4:;
    r3 = (r4) + ((r1 << 1u));
    r1 = (r1) + (0x2u);
    _cfg_wr16((r3 + 0xccu), r2);
    _cfg_wr16((r3 + 0xceu), r2);
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0037f4f4; }
    r2 = 0x0u;
    r1 = r2;
L_0037f514:;
    r3 = (r4) + ((r2 << 2u));
    r2 = (r2) + (0x1u);
    r1 = (r1) + (0x2u);
    r12 = (r4) + ((r2 << 2u));
    _cfg_wr32((r3 + 0x8cu), r0);
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r12 + 0x8cu), r0);
    if (N != V) { goto L_0037f514; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039cc8c, 196)
extern "C" u32 script_vm_func_0039cc8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039cccc; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r5 = 0x2u;
    if (Z) { goto L_0039cd24; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0039cd0c; }
    r1 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) & ~(0x1000000u);
    _cfg_wr32((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x4u), r5);
    goto L_0039cd08;
L_0039cccc:;
    r1 = 0x49f91cu;
    r1 = _cfg_rd8((r1 + 0x251u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039ccfc; }
    r1 = 0x49f91cu;
    _cfg_wr8((r1 + 0x251u), r0);
    r0 = 0x16u;
    r0 = script_vm_func_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0039cd10; }
    r0 = ui_func_0025a318(r0, r1, r2, r3);
L_0039ccfc:;
    /* nop */
    r0 = script_vm_func_00276170(r0, r1, r2, r3);
    r0 = 0x1u;
L_0039cd08:;
    _cfg_wr32((r4 + 0x8u), r0);
L_0039cd0c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0039cd10:;
    /* nop */
    r0 = script_vm_func_00289ae8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0039ccfc;
L_0039cd24:;
    /* nop */
    r0 = func_00231318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x8u), r5); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b9ca4, 196)
extern "C" u32 script_vm_func_003b9ca4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = 0x432fc8u;
    r1 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9d44; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003b9d60; }
    r0 = (r0) + (0xa8u);
    r0 = script_vm_func_00273958(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9d60; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = script_vm_func_0027390c(r0, r1, r2, r3);
    r0 = r4;
    r0 = script_vm_func_0022b1f8(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = script_vm_func_0027dd94(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
    r0 = script_vm_func_0027e9e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd5cu));
    r5 = (r4) + (0xc00u);
    r5 = (r5) + (0x15cu);
    r1 = _cfg_rd8((r0 + 0x3fu));
    r0 = _cfg_rd32((r4 + 0xd80u));
    r0 = script_vm_func_0027ea24(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = 0x5u;
    _cfg_wr32((r4 + 0x2cu), r0);
    _cfg_wr32((r4 + 0x28u), r1);
    _cfg_wr8((r4 + 0x6ccu), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x2u);
    r0 = PlaceWin_ShowMessage(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return engine_func_0023077c(r0, r1, r2, r3);
L_003b9d44:;
    r0 = (r0) + (0xa8u);
    r0 = script_vm_func_002738b4(r0, r1, r2, r3);
    r0 = 0x9eu;
    /* nop */
    r0 = script_vm_func_002b8b78(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x2cu), r0);
L_003b9d60:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c0810, 196)
extern "C" u32 __h18_lift_003c0810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c0810");
extern "C" u32 __h18_lift_003c0810(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r7 = 0x435d78u;
    r0 = _cfg_rd32(r7);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c08c8; }
L_003c082c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = _cfg_rd32((r4 + 0x2a4u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_003c0874; }
    r0 = 0x2a2u;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003c0874; }
    r0 = _cfg_rd16((r4 + 0x2u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c0874; }
    r0 = _cfg_rd16((r4 + 0x6u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003c0874; }
    r0 = __h18_call_002b6e44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00295e48(r0, r1, r2, r3); }
L_003c0874:;
    r2 = _cfg_rd32((r4 + 0x2a8u));
    r0 = r4;
    r1 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x2a4u)); }
    if (!Z) { r3 = _cfg_rd32((r0 + 0x2a4u)); }
    if (Z) { _cfg_wr32(r1, r2); }
    if (!Z) { _cfg_wr32((r2 + 0x2a4u), r3); }
    r2 = _cfg_rd32((r0 + 0x2a4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x2a8u)); }
    if (!Z) { r3 = _cfg_rd32((r0 + 0x2a8u)); }
    if (Z) { _cfg_wr32((r1 + 0x4u), r2); }
    if (!Z) { _cfg_wr32((r2 + 0x2a8u), r3); }
    r2 = _cfg_rd32((r1 + 0x8u));
    r2 = (r2) - (0x1u);
    _cfg_wr32((r1 + 0x8u), r2);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r4 = r5; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (!Z) { goto L_003c082c; }
L_003c08c8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003dfc58, 196)
extern "C" u32 func_003dfc58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r4 = 0xe40100u;
    r5 = _cfg_rd8(r0);
    r3 = 0xf0101u;
    r12 = (r4) - (0xe10000u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32(r1, r4);
    r1 = (r1 + 0x4u);
    if (Z) { goto L_003dfcd4; }
    _cfg_wr32(r1, r12);
    r1 = (r1 + 0x4u);
    r12 = _cfg_rd32((r0 + 0x1u));
    r5 = _cfg_rd8((r0 + 0x5u));
    r6 = _cfg_rd8((r0 + 0x4u));
    r4 = _cfg_rd8((r0 + 0x6u));
    r12 = (r12) & ~(0xff000000u);
    r12 = (r12) | ((r5 << 20u));
    r12 = (r12) | ((r6 << 24u));
    r12 = (r12) | ((r4 << 28u));
    _cfg_wr32(r1, r12);
    r1 = (r1 + 0x4u);
    r12 = 0x6u;
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    r3 = (r3) + (0x1u);
    _cfg_wr32(r1, r12);
    r1 = (r1 + 0x4u);
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    r12 = _cfg_rd32((r0 + 0x7u));
    r3 = _cfg_rd8((r0 + 0xau));
    r12 = (r12) & ~(0xff000000u);
    r12 = (r12) | ((r3 << 24u));
    r3 = 0xf0103u;
    _cfg_wr32(r1, r12);
    r1 = (r1 + 0x4u);
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    goto L_003dfce4;
L_003dfcd4:;
    r4 = 0x1010000u;
    _cfg_wr32(r1, r12);
    r1 = (r1 + 0x4u);
    _cfg_wr32(r1, r4);
    r1 = (r1 + 0x4u);
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
L_003dfce4:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = r1; }
    if (Z) { goto L_003dfd04; }
    r0 = _cfg_rd32((r0 + 0xcu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r2 = 0x1u;
    r0 = (r0) + (0x7cu);
    return func_0022673c(r0, r1, r2, r3);
L_003dfd04:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f8aa8, 196)
extern "C" u32 __h18_lift_003f8aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8aa8");
extern "C" u32 __h18_lift_003f8aa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    s[2] = 0x3f000000u;
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    s[0] = _cfg_rd32((r0 + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[0]));
    s[0] = 0x42000000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    r0 = __h18_call_002a337c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r2 = _cfg_rd16((r4 + 0x14u));
    r0 = (r4) + (0x14u);
    r1 = s[0];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8b44; }
    r2 = _cfg_rd16(r4);
    r0 = (r2) + ((r2 << 1u));
    r0 = (r4) + ((r0 << 1u));
    r3 = _cfg_rd16((r0 + 0xeu));
    r0 = (r0 + 0xeu);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C) { goto L_003f8b44; }
    r0 = (r2) - (0x1u);
    s[0] = r0;
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r0 << 1u));
    r2 = _cfg_rd16((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8b4c; }
L_003f8b38:;
    r2 = _cfg_rd16((r0 - 0x6u));
    r0 = (r0 - 0x6u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8b38; }
L_003f8b44:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003f8b4c:;
    r2 = _cfg_rd16((r0 + 0x6u));
    r0 = (r0 + 0x6u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8b4c; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) - (0x6u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x003493a4, 200)
extern "C" u32 __h18_lift_003493a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003493a4");
extern "C" u32 __h18_lift_003493a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r4 = r1;
    r0 = 0x0u;
    r0 = __h18_call_002c37b4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r4 + 0xacu));
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    _cfg_wr32((r4 + 0xb8u), r1);
    r1 = _cfg_rd32((r4 + 0xa4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0034944c; }
    _cfg_wr32((r4 + 0xa4u), r0);
    s[1] = 0x0u;
    s[0] = _cfg_rd32((r0 + 0x294u));
    r3 = 0x4720f0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr32(r3, r0); }
    if (Z) { goto L_0034944c; }
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r0 = s[0];
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r2 = (r0 << 1u);
    if (!Z) { r1 = 0x800000u; }
    r12 = (r2 >> 24u);
    r2 = (r0 << 9u);
    r0 = (r0) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    r2 = (r2 >> 9u);
    if (Z) { r2 = (r2 >> 7u); }
    if (Z) { goto L_0034943c; }
    r0 = _cfg_sub_f(r12, 0x40u, N, Z, C, V);
    r2 = (r2 >> 7u);
    if (N) { goto L_00349448; }
    (void)_cfg_sub_f(r0, 0x7fu, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x7f0000u; }
    if (!Z && (N == V)) { goto L_00349448; }
L_0034943c:;
    r12 = (r0) & (0x7fu);
    r0 = (r2) | (r1);
    r1 = (r0) | ((r12 << 16u));
L_00349448:;
    _cfg_wr32(r3, r1);
L_0034944c:;
    r0 = 0x4dad80u;
    r0 = _cfg_rd32((r0 + 0x10u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002abb68(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x003555c4, 200)
extern "C" u32 __h18_lift_003555c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003555c4");
extern "C" u32 __h18_lift_003555c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    sp = (sp) - (0x40u);
    r0 = _cfg_rd32(r2);
    r7 = r1;
    r8 = (r4) + (0x20u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r2 + 0x4u)); }
    if (!Z) { r0 = 0x0u; }
    r12 = 0x1u;
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (sp) + (0x24u);
    r2 = (sp) + (0x30u);
    r3 = (sp) + (0x18u);
    r0 = r8;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_003fc5e4(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00355640; }
    r5 = (~(0x0u));
    r3 = (sp) + (0x18u);
    r0 = r8;
    r6 = r5;
    r2 = sp;
    r1 = (sp) + (0x14u);
    r0 = __h18_call_00239dec(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00355640; }
    r1 = (sp) + (0x4u);
    r0 = 0x0u;
    { u32 _b = r1;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
L_00355640:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0035567c; }
    r0 = (r4) + (0xf4u);
    r0 = __h18_call_002b5d0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035566c; }
    r1 = 0x420928u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r5);
    _cfg_wr32(_b + 12u, r6);
    }
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r0 + 0x14u), r1);
L_0035566c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r7, r0);
    if (Z) { r0 = 0xd8604659u; }
    if (!Z) { r0 = 0x0u; }
L_0035567c:;
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003985f8, 200)
extern "C" u32 __h18_lift_003985f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003985f8");
extern "C" u32 __h18_lift_003985f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r5 = r0;
    r0 = _cfg_rd8s((r0 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003986b8; }
    r4 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N) { goto L_003986b8; }
    r7 = 0x8140u;
    r8 = (~(0x7eu));
    r9 = 0x40u;
    r10 = (r7) - (0x10000u);
L_00398624:;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r4)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00398654; }
    r0 = (r5) + ((r0 << 1u));
    r1 = _cfg_rd8((r0 + 0xb0u));
    r2 = _cfg_rd8s((r0 + 0xb1u));
    r0 = (r1 << 24u);
    r0 = (r0 >> 16u);
    r0 = (r0) + ((r2) & 0xFFu);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00398684; }
L_00398654:;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r4)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00398684; }
    r0 = (r5) + ((r0 << 1u));
    r1 = _cfg_rd8((r0 + 0xb0u));
    r2 = _cfg_rd8s((r0 + 0xb1u));
    r0 = (r1 << 24u);
    r0 = (r0 >> 16u);
    r0 = (r0) + ((r2) & 0xFFu);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z) { goto L_003986b0; }
L_00398684:;
    r0 = 0x3u;
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r4)));
    r0 = __h18_call_002aed40(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = r7;
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x44u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r5) + ((r6 << 1u));
    _cfg_wr8((r0 + 0xb0u), r8);
    _cfg_wr8((r0 + 0xb1u), r9);
L_003986b0:;
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!N) { goto L_00398624; }
L_003986b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a8460, 200)
extern "C" u32 camp_func_003a8460(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x5a0u));
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a8524; }
    r0 = script_vm_func_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z) { goto L_003a84b0; }
    r0 = 0x0u;
    r0 = shop_func_002356d4(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = camp_func_002a0f68(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = 0x2u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = 0x2du;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return script_vm_func_002b8b78(r0, r1, r2, r3);
L_003a84b0:;
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x1a8u);
    r0 = (r4) + (0x20u);
    r0 = shop_func_002337a0(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 5u));
    r2 = 0x0u;
    r0 = _cfg_rd16((r0 + 0x4u));
    _cfg_wr32(sp, r6);
    r1 = _cfg_rd8s((r4 + 0x94u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    r1 = _cfg_rd8((r4 + 0x5a5u));
    r0 = ((r0) & 0xFFFFu);
    if (N == V) { r3 = 0x1u; }
    if (N != V) { r3 = 0x0u; }
    r0 = camp_func_0029d100(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (0x0u) - (r0);
    r0 = camp_func_0029c6dc(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = camp_func_002a0f68(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = 0x4u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = camp_func_002e30dc(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0x2du;
    return script_vm_func_002b8b78(r0, r1, r2, r3);
L_003a8524:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bdc10, 200)
extern "C" u32 __h18_lift_003bdc10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bdc10");
extern "C" u32 __h18_lift_003bdc10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x18u);
    s[16] = 0x3f800000u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x10u), r1);
    r1 = sp;
    r0 = __h18_call_0022ad74(r0, r1, r2, r3);
    s[17] = 0x3fa00000u;
    s[18] = 0x3fc00000u;
    r4 = 0x0u;
    r6 = sp;
L_003bdc64:;
    r0 = (r6) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bdcb0; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003bdcb0; }
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = (((r0 << 16u)) >= 32u ? 0u : ((r1) << (((r0 << 16u)) & 31u)));
    (void)_cfg_sub_f(r5, (r1 >> 27u), N, Z, C, V);
    if (!Z) { goto L_003bdcb0; }
    r0 = (((r0 << 12u)) >= 32u ? 0u : ((r0) << (((r0 << 12u)) & 31u)));
    r0 = (((r0 >> 28u)) >= 32u ? 0u : ((r0) >> (((r0 >> 28u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { s[16] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[17])); }
    if (Z) { goto L_003bdcb0; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { s[16] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[18])); }
L_003bdcb0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003bdc64; }
    sp = (sp) + (0x18u);
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360e7c, 204)
extern "C" u32 __h18_lift_00360e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360e7c");
extern "C" u32 __h18_lift_00360e7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r2 = (r0) + (0x4u);
    s[3] = _cfg_rd32((r1 + 0x8u));
    s[2] = _cfg_rd32((r1 + 0xcu));
    s[5] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[4] = 0x0u;
    s[7] = 0x40000000u;
    _cfg_wr32((r0 + 0xcu), s[4]);
    _cfg_wr32((r0 + 0x1cu), s[4]);
    _cfg_wr32((r0 + 0x2cu), s[4]);
    s[6] = 0x3f800000u;
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[4] = _cfg_u32(_cfg_f32(s[7]) / _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[7] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[8] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[9] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[7] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[7]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[11] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[9]));
    s[9] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[9]));
    s[8] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[8]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[10]) - _cfg_f32(s[7]));
    s[5] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[11]));
    s[7] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[9]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[8]));
    _cfg_wr32(r0, s[10]);
    _cfg_wr32((r0 + 0x10u), s[2]);
    _cfg_wr32((r0 + 0x14u), s[7]);
    _cfg_wr32((r0 + 0x18u), s[1]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    r2 = (r0) + (0x24u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003637ac, 204)
extern "C" u32 __h18_lift_003637ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003637ac");
extern "C" u32 __h18_lift_003637ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x420d40u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = (r0) + (0x18u);
    _cfg_wr32(r0, r1);
    r5 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003637f4; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003637f4:;
    { u32 _a = (r4 - 0x8u); u32 _wb = (r4 - 0x8u); r5 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036382c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036382c:;
    r5 = (r4) - (0x10u);
    r4 = _cfg_rd32((r4 - 0x8u));
    r5 = (r5) + (0x8u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036386c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036386c:;
    r0 = (r5) - (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037a5dc, 204)
extern "C" u32 func_0037a5dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r6 = r1;
    r1 = _cfg_rd32((r0 + 0x3cu));
    r0 = (r0 + 0x3cu);
    r0 = (r0) + (0x4u);
    r5 = r2;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r2);
    r2 = (r1) + (r5);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C) { goto L_0037a614; }
    r0 = (r0) - (r1);
    r0 = (r0) + (0x1fu);
    r5 = (r0) & ~(0x1fu);
L_0037a614:;
    r0 = _cfg_rd32((r4 + 0x34u));
    r2 = 0x0u;
    r0 = engine_func_00130340(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0037a66c; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x34u));
    r3 = sp;
    r2 = r5;
    r1 = r6;
    r0 = engine_func_002b4fe4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0037a68c; }
    r1 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r4) + (0x38u); }
    if (!Z && (N == V)) { r0 = func_00361bac(r0, r1, r2, r3); }
    r0 = _cfg_rd32(sp);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0037a66c:;
    r0 = _cfg_rd32((r4 + 0x34u));
    r2 = _cfg_rd32((r4 + 0x48u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037a6a0; }
L_0037a680:;
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_0037a6a0;
L_0037a68c:;
    r0 = _cfg_rd32((r4 + 0x34u));
    r2 = _cfg_rd32((r4 + 0x48u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037a680; }
L_0037a6a0:;
    r0 = (~(0x0u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00398bf0, 204)
extern "C" u32 ui_func_00398bf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x394u);
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00398cb8; }
    r4 = (r5) + (0x600u);
    r6 = 0x0u;
    r0 = _cfg_rd8s((r4 + 0x49u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00398c48; }
    r0 = script_vm_func_002bd3ec(r0, r1, r2, r3);
    _cfg_wr32(r0, r6);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32((r0 + 0xcu), r6);
    r1 = r0;
    _cfg_wr16((r0 + 0x10u), r6);
    r0 = r5;
    r0 = func_00232974(r0, r1, r2, r3);
L_00398c48:;
    r0 = _cfg_rd8((r4 + 0x49u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00398c78; }
    r0 = ui_func_002891c8(r0, r1, r2, r3);
    _cfg_wr32(r0, r6);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32((r0 + 0xcu), r6);
    r1 = r0;
    _cfg_wr16((r0 + 0x10u), r6);
    r0 = r5;
    r0 = func_00232974(r0, r1, r2, r3);
L_00398c78:;
    r0 = _cfg_rd8((r4 + 0x49u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00398ca8; }
    r0 = script_vm_func_0024bd4c(r0, r1, r2, r3);
    _cfg_wr32(r0, r6);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32((r0 + 0xcu), r6);
    r1 = r0;
    _cfg_wr16((r0 + 0x10u), r6);
    r0 = r5;
    r0 = func_00232974(r0, r1, r2, r3);
L_00398ca8:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x8u;
    return shop_func_00297178(r0, r1, r2, r3);
L_00398cb8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00312e0c, 208)
extern "C" u32 __h18_lift_00312e0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00312e0c");
extern "C" u32 __h18_lift_00312e0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0xeu;
    r0 = __h18_call_00245318(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x6u, N, Z, C, V);
    r0 = (~(0x0u));
    if (!C) { switch (r6) { case 0u: goto L_00312e70; case 1u: goto L_00312e80; case 2u: goto L_00312e90; case 3u: goto L_00312ea0; case 4u: goto L_00312eb0; case 5u: goto L_00312ec0; default: break; } }
    goto L_00312ecc;
L_00312e70:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd16(r0);
    goto L_00312ecc;
L_00312e80:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd16((r0 + 0x2u));
    goto L_00312ecc;
L_00312e90:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd16((r0 + 0x4u));
    goto L_00312ecc;
L_00312ea0:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd16((r0 + 0x6u));
    goto L_00312ecc;
L_00312eb0:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd16((r0 + 0x8u));
    goto L_00312ecc;
L_00312ec0:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd16((r0 + 0xau));
L_00312ecc:;
    /* nop/hint */
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035654c, 208)
extern "C" u32 __h18_lift_0035654c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035654c");
extern "C" u32 __h18_lift_0035654c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x28u);
    r7 = r0;
    r0 = _cfg_rd32((r2 + 0x8u));
    r6 = r1;
    r4 = r2;
    (void)_cfg_sub_f(r0, 0x200u, N, Z, C, V);
    if (C && !Z) { r0 = 0xe0e046bfu; }
    r8 = r3;
    if (C && !Z) { goto L_00356604; }
    r5 = 0x0u;
    r0 = r7;
    _cfg_wr32((sp + 0x1cu), r5);
    r0 = __h18_call_00239f84(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x20u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x18u), r5);
    r3 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r4 + 0x8u));
    r12 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x8u), r3);
    r0 = (r7) + (0x8u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r8);
    }
    r2 = r5;
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x20u);
    r0 = __h18_call_00356bd4(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00356604; }
    r0 = 0x4d4358u;
    r0 = __h18_call_002b5d0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003565e8; }
    r1 = _cfg_rd32((sp + 0x1cu));
    r2 = 0x420998u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r2);
L_003565e8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r6, r0);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00356604; }
    r0 = _cfg_rd32((sp + 0x1cu));
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0xd8604659u;
L_00356604:;
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037b9f0, 208)
extern "C" u32 __h18_lift_0037b9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037b9f0");
extern "C" u32 __h18_lift_0037b9f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd8((r1 + 0x98u));
    r2 = _cfg_rd32((r1 + 0x50u));
    r5 = r1;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (r2);
    { s32 _sv = static_cast<s32>(r0); r6 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037ba84; }
L_0037ba18:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0037ba9c; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r3 = 0x80u;
    r2 = 0x0u;
L_0037ba34:;
    r1 = (r4) + (0x4u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0037ba64; }
    r12 = _cfg_rd8((r0 - 0x54u));
    r1 = _cfg_rd32((r0 - 0x9cu));
    r1 = (r1) + (r12);
    { s32 _sv = static_cast<s32>(r1); r1 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r0) - (0xecu); }
    r0 = _cfg_rd32(r0);
    if (!Z && (N == V)) { r3 = r1; }
    goto L_0037ba34;
L_0037ba64:;
    r0 = r2; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0037ba88; }
    r1 = _cfg_rd8((r0 + 0x98u));
    r2 = _cfg_rd32((r0 + 0x50u));
    r1 = (r1) + (r2);
    { s32 _sv = static_cast<s32>(r1); r1 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (N == V) { goto L_0037ba8c; }
L_0037ba84:;
    r0 = 0x0u;
L_0037ba88:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0037ba8c:;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_0037ba18;
L_0037ba9c:;
    r0 = r4;
    r1 = (r4) + (0x4u);
    r2 = (r5) + (0xecu);
    r0 = __h18_call_002bf774(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037bdf4, 208)
extern "C" u32 __h18_lift_0037bdf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bdf4");
extern "C" u32 __h18_lift_0037bdf4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r6 = r1;
    r4 = _cfg_rd32((sp + 0x18u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r7 = r2;
    r1 = (((r4 << 2u)) >= 32u ? 0u : ((r1) << (((r4 << 2u)) & 31u)));
    r0 = r0 + (r1 * r3);
    r1 = (r0) + (0x8u);
    r0 = _cfg_rd32(r5);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x40u));
    r2 = 0x0u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r2 = 0x20u;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x24u));
    r1 = 0x4ef9a0u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0037beb8; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0037beb4; }
    r0 = 0x4ef99cu;
    _cfg_logic_f((r4) & (0x1u), N, Z);
    r1 = (r6) - (0x2u);
    r2 = (r7) - (0x2u);
    if (Z) { goto L_0037be80; }
    r3 = _cfg_rd16((r0 + 0x4u));
    _cfg_wr16((r1 + 0x2u), r3);
    r1 = (r1 + 0x2u);
    r3 = _cfg_rd16((r0 + 0x6u));
    r0 = (r0) + (0x4u);
    _cfg_wr16((r2 + 0x2u), r3);
    r2 = (r2 + 0x2u);
L_0037be80:;
    r3 = _cfg_asr32(r3, (_cfg_asr32(r4, 1u)) >= 32u ? 31u : (_cfg_asr32(r4, 1u))); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_0037beb4; }
L_0037be88:;
    r12 = _cfg_rd16((r0 + 0x4u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    _cfg_wr16((r1 + 0x2u), r12);
    r12 = _cfg_rd16((r0 + 0x6u));
    _cfg_wr16((r2 + 0x2u), r12);
    r12 = _cfg_rd16((r0 + 0x8u));
    _cfg_wr16((r1 + 0x4u), r12);
    r1 = (r1 + 0x4u);
    r12 = _cfg_rd16((r0 + 0xau));
    r0 = (r0) + (0x8u);
    _cfg_wr16((r2 + 0x4u), r12);
    r2 = (r2 + 0x4u);
    if (!Z) { goto L_0037be88; }
L_0037beb4:;
    r0 = 0x1u;
L_0037beb8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a80e8, 208)
extern "C" u32 camp_func_003a80e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd8s((r4 + 0x94u));
    r7 = r1;
    r6 = (r4) + (0x500u);
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r1 = _cfg_rd8((r4 + 0x5a5u));
    if (N == V) { r3 = 0x1u; }
    if (N != V) { r3 = 0x0u; }
    r6 = (r6) + (0xa5u);
    r2 = 0x0u;
    r0 = r7;
    r0 = camp_func_0029d100(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x20u);
    r0 = shop_func_002337a0(r0, r1, r2, r3);
    r1 = _cfg_rd8(r6);
    r0 = (r4) + ((r0 << 5u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x1acu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16(r0); }
    if (Z) { r0 = camp_func_002b9364(r0, r1, r2, r3); }
    r0 = script_vm_func_0022ebbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    r5 = (r4) + (0xa000u);
    r5 = (r5) + (0x5b0u);
    if (C && !Z) { r0 = 0x1u; }
    if (C && !Z) { goto L_003a8178; }
    r0 = r7;
    r0 = camp_func_0024ec64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (Z) { goto L_003a8184; }
L_003a8178:;
    _cfg_wr8(r5, r0);
L_003a817c:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003a8184:;
    r0 = _cfg_rd8((r4 + 0x5a5u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_003a8178; }
    r0 = camp_func_0029c49c(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x5u; }
    if (Z) { goto L_003a8178; }
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { goto L_003a817c; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ba4dc, 208)
extern "C" u32 script_vm_func_003ba4dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x158u);
    r0 = script_vm_func_003bbcc8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ba5a8; }
    r0 = ui_func_002879c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ba5a8; }
    r0 = (r4) + (0x9cu);
    r0 = ui_func_003bb570(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xd7cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003ba5a8; }
    r1 = _cfg_rd32((r4 + 0xd80u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r4 + 0xd88u)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003ba5a8; }
    r2 = _cfg_rd32((r4 + 0xd8cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ba5a8; }
    r0 = scrScriptProcess_func_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0xd84u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0xd88u));
    r1 = _cfg_rd32((r4 + 0xd8cu));
    r0 = scrScriptProcess_func_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0xd90u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x20u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003ba5a8; }
    r1 = (r4) + (0x42u);
    r0 = (r4) + (0x3cu);
    r0 = script_vm_func_002bd9ec(r0, r1, r2, r3);
    r0 = r4;
    r0 = script_vm_func_003b84e4(r0, r1, r2, r3);
    r0 = 0x2u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x28u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & ~(0x10u);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return script_vm_func_0022b1f8(r0, r1, r2, r3);
L_003ba5a8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e0aa0, 208)
extern "C" u32 __h18_lift_003e0aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0aa0");
extern "C" u32 __h18_lift_003e0aa0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x10u);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32(r0);
    r3 = 0x1u;
    r2 = 0x2u;
    r12 = _cfg_rd32((r1 + 0x2cu));
    r1 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_003e0b18; }
    r1 = 0x4u;
    r0 = 0x36c0u;
    r0 = __h18_call_00239b54(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { r0 = 0xc8610bf3u; }
    if (Z) { goto L_003e0b18; }
    r0 = __h18_call_00354d80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r4;
    if (Z) { goto L_003e0b20; }
    r0 = __h18_call_0035532c(r0, r1, r2, r3);
    r5 = 0xe0a1086cu;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_003e0b34; }
    r0 = r4;
    r0 = __h18_call_00239b84(r0, r1, r2, r3);
    r0 = r5;
L_003e0b18:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003e0b20:;
    /* nop/hint */
    r0 = __h18_call_00239b84(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0xe0810bf8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003e0b34:;
    r1 = (r4) + (0x2000u);
    r0 = _cfg_rd8((r1 + 0x2cu));
    r1 = _cfg_rd8((r1 + 0x2du));
    r6 = (r0) | ((r1 << 8u));
    r0 = r4;
    r0 = __h18_call_00239b84(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x8u));
    sp = (sp) + (0x10u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (C) { r0 = 0x0u; }
    if (!C) { r0 = r5; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e9ad8, 208)
extern "C" u32 __h18_lift_003e9ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e9ad8");
extern "C" u32 __h18_lift_003e9ad8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32(r2);
    r3 = (r1) + (0xf8u);
    r12 = _cfg_rd32((r0 + 0x14u));
    r0 = (r1) + (0xe8u);
    (void)_cfg_sub_f(r12, 0x8u, N, Z, C, V);
    if (!C) { switch (r12) { case 0u: goto L_003e9b18; case 1u: goto L_003e9b28; case 2u: goto L_003e9b3c; case 3u: goto L_003e9b7c; case 4u: goto L_003e9b84; case 5u: goto L_003e9b8c; case 6u: goto L_003e9b94; case 7u: goto L_003e9b9c; default: break; } }
    return r0;
L_003e9b18:;
    r2 = (r2) + (0x4u);
    r1 = (r1) + (0xbcu);
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    goto L_003e9b34;
L_003e9b28:;
    r2 = (r2) + (0x4u);
    r1 = (r1) + (0xccu);
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
L_003e9b34:;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    return r0;
L_003e9b3c:;
    s[2] = s[0];
    r2 = (r2) + (0x4u);
    s[5] = 0x3f800000u;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[6] = _cfg_u32(__builtin_sqrtf(_cfg_f32(s[3])));
    s[4] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[6]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    _cfg_wr32((r1 + 0xe4u), s[0]);
    r1 = (r1) + (0xdcu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    return r0;
L_003e9b7c:;
    _cfg_wr32(r0, s[0]);
    return r0;
L_003e9b84:;
    _cfg_wr32((r0 + 0x4u), s[0]);
    return r0;
L_003e9b8c:;
    _cfg_wr32((r0 + 0x8u), s[0]);
    return r0;
L_003e9b94:;
    _cfg_wr32(r3, s[0]);
    return r0;
L_003e9b9c:;
    _cfg_wr32((r3 + 0x4u), s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003052f0, 212)
extern "C" u32 __h18_lift_003052f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003052f0");
extern "C" u32 __h18_lift_003052f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    { u32 _a = (r0 + 0x30u); u32 _wb = (r0 + 0x30u); r6 = _cfg_rd32(_a); r0 = _wb; }
    r5 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x0u;
    r4 = _cfg_rd32(r6);
    r7 = _cfg_rd32((r5 + 0x34u));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0x90u));
    s[17] = 0x3f800000u;
    s[3] = _cfg_rd32((r5 + 0x8cu));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[16] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    if (Z || (N != V)) { goto L_00305368; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0x98u));
    s[4] = _cfg_rd32((r5 + 0x94u));
    s[2] = r7;
    s[3] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x4u), s[16]);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    _cfg_wr32((r6 + 0x8u), s[1]);
    goto L_00305374;
L_00305368:;
    s[0] = 0x0u;
    _cfg_wr32((r6 + 0x4u), s[16]);
    _cfg_wr32((r6 + 0x8u), s[0]);
L_00305374:;
    r6 = _cfg_rd32((r5 + 0x38u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003053b4; }
L_00305384:;
    r0 = 0x0u;
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    r1 = _cfg_asr32(r0, 31u);
    r5 = (r5) + (0x1u);
    r1 = (r0) + ((r1 >> 29u));
    r1 = (r1) & ~(0x7u);
    r0 = (r0) - (r1);
    r0 = (~(r0));
    _cfg_wr32((r4 + 0x14u), r0);
    r4 = (r4 + 0x14u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    r4 = (r4) + (0x1cu);
    if (C && !Z) { goto L_00305384; }
L_003053b4:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// DECOMP_FUNC(0x003059a0, 212)
extern "C" u32 __h18_lift_003059a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003059a0");
extern "C" u32 __h18_lift_003059a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x20u);
    r0 = __h18_call_0021a610(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00305a60; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00305a60; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r5 = _cfg_rd32((r4 + 0x28u));
    r6 = _cfg_rd32((r0 + 0x20u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00305a24; }
    r1 = (sp) + (0x10u);
    r0 = __h18_call_0024faa4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = sp;
    r0 = __h18_call_0024fa94(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r0 = _cfg_rd32((r5 + 0x10u));
    r2 = (sp) + (0x10u);
    s[0] = s[16];
    r1 = sp;
    r0 = __h18_call_0024f9e8(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r5 + 0x14u));
    r2 = (sp) + (0x10u);
    r1 = sp;
    r0 = __h18_call_0024f9e8(r0, r1, r2, r3);
L_00305a24:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00305a40; }
    s[0] = _cfg_rd32((r4 + 0x24u));
    s[1] = 0x3dcccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_00267fb0(r0, r1, r2, r3);
L_00305a40:;
    r0 = _cfg_rd32((r6 + 0x54u));
    r4 = ((r0) & 0xFFFFu);
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = r4;
    r0 = __h18_call_0024f800(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = r4;
    r0 = __h18_call_0024f800(r0, r1, r2, r3);
L_00305a60:;
    sp = (sp) + (0x20u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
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

// DECOMP_FUNC(0x0035e2a0, 212)
extern "C" u32 __h18_lift_0035e2a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e2a0");
extern "C" u32 __h18_lift_0035e2a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r8 = 0x0u;
    r9 = r0;
    r0 = _cfg_rd32((r0 + 0x10u));
    r10 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0035e364; }
L_0035e2bc:;
    r0 = _cfg_rd32(r10);
    r0 = _cfg_rd32((r0 + 0x24u));
    r0 = _cfg_rd8((r0 + r8));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035e354; }
    r0 = _cfg_rd32((r9 + 0x14u));
    r0 = _cfg_rd32((r0 + (r8 << 2u)));
    r5 = (r0) + (0x8u);
    r7 = _cfg_rd32((r0 + 0xcu));
    goto L_0035e34c;
L_0035e2e4:;
    r0 = _cfg_rd8((r7 + 0xcu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0035e348; }
    r0 = _cfg_rd32(r10);
    r1 = 0x2u;
    r6 = (r0) + (0x14u);
    r0 = _cfg_rd32((r0 + 0x1cu));
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035e36c; }
    r0 = _cfg_add_f(r4, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00237f10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r6);
    r1 = (r7) + (0x8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32(r6, r4);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x4u), r4);
    r2 = _cfg_rd32(r9);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_003f74e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035e36c; }
L_0035e348:;
    r7 = _cfg_rd32((r7 + 0x4u));
L_0035e34c:;
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    if (!Z) { goto L_0035e2e4; }
L_0035e354:;
    r0 = _cfg_rd32((r9 + 0x10u));
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (C && !Z) { goto L_0035e2bc; }
L_0035e364:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0035e36c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00370370, 212)
extern "C" u32 __h18_lift_00370370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370370");
extern "C" u32 __h18_lift_00370370(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r6 = r1;
    r0 = _cfg_rd32(r1);
    r2 = 0x4u;
    r1 = 0xcu;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003703e4; }
    r4 = r0;
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r7 = 0x0u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r5 + 0x8u));
    r5 = (r5 + 0x8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = r7; }
    if (!Z) { r1 = (r0) + (r5); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003703e0; }
    r0 = r6;
    r0 = __h18_call_0036edd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003703e8; }
    r1 = (r4) + (0x8u);
    r0 = (r0) - (r1);
    _cfg_wr32((r4 + 0x8u), r0);
L_003703e0:;
    r0 = r4;
L_003703e4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003703e8:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r4) + (0x8u);
    r5 = r6;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00370428; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r6;
    r2 = (r4) + (0x8u);
    if (!Z) { r7 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    r1 = r7;
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00370428:;
    r0 = _cfg_rd32(r5);
    r1 = r4;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037c200, 212)
extern "C" u32 __h18_lift_0037c200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c200");
extern "C" u32 __h18_lift_0037c200(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r7 = r1;
    r0 = _cfg_rd8(r1);
    r6 = 0x0u;
    _cfg_wr8((r4 + 0x50u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x4ea168u; }
    if (Z || (N != V)) { goto L_0037c2b8; }
L_0037c228:;
    r5 = _cfg_rd32((r4 + (r6 << 2u)));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037c2a8; }
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_00147244(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x50u));
    r1 = 0x1u;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0037c264; case 1u: goto L_0037c270; case 2u: goto L_0037c270; case 3u: goto L_0037c26c; default: break; } }
    goto L_0037c270;
L_0037c264:;
    r1 = 0x0u;
    goto L_0037c270;
L_0037c26c:;
    r1 = 0x2u;
L_0037c270:;
    r0 = r5;
    r0 = __h18_call_00147264(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x8u));
    r0 = r5;
    r0 = __h18_call_0014720c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r8 + 0x2u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
    if (Z) { goto L_0037c2a0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
L_0037c2a0:;
    r0 = r5;
    r0 = __h18_call_003603d4(r0, r1, r2, r3);
L_0037c2a8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037c228; }
L_0037c2b8:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x17u), r0);
    _cfg_wr8((r4 + 0x18u), r0);
    _cfg_wr8((r4 + 0x15u), r0);
    _cfg_wr8((r4 + 0x16u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00395024, 212)
extern "C" u32 __h18_lift_00395024(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00395024");
extern "C" u32 __h18_lift_00395024(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = __h18_call_00247344(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003950a0; }
    r0 = _cfg_rd8((r0 + 0x60u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00395058; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { goto L_00395078; }
L_00395058:;
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00395068; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (Z) { goto L_00395078; }
L_00395068:;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003950a0; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003950a0; }
L_00395078:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x52u));
    r0 = ((r5) & 0xFFFFu);
    r1 = (r1) - (0x2u);
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_003950c0; case 1u: goto L_003950c8; case 2u: goto L_003950d0; case 3u: goto L_003950d8; case 4u: goto L_003950e0; case 5u: goto L_003950e8; case 6u: goto L_003950f0; default: break; } }
L_003950a0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003950c0:;
    _cfg_wr16(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003950c8:;
    _cfg_wr16((r4 + 0x2u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003950d0:;
    _cfg_wr16((r4 + 0x6u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003950d8:;
    _cfg_wr16((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003950e0:;
    _cfg_wr16((r4 + 0xau), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003950e8:;
    _cfg_wr16((r4 + 0xcu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003950f0:;
    _cfg_wr16((r4 + 0x4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f6620, 216)
extern "C" u32 __h18_lift_003f6620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003f6620");
extern "C" u32 __h18_lift_003f6620(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = 0x4d4674u;
    r4 = r1;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f66e4; }
    r6 = _cfg_rd32((r5 + 0x34u));
    r0 = _cfg_rd32((r5 + 0x28u));
    r1 = _cfg_rd32((r0 + (r6 << 2u)));
    r0 = r5;
    r0 = r1;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r5 + 0x28u));
    r1 = _cfg_rd32((r0 + (r6 << 2u)));
    r0 = r5;
    r0 = __h18_call_001ae2f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((r5 + 0x28u));
    r1 = _cfg_rd32((r0 + (r6 << 2u)));
    r0 = r5;
    r0 = __h18_call_001ae304(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = r5;
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = r5;
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = r5;
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r4 + 0x14u), r0);
    r1 = _cfg_rd32((r5 + 0x20u));
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x18u), r1);
    r1 = _cfg_rd32((r5 + 0x24u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r1 = _cfg_rd32((r5 + 0x2cu));
    r1 = _cfg_rd32((r1 + (r6 << 2u)));
    _cfg_wr32((r4 + 0x20u), r1);
    r1 = _cfg_rd32((r5 + 0x2cu));
    r1 = _cfg_rd32((r1 + (r6 << 2u)));
    _cfg_wr32((r4 + 0x24u), r1);
    r4 = (r4 + 0x24u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x4d4674u;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003f66e4:;
    r0 = 0x4d4674u;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f8c24, 216)
extern "C" u32 __h18_lift_003f8c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8c24");
extern "C" u32 __h18_lift_003f8c24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    s[1] = 0x3f000000u;
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    s[2] = _cfg_rd32((r0 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = __h18_call_002a337c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = _cfg_rd32((r4 + 0x14u));
    r0 = (r4) + (0x14u);
    r2 = (r2 << 20u);
    r2 = (r2 >> 20u);
    r1 = s[0];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8cd0; }
    r2 = _cfg_rd16(r4);
    r0 = (r4) + ((r2 << 3u));
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    r3 = (r3 << 20u);
    r3 = (r3 >> 20u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C) { goto L_003f8cd0; }
    r0 = (r2) - (0x1u);
    s[0] = r0;
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = (r4) + ((r0 << 3u));
    r2 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    r2 = (r2 << 20u);
    r2 = (r2 >> 20u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8cd8; }
L_003f8cbc:;
    r2 = _cfg_rd32((r0 - 0x8u));
    r0 = (r0 - 0x8u);
    r2 = (r2 << 20u);
    r2 = (r2 >> 20u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8cbc; }
L_003f8cd0:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003f8cd8:;
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    r2 = (r2 << 20u);
    r2 = (r2 >> 20u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8cd8; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) - (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x003f9880, 216)
extern "C" u32 __h18_lift_003f9880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9880");
extern "C" u32 __h18_lift_003f9880(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = __h18_call_003f8c24(r0, r1, r2, r3);
    r1 = _cfg_rd16(r4);
    s[2] = _cfg_rd32((r4 + 0x10u));
    r1 = (r4) + ((r1 << 3u));
    r2 = (r1) + (0xcu);
    r1 = _cfg_rd32(r0);
    r3 = (r1 << 20u);
    r3 = (r3 >> 20u);
    s[0] = r3;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[1], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (!Z) { goto L_003f98ec; }
    r0 = (r1 >> 12u);
    s[0] = r0;
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003f98ec:;
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1 >> 12u);
    s[4] = _cfg_rd32((r4 + 0x8u));
    s[6] = 0x3f800000u;
    r2 = (r0 << 20u);
    r0 = (r0 >> 12u);
    r2 = (r2 >> 20u);
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[0] = r1;
    s[2] = _cfg_rd32((r4 + 0xcu));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[5] = s[2];
    s[3] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x00340c30, 220)
extern "C" u32 __h18_lift_00340c30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00340c30");
extern "C" u32 __h18_lift_00340c30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd8((r0 + 0x1cu));
    s[1] = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00340c54; }
    s[0] = 0x3f800000u;
    _cfg_wr32(r1, s[0]);
    _cfg_wr32((r1 + 0x4u), s[0]);
    _cfg_wr32(r2, s[1]);
    goto L_00340cf8;
L_00340c54:;
    r3 = (r0) + (0x4u);
    s[0] = _cfg_rd32((r0 + 0x10u));
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_rd32((r0 + 0x14u));
    s[8] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[5] = 0x40000000u;
    r12 = _cfg_rd32((r12 + 0xcu));
    r3 = _cfg_rd32((r3 + 0x10u));
    s[9] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    s[0] = _cfg_rd32((r12 + 0x14u));
    s[2] = _cfg_rd32((r12 + 0x18u));
    r12 = _cfg_rd16((r3 + 0x24u));
    r3 = _cfg_rd16((r3 + 0x26u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[6] = r12;
    s[7] = r3;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[0] = _cfg_u32(static_cast<float>(s[6]));
    s[2] = _cfg_u32(static_cast<float>(s[7]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[8]) * _cfg_f32(s[5])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[9]) * _cfg_f32(s[5])));
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[0] = s[2]; }
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[3]));
    _cfg_wr32(r1, s[2]);
    s[5] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[4]));
    _cfg_wr32((r1 + 0x4u), s[5]);
    _cfg_wr32(r2, s[1]);
    _cfg_wr32((r2 + 0x4u), s[1]);
    s[0] = _cfg_rd32((r0 + 0x10u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00340ce4; }
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[3]));
    _cfg_wr32(r2, s[2]);
L_00340ce4:;
    s[0] = _cfg_rd32((r0 + 0x14u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00340cfc; }
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[4]));
L_00340cf8:;
    _cfg_wr32((r2 + 0x4u), s[1]);
L_00340cfc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003491c8, 220)
extern "C" u32 script_vm_func_003491c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = ui_func_002c0b94(r0, r1, r2, r3);
    r1 = (r0) + (0x1f400u);
    r1 = (r1) + (0x58u);
    r0 = (r0) + (0x1f800u);
    r1 = _cfg_rd32(r1);
    r0 = (r0) + (0x5cu);
    r5 = 0x0u;
    r4 = r5;
    r6 = r5;
    _cfg_wr32(r0, r1);
L_003491f4:;
    r0 = ((r4) & 0xFFFFu);
    r1 = 0x0u;
    r0 = script_vm_func_0029923c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00349290; }
    r0 = ((r4) & 0xFFFFu);
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00349290; }
    r1 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!Z) { goto L_00349290; }
    r0 = _cfg_rd8((r0 + 0x7u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00349290; }
    r0 = ((r4) & 0xFFFFu);
    r0 = script_vm_func_00240b9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00349290; }
    r5 = ((r4) & 0xFFFFu);
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r5 << 2u));
    r1 = _cfg_rd8((r0 + 0x200u));
    r2 = _cfg_rd8((r0 + 0x202u));
    _cfg_wr8((r0 + 0x201u), r6);
    r1 = (r1) & ~(0xc0u);
    r2 = (r2) & ~(0x1u);
    r1 = (r1) | (0x21u);
    _cfg_wr8((r0 + 0x202u), r2);
    _cfg_wr8((r0 + 0x200u), r1);
    r0 = r5;
    r0 = script_vm_func_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r5; }
    if (Z) { r0 = script_vm_func_0028f15c(r0, r1, r2, r3); }
    r5 = 0x1u;
L_00349290:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x190u, N, Z, C, V);
    if (N != V) { goto L_003491f4; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8148, 220)
extern "C" u32 __h18_lift_003c8148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c8148");
extern "C" u32 __h18_lift_003c8148(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r2 = _cfg_rd32((r0 + 0xa4u));
    sp = (sp) - (0x10u);
    r0 = (~(0x0u));
    r1 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r1 = 0x1u;
    r0 = (r4) + (0xa4u);
    _cfg_wr8((r4 + 0xa8u), r1);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xa4u));
    r6 = 0x0u;
    r5 = (r4) + (0xa4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c81ac; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r5, r6);
L_003c81ac:;
    r0 = _cfg_rd32((r4 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c81e0; }
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c81dc; }
    r5 = r0;
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_003c81dc:;
    _cfg_wr32((r4 + 0xb0u), r6);
L_003c81e0:;
    r0 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c81f4; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xacu), r6);
L_003c81f4:;
    r1 = (~(0x0u));
    _cfg_wr32((r4 + 0xc0u), r1);
    r0 = _cfg_rd32((r4 + 0xa0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0xa0u), r6); }
    r0 = __h18_call_00275c2c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0024f15c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x80u), r6);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003dbd6c, 220)
extern "C" u32 __h18_lift_003dbd6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dbd6c");
extern "C" u32 __h18_lift_003dbd6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = (r0) + (0x2c00u);
    r4 = (r4) + (0x39cu);
    sp = (sp) - (0x104u);
    r1 = 0xffu;
    r0 = (r0) + (0x2c00u);
    _cfg_wr8(r4, r1);
    r1 = 0x80u;
    r0 = (r0) + (0x3a4u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dbdac; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r5);
L_003dbdac:;
    r1 = 0x80u;
    r0 = sp;
    _cfg_wr8((r4 + 0x88u), r5);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r5 = 0x4008f0u;
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r2 = r5;
    r1 = (r5) + (0x20u);
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = (sp) + (0x80u);
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r5 = sp;
    r0 = r5;
    r1 = 0x2fu;
    r0 = __h18_call_00252520(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop */
    r0 = __h18_call_0024a964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003dbe38; }
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = r5;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x88u));
    r0 = (r0) | (0x1u);
    _cfg_wr8((r4 + 0x88u), r0);
L_003dbe38:;
    sp = (sp) + (0x104u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8c7c, 220)
extern "C" u32 __h18_lift_003e8c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8c7c");
extern "C" u32 __h18_lift_003e8c7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r2;
    r7 = r0;
    r5 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = _cfg_rd32(r0);
    r8 = 0x0u;
    r6 = _cfg_rd32(r0);
    _cfg_logic_f((r6) & (0x8u), N, Z);
    if (!Z) { goto L_003e8cd4; }
    s[0] = s[16];
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { goto L_003e8ccc; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e8ccc:;
    _cfg_wr32(r5, s[0]);
    r4 = (r4) | (0x1u);
L_003e8cd4:;
    _cfg_logic_f((r6) & (0x10u), N, Z);
    if (!Z) { goto L_003e8d10; }
    r0 = _cfg_rd32(r7);
    s[0] = s[16];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x10u)); }
    if (!Z) { goto L_003e8d08; }
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = (r0 + 0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e8d08:;
    _cfg_wr32((r5 + 0x4u), s[0]);
    r4 = (r4) | (0x2u);
L_003e8d10:;
    _cfg_logic_f((r6) & (0x20u), N, Z);
    if (!Z) { goto L_003e8d4c; }
    r0 = _cfg_rd32(r7);
    s[0] = s[16];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x14u)); }
    if (!Z) { goto L_003e8d44; }
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1) + (r0); }
    r0 = r8;
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e8d44:;
    _cfg_wr32((r5 + 0x8u), s[0]);
    r4 = (r4) | (0x4u);
L_003e8d4c:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// DECOMP_FUNC(0x00358b0c, 224)
extern "C" u32 __h18_lift_00358b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00358b0c");
extern "C" u32 __h18_lift_00358b0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x10u);
    r6 = 0x0u;
    r4 = r0;
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x4u), r6);
    r0 = _cfg_rd32(r0);
    r3 = 0x2u;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r12 = _cfg_rd32((r0 + 0x2cu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00358bd8; }
    r0 = _cfg_rd8((sp + 0x8u));
    r5 = 0xe0a1086cu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00358bd4; }
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x4u), r6);
    r0 = _cfg_rd32(r4);
    r3 = 0x3u;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r12 = _cfg_rd32((r0 + 0x2cu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00358bd8; }
    r1 = _cfg_rd8((sp + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r5) | ((r5 >> 31u)); }
    if (!Z) { goto L_00358bd8; }
    r6 = 0x4656d0u;
    r1 = _cfg_rd8((r6 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00358bb8; }
    r0 = r4;
    r0 = __h18_call_003e0aa0(r0, r1, r2, r3);
    r1 = 0x1u;
    r1 = (r1) + (_cfg_asr32(r0, 31u));
    _cfg_wr8((r6 + 0x2u), r1);
L_00358bb8:;
    r1 = _cfg_rd8((r6 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00358bd8; }
    r1 = 0xc8610bf3u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00358bd8; }
L_00358bd4:;
    r0 = r5;
L_00358bd8:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f95b8, 224)
extern "C" u32 __h18_lift_003f95b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f95b8");
extern "C" u32 __h18_lift_003f95b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = __h18_call_003f8aa8(r0, r1, r2, r3);
    r2 = _cfg_rd16(r0);
    s[2] = 0x3d000000u;
    s[0] = _cfg_rd32((r4 + 0x10u));
    s[1] = r2;
    r1 = _cfg_rd16(r4);
    r1 = (r1) + ((r1 << 1u));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r1 = (r4) + ((r1 << 1u));
    r1 = (r1) + (0xeu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_vcmp_f(s[1], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_003f9628; }
    r0 = _cfg_rd16((r0 + 0x2u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003f9628:;
    r2 = _cfg_rd16((r0 + 0x6u));
    r1 = (r0) + (0x6u);
    r0 = _cfg_rd16((r0 + 0x2u));
    s[3] = r2;
    s[4] = _cfg_rd32((r4 + 0x8u));
    s[6] = 0x3f800000u;
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[0] = r0;
    r0 = _cfg_rd16((r1 + 0x2u));
    s[2] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[3] = _cfg_u32(static_cast<float>(s[2]));
    s[2] = _cfg_rd32((r4 + 0xcu));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[5] = s[2];
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[0]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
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

// DECOMP_FUNC(0x0033e9f8, 228)
extern "C" u32 __h18_lift_0033e9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033e9f8");
extern "C" u32 __h18_lift_0033e9f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x40u);
    r4 = r0;
    r5 = r1;
    r2 = r1;
    r1 = 0x3ff7ecu;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r6 = 0x433158u;
    r0 = 0xcu;
    r1 = (r5) - (0x1u);
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32(r6);
    r2 = 0x1u;
    r1 = r5;
    r0 = __h18_call_0023e500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033ea54; }
    r0 = _cfg_rd32(r6);
    r2 = sp;
    r1 = r5;
    r0 = __h18_call_00389738(r0, r1, r2, r3);
    goto L_0033ea5c;
L_0033ea54:;
    r0 = sp;
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
L_0033ea5c:;
    _cfg_wr32((r4 + 0x28u), r0);
    r2 = 0x1u;
    _cfg_wr32((r4 + 0x4u), r5);
    _cfg_wr8((r4 + 0x3cu), r2);
    _cfg_wr32((r4 + 0x10u), r0);
    r1 = 0x57444b4eu;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r4 + 0x10u), r0); }
    if (!Z) { goto L_0033eac8; }
    r1 = (r0) + (0x28u);
    _cfg_wr32((r4 + 0x14u), r1);
    r2 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) + ((r2 << 5u));
    _cfg_wr32((r4 + 0x18u), r1);
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = (r2) + ((r2 << 2u));
    r1 = (r1) + ((r2 << 3u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd16((r0 + 0x6u));
    r1 = (r1) + ((r2 << 2u));
    _cfg_wr32((r4 + 0x20u), r1);
    r0 = _cfg_rd16((r0 + 0xcu));
    r0 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    _cfg_wr32((r4 + 0x24u), r0);
L_0033eac8:;
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003575b4, 228)
extern "C" u32 __h18_lift_003575b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003575b4");
extern "C" u32 __h18_lift_003575b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r2, 0xau, N, Z, C, V);
    sp = (sp) - (0x34u);
    r6 = r0;
    r5 = r1;
    r4 = r2;
    r7 = r3;
    if (!Z && (N == V)) { goto L_00357668; }
    r1 = 0x13af98u;
    r3 = 0xau;
    r2 = 0x4u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r12 = 0x0u; }
    if (Z || (N != V)) { goto L_0035760c; }
    r12 = (r4) & (0x1u);
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0035760c; }
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((sp + 0x8u), r0);
L_0035760c:;
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (N != V) { r3 = (sp) + (0x8u); }
    if (N == V) { goto L_00357644; }
L_00357618:;
    r2 = _cfg_rd32((r5 + (r12 << 2u)));
    r1 = (r3) + ((r12 << 2u));
    r0 = (r5) + ((r12 << 2u));
    r12 = (r12) + (0x2u);
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    _cfg_wr32(r1, r2);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    if (N != V) { goto L_00357618; }
L_00357644:;
    { u32 _a = (sp + 0x48u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = r7;
    r2 = r4;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x8u);
    r0 = r6;
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00357668:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r4);
    }
    r0 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x10u), r0);
    r2 = 0x357838u;
    r1 = r4;
    r0 = sp;
    _cfg_wr8((sp + 0xcu), r3);
    r0 = __h18_call_0015f714(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
