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

extern "C" u32 __h18_call_001526b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001526b4"); // 0x001526b4
extern "C" u32 __h18_call_0013af78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af78"); // 0x0013af78
extern "C" u32 __h18_call_002ba5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba5f8"); // 0x002ba5f8
extern "C" u32 __h18_call_0013af88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af88"); // 0x0013af88


extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8


extern "C" u32 __h18_call_0027dbfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbfc"); // 0x0027dbfc
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218


extern "C" u32 __h18_call_00230ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230ae8"); // 0x00230ae8
extern "C" u32 __h18_call_0023347c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023347c"); // 0x0023347c
extern "C" u32 __h18_call_002334d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002334d8"); // 0x002334d8
extern "C" u32 __h18_call_002335a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002335a4"); // 0x002335a4
extern "C" u32 __h18_call_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c"); // 0x00240e8c
extern "C" u32 __h18_call_00248fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00248fa4"); // 0x00248fa4
extern "C" u32 __h18_call_00248ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00248ffc"); // 0x00248ffc
extern "C" u32 __h18_call_002594cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002594cc"); // 0x002594cc
extern "C" u32 __h18_call_0026b7ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b7ec"); // 0x0026b7ec
extern "C" u32 __h18_call_002972e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002972e8"); // 0x002972e8
extern "C" u32 __h18_call_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029ebc4"); // 0x0029ebc4
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468


extern "C" u32 __h18_call_0014515c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdModel_func_0014515c"); // 0x0014515c
extern "C" u32 __h18_call_00152de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152de4"); // 0x00152de4
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_00246908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246908"); // 0x00246908
extern "C" u32 __h18_call_00249fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EftLoadFile_func_00249fac"); // 0x00249fac
extern "C" u32 __h18_call_0024a80c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a80c"); // 0x0024a80c
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_002916b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002916b8"); // 0x002916b8
extern "C" u32 __h18_call_00291950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00291950"); // 0x00291950
extern "C" u32 __h18_call_002923d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002923d0"); // 0x002923d0
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_002a8608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a8608"); // 0x002a8608
extern "C" u32 __h18_call_002a94e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdModel_func_002a94e8"); // 0x002a94e8
extern "C" u32 __h18_call_002a9acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdModel_func_002a9acc"); // 0x002a9acc
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_003418f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003418f4"); // 0x003418f4


extern "C" u32 __h18_call_0020fe90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020fe90"); // 0x0020fe90
extern "C" u32 __h18_call_0020ffa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020ffa0"); // 0x0020ffa0
extern "C" u32 __h18_call_00210074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00210074"); // 0x00210074
extern "C" u32 __h18_call_00238e18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00238e18"); // 0x00238e18
extern "C" u32 __h18_call_00276c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276c24"); // 0x00276c24
extern "C" u32 __h18_call_00282f00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282f00"); // 0x00282f00
extern "C" u32 __h18_call_002872a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002872a4"); // 0x002872a4
extern "C" u32 __h18_call_00287300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287300"); // 0x00287300
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_00295010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetCalculatedScale"); // 0x00295010
extern "C" u32 __h18_call_002a0de8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0de8"); // 0x002a0de8
extern "C" u32 __h18_call_002a5930(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a5930"); // 0x002a5930
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a7bd4"); // 0x002a7bd4
extern "C" u32 __h18_call_002adb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adb40"); // 0x002adb40
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002aedcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aedcc"); // 0x002aedcc
extern "C" u32 __h18_call_002aef6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aef6c"); // 0x002aef6c
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b8d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8d24"); // 0x002b8d24
extern "C" u32 __h18_call_002b90c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b90c0"); // 0x002b90c0
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002cf640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002cf640"); // 0x002cf640
extern "C" u32 __h18_call_003b8d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003b8d2c"); // 0x003b8d2c
extern "C" u32 __h18_call_003b9a2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003b9a2c"); // 0x003b9a2c



extern "C" u32 __h18_call_00140854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00140854"); // 0x00140854
extern "C" u32 __h18_call_00140910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00140910"); // 0x00140910
extern "C" u32 __h18_call_001409d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001409d4"); // 0x001409d4
extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_00192320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00192320"); // 0x00192320
extern "C" u32 __h18_call_001ed530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ed530"); // 0x001ed530
extern "C" u32 __h18_call_001f9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001f9008"); // 0x001f9008
extern "C" u32 __h18_call_0020730c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020730c"); // 0x0020730c
extern "C" u32 __h18_call_0020fe84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020fe84"); // 0x0020fe84
extern "C" u32 __h18_call_002105b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002105b0"); // 0x002105b0
extern "C" u32 __h18_call_0021b9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021b9f8"); // 0x0021b9f8
extern "C" u32 __h18_call_002303c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002303c8"); // 0x002303c8
extern "C" u32 __h18_call_0023046c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0023046c"); // 0x0023046c
extern "C" u32 __h18_call_0023282c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023282c"); // 0x0023282c
extern "C" u32 __h18_call_0023aff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023aff0"); // 0x0023aff0
extern "C" u32 __h18_call_00249acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249acc"); // 0x00249acc
extern "C" u32 __h18_call_00250614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250614"); // 0x00250614
extern "C" u32 __h18_call_00253f24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253f24"); // 0x00253f24
extern "C" u32 __h18_call_00253f64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253f64"); // 0x00253f64
extern "C" u32 __h18_call_0025779c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025779c"); // 0x0025779c
extern "C" u32 __h18_call_0025c110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c110"); // 0x0025c110
extern "C" u32 __h18_call_00263eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00263eac"); // 0x00263eac
extern "C" u32 __h18_call_00264b68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264b68"); // 0x00264b68
extern "C" u32 __h18_call_002653ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002653ac"); // 0x002653ac
extern "C" u32 __h18_call_00265e24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00265e24"); // 0x00265e24
extern "C" u32 __h18_call_0026617c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026617c"); // 0x0026617c
extern "C" u32 __h18_call_00276cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276cac"); // 0x00276cac
extern "C" u32 __h18_call_00282600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282600"); // 0x00282600
extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c
extern "C" u32 __h18_call_00287300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287300"); // 0x00287300
extern "C" u32 __h18_call_00287b10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287b10"); // 0x00287b10
extern "C" u32 __h18_call_0028c0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0a8"); // 0x0028c0a8
extern "C" u32 __h18_call_0028c0b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0b8"); // 0x0028c0b8
extern "C" u32 __h18_call_0028c0ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0ec"); // 0x0028c0ec
extern "C" u32 __h18_call_0028c124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c124"); // 0x0028c124
extern "C" u32 __h18_call_0028c204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c204"); // 0x0028c204
extern "C" u32 __h18_call_0028c214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c214"); // 0x0028c214
extern "C" u32 __h18_call_0028c850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c850"); // 0x0028c850
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_00291964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00291964"); // 0x00291964
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_002931f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002931f0"); // 0x002931f0
extern "C" u32 __h18_call_002958bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958bc"); // 0x002958bc
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128"); // 0x00297128
extern "C" u32 __h18_call_00297e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297e30"); // 0x00297e30
extern "C" u32 __h18_call_00297f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297f40"); // 0x00297f40
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029e3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3d0"); // 0x0029e3d0
extern "C" u32 __h18_call_0029e41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e41c"); // 0x0029e41c
extern "C" u32 __h18_call_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e468"); // 0x0029e468
extern "C" u32 __h18_call_002a0dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0dd4"); // 0x002a0dd4
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a5058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a5058"); // 0x002a5058
extern "C" u32 __h18_call_002a5930(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a5930"); // 0x002a5930
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002ad784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad784"); // 0x002ad784
extern "C" u32 __h18_call_002ad8a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad8a0"); // 0x002ad8a0
extern "C" u32 __h18_call_002ae464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae464"); // 0x002ae464
extern "C" u32 __h18_call_002af624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af624"); // 0x002af624
extern "C" u32 __h18_call_002b09c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b09c4"); // 0x002b09c4
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b2d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2d6c"); // 0x002b2d6c
extern "C" u32 __h18_call_002b4d78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b4d78"); // 0x002b4d78
extern "C" u32 __h18_call_002b7488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7488"); // 0x002b7488
extern "C" u32 __h18_call_002b80d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b80d4"); // 0x002b80d4
extern "C" u32 __h18_call_002b8104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8104"); // 0x002b8104
extern "C" u32 __h18_call_002b8524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8524"); // 0x002b8524
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002bb0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb0b4"); // 0x002bb0b4
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c00d4"); // 0x002c00d4
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c86a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c86a8"); // 0x002c86a8
extern "C" u32 __h18_call_002d298c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d298c"); // 0x002d298c
extern "C" u32 __h18_call_002d5fe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d5fe8"); // 0x002d5fe8
extern "C" u32 __h18_call_002d91a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d91a0"); // 0x002d91a0
extern "C" u32 __h18_call_002e0020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e0020"); // 0x002e0020
extern "C" u32 __h18_call_002fb7a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fb7a0"); // 0x002fb7a0
extern "C" u32 __h18_call_00335378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00335378"); // 0x00335378
extern "C" u32 __h18_call_00343f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343f1c"); // 0x00343f1c
extern "C" u32 __h18_call_00349c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00349c6c"); // 0x00349c6c
extern "C" u32 __h18_call_00385d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00385d94"); // 0x00385d94
extern "C" u32 __h18_call_003878d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003878d0"); // 0x003878d0
extern "C" u32 __h18_call_003879a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003879a0"); // 0x003879a0
extern "C" u32 __h18_call_00387ff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00387ff0"); // 0x00387ff0
extern "C" u32 __h18_call_003880c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003880c4"); // 0x003880c4
extern "C" u32 __h18_call_00389584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389584"); // 0x00389584
extern "C" u32 __h18_call_00389b58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389b58"); // 0x00389b58
extern "C" u32 __h18_call_00389d04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389d04"); // 0x00389d04
extern "C" u32 __h18_call_00399d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00399d4c"); // 0x00399d4c
extern "C" u32 __h18_call_0039bdf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0039bdf0"); // 0x0039bdf0
extern "C" u32 __h18_call_0039cd3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039cd3c"); // 0x0039cd3c
extern "C" u32 __h18_call_0039d730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0039d730"); // 0x0039d730
extern "C" u32 __h18_call_003c2ad0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003c2ad0"); // 0x003c2ad0


extern "C" u32 script_vm_func_001db500(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001db500
extern "C" u32 ui_func_001db988(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001db988


// Batch 39 C: 100 disjoint TODO functions, preserved byte-for-byte.

// DECOMP_FUNC(0x002bb988, 64)
extern "C" u32 __h18_lift_002bb988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb988");
extern "C" u32 __h18_lift_002bb988(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = 0x4d4200u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r12 = 0xbca3u;
    r3 = 0x5u;
    r4 = 0x0u;
    _cfg_wr8(r0, r3);
    _cfg_wr8((r0 + 0x1u), r4);
    _cfg_wr16((r0 + 0x2u), r12);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = __h18_call_002ad784(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002ad8a0(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0020fde0, 68)
extern "C" u32 __h18_lift_0020fde0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020fde0");
extern "C" u32 __h18_lift_0020fde0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x464a70u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (!C || Z) { goto L_0020fe18; }
    r1 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_add_f(r2, (r0 << 2u), N, Z, C, V);
    if (Z) { goto L_0020fe18; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x8u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0020fe18:;
    r0 = 0x0u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00210030, 68)
extern "C" u32 __h18_lift_00210030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00210030");
extern "C" u32 __h18_lift_00210030(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002872a4(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_0020ffa0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    r1 = _cfg_rd32((r0 + 0x68u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    return __h18_call_00210074(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x002200f8, 68)
extern "C" u32 __h18_lift_002200f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002200f8");
extern "C" u32 __h18_lift_002200f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x464a70u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (!C || Z) { goto L_00220130; }
    r1 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_add_f(r2, (r0 << 2u), N, Z, C, V);
    if (Z) { goto L_00220130; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0xcu));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00220130:;
    r0 = 0x0u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00238dd4, 68)
extern "C" u32 __h18_lift_00238dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00238dd4");
extern "C" u32 __h18_lift_00238dd4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r2; _cfg_logic_f(r4, N, Z);
    sp = (sp) - (0x8u);
    r6 = r0;
    r5 = r1;
    if (Z) { goto L_00238e04; }
    r1 = (r5) + (0x20u);
    r0 = sp;
    r0 = __h18_call_00238e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
L_00238e04:;
    sp = (sp) + (0x8u);
    r1 = (r5) + (0x20u);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_00238e18(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x0023eb7c, 68)
extern "C" u32 __h18_lift_0023eb7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023eb7c");
extern "C" u32 __h18_lift_0023eb7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r5;
    r0 = __h18_call_00287300(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002a5930(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0029f088, 68)
extern "C" u32 camp_func_0029f088(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x1u));
    u32 t1 = (0x4def48u + (t0 << 0x5u));
    u32 t2 = script_vm_func_001db500(t1, 0x60u, a2, a3);
    return ui_func_001db988(t1, a1, a2, a3);
};

// DECOMP_FUNC(0x002a58ec, 68)
extern "C" u32 __h18_lift_002a58ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a58ec");
extern "C" u32 __h18_lift_002a58ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0020fe90(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r5;
    r0 = __h18_call_00287300(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_002a5930(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x002358dc, 72)
extern "C" u32 __h18_lift_002358dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002358dc");
extern "C" u32 __h18_lift_002358dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_002358fc; }
    r0 = _cfg_rd8((r0 + 0x8u));
    r1 = 0x40b6f4u;
    r0 = _cfg_rd32((r1 + (r0 << 2u)));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3);
L_002358fc:;
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { goto L_00235918; }
    r0 = _cfg_rd8((r0 + 0x9u));
    r1 = 0x40b700u;
    r0 = _cfg_rd32((r1 + (r0 << 2u)));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3);
L_00235918:;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x00259b28, 72)
extern "C" u32 __h18_lift_00259b28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259b28");
extern "C" u32 __h18_lift_00259b28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r1;
    r1 = (0x100u) - (r3);
    s[1] = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = r2;
    s[3] = s[0];
    s[0] = r4;
    s[2] = 0x3b800000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = (~(0x0u));
    r1 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r12;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    return __h18_call_002b09c4(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00262bd4, 72)
extern "C" u32 __h18_lift_00262bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00262bd4");
extern "C" u32 __h18_lift_00262bd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = 0x4d92f0u;
    r12 = 0x0u;
    r2 = r12;
L_00262be4:;
    r3 = (r4) + ((r2 << 3u));
    r5 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00262c10; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x40u, N, Z, C, V);
    if (N != V) { goto L_00262be4; }
L_00262c00:;
    _cfg_wr32((r12 + 0x4u), r0);
    _cfg_wr32(r12, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_00262c10:;
    r12 = r3;
    goto L_00262c00;
    return r0;
};

// DECOMP_FUNC(0x00262c1c, 72)
extern "C" u32 __h18_lift_00262c1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00262c1c");
extern "C" u32 __h18_lift_00262c1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = 0x4d94f0u;
    r12 = 0x0u;
    r2 = r12;
L_00262c2c:;
    r3 = (r4) + ((r2 << 3u));
    r5 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00262c58; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x40u, N, Z, C, V);
    if (N != V) { goto L_00262c2c; }
L_00262c48:;
    _cfg_wr32((r12 + 0x4u), r0);
    _cfg_wr32(r12, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_00262c58:;
    r12 = r3;
    goto L_00262c48;
    return r0;
};

// DECOMP_FUNC(0x00267f68, 72)
extern "C" u32 __h18_lift_00267f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00267f68");
extern "C" u32 __h18_lift_00267f68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x20u));
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0028c850(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00267fa8; }
    r0 = (r4) + (0x2200u);
    r0 = __h18_call_00249acc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00267fa8; }
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0028c214(r0, r1, r2, r3);
    r0 = (r4) + (0x2200u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0028c204(r0, r1, r2, r3);
L_00267fa8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0026ca8c, 72)
extern "C" u32 __h18_lift_0026ca8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ca8c");
extern "C" u32 __h18_lift_0026ca8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x20u));
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0028c124(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026cacc; }
    r0 = (r4) + (0x2200u);
    r0 = __h18_call_0028c0ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026cacc; }
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0028c0b8(r0, r1, r2, r3);
    r0 = (r4) + (0x2200u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0028c0a8(r0, r1, r2, r3);
L_0026cacc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00288948, 72)
extern "C" u32 __h18_lift_00288948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00288948");
extern "C" u32 __h18_lift_00288948(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44e178u;
    r4 = _cfg_rd32(r5);
    r0 = r4;
    r0 = __h18_call_00263eac(r0, r1, r2, r3);
    r0 = __h18_call_002a5058(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00288988; }
    r0 = __h18_call_0021b9f8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00276cac(r0, r1, r2, r3);
L_00288988:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002912ac, 72)
extern "C" u32 __h18_lift_002912ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002912ac");
extern "C" u32 __h18_lift_002912ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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
    s[2] = _cfg_rd32(r0);
    s[3] = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    _cfg_wr32(r0, s[2]);
    if (N != V) { goto L_002912dc; }
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_002912e8; }
L_002912d4:;
    _cfg_wr32(r0, s[1]);
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002912dc:;
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002912d4; }
L_002912e8:;
    s[1] = s[2];
    goto L_002912d4;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x00254ff0, 76)
extern "C" u32 __h18_lift_00254ff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254ff0");
extern "C" u32 __h18_lift_00254ff0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = 0x0u;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00255024; }
L_0025500c:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_0025502c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd32((r0 + 0x8u)); }
L_00255024:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0025502c:;
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025500c; }
    goto L_00255024;
    return r0;
};

// DECOMP_FUNC(0x00276bd8, 76)
extern "C" u32 __h18_lift_00276bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276bd8");
extern "C" u32 __h18_lift_00276bd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44cdf0u;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276c1c; }
    r0 = (r4) + (0x12000u);
    r0 = (r0) + (0x334u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    r0 = __h18_call_003c2ad0(r0, r1, r2, r3);
    r0 = (r4) + (0x40u);
    r0 = __h18_call_00399d4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276c1c; }
    r0 = (r4) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0039bdf0(r0, r1, r2, r3);
L_00276c1c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002b792c, 76)
extern "C" u32 __h18_lift_002b792c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b792c");
extern "C" u32 __h18_lift_002b792c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r1;
    r1 = (0x100u) - (r3);
    s[1] = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = r2;
    s[3] = s[0];
    s[0] = r4;
    s[2] = 0x3b800000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r5 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32((sp + 0xcu));
    r1 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r12;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    return __h18_call_002b09c4(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002bd3fc, 76)
extern "C" u32 __h18_lift_002bd3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd3fc");
extern "C" u32 __h18_lift_002bd3fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = (r0) + (0x4u);
    r6 = r1;
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r1 = r6;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_001409d4(r0, r1, r2, r3);
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x1u;
    r0 = __h18_call_002bb0b4(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002b4d78(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0022d944, 80)
extern "C" u32 __h18_lift_0022d944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022d944");
extern "C" u32 __h18_lift_0022d944(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r6 = r1;
    r0 = (r0) + (0x20u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0x590u));
    r1 = r0;
    r5 = (r4) + (0x590u);
    r2 = r7;
    r0 = r3;
    r0 = __h18_call_0023347c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00233488, 80)
extern "C" u32 __h18_lift_00233488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00233488");
extern "C" u32 __h18_lift_00233488(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r1 = (r0) + (0x20u);
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x15cu);
    r0 = __h18_call_00230ae8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x590u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = (r4) + (0x20u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002335a4(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0xdcu);
    r0 = __h18_call_002334d8(r0, r1, r2, r3);
    r0 = (r4) + (0xdcu);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x3u;
    r0 = r0;
    return __h18_call_002334d8(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x0024af9c, 80)
extern "C" u32 __h18_lift_0024af9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024af9c");
extern "C" u32 __h18_lift_0024af9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024afc8; }
    r0 = __h18_call_00253f64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024afc8; }
    r0 = __h18_call_00253f24(r0, r1, r2, r3);
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_0024afc8:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c0a6c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x4u));
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0028a580, 80)
extern "C" u32 __h18_lift_0028a580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a580");
extern "C" u32 __h18_lift_0028a580(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028a5c4; }
    r1 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x17u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0028a5c8; }
    r0 = _cfg_rd8((r0 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_0028a5c4; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V); }
    if (Z) { goto L_0028a5c4; }
    return __h18_call_002958bc(r0, r1, r2, r3);
L_0028a5c4:;
    r0 = 0x1u;
L_0028a5c8:;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002a9498, 80)
extern "C" u32 __h18_lift_002a9498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a9498");
extern "C" u32 __h18_lift_002a9498(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r2 = r1;
    r3 = _cfg_rd32((r0 + 0x4u));
    r4 = r0;
    r1 = r0;
    r0 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x18u), r0);
    r0 = _cfg_rd32((r1 + 0x4u));
    r3 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_002a9acc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = __h18_call_0014515c(r0, r1, r2, r3);
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_002a94e8(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x002acb3c, 80)
extern "C" s32 ui_func_002acb3c(u16* dst, const char* src, u32 n) {
    u32* state = reinterpret_cast<u32* (*)(u32, u32)>(0x002c68e3u)(0u, 2u); // Thumb bl #0x2c68e2
    using MbrtowcFn = s32 (*)(u16*, u32, u32*);
    u32 count = 0u;
    while (dst == nullptr || count < n) {
        u16 wc = 0;
        s32 r = reinterpret_cast<MbrtowcFn>(0x001008c9u)(&wc, static_cast<u8>(*src++), state); // Thumb bl #0x1008c8
        if (r == -1) {
            return -1;
        }
        if (r == -2) {
            continue;
        }
        if (dst != nullptr) {
            dst[count] = wc;
        }
        ++count;
        if (wc == 0u) {
            return static_cast<s32>(count - 1u);
        }
    }
    return static_cast<s32>(count);
}

// DECOMP_FUNC(0x002ad8a8, 80)
extern "C" u32 __h18_lift_002ad8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad8a8");
extern "C" u32 __h18_lift_002ad8a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x44e450u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    r4 = r0;
    r12 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ad8dc; }
    r1 = 0x0u;
    _cfg_wr32(r3, r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r1;
    r2 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_002ad8dc:;
    sp = (sp) + (0x8u);
    r2 = 0x0u;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = r2;
    return __h18_call_001526b4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002b48dc, 80)
extern "C" const void* script_vm_func_002b48dc(
    const void* key, const void* base, u32 nmemb, u32 size,
    s32 (*cmp)(const void*, const void*)) {
    const u8* b = static_cast<const u8*>(base);
    while (nmemb != 0u) {
        if (nmemb == 1u) {
            return (cmp(key, b) == 0) ? b : nullptr;
        }
        u32 half = nmemb >> 1;
        const u8* mid = b + half * size;
        s32 r = cmp(key, mid);
        if (r == 0) {
            return mid;
        }
        if (r < 0) {
            nmemb = half;
        } else {
            b = mid + size;
            nmemb = (nmemb - half) - 1u;
        }
    }
    return nullptr;
}

// DECOMP_FUNC(0x0023d558, 84)
extern "C" u32 __h18_lift_0023d558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023d558");
extern "C" u32 __h18_lift_0023d558(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x476628u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0023d598; }
    r0 = 0x476628u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023d598; }
    r0 = 0x4efd2cu;
    s[0] = 0x0u;
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = 0x476628u;
    r0 = r0;
L_0023d598:;
    r0 = 0x4efd2cu;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0026f084, 84)
extern "C" u32 __h18_lift_0026f084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f084");
extern "C" u32 __h18_lift_0026f084(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026f0c0; }
    _cfg_wr32((r0 + 0x20u), r1);
    s[0] = 0x3c449ba6u;
    s[1] = 0x43af0000u;
    _cfg_wr32((r0 + 0x18u), s[0]);
    s[2] = 0x3f99999au;
    s[3] = 0x40a9999au;
    s[4] = 0x3f000000u;
    _cfg_wr32((r0 + 0x10u), s[1]);
    r2 = 0x7u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    }
    r0 = r3;
    return __h18_call_00343f1c(r0, r1, r2, r3);
L_0026f0c0:;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00270404, 84)
extern "C" u32 __h18_lift_00270404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270404");
extern "C" u32 __h18_lift_00270404(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x3fu;
    r7 = 0x0u;
    r6 = 0x447e58u;
L_00270414:;
    r5 = ((r4 << 3u)) - (r4);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027043c; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r5 << 3u));
    _cfg_wr32((r0 + 0x3cu), r7);
L_0027043c:;
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!N) { goto L_00270414; }
    r0 = __h18_call_002e0020(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    /* nop */
    return __h18_call_00192320(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0027d830, 84)
extern "C" u32 __h18_lift_0027d830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d830");
extern "C" u32 __h18_lift_0027d830(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    r1 = _cfg_rd8((r1 + 0xacu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027d87c; }
    r4 = _cfg_rd16s((r0 + 0x2au));
    r0 = r4;
    r0 = __h18_call_00287b10(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027d86c; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002d298c(r0, r1, r2, r3);
L_0027d86c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0xffu;
    return __h18_call_002d298c(r0, r1, r2, r3);
L_0027d87c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0028550c, 84)
extern "C" u32 __h18_lift_0028550c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028550c");
extern "C" u32 __h18_lift_0028550c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    r12 = 0x44cdf0u;
    r4 = (sp) + (0x10u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32(r12);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002c86a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00285554; }
    r0 = (r4) + (0x40u);
    r0 = __h18_call_0039d730(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00285554; }
    sp = (sp) + (0x8u);
    r0 = (r4) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0039cd3c(r0, r1, r2, r3);
L_00285554:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00291a08, 84)
extern "C" u32 __h18_lift_00291a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a08");
extern "C" u32 __h18_lift_00291a08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    r5 = 0x0u;
    _cfg_wr32(r4, r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00291a2c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_00291a2c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00291a40; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
L_00291a40:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00291a54; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_00291a54:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_00291a5c(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x00291be8, 84)
extern "C" u32 __h18_lift_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8");
extern "C" u32 __h18_lift_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43dc20u;
    r0 = _cfg_rd8(r5);
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8(r5, r0);
    if (!Z && (N == V)) { goto L_00291c34; }
    r4 = _cfg_rd32((r5 + 0x4u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x4u), r0);
    _cfg_wr8(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002cf640(r0, r1, r2, r3);
L_00291c34:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00295fcc, 84)
extern "C" u32 __h18_lift_00295fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295fcc");
extern "C" u32 __h18_lift_00295fcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r5; }
    if (!Z) { goto L_00296018; }
    r0 = 0x186a0u;
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N != V) { goto L_00296008; }
    r0 = (r4) - (r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x0u;
    return __h18_call_002d5fe8(r0, r1, r2, r3);
L_00296008:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x0u;
    return __h18_call_002105b0(r0, r1, r2, r3);
L_00296018:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002bbd58, 84)
extern "C" u32 __h18_lift_002bbd58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bbd58");
extern "C" u32 __h18_lift_002bbd58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r5 = r1;
    r0 = __h18_call_002b7488(r0, r1, r2, r3);
    r2 = 0x12a3au;
    r3 = 0xf02c0u;
    r7 = r0;
    r1 = r5;
    r2 = _cfg_rd8((r6 + r2));
    r2 = (r2) | (0x80000000u);
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r0 + 0x8u);
    r2 = 0xff02c1u;
    r4 = r0;
    r0 = __h18_call_0023aff0(r0, r1, r2, r3);
    r1 = (r4) + (0x48u);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002af624(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0023fce0, 88)
extern "C" u32 __h18_lift_0023fce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023fce0");
extern "C" u32 __h18_lift_0023fce0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023fd30; }
    r0 = 0x14u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023fd20; }
    r2 = 0x420514u;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
L_0023fd20:;
    r1 = r4;
    _cfg_wr32((r4 + 0x44u), r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00349c6c(r0, r1, r2, r3);
L_0023fd30:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002a7b7c, 88)
extern "C" u32 __h18_lift_002a7b7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7b7c");
extern "C" u32 __h18_lift_002a7b7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_003b8d2c(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_003b9a2c(r0, r1, r2, r3);
    r5 = (r4) + (0xc00u);
    r0 = _cfg_rd32((r4 + 0xe5cu));
    r5 = (r5) + (0x25cu);
    r0 = r0;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7bc4; }
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0xccu);
    r0 = r0;
    r0 = (r0) - (0x400u);
    r0 = (r0) - (0xccu);
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_002a7bc4:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xe5cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_002a7bd4(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x002bb218, 88)
extern "C" u32 __h18_lift_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218");
extern "C" u32 __h18_lift_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x472340u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002bb258; }
    r0 = 0x472340u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bb258; }
    r0 = 0x4e9e48u;
    r0 = __h18_call_00140854(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x14db94u;
    r0 = r0;
    r0 = 0x472340u;
    r0 = r0;
L_002bb258:;
    r0 = 0x4e9e48u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002bd630, 88)
extern "C" u32 __h18_lift_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630");
extern "C" u32 __h18_lift_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x472364u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002bd670; }
    r0 = 0x472364u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bd670; }
    r0 = 0x4ea4c8u;
    r0 = __h18_call_00140910(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x1409b0u;
    r0 = r0;
    r0 = 0x472364u;
    r0 = r0;
L_002bd670:;
    r0 = 0x4ea4c8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0022fcf8, 92)
extern "C" u32 __h18_lift_0022fcf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fcf8");
extern "C" u32 __h18_lift_0022fcf8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x860u));
    r1 = (r2) + ((r2 << 1u));
    r1 = ((r2 << 5u)) - (r1);
    r1 = (r0) + ((r1 << 2u));
    r3 = _cfg_rd32((r1 + 0x888u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022fd40; }
    r2 = (r2) + ((r2 << 11u));
    r2 = (r0) + ((r2 << 1u));
    r4 = (r2) + (0xc00u);
    r0 = (r1) + (0x880u);
    r4 = (r4) + (0x94u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd16(r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002923d0(r0, r1, r2, r3);
L_0022fd40:;
    r1 = 0x323232ffu;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return __h18_call_0029f10c(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0022fdf0, 92)
extern "C" u32 __h18_lift_0022fdf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022fdf0");
extern "C" u32 __h18_lift_0022fdf0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x860u));
    r4 = r0;
    r0 = 0xeu;
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    r1 = (r4) + (0x4u);
    r2 = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    if (Z) { goto L_0022fe3c; }
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x7u; }
    if (!Z) { r0 = r4; }
    if (Z) { _cfg_wr32((r4 + 0x860u), r0); }
    if (!Z) { r0 = __h18_call_002303c8(r0, r1, r2, r3); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x1u;
    return __h18_call_0023046c(r0, r1, r2, r3);
L_0022fe3c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x1u;
    r0 = r0;
    return r0;
};

// DECOMP_FUNC(0x00257390, 92)
extern "C" u32 __h18_lift_00257390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00257390");
extern "C" u32 __h18_lift_00257390(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r5 + 0x10u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r5 + 0x10u), r0);
    if (!Z) { goto L_002573e0; }
    r0 = _cfg_rd32((r5 + 0xcu));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002573d8; }
L_002573bc:;
    r0 = _cfg_rd32((r5 + 0x14u));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = __h18_call_002c0a6c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002573bc; }
L_002573d8:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_002573e0:;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002b50c8, 92)
extern "C" u32 __h18_lift_002b50c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b50c8");
extern "C" u32 __h18_lift_002b50c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x6u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x184u));
    r4 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0xau;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = r4;
    r0 = r5;
    _cfg_wr8((r4 + 0x15u), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r0;
    r2 = _cfg_rd32((r0 + 0x170u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r0 + 0x16cu), r1); }
    if (!Z) { _cfg_wr32(r2, r1); }
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x170u), r1);
    _cfg_wr32(r1, r2);
    r0 = _cfg_rd32((r0 + 0x174u));
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002bb1bc, 92)
extern "C" u32 __h18_lift_002bb1bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb1bc");
extern "C" u32 __h18_lift_002bb1bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x472340u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002bb1fc; }
    r0 = 0x472344u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bb1fc; }
    r0 = 0x4e9fd8u;
    r0 = __h18_call_00140854(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x14db94u;
    r0 = r0;
    r0 = 0x472344u;
    r0 = r0;
L_002bb1fc:;
    r0 = 0x4e9fd8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

extern "C" u32 __h18_call_002aed40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aed40"); // 0x002aed40
// DECOMP_FUNC(0x002329e8, 96)
extern "C" u32 __h18_lift_002329e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002329e8");
extern "C" u32 __h18_lift_002329e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    r5 = r0;
    r6 = r1;
    if (Z) { goto L_00232a40; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00232a30; }
    r4 = r2;
    r0 = 0x3u;
    r0 = __h18_call_002aed40(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = ((r4) & 0xFFFFu);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x44u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0xffff8140u; }
    r2 = r4;
L_00232a30:;
    r0 = (r5) + ((r6 << 1u));
    r1 = (r2 >> 8u);
    _cfg_wr8((r0 + 0xb1u), r2);
    _cfg_wr8((r0 + 0xb0u), r1);
L_00232a40:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
;

// DECOMP_FUNC(0x002334d8, 96)
extern "C" u32 __h18_lift_002334d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002334d8");
extern "C" u32 __h18_lift_002334d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = ((r1 << 3u)) - (r1);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    r3 = (r0) + ((r0 << 2u));
    r0 = 0x0u;
    r3 = (r2) + ((r3 << 2u));
    if (!C) { switch (r1) { case 0u: goto L_00233518; case 1u: goto L_00233530; case 2u: goto L_00233530; case 3u: goto L_00233530; case 4u: goto L_00233524; case 5u: goto L_00233530; case 6u: goto L_00233518; case 7u: goto L_00233530; default: break; } }
    return r0;
L_00233518:;
    r0 = (r3) + (0x20u);
    r1 = 0x0u;
    return __h18_call_002b9220(r0, r1, r2, r3);
L_00233524:;
    r0 = (r2) + (0x250u);
    r1 = 0x1u;
    return __h18_call_002b9220(r0, r1, r2, r3);
L_00233530:;
    r0 = (r3) + (0x20u);
    return __h18_call_002bf9f0(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0023554c, 96)
extern "C" u32 __h18_lift_0023554c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023554c");
extern "C" u32 __h18_lift_0023554c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002355a4; }
    r0 = _cfg_rd8((r4 + 0x5fu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00235584; }
    _cfg_wr8((r4 + 0x8u), r5);
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b90c0(r0, r1, r2, r3);
L_00235584:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002355a4; }
    r1 = _cfg_rd8((r4 + 0x9u));
    r0 = r4;
    r0 = __h18_call_002b8d24(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr8((r4 + 0x8u), r0);
    _cfg_wr8((r4 + 0x35u), r5);
L_002355a4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00252574, 96)
extern "C" u32 __h18_lift_00252574(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00252574");
extern "C" u32 __h18_lift_00252574(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43da90u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r5 + 0xe3au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (!Z && (N == V)) { r6 = (~(0x0u)); }
    if (Z) { goto L_002525cc; }
    if (Z || (N != V)) { goto L_002525bc; }
L_00252598:;
    /* nop */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = (r5) + ((r4 << 1u));
    r0 = (r0) + (0xd00u);
    r4 = (r4) + (0x1u);
    _cfg_wr16((r0 + 0xf0u), r6);
    r0 = _cfg_rd8((r5 + 0xe3au));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00252598; }
L_002525bc:;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0xe3au), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_001ed530(r0, r1, r2, r3);
L_002525cc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002572dc, 96)
extern "C" u32 __h18_lift_002572dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002572dc");
extern "C" u32 __h18_lift_002572dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00257300; }
    r0 = __h18_call_0020730c(r0, r1, r2, r3);
    goto L_00257324;
L_00257300:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_00253f64(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00257324; }
    r0 = __h18_call_00253f24(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_00257324:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c0a6c(r0, r1, r2, r3); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0027d684, 96)
extern "C" u32 __h18_lift_0027d684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027d684");
extern "C" u32 __h18_lift_0027d684(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00248ffc(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027d6e0; }
    r4 = r0;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = r0;
    if (N != V) { goto L_0027d6d4; }
    r0 = _cfg_asr32(r4, 31u);
    r3 = 0x1u;
    r2 = (r4) + ((r0 >> 27u));
    r0 = _cfg_asr32(r2, 5u);
    r2 = (r2) & ~(0x1fu);
    r0 = (r1) + ((r0 << 2u));
    r2 = (r4) - (r2);
    r1 = _cfg_rd32((r0 + 0x7d4u));
    r1 = (r1) | (((r2 >= 32u) ? 0u : (r3 << (r2 & 31u))));
    _cfg_wr32((r0 + 0x7d4u), r1);
L_0027d6d4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00248fa4(r0, r1, r2, r3);
L_0027d6e0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00289810, 96)
extern "C" u32 __h18_lift_00289810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289810");
extern "C" u32 __h18_lift_00289810(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00289830; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_00289830:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00289844; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
L_00289844:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00289858; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_00289858:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028986c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00291a5c(r0, r1, r2, r3);
L_0028986c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002aed6c, 96)
extern "C" u32 __h18_lift_002aed6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002aed6c");
extern "C" u32 __h18_lift_002aed6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = r2;
    r8 = _cfg_rd32((sp + 0x18u));
    r6 = r3;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r4 = 0x1u; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    r7 = r0;
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_002aedbc; }
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = r4;
    r0 = __h18_call_002aef6c(r0, r1, r2, r3);
    r1 = (r5) + ((r5 << 1u));
    r0 = (r0) + ((r1 << 1u));
    r0 = (r0) + ((r6 << 1u));
    r1 = _cfg_rd16((r0 - 0x6u));
L_002aedbc:;
    r2 = r8;
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r0;
    return __h18_call_002aedcc(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x002b668c, 96)
extern "C" u32 __h18_lift_002b668c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b668c");
extern "C" u32 __h18_lift_002b668c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r4 = r1;
    r0 = __h18_call_002b7488(r0, r1, r2, r3);
    r1 = 0x12a42u;
    r3 = 0x804f02c0u;
    r2 = r0;
    r1 = _cfg_rd8((r5 + r1));
    r1 = (r1) | (0x80000000u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    r0 = _b + 8u;
    }
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = _cfg_rd32(r4);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = r0;
    r0 = r2;
    return __h18_call_002af624(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0020dbd0, 100)
extern "C" u32 __h18_lift_0020dbd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020dbd0");
extern "C" u32 __h18_lift_0020dbd0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x447e88u;
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x194u));
    r0 = __h18_call_00335378(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x164u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x174u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x178u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x17cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020dc2c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00152af8(r0, r1, r2, r3);
L_0020dc2c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00218fe8, 100)
extern "C" u32 __h18_lift_00218fe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00218fe8");
extern "C" u32 __h18_lift_00218fe8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r5 = r1;
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x63u; }
    if (!Z) { goto L_00219014; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00250614(r0, r1, r2, r3);
    r6 = r0;
L_00219014:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r5); }
    if (!Z) { r0 = 0x63u; }
    if (Z) { r0 = __h18_call_00250614(r0, r1, r2, r3); }
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00219048; }
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0025779c(r0, r1, r2, r3);
L_00219048:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00297284, 100)
extern "C" u32 __h18_lift_00297284(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297284");
extern "C" u32 __h18_lift_00297284(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x208u));
    r5 = 0x0u;
    r2 = (r4) + (0x4u);
    r1 = r5;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002972b8; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r5);
L_002972b8:;
    _cfg_wr32(r4, r5);
    _cfg_wr32((r4 + 0xcu), r5);
    r4 = (r4 + 0xcu);
    r0 = 0x32u;
    _cfg_wr32((r4 + 0x22cu), r0);
    r0 = 0x4u;
    r0 = __h18_call_0026b7ec(r0, r1, r2, r3);
    r0 = 0x4u;
    /* nop/hint */
    r0 = __h18_call_002594cc(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x0u;
    r0 = r0;
    return __h18_call_002972e8(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x002a2d50, 100)
extern "C" u32 __h18_lift_002a2d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a2d50");
extern "C" u32 __h18_lift_002a2d50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x34u);
    r6 = r1;
    r7 = r2;
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = (r5) + (r6);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr8((r0 + 0x30u), r7);
    if (Z) { goto L_002a2d98; }
L_002a2d7c:;
    r2 = 0x1u;
L_002a2d80:;
    r0 = 0x4e6f64u;
    r1 = r6;
    r0 = __h18_call_002a8608(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_002a2d98:;
    r0 = (r5) + ((r6 << 2u));
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    if (!Z) { goto L_002a2d7c; }
    goto L_002a2d80;
    return r0;
};

// DECOMP_FUNC(0x0024c7c0, 104)
extern "C" u32 __h18_lift_0024c7c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024c7c0");
extern "C" u32 __h18_lift_0024c7c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x23u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (!C) { switch (r1) { case 3u: goto L_0024c7d8; default: break; } }
L_0024c7d8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00256464, 104)
extern "C" u32 __h18_lift_00256464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00256464");
extern "C" u32 __h18_lift_00256464(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[17] = s[0];
    s[18] = s[1];
    s[16] = 0x0u;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r3 = r0;
    r0 = 0x464a70u;
    s[3] = 0x3f800000u;
    s[6] = s[16];
    s[5] = s[16];
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x10u));
    s[4] = s[16];
    s[2] = s[16];
    s[1] = s[18];
    s[0] = s[17];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[7] = s[3];
    r2 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002b2d6c(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0025bffc, 104)
extern "C" u32 __h18_lift_0025bffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025bffc");
extern "C" u32 __h18_lift_0025bffc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = 0x447e88u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[17] = s[1];
    r0 = _cfg_rd32(r0);
    s[1] = _cfg_rd32((r0 + 0x4cu));
    s[16] = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0) + (0x20u);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[1] = 0x3c8efa35u;
    { u32 _b = r0;
    s[19] = _cfg_rd32(_b + 0u);
    s[20] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[18] = s[0];
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[17])));
    s[0] = s[18];
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[2] = s[20];
    s[1] = s[19];
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[17])));
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_001f9008(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002a2414, 104)
extern "C" u32 __h18_lift_002a2414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a2414");
extern "C" u32 __h18_lift_002a2414(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x473530u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002a2464; }
    r0 = 0x473530u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a2464; }
    r0 = 0x4ead74u;
    r2 = 0x0u;
    r1 = (r0) + (0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x8u), r1);
    r2 = 0x100000u;
    r1 = 0x15c724u;
    r0 = r0;
    r0 = 0x473530u;
    r0 = r0;
L_002a2464:;
    r0 = 0x4ead74u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002b73a4, 104)
extern "C" u32 __h18_lift_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4");
extern "C" u32 __h18_lift_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    r0 = 0x47800000u;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { s[1] = 0x47800000u; }
    if (N != V) { goto L_002b73cc; }
L_002b73bc:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_002b73bc; }
L_002b73cc:;
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = 0x407fc0u;
    r0 = s[1];
    r0 = ((r0) & 0xFFFFu);
    s[1] = r0;
    r0 = (r0) & (0xffu);
    r0 = (r1) + ((r0 << 4u));
    s[2] = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x0021e354, 108)
extern "C" u32 __h18_lift_0021e354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0021e354");
extern "C" u32 __h18_lift_0021e354(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x447e58u;
    r0 = 0x0u;
    r3 = 0x1u;
    r12 = r0;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_0021e368:;
    r4 = _cfg_rd32(r2);
    r1 = ((r0 << 3u)) - (r0);
    r1 = (r4) + ((r1 << 3u));
    r4 = _cfg_rd8((r1 + 0xcu));
    r1 = (r1 + 0xcu);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e390; }
    r4 = _cfg_rd16((r1 + 0x6u));
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r1 + 0x2u), r12); }
    if (Z) { goto L_0021e3a4; }
L_0021e390:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (N != V) { goto L_0021e368; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_0021e3a4:;
    _cfg_wr8((r1 + 0x2u), r3);
    r1 = _cfg_rd32(r2);
    _cfg_wr32((r1 + 0xe10u), r0);
    _cfg_wr8((r1 + 0xe3cu), r3);
    _cfg_wr8((r1 + 0xe0cu), r3);
    goto L_0021e390;
    return r0;
};

// DECOMP_FUNC(0x00221ebc, 108)
extern "C" u32 __h18_lift_00221ebc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00221ebc");
extern "C" u32 __h18_lift_00221ebc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00221f0c; }
    s[0] = r4;
    s[2] = 0xbf800000u;
    s[1] = 0x3f800000u;
    _cfg_wr32((r0 + 0x24u), s[1]);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x28u), s[1]);
L_00221f04:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00221f0c:;
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[0]);
    goto L_00221f04;
    return r0;
};

// DECOMP_FUNC(0x0022cb1c, 108)
extern "C" u32 __h18_lift_0022cb1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022cb1c");
extern "C" u32 __h18_lift_0022cb1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022cb60; }
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x5a4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x46u; }
    if (!Z) { r0 = 0x2eu; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x2u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_0022cb5c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0022cb60:;
    /* nop */
    r0 = __h18_call_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0022cb5c; }
    r2 = 0x1u;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = r2;
    r0 = r0;
    return r0;
};

// DECOMP_FUNC(0x00246554, 108)
extern "C" u32 __h18_lift_00246554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00246554");
extern "C" u32 __h18_lift_00246554(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) - (0x3u);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    r0 = 0x0u;
    if (!C) { switch (r1) { case 0u: goto L_002465b8; case 1u: goto L_00246564; case 2u: goto L_00246588; case 3u: goto L_00246590; case 4u: goto L_00246598; case 5u: goto L_002465a0; case 6u: goto L_002465a8; case 7u: goto L_002465b0; default: break; } }
L_00246564:;
    return r0;
L_00246588:;
    r0 = 0xbu;
    return r0;
L_00246590:;
    r0 = 0xcu;
    return r0;
L_00246598:;
    r0 = 0xdu;
    return r0;
L_002465a0:;
    r0 = 0xeu;
    return r0;
L_002465a8:;
    r0 = 0xfu;
    return r0;
L_002465b0:;
    r0 = 0x10u;
    return r0;
L_002465b8:;
    r0 = 0x9u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0024689c, 108)
extern "C" u32 __h18_lift_0024689c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024689c");
extern "C" u32 __h18_lift_0024689c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r7 = r0;
L_002468a8:;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r7) + ((r0 << 2u));
    r6 = (r0) + (0x2800u);
    r6 = (r6) + (0x3c4u);
    r5 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x56u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x45u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((r5 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x52u, N, Z, C, V); }
    if (!Z) { goto L_002468f4; }
    r0 = (r6) + (0x8u);
    r0 = __h18_call_0024a80c(r0, r1, r2, r3);
    r1 = r5;
    _cfg_wr8(r6, r0);
    r0 = __h18_call_00249fac(r0, r1, r2, r3);
    _cfg_wr8(r6, r0);
L_002468f4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_002468a8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r0;
    return __h18_call_00246908(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x00262a54, 108)
extern "C" s32 script_vm_func_00262a54(char* dst, const u16* src, u32 n) {
    u32* state = reinterpret_cast<u32* (*)(u32, u32)>(0x002c68e3u)(0u, 3u); // Thumb bl #0x2c68e2
    using WcrtombFn = s32 (*)(char*, u32, u32*);
    using MemcpyFn = void (*)(void*, const void*, u32);
    char mb[8];
    u32 count = 0u;
    for (;;) {
        u32 saved0 = 0u, saved1 = 0u;
        if (state != nullptr) {
            saved0 = state[0];
            saved1 = state[1];
        }
        s32 len = reinterpret_cast<WcrtombFn>(0x001009a3u)(mb, *src, state); // Thumb bl #0x1009a2
        if (len == -1) {
            return -1;
        }
        if (dst != nullptr) {
            if (count + static_cast<u32>(len) > n) {
                if (state != nullptr) {
                    state[0] = saved0;
                    state[1] = saved1;
                }
                return static_cast<s32>(count);
            }
            reinterpret_cast<MemcpyFn>(0x002c5ff4u)(dst + count, mb, static_cast<u32>(len)); // ARM blx #0x2c5ff4
        }
        count += static_cast<u32>(len);
        if (*src == 0u) {
            return static_cast<s32>(count - 1u);
        }
        ++src;
    }
}

// DECOMP_FUNC(0x0026a800, 108)
extern "C" u32 __h18_lift_0026a800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a800");
extern "C" u32 __h18_lift_0026a800(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43da90u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r2 = 0x0u;
    r1 = 0x3u;
    r5 = _cfg_rd32(r0);
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r4 = 0x0u;
L_0026a824:;
    r2 = 0x0u;
    r0 = ((r4 << 3u)) - (r4);
    r1 = 0x3u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0026a824; }
    r0 = (r5) + (0x800u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r0) + (0x78u);
    return __h18_call_002bdac0(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0026f018, 108)
extern "C" u32 __h18_lift_0026f018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f018");
extern "C" u32 __h18_lift_0026f018(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = _cfg_rd32((r0 + 0x24u));
    s[0] = 0x3c449ba6u;
    s[1] = 0x43af0000u;
    _cfg_wr32((r0 + 0x18u), s[0]);
    s[2] = 0x3f99999au;
    s[3] = 0x40a9999au;
    s[4] = 0x3f000000u;
    _cfg_wr32((r0 + 0x10u), s[1]);
    r1 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x28u), r1);
    if (Z) { goto L_0026f064; }
    _cfg_wr32((r0 + 0x24u), r1);
    s[0] = 0x0u;
    r0 = _cfg_rd32((r0 + 0x1cu));
    s[1] = s[0];
    r0 = __h18_call_0020fe84(r0, r1, r2, r3);
L_0026f064:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002d91a0(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0028d908, 108)
extern "C" u32 __h18_lift_0028d908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028d908");
extern "C" u32 __h18_lift_0028d908(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x8u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r5);
    if (Z) { goto L_0028d930; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_0028d930:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028d944; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
L_0028d944:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028d958; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_0028d958:;
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    /* nop/hint */
    r0 = r0;
    return __h18_call_0028d974(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x00297178, 108)
extern "C" u32 __h18_lift_00297178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297178");
extern "C" u32 __h18_lift_00297178(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r6);
    r5 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    r4 = r0;
    _cfg_wr8((r0 + 0x1u), r1);
    if (Z) { goto L_002971b0; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V); }
    if (!Z) { goto L_002971ac; }
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x658u), r6);
L_002971ac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002971b0:;
    /* nop */
    r0 = __h18_call_0023282c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V); }
    if (Z) { goto L_002971d4; }
    r0 = 0x940u;
    r0 = _cfg_rd16((r0 + r4));
    r0 = (r0) & (0xffu);
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_002971d4:;
    r0 = _cfg_rd32((r4 + 0x654u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x0u;
    r0 = r0;
    return r0;
};

// DECOMP_FUNC(0x00211b94, 112)
extern "C" u32 __h18_lift_00211b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00211b94");
extern "C" u32 __h18_lift_00211b94(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (!Z) { r6 = 0x0u; }
    r4 = 0x0u;
    if (!Z) { _cfg_wr32((r5 + 0x24u), r6); }
    if (Z) { goto L_00211bfc; }
L_00211bac:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x264u));
    r0 = __h18_call_002916b8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    if (N != V) { goto L_00211bac; }
    r0 = _cfg_rd32((r5 + 0x254u));
    _cfg_wr32((r5 + 0x24u), r6);
    _cfg_wr32((r5 + 0x28u), r6);
    s[0] = 0x0u;
    _cfg_wr32((r5 + 0x2cu), r6);
    _cfg_wr32((r5 + 0x30u), r6);
    _cfg_wr32((r5 + 0x48u), s[0]);
    _cfg_wr32((r5 + 0x4cu), s[0]);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x50u), s[0]);
    if (!Z) { _cfg_wr32(r0, r6); }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00291950(r0, r1, r2, r3);
L_00211bfc:;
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
};

// DECOMP_FUNC(0x0026533c, 112)
extern "C" u32 __h18_lift_0026533c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026533c");
extern "C" u32 __h18_lift_0026533c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x49f91cu;
    r5 = 0x447060u;
    r0 = _cfg_rd8((r0 + 0x348u));
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00265374; }
    r0 = _cfg_rd8((r4 + 0xbu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026536c; }
    r0 = __h18_call_002fb7a0(r0, r1, r2, r3);
    goto L_00265374;
L_0026536c:;
    r0 = r4;
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
L_00265374:;
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (Z) { goto L_002653a0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002653ac(r0, r1, r2, r3);
L_002653a0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0027368c, 112)
extern "C" u32 __h18_lift_0027368c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027368c");
extern "C" u32 __h18_lift_0027368c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = 0xbu;
    _cfg_wr8((r4 + 0x8u), r1);
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r5);
    if (Z) { goto L_002736bc; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_002736bc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002736d0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
L_002736d0:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002736e4; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_002736e4:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002736f8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0028d974(r0, r1, r2, r3);
L_002736f8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00291964, 112)
extern "C" u32 __h18_lift_00291964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00291964");
extern "C" u32 __h18_lift_00291964(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r4 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[18] = s[0]; s[19] = s[1];
    s[17] = s[2];
    s[16] = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r3 = r0;
    r0 = 0x464a70u;
    s[7] = s[17];
    s[6] = s[16];
    s[5] = s[16];
    r1 = _cfg_rd32((r0 + 0x8u));
    s[4] = s[16];
    s[2] = s[16];
    s[1] = s[19];
    s[0] = s[18];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[3] = 0x3f800000u;
    return __h18_call_002b2d6c(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002bb2f0, 112)
extern "C" u32 __h18_lift_002bb2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb2f0");
extern "C" u32 __h18_lift_002bb2f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x47233cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002bb348; }
    r0 = 0x47233cu;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bb348; }
    r0 = 0x4e9e28u;
    r2 = 0x0u;
    r1 = 0x1409b4u;
    r3 = (r0) + (0x8u);
    _cfg_wr32(r0, r2);
    { u32 _a = (r0 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr8((r0 + 0x10u), r2);
    _cfg_wr32((r0 + 0x14u), r2);
    r2 = 0x100000u;
    r0 = r0;
    r0 = 0x47233cu;
    r0 = r0;
L_002bb348:;
    r0 = 0x4e9e28u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002bb648, 112)
extern "C" u32 __h18_lift_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648");
extern "C" u32 __h18_lift_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4656b0u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0a0cff8u; }
    if (Z) { goto L_002bb670; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r1 = 0x40b590u;
    r1 = _cfg_rd32(r1);
    _cfg_wr32(r4, r1);
L_002bb670:;
    r1 = 0x2bb678u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = 0x465668u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bb6a4; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x14" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x14u, r0, r1, r2, r3);
#endif

    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (Z) { goto L_002bb6a4; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c5468(r0, r1, r2, r3);
L_002bb6a4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00212320, 116)
extern "C" u32 __h18_lift_00212320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00212320");
extern "C" u32 __h18_lift_00212320(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = 0x44d1b0u;
    sp = (sp) - (0x84u);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00212364; }
    r2 = _cfg_rd16((r0 + 0x8u));
    r1 = (0x212348u) + (0x2cu);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    s[0] = 0x41000000u;
    r1 = sp;
    s[2] = 0x3f800000u;
    s[1] = s[0];
    r0 = (~(0x0u));
    r0 = __h18_call_00291964(r0, r1, r2, r3);
L_00212364:;
    sp = (sp) + (0x84u);
    r0 = 0x0u;
    sp += 4u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00222034, 116)
extern "C" u32 __h18_lift_00222034(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00222034");
extern "C" u32 __h18_lift_00222034(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222084; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022208c; }
    s[0] = r4;
    s[2] = 0xbf800000u;
    s[1] = 0x3f800000u;
    _cfg_wr32((r0 + 0xcu), s[1]);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x10u), s[1]);
L_00222084:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0022208c:;
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    goto L_00222084;
    return r0;
};

// DECOMP_FUNC(0x0024af28, 116)
extern "C" u32 __h18_lift_0024af28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024af28");
extern "C" u32 __h18_lift_0024af28(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x2u;
    r0 = 0x2du;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r6) + ((r4 << 4u)); }
    if (!C) { goto L_0024af94; }
    r6 = 0x433158u;
    r2 = 0x2u;
    r1 = 0x25u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_0024af94; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_003879a0(r0, r1, r2, r3);
L_0024af94:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0024f734, 116)
extern "C" u32 __h18_lift_0024f734(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024f734");
extern "C" u32 __h18_lift_0024f734(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r0 = 0x29u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r6) + ((r4 << 3u)); }
    if (!C) { goto L_0024f7a0; }
    r6 = 0x433158u;
    r2 = 0x0u;
    r1 = 0x23u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_0024f7a0; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_003878d0(r0, r1, r2, r3);
L_0024f7a0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00254470, 116)
extern "C" u32 __h18_lift_00254470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00254470");
extern "C" u32 __h18_lift_00254470(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = r1;
    r1 = 0x447a28u;
    r12 = _cfg_rd32((r1 + 0x4u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = 0x4a1264u; }
    if (Z || (N != V)) { goto L_002544d4; }
L_00254490:;
    r5 = ((r1 << 4u)) - (r1);
    r5 = (r5) + ((r1 << 5u));
    r5 = (r3) + ((r5 << 3u));
    r5 = _cfg_rd32((r5 + 0x12cu));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_002544c8; }
    r0 = ((r1 << 4u)) - (r1);
    r0 = (r0) + ((r1 << 5u));
    r1 = r2;
    r0 = (r3) + ((r0 << 3u));
    _cfg_wr32((r0 + 0x134u), r4);
    r0 = (r0 + 0x134u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) + (0x4u);
    return __h18_call_002bf86c(r0, r1, r2, r3);
L_002544c8:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00254490; }
L_002544d4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0025c07c, 116)
extern "C" u32 __h18_lift_0025c07c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c07c");
extern "C" u32 __h18_lift_0025c07c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r0 = 0x2du;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r6) + ((r4 << 5u)); }
    if (!C) { goto L_0025c0e8; }
    r6 = 0x433158u;
    r2 = 0x0u;
    r1 = 0x25u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_0025c0e8; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00389584(r0, r1, r2, r3);
L_0025c0e8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00299974, 116)
extern "C" u32 __h18_lift_00299974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00299974");
extern "C" u32 __h18_lift_00299974(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44e140u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x1e00u);
    r1 = (r1) + (0x67u);
    r1 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V); }
    if (!Z) { goto L_002999d0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002999ac; }
    r0 = __h18_call_00295010(r0, r1, r2, r3);
L_002999a4:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002a0de8(r0, r1, r2, r3);
L_002999ac:;
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    s[2] = 0x40900000u;
    s[1] = 0x40c9999au;
    if (Z) { s[0] = 0x42fa0000u; }
    if (!Z) { s[0] = 0x42c80000u; }
    r0 = __h18_call_00282f00(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002999a4;
L_002999d0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002a69b0, 116)
extern "C" u32 __h18_lift_002a69b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a69b0");
extern "C" u32 __h18_lift_002a69b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = 0x0u;
    r4 = 0x4c6290u;
    r5 = _cfg_rd32((r4 + 0x9cu));
    r3 = _cfg_rd32((r5 + 0x20u));
    r6 = _cfg_rd32((r5 + 0x18u));
    r3 = ((r3 << 3u)) - (r3);
    r3 = (r6) + ((r3 << 2u));
    _cfg_wr8(r3, r12);
    r3 = (r3 + 0x4u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = __h18_call_0013af78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x20u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0xa0u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_002a6a18; }
    r0 = _cfg_rd8((r4 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a6a18; }
    r0 = _cfg_rd8((r4 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002a6a18; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x11u), r0);
    r0 = __h18_call_002ba5f8(r0, r1, r2, r3);
L_002a6a18:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0013af88(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002aa418, 116)
extern "C" u32 __h18_lift_002aa418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aa418");
extern "C" u32 __h18_lift_002aa418(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    u32 s[32] = {};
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
    r6 = r2;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    s[16] = s[0]; s[17] = s[1];
    s[18] = s[2]; s[19] = s[3];
    s[20] = s[4]; s[21] = s[5];
    s[22] = s[6]; s[23] = s[7];
    s[24] = s[8];
    r7 = r3;
    r0 = __h18_call_002b8524(r0, r1, r2, r3);
    s[8] = s[24];
    s[7] = s[23];
    s[6] = s[22];
    s[5] = s[21];
    s[4] = s[20];
    s[3] = s[19];
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r3 = r7;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_002b8104(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b80d4(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002034dc, 120)
extern "C" u32 __h18_lift_002034dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002034dc");
extern "C" u32 __h18_lift_002034dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x0u;
    r6 = 0x43dd50u;
    r1 = 0x97eu;
    r2 = r5;
    r4 = _cfg_rd32(r6);
    _cfg_wr16((r1 + r4), r0);
    r1 = 0x1u;
    r0 = (r4) + (0x34u);
    _cfg_wr32((r4 + 0x5e8u), r5);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x2f0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = (r4) + (0x37cu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x11u;
    r2 = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    r0 = _b + 8u;
    }
    _cfg_wr32((r0 + 0x8u), r5);
    r0 = 0x1au;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x100025du;
    return __h18_call_002bf9e8(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0020610c, 120)
extern "C" u32 __h18_lift_0020610c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0020610c");
extern "C" u32 __h18_lift_0020610c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r0 = (r0) + (0x1000u);
    r1 = r2;
    r0 = (r0) + (0x2b8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r0 = 0x5918u;
    r1 = 0x4u;
    _cfg_wr32((r0 + r4), r1);
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r5 = (r4) + (0x3000u);
    r0 = _cfg_rd32((r5 + 0x4cu));
    r0 = (r0) - (0x8u);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (C && !Z) { goto L_00206160; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002931f0(r0, r1, r2, r3);
L_00206160:;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x5cu));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00297e30(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00207f84, 120)
extern "C" u32 __h18_lift_00207f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00207f84");
extern "C" u32 __h18_lift_00207f84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0027dbfc(r0, r1, r2, r3);
    r2 = 0x49f91cu;
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    r1 = (r2) + (0x200u);
    if (!C) { switch (r0) { case 0u: goto L_00207fb4; case 1u: goto L_00207fd0; case 2u: goto L_00207fd0; case 3u: goto L_00207fb4; case 4u: goto L_00207fd0; default: break; } }
    goto L_00207ff0;
L_00207fb4:;
    r0 = _cfg_rd8((r1 + 0xf8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00207ff0; }
    r0 = _cfg_rd32((r2 + 0x2fcu));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_00207ff0; }
    goto L_00207fe8;
L_00207fd0:;
    r0 = _cfg_rd8((r1 + 0xf8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00207ff0; }
    r0 = _cfg_rd32((r2 + 0x31cu));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_00207ff0; }
L_00207fe8:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00207ff0:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0021e680, 120)
extern "C" u32 __h18_lift_0021e680(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0021e680");
extern "C" u32 __h18_lift_0021e680(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x4u;
    r0 = 0x2du;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 1u)); }
    if (!C) { r0 = (r6) + ((r0 << 2u)); }
    if (!C) { goto L_0021e6f0; }
    r6 = 0x433158u;
    r2 = 0x4u;
    r1 = 0x25u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_0021e6f0; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00385d94(r0, r1, r2, r3);
L_0021e6f0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0022b158, 120)
extern "C" u32 __h18_lift_0022b158(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b158");
extern "C" u32 __h18_lift_0022b158(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr8((r4 + 0x14u), r0);
    r5 = r1;
    r6 = r2;
    r0 = r4;
    r0 = __h18_call_00152de4(r0, r1, r2, r3);
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_003418f4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x15u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b1cc; }
    r1 = (r4) + (0x1400u);
    r1 = (r1) + (0x264u);
    r0 = (r4) + (0x1400u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = (r0) + (0x258u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = (r4) + (0x1400u);
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = (r2) + (0x258u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0028c8a8(r0, r1, r2, r3);
L_0022b1cc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00235a4c, 120)
extern "C" u32 __h18_lift_00235a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235a4c");
extern "C" u32 __h18_lift_00235a4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x7fu, N, Z, C, V);
    if (Z) { s[0] = 0x477fff00u; }
    if (Z) { goto L_00235aa8; }
    (void)_cfg_sub_f(r1, 0x7eu, N, Z, C, V);
    if (Z) { s[0] = 0x41c00000u; }
    if (Z) { goto L_00235aa8; }
    (void)_cfg_sub_f(r1, 0x32u, N, Z, C, V);
    s[0] = 0x3e4ccccdu;
    if (N == V) { goto L_00235a90; }
    r2 = 0x1u;
    r1 = (r2) + ((r1 << 1u));
    s[1] = r1;
    s[2] = 0x3c000000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    goto L_00235aa8;
L_00235a90:;
    r1 = (0x7eu) - (r1);
    s[1] = r1;
    s[2] = 0x42700000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
L_00235aa8:;
    _cfg_wr32((r0 + 0xcu), s[0]);
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00249f34, 120)
extern "C" u32 __h18_lift_00249f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Shake_func_00249f34");
extern "C" u32 __h18_lift_00249f34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r1 = 0x23u;
    r0 = (0x249f44u) + (0x34u);
    r0 = r0;
    r4 = 0x0u;
    r1 = 0x100u;
    r3 = 0x14u;
    r2 = r4;
    r0 = r1;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr32((r0 + 0x8u), r4);
    _cfg_wr32((r0 + 0xcu), r4);
    _cfg_wr32((r0 + 0x10u), r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0025687c, 120)
extern "C" u32 __h18_lift_0025687c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025687c");
extern "C" u32 __h18_lift_0025687c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x3u;
    r0 = 0x29u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = ((r4 << 3u)) - (r4); }
    if (!C) { r0 = (r6) + ((r0 << 2u)); }
    if (!C) { goto L_002568ec; }
    r6 = 0x433158u;
    r2 = 0x3u;
    r1 = 0x23u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_002568ec; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00389b58(r0, r1, r2, r3);
L_002568ec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0025b8a8, 120)
extern "C" u32 __h18_lift_0025b8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b8a8");
extern "C" u32 __h18_lift_0025b8a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r0 = 0x30u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 2u)); }
    if (!C) { r0 = (r6) + ((r0 << 3u)); }
    if (!C) { goto L_0025b918; }
    r6 = 0x433158u;
    r2 = 0x0u;
    r1 = 0x27u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_0025b918; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_003880c4(r0, r1, r2, r3);
L_0025b918:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002672f8, 120)
extern "C" u32 __h18_lift_002672f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002672f8");
extern "C" u32 __h18_lift_002672f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r0 = 0x32u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = ((r4 << 4u)) - (r4); }
    if (!C) { r0 = (r6) + ((r0 << 2u)); }
    if (!C) { goto L_00267368; }
    r6 = 0x433158u;
    r2 = 0x1u;
    r1 = 0x28u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_00267368; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00389d04(r0, r1, r2, r3);
L_00267368:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00267370, 120)
extern "C" u32 __h18_lift_00267370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00267370");
extern "C" u32 __h18_lift_00267370(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r0 = 0x32u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 3u)); }
    if (!C) { r0 = (r6) + ((r0 << 2u)); }
    if (!C) { goto L_002673e0; }
    r6 = 0x433158u;
    r2 = 0x0u;
    r1 = 0x28u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_002673e0; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00387ff0(r0, r1, r2, r3);
L_002673e0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// End of Batch 39 C.
