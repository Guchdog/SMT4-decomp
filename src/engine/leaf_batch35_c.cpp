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

extern "C" u32 __h18_call_0013f020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013f020"); // 0x0013f020
extern "C" u32 __h18_call_0013eecc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013eecc"); // 0x0013eecc
extern "C" u32 __h18_call_0013f68c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013f68c"); // 0x0013f68c
extern "C" u32 __h18_call_0013f3e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013f3e0"); // 0x0013f3e0


extern "C" u32 __h18_call_00239fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239fac"); // 0x00239fac
extern "C" u32 __h18_call_0023a068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a068"); // 0x0023a068
extern "C" u32 __h18_call_0023a11c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a11c"); // 0x0023a11c
extern "C" u32 __h18_call_0023a270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a270"); // 0x0023a270
extern "C" u32 __h18_call_002a3438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3438"); // 0x002a3438
extern "C" u32 __h18_call_002a826c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a826c"); // 0x002a826c
extern "C" u32 __h18_call_002a83d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a83d0"); // 0x002a83d0
extern "C" u32 __h18_call_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84"); // 0x002b5f84
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c0f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0f28"); // 0x002c0f28
extern "C" u32 __h18_call_002c57a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c57a4"); // 0x002c57a4
extern "C" u32 __h18_call_002c57b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c57b4"); // 0x002c57b4
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_0035771c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035771c"); // 0x0035771c
extern "C" u32 __h18_call_0036154c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036154c"); // 0x0036154c
extern "C" u32 __h18_call_00361ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00361ac8"); // 0x00361ac8


extern "C" u32 __h18_call_0011c754(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011c754"); // 0x0011c754
extern "C" u32 __h18_call_0011cde8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011cde8"); // 0x0011cde8
extern "C" u32 __h18_call_001376c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001376c4"); // 0x001376c4
extern "C" u32 __h18_call_00139014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139014"); // 0x00139014
extern "C" u32 __h18_call_00147758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147758"); // 0x00147758
extern "C" u32 __h18_call_00147c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147c98"); // 0x00147c98
extern "C" u32 __h18_call_00147ce8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147ce8"); // 0x00147ce8
extern "C" u32 __h18_call_00220888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00220888"); // 0x00220888
extern "C" u32 __h18_call_0023a3dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023a3dc"); // 0x0023a3dc
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002acd38"); // 0x002acd38
extern "C" u32 __h18_call_002ad4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad4f0"); // 0x002ad4f0
extern "C" u32 __h18_call_002b3ca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b3ca0"); // 0x002b3ca0
extern "C" u32 __h18_call_002b5a04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002b5a04"); // 0x002b5a04
extern "C" u32 __h18_call_002bbb04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bbb04"); // 0x002bbb04
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bce50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bce50"); // 0x002bce50
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c153c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c153c"); // 0x002c153c
extern "C" u32 __h18_call_002c1570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c1570"); // 0x002c1570
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c541c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c541c"); // 0x002c541c
extern "C" u32 __h18_call_002c5450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5450"); // 0x002c5450
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_0035200c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035200c"); // 0x0035200c
extern "C" u32 __h18_call_00352064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00352064"); // 0x00352064
extern "C" u32 __h18_call_00352100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00352100"); // 0x00352100
extern "C" u32 __h18_call_00352218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00352218"); // 0x00352218
extern "C" u32 __h18_call_0035b000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b000"); // 0x0035b000
extern "C" u32 __h18_call_0039af30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039af30"); // 0x0039af30
extern "C" u32 __h18_call_0039b58c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039b58c"); // 0x0039b58c
extern "C" u32 __h18_call_0039c944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039c944"); // 0x0039c944


extern "C" u32 __h18_call_002a7fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7fc4"); // 0x002a7fc4
extern "C" u32 __h18_call_002c31e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31e8"); // 0x002c31e8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290


extern "C" u32 __h18_call_00231d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231d60"); // 0x00231d60
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8


extern "C" u32 __h18_call_0023cfec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023cfec"); // 0x0023cfec
extern "C" u32 __h18_call_002b32e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b32e0"); // 0x002b32e0


extern "C" u32 __h18_call_0013f838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013f838"); // 0x0013f838
extern "C" u32 __h18_call_0013f960(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013f960"); // 0x0013f960
extern "C" u32 __h18_call_0014ac38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014ac38"); // 0x0014ac38
extern "C" u32 __h18_call_0014afc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014afc8"); // 0x0014afc8
extern "C" u32 __h18_call_001b1944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001b1944"); // 0x001b1944
extern "C" u32 __h18_call_001d374c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nameMain_Init"); // 0x001d374c
extern "C" u32 __h18_call_0024558c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024558c"); // 0x0024558c
extern "C" u32 __h18_call_00245630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00245630"); // 0x00245630
extern "C" u32 __h18_call_0024565c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024565c"); // 0x0024565c
extern "C" u32 __h18_call_00245678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00245678"); // 0x00245678
extern "C" u32 __h18_call_00249a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249a44"); // 0x00249a44
extern "C" u32 __h18_call_0024bd4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024bd4c"); // 0x0024bd4c
extern "C" u32 __h18_call_00250614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250614"); // 0x00250614
extern "C" u32 __h18_call_00254a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00254a64"); // 0x00254a64
extern "C" u32 __h18_call_00254ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254ac4"); // 0x00254ac4
extern "C" u32 __h18_call_0025779c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025779c"); // 0x0025779c
extern "C" u32 __h18_call_00259b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259b70"); // 0x00259b70
extern "C" u32 __h18_call_00259d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259d6c"); // 0x00259d6c
extern "C" u32 __h18_call_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628"); // 0x0027e628
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_002891c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002891c8"); // 0x002891c8
extern "C" u32 __h18_call_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028df3c"); // 0x0028df3c
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002a7fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7fc4"); // 0x002a7fc4
extern "C" u32 __h18_call_002a9414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a9414"); // 0x002a9414
extern "C" u32 __h18_call_002acc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002acc58"); // 0x002acc58
extern "C" u32 __h18_call_002ada98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ada98"); // 0x002ada98
extern "C" u32 __h18_call_002adb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adb14"); // 0x002adb14
extern "C" u32 __h18_call_002ade34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ade34"); // 0x002ade34
extern "C" u32 __h18_call_002ae464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae464"); // 0x002ae464
extern "C" u32 __h18_call_002b2530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2530"); // 0x002b2530
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bb8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb8e4"); // 0x002bb8e4
extern "C" u32 __h18_call_002bc570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdGxRenderSystem_func_002bc570"); // 0x002bc570
extern "C" u32 __h18_call_002bc744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc744"); // 0x002bc744
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bd688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd688"); // 0x002bd688
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_0033fa2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033fa2c"); // 0x0033fa2c



extern "C" u32 AsdEffectTexture_func_0028cabc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028cabc
extern "C" u32 AsdMemory_func_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c23f8
extern "C" u32 AsdSequence_func_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c59b8
extern "C" u32 BustupCutAnim_func_002fc260(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002fc260
extern "C" u32 ButtonHelp_Init(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028d974
extern "C" u32 CampCecEdit_func_002d678c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d678c
extern "C" u32 CampCecSetting_func_002f5bc0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f5bc0
extern "C" u32 CampCecView_func_002d7410(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d7410
extern "C" u32 Camp_Calc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028ab8c
extern "C" u32 CommonBg_func_00289b4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289b4c
extern "C" u32 SortMenu_Init(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029e63c
extern "C" u32 StatusDown_GetField2384(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028cd5c
extern "C" u32 StatusDown_IsInactiveOrState0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028cd78
extern "C" u32 StatusDown_OpenCategorySelect(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00311494
extern "C" u32 Status_Init(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028c2a8
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_00240660(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00240660
extern "C" u32 battle_func_00240744(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00240744
extern "C" u32 battle_func_00245330(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00245330
extern "C" u32 battle_func_00246ea4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00246ea4
extern "C" u32 battle_func_00246f90(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00246f90
extern "C" u32 battle_func_0024f1a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024f1a4
extern "C" u32 battle_func_00250800(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250800
extern "C" u32 battle_func_002553ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002553ec
extern "C" u32 battle_func_0026e88c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026e88c
extern "C" u32 battle_func_0027e1a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027e1a0
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e60
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_001ffadc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001ffadc
extern "C" u32 camp_func_002003f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002003f8
extern "C" u32 camp_func_00210f94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00210f94
extern "C" u32 camp_func_00211688(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00211688
extern "C" u32 camp_func_0024ec64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024ec64
extern "C" u32 camp_func_002544e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002544e4
extern "C" u32 camp_func_002597f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002597f4
extern "C" u32 camp_func_00259818(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259818
extern "C" u32 camp_func_002599bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002599bc
extern "C" u32 camp_func_002599f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002599f8
extern "C" u32 camp_func_00263194(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00263194
extern "C" u32 camp_func_0026bc28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026bc28
extern "C" u32 camp_func_0026f174(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026f174
extern "C" u32 camp_func_0026f474(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026f474
extern "C" u32 camp_func_0026fa70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026fa70
extern "C" u32 camp_func_0028a580(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028a580
extern "C" u32 camp_func_0028a5d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028a5d0
extern "C" u32 camp_func_0028ccb0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028ccb0
extern "C" u32 camp_func_0028cd04(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028cd04
extern "C" u32 camp_func_0029e3bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029e3bc
extern "C" u32 camp_func_0029e48c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029e48c
extern "C" u32 camp_func_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029ebdc
extern "C" u32 camp_func_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029ee4c
extern "C" u32 camp_func_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029f10c
extern "C" u32 camp_func_0029f260(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029f260
extern "C" u32 camp_func_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0f68
extern "C" u32 camp_func_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a89e4
extern "C" u32 camp_func_002aa2b0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aa2b0
extern "C" u32 camp_func_002b9220(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9220
extern "C" u32 camp_func_002b9364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9364
extern "C" u32 camp_func_002bd4a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd4a4
extern "C" u32 camp_func_002bf030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf030
extern "C" u32 camp_func_002c35d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c35d4
extern "C" u32 camp_func_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b44
extern "C" u32 camp_func_002ccb60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ccb60
extern "C" u32 camp_func_002d73f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d73f4
extern "C" u32 camp_func_002f5e68(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f5e68
extern "C" u32 camp_func_003c1470(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003c1470
extern "C" u32 effBehavior_func_00269404(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00269404
extern "C" u32 effGeometry_func_002691f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002691f0
extern "C" u32 effP2A_func_0025722c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025722c
extern "C" u32 effParticle_func_002e7c30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e7c30
extern "C" u32 effPolygonTexPivot_func_0031a9a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0031a9a8
extern "C" u32 effPolygonTrack_func_0024fab8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024fab8
extern "C" u32 engine_func_0015e0fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015e0fc
extern "C" u32 engine_func_001f7090(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001f7090
extern "C" u32 engine_func_002390e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002390e4
extern "C" u32 engine_func_00239734(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00239734
extern "C" u32 engine_func_00239bec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00239bec
extern "C" u32 engine_func_0023e48c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023e48c
extern "C" u32 engine_func_0023e500(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023e500
extern "C" u32 engine_func_0023eec0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023eec0
extern "C" u32 engine_func_00246b58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00246b58
extern "C" u32 engine_func_002487e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002487e4
extern "C" u32 engine_func_0024c5dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c5dc
extern "C" u32 engine_func_0024c5ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c5ec
extern "C" u32 engine_func_0024fd10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024fd10
extern "C" u32 engine_func_0025721c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025721c
extern "C" u32 engine_func_0025733c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025733c
extern "C" u32 engine_func_00269594(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00269594
extern "C" u32 engine_func_00269748(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00269748
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_0028ca7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028ca7c
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_0029e5c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029e5c8
extern "C" u32 engine_func_002a2d50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a2d50
extern "C" u32 engine_func_002ad8f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ad8f8
extern "C" u32 engine_func_002ae6b0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae6b0
extern "C" u32 engine_func_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b47cc
extern "C" u32 engine_func_002b4d78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4d78
extern "C" u32 engine_func_002b5124(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5124
extern "C" u32 engine_func_002b5148(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5148
extern "C" u32 engine_func_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b93f0
extern "C" u32 engine_func_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b96f0
extern "C" u32 engine_func_002bb0b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb0b4
extern "C" u32 engine_func_002bb218(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb218
extern "C" u32 engine_func_002bb8e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb8e4
extern "C" u32 engine_func_002bce48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bce48
extern "C" u32 engine_func_002bdbcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdbcc
extern "C" u32 engine_func_002bdc08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdc08
extern "C" u32 engine_func_002bf2cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf2cc
extern "C" u32 engine_func_002c0a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0a24
extern "C" u32 engine_func_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0bcc
extern "C" u32 engine_func_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1f28
extern "C" u32 engine_func_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c32f0
extern "C" u32 engine_func_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c34a4
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 engine_func_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b48
extern "C" u32 engine_func_002c3c18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3c18
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b84
extern "C" u32 engine_func_002c541c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c541c
extern "C" u32 engine_func_002c5468(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5468
extern "C" u32 engine_func_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c54f0
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 engine_func_002c586c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c586c
extern "C" u32 engine_func_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5ff4
extern "C" u32 engine_func_002f5b58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f5b58
extern "C" u32 engine_func_002f5dc0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f5dc0
extern "C" u32 engine_func_003106dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003106dc
extern "C" u32 engine_func_00326bcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00326bcc
extern "C" u32 engine_func_00326e04(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00326e04
extern "C" u32 engine_func_0032814c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0032814c
extern "C" u32 engine_func_0034e350(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0034e350
extern "C" u32 engine_func_0034fc14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0034fc14
extern "C" u32 engine_func_003518d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003518d0
extern "C" u32 engine_func_00357a3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00357a3c
extern "C" u32 engine_func_003e0a0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e0a0c
extern "C" u32 func_0010ffd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010ffd8
extern "C" u32 func_00110044(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00110044
extern "C" u32 func_00126dd4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126dd4
extern "C" u32 func_00126e28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126e28
extern "C" u32 func_001312cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001312cc
extern "C" u32 func_00132830(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00132830
extern "C" u32 func_0015d568(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015d568
extern "C" u32 func_0015d5b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015d5b4
extern "C" u32 func_0015e7f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015e7f8
extern "C" u32 func_0020194c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0020194c
extern "C" u32 func_00218aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00218aa0
extern "C" u32 func_00225dac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00225dac
extern "C" u32 func_0023cfec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023cfec
extern "C" u32 func_002406ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002406ac
extern "C" u32 func_00250960(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250960
extern "C" u32 func_002541d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002541d4
extern "C" u32 func_0025c508(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025c508
extern "C" u32 func_0028ef08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028ef08
extern "C" u32 func_002a1ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a1ac8
extern "C" u32 func_002a1b4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a1b4c
extern "C" u32 func_002ac408(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ac408
extern "C" u32 func_002bdaac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdaac
extern "C" u32 func_002c3714(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3714
extern "C" u32 func_00343c3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00343c3c
extern "C" u32 func_00343c64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00343c64
extern "C" u32 func_00343cac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00343cac
extern "C" u32 func_00343dd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00343dd8
extern "C" u32 func_0034f808(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0034f808
extern "C" u32 func_0034f8f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0034f8f8
extern "C" u32 func_0034f990(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0034f990
extern "C" u32 func_00359700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00359700
extern "C" u32 func_0035b084(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0035b084
extern "C" u32 func_0037b0c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037b0c0
extern "C" u32 func_003804c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003804c0
extern "C" u32 func_00389910(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00389910
extern "C" u32 func_00389fd0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00389fd0
extern "C" u32 func_003aea40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003aea40
extern "C" u32 func_003c0a90(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003c0a90
extern "C" u32 func_003c0cdc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003c0cdc
extern "C" u32 func_003f6d54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003f6d54
extern "C" u32 nn_sdk_func_002bce50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bce50
extern "C" u32 scrScriptProcess_func_002972f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002972f8
extern "C" u32 script_vm_func_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0019dfbc
extern "C" u32 script_vm_func_001b48c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001b48c0
extern "C" u32 script_vm_func_001fb434(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001fb434
extern "C" u32 script_vm_func_00247344(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00247344
extern "C" u32 script_vm_func_0025b968(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025b968
extern "C" u32 script_vm_func_0025b978(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025b978
extern "C" u32 script_vm_func_00275984(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00275984
extern "C" u32 script_vm_func_00275a8c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00275a8c
extern "C" u32 script_vm_func_00276c24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00276c24
extern "C" u32 script_vm_func_0027d81c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027d81c
extern "C" u32 script_vm_func_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027eb98
extern "C" u32 script_vm_func_00289924(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289924
extern "C" u32 script_vm_func_002899c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002899c4
extern "C" u32 script_vm_func_00289a18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289a18
extern "C" u32 script_vm_func_00289a28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289a28
extern "C" u32 script_vm_func_00289a38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289a38
extern "C" u32 script_vm_func_00289a48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289a48
extern "C" u32 script_vm_func_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289ae8
extern "C" u32 script_vm_func_0028df0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df0c
extern "C" u32 script_vm_func_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291a5c
extern "C" u32 script_vm_func_00291be8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291be8
extern "C" u32 script_vm_func_00292eb0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00292eb0
extern "C" u32 script_vm_func_002958bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002958bc
extern "C" u32 script_vm_func_00295cbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00295cbc
extern "C" u32 script_vm_func_002971e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002971e4
extern "C" u32 script_vm_func_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029ccf8
extern "C" u32 script_vm_func_002a755c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a755c
extern "C" u32 script_vm_func_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e78
extern "C" u32 script_vm_func_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8b78
extern "C" u32 script_vm_func_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2bd0
extern "C" u32 script_vm_func_002c6c00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c6c00
extern "C" u32 shop_func_002334d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002334d8
extern "C" u32 shop_func_00240ea4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00240ea4
extern "C" u32 shop_func_002ae650(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae650
extern "C" u32 ui_func_00227414(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00227414
extern "C" u32 ui_func_002392e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002392e0
extern "C" u32 ui_func_0023e4d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023e4d4
extern "C" u32 ui_func_0023f8f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023f8f8
extern "C" u32 ui_func_00250fc4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250fc4
extern "C" u32 ui_func_002544fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002544fc
extern "C" u32 ui_func_00254514(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00254514
extern "C" u32 ui_func_00254ac4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00254ac4
extern "C" u32 ui_func_00257390(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00257390
extern "C" u32 ui_func_00282b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282b94
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029eb14
extern "C" u32 ui_func_002a0678(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0678
extern "C" u32 ui_func_002b74a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b74a0
extern "C" u32 ui_func_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bcf58
extern "C" u32 ui_func_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9f0
extern "C" u32 ui_func_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0a6c
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_0033aa2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0033aa2c
extern "C" u32 ui_func_0033b3e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0033b3e0


// Batch 35 C: complete ARM decode, bounded literal tails, internal-only control flow, and exact raw encodings.

// DECOMP_FUNC(0x0010df5c, 56)
extern "C" u32 func_0010df5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    r1 = 0x0u;
    if (Z) { goto L_0010df74; }
L_0010df6c:;
    r0 = r1;
    return r0;
L_0010df74:;
    r2 = 0x4e1f68u;
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x210u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8((r0 + 0xcu)); }
    goto L_0010df6c;
    return r0;
}

// DECOMP_FUNC(0x002f6000, 56)
extern "C" u32 battle_func_002f6000(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = script_vm_func_00247344(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002f6030; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_002f6030; }
    r0 = 0x0u;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
L_002f6028:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002f6030:;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    goto L_002f6028;
    return r0;
}

// DECOMP_FUNC(0x002cfba4, 60)
extern "C" u32 ui_func_002cfba4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cfbcc; }
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = 0xbu;
L_002cfbc0:;
    _cfg_wr32((r0 + 0x88u), r1);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002cfbcc:;
    /* nop */
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = 0xcu;
    /* nop */
    goto L_002cfbc0;
    return r0;
}

// DECOMP_FUNC(0x00222134, 64)
extern "C" u32 ui_func_00222134(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dfc0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022215c; }
    r0 = _cfg_rd32((r0 + 0x5ecu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00222158; }
L_00222154:;
    r0 = 0x0u;
L_00222158:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0022215c:;
    /* nop */
    r0 = BustupCutAnim_func_002fc260(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00222154;
    return r0;
}

// DECOMP_FUNC(0x0023a270, 64)
extern "C" u32 func_0023a270(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_0023a2a0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_0023a2a0; }
L_0023a288:;
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0023a29c; }
    r0 = 0x4e64c0u;
    _cfg_wr32(r1, r0);
    r0 = 0x0u;
L_0023a29c:;
    return r0;
L_0023a2a0:;
    r0 = 0xd8a138c1u;
    goto L_0023a288;
    return r0;
}

// DECOMP_FUNC(0x00233538, 76)
extern "C" u32 camp_func_00233538(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8(r0);
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = (r4) + (0x10u);
    if (Z) { goto L_00233570; }
    r0 = camp_func_0029f260(r0, r1, r2, r3);
L_00233558:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (Z || (N != V)) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00233570:;
    /* nop */
    r0 = camp_func_0029ebdc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00233558;
    return r0;
}

// DECOMP_FUNC(0x003a167c, 76)
extern "C" u32 func_003a167c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r0) + (0x10000u);
    r2 = (r2) + (0x5d00u);
    r1 = 0x15d60u;
    r3 = _cfg_rd8((r2 + 0x64u));
    r1 = _cfg_rd32((r1 + r0));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x15c00u); }
    if (!Z) { r0 = (r0) + (0x158u); }
    if (Z) { goto L_003a16ac; }
L_003a16a0:;
    r1 = _cfg_rd32(r0);
L_003a16a4:;
    r0 = r1;
    return r0;
L_003a16ac:;
    r2 = _cfg_rd8((r2 + 0x65u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x15c00u); }
    if (!Z) { r0 = (r0) + (0x15cu); }
    if (!Z) { goto L_003a16a0; }
    goto L_003a16a4;
    return r0;
}

// DECOMP_FUNC(0x0033c074, 80)
extern "C" u32 script_vm_func_0033c074(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r0 + 0x2au));
    r4 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033c0a4; }
    r0 = camp_func_0024ec64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033c0ac; }
L_0033c0a4:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0033c0ac:;
    r0 = _cfg_rd8((r6 + 0x29u));
    r1 = _cfg_rd8((r5 + 0x48u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { r4 = 0x0u; }
    if (C && !Z) { r4 = 0x2u; }
    goto L_0033c0a4;
    return r0;
}

// DECOMP_FUNC(0x00103df4, 88)
extern "C" u32 func_00103df4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x0u;
    r0 = func_00110044(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103e28; }
    r0 = 0x465198u;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103e30; }
    r0 = 0x4e4138u;
    r0 = camp_func_002c35d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x2u; }
L_00103e28:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00103e30:;
    r0 = 0x0u;
    r0 = func_0010ffd8(r0, r1, r2, r3);
    r4 = 0x1u;
    /* nop */
    goto L_00103e28;
    return r0;
}

// DECOMP_FUNC(0x0011b590, 88)
extern "C" u32 func_0011b590(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0011b5d0; }
    r1 = _cfg_rd8((r4 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011b5d0; }
    r1 = _cfg_rd8((r4 + 0x25u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0011b5d4; }
    r0 = func_00126e28(r0, r1, r2, r3);
L_0011b5c0:;
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x24u), r1);
    _cfg_wr8((r4 + 0x25u), r0);
L_0011b5d0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0011b5d4:;
    /* nop */
    r0 = func_00126dd4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0011b5c0;
    return r0;
}

// DECOMP_FUNC(0x0031c1ac, 88)
extern "C" u32 engine_func_0031c1ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r1 = 0x43dfc0u;
    r1 = _cfg_rd32(r1);
    r2 = _cfg_rd32((r1 + 0x630u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031c1e0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031c1e8; }
    r1 = 0x1u;
    r0 = r2;
    r0 = ui_func_002b74a0(r0, r1, r2, r3);
L_0031c1e0:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0031c1e8:;
    r1 = 0x0u;
    r0 = r2;
    r0 = ui_func_002b74a0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0031c1e0;
    return r0;
}

// DECOMP_FUNC(0x0037b2c8, 92)
extern "C" u32 engine_func_0037b2c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x500u);
    r1 = _cfg_rd8((r0 + 0x54u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0037b304; }
    r0 = _cfg_rd8((r0 + 0x54u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0037b300; }
    r1 = 0x0u;
    r0 = r4;
    r0 = engine_func_002bdc08(r0, r1, r2, r3);
    r0 = 0x0u;
L_0037b2fc:;
    _cfg_wr8((r4 + 0x554u), r0);
L_0037b300:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0037b304:;
    r1 = (r4) + (0x400u);
    r2 = (r4) + (0x25cu);
    r1 = (r1) + (0x12cu);
    r0 = r4;
    r0 = func_0037b0c0(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop */
    goto L_0037b2fc;
    return r0;
}

// DECOMP_FUNC(0x002fe9a8, 96)
extern "C" u32 script_vm_func_002fe9a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fe9c8; }
    r0 = script_vm_func_00275a8c(r0, r1, r2, r3);
L_002fe9c0:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002fe9c8:;
    /* nop */
    r0 = script_vm_func_001fb434(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002fe9ec; }
    r0 = script_vm_func_00275984(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002fe9c0;
L_002fe9ec:;
    r0 = 0x49f91cu;
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = script_vm_func_001b48c0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002fe9c0;
    return r0;
}

// DECOMP_FUNC(0x002337a0, 100)
extern "C" u32 shop_func_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = (r4) + (0x10u);
    if (Z) { goto L_002337dc; }
    r0 = camp_func_0029f260(r0, r1, r2, r3);
L_002337bc:;
    r5 = r0;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = (r4) + (0x10u);
    if (Z) { goto L_002337f0; }
    r0 = camp_func_0029e3bc(r0, r1, r2, r3);
L_002337d4:;
    r0 = (r0) + (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002337dc:;
    /* nop */
    r0 = camp_func_0029ebdc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002337bc;
L_002337f0:;
    /* nop */
    r0 = shop_func_00240ea4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002337d4;
    return r0;
}

// DECOMP_FUNC(0x001294a8, 104)
extern "C" u32 func_001294a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x471b98u;
    _cfg_wr32((r0 + 0xcu), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0) + (0x4u); }
    r2 = _cfg_rd32(r3);
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001294e8; }
    _cfg_wr32((r1 + 0x4u), r2);
    r0 = _cfg_rd32(r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = _cfg_rd32(r2);
    _cfg_wr32(r1, r0);
    _cfg_wr32(r2, r1);
L_001294e0:;
    r0 = 0x0u;
    return r0;
L_001294e8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0) + (0x4u); }
    if (Z) { r1 = 0x0u; }
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x4u), r1);
    if (!Z) { r0 = (r0) + (0x4u); }
    if (Z) { r0 = 0x0u; }
    _cfg_wr32(r3, r0);
    goto L_001294e0;
    return r0;
}

// DECOMP_FUNC(0x00231068, 112)
extern "C" u32 engine_func_00231068(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = shop_func_002ae650(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_002310b0; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_002310c4; }
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002310a8; }
    r0 = func_002541d4(r0, r1, r2, r3);
    r4 = r0;
L_002310a8:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002310b0:;
    r0 = r5;
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r4 = _cfg_rd16s((r0 + 0x66u));
    /* nop */
    goto L_002310a8;
L_002310c4:;
    /* nop */
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r4 = _cfg_rd16s((r0 + 0x68u));
    /* nop */
    goto L_002310a8;
    return r0;
}

// DECOMP_FUNC(0x001dbdb0, 124)
extern "C" u32 camp_func_001dbdb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r0 = camp_func_001ffadc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dbe18; }
    r0 = camp_func_00210f94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dbe10; }
    r0 = engine_func_002f5b58(r0, r1, r2, r3);
    r0 = 0x3u;
    r0 = script_vm_func_002b8b78(r0, r1, r2, r3);
    r1 = 0x6u;
    _cfg_wr32((r4 + 0xd2cu), r1);
    r4 = (r4 + 0xd2cu);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = camp_func_0026bc28(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = Camp_Calc(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = camp_func_0028a5d0(r0, r1, r2, r3);
    r5 = 0x2u;
L_001dbe10:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001dbe18:;
    r0 = 0x0u;
    r0 = CampCecEdit_func_002d678c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001dbe10;
    return r0;
}

// DECOMP_FUNC(0x001dc500, 124)
extern "C" u32 camp_func_001dc500(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r0 = camp_func_002003f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dc568; }
    r0 = camp_func_00211688(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dc560; }
    r0 = engine_func_002f5dc0(r0, r1, r2, r3);
    r0 = 0x3u;
    r0 = script_vm_func_002b8b78(r0, r1, r2, r3);
    r1 = 0x6u;
    _cfg_wr32((r4 + 0xd2cu), r1);
    r4 = (r4 + 0xd2cu);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = camp_func_0026bc28(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = Camp_Calc(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = camp_func_0028a5d0(r0, r1, r2, r3);
    r5 = 0x2u;
L_001dc560:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001dc568:;
    /* nop */
    r0 = CampCecView_func_002d7410(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001dc560;
    return r0;
}

// DECOMP_FUNC(0x002e1de4, 124)
extern "C" u32 engine_func_002e1de4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44ea80u;
    r0 = _cfg_rd32((r5 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1e04; }
    r0 = ui_func_002c0a6c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x30u), r0);
L_002e1e04:;
    r4 = _cfg_rd32((r5 + 0x1cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1e44; }
    r0 = r4;
    r0 = engine_func_0024c5ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002e1e44; }
    r1 = _cfg_rd16((r4 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002e1e48; }
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (!Z) { goto L_002e1e44; }
    r0 = AsdEffectTexture_func_0028cabc(r0, r1, r2, r3);
L_002e1e3c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r5 + 0x30u), r0); }
L_002e1e44:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002e1e48:;
    /* nop */
    r0 = engine_func_0028ca7c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002e1e3c;
    return r0;
}

// DECOMP_FUNC(0x0015df1c, 128)
extern "C" u32 func_0015df1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd8((r0 + 0x3u));
    r4 = r0;
    r0 = 0xcd78u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xdf0cu; }
    if (Z) { goto L_0015df4c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xd930u; }
    if (Z) { goto L_0015df4c; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0015df70; }
L_0015df4c:;
    r1 = _cfg_rd8((r4 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x400u); }
    if (Z) { r0 = (r0) + (0x1dcu); }
    if (Z) { goto L_0015df6c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x2000u); }
    if (Z) { r0 = (r0) + (0x710u); }
L_0015df6c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0015df70:;
    /* nop */
    r0 = func_0015e7f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x30bb0u; }
    if (Z) { r0 = 0x37140u; }
    goto L_0015df4c;
    return r0;
}

// DECOMP_FUNC(0x00211400, 132)
extern "C" u32 camp_func_00211400(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r0 = camp_func_002ccb60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00211470; }
    r0 = camp_func_002d73f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00211468; }
    r0 = engine_func_003106dc(r0, r1, r2, r3);
    r0 = 0x3u;
    r0 = script_vm_func_002b8b78(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = 0x6u;
    _cfg_wr32((r4 + 0xd34u), r0);
    _cfg_wr32((r4 + 0xd2cu), r1);
    r0 = camp_func_0026bc28(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = Camp_Calc(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = camp_func_0028a5d0(r0, r1, r2, r3);
    r0 = camp_func_002597f4(r0, r1, r2, r3);
    r5 = 0x2u;
    _cfg_wr8((r4 + 0xd60u), r0);
L_00211468:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00211470:;
    /* nop */
    r0 = CampCecSetting_func_002f5bc0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00211468;
    return r0;
}

// DECOMP_FUNC(0x00118848, 136)
extern "C" u32 engine_func_00118848(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x464af0u;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001188b8; }
    r0 = 0x4dad80u;
    r5 = 0x0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00118880; }
    r0 = (r4) + (0x84u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001188b8; }
L_00118880:;
    r0 = 0x464bb4u;
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = _cfg_rd32(r0);
    r0 = func_00132830(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x3fffu; }
    if (!Z) { r0 = engine_func_002bf2cc(r0, r1, r2, r3); }
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = engine_func_002c3c18(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_001188b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00124afc, 136)
extern "C" u32 engine_func_00124afc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r2 = 0x0u;
    r12 = 0x1u;
    r1 = (r1) & (0x2u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_00124b48; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00124b30; }
    r3 = r0;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r2);
    goto L_00124b64;
L_00124b30:;
    r3 = r0;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r12);
    goto L_00124b64;
L_00124b48:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00124b6c; }
    r3 = r0;
    r1 = 0x100u;
    _cfg_wr32(sp, r2);
    r2 = 0x0u;
    r0 = r1;
L_00124b64:;
    r0 = engine_func_002c54f0(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00124b6c:;
    r3 = r0;
    r1 = 0x100u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r12);
    goto L_00124b64;
    return r0;
}

// DECOMP_FUNC(0x00212258, 136)
extern "C" u32 engine_func_00212258(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x2u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r6 = 0x49f91cu;
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    r2 = r0;
    if (Z) { goto L_002122b8; }
    r1 = r5;
    r0 = r4;
    r0 = script_vm_func_00276c24(r0, r1, r2, r3);
L_00212298:;
    r0 = 0x0u;
    r2 = r0;
    r1 = r0;
    _cfg_wr8((r6 + 0x2f8u), r0);
    r0 = 0x6u;
    r0 = AsdSequence_func_002c59b8(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002122b8:;
    r1 = 0x1u;
    r0 = r4;
    r0 = script_vm_func_00276c24(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = script_vm_func_0027d81c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x27u), r0);
    goto L_00212298;
    return r0;
}

// DECOMP_FUNC(0x002b76e8, 136)
extern "C" u32 engine_func_002b76e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r2 = 0x0u;
    r12 = 0x1u;
    r1 = (r1) & (0x2u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_002b7734; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b771c; }
    r3 = r0;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r2);
    goto L_002b7750;
L_002b771c:;
    r3 = r0;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r12);
    goto L_002b7750;
L_002b7734:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b7758; }
    r3 = r0;
    r1 = 0x100u;
    _cfg_wr32(sp, r2);
    r2 = 0x0u;
    r0 = r1;
L_002b7750:;
    r0 = engine_func_002c4b84(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002b7758:;
    r3 = r0;
    r1 = 0x100u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r12);
    goto L_002b7750;
    return r0;
}

// DECOMP_FUNC(0x002c4160, 136)
extern "C" u32 __h18_lift_002c4160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c4160");
extern "C" u32 __h18_lift_002c4160(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_002c41dc; }
    r4 = _cfg_rd32((r0 + 0x14u));
    r5 = _cfg_rd32((r0 + 0xcu));
    r1 = r0;
    r0 = 0x4d4600u;
    r0 = __h18_call_001376c4(r0, r1, r2, r3);
    r6 = 0x3u;
    r0 = 0x5u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = r5;
    r2 = r4;
    r1 = r7;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bbb04(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x6u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = r5;
    r2 = 0x0u;
    r1 = r4;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bbb04(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = r4;
L_002c41dc:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002de978, 136)
extern "C" u32 engine_func_002de978(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = effPolygonTexPivot_func_0031a9a8(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r4 + 0x13cu));
    r0 = effGeometry_func_002691f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x13cu), r0);
    r2 = 0x10cu;
    r1 = (r4) + (0x30u);
    r0 = (r5) + (0x30u);
    r0 = ui_func_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x144u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002de9d0; }
    r0 = _cfg_rd32((r5 + 0x144u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = ui_func_00257390(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x144u));
    r0 = effP2A_func_0025722c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x144u), r0);
    goto L_002de9f8;
L_002de9d0:;
    r0 = _cfg_rd32((r4 + 0x140u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002de9f8; }
    r0 = _cfg_rd32((r5 + 0x140u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = engine_func_0025733c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x140u));
    /* nop */
    r0 = engine_func_0025721c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x140u), r0);
L_002de9f8:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00318bfc, 140)
extern "C" u32 engine_func_00318bfc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x2u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x439b58u;
    r0 = _cfg_rd32(r0);
    r0 = func_003c0a90(r0, r1, r2, r3);
    r7 = r0;
    r0 = Tbb_GetRowCount(r0, r1, r2, r3);
    r0 = r7;
    r0 = Tbb_GetPayloadData(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = ((r4 << 5u)) - (r4);
    if (Z) { goto L_00318c74; }
    r2 = (r5) + ((r5 << 3u));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + ((r2 << 2u));
    r0 = (r0) - (0x1cu);
    r0 = (r0) + ((r6 << 1u));
    r0 = _cfg_rd16(r0);
L_00318c64:;
    /* nop */
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00318c74:;
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + ((r6 << 1u));
    r0 = _cfg_rd16(r0);
    goto L_00318c64;
    return r0;
}

// DECOMP_FUNC(0x0032bda8, 140)
extern "C" u32 engine_func_0032bda8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4c3af8u;
    r0 = func_0034f808(r0, r1, r2, r3);
    r0 = 0x4c3b20u;
    r0 = engine_func_0034fc14(r0, r1, r2, r3);
    r0 = 0x4c3b20u;
    r0 = engine_func_003518d0(r0, r1, r2, r3);
    r0 = 0x4c3a50u;
    r0 = func_0034f990(r0, r1, r2, r3);
    r0 = 0x4c3af8u;
    r0 = func_0034f8f8(r0, r1, r2, r3);
    r4 = 0x44d024u;
    r0 = _cfg_rd32(r4);
    r0 = func_003f6d54(r0, r1, r2, r3);
    r5 = 0x0u;
    r0 = 0x4c4080u;
    _cfg_wr32(r4, r5);
    r0 = engine_func_0034e350(r0, r1, r2, r3);
    r4 = 0x4c40e0u;
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = (r4 + 0x4u);
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0032be18; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = engine_func_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x1u);
    r0 = engine_func_002b93f0(r0, r1, r2, r3);
    _cfg_wr32(r4, r5);
L_0032be18:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00353acc, 140)
extern "C" u32 func_00353acc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r0 = _cfg_rd32(r0);
    r4 = 0x0u;
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z) { goto L_00353b44; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_00353b44; }
L_00353af0:;
    r3 = (((r0 >> 31u)) >= 32u ? 0u : ((r3) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r3, N, Z);
    if (!Z) { goto L_00353b3c; }
    r0 = 0x4e64c0u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r5 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (C) { r0 = 0xe0613881u; }
    if (C) { goto L_00353b2c; }
    r5 = _cfg_rd32(r0);
    r3 = (r5) + ((r3 << 3u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r0 = 0x0u;
L_00353b2c:;
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N != V) { _cfg_wr32(r12, r4); }
L_00353b3c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_00353b44:;
    r0 = 0xd8a138c1u;
    goto L_00353af0;
    return r0;
}

// DECOMP_FUNC(0x0024ff28, 148)
extern "C" u32 __h18_lift_0024ff28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024ff28");
extern "C" u32 __h18_lift_0024ff28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    sp = (sp) - (0x44u);
    r3 = r0;
    if (Z) { goto L_0024ff5c; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0024ff70; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { goto L_0024ff94; }
L_0024ff50:;
    sp = (sp) + (0x44u);
    r0 = r3;
    sp += 4u;
    return r0;
L_0024ff5c:;
    /* nop */
    r0 = __h18_call_00259d6c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0024ff50;
L_0024ff70:;
    r2 = r0;
    r0 = sp;
    r0 = __h18_call_00259b70(r0, r1, r2, r3);
    r1 = sp;
    r0 = r3;
    r0 = __h18_call_00259d6c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0024ff50;
L_0024ff94:;
    r2 = r1;
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_00259b70(r0, r1, r2, r3);
    r1 = sp;
    r0 = r3;
    r0 = __h18_call_00259d6c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0024ff50;
    return r0;
}

// DECOMP_FUNC(0x002a20a8, 148)
extern "C" u32 __h18_lift_002a20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a20a8");
extern "C" u32 __h18_lift_002a20a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4e9dc8u;
    r3 = _cfg_rd32((r2 + (r1 << 2u)));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (Z) { return r0; }
    _cfg_wr32((r2 + (r1 << 2u)), r0);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    (void)_cfg_sub_f(r1, 0x17u, N, Z, C, V);
    r5 = 0x4652a0u;
    r2 = 0xf01c5u;
    r3 = 0x0u;
    r6 = _cfg_rd32(r5);
    r12 = (r2) - (0xdfu);
    r4 = (r6) + (0x8u);
    if (Z) { { u32 _b = r6; _cfg_wr32(_b + 0u, r3); _cfg_wr32(_b + 4u, r12); } }
    if (Z) { goto L_002a20f4; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    r1 = (r1) + (0x0u) + (C ? 1u : 0u);
    r1 = (r1 << 8u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_002a20f4:;
    r2 = (r0) + (0x10u);
    _cfg_wr32(r5, r4);
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r1) + (r2); }
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32(r5);
    r1 = r3;
    r4 = r2;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = (r4) & ~(0x3u);
    r0 = (r0) + (r1);
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a664, 148)
extern "C" u32 engine_func_0035a664(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r5 = r0;
    r4 = r1;
    r6 = r2;
    if (Z) { goto L_0035a6dc; }
    r1 = (r4) - (0x1u);
    r0 = engine_func_002c3b48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    r1 = 0xdu;
    r7 = 0xau;
    r0 = (r5) + (r4);
    if (Z) { goto L_0035a6b8; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr8((r0 - 0x1u), r1); }
    if (Z) { goto L_0035a6d4; }
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (Z) { _cfg_wr8((r0 - 0x1u), r7); }
    if (Z) { goto L_0035a6d4; }
L_0035a6b0:;
    r0 = 0x0u;
L_0035a6b4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035a6b8:;
    _cfg_wr8((r0 - 0x1u), r1);
    r1 = (r4) - (0x1u);
    r0 = engine_func_002c3b48(r0, r1, r2, r3);
    r0 = (r5) + ((r4 << 1u));
    _cfg_wr8((r0 - 0x1u), r7);
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035a6d4:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035a6dc:;
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_0035a6b4; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0035a6d4; }
    goto L_0035a6b0;
    return r0;
}

// DECOMP_FUNC(0x002eba94, 156)
extern "C" u32 func_002eba94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x464fa8u;
    r12 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x2u;
    r5 = 0x3u;
    r4 = 0x1u;
    if (Z) { _cfg_wr8((r12 + 0x8u), r6); }
    if (Z) { goto L_002ebad4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r12 + 0x8u), r4); }
    if (Z) { goto L_002ebad4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr8((r12 + 0x8u), r5); }
L_002ebad4:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r12 + 0x9u), r4); }
    if (Z) { goto L_002ebb04; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r12 + 0x9u), r6); }
    if (Z) { goto L_002ebb04; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr8((r12 + 0x9u), r5); }
    if (Z) { goto L_002ebb04; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr8((r12 + 0x9u), r0); }
L_002ebb04:;
    (void)_cfg_sub_f(r2, 0xffu, N, Z, C, V);
    if (Z) { r0 = 0xffu; }
    if (Z) { _cfg_wr8((r12 + 0xau), r0); }
    if (!Z) { _cfg_wr8((r12 + 0xau), r2); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r3) + (0x1u); }
    if (Z) { _cfg_wr8((r12 + 0xbu), r4); }
    if (!Z) { _cfg_wr8((r12 + 0xbu), r0); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00202050, 160)
extern "C" u32 engine_func_00202050(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r5 = (r5) & (0xffu);
    r0 = camp_func_002544e4(r0, r1, r2, r3);
    r1 = (r0) + ((r5 << 2u));
    r0 = _cfg_rd32(r1);
    r2 = (~(r0));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (C && !Z) { r0 = (r0) + (r4); }
    if (!C || Z) { r0 = (~(0x0u)); }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    _cfg_wr32(r1, r0);
    if (Z) { goto L_002020b8; }
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    if (Z) { goto L_002020cc; }
    (void)_cfg_sub_f(r5, 0x13u, N, Z, C, V);
    if (Z) { goto L_002020e0; }
    (void)_cfg_sub_f(r5, 0x26u, N, Z, C, V);
    if (Z) { r0 = r4; }
    if (Z) { r0 = func_00343c64(r0, r1, r2, r3); }
    goto L_002020e8;
L_002020b8:;
    r0 = r4;
    r0 = func_00343cac(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002020e8;
L_002020cc:;
    r0 = r4;
    r0 = func_00343dd8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002020e8;
L_002020e0:;
    r0 = r4;
    r0 = func_00343c3c(r0, r1, r2, r3);
L_002020e8:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dc52c, 160)
extern "C" u32 __h18_lift_002dc52c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002dc52c");
extern "C" u32 __h18_lift_002dc52c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z) { goto L_002dc594; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_00250614(r0, r1, r2, r3);
    r4 = r0;
L_002dc594:;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x8u)); }
    if (!Z) { r0 = 0x63u; }
    if (Z) { r0 = __h18_call_00250614(r0, r1, r2, r3); }
    r0 = _cfg_sub_f(r4, r0, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002dc5c4; }
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_0025779c(r0, r1, r2, r3);
L_002dc5c4:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001456d0, 164)
extern "C" u32 __h18_lift_001456d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001456d0");
extern "C" u32 __h18_lift_001456d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x409780u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x6cu);
    r2 = (r1) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r2 = (sp) + (0x28u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r2 = (r1) + (0x30u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r2 = (sp) + (0x48u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r2 = (r1) + (0x50u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r2 = _cfg_rd32((r1 + 0x74u));
    r1 = _cfg_rd32((r1 + 0x70u));
    _cfg_wr32((sp + 0x24u), r2);
    _cfg_wr32((sp + 0x20u), r1);
    if (Z) { goto L_00145748; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00145760; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00145740; }
    r2 = 0x1u;
    r1 = 0x28u;
    r0 = sp;
L_0014573c:;
    r0 = __h18_call_002ade34(r0, r1, r2, r3);
L_00145740:;
    sp = (sp) + (0x6cu);
    sp += 4u;
    return r0;
L_00145748:;
    r2 = 0x1u;
    r1 = 0x20u;
    r0 = (sp) + (0x28u);
    r0 = __h18_call_002ade34(r0, r1, r2, r3);
    sp = (sp) + (0x6cu);
    sp += 4u;
    return r0;
L_00145760:;
    r2 = 0x1u;
    r1 = 0x20u;
    r0 = (sp) + (0x48u);
    goto L_0014573c;
    return r0;
}

// DECOMP_FUNC(0x0015d010, 164)
extern "C" u32 engine_func_0015d010(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x44u);
    r8 = r0;
    r6 = r1;
    r5 = r2;
    r0 = r4;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    r7 = (r8) + ((r6 << 3u));
    r0 = _cfg_rd32((r7 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = func_0015d568(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r7 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = func_0015d5b4(r0, r1, r2, r3); }
    r0 = 0x0u;
    _cfg_wr32((r7 + 0x34u), r0);
    r2 = r0;
    _cfg_wr32((r7 + 0x38u), r0);
    r0 = 0x4ead10u;
    r1 = r6;
    r0 = engine_func_002a2d50(r0, r1, r2, r3);
    r0 = r4;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    r4 = (r8) + (0x44u);
    r0 = r4;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    r0 = r5;
    _cfg_wr32((r7 + 0x34u), r5);
    r0 = engine_func_0015e0fc(r0, r1, r2, r3);
    r0 = 0x4ead10u;
    r2 = 0x1u;
    r1 = r6;
    r0 = engine_func_002a2d50(r0, r1, r2, r3);
    r0 = r4;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x0021eb38, 168)
extern "C" u32 battle_func_0021eb38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = func_0025c508(r0, r1, r2, r3); }
    r6 = 0x434388u;
    r4 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021eba0; }
    r7 = 0x0u;
    _cfg_wr16((r6 + 0x2u), r7);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021eb94; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = battle_func_0024f1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
L_0021eb94:;
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x8u), r7);
L_0021eba0:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0021ebc0; }
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = 0x0u;
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
L_0021ebc0:;
    r1 = (r5) + (0x4400u);
    r1 = (r1) + (0xa8u);
    r2 = _cfg_rd32(r1);
    r2 = (r2) & ~(0x1u);
    _cfg_wr32(r1, r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a0ea8, 168)
extern "C" u32 camp_func_002a0ea8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43dd68u;
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a0f44; }
    r0 = _cfg_rd8((r5 + 0x430u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r5 + 0x478u), r4); }
    if (!Z) { goto L_002a0f44; }
    r0 = _cfg_rd32((r5 + 0x42cu));
    r1 = r4;
    r0 = script_vm_func_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a0f44; }
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V); }
    if (Z) { goto L_002a0f18; }
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0xau, N, Z, C, V); }
    if (Z) { goto L_002a0f18; }
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0xdu, N, Z, C, V); }
    if (Z) { goto L_002a0f18; }
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = camp_func_002a0f68(r0, r1, r2, r3); }
    goto L_002a0f2c;
L_002a0f18:;
    r0 = 0x1u;
    r0 = camp_func_002a0f68(r0, r1, r2, r3);
    r0 = 0x9eu;
    /* nop */
    r0 = script_vm_func_002b8b78(r0, r1, r2, r3);
L_002a0f2c:;
    r1 = (~(0x0u));
    _cfg_wr32((r5 + 0x478u), r1);
    r0 = 0x1u;
    _cfg_wr32((r5 + 0x434u), r4);
    _cfg_wr8((r5 + 0x430u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002a0f44:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f6038, 168)
extern "C" u32 battle_func_002f6038(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x2u;
    r0 = script_vm_func_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002f60c8; }
    r4 = 0x1u;
    r0 = battle_func_002b6e60(r0, r1, r2, r3);
    r5 = (r0) + (0x600u);
    r0 = _cfg_rd16((r5 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r5 + 0xcu));
    if (!Z) { r4 = 0x2u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r5 + 0xeu));
    if (!Z) { r4 = (r4) + (0x1u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = ((r4) & 0xFFFFu);
    r0 = engine_func_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0xau));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f609c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (0x1u); }
    if (Z) { goto L_002f60d8; }
L_002f609c:;
    r1 = _cfg_rd16((r5 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f60b4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (0x1u); }
    if (Z) { goto L_002f60d8; }
L_002f60b4:;
    r1 = _cfg_rd16((r5 + 0xeu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f60c8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f60d8; }
L_002f60c8:;
    r0 = r6;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002f60d8:;
    r6 = r1;
    goto L_002f60c8;
    return r0;
}

// DECOMP_FUNC(0x002f7c88, 168)
extern "C" u32 engine_func_002f7c88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r5 = ((r0) & 0xFFFFu);
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = script_vm_func_0027eb98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N == V) { goto L_002f7cfc; }
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = ui_func_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f7cec; }
    r1 = (r0) + (0x100u);
    r0 = 0x1u;
    r1 = _cfg_rd16((r1 + 0xc6u));
    _cfg_logic_f((r1) & (((r5 >= 32u) ? 0u : (r0 << (r5 & 31u)))), N, Z);
    if (!Z) { goto L_002f7d1c; }
    goto L_002f7d24;
L_002f7ce4:;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    goto L_002f7cf4;
L_002f7cec:;
    r0 = 0x0u;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
L_002f7cf4:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002f7cfc:;
    r0 = (r4) - (0x6du);
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r1 = r5;
    /* nop */
    r0 = camp_func_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002f7d24; }
L_002f7d1c:;
    r0 = 0x1u;
    goto L_002f7ce4;
L_002f7d24:;
    r0 = 0x0u;
    goto L_002f7ce4;
    return r0;
}

// DECOMP_FUNC(0x00128258, 176)
extern "C" u32 __h18_lift_00128258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128258");
extern "C" u32 __h18_lift_00128258(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x465710u;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001282b4; }
    r0 = 0x40b594u;
    r6 = 0x472a50u;
    r7 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_002c1570(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r6);
    r5 = 0xd92103fbu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xd8a103f9u; }
    if (Z) { goto L_001282c8; }
L_00128298:;
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N == V) { _cfg_wr8(r4, r0); }
    if (N == V) { goto L_001282b4; }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_001282c4; }
L_001282b4:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x0u;
L_001282c4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001282c8:;
    r0 = r7;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0x0u;
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_002c153c(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r5; }
    goto L_00128298;
    return r0;
}

// DECOMP_FUNC(0x0025c7d8, 176)
extern "C" u32 engine_func_0025c7d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x2u;
    r0 = engine_func_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025c880; }
    (void)_cfg_sub_f(r4, 0x43u, N, Z, C, V);
    if (C) { goto L_0025c880; }
    r0 = 0x49382cu;
    r4 = (r0) + ((r4 << 4u));
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025c880; }
    r5 = 0x0u;
    r0 = script_vm_func_0025b978(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
    r0 = 0x1u;
    r0 = script_vm_func_0025b968(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r2 = 0x0u;
    r1 = sp;
    r0 = engine_func_002c32f0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x4u));
    if (!Z) { goto L_0025c860; }
    r1 = r6;
    r0 = engine_func_002c5ff4(r0, r1, r2, r3);
    r0 = r6;
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    goto L_0025c874;
L_0025c860:;
    /* nop */
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r4 + 0x8u), r0);
L_0025c874:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = script_vm_func_0025b968(r0, r1, r2, r3); }
L_0025c880:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033f3ac, 180)
extern "C" u32 engine_func_0033f3ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = engine_func_002b96f0(r0, r1, r2, r3);
    r0 = ui_func_0023e4d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033f418; }
    r6 = 0x433158u;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    r0 = _cfg_rd32(r6);
    if (Z) { goto L_0033f41c; }
    r0 = engine_func_0023e48c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033f418; }
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32(r6);
    r0 = func_00389910(r0, r1, r2, r3);
    r4 = (r4) + (0x8u);
    r5 = r0;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32(r6);
    r0 = engine_func_002487e4(r0, r1, r2, r3);
L_0033f410:;
    r0 = (r5) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
L_0033f418:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0033f41c:;
    /* nop */
    r0 = engine_func_0023e500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0033f418; }
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32(r6);
    r0 = func_00389fd0(r0, r1, r2, r3);
    r4 = (r4) + (0x8u);
    r5 = r0;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32(r6);
    r0 = engine_func_002487e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0033f410;
    return r0;
}

// DECOMP_FUNC(0x003809c0, 180)
extern "C" u32 engine_func_003809c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x400u);
    r1 = _cfg_rd8((r0 + 0x5cu));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_003809fc; }
    r0 = _cfg_rd8((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_003809f8; }
    r1 = 0x0u;
    r0 = r4;
    r0 = engine_func_002bdc08(r0, r1, r2, r3);
    r0 = 0x0u;
L_003809f4:;
    _cfg_wr8((r4 + 0x45cu), r0);
L_003809f8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003809fc:;
    r6 = (r4) + (0x450u);
    r5 = (r4) + (0x400u);
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (0x3cu);
    r0 = engine_func_002bb218(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0xau;
    r0 = engine_func_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x184u));
    r2 = (r4) + (0xf4u);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x25u;
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = (r0) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    r1 = _cfg_rd32(r5);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd8((r5 + 0x4u));
    _cfg_wr32((r0 + 0x20u), r1);
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r0 + 0x24u), r1);
    r1 = r0;
    r0 = r8;
    r0 = engine_func_002b5124(r0, r1, r2, r3);
    r1 = (r4) + (0x450u);
    r0 = 0x1u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr8((r4 + 0x45eu), r0);
    r0 = 0x3u;
    goto L_003809f4;
    return r0;
}

// DECOMP_FUNC(0x0024acf0, 184)
extern "C" u32 engine_func_0024acf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[628];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 628));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    sp = (sp) - (0x1f4u);
    r0 = r1;
    r5 = r2;
    r2 = 0x1u;
    r1 = sp;
    r0 = ui_func_00254ac4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024ad60; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    r0 = 0x0u;
    r1 = sp;
    if (Z) { goto L_0024ad78; }
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0xcu), r0);
    r3 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x10u), r0);
    r2 = 0x1u;
    r0 = r3;
    r0 = engine_func_002bb8e4(r0, r1, r2, r3);
    r4 = r0;
L_0024ad4c:;
    /* nop */
    r0 = func_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f4u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0024ad60:;
    r0 = 0xe0e046bcu;
    r4 = r0;
    r0 = func_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f4u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0024ad78:;
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0xcu), r0);
    r3 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x10u), r0);
    r2 = 0x2u;
    r0 = r3;
    r0 = engine_func_002bb8e4(r0, r1, r2, r3);
    r4 = r0;
    /* nop */
    goto L_0024ad4c;
    return r0;
}

// DECOMP_FUNC(0x0024ada8, 184)
extern "C" u32 engine_func_0024ada8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[628];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 628));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    sp = (sp) - (0x1f4u);
    r0 = r1;
    r5 = r2;
    r2 = 0x0u;
    r1 = sp;
    r0 = ui_func_00254ac4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024ae18; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    r0 = 0x0u;
    r1 = sp;
    if (Z) { goto L_0024ae30; }
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0xcu), r0);
    r3 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x10u), r0);
    r2 = 0x1u;
    r0 = r3;
    r0 = engine_func_002bb8e4(r0, r1, r2, r3);
    r4 = r0;
L_0024ae04:;
    /* nop */
    r0 = func_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f4u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0024ae18:;
    r0 = 0xe0e046bcu;
    r4 = r0;
    r0 = func_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f4u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0024ae30:;
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0xcu), r0);
    r3 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x10u), r0);
    r2 = 0x2u;
    r0 = r3;
    r0 = engine_func_002bb8e4(r0, r1, r2, r3);
    r4 = r0;
    /* nop */
    goto L_0024ae04;
    return r0;
}

// DECOMP_FUNC(0x0028ef28, 184)
extern "C" u32 func_0028ef28(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028efdc; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028ef78; }
    r5 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028ef6c; }
    r0 = _cfg_rd32((r5 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = func_0028ef08(r0, r1, r2, r3); }
    r0 = r5;
    r0 = func_0028ef28(r0, r1, r2, r3);
L_0028ef6c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = func_0028ef28(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x28u), r6);
L_0028ef78:;
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028efd4; }
    r2 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_0028efa8; }
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r0 + 0x28u), r1);
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x2cu), r6); }
    goto L_0028efc8;
L_0028efa8:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x30u)); }
    if (!Z) { _cfg_wr32((r0 + 0x30u), r1); }
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x2cu)); }
    if (!Z) { _cfg_wr32((r0 + 0x2cu), r1); }
L_0028efc8:;
    _cfg_wr32((r4 + 0x2cu), r6);
    _cfg_wr32((r4 + 0x30u), r6);
    _cfg_wr32((r4 + 0x24u), r6);
L_0028efd4:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x2u), r0);
L_0028efdc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00391218, 184)
extern "C" u32 ui_func_00391218(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r5 = (r0) + (0x1400u);
    r5 = (r5) + (0x3a4u);
    r4 = r0;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00391254; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003912bc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003912a0; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003912bc; }
    goto L_003912c4;
L_00391254:;
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x7d0u);
    r1 = 0x0u;
    r0 = camp_func_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003912bc; }
    r0 = 0x1u;
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32(r4);
    r1 = 0x45u;
    r0 = (r0) | (0x2000u);
    _cfg_wr32(r4, r0);
    r0 = 0x3au;
    r0 = camp_func_002aa2b0(r0, r1, r2, r3);
    r4 = (r4) + (0x1400u);
    r4 = (r4) + (0x3acu);
L_00391298:;
    _cfg_wr32(r4, r0);
    goto L_003912bc;
L_003912a0:;
    r0 = (r4) + (0x1000u);
    r1 = 0x1u;
    r0 = (r0) + (0x7b0u);
    r0 = shop_func_002334d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    if (!Z) { _cfg_wr32(r5, r0); }
L_003912bc:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003912c4:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x3000u);
    goto L_00391298;
    return r0;
}

// DECOMP_FUNC(0x002c7bd4, 188)
extern "C" u32 engine_func_002c7bd4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x30u));
    r6 = _cfg_rd32((r0 + 0x24u));
    r0 = r6;
    r0 = engine_func_0024fd10(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r5 + 0x30u));
    r2 = (r5) + (0xcu);
    r1 = _cfg_rd16(r0);
    r0 = r4;
    r0 = effPolygonTrack_func_0024fab8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x30u));
    r0 = _cfg_rd32((r4 + 0x30u));
    r7 = r6;
    r6 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = engine_func_00269594(r0, r1, r2, r3); }
    r0 = ((r6) & 0xFFFFu);
    r1 = _cfg_rd32(r4);
    r2 = r7;
    r0 = effBehavior_func_00269404(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r0);
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c7c50; }
    r0 = _cfg_rd32(r4);
    r0 = engine_func_001f7090(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r0);
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r0 + 0x4cu), r1);
L_002c7c50:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r0 = _cfg_rd32((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c7c6c; }
    r0 = effGeometry_func_002691f0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r1 + 0x50u), r0);
L_002c7c6c:;
    r1 = _cfg_rd32((r5 + 0x2cu));
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = effParticle_func_002e7c30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2cu));
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = _cfg_rd16((r0 + 0xcu));
    _cfg_wr16((r1 + 0xcu), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00399d60, 192)
extern "C" u32 __h18_lift_00399d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00399d60");
extern "C" u32 __h18_lift_00399d60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8s((r0 + 0xcu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00399de0; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & (0x1000u);
    r5 = (r0 >> 12u);
    r0 = 0x400u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00399dac; }
    r0 = 0x76u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_0039c944(r0, r1, r2, r3); }
L_00399dac:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00399de0; }
    r0 = __h18_call_00220888(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00399de4; }
    r0 = r4;
    r0 = __h18_call_0039af30(r0, r1, r2, r3);
L_00399dcc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00399de0; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
L_00399de0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00399de4:;
    r0 = 0x400u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00399de0; }
    r0 = 0x76u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00399de0; }
    r0 = r4;
    r0 = __h18_call_0039b58c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00399dcc;
    return r0;
}

// DECOMP_FUNC(0x00351ef8, 200)
extern "C" u32 __h18_lift_00351ef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351ef8");
extern "C" u32 __h18_lift_00351ef8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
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
    r5 = r0;
    r6 = r1;
    r1 = sp;
    r0 = __h18_call_00352100(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00351f3c; }
    r0 = _cfg_rd8(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r5; }
    if (!Z) { r2 = 0x40u; }
    if (Z) { goto L_00351f40; }
    r1 = r5;
    r0 = __h18_call_00352064(r0, r1, r2, r3);
L_00351f30:;
    r1 = _cfg_rd32(r6);
    r0 = r5;
    r0 = __h18_call_0035200c(r0, r1, r2, r3);
L_00351f3c:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00351f40:;
    r7 = 0x44e348u;
    r4 = 0x0u;
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00351f80; }
L_00351f54:;
    r0 = r4;
L_00351f58:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00351f3c; }
    r3 = 0x0u;
    r1 = r5;
    r2 = r3;
    r0 = r1;
    r0 = __h18_call_00352218(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00351f30;
L_00351f80:;
    /* nop/hint */
    r0 = __h18_call_0011c754(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00351f58; }
    r0 = 0x1u;
    r0 = __h18_call_0035b000(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8(r7, r0); }
    if (!Z) { r0 = __h18_call_0023a3dc(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00351f54;
    return r0;
}

// DECOMP_FUNC(0x00380b8c, 200)
extern "C" u32 engine_func_00380b8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = (r0) + (0x24u);
    r0 = engine_func_002bdbcc(r0, r1, r2, r3);
    r0 = (r4) + (0x20u);
    r0 = engine_func_002bdbcc(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = (r4) + (0x4u);
    r0 = 0x421ba4u;
    _cfg_wr32(r4, r0);
    r0 = r5;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = r4; }
    if (Z) { goto L_00380c3c; }
    r7 = (r6) + (0x4u);
    r0 = r7;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    r0 = (r6) + (0x10u);
    r0 = func_002ac408(r0, r1, r2, r3);
    r0 = r7;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    r0 = engine_func_002bb218(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x1u;
    r0 = engine_func_002bb0b4(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = engine_func_002b4d78(r0, r1, r2, r3);
    r0 = (r4) + (0x10u);
    r0 = func_001312cc(r0, r1, r2, r3);
    r0 = r5;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
L_00380c24:;
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = (r4) + (0x10u);
    r0 = func_003804c0(r0, r1, r2, r3);
    r0 = (r0) - (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00380c3c:;
    r0 = r5;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00380c24;
    return r0;
}

// DECOMP_FUNC(0x0022fbc0, 204)
extern "C" u32 camp_func_0022fbc0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = camp_func_002a0f68(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0xcu;
    r0 = SortMenu_Init(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0022fc2c; }
    r0 = 0x1cu;
    r0 = engine_func_0029e5c8(r0, r1, r2, r3);
    r0 = 0x7u;
    r0 = engine_func_0029e5c8(r0, r1, r2, r3);
    r0 = 0x3u;
    r0 = engine_func_0029e5c8(r0, r1, r2, r3);
    r0 = 0xcu;
    r0 = engine_func_0029e5c8(r0, r1, r2, r3);
    r0 = 0x10u;
    r0 = engine_func_0029e5c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { r0 = 0xfu; }
    if (Z) { r0 = engine_func_0029e5c8(r0, r1, r2, r3); }
    goto L_0022fc58;
L_0022fc2c:;
    r0 = 0xcu;
    r0 = engine_func_0029e5c8(r0, r1, r2, r3);
    r0 = 0x7u;
    /* nop */
    r0 = engine_func_0029e5c8(r0, r1, r2, r3);
    r0 = 0x10u;
    /* nop */
    r0 = engine_func_0029e5c8(r0, r1, r2, r3);
    r0 = 0xfu;
    /* nop */
    r0 = engine_func_0029e5c8(r0, r1, r2, r3);
L_0022fc58:;
    /* nop */
    r0 = camp_func_0029e48c(r0, r1, r2, r3);
    r0 = 0x5u;
    /* nop */
    r0 = script_vm_func_002b8b78(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = camp_func_0029f10c(r0, r1, r2, r3);
    r0 = 0x8u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036ed00, 208)
extern "C" u32 __h18_lift_0036ed00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036ed00");
extern "C" u32 __h18_lift_0036ed00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r6 = r0;
    r4 = 0x0u;
    r0 = r1; _cfg_logic_f(r0, N, Z);
    _cfg_wr32((sp + 0x8u), r4);
    if (Z) { goto L_0036ed84; }
    r3 = _cfg_rd32(r0);
    r12 = 0x20000004u;
    r1 = r0;
    r3 = (r12) & ~(r3); _cfg_logic_f(r3, N, Z);
    if (!Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r5 = r2;
    if (Z) { _cfg_wr32((sp + 0x8u), r0); }
    if (Z) { goto L_0036ed70; }
    r3 = _cfg_rd32((r1 + 0x1cu));
    r0 = (r1) + (0x1cu);
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r2; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036ed90; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r1) + (0x1cu);
    if (!Z) { r2 = (r3) + (r0); }
    _cfg_wr32((sp + 0x8u), r2);
L_0036ed70:;
    r2 = r5;
    r1 = r6;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bd688(r0, r1, r2, r3);
    r4 = (r4) | (r0);
L_0036ed84:;
    sp = (sp) + (0x18u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0036ed90:;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr8((sp + 0x4u), r2);
    r2 = r5;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0013f838(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    r0 = sp;
    r0 = __h18_call_002a7fc4(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { r4 = (r4) | (0x80000001u); }
    if (!Z) { _cfg_wr32((sp + 0x8u), r0); }
    if (!Z) { goto L_0036ed70; }
    goto L_0036ed84;
    return r0;
}

// DECOMP_FUNC(0x0010fed8, 212)
extern "C" u32 __h18_lift_0010fed8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0010fed8");
extern "C" u32 __h18_lift_0010fed8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c1570(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x30u);
    r5 = 0x0u;
    r4 = 0x471b94u;
    r0 = sp;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0011cde8(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r1 = _cfg_rd32(sp); }
    if (N == V) { _cfg_wr32(r4, r1); }
    r4 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0010ff7c; }
    r6 = 0x11cc44u;
    r3 = 0x4e9db8u;
    r12 = 0x5109d500u;
    _cfg_wr32((sp + 0x1cu), r6);
    r6 = 0x4u;
    _cfg_wr32((sp + 0x20u), r6);
    r6 = 0x123b9cu;
    r1 = (~(0x1u));
    r0 = 0x471b9cu;
    _cfg_wr32((sp + 0x24u), r6);
    r6 = 0x123bd4u;
    r2 = 0x11bc7cu;
    _cfg_wr32((sp + 0x28u), r6);
    r6 = 0x123bbcu;
    _cfg_wr32((sp + 0x2cu), r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r12 = (sp) + (0x8u);
    r3 = (sp) + (0x1cu);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (sp) + (0x20u);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
L_0010ff7c:;
    sp = (sp) + (0x30u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024f07c, 224)
extern "C" u32 engine_func_0024f07c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r8 = r0;
    r6 = 0x4656cau;
    r7 = 0xc8a10bf0u;
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0024f0ac; }
    r0 = engine_func_00239bec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = r7; }
    if (Z) { goto L_0024f134; }
L_0024f0ac:;
    r5 = 0x4e629cu;
    r0 = r5;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0024f0e4; }
    r0 = engine_func_00239bec(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r6 + 0x4u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { r4 = 0xc8810beau; }
    if (Z) { goto L_0024f11c; }
    r0 = 0xeu;
    r0 = func_00359700(r0, r1, r2, r3);
    r4 = r0;
L_0024f0e4:;
    r0 = _cfg_rd8((r6 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024f13c; }
    r0 = _cfg_rd8((r6 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024f12c; }
    r0 = 0x0u;
    r0 = func_0035b084(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = r0;
    if (N == V) { r0 = 0x0u; }
    if (N == V) { _cfg_wr8((r6 + 0x2u), r0); }
    if (N == V) { goto L_0024f12c; }
L_0024f11c:;
    r0 = r5;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0024f12c:;
    r0 = r5;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
L_0024f134:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0024f13c:;
    r0 = r5;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002abbb8, 228)
extern "C" u32 func_002abbb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r1 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002abc7c; }
    r5 = 0x4652a0u;
    _cfg_wr32((r0 + 0x28u), r4);
    r6 = 0xf02c0u;
    r8 = 0x8000005au;
    r0 = _cfg_rd32(r5);
    r2 = 0xbf02c1u;
    r1 = (r4) + (0x148u);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32(r0, r8);
    r0 = (r0) + (0x8u);
    r0 = func_002a1ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r7 = (r8) - (0x4u);
    r2 = 0xff02c1u;
    r0 = (r0) + (0x40u);
    _cfg_wr32(r5, r0);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32(r0, r7);
    r1 = (r4) + (0x1a8u);
    r0 = (r0) + (0x8u);
    r0 = func_002a1b4c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r6 = (r6) - (0x30u);
    r2 = 0xbf0291u;
    r0 = (r0) + (0x50u);
    _cfg_wr32(r5, r0);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32(r0, r8);
    r1 = (r4) + (0x148u);
    r0 = (r0) + (0x8u);
    r0 = func_002a1ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r2 = 0xff0291u;
    r1 = (r4) + (0x1a8u);
    r0 = (r0) + (0x40u);
    _cfg_wr32(r5, r0);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32(r0, r7);
    r0 = (r0) + (0x8u);
    r0 = func_002a1b4c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x50u);
    _cfg_wr32(r5, r0);
L_002abc7c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b25ac, 228)
extern "C" u32 __h18_lift_002b25ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b25ac");
extern "C" u32 __h18_lift_002b25ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x465120u;
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r2 = _cfg_rd32(r4);
    r1 = (r1) + (r2);
    _cfg_wr32((r0 + 0x1cu), r1);
    r0 = _cfg_rd16((r0 + 0x38u));
    r0 = (r0) & (0xffu);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (C) { goto L_002b2634; }
    r0 = r4;
    r0 = __h18_call_002b32e0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32(r4);
    r0 = (r2) + ((r0 << 2u));
    r2 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r1) + (r2);
    _cfg_wr32((r0 + 0x3cu), r1);
    r0 = r4;
    r0 = __h18_call_002b32e0(r0, r1, r2, r3);
    r3 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = _cfg_rd16((r4 + 0x4u));
    r0 = (r3) + ((r0 << 2u));
    r1 = (r2) - (r1);
    r2 = _cfg_rd32((r0 + 0x5cu));
    r1 = (r1) - (0x3cu);
    r1 = (r1) + (r2);
    _cfg_wr32((r0 + 0x5cu), r1);
L_002b2634:;
    r1 = _cfg_rd32((r5 + 0x8u));
    r2 = 0x0u;
    r0 = (r4) + (0xcu);
    r3 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b2678; }
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr32((r0 + 0x4u), r2);
L_002b2668:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd16((r0 + 0x38u));
    _cfg_wr16((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002b2678:;
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr32(r1, r0);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r2);
    goto L_002b2668;
    return r0;
}

// DECOMP_FUNC(0x00316d2c, 228)
extern "C" u32 effPolygonWind_func_00316d2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r6 = r1;
    r1 = 0xcu;
    sp = (sp) - (0x8u);
    r0 = (r0) + ((r0 << 1u));
    r5 = (r1) + ((r0 << 4u));
    r0 = 0x4102fcu;
    r1 = 0x5au;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = engine_func_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0xcu);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r0);
    r1 = _cfg_rd32((r4 + 0x8cu));
    r2 = 0x4cu;
    r5 = r0;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!C || Z) { r1 = 0x3u; }
    _cfg_wr32((r4 + 0x8cu), r1);
    _cfg_wr32(sp, r2);
    r0 = _cfg_rd32((r4 + 0x38u));
    r1 = ((r1) & 0xFFFFu);
    r2 = 0x473708u;
    r3 = 0x4u;
    r0 = ((r0) & 0xFFFFu);
    r0 = engine_func_00246b58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x4u), r0);
    if (Z) { goto L_00316de4; }
    r1 = r6;
    r0 = engine_func_002c0a24(r0, r1, r2, r3);
L_00316dcc:;
    r1 = r4;
    r0 = r5;
    r0 = engine_func_00326e04(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00316de4:;
    r0 = 0x14u;
    r0 = engine_func_0024c5dc(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x4u));
    r1 = r0;
    r0 = r2;
    r0 = engine_func_00269748(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00316dcc;
    return r0;
}

// DECOMP_FUNC(0x002cef84, 232)
extern "C" u32 engine_func_002cef84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r0 = 0x0u;
    r0 = engine_func_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r0, 0x1u, N, Z, C, V); }
    _cfg_wr32(sp, r0);
    if (Z) { goto L_002cefd8; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x64u); }
    if (!Z) { _cfg_wr32(sp, r0); }
L_002cefc0:;
    r2 = 0x4u;
    r1 = sp;
    r0 = 0xau;
    r0 = AsdSequence_func_002c59b8(r0, r1, r2, r3);
    r0 = 0x1u;
L_002cefd4:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002cefd8:;
    r4 = 0x44df80u;
    r5 = 0x0u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002cf004; }
    r0 = 0x8u;
    r0 = AsdMemory_func_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8(r0, r5); }
    if (!Z) { _cfg_wr32((r0 + 0x4u), r5); }
    _cfg_wr32(r4, r0);
L_002cf004:;
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002cefd4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002cf034; }
    r0 = 0x8u;
    r0 = AsdMemory_func_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8(r0, r5); }
    if (!Z) { _cfg_wr32((r0 + 0x4u), r5); }
    _cfg_wr32(r4, r0);
L_002cf034:;
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002cf060; }
    r0 = 0x8u;
    r0 = AsdMemory_func_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8(r0, r5); }
    if (!Z) { _cfg_wr32((r0 + 0x4u), r5); }
    _cfg_wr32(r4, r0);
L_002cf060:;
    _cfg_wr8(r0, r5);
    goto L_002cefc0;
    return r0;
}

// DECOMP_FUNC(0x0030b6a8, 232)
extern "C" u32 engine_func_0030b6a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x2u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = script_vm_func_0027eb98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r7 = r0;
    r8 = 0x1u;
    if (Z) { goto L_0030b74c; }
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r3 = ((r5) >= 32u ? 0u : ((r8) << ((r5) & 31u)));
    r2 = (r0) + ((r1 << 2u));
    r1 = r7;
    r0 = 0x0u;
    _cfg_wr32(sp, r8);
    r0 = battle_func_00246f90(r0, r1, r2, r3);
    r0 = 0x0u;
    r2 = 0x10001bdu;
    r3 = r0;
    r1 = r7;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = battle_func_00250800(r0, r1, r2, r3);
L_0030b740:;
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0030b74c:;
    /* nop */
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r3 = ((r5) >= 32u ? 0u : ((r8) << ((r5) & 31u)));
    r2 = (r0) + ((r1 << 2u));
    r1 = r7;
    r0 = 0x0u;
    r0 = battle_func_00246ea4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0030b740;
    return r0;
}

// DECOMP_FUNC(0x0031d520, 232)
extern "C" u32 effPolygonWind_func_0031d520(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r6 = r1;
    r1 = 0xcu;
    sp = (sp) - (0x8u);
    r0 = (r0) + ((r0 << 1u));
    r5 = (r1) + ((r0 << 4u));
    r1 = 0x22eu;
    r0 = 0x4102fcu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = engine_func_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0xcu);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r0);
    r1 = _cfg_rd32((r4 + 0x8cu));
    r2 = 0x4cu;
    r5 = r0;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!C || Z) { r1 = 0x3u; }
    _cfg_wr32((r4 + 0x8cu), r1);
    _cfg_wr32(sp, r2);
    r0 = _cfg_rd32((r4 + 0x38u));
    r1 = ((r1) & 0xFFFFu);
    r2 = 0x473708u;
    r3 = 0x4u;
    r0 = ((r0) & 0xFFFFu);
    r0 = engine_func_00246b58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x4u), r0);
    if (Z) { goto L_0031d5d8; }
    r1 = r6;
    r0 = engine_func_002c0a24(r0, r1, r2, r3);
L_0031d5c0:;
    r1 = r4;
    r0 = r5;
    r0 = engine_func_0032814c(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0031d5d8:;
    r0 = 0x14u;
    r0 = engine_func_0024c5dc(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x4u));
    r1 = r0;
    r0 = r2;
    r0 = engine_func_00269748(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0031d5c0;
    return r0;
}

// DECOMP_FUNC(0x00316c24, 236)
extern "C" u32 effPolygonWind_func_00316c24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r6 = r1;
    r1 = 0xcu;
    sp = (sp) - (0x8u);
    r2 = (r0) + ((r0 << 1u));
    r0 = (r2) + ((r0 << 3u));
    r5 = (r1) + ((r0 << 2u));
    r1 = 0x411u;
    r0 = 0x4102fcu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = engine_func_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0xcu);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r0);
    r1 = _cfg_rd32((r4 + 0x8cu));
    r2 = 0x4cu;
    r5 = r0;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!C || Z) { r1 = 0x3u; }
    _cfg_wr32((r4 + 0x8cu), r1);
    _cfg_wr32(sp, r2);
    r0 = _cfg_rd32((r4 + 0x38u));
    r1 = ((r1) & 0xFFFFu);
    r2 = 0x473708u;
    r3 = 0x4u;
    r0 = ((r0) & 0xFFFFu);
    r0 = engine_func_00246b58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x4u), r0);
    if (Z) { goto L_00316ce0; }
    r1 = r6;
    r0 = engine_func_002c0a24(r0, r1, r2, r3);
L_00316cc8:;
    r1 = r4;
    r0 = r5;
    r0 = engine_func_00326bcc(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00316ce0:;
    r0 = 0x14u;
    r0 = engine_func_0024c5dc(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x4u));
    r1 = r0;
    r0 = r2;
    r0 = engine_func_00269748(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00316cc8;
    return r0;
}

// DECOMP_FUNC(0x002f7758, 240)
extern "C" u32 ui_func_002f7758(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x28u);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = script_vm_func_0027eb98(r0, r1, r2, r3);
    r7 = r0;
    r5 = 0x3e0u;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = r6;
    r0 = ui_func_00282b94(r0, r1, r2, r3);
    r0 = (r0) + (0x100u);
    r1 = 0x51eb851fu;
    r0 = _cfg_rd16s((r0 + 0xb6u));
    r0 = (r0) * (r4);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 5u)) >= 32u ? 31u : (_cfg_asr32(r0, 5u)));
    r4 = _cfg_sub_f(r1, _cfg_asr32(r0, 31u), N, Z, C, V);
    if (Z) { r4 = (~(0x0u)); }
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r6) + ((r6 << 2u));
    r0 = _cfg_rd32(r0);
    r2 = (r1) + ((r6 << 6u));
    r8 = 0x0u;
    r3 = (sp) + (0x18u);
    r1 = 0x9u;
    _cfg_wr32((sp + 0x14u), r8);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r2 = (r0) + ((r2 << 2u));
    r0 = (~(0x0u));
    r12 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x20u), r8);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r4);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r8);
    }
    r3 = r8;
    r1 = r7;
    r0 = r8;
    r0 = battle_func_0027e1a0(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x10001c1u;
    r1 = r7;
    r0 = r3;
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = battle_func_00250800(r0, r1, r2, r3);
    sp = (sp) + (0x28u);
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

// DECOMP_FUNC(0x003f6b50, 240)
extern "C" u32 func_003f6b50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = r2;
    r0 = func_00225dac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xeu; }
    if (Z) { goto L_003f6ba8; }
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003f6bac; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_003f6c1c; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_003f6bac; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!Z) { r0 = 0x7u; }
    if (!Z) { goto L_003f6ba8; }
    r1 = 0x2u;
    _cfg_wr32(r4, r1);
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r4 + 0x4u), r0);
L_003f6ba4:;
    r0 = 0x0u;
L_003f6ba8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003f6bac:;
    r1 = 0x0u;
    _cfg_wr32(r4, r1);
    r2 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r4 + 0x4u), r2);
    r2 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((r4 + 0xcu), r2);
    r2 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32((r4 + 0x10u), r2);
    r2 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((r4 + 0x14u), r2);
    r2 = _cfg_rd32((r0 + 0x28u));
    _cfg_wr32((r4 + 0x18u), r2);
    r2 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr32((r4 + 0x1cu), r2);
    r2 = _cfg_rd32((r0 + 0x30u));
    _cfg_wr32((r4 + 0x20u), r2);
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { goto L_003f6c08; }
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = (r4 + 0x8u);
    _cfg_wr32((r4 + 0x1cu), r1);
    goto L_003f6ba4;
L_003f6c08:;
    r1 = _cfg_rd32((r0 + 0x34u));
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32((r0 + 0x38u));
    _cfg_wr32((r4 + 0x24u), r0);
    goto L_003f6ba4;
L_003f6c1c:;
    r1 = 0x1u;
    _cfg_wr32(r4, r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r4 + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32((r4 + 0xcu), r0);
    goto L_003f6ba4;
    return r0;
}

// DECOMP_FUNC(0x0014faf0, 248)
extern "C" u32 engine_func_0014faf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[276];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 276));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r6 = r1;
    r5 = r0;
    r1 = _cfg_rd8((r0 + 0xcu));
    r0 = 0xe0e0abeeu;
    sp = (sp) - (0x24u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r7 = r2;
    r4 = r3;
    if (Z) { goto L_0014fbc8; }
    r1 = _cfg_rd8((r5 + 0xeu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x820abf9u; }
    if (!Z) { goto L_0014fbc8; }
    r1 = _cfg_rd8((r5 + 0x30u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0014fbc8; }
    r1 = 0x0u;
    r0 = (r5) + (0x48u);
    r0 = engine_func_002c541c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r5) + (0x40u);
    r0 = engine_func_002c541c(r0, r1, r2, r3);
    r3 = 0x4u;
    _cfg_wr32((sp + 0x10u), r3);
    r3 = 0x1558e8u;
    r1 = 0x0u;
    _cfg_wr32((sp + 0x20u), r1);
    _cfg_wr32((sp + 0x14u), r3);
    r3 = 0x152508u;
    _cfg_wr32((sp + 0xcu), r1);
    r0 = (r6) + (r7);
    _cfg_wr32((sp + 0x18u), r3);
    r3 = 0x1524fcu;
    r12 = (r5) + (0x18u);
    r2 = 0x15330cu;
    _cfg_wr32((sp + 0x1cu), r3);
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = (sp) + (0x20u);
    r1 = (sp) + (0x10u);
    r0 = r12;
    r0 = nn_sdk_func_002bce50(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) & (0x7e00000u);
    (void)_cfg_sub_f(r0, 0x600000u, N, Z, C, V);
    if (Z) { goto L_0014fbb8; }
    r1 = (((r4 >> 31u)) >= 32u ? 0u : ((r1) >> (((r4 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    r0 = r4;
    if (!Z) { r0 = engine_func_002c5468(r0, r1, r2, r3); }
L_0014fbb8:;
    r1 = (((r4 >> 31u)) >= 32u ? 0u : ((r1) >> (((r4 >> 31u)) & 31u)));
    r1 = (r1) ^ (0x1u);
    r0 = r4;
    _cfg_wr8((r5 + 0xeu), r1);
L_0014fbc8:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a8730, 252)
extern "C" u32 __h18_lift_002a8730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a8730");
extern "C" u32 __h18_lift_002a8730(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    r12 = (r2) - (0x1u);
    r2 = 0x51eb851fu;
    r0 = (r0) - (0x7d0u);
    if (Z || (N != V)) { r3 = (r1) + (0x9u); }
    if (!Z && (N == V)) { r3 = (r1) - (0x3u); }
    if (Z || (N != V)) { r0 = (r0) - (0x1u); }
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    if (N == V) { goto L_002a87a0; }
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r5 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r4 = (~(0x18u));
    r5 = _cfg_asr32(r1, 7u);
    r5 = (r5) - (_cfg_asr32(r1, 31u));
    r4 = (r5) * (r4);
    r4 = _cfg_add_f(r0, (r4 << 4u), N, Z, C, V);
    if (Z) { goto L_002a8814; }
    r6 = _cfg_asr32(r1, 5u);
    r5 = (~(0x18u));
    r1 = (r6) - (_cfg_asr32(r1, 31u));
    r4 = r0;
    r1 = (r1) * (r5);
    r1 = _cfg_add_f(r0, (r1 << 2u), N, Z, C, V);
    if (Z) { goto L_002a87a0; }
    _cfg_logic_f((r4) & (0x3u), N, Z);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_002a8814; }
L_002a87a0:;
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r4 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r3 = (r3) + ((r3 << 4u));
    r4 = 0x66666667u;
    r3 = (r3) + ((r3 << 3u));
    r7 = (r3) + (0x2u);
    r3 = _cfg_asr32(r2, 5u);
    r6 = 0x23ab1u;
    r3 = (r3) - (_cfg_asr32(r2, 31u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r4)) * static_cast<s64>(static_cast<s32>(r7))); r2 = static_cast<u32>(_p); r4 = static_cast<u32>(_p >> 32); }
    r5 = (~(0x18u));
    r2 = (r3) * (r6);
    r3 = (r3) * (r5);
    r5 = 0x5b5u;
    r0 = (r0) + ((r3 << 2u));
    r3 = _cfg_asr32(r2, 31u);
    r0 = (r0) * (r5);
    r5 = (r2) + ((r3 >> 30u));
    r2 = _cfg_asr32(r4, 1u);
    r5 = _cfg_asr32(r5, 2u);
    r3 = _cfg_asr32(r0, 31u);
    r2 = (r2) - (_cfg_asr32(r4, 31u));
    r0 = (r0) + ((r3 >> 30u));
    r0 = (r5) + (_cfg_asr32(r0, 2u));
    r0 = (r0) + (r2);
    r0 = (r0) + (r12);
    r0 = (r0) + (r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r0) + (0x3bu);
    return r0;
L_002a8814:;
    r1 = 0x1u;
    goto L_002a87a0;
    return r0;
}

// DECOMP_FUNC(0x001245f0, 260)
extern "C" u32 __h18_lift_001245f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001245f0");
extern "C" u32 __h18_lift_001245f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x465120u;
    r4 = _cfg_rd32((r0 - 0x4u));
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) - (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r2 = _cfg_rd32(r4);
    r1 = (r1) - (r2);
    _cfg_wr32((r0 + 0x1cu), r1);
    r0 = _cfg_rd16((r4 + 0x8u));
    r0 = (r0) & (0xffu);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (C) { goto L_00124678; }
    r0 = r4;
    r0 = __h18_call_002b32e0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32(r4);
    r0 = (r2) + ((r0 << 2u));
    r2 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r2) - (r1);
    _cfg_wr32((r0 + 0x3cu), r1);
    r0 = r4;
    r0 = __h18_call_002b32e0(r0, r1, r2, r3);
    r3 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd32(r4);
    r1 = _cfg_rd16((r4 + 0x4u));
    r0 = (r3) + ((r0 << 2u));
    r1 = (r2) - (r1);
    r2 = _cfg_rd32((r0 + 0x5cu));
    r1 = (r2) - (r1);
    r1 = (r1) + (0x3cu);
    _cfg_wr32((r0 + 0x5cu), r1);
L_00124678:;
    r2 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x0u;
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001246cc; }
    r3 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd32((r5 + 0x8u)); }
    if (Z) { _cfg_wr32((r3 + 0x4u), r2); }
    if (Z) { r2 = _cfg_rd32(r0); }
    if (Z) { _cfg_wr32((r2 + 0x4u), r1); }
    if (!Z) { _cfg_wr32((r2 + 0x4u), r3); }
    if (!Z) { { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); } }
    if (!Z) { _cfg_wr32(r3, r2); }
L_001246b0:;
    r2 = _cfg_rd32((r5 + 0x8u));
    r3 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x8u), r1); }
    r0 = r4;
    _cfg_wr16((r4 + 0x8u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001246cc:;
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r5 + 0x8u)); }
    if (!Z) { _cfg_wr32(r3, r2); }
    if (!Z) { r2 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { r2 = _cfg_rd32((r5 + 0x8u)); }
    if (Z) { _cfg_wr32((r2 + 0x4u), r1); }
    _cfg_wr32(r2, r1);
    goto L_001246b0;
    return r0;
}

// DECOMP_FUNC(0x00220234, 264)
extern "C" u32 __h18_lift_00220234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00220234");
extern "C" u32 __h18_lift_00220234(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[624];
    _cfg_zero_sp(sp_buf, 624u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 624));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    sp = (sp) - (0x1f0u);
    r0 = r1;
    r5 = r2;
    r2 = 0x1u;
    r1 = sp;
    r0 = __h18_call_00254ac4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220298; }
    r6 = 0x0u;
    r0 = __h18_call_002adb14(r0, r1, r2, r3);
    r3 = r6;
    r2 = r5;
    r0 = sp;
    r0 = __h18_call_002ada98(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r1 = (r5) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r5;
    if (!N) { goto L_002202b0; }
    r0 = __h18_call_00254a64(r0, r1, r2, r3);
    sp = (sp) + (0x1f0u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00220298:;
    r0 = 0xe0e046bcu;
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f0u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002202b0:;
    r6 = 0x0u;
    _cfg_wr32((r4 + 0x14u), r6);
    _cfg_wr32((r4 + 0x18u), r6);
    _cfg_wr32((r4 + 0xcu), r6);
    r1 = sp;
    r0 = (r4) + (0x8u);
    r2 = 0x2u;
    _cfg_wr32((r4 + 0x10u), r6);
    r0 = __h18_call_002bb8e4(r0, r1, r2, r3);
    r5 = r0;
    /* nop */
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r1 = (r5) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r5;
    if (!N) { goto L_00220320; }
    r0 = __h18_call_00254a64(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00220314; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_00220314:;
    sp = (sp) + (0x1f0u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00220320:;
    r0 = 0x0u;
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f0u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f7a90, 268)
extern "C" u32 ui_func_002f7a90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x58u);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = script_vm_func_0027eb98(r0, r1, r2, r3);
    r7 = r0;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = func_00250960(r0, r1, r2, r3);
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r4 = 0x1b6u;
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd16s((r0 + r4));
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r5 = 0x1b4u;
    r0 = _cfg_rd32(r0);
    r5 = _cfg_rd16s((r0 + r5));
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = r0;
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r0 = 0x1u;
    r2 = _cfg_rd32(r1);
    r1 = (sp) + (0x48u);
    r8 = 0x0u;
    _cfg_wr32((sp + 0x44u), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0x50u), r0);
    _cfg_wr32((sp + 0x34u), r8);
    _cfg_wr32((sp + 0x38u), r8);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = (sp) + (0x24u);
    r3 = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x2cu), r8);
    _cfg_wr32((sp + 0x30u), r8);
    r1 = (~(0x0u));
    _cfg_wr32((sp + 0x14u), r8);
    _cfg_wr32((sp + 0x18u), r8);
    _cfg_wr32((sp + 0x1cu), r8);
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x20u), r8);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = r3;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = r7;
    r0 = battle_func_002553ec(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x10001b5u;
    r1 = r7;
    r0 = r3;
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = battle_func_00250800(r0, r1, r2, r3);
    sp = (sp) + (0x58u);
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

// DECOMP_FUNC(0x002a31a8, 276)
extern "C" u32 __h18_lift_002a31a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a31a8");
extern "C" u32 __h18_lift_002a31a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x4000u);
    r6 = (r6) + (0x520u);
    r4 = r0;
    r2 = _cfg_rd32(r6);
    sp = (sp) - (0x14u);
    r5 = r1;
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
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r4);
    r9 = 0x0u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_002a3240; }
    r2 = ((r0 << 3u)) - (r0);
    r0 = (r2) + ((r0 << 4u));
    r1 = r5;
    r0 = (r4) + ((r0 << 3u));
    r7 = (r0) + (0xcu);
    r2 = 0xb8u;
    r0 = r7;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = r0;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    if (N == V) { _cfg_wr32((r4 + 0x4u), r9); }
    r4 = r7;
    goto L_002a3294;
L_002a3240:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = ((r1 << 3u)) - (r1);
    r1 = (r2) + ((r1 << 4u));
    r2 = ((r0 << 3u)) - (r0);
    r0 = (r2) + ((r0 << 4u));
    r1 = (r4) + ((r1 << 3u));
    r0 = (r4) + ((r0 << 3u));
    r8 = (r1) + (0xcu);
    r7 = (r0) + (0xcu);
    r1 = r5;
    r2 = 0xb8u;
    r0 = r7;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    _cfg_wr32((r4 + 0x4u), r0);
    if (N == V) { _cfg_wr32((r4 + 0x4u), r9); }
    r4 = r7;
    _cfg_wr32((r8 + 0xb0u), r7);
L_002a3294:;
    r1 = _cfg_rd32(r6);
    r2 = 0x1u;
    r0 = sp;
    r0 = __h18_call_002c5450(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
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

// DECOMP_FUNC(0x0023f1d0, 288)
extern "C" u32 camp_func_0023f1d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = script_vm_func_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0023f1f8; }
    r0 = 0x1u;
    r0 = script_vm_func_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0023f200; }
L_0023f1f8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0023f200:;
    /* nop */
    r0 = CommonBg_func_00289b4c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = ButtonHelp_Init(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = script_vm_func_00289ae8(r0, r1, r2, r3);
    r0 = 0xa9u;
    /* nop */
    r0 = script_vm_func_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = scrScriptProcess_func_002972f8(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = script_vm_func_002971e4(r0, r1, r2, r3);
    r0 = 0x7u;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_0023f274; }
L_0023f26c:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0023f274:;
    /* nop */
    r0 = script_vm_func_00291be8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = script_vm_func_00291a5c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { goto L_0023f2cc; }
    r1 = 0x4978u;
    r1 = _cfg_rd32((r1 + r0));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0023f2cc; }
    r0 = 0x8u;
    _cfg_wr32(r4, r0);
    r0 = r4;
    r0 = engine_func_0023eec0(r0, r1, r2, r3);
    r1 = r0;
    /* nop */
    goto L_0023f26c;
L_0023f2cc:;
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0x178u);
    r3 = 0x1u;
    r2 = 0x9u;
    _cfg_wr32(r0, r3);
    r1 = (~(0x0u));
    _cfg_wr32(r4, r2);
    goto L_0023f26c;
    return r0;
}

// DECOMP_FUNC(0x00206a1c, 292)
extern "C" u32 ui_func_00206a1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x254u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r4) + (0x1c4u); }
    if (!Z && (N == V)) { r0 = ui_func_002bf9f0(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x254u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00206b30; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_00206a5c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00206ac0; }
    goto L_00206b30;
L_00206a5c:;
    r0 = (r4) + (0x20u);
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00206b30; }
    r0 = (r4) + (0xacu);
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00206b30; }
    r0 = (r4) + (0x138u);
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00206b30; }
    r1 = 0x3u;
    r0 = (r4) + (0x20u);
    r0 = camp_func_002bf030(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = (r4) + (0xacu);
    r0 = camp_func_002bf030(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x254u), r0);
    _cfg_wr32((r4 + 0x250u), r5);
    goto L_00206b30;
L_00206ac0:;
    r0 = (r4) + (0x20u);
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0xacu);
    /* nop */
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x20u);
    /* nop */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00206b30; }
    r0 = (r4) + (0xacu);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00206b30; }
    r1 = 0x0u;
    r0 = (r4) + (0x20u);
    _cfg_wr8((r0 + 0x85u), r1);
    r1 = 0x0u;
    r0 = (r4) + (0xacu);
    _cfg_wr8((r0 + 0x85u), r1);
    r1 = 0x0u;
    r0 = (r4) + (0x138u);
    _cfg_wr8((r0 + 0x85u), r1);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x254u), r0);
    _cfg_wr32((r4 + 0x250u), r5);
L_00206b30:;
    r0 = _cfg_rd32((r4 + 0x250u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x250u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013f838, 296)
extern "C" u32 __h18_lift_0013f838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013f838");
extern "C" u32 __h18_lift_0013f838(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r7 = r0;
    r8 = r2;
    r0 = _cfg_rd32((r1 + 0x18u));
    r1 = (r1 + 0x18u);
    r10 = 0x0u;
    r4 = r10;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0) + (r1); }
    r0 = _cfg_rd32((r2 + 0x28u));
    r2 = (r2 + 0x28u);
    if (Z) { r6 = r4; }
    sp = (sp) - (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    r9 = sp;
    _cfg_wr32(sp, r0);
    if (Z) { goto L_0013f8bc; }
    r0 = r6;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r6;
    r0 = r9;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f8bc; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r1); }
    goto L_0013f8c0;
L_0013f8bc:;
    r0 = 0x0u;
L_0013f8c0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f934; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20000004u;
    r6 = 0x1u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (Z) { r1 = r0; }
    if (!Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f950; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r2 = r8;
    r0 = (sp) + (0x8u);
    _cfg_wr8((sp + 0x4u), r10);
    r0 = __h18_lift_0013f838(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = sp;
    r0 = __h18_call_002a7fc4(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f934; }
    r1 = _cfg_rd32(sp);
    r0 = (r5) + (0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) - (r0); }
    if (Z) { _cfg_wr32(r0, r10); }
    if (!Z) { _cfg_wr32(r0, r1); }
L_0013f930:;
    r4 = r6;
L_0013f934:;
    r0 = _cfg_rd32((r5 + 0x1cu));
    r5 = (r5 + 0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r10 = (r0) + (r5); }
    _cfg_wr32(r7, r10);
    _cfg_wr8((r7 + 0x4u), r4);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0013f950:;
    r1 = (r5) + (0x1cu);
    r0 = (r0) - (r1);
    _cfg_wr32((r5 + 0x1cu), r0);
    goto L_0013f930;
    return r0;
}

// DECOMP_FUNC(0x0014afc8, 296)
extern "C" u32 __h18_lift_0014afc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014afc8");
extern "C" u32 __h18_lift_0014afc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r7 = r0;
    r8 = r2;
    r0 = _cfg_rd32((r1 + 0x18u));
    r1 = (r1 + 0x18u);
    r10 = 0x0u;
    r4 = r10;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0) + (r1); }
    r0 = _cfg_rd32((r2 + 0x40u));
    r2 = (r2 + 0x40u);
    if (Z) { r6 = r4; }
    sp = (sp) - (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    r9 = sp;
    _cfg_wr32(sp, r0);
    if (Z) { goto L_0014b04c; }
    r0 = r6;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r6;
    r0 = r9;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014b04c; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r1); }
    goto L_0014b050;
L_0014b04c:;
    r0 = 0x0u;
L_0014b050:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014b0c4; }
    r1 = _cfg_rd32(r0);
    r2 = 0x80000001u;
    r6 = 0x1u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (Z) { r1 = r0; }
    if (!Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014b0e0; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r2 = r8;
    r0 = (sp) + (0x8u);
    _cfg_wr8((sp + 0x4u), r10);
    r0 = __h18_lift_0014afc8(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = sp;
    r0 = __h18_call_002a7fc4(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014b0c4; }
    r1 = _cfg_rd32(sp);
    r0 = (r5) + (0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) - (r0); }
    if (Z) { _cfg_wr32(r0, r10); }
    if (!Z) { _cfg_wr32(r0, r1); }
L_0014b0c0:;
    r4 = r6;
L_0014b0c4:;
    r0 = _cfg_rd32((r5 + 0x1cu));
    r5 = (r5 + 0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r10 = (r0) + (r5); }
    _cfg_wr32(r7, r10);
    _cfg_wr8((r7 + 0x4u), r4);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0014b0e0:;
    r1 = (r5) + (0x1cu);
    r0 = (r0) - (r1);
    _cfg_wr32((r5 + 0x1cu), r0);
    goto L_0014b0c0;
    return r0;
}

// DECOMP_FUNC(0x0030b840, 300)
extern "C" u32 __h18_lift_0030b840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030b840");
extern "C" u32 __h18_lift_0030b840(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x435d48u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    r9 = 0x435d18u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030b888; }
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_00245678(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030b950; }
L_0030b888:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = sp;
    r8 = 0x0u;
    if (Z) { goto L_0030b94c; }
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32((sp + 0x8u), r8);
    if (N != V) { r1 = 0x400474u; }
    if (N == V) { r1 = 0x400480u; }
    r5 = 0x1u;
    _cfg_wr32((sp + 0xcu), r8);
    _cfg_wr32((sp + 0x10u), r8);
    _cfg_wr32((sp + 0x14u), r8);
    _cfg_wr32((sp + 0x18u), r8);
    _cfg_wr32((sp + 0x1cu), r8);
    r0 = __h18_call_0024565c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r3 = 0x0u;
    r2 = r5;
    r1 = sp;
    r0 = __h18_call_00245630(r0, r1, r2, r3);
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (~(0x0u));
    r5 = _cfg_rd32(r0);
    _cfg_wr32((sp + 0x8u), r1);
    r3 = r7;
    r2 = r5;
    r1 = r6;
    r0 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_0024558c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r9);
    r0 = _cfg_rd16s((r5 + 0x62u));
    r3 = 0x0u;
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0xfcu);
    r2 = _cfg_rd32(r1);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_001b1944(r0, r1, r2, r3);
L_0030b94c:;
    r0 = 0x1u;
L_0030b950:;
    sp = (sp) + (0x24u);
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

// DECOMP_FUNC(0x002cdb6c, 304)
extern "C" u32 __h18_lift_002cdb6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cdb6c");
extern "C" u32 __h18_lift_002cdb6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = 0x44d180u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    r4 = 0x1u;
    _cfg_wr32(sp, r0);
    if (!Z) { goto L_002cdb98; }
    r0 = 0x2u;
    _cfg_wr8((r5 + 0x1u), r4);
    _cfg_wr32(sp, r0);
L_002cdb98:;
    r0 = 0x1u;
    r0 = __h18_call_0028df3c(r0, r1, r2, r3);
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002cdbd4; }
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_002cdbc4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0033fa2c(r0, r1, r2, r3); }
L_002cdbc4:;
    r1 = 0x4u;
    r0 = sp;
    r0 = __h18_call_001d374c(r0, r1, r2, r3);
    _cfg_wr8(r5, r4);
L_002cdbd4:;
    r4 = _cfg_rd32((r5 + 0x4u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cdc18; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002cdc30; }
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cdc30; }
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cdc18; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r6);
L_002cdc18:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002cdc38; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002cdc6c; }
    goto L_002cdc58;
L_002cdc30:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002cdc38:;
    /* nop */
    r0 = __h18_call_002891c8(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x33u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002cdc6c;
L_002cdc58:;
    /* nop */
    r0 = __h18_call_0024bd4c(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x33u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
L_002cdc6c:;
    r0 = (~(0x0u));
    _cfg_wr8(r5, r6);
    r0 = __h18_call_0028df3c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cdc90; }
    r0 = 0x90u;
    _cfg_wr8((r5 + 0x1u), r6);
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_002cdc90:;
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fc728, 316)
extern "C" u32 camp_func_002fc728(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x100u);
    r0 = _cfg_rd8((r0 + 0x126u));
    r7 = 0x1u;
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fc838; }
    _cfg_wr8((r4 + 0x126u), r6);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x4cu;
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0x13cu));
    r12 = _cfg_rd32((r4 + 0x134u));
    r8 = _cfg_rd32((r4 + 0x148u));
    r2 = _cfg_rd8((r4 + 0x123u));
    r3 = (r3) + (r12);
    r1 = _cfg_rd16s((r5 + 0x20u));
    r0 = _cfg_rd32((r4 + 0x8u));
    r3 = (r3) + (r8);
    r0 = camp_func_002bd4a4(r0, r1, r2, r3);
    r0 = camp_func_002599f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = camp_func_002599bc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002fc7a4; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x14u;
    r0 = (r0) + (0x38u);
    r0 = camp_func_002c3b44(r0, r1, r2, r3);
L_002fc7a4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r4 + 0xacu));
    r0 = camp_func_0026f474(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = camp_func_0026f174(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    /* nop */
    r0 = camp_func_00259818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x1u;
    r0 = camp_func_0026fa70(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x11cu));
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x100u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x6u; }
    if (!Z) { r0 = 0x3u; }
    _cfg_wr32((r4 + 0x104u), r0);
    r2 = _cfg_rd16((r5 + 0x20u));
    r0 = 0x2u;
    r1 = 0x5u;
    _cfg_wr32((r4 + 0x114u), r0);
    _cfg_wr32((r4 + 0x110u), r1);
    _cfg_wr32((r4 + 0x48u), r6);
    _cfg_wr8((r4 + 0x4cu), r6);
    _cfg_wr32((r4 + 0x5cu), r6);
    _cfg_wr8((r4 + 0x60u), r6);
    _cfg_wr32((r4 + 0x70u), r6);
    _cfg_wr8((r4 + 0x74u), r6);
    _cfg_wr32((r4 + 0x20u), r6);
    _cfg_wr8((r4 + 0x24u), r6);
    _cfg_wr32((r4 + 0x34u), r6);
    _cfg_wr8((r4 + 0x38u), r6);
    r6 = r0;
    _cfg_wr8((r4 + 0x128u), r7);
L_002fc838:;
    /* nop */
    r0 = func_0020194c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002fc85c; }
    r0 = camp_func_0028a580(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x126u), r7); }
    if (Z) { goto L_002fc860; }
L_002fc85c:;
    r0 = r6;
L_002fc860:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00312634, 316)
extern "C" u32 __h18_lift_00312634(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00312634");
extern "C" u32 __h18_lift_00312634(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x435d48u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    r9 = 0x435d18u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00312688; }
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_00245678(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00312754; }
L_00312688:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = sp;
    r8 = 0x0u;
    if (Z) { goto L_00312750; }
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32((sp + 0x8u), r8);
    if (N != V) { r1 = 0x400474u; }
    if (N == V) { r1 = 0x400480u; }
    r6 = 0x0u;
    _cfg_wr32((sp + 0xcu), r8);
    _cfg_wr32((sp + 0x10u), r8);
    _cfg_wr32((sp + 0x14u), r8);
    _cfg_wr32((sp + 0x18u), r8);
    _cfg_wr32((sp + 0x1cu), r8);
    r0 = __h18_call_0024565c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r3 = 0x0u;
    r2 = r6;
    r1 = sp;
    r0 = __h18_call_00245630(r0, r1, r2, r3);
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r2 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (~(0x0u));
    r2 = (r2) + ((r4 << 6u));
    _cfg_wr32((sp + 0x8u), r1);
    r2 = (r0) + ((r2 << 2u));
    r3 = r7;
    r1 = r6;
    r0 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_0024558c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r3 = 0x0u;
    r1 = r6;
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0xfcu);
    r2 = _cfg_rd32(r0);
    r0 = r5;
    _cfg_wr32(sp, r4);
    _cfg_wr32((sp + 0x4u), r4);
    r0 = __h18_call_001b1944(r0, r1, r2, r3);
L_00312750:;
    r0 = 0x1u;
L_00312754:;
    sp = (sp) + (0x24u);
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

// DECOMP_FUNC(0x002f7dd4, 324)
extern "C" u32 camp_func_002f7dd4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = ((r0) & 0xFFFFu);
    r0 = 0x2u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = script_vm_func_0027eb98(r0, r1, r2, r3);
    r10 = 0x10001bdu;
    (void)_cfg_sub_f(r5, 0x6du, N, Z, C, V);
    r7 = r0;
    r8 = 0x0u;
    r9 = 0x1u;
    if (N == V) { goto L_002f7e7c; }
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r5) + ((r5 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r5 << 6u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r2 = (r0) + ((r1 << 2u));
    if (Z) { goto L_002f7e60; }
    r3 = ((r4) >= 32u ? 0u : ((r9) << ((r4) & 31u)));
    r1 = r7;
    r0 = 0x0u;
    _cfg_wr32(sp, r9);
    r0 = battle_func_00246f90(r0, r1, r2, r3);
    goto L_002f7ec8;
L_002f7e60:;
    r3 = ((r4) >= 32u ? 0u : ((r9) << ((r4) & 31u)));
    r1 = r7;
    r0 = 0x0u;
    r0 = battle_func_00246ea4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002f7f04;
L_002f7e7c:;
    r0 = (r5) - (0x6du);
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = r0;
    if (Z) { goto L_002f7ef4; }
    r1 = r4;
    r0 = battle_func_0026e88c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002f7ec8; }
    r1 = 0x4u;
    r0 = r5;
    r0 = camp_func_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002f7ec8; }
    r1 = 0x10u;
    r0 = r5;
    r0 = camp_func_00263194(r0, r1, r2, r3);
L_002f7ec8:;
    r3 = 0x0u;
    r2 = r10;
    r1 = r7;
    r0 = r3;
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = battle_func_00250800(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002f7f04;
L_002f7ef4:;
    r0 = ((r4) >= 32u ? 0u : ((r9) << ((r4) & 31u)));
    r1 = ((r0) & 0xFFFFu);
    r0 = r5;
    r0 = camp_func_00263194(r0, r1, r2, r3);
L_002f7f04:;
    sp = (sp) + (0x10u);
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
    return r0;
}

// DECOMP_FUNC(0x00361888, 324)
extern "C" u32 __h18_lift_00361888(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_00361888");
extern "C" u32 __h18_lift_00361888(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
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
    sp = (sp) - (0x1cu);
    r4 = (sp) + (0x4cu);
    r10 = r0;
    r6 = 0x0u;
    r12 = 0x44e368u;
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r8 = r2;
    _cfg_wr32((sp + 0x10u), r6);
    _cfg_wr32((sp + 0x14u), r6);
    r4 = _cfg_rd32(r12);
    r5 = r1;
    r1 = _cfg_rd32((sp + 0x48u));
    r2 = _cfg_rd32((sp + 0x44u));
    r9 = r3;
    r3 = _cfg_rd32((sp + 0x40u));
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r0);
    r2 = r9;
    r1 = r8;
    r0 = r5;
    r0 = __h18_call_0036154c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003619ac; }
    r0 = 0x401u;
    r0 = __h18_call_002a83d0(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = 0xc8a0cffcu; }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = _cfg_rd32((r5 + 0x130u)); }
    r11 = 0x4d4618u;
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036193c; }
    r0 = 0x3u;
    r3 = r0;
    _cfg_wr32(sp, r0);
    r0 = 0x4d4618u;
    r2 = r9;
    r1 = r8;
    r0 = __h18_call_0035771c(r0, r1, r2, r3);
    r4 = _cfg_rd32((r11 + 0x14u));
L_0036193c:;
    r8 = 0x44e7d0u;
    r0 = _cfg_rd32((r5 + 0x18u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { _cfg_wr32(r8, r7); }
    if (!Z) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00361960; }
    r0 = 0x361a08u;
    r1 = 0x0u;
    r0 = __h18_call_00361ac8(r0, r1, r2, r3);
L_00361960:;
    r2 = 0x400u;
    r3 = r4;
    r1 = r5;
    r0 = (r2) | (_cfg_asr32(r2, 10u));
    r0 = __h18_call_002a826c(r0, r1, r2, r3);
    { u32 _a = (r8 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = (sp) + (0x10u);
    r2 = 0x400u;
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = r5;
    r0 = (sp) + (0x14u);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002c0f28(r0, r1, r2, r3);
    _cfg_wr8(r10, r0);
    r0 = _cfg_rd32((r11 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x4d4618u; }
    if (!Z) { r0 = __h18_call_002a3438(r0, r1, r2, r3); }
    r0 = 0x1u;
L_003619ac:;
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f7948, 328)
extern "C" u32 ui_func_002f7948(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x58u);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = script_vm_func_0027eb98(r0, r1, r2, r3);
    r7 = r0;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = func_00250960(r0, r1, r2, r3);
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0xb4u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002f79a8; }
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0xb4u));
    r4 = (r0) - (0x1u);
L_002f79a8:;
    /* nop */
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r5 = 0x1b6u;
    r0 = _cfg_rd32(r0);
    r5 = _cfg_rd16s((r0 + r5));
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r6 = 0x1b4u;
    r0 = _cfg_rd32(r0);
    r6 = _cfg_rd16s((r0 + r6));
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = r0;
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r0 = 0x1u;
    r2 = _cfg_rd32(r1);
    r1 = (sp) + (0x48u);
    r8 = 0x0u;
    _cfg_wr32((sp + 0x44u), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0x50u), r0);
    _cfg_wr32((sp + 0x34u), r8);
    _cfg_wr32((sp + 0x38u), r8);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = (sp) + (0x24u);
    r12 = (sp) + (0x8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = (~(0x0u));
    _cfg_wr32((sp + 0x2cu), r8);
    _cfg_wr32((sp + 0x30u), r8);
    _cfg_wr32((sp + 0x14u), r8);
    _cfg_wr32((sp + 0x18u), r8);
    _cfg_wr32((sp + 0x1cu), r8);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r4);
    _cfg_wr32((sp + 0x10u), r5);
    _cfg_wr32((sp + 0x20u), r8);
    r3 = 0x0u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = r7;
    r0 = r3;
    r0 = battle_func_002553ec(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x1000185u;
    r1 = r7;
    r0 = r3;
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = battle_func_00250800(r0, r1, r2, r3);
    sp = (sp) + (0x58u);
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

// DECOMP_FUNC(0x0013eecc, 340)
extern "C" u32 __h18_lift_0013eecc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013eecc");
extern "C" u32 __h18_lift_0013eecc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, lr);
    sp = (sp) - (0x18u);
    r4 = 0x0u;
    r5 = r0;
    r7 = r1;
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x8u), r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013efd4; }
    r2 = _cfg_rd32(r0);
    r12 = 0x80000001u;
    r1 = r0;
    r2 = (r12) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (!Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r6 = r3;
    r8 = 0x0u;
    if (Z) { goto L_0013ef40; }
    r2 = _cfg_rd32((r1 + 0x1cu));
    r0 = (r1) + (0x1cu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013efe0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = (r1) + (0x1cu);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r8; }
L_0013ef40:;
    _cfg_wr32((sp + 0x8u), r0);
L_0013ef44:;
    r2 = r6;
    r1 = r7;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0013f960(r0, r1, r2, r3);
    r4 = (r4) | (r0);
L_0013ef58:;
    r0 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013efd4; }
    r0 = (r4) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0013efd4; }
    r0 = _cfg_rd32(r5);
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0) | (0x80u);
    _cfg_wr32((r1 + 0x18u), r0);
    r0 = (sp) + (0x20u);
    r0 = __h18_call_002acc58(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r2 = _cfg_rd32((r0 + 0x2cu));
    r0 = (r0 + 0x2cu);
    r1 = _cfg_rd32((r1 + 0x28cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r8; }
    r1 = _cfg_rd32((r0 + (r1 << 2u)));
    r0 = (r0 + (r1 << 2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r1 = (r0) + (0x18u);
    r2 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r2) + (r1); }
    r2 = (r8) + ((r0 << 2u));
    r1 = r8;
    r0 = r5;
    r0 = __h18_call_0014ac38(r0, r1, r2, r3);
L_0013efd4:;
    sp = (sp) + (0x28u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0013efe0:;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r2 = r3;
    r0 = (sp) + (0x10u);
    _cfg_wr8((sp + 0x4u), r8);
    r0 = __h18_call_0014afc8(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    r0 = sp;
    r0 = __h18_call_002a7fc4(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { r4 = (r4) | (0x80000002u); }
    if (!Z) { _cfg_wr32((sp + 0x8u), r0); }
    if (!Z) { goto L_0013ef44; }
    goto L_0013ef58;
    return r0;
}

// DECOMP_FUNC(0x00354378, 348)
extern "C" u32 __h18_lift_00354378(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_00354378");
extern "C" u32 __h18_lift_00354378(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    sp = (sp) - (0xcu);
    r8 = r0;
    r9 = r1;
    r6 = _cfg_rd32((sp + 0x28u));
    r5 = r2;
    r7 = r3;
    (void)_cfg_sub_f(r6, 0x40u, N, Z, C, V);
    if (C && !Z) { r1 = 0xe0613880u; }
    if (C && !Z) { goto L_003544a4; }
    r0 = _cfg_rd32(r9);
    r1 = 0x8u;
    r0 = __h18_call_00239fac(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00354464; }
    r4 = 0x4c7030u;
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r2 = _cfg_rd32(r9);
    r1 = sp;
    r0 = __h18_call_0023a270(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00354464; }
    r0 = _cfg_rd32(sp);
    r2 = 0x44u;
    r1 = (r0) + (0x54u);
    r0 = r4;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x8cu; }
    if (Z) { goto L_00354418; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xdu; }
    if (Z) { goto L_00354418; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00354414; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_00354418; }
L_00354414:;
    r0 = 0x0u;
L_00354418:;
    r2 = (r0) | (0x40000u);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd8((r5 + 0x5u));
    r0 = (r0) & ~(0xf00000u);
    r0 = (r1) | ((r0 << 8u));
    r1 = (r4) + (0x48u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = (r6 << 1u);
    r1 = r7;
    r0 = (r4) + (0x50u);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = 0x4c7000u;
    r2 = 0x0u;
    r0 = (sp) + (0x4u);
    _cfg_wr32((r4 + 0xd0u), r6);
    r0 = __h18_call_0023a11c(r0, r1, r2, r3);
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (Z) { goto L_00354478; }
L_00354464:;
    r1 = r0;
    r0 = r8;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_00354478:;
    /* nop/hint */
    r0 = __h18_call_002c57b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035449c; }
    r0 = __h18_call_002c57a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003544b0; }
L_0035449c:;
    r1 = 0xc9413891u;
    r0 = r8;
L_003544a4:;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_003544b0:;
    r1 = 0x4c7000u;
    r0 = r8;
    r0 = __h18_call_0023a068(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x00270f34, 368)
extern "C" u32 script_vm_func_00270f34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447e28u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x0u;
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r4 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00270f64; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00271098; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00271088; }
    goto L_00271098;
L_00270f64:;
    r0 = 0x0u;
    r0 = script_vm_func_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00270f8c; }
    r0 = 0x1u;
    r0 = script_vm_func_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00270fa0; }
L_00270f8c:;
    /* nop */
    r0 = script_vm_func_00289a48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = script_vm_func_00289a38(r0, r1, r2, r3); }
L_00270fa0:;
    /* nop */
    r0 = script_vm_func_00289a28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00270fc8; }
    r0 = 0x0u;
    r0 = script_vm_func_00289a18(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = script_vm_func_00289a38(r0, r1, r2, r3);
L_00270fc8:;
    /* nop */
    r0 = script_vm_func_00289a48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00270fec; }
    r0 = engine_func_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00271004; }
L_00270fec:;
    r0 = _cfg_rd32((r4 + 0x94u));
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00271038; }
    goto L_00271098;
L_00271004:;
    r1 = 0x5u;
    r0 = 0x0u;
    r0 = ui_func_002a0678(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = 0x1u;
    r0 = ui_func_002a0678(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = script_vm_func_00289a38(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr32((r4 + 0xc4u), r0);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00271038:;
    r0 = _cfg_rd32((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00271050; }
    r2 = 0x1u;
    r1 = r2;
    r0 = script_vm_func_002899c4(r0, r1, r2, r3);
L_00271050:;
    r0 = 0x0u;
    r0 = script_vm_func_0028df0c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x94u));
    /* nop */
    r0 = script_vm_func_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x94u), r5);
    r0 = _cfg_rd32((r4 + 0x8cu));
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8cu), r5);
    r0 = _cfg_rd32((r4 + 0x90u));
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x90u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00271088:;
    /* nop */
    r0 = script_vm_func_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0xc4u), r5); }
L_00271098:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d704c, 376)
extern "C" u32 func_003d704c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = (r4) + (0x400u);
    r0 = 0x4342c8u;
    r7 = (r4) + (0x400u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r5 = (r5) + (0x1c4u);
    r7 = (r7) + (0x2ccu);
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003d7148; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003d7140; }
    r8 = 0x49353cu;
    r6 = (r4) + (0x400u);
    r6 = (r6) + (0x2e4u);
    { u32 _b = r8;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x2d8u);
    r0 = _cfg_rd32((r4 + 0x6e0u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = ui_func_00227414(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x18cu);
    { u32 _b = r6;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_rd32((r6 + 0x8u));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x400u);
    s[2] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[1]));
    { u32 _b = r5;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x2ecu), s[0]);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x2e4u);
    r4 = (r4) + (0x5f0u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (r8) - (0xcu);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    s[0] = _cfg_rd32(r8);
    s[1] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(r7, s[0]);
    s[0] = _cfg_rd32((r8 + 0x4u));
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x8u));
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
L_003d713c:;
    _cfg_wr32((r7 + 0x8u), s[0]);
L_003d7140:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003d7148:;
    r0 = 0x493548u;
    s[4] = _cfg_rd32(r5);
    s[2] = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r5 + 0x8u));
    s[5] = _cfg_rd32(r0);
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[18] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    s[17] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x2d8u);
    r0 = _cfg_rd32((r4 + 0x6e0u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = ui_func_00227414(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    r4 = (r4) + (0x5f0u);
    s[2] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32(r7, s[1]);
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    goto L_003d713c;
    return r0;
}

// DECOMP_FUNC(0x00144ce0, 384)
extern "C" u32 engine_func_00144ce0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4729b8u;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0x1u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00144d8c; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r6 = 0x0u;
    r0 = (r0) + (0x4e00u);
    r1 = _cfg_rd16((r0 + 0x6u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_00144d60; }
    r0 = _cfg_rd16s((r0 + 0x2u));
    (void)_cfg_sub_f(r0, 0x7eu, N, Z, C, V);
    if (N == V) { goto L_00144d8c; }
    r0 = r4;
    r0 = engine_func_002ae6b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00144da0; }
    r1 = 0xf816u;
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    r0 = (r4) - (r1);
    if (Z) { goto L_00144da0; }
    if (!Z && (N == V)) { goto L_00144d90; }
    r0 = (r4) - (0xf800u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00144da0; }
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (Z) { goto L_00144de0; }
    goto L_00144da0;
L_00144d60:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r0 + 0x6u), r6); }
    if (Z) { goto L_00144d8c; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rev16(r4);
    r2 = _cfg_rd16((r0 + 0x34u));
    r2 = (r0) + ((r2 << 1u));
    _cfg_wr16((r2 + 0x4u), r1);
    r1 = _cfg_rd16((r0 + 0x34u));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r0 + 0x34u), r1);
L_00144d8c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00144d90:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00144dfc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00144e2c; }
L_00144da0:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = r0;
    r0 = (r0) + (0x4e00u);
    r2 = _cfg_rd16s(r0);
    r0 = _cfg_rd16s((r0 + 0x2u));
    r3 = ((r2 << 3u)) - (r2);
    r2 = (r3) + ((r2 << 5u));
    r1 = (r1) + ((r2 << 3u));
    r0 = (r1) + ((r0 << 1u));
    _cfg_wr16((r0 + 0xcu), r4);
L_00144dc8:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) + (0x4e00u);
    r1 = _cfg_rd16((r0 + 0x2u));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r0 + 0x2u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00144de0:;
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = 0x2u;
    _cfg_wr16((r1 + 0x34u), r6);
    r1 = _cfg_rd32((r5 + 0x4u));
    r1 = (r1) + (0x4e00u);
    _cfg_wr16((r1 + 0x6u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00144dfc:;
    r1 = _cfg_rd32((r5 + 0x4u));
    r2 = 0x1u;
    r0 = (r1) + (0x4e00u);
    r12 = _cfg_rd16s(r0);
    r3 = _cfg_rd16s((r0 + 0x2u));
    lr = ((r12 << 3u)) - (r12);
    r12 = (lr) + ((r12 << 5u));
    r1 = (r1) + ((r12 << 3u));
    r1 = (r1) + ((r3 << 1u));
    _cfg_wr16((r1 + 0xcu), r4);
    _cfg_wr16((r0 + 0x6u), r2);
    goto L_00144dc8;
L_00144e2c:;
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = (r1) + (0x4e00u);
    r3 = _cfg_rd16s(r0);
    r2 = _cfg_rd16s((r0 + 0x2u));
    r12 = ((r3 << 3u)) - (r3);
    r3 = (r12) + ((r3 << 5u));
    r1 = (r1) + ((r3 << 3u));
    r1 = (r1) + ((r2 << 1u));
    _cfg_wr16((r1 + 0xcu), r4);
    _cfg_wr16((r0 + 0x6u), r6);
    goto L_00144dc8;
    return r0;
}

// DECOMP_FUNC(0x00264774, 396)
extern "C" u32 script_vm_func_00264774(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447060u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = 0x0u;
    r4 = _cfg_rd32(r0);
    r5 = (r4) + (0x4f00u);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002647a8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002648f4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_002648e4; }
    goto L_002648f4;
L_002647a8:;
    r0 = 0x0u;
    r0 = script_vm_func_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002647d0; }
    r0 = 0x1u;
    r0 = script_vm_func_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002647e4; }
L_002647d0:;
    /* nop */
    r0 = script_vm_func_00289a48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = script_vm_func_00289a38(r0, r1, r2, r3); }
L_002647e4:;
    /* nop */
    r0 = script_vm_func_00289a28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026480c; }
    r0 = 0x0u;
    r0 = script_vm_func_00289a18(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = script_vm_func_00289a38(r0, r1, r2, r3);
L_0026480c:;
    /* nop */
    r0 = script_vm_func_00289a48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00264830; }
    r0 = engine_func_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00264850; }
L_00264830:;
    r5 = (r4) + (0x800u);
    r0 = _cfg_rd32((r4 + 0x9ecu));
    r5 = (r5) + (0x1ecu);
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00264884; }
    goto L_002648f4;
L_00264850:;
    r1 = 0x5u;
    r0 = 0x0u;
    r0 = ui_func_002a0678(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = 0x1u;
    r0 = ui_func_002a0678(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = script_vm_func_00289a38(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr32(r5, r0);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00264884:;
    r0 = _cfg_rd32((r4 + 0x9f0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026489c; }
    r2 = 0x1u;
    r1 = r2;
    r0 = script_vm_func_002899c4(r0, r1, r2, r3);
L_0026489c:;
    r0 = 0x0u;
    r0 = script_vm_func_0028df0c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x9ecu));
    /* nop */
    r0 = script_vm_func_002a755c(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
    r5 = (r4) + (0x800u);
    r0 = _cfg_rd32((r4 + 0x9e4u));
    r5 = (r5) + (0x1e4u);
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
    r5 = (r4) + (0x800u);
    r0 = _cfg_rd32((r4 + 0x9e8u));
    r5 = (r5) + (0x1e8u);
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32(r5, r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002648e4:;
    /* nop */
    r0 = script_vm_func_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r5, r6); }
L_002648f4:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e38cc, 396)
extern "C" u32 script_vm_func_002e38cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = engine_func_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002e3900; }
    r1 = 0x0u;
    r0 = r1;
    r0 = ui_func_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = ui_func_00254514(r0, r1, r2, r3);
L_002e3900:;
    r0 = 0x0u;
    r0 = ui_func_002544fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002e3934; }
    r5 = 0x439ca8u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002e3970; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_002e39bc; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_002e3a4c; }
    goto L_002e3a10;
L_002e3934:;
    r1 = 0x1u;
    r0 = r4;
    r0 = camp_func_002f5e68(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = script_vm_func_00295cbc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = ui_func_00250fc4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = ui_func_00254514(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002e3a4c;
L_002e3970:;
    r1 = 0x2u;
    r0 = 0x0u;
    r0 = ui_func_00254514(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = Status_Init(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = ui_func_0029eb14(r0, r1, r2, r3);
    r0 = ((r4) & 0xFFFFu);
    r1 = 0x0u;
    r0 = StatusDown_OpenCategorySelect(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = func_00218aa0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002e3a4c;
L_002e39bc:;
    /* nop */
    r0 = StatusDown_IsInactiveOrState0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002e3a4c; }
    r0 = StatusDown_GetField2384(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = ((r0) & 0xFFFFu); }
    if (!Z) { r0 = camp_func_0028cd04(r0, r1, r2, r3); }
    r0 = ((r4) & 0xFFFFu);
    /* nop */
    r0 = camp_func_0028ccb0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = script_vm_func_0029ccf8(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = 0x0u;
    r0 = ui_func_00254514(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002e3a4c;
L_002e3a10:;
    /* nop */
    r0 = script_vm_func_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002e3a4c; }
    r0 = script_vm_func_00292eb0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = func_002bdaac(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = 0x0u;
    r0 = ui_func_00254514(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002e3a4c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003cb470, 416)
extern "C" u32 __h18_lift_003cb470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003cb470");
extern "C" u32 __h18_lift_003cb470(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r4 = r1;
    r0 = __h18_call_0023cfec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r2 = 0x3c7u;
    r1 = _cfg_rd32((r0 + 0x84u));
    r0 = 0x434278u;
    r1 = (r1) * (r2);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + ((r1 << 2u));
    r1 = 0x1du;
    _cfg_wr8((r0 + 0x9u), r1);
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cb5d4; }
    r2 = _cfg_rd32(r5);
    r0 = _cfg_rd16((r4 + 0x2cu));
    r2 = (r2) + (0x2f00u);
    _cfg_wr16((r2 + 0x20u), r0);
    r2 = _cfg_rd32((r4 + 0x28u));
    r0 = _cfg_rd32(r5);
    r2 = (r2) + (0x100u);
    r0 = (r0) + (0x2f00u);
    r2 = _cfg_rd16((r2 + 0x4cu));
    _cfg_wr16((r0 + 0x22u), r2);
    r0 = _cfg_rd32((r4 + 0x28u));
    r2 = _cfg_rd32(r5);
    r0 = (r0) + (0x100u);
    r2 = (r2) + (0x2f00u);
    r0 = _cfg_rd16((r0 + 0x4eu));
    _cfg_wr16((r2 + 0x24u), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x2f00u);
    _cfg_wr16((r0 + 0x26u), r1);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r2 = _cfg_rd16((r0 + 0x4cu));
    _cfg_wr16((r0 + 0x54u), r2);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r2 = _cfg_rd16((r0 + 0x4eu));
    _cfg_wr16((r0 + 0x56u), r2);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r2 = _cfg_rd16((r0 + 0x50u));
    _cfg_wr16((r0 + 0x58u), r2);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r2 = _cfg_rd16((r0 + 0x52u));
    _cfg_wr16((r0 + 0x5au), r2);
    r2 = _cfg_rd32((r4 + 0x28u));
    r0 = _cfg_rd32((r2 + 0x184u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (N == V) { goto L_003cb5b0; }
    r3 = 0x14cu;
    r12 = 0x15cu;
    r3 = _cfg_rd16((r3 + r2));
    lr = (r12) | (_cfg_asr32(r12, 5u));
    r12 = (r12) + ((r0 << 3u));
    r6 = 0x160u;
    _cfg_wr16((r2 + r12), r3);
    r2 = _cfg_rd32((r4 + 0x28u));
    r5 = (r6) | (_cfg_asr32(r6, 7u));
    lr = (lr) + ((r0 << 3u));
    r12 = (r6) + ((r0 << 3u));
    r3 = (r5) + ((r0 << 3u));
    r0 = (r5) - (0x14u);
    r0 = _cfg_rd16((r0 + r2));
    _cfg_wr16((r2 + lr), r0);
    r0 = _cfg_rd32((r4 + 0x28u));
    r2 = 0x150u;
    r2 = _cfg_rd16((r2 + r0));
    _cfg_wr16((r0 + r12), r2);
    r0 = _cfg_rd32((r4 + 0x28u));
    r2 = (r5) - (0x10u);
    r2 = _cfg_rd16((r2 + r0));
    _cfg_wr16((r0 + r3), r2);
L_003cb5b0:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r2 = _cfg_rd32((r0 + 0x184u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    _cfg_wr32((r0 + 0x184u), r2);
    if (!Z && (N == V)) { r0 = _cfg_rd32((r4 + 0x28u)); }
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0x184u), r1); }
L_003cb5cc:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003cb5d4:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x2f00u);
    _cfg_wr16((r0 + 0x20u), r1);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x2f00u);
    _cfg_wr16((r0 + 0x22u), r1);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x2f00u);
    _cfg_wr16((r0 + 0x24u), r1);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x2f00u);
    _cfg_wr16((r0 + 0x26u), r1);
    goto L_003cb5cc;
    return r0;
}

// DECOMP_FUNC(0x002b0208, 424)
extern "C" u32 __h18_lift_002b0208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0208");
extern "C" u32 __h18_lift_002b0208(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, lr);
    r0 = s[0];
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    _cfg_wr32(sp + 16u, s[4]); _cfg_wr32(sp + 20u, s[5]);
    sp = (sp) - (0x20u);
    r1 = (r0) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); }
    lr = 0x4e31a0u;
    if (Z) { r2 = (((r0 << 23u)) >= 32u ? 0u : ((r2) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b024c; }
    r1 = (((r0 << 1u)) >= 32u ? 0u : ((r1) << (((r0 << 1u)) & 31u)));
    r2 = (((r0 << 9u)) >= 32u ? 0u : ((r2) << (((r0 << 9u)) & 31u)));
    r3 = (((r1 >> 24u)) >= 32u ? 0u : ((r3) >> (((r1 >> 24u)) & 31u)));
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u)));
    r3 = _cfg_rd32((lr + (r3 << 2u)));
    r0 = (((r2 >> 16u)) >= 32u ? 0u : ((r0) >> (((r2 >> 16u)) & 31u)));
    r0 = (r0) | ((r1 << 23u));
    r2 = (r3) | (r0);
L_002b024c:;
    r1 = s[1];
    r0 = (r1) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = (((r1 >> 31u)) >= 32u ? 0u : ((r0) >> (((r1 >> 31u)) & 31u))); }
    if (Z) { r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b0280; }
    r3 = (((r1 << 1u)) >= 32u ? 0u : ((r3) << (((r1 << 1u)) & 31u)));
    r0 = (((r1 << 9u)) >= 32u ? 0u : ((r0) << (((r1 << 9u)) & 31u)));
    r3 = (((r3 >> 24u)) >= 32u ? 0u : ((r3) >> (((r3 >> 24u)) & 31u)));
    r1 = (((r1 >> 31u)) >= 32u ? 0u : ((r1) >> (((r1 >> 31u)) & 31u)));
    r3 = _cfg_rd32((lr + (r3 << 2u)));
    r0 = (((r0 >> 16u)) >= 32u ? 0u : ((r0) >> (((r0 >> 16u)) & 31u)));
    r0 = (r0) | ((r1 << 23u));
    r0 = (r0) | (r3);
L_002b0280:;
    r3 = s[2];
    r1 = (r3) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { r1 = (((r3 >> 31u)) >= 32u ? 0u : ((r1) >> (((r3 >> 31u)) & 31u))); }
    if (Z) { r1 = (((r1 << 23u)) >= 32u ? 0u : ((r1) << (((r1 << 23u)) & 31u))); }
    if (Z) { goto L_002b02b4; }
    r12 = (((r3 << 1u)) >= 32u ? 0u : ((r12) << (((r3 << 1u)) & 31u)));
    r1 = (((r3 << 9u)) >= 32u ? 0u : ((r1) << (((r3 << 9u)) & 31u)));
    r12 = (((r12 >> 24u)) >= 32u ? 0u : ((r12) >> (((r12 >> 24u)) & 31u)));
    r3 = (((r3 >> 31u)) >= 32u ? 0u : ((r3) >> (((r3 >> 31u)) & 31u)));
    r12 = _cfg_rd32((lr + (r12 << 2u)));
    r1 = (((r1 >> 16u)) >= 32u ? 0u : ((r1) >> (((r1 >> 16u)) & 31u)));
    r1 = (r1) | ((r3 << 23u));
    r1 = (r1) | (r12);
L_002b02b4:;
    r3 = _cfg_rd32((lr + 0x1fcu));
    r2 = (r2) | ((r0 << 24u));
    _cfg_wr32(sp, r2);
    r2 = s[3];
    r12 = (((r3 << 8u)) >= 32u ? 0u : ((r12) << (((r3 << 8u)) & 31u)));
    r3 = (((r1 << 16u)) >= 32u ? 0u : ((r3) << (((r1 << 16u)) & 31u)));
    r1 = (r12) | ((r1 >> 16u));
    r0 = (r3) | ((r0 >> 8u));
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r2) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = (((r2 >> 31u)) >= 32u ? 0u : ((r0) >> (((r2 >> 31u)) & 31u))); }
    if (Z) { r1 = (((r0 << 23u)) >= 32u ? 0u : ((r1) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b0308; }
    r1 = (((r2 << 1u)) >= 32u ? 0u : ((r1) << (((r2 << 1u)) & 31u)));
    r0 = (((r2 << 9u)) >= 32u ? 0u : ((r0) << (((r2 << 9u)) & 31u)));
    r3 = (((r1 >> 24u)) >= 32u ? 0u : ((r3) >> (((r1 >> 24u)) & 31u)));
    r1 = (((r2 >> 31u)) >= 32u ? 0u : ((r1) >> (((r2 >> 31u)) & 31u)));
    r2 = _cfg_rd32((lr + (r3 << 2u)));
    r0 = (((r0 >> 16u)) >= 32u ? 0u : ((r0) >> (((r0 >> 16u)) & 31u)));
    r0 = (r0) | ((r1 << 23u));
    r1 = (r2) | (r0);
L_002b0308:;
    r12 = s[4];
    r0 = (r12) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = (((r12 >> 31u)) >= 32u ? 0u : ((r0) >> (((r12 >> 31u)) & 31u))); }
    if (Z) { r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b033c; }
    r2 = (((r12 << 1u)) >= 32u ? 0u : ((r2) << (((r12 << 1u)) & 31u)));
    r0 = (((r12 << 9u)) >= 32u ? 0u : ((r0) << (((r12 << 9u)) & 31u)));
    r3 = (((r2 >> 24u)) >= 32u ? 0u : ((r3) >> (((r2 >> 24u)) & 31u)));
    r2 = (((r12 >> 31u)) >= 32u ? 0u : ((r2) >> (((r12 >> 31u)) & 31u)));
    r3 = _cfg_rd32((lr + (r3 << 2u)));
    r0 = (((r0 >> 16u)) >= 32u ? 0u : ((r0) >> (((r0 >> 16u)) & 31u)));
    r0 = (r0) | ((r2 << 23u));
    r0 = (r0) | (r3);
L_002b033c:;
    r2 = _cfg_rd8((sp + 0x3bu));
    r1 = (r1) | ((r0 << 24u));
    r0 = (((r0 >> 8u)) >= 32u ? 0u : ((r0) >> (((r0 >> 8u)) & 31u)));
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x18u), r1);
    r0 = 0x4e35a0u;
    r1 = _cfg_rd8((sp + 0x3au));
    r2 = _cfg_rd32((r0 + (r2 << 2u)));
    r1 = _cfg_rd32((r0 + (r1 << 2u)));
    r2 = (r2) | ((r1 << 24u));
    _cfg_wr32((sp + 0xcu), r2);
    r2 = _cfg_rd8((sp + 0x39u));
    r2 = _cfg_rd32((r0 + (r2 << 2u)));
    r3 = (((r2 << 16u)) >= 32u ? 0u : ((r3) << (((r2 << 16u)) & 31u)));
    r1 = (r3) | ((r1 >> 8u));
    _cfg_wr32((sp + 0x10u), r1);
    r1 = _cfg_rd8((sp + 0x38u));
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    r1 = (sp) + (0xcu);
    r0 = (((r0 << 8u)) >= 32u ? 0u : ((r0) << (((r0 << 8u)) & 31u)));
    r0 = (r0) | ((r2 >> 16u));
    _cfg_wr32((sp + 0x14u), r0);
    r2 = (sp) + (0x18u);
    r0 = sp;
    r0 = __h18_call_002a9414(r0, r1, r2, r3);
    sp = (sp) + (0x3cu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012dcc4, 444)
extern "C" u32 __h18_lift_0012dcc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012dcc4");
extern "C" u32 __h18_lift_0012dcc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r6 = r2;
    r7 = r1;
    r2 = _cfg_rd32(r4);
    r0 = 0x100u;
    r5 = 0x0u;
    r1 = _cfg_rd32((r2 + 0x18u));
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0012dd00; }
    r3 = r6;
    r1 = r7;
    r0 = r4;
    r0 = __h18_call_0013f020(r0, r1, r2, r3);
    r5 = (r5) | (r0);
L_0012dd00:;
    r0 = _cfg_rd32(r4);
    r1 = 0x80u;
    r8 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0012dd40; }
    r0 = _cfg_rd32(r4);
    r3 = r6;
    { u32 _a = (r0 + 0x284u); u32 _wb = (r0 + 0x284u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r1) + (r0); }
    if (Z) { r2 = r8; }
    r1 = r7;
    r0 = r4;
    r0 = __h18_call_0013eecc(r0, r1, r2, r3);
    r5 = (r5) | (r0);
L_0012dd40:;
    r0 = _cfg_rd32(r4);
    r1 = 0x200u;
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0012dda4; }
    r0 = _cfg_rd32(r4);
    r2 = r6;
    { u32 _a = (r0 + 0x288u); u32 _wb = (r0 + 0x288u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1) + (r0); }
    _cfg_wr32(sp, r8);
    r3 = _cfg_rd32(r4);
    r1 = r7;
    r0 = sp;
    r0 = __h18_call_0013f68c(r0, r1, r2, r3);
    r5 = (r5) | (r0);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0012dda4; }
    r0 = _cfg_rd32(r4);
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0) | (0x200u);
    _cfg_wr32((r1 + 0x18u), r0);
    r0 = r4;
    r0 = __h18_call_0013f3e0(r0, r1, r2, r3);
L_0012dda4:;
    r0 = _cfg_rd32(r4);
    { u32 _a = (r0 + 0x12cu); u32 _wb = (r0 + 0x12cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    r2 = (r1) & (0xffu);
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { goto L_0012de10; }
    r2 = _cfg_rd32((r0 + 0x1cu));
    r3 = (r2 << 12u);
    r3 = (r3 >> 28u);
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (Z) { goto L_0012de4c; }
    if (!Z && (N == V)) { goto L_0012de30; }
    (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, 0x5u, N, Z, C, V); }
    if (Z) { goto L_0012de4c; }
L_0012dddc:;
    r3 = (r2 << 4u);
    r3 = (r3 >> 28u);
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (Z) { goto L_0012de4c; }
    if (!Z && (N == V)) { goto L_0012de40; }
    (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, 0x5u, N, Z, C, V); }
    if (Z) { goto L_0012de4c; }
L_0012ddfc:;
    r3 = (r2 << 8u);
    r3 = (r3 >> 28u); _cfg_logic_f(r3, N, Z);
    if (Z) { r2 = (r2 >> 28u); _cfg_logic_f(r2, N, Z); }
    if (!Z) { goto L_0012de4c; }
    goto L_0012de78;
L_0012de10:;
    r2 = _cfg_rd32((r0 + 0x20u));
    r2 = (r2) & (0xfu); _cfg_logic_f(r2, N, Z);
    if (!Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0012de78; }
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V); }
    if (Z) { goto L_0012de78; }
    goto L_0012de4c;
L_0012de30:;
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, 0xeu, N, Z, C, V); }
    if (Z) { goto L_0012de4c; }
    goto L_0012dddc;
L_0012de40:;
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, 0xeu, N, Z, C, V); }
    if (!Z) { goto L_0012ddfc; }
L_0012de4c:;
    r1 = (r1) & ~(0x80000000u);
L_0012de50:;
    _cfg_wr32(r0, r1);
    r1 = (r5) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r5;
    if (N) { goto L_0012de74; }
    r1 = _cfg_rd32(r4);
    r2 = r1;
    r1 = _cfg_rd32((r1 + 0x18u));
    r1 = (r1) | (0x40u);
    _cfg_wr32((r2 + 0x18u), r1);
L_0012de74:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0012de78:;
    r1 = (r1) | (0x80000000u);
    goto L_0012de50;
    return r0;
}

// DECOMP_FUNC(0x0013ab88, 476)
extern "C" u32 __h18_lift_0013ab88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013ab88");
extern "C" u32 __h18_lift_0013ab88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x2cu);
    r5 = 0x0u;
    r4 = r0;
    _cfg_wr32((sp + 0x14u), r5);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
    _cfg_wr32((r4 + 0x14u), r5);
    _cfg_wr32((r4 + 0x18u), r5);
    _cfg_wr32((r4 + 0x1cu), r5);
    _cfg_wr32((r4 + 0x20u), r5);
    _cfg_wr32((r4 + 0x24u), r5);
    _cfg_wr32((r4 + 0x28u), r5);
    r6 = (r4) + (0x2cu);
    r1 = r5;
    r0 = sp;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002b5a04(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0013abec; }
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32(r6, r1);
L_0013abec:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    _cfg_wr8((r4 + 0x77u), r5);
    r1 = 0x0u;
    r0 = (r4) + (0x64u);
    _cfg_wr8((r4 + 0x76u), r5);
    r0 = __h18_call_002c541c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002ad4f0(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002b3ca0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x2u; }
    if (Z) { r6 = 0x1u; }
    r0 = __h18_call_00147ce8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (sp) + (0x10u);
    _cfg_wr32(sp, r0);
    if (!Z) { r6 = (r6) | (0x4u); }
    r1 = _cfg_rd32((r4 + 0x2cu));
    r3 = (sp) + (0x14u);
    r2 = r6;
    r0 = r7;
    r0 = __h18_call_00147c98(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = 0x0u;
    r2 = 0x1000u;
    _cfg_wr8((r4 + 0x74u), r0);
    r1 = _cfg_rd32((sp + 0x14u));
    r0 = (r4) + (0x38u);
    r0 = __h18_call_00139014(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x2cu));
    r3 = (r0) + ((r2 << 6u));
    r0 = (r4) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = 0x800u;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = (r1) + ((r2 << 9u));
    r1 = (r1) + (r0);
    r0 = (r4) + (0x58u);
    r0 = __h18_call_00147758(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = _cfg_rd32((r4 + 0x40u));
    r2 = 0x200u;
    r12 = 0x4u;
    r0 = (r2) + ((r0 << 7u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x5cu), r0);
    r0 = (r0) + (0x40u);
    _cfg_wr32((r4 + 0x60u), r0);
    r0 = (r6) - (0x2a00u);
    r0 = _cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r4 + 0x75u), r0); }
    if (!Z) { _cfg_wr8((r4 + 0x75u), r5); }
    _cfg_wr32((sp + 0x18u), r12);
    r12 = 0x14d950u;
    r3 = 0x5109d502u;
    r6 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x1cu), r12);
    r12 = 0x152508u;
    _cfg_wr32((sp + 0x28u), r4);
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32((sp + 0x20u), r12);
    r12 = 0x1524fcu;
    r1 = (~(0x1u));
    r2 = 0x1479d0u;
    _cfg_wr32((sp + 0x24u), r12);
    r12 = (r4) + (0x1000u);
    r12 = (r12) + (0x78u);
    _cfg_wr32(sp, r12);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = (r4) + (0x6cu);
    r3 = (sp) + (0x28u);
    r1 = (sp) + (0x18u);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0x2cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00263534, 492)
extern "C" u32 engine_func_00263534(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0x80u);
    r6 = r1;
    r5 = 0x4e62a8u;
    r7 = r2;
    r0 = r5;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    r0 = engine_func_00357a3c(r0, r1, r2, r3);
    r8 = 0x4656d0u;
    r9 = 0x1u;
    r2 = r6;
    r1 = (sp) + (0x8u);
    _cfg_wr8((r8 + 0x1u), r9);
    r0 = r4;
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = engine_func_003e0a0c(r0, r1, r2, r3);
    r10 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    r6 = 0x0u;
    if (!N) { goto L_002635bc; }
    r1 = 0x1u;
    r0 = r4;
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = engine_func_002390e4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r8 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = engine_func_0024f07c(r0, r1, r2, r3); }
    r0 = r5;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0x80u);
    r0 = r10;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002635bc:;
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { goto L_00263600; }
    r1 = 0x1u;
    r0 = r4;
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = engine_func_002390e4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r8 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = engine_func_0024f07c(r0, r1, r2, r3); }
    r4 = 0xc8810beau;
    r0 = r5;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0x80u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00263600:;
    _cfg_wr8((r4 + 0xau), r6);
    r2 = 0x60u;
    r1 = (sp) + (0x8u);
    r0 = (r4) + (0x19cu);
    _cfg_wr8((r4 + 0xbu), r6);
    r0 = ui_func_002bcf58(r0, r1, r2, r3);
    _cfg_wr32(sp, r6);
    r3 = _cfg_rd32((r4 + 0x3a8u));
    r0 = r4;
    r2 = (r4) + (0x21cu);
    r1 = (r4) + (0x1fcu);
    r0 = engine_func_00239734(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_0026366c; }
    r1 = 0x1u;
    r0 = r4;
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = engine_func_002390e4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r8 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002636ac; }
L_00263658:;
    r0 = 0x0u;
    r0 = engine_func_0024f07c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002636ac;
L_0026366c:;
    _cfg_wr32(sp, r9);
    r3 = _cfg_rd32((r4 + 0x558u));
    r0 = r4;
    r2 = (r4) + (0x3ccu);
    r1 = (r4) + (0x3acu);
    r0 = engine_func_00239734(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_002636c0; }
    r1 = 0x1u;
    r0 = r4;
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = engine_func_002390e4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r8 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00263658; }
L_002636ac:;
    r0 = r5;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0x80u);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002636c0:;
    r0 = r4;
    r0 = ui_func_002392e0(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x1dcu), r6);
    r0 = sp;
    _cfg_wr8((r4 + 0x1ddu), r6);
    r0 = engine_func_002c586c(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (sp + 0x68u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x68u);
    r0 = (sp) + (0x70u);
    r0 = engine_func_002ad8f8(r0, r1, r2, r3);
    r3 = (sp) + (0x70u);
    r4 = (r4) + (0x1d0u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = r5;
    _cfg_wr8(r8, r9);
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0x80u);
    r0 = r6;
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

// DECOMP_FUNC(0x003a09bc, 500)
extern "C" u32 __h18_lift_003a09bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a09bc");
extern "C" u32 __h18_lift_003a09bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x48u);
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a09e4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003a09f0; }
    goto L_003a09f8;
L_003a09e4:;
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (Z) { goto L_003a0afc; }
    goto L_003a09f8;
L_003a09f0:;
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (Z) { goto L_003a0afc; }
L_003a09f8:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a0a3c; }
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a0a30; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a0a30; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003a0a3c; }
L_003a0a30:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003a0afc; }
L_003a0a3c:;
    s[16] = _cfg_rd32((r4 + 0x37cu));
    r8 = 0x1u;
    _cfg_wr32(sp, s[16]);
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x65u;
    r0 = (r4) + (0x380u);
    _cfg_wr32((sp + 0x4u), r8);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    _cfg_wr32(sp, s[16]);
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x66u;
    r0 = (r4) + (0x380u);
    _cfg_wr32((sp + 0x4u), r8);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003a0b08; }
    r1 = _cfg_rd32((r4 + 0x860u));
    r0 = 0x44df98u;
    r6 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    r5 = _cfg_rd32((r0 + 0x4u));
L_003a0a98:;
    r0 = 0x407594u;
    r3 = 0x0u;
    r2 = r3;
    r1 = (r0) + (0xa4u);
    r0 = (r0) + (0xc4u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r1 = (sp) + (0x8u);
    { u32 _b = r1;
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
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (sp) + (0x28u);
    _cfg_wr32(sp, s[16]);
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
    r0 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x4u), r8);
    r1 = _cfg_rd32((r0 + (r6 << 2u)));
    r0 = (r4) + (0x380u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    _cfg_wr32(sp, s[16]);
    r0 = (sp) + (0x28u);
    _cfg_wr32((sp + 0x4u), r8);
    r1 = _cfg_rd32((r0 + (r5 << 2u)));
    r3 = 0x0u;
    r2 = r3;
    r0 = (r4) + (0x380u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
L_003a0afc:;
    sp = (sp) + (0x48u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003a0b08:;
    r0 = _cfg_rd32((r4 + 0x860u));
    r7 = 0x44dfd0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = (r7) + ((r0 << 3u));
    r5 = _cfg_rd32((r1 + 0x4u));
    r6 = _cfg_rd32(r1);
    if (!Z) { goto L_003a0b50; }
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a0b6c; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a0b6c; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a0b6c; }
L_003a0b50:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003a0a98; }
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a0b98; }
    goto L_003a0b78;
L_003a0b6c:;
    r6 = _cfg_rd32((r7 + 0x40u));
    r7 = (r7 + 0x40u);
    r5 = _cfg_rd32((r7 + 0x4u));
    goto L_003a0a98;
L_003a0b78:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a0b98; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003a0a98; }
L_003a0b98:;
    r6 = _cfg_rd32((r7 + 0x48u));
    r7 = (r7 + 0x48u);
    r5 = _cfg_rd32((r7 + 0x4u));
    goto L_003a0a98;
    return r0;
}

// DECOMP_FUNC(0x0034417c, 532)
extern "C" u32 battle_func_0034417c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[292];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 292));
    bool N = false, Z = false, C = false, V = false;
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
    sp = (sp) - (0xcu);
    r4 = r1;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r4 + 0x20u));
    r11 = 0x3u;
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003441d4; }
    r0 = r6;
    r0 = func_0023cfec(r0, r1, r2, r3);
    r3 = _cfg_rd16s((r4 + 0x4au));
    r2 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd16s((r4 + 0x26u));
    r0 = _cfg_rd16s((r4 + 0x24u));
    r0 = camp_func_003c1470(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00344304; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003441e4; }
L_003441d4:;
    r0 = _cfg_rd8((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003442f4; }
    goto L_00344214;
L_003441e4:;
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r6));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00344328; }
    r0 = 0x435d18u;
    r1 = 0x3028u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (!Z) { r0 = battle_func_00240744(r0, r1, r2, r3); }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x20u), r0);
L_00344214:;
    r1 = 0x1e98u;
    r0 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd32((r1 + r6));
    r2 = (r0) + ((r0 << 2u));
    r0 = (r2) + ((r0 << 6u));
    r5 = (r1) + ((r0 << 2u));
    r0 = r5;
    r0 = func_003c0cdc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003442f4; }
    r0 = _cfg_rd32((r5 + 0x54u));
    r1 = r5;
    r0 = (r0) & ~(0x8u);
    _cfg_wr32((r5 + 0x54u), r0);
    r0 = _cfg_rd16((r5 + 0x58u));
    r0 = (r0) | (0x800u);
    _cfg_wr16((r5 + 0x58u), r0);
    r0 = _cfg_rd16s((r4 + 0x26u));
    r0 = (r6) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0xfd0u);
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = r6;
    r0 = ui_func_0033aa2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x20u), r11); }
    if (Z) { goto L_00344328; }
    r0 = 0x439a20u;
    r3 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r8 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r7 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    r9 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r2 = r3;
    r1 = r5;
    r0 = r6;
    r0 = func_002406ac(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r7) + (r8);
    r3 = 0xffu;
    r2 = r5;
    r0 = battle_func_00245330(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x50u));
    r3 = 0x6u;
    r2 = r5;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    r0 = 0xdu;
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    if (!Z) { r3 = 0x7u; }
    r0 = r7;
    r0 = battle_func_00240660(r0, r1, r2, r3);
L_003442f4:;
    r0 = _cfg_rd8((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0034434c; }
    goto L_00344334;
L_00344304:;
    r1 = 0x200u;
    r0 = r6;
    r0 = ui_func_0023f8f8(r0, r1, r2, r3);
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r6));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { r0 = 0x2u; }
    if (Z) { _cfg_wr8((r4 + 0x20u), r0); }
    if (Z) { goto L_00344334; }
L_00344328:;
    _cfg_wr16((r4 + 0x2u), r10);
L_0034432c:;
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
    return r0;
L_00344334:;
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = func_003aea40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x20u), r11); }
    if (!Z) { goto L_00344360; }
L_0034434c:;
    r0 = _cfg_rd8((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr16((r4 + 0x2u), r0); }
    if (!Z) { goto L_0034432c; }
L_00344360:;
    r1 = _cfg_rd16s((r4 + 0x48u));
    r0 = r6;
    r0 = ui_func_0033b3e0(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x2u), r10);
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010e9ec, 592)
extern "C" u32 __h18_lift_0010e9ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010e9ec");
extern "C" u32 __h18_lift_0010e9ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[336];
    _cfg_zero_sp(sp_buf, 336u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 336));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r5 = r1;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r4 = r5;
    sp = (sp) - (0xccu);
    if (Z) { r4 = 0x500u; }
    if (Z) { goto L_0010ea10; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0x500u; }
L_0010ea10:;
    r7 = 0x4e39e0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010ea64; }
    r2 = r1;
    r1 = 0x1u;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002bc744(r0, r1, r2, r3);
    r8 = (sp) + (0x30u);
    { u32 _b = r8;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r6);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = sp;
    r4 = (sp) + (0x50u);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r4 = (sp) + (0x20u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = 0x1u;
    r0 = (r7) + (0x88u);
    r0 = __h18_call_002bc570(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    goto L_0010ebb4;
L_0010ea64:;
    r2 = r5;
    r1 = 0x0u;
    r0 = (sp) + (0x60u);
    r0 = __h18_call_002bc744(r0, r1, r2, r3);
    r10 = (sp) + (0x60u);
    { u32 _b = r10;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r6 = _cfg_rd32(_b + 16u);
    r8 = _cfg_rd32(_b + 20u);
    r9 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r6);
    _cfg_wr32(_b + 20u, r8);
    _cfg_wr32(_b + 24u, r9);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = r4;
    r6 = (sp) + (0x80u);
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r6 = (sp) + (0x20u);
    _cfg_wr32((sp + 0xc4u), sp);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = (r4) - (0x500u);
    r1 = 0x1u;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r2 = r1;
    if (Z) { r1 = 0x2u; }
    if (Z) { goto L_0010eabc; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
    if (Z) { r2 = r1; }
L_0010eabc:;
    r12 = 0x8ce0u;
    r1 = ((r1 << 4u)) - (r1);
    r2 = (r2) + ((r2 << 2u));
    r8 = (r0) - (0x500u);
    r6 = 0x1u;
    r8 = _cfg_sub_f(r8, 0x1u, N, Z, C, V);
    s[0] = _cfg_rd32((r7 + 0x1f8u));
    r9 = r6;
    r3 = 0x20000u;
    r1 = (((r1 << 4u)) >= 32u ? 0u : ((r1) << (((r1 << 4u)) & 31u)));
    r2 = (((r2 << 6u)) >= 32u ? 0u : ((r2) << (((r2 << 6u)) & 31u)));
    if (Z) { r6 = 0x2u; }
    if (Z) { goto L_0010eafc; }
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    if (Z) { r6 = 0x2u; }
    if (Z) { r9 = r6; }
L_0010eafc:;
    r8 = ((r6 << 4u)) - (r6);
    r6 = (r9) + ((r9 << 2u));
    r9 = (((r8 << 4u)) >= 32u ? 0u : ((r9) << (((r8 << 4u)) & 31u)));
    r10 = 0x88f0u;
    _cfg_wr32((sp + 0x90u), s[0]);
    r4 = (sp) + (0xa4u);
    _cfg_wr32((sp + 0xacu), r9);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r4 = (sp) + (0x94u);
    _cfg_wr32((sp + 0xbcu), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r8 = (((r6 << 6u)) >= 32u ? 0u : ((r8) << (((r6 << 6u)) & 31u)));
    r4 = (sp) + (0xb0u);
    lr = 0x821au;
    r11 = 0x30000u;
    r6 = (sp) + (0x90u);
    r2 = r5;
    r1 = 0x0u;
    r0 = (sp) + (0x60u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r11);
    _cfg_wr32(_b + 8u, lr);
    }
    r0 = __h18_call_002bc744(r0, r1, r2, r3);
    r10 = (sp) + (0x60u);
    { u32 _b = r10;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r8 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r10 = (sp) + (0x30u);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r8);
    _cfg_wr32(_b + 28u, r12);
    }
    r4 = (sp) + (0x30u);
    r8 = (sp) + (0x80u);
    { u32 _b = r8;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r8 = (sp) + (0x50u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r2 = 0x1u;
    r0 = _cfg_rd32((r7 + 0x1f4u));
    r1 = _cfg_rd32((sp + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r7) + (0x88u);
    if (Z) { goto L_0010ebc0; }
    r0 = __h18_call_002bc570(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r6;
    r0 = (r7) + (0x100u);
    r0 = __h18_call_002bc570(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r4;
    r0 = (r7) + (0xc4u);
    r0 = __h18_call_002bc570(r0, r1, r2, r3);
L_0010ebb0:;
    r0 = 0x0u;
L_0010ebb4:;
    _cfg_wr32((r7 + 0x84u), r0);
    sp = (sp) + (0xccu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    return r0;
L_0010ebc0:;
    /* nop */
    r0 = __h18_call_002bc570(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r6;
    r0 = (r7) + (0x100u);
    r0 = __h18_call_002bc570(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r4;
    r0 = (r7) + (0xc4u);
    r0 = __h18_call_002bc570(r0, r1, r2, r3);
    r2 = _cfg_rd32((r7 + 0x90u));
    _cfg_wr32((r7 + 0x108u), r2);
    r2 = _cfg_rd32((r7 + 0x94u));
    _cfg_wr32((r7 + 0x10cu), r2);
    r2 = _cfg_rd32((r7 + 0x90u));
    _cfg_wr32((r7 + 0xccu), r2);
    r2 = _cfg_rd32((r7 + 0x94u));
    _cfg_wr32((r7 + 0xd0u), r2);
    r2 = _cfg_rd32((r7 + 0xa8u));
    _cfg_wr32((r7 + 0x120u), r2);
    r2 = _cfg_rd32((r7 + 0xacu));
    _cfg_wr32((r7 + 0x124u), r2);
    r2 = _cfg_rd32((r7 + 0xa8u));
    _cfg_wr32((r7 + 0xe4u), r2);
    r0 = _cfg_rd32((r7 + 0xacu));
    _cfg_wr32((r7 + 0xe8u), r0);
    goto L_0010ebb0;
    return r0;
}

// DECOMP_FUNC(0x002b4a50, 788)
extern "C" u32 engine_func_002b4a50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x360u));
    r6 = 0x0u;
    _cfg_wr32((r4 + 0x35cu), r6);
    _cfg_wr32((r4 + 0x364u), r6);
    _cfg_wr32((r4 + 0x36cu), r6);
    _cfg_wr32((r4 + 0x374u), r6);
    _cfg_wr32((r4 + 0x37cu), r6);
    _cfg_wr32((r4 + 0x384u), r6);
    _cfg_wr32((r4 + 0x38cu), r6);
    _cfg_wr32((r4 + 0x394u), r6);
    _cfg_wr32((r4 + 0x39cu), r6);
    _cfg_wr32((r4 + 0x3a8u), r6);
    _cfg_wr32((r4 + 0x3b4u), r6);
    _cfg_wr32((r4 + 0x3c0u), r6);
    _cfg_wr32((r4 + 0x3ccu), r6);
    _cfg_wr32((r4 + 0x3d8u), r6);
    _cfg_wr32((r4 + 0x3e4u), r6);
    _cfg_wr32((r4 + 0x3ecu), r6);
    _cfg_wr32((r4 + 0x3f4u), r6);
    _cfg_wr32((r4 + 0x3fcu), r6);
    _cfg_wr32((r4 + 0x404u), r6);
    _cfg_wr32((r4 + 0x40cu), r6);
    _cfg_wr32((r4 + 0x414u), r6);
    _cfg_wr32((r4 + 0x41cu), r6);
    _cfg_wr32((r4 + 0x424u), r6);
    _cfg_wr32((r4 + 0x42cu), r6);
    _cfg_wr32((r4 + 0x434u), r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x43cu), r6);
    if (Z) { goto L_002b4ad8; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x360u), r6);
L_002b4ad8:;
    r0 = _cfg_rd32((r4 + 0x368u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4aec; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x368u), r6);
L_002b4aec:;
    r0 = _cfg_rd32((r4 + 0x370u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4b00; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x370u), r6);
L_002b4b00:;
    r0 = _cfg_rd32((r4 + 0x378u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4b14; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x378u), r6);
L_002b4b14:;
    r0 = _cfg_rd32((r4 + 0x380u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4b28; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x380u), r6);
L_002b4b28:;
    r0 = _cfg_rd32((r4 + 0x388u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4b3c; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x388u), r6);
L_002b4b3c:;
    r0 = _cfg_rd32((r4 + 0x390u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4b50; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x390u), r6);
L_002b4b50:;
    r0 = _cfg_rd32((r4 + 0x398u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4b64; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x398u), r6);
L_002b4b64:;
    r0 = _cfg_rd32((r4 + 0x3a0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4b78; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3a0u), r6);
L_002b4b78:;
    r0 = _cfg_rd32((r4 + 0x3a4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4b8c; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3a4u), r6);
L_002b4b8c:;
    r0 = _cfg_rd32((r4 + 0x3acu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4ba0; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3acu), r6);
L_002b4ba0:;
    r0 = _cfg_rd32((r4 + 0x3b0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4bb4; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3b0u), r6);
L_002b4bb4:;
    r0 = _cfg_rd32((r4 + 0x3b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4bc8; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3b8u), r6);
L_002b4bc8:;
    r0 = _cfg_rd32((r4 + 0x3bcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4bdc; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3bcu), r6);
L_002b4bdc:;
    r0 = _cfg_rd32((r4 + 0x3c4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4bf0; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3c4u), r6);
L_002b4bf0:;
    r0 = _cfg_rd32((r4 + 0x3c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4c04; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3c8u), r6);
L_002b4c04:;
    r0 = _cfg_rd32((r4 + 0x3d0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4c18; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3d0u), r6);
L_002b4c18:;
    r0 = _cfg_rd32((r4 + 0x3d4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4c2c; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3d4u), r6);
L_002b4c2c:;
    r0 = _cfg_rd32((r4 + 0x3dcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4c40; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3dcu), r6);
L_002b4c40:;
    r0 = _cfg_rd32((r4 + 0x3e0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4c54; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3e0u), r6);
L_002b4c54:;
    r0 = _cfg_rd32((r4 + 0x3e8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4c68; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3e8u), r6);
L_002b4c68:;
    r0 = _cfg_rd32((r4 + 0x3f0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4c7c; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3f0u), r6);
L_002b4c7c:;
    r0 = _cfg_rd32((r4 + 0x3f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4c90; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3f8u), r6);
L_002b4c90:;
    r0 = _cfg_rd32((r4 + 0x400u));
    r5 = (r4) + (0x400u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4ca8; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_002b4ca8:;
    r0 = _cfg_rd32((r4 + 0x408u));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4cc4; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_002b4cc4:;
    r0 = _cfg_rd32((r4 + 0x410u));
    r5 = (r4) + (0x410u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4cdc; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_002b4cdc:;
    r0 = _cfg_rd32((r4 + 0x418u));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x18u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4cf8; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_002b4cf8:;
    r0 = _cfg_rd32((r4 + 0x428u));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x28u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4d14; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_002b4d14:;
    r0 = _cfg_rd32((r4 + 0x430u));
    r5 = (r4) + (0x430u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4d2c; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_002b4d2c:;
    r0 = _cfg_rd32((r4 + 0x438u));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x38u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4d48; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_002b4d48:;
    r0 = _cfg_rd32((r4 + 0x440u));
    r5 = (r4) + (0x440u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4d60; }
    r0 = script_vm_func_002c6c00(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_002b4d60:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// End of Batch 35 C.
