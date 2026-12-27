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

extern "C" u32 __h18_call_0016e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e468"); // 0x0016e468
extern "C" u32 __h18_call_00174a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174a68"); // 0x00174a68
extern "C" u32 __h18_call_0017b068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b068"); // 0x0017b068
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_00127fe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00127fe8"); // 0x00127fe8
extern "C" u32 __h18_call_00128034(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128034"); // 0x00128034
extern "C" u32 __h18_call_00138288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138288"); // 0x00138288
extern "C" u32 __h18_call_00138294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138294"); // 0x00138294
extern "C" u32 __h18_call_002bb270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb270"); // 0x002bb270
extern "C" u32 __h18_call_0015c6bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c6bc"); // 0x0015c6bc
extern "C" u32 __h18_call_001131f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001131f0"); // 0x001131f0


extern "C" u32 __h18_call_0014d960(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d960"); // 0x0014d960
extern "C" u32 __h18_call_0014dac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014dac8"); // 0x0014dac8
extern "C" u32 __h18_call_001545cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001545cc"); // 0x001545cc


extern "C" u32 __h18_call_001294a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001294a8"); // 0x001294a8
extern "C" u32 __h18_call_0013a8f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a8f4"); // 0x0013a8f4
extern "C" u32 __h18_call_00148268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00148268"); // 0x00148268
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4


extern "C" u32 __h18_call_00297724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00297724"); // 0x00297724
extern "C" u32 __h18_call_002b668c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b668c"); // 0x002b668c


extern "C" u32 __h18_call_0011d1f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011d1f0"); // 0x0011d1f0
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8


extern "C" u32 __h18_call_002390dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002390dc"); // 0x002390dc
extern "C" u32 __h18_call_00263534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263534"); // 0x00263534
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c



extern "C" u32 __h18_call_0011c754(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011c754"); // 0x0011c754
extern "C" u32 __h18_call_00128c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128c44"); // 0x00128c44
extern "C" u32 __h18_call_00128c80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128c80"); // 0x00128c80
extern "C" u32 __h18_call_001292a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001292a8"); // 0x001292a8
extern "C" u32 __h18_call_00137138(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00137138"); // 0x00137138
extern "C" u32 __h18_call_00137730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00137730"); // 0x00137730
extern "C" u32 __h18_call_0013a92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a92c"); // 0x0013a92c
extern "C" u32 __h18_call_0014299c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0014299c"); // 0x0014299c
extern "C" u32 __h18_call_00146868(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146868"); // 0x00146868
extern "C" u32 __h18_call_00148438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00148438"); // 0x00148438
extern "C" u32 __h18_call_001484dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001484dc"); // 0x001484dc
extern "C" u32 __h18_call_0014f54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f54c"); // 0x0014f54c
extern "C" u32 __h18_call_00150db8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00150db8"); // 0x00150db8
extern "C" u32 __h18_call_001511e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001511e4"); // 0x001511e4
extern "C" u32 __h18_call_00155774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155774"); // 0x00155774
extern "C" u32 __h18_call_001557bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001557bc"); // 0x001557bc
extern "C" u32 __h18_call_0015a3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a3f4"); // 0x0015a3f4
extern "C" u32 __h18_call_0025cc14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_0025cc14"); // 0x0025cc14
extern "C" u32 __h18_call_0026df40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("NpcRoom_func_0026df40"); // 0x0026df40
extern "C" u32 __h18_call_00281adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00281adc"); // 0x00281adc
extern "C" u32 __h18_call_0028949c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028949c"); // 0x0028949c
extern "C" u32 __h18_call_0028cbd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028cbd0"); // 0x0028cbd0
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002ac42c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac42c"); // 0x002ac42c
extern "C" u32 __h18_call_002ae818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae818"); // 0x002ae818
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b4ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4ea0"); // 0x002b4ea0
extern "C" u32 __h18_call_002b4eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4eb8"); // 0x002b4eb8
extern "C" u32 __h18_call_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84"); // 0x002b5f84
extern "C" u32 __h18_call_002bb978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb978"); // 0x002bb978
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c1494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c1494"); // 0x002c1494
extern "C" u32 __h18_call_002c14b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14b8"); // 0x002c14b8
extern "C" u32 __h18_call_002c14e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14e4"); // 0x002c14e4
extern "C" u32 __h18_call_002c153c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c153c"); // 0x002c153c
extern "C" u32 __h18_call_002c1570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c1570"); // 0x002c1570
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714
extern "C" u32 __h18_call_002c3724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3724"); // 0x002c3724
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c4e28"); // 0x002c4e28
extern "C" u32 __h18_call_002c541c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c541c"); // 0x002c541c
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c5b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c5b04"); // 0x002c5b04
extern "C" u32 __h18_call_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5e3c"); // 0x002c5e3c
extern "C" u32 __h18_call_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f58"); // 0x002c5f58
extern "C" u32 __h18_call_002d8568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d8568"); // 0x002d8568
extern "C" u32 __h18_call_0031bdd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Npc2d_func_0031bdd0"); // 0x0031bdd0
extern "C" u32 __h18_call_00354fbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00354fbc"); // 0x00354fbc


extern "C" u32 AsdTexture_func_002bd730(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd730
extern "C" u32 engine_func_00257e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00257e60
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 engine_func_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5ff4
extern "C" u32 func_00151f64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00151f64
extern "C" u32 func_002977b0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002977b0
extern "C" u32 func_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb5b4


extern "C" u32 Npc2d_func_002860b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002860b4
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_002a0640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0640
extern "C" u32 engine_func_00259760(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259760
extern "C" u32 engine_func_00266d70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00266d70
extern "C" u32 engine_func_00286928(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00286928
extern "C" u32 engine_func_0028949c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028949c
extern "C" u32 engine_func_00289628(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289628
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aea7c
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_00399d4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00399d4c
extern "C" u32 engine_func_003c2ad0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003c2ad0
extern "C" u32 func_0028686c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028686c
extern "C" u32 func_0030a0b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0030a0b8
extern "C" u32 naviMain_func_00291cac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291cac
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aeb2c
extern "C" u32 script_vm_func_0039bdf0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0039bdf0
extern "C" u32 ui_func_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df3c


// Batch 24 A exact ARM/Thumb encodings with preserved bounded literal tails.

// DECOMP_FUNC(0x0015e03c, 64)
extern "C" u32 engine_func_0015e03c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t2 = (a2 << 0x2u);
    u32 t3 = (t0 + (t1 << 0x2u));
    u32 t4 = engine_func_002c5ff4(t3, a1, t2, t1);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t7 = (t5 + a2);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(t7);
    u32 t8 = (static_cast<s32>(t7) >= static_cast<s32>(t6)) ? (0x0u) : (t7);
    if (static_cast<s32>(t7) >= static_cast<s32>(t6)) { *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(t8); }
    return t8;
}

// DECOMP_FUNC(0x0016e47c, 64)
extern "C" u32 __h18_lift_0016e47c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e47c");
extern "C" u32 __h18_lift_0016e47c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r10 = _cfg_clz32(r3);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r3 = (r3) + (r3);
    r9 = (0x20u) - (r10);
    r6 = (((r9) & 0xFFu) >= 32u ? 0u : ((r3) >> ((r9) & 31u)));
    r9 = 0x1u;
    r6 = (r6) + ((((r10 & 0xFFu) >= 32u) ? 0u : (r9 << (r10 & 31u))));
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (!Z) { r6 = (0x1u) - (r6); }
    r6 = _cfg_asr32(r6, 1u);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r2 = (r2) - ((r10 << 1u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (N == V) { return lr; }
    return __h18_call_0016e468(r0, r1, r2, r3);
    return lr;
    return r0;
}

// DECOMP_FUNC(0x00174a7c, 64)
extern "C" u32 __h18_lift_00174a7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174a7c");
extern "C" u32 __h18_lift_00174a7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r10 = _cfg_clz32(r3);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r3 = (r3) + (r3);
    r9 = (0x20u) - (r10);
    r6 = (((r9) & 0xFFu) >= 32u ? 0u : ((r3) >> ((r9) & 31u)));
    r9 = 0x1u;
    r6 = (r6) + ((((r10 & 0xFFu) >= 32u) ? 0u : (r9 << (r10 & 31u))));
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (!Z) { r6 = (0x1u) - (r6); }
    r6 = _cfg_asr32(r6, 1u);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r2 = (r2) - ((r10 << 1u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (N == V) { return lr; }
    return __h18_call_00174a68(r0, r1, r2, r3);
    return lr;
    return r0;
}

// DECOMP_FUNC(0x0017b07c, 64)
extern "C" u32 __h18_lift_0017b07c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b07c");
extern "C" u32 __h18_lift_0017b07c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r10 = _cfg_clz32(r3);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r3 = (r3) + (r3);
    r9 = (0x20u) - (r10);
    r6 = (((r9) & 0xFFu) >= 32u ? 0u : ((r3) >> ((r9) & 31u)));
    r9 = 0x1u;
    r6 = (r6) + ((((r10 & 0xFFu) >= 32u) ? 0u : (r9 << (r10 & 31u))));
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (!Z) { r6 = (0x1u) - (r6); }
    r6 = _cfg_asr32(r6, 1u);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r2 = (r2) - ((r10 << 1u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (N == V) { return lr; }
    return __h18_call_0017b068(r0, r1, r2, r3);
    return lr;
    return r0;
}

// DECOMP_FUNC(0x0019d9d4, 64)
extern "C" u32 __h18_lift_0019d9d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0019d9d4");
extern "C" u32 __h18_lift_0019d9d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x40u);
    r4 = r0;
    r0 = sp;
    r0 = __h18_call_0028cbd0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    s[0] = 0x0u;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x8u), r0);
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0019fe4c, 64)
extern "C" u32 __h18_lift_0019fe4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0019fe4c");
extern "C" u32 __h18_lift_0019fe4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[2] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    s[1] = s[0];
    if (Z) { s[0] = s[2]; }
    if (Z) { goto L_0019fe84; }
    s[0] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { goto L_0019fe84; }
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[0] = s[2]; }
    if (N == V) { _cfg_wr32(r0, s[2]); }
L_0019fe84:;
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

// DECOMP_FUNC(0x001a9f2c, 64)
extern "C" u32 __h18_lift_001a9f2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a9f2c");
extern "C" u32 __h18_lift_001a9f2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43de68u;
    r4 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a9f50; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001a9f50:;
    r6 = 0x0u;
    r0 = r4;
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001aa054, 64)
extern "C" u32 func_001aa054(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002977b0(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xbcu)));
    u32 t3 = (0x2u + (t1 << 0x2u));
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + t3)));
    *reinterpret_cast<u32*>((0x4c4744u + (t4 << 0x2u))) = static_cast<u32>(t0);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t6 = (t5 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t6);
    return 0x1u;
}

// DECOMP_FUNC(0x001b3c28, 64)
extern "C" u32 func_001b3c28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x446d78u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001c1c4c, 64)
extern "C" u32 __h18_lift_001c1c4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c1c4c");
extern "C" u32 __h18_lift_001c1c4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = __h18_call_00297724(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r4 + 0xbcu));
    r2 = 0x2u;
    r3 = _cfg_rd32((r4 + 0xecu));
    r0 = (r2) + ((r0 << 2u));
    r0 = _cfg_rd16((r1 + r0));
    r0 = (r3) + ((r0 << 2u));
    _cfg_wr32(r0, s[0]);
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x001c3da4, 64)
extern "C" u32 __h18_lift_001c3da4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001c3da4");
extern "C" u32 __h18_lift_001c3da4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44d198u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c3dc8; }
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0026df40(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = 0x0u;
    goto L_001c3dd8;
L_001c3dc8:;
    r0 = 0x0u;
    r0 = __h18_call_0026df40(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = 0x1u;
L_001c3dd8:;
    _cfg_wr8((r1 + 0xe8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010fc00, 68)
extern "C" u32 __h18_lift_0010fc00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010fc00");
extern "C" u32 __h18_lift_0010fc00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002bb978(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010fc40; }
    r0 = __h18_call_002c1494(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010fc40; }
    r0 = __h18_call_0011c754(r0, r1, r2, r3);
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = 0xfu;
    r0 = __h18_call_00128c80(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x6u;
    return __h18_call_00128c44(r0, r1, r2, r3);
L_0010fc40:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010ffd8, 68)
extern "C" u32 __h18_lift_0010ffd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010ffd8");
extern "C" u32 __h18_lift_0010ffd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_00110008; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_00110008; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00110018; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return __h18_call_002c14e4(r0, r1, r2, r3);
L_00110008:;
    r0 = __h18_call_002c14e4(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c14b8(r0, r1, r2, r3);
L_00110018:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001181b0, 68)
extern "C" u32 __h18_lift_001181b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001181b0");
extern "C" u32 __h18_lift_001181b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
L_001181b8:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_001181e8; }
    r0 = 0x465024u;
    r0 = __h18_call_002c4244(r0, r1, r2, r3);
    r0 = 0x2dc6c0u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001181b8;
L_001181e8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00122104, 68)
extern "C" u32 __h18_lift_00122104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00122104");
extern "C" u32 __h18_lift_00122104(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4652a8u;
    _cfg_wr32(r4, r0);
    r0 = __h18_call_00137138(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r3 = (~(0x0u)); }
    if (Z) { goto L_0012213c; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
    r2 = _cfg_rd32(r4);
    r3 = r1;
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_0012213c:;
    r0 = r3;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00123a14, 68)
extern "C" u32 __h18_lift_00123a14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00123a14");
extern "C" u32 __h18_lift_00123a14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4c6290u;
    r1 = _cfg_rd32((r4 + 0x15cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x400u; }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x154u));
    r1 = 0x40000001u;
    r0 = (r0) + (0x1u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r1, 29u);
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (r1) + ((r1 << 31u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x154u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013ae84, 68)
extern "C" u32 __h18_lift_0013ae84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013ae84");
extern "C" u32 __h18_lift_0013ae84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, lr);
    r4 = _cfg_get_tls();
    r3 = 0x160042u;
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r3);
    r4 = (r4 + 0x80u);
    r3 = _cfg_rd8((sp + 0x8u));
    _cfg_wr8((r4 + 0x4u), r3);
    _cfg_wr32((r4 + 0xcu), r1);
    _cfg_wr32((r4 + 0x8u), r2);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013b320, 68)
extern "C" u32 __h18_lift_0013b320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b320");
extern "C" u32 __h18_lift_0013b320(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_get_tls();
    r1 = 0x3e0080u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd8((sp + 0x4u));
    _cfg_wr8((r4 + 0x8u), r0);
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013b3f0, 68)
extern "C" u32 __h18_lift_0013b3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b3f0");
extern "C" u32 __h18_lift_0013b3f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0xb0040u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0013b428; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0013b428:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014661c, 68)
extern "C" u32 __h18_lift_0014661c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014661c");
extern "C" u32 __h18_lift_0014661c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0xd8a103f7u; }
    if (Z) { goto L_00146650; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r4 = r0;
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = 0x40b594u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32(r5, r0);
L_00146650:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001466e8, 68)
extern "C" u32 __h18_lift_001466e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001466e8");
extern "C" u32 __h18_lift_001466e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r4 = 0x472a50u;
    _cfg_wr8(r0, r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014671c; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = 0x40b594u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32(r4, r0);
L_0014671c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    if (Z) { r5 = (r6) - (((r7 >= 32u) ? 0u : (r0 << (r7 & 31u)))); }
    return r0;
}

// DECOMP_FUNC(0x001467ec, 68)
extern "C" u32 __h18_lift_001467ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001467ec");
extern "C" u32 __h18_lift_001467ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, lr);
    r5 = r2;
    r4 = _cfg_get_tls();
    r1 = 0x20040u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    r1 = _cfg_rd16((sp + 0x4u));
    _cfg_wr16((r4 + 0x4u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00146824; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00146824:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00146920, 68)
extern "C" u32 __h18_lift_00146920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146920");
extern "C" u32 __h18_lift_00146920(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, lr);
    r5 = r2;
    r4 = _cfg_get_tls();
    r1 = 0x10040u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    r1 = _cfg_rd16((sp + 0x4u));
    _cfg_wr16((r4 + 0x4u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00146958; }
    r0 = _cfg_rd16((r4 + 0x8u));
    _cfg_wr16(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00146958:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00146f44, 68)
extern "C" u32 func_00146f44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131eu + a0)));
    u32 t2 = (a0 + (t1 << 0x2u));
    u32 t3 = (t2 + 0x1000u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0xa0u)));
    *reinterpret_cast<u16*>((t4 + 0xbcu)) = static_cast<u16>(a1);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0xc0u)));
    u32 t6 = (t5 | 0x10000u);
    *reinterpret_cast<u32*>((t4 + 0xc0u)) = static_cast<u32>(t6);
    return t4;
}

// DECOMP_FUNC(0x00147128, 68)
extern "C" u32 func_00147128(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131eu + a0)));
    u32 t2 = (a0 + (t1 << 0x2u));
    u32 t3 = (t2 + 0x1000u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0xa0u)));
    *reinterpret_cast<u16*>((t4 + 0x10u)) = static_cast<u16>(a1);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    u32 t6 = (t5 | 0x8000u);
    *reinterpret_cast<u32*>(t4) = static_cast<u32>(t6);
    return t4;
}

// DECOMP_FUNC(0x0014c368, 68)
extern "C" u32 __h18_lift_0014c368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014c368");
extern "C" u32 __h18_lift_0014c368(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4219b0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32((r0 + 0x8u), r4);
    r0 = (r0 + 0x8u);
    r0 = (r0) + (0x4u);
    r0 = __h18_call_00150db8(r0, r1, r2, r3);
    r2 = 0x421924u;
    r1 = 0x1u;
    r3 = (r2) + (0x20u);
    _cfg_wr32(r0, r3);
    r0 = (r0 - 0xcu);
    _cfg_wr32(r0, r2);
    _cfg_wr8((r0 + 0x260u), r4);
    _cfg_wr8((r0 + 0x261u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d404, 68)
extern "C" u32 engine_func_0014d404(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x3cu)));
    u32 t2 = func_00151f64(t1, a1, a2, a3);
    if (t2 == 0x0u) return t2;
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    *reinterpret_cast<u32*>(a2) = static_cast<u32>(t3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x4u)));
    *reinterpret_cast<u32*>((a2 + 0x4u)) = static_cast<u32>(t4);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0xcu)));
    u32 t6 = (t2 + t5);
    *reinterpret_cast<u32*>((a2 + 0x8u)) = static_cast<u32>(t6);
    return 0x1u;
}

// DECOMP_FUNC(0x00152298, 68)
extern "C" u32 __h18_lift_00152298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152298");
extern "C" u32 __h18_lift_00152298(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r2;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = __h18_call_00155774(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_001522d8; }
    r0 = _cfg_rd32(r5);
    _cfg_wr32(r4, r0);
    r0 = r5;
    r0 = __h18_call_001557bc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd8((r5 + 0x4u));
    _cfg_wr8((r4 + 0x8u), r0);
    r0 = 0x1u;
L_001522d8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00153a14, 68)
extern "C" u32 __h18_lift_00153a14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153a14");
extern "C" u32 __h18_lift_00153a14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x24u));
    r3 = r1;
    r12 = r2;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00153a34; }
    r1 = r2;
    r0 = r3;
    return __h18_call_002c3b48(r0, r1, r2, r3);
L_00153a34:;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00153a50; }
    r0 = 0x4765e4u;
    r1 = r12;
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = r3;
    return __h18_call_002c4450(r0, r1, r2, r3);
L_00153a50:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015736c, 68)
extern "C" u32 __h18_lift_0015736c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015736c");
extern "C" u32 __h18_lift_0015736c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = 0x3f800000u;
    s[2] = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_rd32((r0 + 0x44u));
    if (!C) { s[1] = s[2]; }
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_001573a4; }
    r1 = _cfg_rd16((r0 + 0x20u));
    _cfg_wr32((r0 + 0x44u), s[1]);
    r1 = (r1) | (0x8u);
    _cfg_wr16((r0 + 0x20u), r1);
L_001573a4:;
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

// DECOMP_FUNC(0x001a9e24, 68)
extern "C" u32 __h18_lift_001a9e24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a9e24");
extern "C" u32 __h18_lift_001a9e24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x24u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a9e50; }
    r1 = _cfg_rd32((r4 + 0x2cu));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_001a9e50; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r5);
L_001a9e50:;
    r0 = _cfg_rd32((r4 + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a9e64; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r5);
L_001a9e64:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001b4238, 68)
extern "C" u32 __h18_lift_001b4238(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001b4238");
extern "C" u32 __h18_lift_001b4238(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x447a10u;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_001b4274; }
L_001b4250:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00281adc(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_001b4250; }
L_001b4274:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c0854, 68)
extern "C" u32 __h18_lift_001c0854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001c0854");
extern "C" u32 __h18_lift_001c0854(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = __h18_call_002c3724(r0, r1, r2, r3);
    r2 = r4;
    r3 = r5;
    r0 = __h18_call_00354fbc(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r0 = (r4) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_001c088c; }
    r1 = 0x465228u;
    r0 = 0x1u;
    _cfg_wr8(r1, r0);
L_001c088c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dd9f4, 68)
extern "C" u32 script_vm_func_001dd9f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 > 0x500u) ? (0x0u) : (a0);
    if (a0 > 0x500u) return t0;
    u32 t1 = (t0 + (t0 << 0x2u));
    u32 t2 = (t1 + (t0 << 0x3u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t4 = (t3 + (t2 << 0x2u));
    u32 t5 = (t4 + 0xc000u);
    u32 t6 = (t5 + 0x1f8u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u8*>((t6 + 0x16u)));
    u32 t8 = (t7 & ~(0x2u));
    u32 t9 = (t8 | (a1 << 0x1u));
    *reinterpret_cast<u8*>((t6 + 0x16u)) = static_cast<u8>(t9);
    return 0x1u;
}

// DECOMP_FUNC(0x001e192c, 68)
extern "C" u32 __h18_lift_001e192c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001e192c");
extern "C" u32 __h18_lift_001e192c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r0 = r1;
    r4 = r2;
    r3 = 0x80u;
    r2 = 0x1u;
    r1 = sp;
    r0 = __h18_call_002c5e3c(r0, r1, r2, r3);
    r6 = r0;
    r1 = r0;
    r2 = _cfg_rd32(sp);
    r3 = r4;
    r0 = r5;
    r0 = __h18_call_0025cc14(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ed280, 68)
extern "C" u32 __h18_lift_001ed280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ed280");
extern "C" u32 __h18_lift_001ed280(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r2 = r0;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0031bdd0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_001ed2bc; }
    r0 = __h18_call_002d8568(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_0028949c(r0, r1, r2, r3);
L_001ed2bc:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001130bc, 72)
extern "C" u32 __h18_lift_001130bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001130bc");
extern "C" u32 __h18_lift_001130bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4c6290u;
    r2 = _cfg_rd32((r1 + 0x164u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_001130fc; }
    (void)_cfg_sub_f(r0, 0x700u, N, Z, C, V);
    r2 = 0x190u;
    if (Z) { goto L_001130f4; }
    r3 = (r0) - (0x700u);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { r2 = 0x320u; }
    if (Z) { _cfg_wr32((r1 + 0x8u), r2); }
    if (Z) { goto L_001130f8; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001130fc; }
L_001130f4:;
    _cfg_wr32((r1 + 0x8u), r2);
L_001130f8:;
    _cfg_wr32((r1 + 0x164u), r0);
L_001130fc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00126344, 72)
extern "C" u32 script_vm_func_00126344(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e2e8u));
    *reinterpret_cast<u8*>((t0 + 0x4u)) = static_cast<u8>(0x1u);
    u32 t1 = script_vm_func_002aeb2c(0x0u, 0x0u, a2, a3);
    u32 t2 = engine_func_002aea7c(0x0u, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e2e8u));
    if (t3 == 0x0u) return t3;
    u32 t4 = engine_func_002c4360(t3, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x44e2e8u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00126edc, 72)
extern "C" u32 __h18_lift_00126edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00126edc");
extern "C" u32 __h18_lift_00126edc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r1 = _cfg_rd32(r0);
    sp = (sp) - (0x9cu);
    r2 = 0x9cu;
    r1 = (r1) + (0x1u);
    _cfg_wr32(r0, r1);
    r0 = 0x4e64c0u;
    r1 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    sp = (sp) + (0x9cu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128408, 72)
extern "C" u32 __h18_lift_00128408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128408");
extern "C" u32 __h18_lift_00128408(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x44e458u;
    r0 = _cfg_rd8((r6 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x4c64a4u; }
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_00128444; }
L_00128424:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00128424; }
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x2u), r0);
L_00128444:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128fa8, 72)
extern "C" u32 __h18_lift_00128fa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128fa8");
extern "C" u32 __h18_lift_00128fa8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44e7c0u;
    r0 = _cfg_rd8s(r4);
    r1 = _cfg_rd8s((r4 + 0x1u));
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00128fe4; }
    r1 = 0x1u;
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002c541c(r0, r1, r2, r3);
    r5 = 0x1u;
    r0 = 0x4e6f64u;
    r1 = r5;
    _cfg_wr8((r4 + 0x2u), r5);
    r0 = __h18_call_001292a8(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x1u), r5);
L_00128fe4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00131308, 72)
extern "C" u32 __h18_lift_00131308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00131308");
extern "C" u32 __h18_lift_00131308(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_001484dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_0013134c; }
    r0 = r4;
    r0 = __h18_call_002ac42c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { r0 = (r0) - (0x1u); }
    if (!Z) { goto L_0013134c; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_00148438(r0, r1, r2, r3);
    r0 = (~(0x0u));
L_0013134c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00139b64, 72)
extern "C" u32 __h18_lift_00139b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139b64");
extern "C" u32 __h18_lift_00139b64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r1 = 0x44e458u;
    r4 = r0;
    r0 = 0xc8a0a7f8u;
    r12 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139b9c; }
    r3 = r2;
    r2 = r5;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r12;
    return __h18_call_00146868(r0, r1, r2, r3);
L_00139b9c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00146868, 72)
extern "C" u32 __h18_lift_00146868(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146868");
extern "C" u32 __h18_lift_00146868(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r12 = 0xd0082u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = 0x400u;
    r1 = (r1) | ((r3 << 14u));
    lr = (r4) + (0xcu);
    r1 = (r1) | (0x2u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00146fd8, 72)
extern "C" u32 func_00146fd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131eu + a0)));
    u32 t2 = (a0 + (t1 << 0x2u));
    u32 t3 = (t2 + 0x1000u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0xa0u)));
    *reinterpret_cast<u16*>((t4 + 0x18u)) = static_cast<u16>(a1);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    u32 t6 = (t5 | 0x8000000u);
    *reinterpret_cast<u32*>(t4) = static_cast<u32>(t6);
    return 0x1u;
}

// DECOMP_FUNC(0x001470e0, 72)
extern "C" u32 func_001470e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131eu + a0)));
    u32 t2 = (a0 + (t1 << 0x2u));
    u32 t3 = (t2 + 0x1000u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0xa0u)));
    *reinterpret_cast<u16*>((t4 + 0x16u)) = static_cast<u16>(a1);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    u32 t6 = (t5 | 0x4000000u);
    *reinterpret_cast<u32*>(t4) = static_cast<u32>(t6);
    return 0x1u;
}

// DECOMP_FUNC(0x0014716c, 72)
extern "C" u32 func_0014716c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131eu + a0)));
    u32 t2 = (a0 + (t1 << 0x2u));
    u32 t3 = (t2 + 0x1000u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0xa0u)));
    *reinterpret_cast<u16*>((t4 + 0x1au)) = static_cast<u16>(a1);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    u32 t6 = (t5 | 0x10000000u);
    *reinterpret_cast<u32*>(t4) = static_cast<u32>(t6);
    return 0x1u;
}

// DECOMP_FUNC(0x001ab7e8, 72)
extern "C" u32 engine_func_001ab7e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = Npc2d_func_002860b4(t0, 0x0u, t1, 0u);
    u32 t3 = engine_func_00289628(t2, 0u, 0u, 0u);
    u32 t4 = engine_func_0028949c(t2, 0u, 0u, 0u);
    u32 t5 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x001ed2e4, 72)
extern "C" u32 engine_func_001ed2e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00266d70(0x1u, 0u, 0u, 0u);
    u32 t2 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t2, 4);
    u32 t3 = func_0030a0b8(t0, 0u, 0u, 0u);
    u32 t4 = engine_func_00289628(t3, 0u, 0u, 0u);
    u32 t5 = engine_func_00259760(t3, 0u, 0u, 0u);
    u32 t6 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0010fb9c, 76)
extern "C" u32 __h18_lift_0010fb9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010fb9c");
extern "C" u32 __h18_lift_0010fb9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44e458u;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010fbd8; }
    r0 = 0x4c64c4u;
    r0 = __h18_call_0011d1f0(r0, r1, r2, r3);
    r0 = (r4) + (0x14u);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0x407f28u;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x8u), r1);
    r4 = (r4 + 0x8u);
    _cfg_wr32((r4 + 0xcu), r0);
L_0010fbd8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00120008, 76)
extern "C" u32 __h18_lift_00120008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00120008");
extern "C" u32 __h18_lift_00120008(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r1);
    r4 = r1;
    r2 = 0x4u;
    r1 = 0x10u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012004c; }
    r1 = 0x421024u;
    r2 = _cfg_rd32(r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32((r0 + 0x8u), r2);
    r2 = 0x1u;
    _cfg_wr8((r0 + 0xcu), r2);
L_0012004c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00126d88, 76)
extern "C" u32 __h18_lift_00126d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00126d88");
extern "C" u32 __h18_lift_00126d88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44d0f8u;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (C) { goto L_00126dc8; }
    r0 = 0x4c40f8u;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = ((r4 << 3u)) - (r4);
    r0 = _cfg_rd32((r0 + (r1 << 4u)));
    r1 = 0x2u;
    r0 = __h18_call_0015a3f4(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x4c40f8u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_00126dc8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00126ddc, 76)
extern "C" u32 __h18_lift_00126ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00126ddc");
extern "C" u32 __h18_lift_00126ddc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44d0f8u;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (C) { goto L_00126e1c; }
    r0 = 0x4c40f8u;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = ((r4 << 3u)) - (r4);
    r0 = _cfg_rd32((r0 + (r1 << 4u)));
    r1 = 0x0u;
    r0 = __h18_call_0015a3f4(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x4c40f8u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_00126e1c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128cbc, 76)
extern "C" u32 __h18_lift_00128cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128cbc");
extern "C" u32 __h18_lift_00128cbc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r12 = 0xb00c2u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = 0xcu;
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = 0x471b64u;
    r1 = (r2) | ((r1 << 5u));
    _cfg_wr32((r4 + 0x10u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00129c70, 76)
extern "C" u32 battle_func_00129c70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x471a70u + 0x1cu)));
    if (a1 >= 0x7u) return 0x0u;
    u32 t1 = engine_func_002c3aa8(t0, a1, a2, a3);
    u32 t2 = (t0 + (a1 << 0x2u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x10u)));
    *reinterpret_cast<u32*>((t2 + 0x10u)) = static_cast<u32>(a0);
    u32 t4 = engine_func_002c3a24(t0, t2, 0u, 0u);
    return t3;
}

// DECOMP_FUNC(0x001371a0, 76)
extern "C" u32 __h18_lift_001371a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001371a0");
extern "C" u32 __h18_lift_001371a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    r7 = r0;
    lr = (sp) + (0x40u);
    r8 = r1;
    r9 = r2;
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r4 = _cfg_rd32(_b + 12u);
    r5 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r12 = _cfg_rd32(_b + 24u);
    }
    lr = (sp) + (0x4u);
    _cfg_wr32(sp, r3);
    r3 = r9;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r4);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r12);
    }
    r2 = r8;
    r1 = r7;
    r0 = 0x4c6290u;
    r0 = _cfg_rd32((r0 + 0x9cu));
    r0 = __h18_call_00137730(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x0013728c, 76)
extern "C" u32 __h18_lift_0013728c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013728c");
extern "C" u32 __h18_lift_0013728c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    lr = (sp) + (0x28u);
    r4 = r0;
    r5 = r1;
    r6 = r2;
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    lr = (sp) + (0x4u);
    _cfg_wr32(sp, r3);
    r3 = r6;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = r5;
    r1 = r4;
    r0 = 0x4c6290u;
    r0 = _cfg_rd32((r0 + 0x9cu));
    r0 = __h18_call_0014299c(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013e224, 76)
extern "C" u32 __h18_lift_0013e224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013e224");
extern "C" u32 __h18_lift_0013e224(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x4u;
    r1 = 0x10u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013e268; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr8((r0 + 0x8u), r1);
    r1 = 0x421104u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0xcu), r5);
L_0013e268:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013e558, 76)
extern "C" u32 __h18_lift_0013e558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013e558");
extern "C" u32 __h18_lift_0013e558(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x4u;
    r1 = 0x10u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013e59c; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr8((r0 + 0x8u), r1);
    r1 = 0x42114cu;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0xcu), r5);
L_0013e59c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013e60c, 76)
extern "C" u32 __h18_lift_0013e60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013e60c");
extern "C" u32 __h18_lift_0013e60c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x4u;
    r1 = 0x10u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013e650; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr8((r0 + 0x8u), r1);
    r1 = 0x4211f4u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0xcu), r5);
L_0013e650:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001448b4, 76)
extern "C" u32 __h18_lift_001448b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001448b4");
extern "C" u32 __h18_lift_001448b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00127fe8(r0, r1, r2, r3);
    r0 = __h18_call_00128034(r0, r1, r2, r3);
    r0 = __h18_call_00138288(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x4u));
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { r0 = __h18_call_00138294(r0, r1, r2, r3); }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x9" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x9u, r0, r1, r2, r3);
#endif

    return r0;
    return r0;
}

// DECOMP_FUNC(0x00145e30, 76)
extern "C" u32 __h18_lift_00145e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00145e30");
extern "C" u32 __h18_lift_00145e30(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x11dcu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r0) + (0x1000u);
    r1 = _cfg_rd8((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { s[1] = _cfg_rd32((r4 + 0x1d8u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { goto L_00145e6c; }
    _cfg_wr32((r4 + 0x1d8u), s[0]);
    r2 = _cfg_rd32((r0 + 0x52cu));
    r1 = (r0) + (0x1000u);
    r1 = (r1) + (0x1ccu);
    r0 = r2;
    r0 = __h18_call_002b668c(r0, r1, r2, r3);
L_00145e6c:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x1dcu), r0);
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

// DECOMP_FUNC(0x0014ff34, 76)
extern "C" u32 __h18_lift_0014ff34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014ff34");
extern "C" u32 __h18_lift_0014ff34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r3 = 0x400042u;
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r3);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = 0x4656b0u;
    r1 = (r2) | ((r1 << 14u));
    r1 = (r1) | (0x2u);
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00150ddc, 76)
extern "C" u32 __h18_lift_00150ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00150ddc");
extern "C" u32 __h18_lift_00150ddc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = 0x0u;
L_00150de8:;
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_0014d960(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00150e24; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_001545cc(r0, r1, r2, r3);
    __sync_synchronize();
    r1 = _cfg_rd32(sp);
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_0014dac8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00150de8;
L_00150e24:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ad888, 76)
extern "C" u32 __h18_lift_001ad888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ad888");
extern "C" u32 __h18_lift_001ad888(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44e140u;
    r0 = _cfg_rd8s((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001ad8c0; }
    r0 = 0x1au;
    r0 = __h18_call_002c4e28(r0, r1, r2, r3);
    r4 = 0x0u;
L_001ad8a8:;
    r1 = r4;
    r0 = 0x1au;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001ad8a8; }
L_001ad8c0:;
    r0 = _cfg_rd8((r5 + 0x1u));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r5 + 0x1u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001db464, 76)
extern "C" u32 __h18_lift_001db464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001db464");
extern "C" u32 __h18_lift_001db464(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r5 = 0x464fa8u;
    r0 = _cfg_rd32((r5 + 0x4u));
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_00263534(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_001db4a4; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32((r1 + 0x210u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r1; }
    if (!Z) { r4 = 0x1u; }
    if (Z) { r0 = __h18_call_002390dc(r0, r1, r2, r3); }
L_001db4a4:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dcfbc, 76)
extern "C" u32 engine_func_001dcfbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t3 = (static_cast<s32>(t1) < static_cast<s32>(0x0u)) ? (0x0u) : (t1);
    u32 t4 = (static_cast<s32>(t2) < static_cast<s32>(0x0u)) ? (0x0u) : (t2);
    u32 t5 = camp_func_002a0640(t0, t3, t4, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0011d564, 80)
extern "C" u32 __h18_lift_0011d564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d564");
extern "C" u32 __h18_lift_0011d564(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r6 = r3;
    r4 = _cfg_get_tls();
    r2 = 0x20080u;
    _cfg_wr32((r4 + 0x80u), r2);
    r4 = (r4 + 0x80u);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0011d5a8; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0011d5a8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d728, 80)
extern "C" u32 __h18_lift_0011d728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d728");
extern "C" u32 __h18_lift_0011d728(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r5 = 0x1f0084u;
    r12 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r5);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x4u);
    _cfg_wr32((r4 + 0x10u), r3);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = (r12) | ((r2 << 14u));
    r0 = (r0) | (0x2u);
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00126fcc, 80)
extern "C" u32 __h18_lift_00126fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00126fcc");
extern "C" u32 __h18_lift_00126fcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4d42c8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x209u;
    _cfg_wr32((r1 + 0x10u), r0);
    r0 = 0x4d42c8u;
    r1 = r4;
    r0 = __h18_call_001294a8(r0, r1, r2, r3);
    r1 = 0x126ff0u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = r4;
    r0 = __h18_call_0013a8f4(r0, r1, r2, r3);
    r1 = 0x127004u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00127010; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002bbd10(r0, r1, r2, r3);
L_00127010:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00139ae0, 80)
extern "C" u32 __h18_lift_00139ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00139ae0");
extern "C" u32 __h18_lift_00139ae0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_get_tls();
    r3 = 0x10082u;
    _cfg_wr32((r4 + 0x80u), r3);
    r4 = (r4 + 0x80u);
    r12 = (r4) + (0x4u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0xcu;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0x472a50u;
    r1 = (r2) | ((r1 << 4u));
    _cfg_wr32((r4 + 0xcu), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00146f88, 80)
extern "C" u32 func_00146f88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = (a1 > 0x8000u) ? (0x8000u) : (a1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131eu + a0)));
    u32 t3 = (a0 + (t2 << 0x2u));
    u32 t4 = (t3 + 0x1000u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0xa0u)));
    *reinterpret_cast<u16*>((t5 + 0x22u)) = static_cast<u16>(t1);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>(t5));
    u32 t7 = (t6 | 0x80000000u);
    *reinterpret_cast<u32*>(t5) = static_cast<u32>(t7);
    return 0x1u;
}

// DECOMP_FUNC(0x00147c98, 80)
extern "C" u32 __h18_lift_00147c98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00147c98");
extern "C" u32 __h18_lift_00147c98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r3;
    r6 = _cfg_rd32((sp + 0x10u));
    r4 = _cfg_get_tls();
    r12 = 0x130042u;
    r3 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0xcu), r1);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00147ce0; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00147ce0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014ad08, 80)
extern "C" u32 __h18_lift_0014ad08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014ad08");
extern "C" u32 __h18_lift_0014ad08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r3 = 0x44e8d8u;
    r4 = 0x0u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x80000000u, N, Z, C, V);
    if (Z) { goto L_0014ad30; }
    (void)_cfg_sub_f(r12, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_0014ad4c; }
    goto L_0014ad40;
L_0014ad30:;
    r3 = _cfg_rd32(r3);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r4 = (r4) | (r0);
    goto L_0014ad4c;
L_0014ad40:;
    r3 = _cfg_rd32((r3 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r4 = (r4) | (r0);
L_0014ad4c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014c87c, 80)
extern "C" u32 __h18_lift_0014c87c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014c87c");
extern "C" u32 __h18_lift_0014c87c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_001511e4(r0, r1, r2, r3);
    r1 = 0x421a5cu;
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x48u), r2);
    _cfg_wr32(r0, r1);
    r3 = (r1) + (0x30u);
    _cfg_wr32((r0 + 0x4cu), r2);
    _cfg_wr32((r0 + 0x44u), r3);
    _cfg_wr32((r0 + 0xd0u), r2);
    _cfg_wr32((r0 + 0xd4u), r2);
    r1 = 0x150ef8u;
    r3 = 0x8u;
    r2 = 0x340u;
    r0 = (r0) + (0xd8u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r0 = (r0) - (0xd8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014feac, 80)
extern "C" u32 __h18_lift_0014feac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014feac");
extern "C" u32 __h18_lift_0014feac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r5 = 0x1e0084u;
    r12 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r5);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x4u);
    _cfg_wr32((r4 + 0x10u), r3);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = (r12) | ((r2 << 14u));
    r0 = (r0) | (0x2u);
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d3fc, 80)
extern "C" u32 func_0015d3fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131au + a0)));
    u32 t2 = (t1 & 0x1u);
    u32 t3 = (t2 + (t2 << 0x1u));
    u32 t4 = (a0 + (t3 << 0x5u));
    u32 t5 = (t4 + (a1 << 0x2u));
    u32 t6 = (t5 + 0x1000u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0xb0u)));
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>(t7));
    u32 t9 = (t8 | 0x20000000u);
    *reinterpret_cast<u32*>(t7) = static_cast<u32>(t9);
    return 0x1u;
}

// DECOMP_FUNC(0x0015e458, 80)
extern "C" u32 __h18_lift_0015e458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e458");
extern "C" u32 __h18_lift_0015e458(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    _cfg_wr32(r1, r5);
    _cfg_wr8((r1 + 0x17u), r5);
    _cfg_wr8((r1 + 0x15u), r5);
    r4 = r1;
    _cfg_wr32((r1 + 0x8u), r5);
    r0 = __h18_call_002bb270(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_0015c6bc(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr8((r4 + 0x14u), r5);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e4a4; }
    r2 = _cfg_rd32((r4 + 0x10u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x3u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0015e4a4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015f2b8, 80)
extern "C" u32 func_0015f2b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131au + a0)));
    u32 t2 = (t1 & 0x1u);
    u32 t3 = (t2 + (t2 << 0x1u));
    u32 t4 = (a0 + (t3 << 0x5u));
    u32 t5 = (t4 + (a1 << 0x2u));
    u32 t6 = (t5 + 0x1000u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0xb0u)));
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>(t7));
    u32 t9 = (t8 | 0x10u);
    *reinterpret_cast<u32*>(t7) = static_cast<u32>(t9);
    return 0x1u;
}

// DECOMP_FUNC(0x001ed6d0, 80)
extern "C" u32 __h18_lift_001ed6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ed6d0");
extern "C" u32 __h18_lift_001ed6d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43dcc8u;
    r0 = _cfg_rd8s(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001ed70c; }
    r1 = 0x0u;
    r0 = 0xdu;
    r0 = __h18_call_002c5b04(r0, r1, r2, r3);
    r4 = 0x0u;
L_001ed6f4:;
    r1 = r4;
    r0 = 0xdu;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_001ed6f4; }
L_001ed70c:;
    r0 = _cfg_rd8(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr8(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010f564, 84)
extern "C" u32 __h18_lift_0010f564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0010f564");
extern "C" u32 __h18_lift_0010f564(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x472a58u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f5a8; }
    r0 = __h18_call_002c1570(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0010f5ac; }
    r0 = 0x40b59du;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = 0x40b59du;
    r0 = 0x472a58u;
    r3 = 0x0u;
    r0 = __h18_call_002c153c(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0010f5ac; }
L_0010f5a8:;
    r0 = 0x0u;
L_0010f5ac:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010f888, 84)
extern "C" u32 __h18_lift_0010f888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f888");
extern "C" u32 __h18_lift_0010f888(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x14u);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x40b684u;
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd32(r0);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_001131f0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8u));
    r3 = 0x1u;
    r2 = (sp) + (0xcu);
    r0 = sp;
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x3a" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x3au, r0, r1, r2, r3);
#endif

    r0 = _cfg_rd32((sp + 0x8u));
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = _cfg_rd32(sp);
    sp = (sp) + (0x14u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d610, 84)
extern "C" u32 __h18_lift_0011d610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d610");
extern "C" u32 __h18_lift_0011d610(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r12 = 0x2c0044u;
    r3 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    _cfg_wr32((r4 + 0xcu), r2);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = (r3) | ((r1 << 14u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = 0x4656b0u;
    r1 = (r1) | (0x2u);
    _cfg_wr32((r4 + 0x10u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d664, 84)
extern "C" u32 __h18_lift_0011d664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d664");
extern "C" u32 __h18_lift_0011d664(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r12 = 0x270044u;
    r3 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    _cfg_wr32((r4 + 0xcu), r2);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = (r3) | ((r1 << 14u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = 0x4656b0u;
    r1 = (r1) | (0x2u);
    _cfg_wr32((r4 + 0x10u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013b148, 84)
extern "C" u32 __h18_lift_0013b148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b148");
extern "C" u32 __h18_lift_0013b148(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r6 = r2;
    r7 = r3;
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r12 = (sp) + (0x4u);
    r3 = r7;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00148268(r0, r1, r2, r3);
    r1 = 0x13b188u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    r0 = _cfg_rd8s((sp + 0x4u));
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00146758, 84)
extern "C" u32 __h18_lift_00146758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146758");
extern "C" u32 __h18_lift_00146758(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r5 = r1;
    r1 = 0x44e458u;
    r4 = r0;
    r0 = 0xc8a0a7f8u;
    sp = (sp) - (0xcu);
    r12 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { _cfg_wr16(r3, r1); }
    if (Z) { goto L_0014679c; }
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = r5;
    r2 = 0x0u;
    r1 = r4;
    r0 = r12;
    r0 = __h18_call_0014f54c(r0, r1, r2, r3);
L_0014679c:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00147020, 84)
extern "C" u32 func_00147020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = (a1 >= 0x8000u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x14706cu))) : (a1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131eu + a0)));
    u32 t3 = (a0 + (t2 << 0x2u));
    u32 t4 = (t3 + 0x1000u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0xa0u)));
    *reinterpret_cast<u16*>((t5 + 0x1cu)) = static_cast<u16>(t1);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>(t5));
    u32 t7 = (t6 | 0x20000000u);
    *reinterpret_cast<u32*>(t5) = static_cast<u32>(t7);
    return 0x1u;
}

// DECOMP_FUNC(0x00147bb8, 84)
extern "C" u32 __h18_lift_00147bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147bb8");
extern "C" u32 __h18_lift_00147bb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_get_tls();
    r4 = 0x40080u;
    r12 = 0x0u;
    _cfg_wr32((r5 + 0x80u), r4);
    r5 = (r5 + 0x80u);
    r6 = (r5) + (0x4u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = _cfg_get_tls();
    r4 = (r1) + (0x180u);
    r1 = (r12) | ((r3 << 14u));
    r1 = (r1) | (0x2u);
    { u32 _a = r4; r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _a = r4; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    if (N == V) { r0 = _cfg_rd32((r5 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014fbe8, 84)
extern "C" u32 __h18_lift_0014fbe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014fbe8");
extern "C" u32 __h18_lift_0014fbe8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x18u);
    r4 = r0;
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014fc14; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r6);
L_0014fc14:;
    r0 = (r5) + (0x10u);
    r4 = r0;
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014fc34; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r6);
L_0014fc34:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015f00c, 84)
extern "C" u32 func_0015f00c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131au + a0)));
    u32 t2 = (t1 & 0x1u);
    u32 t3 = (t2 + (t2 << 0x1u));
    u32 t4 = (a0 + (t3 << 0x5u));
    u32 t5 = (t4 + (a1 << 0x2u));
    u32 t6 = (t5 + 0x1000u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0xb0u)));
    *reinterpret_cast<u8*>((t7 + 0xa0u)) = static_cast<u8>(0x1u);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>(t7));
    u32 t9 = (t8 | 0x10000u);
    *reinterpret_cast<u32*>(t7) = static_cast<u32>(t9);
    return 0x1u;
}

// DECOMP_FUNC(0x001924a8, 84)
extern "C" u32 engine_func_001924a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = naviMain_func_00291cac(0x1u, 0x0u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    if (t1 != 0x0u) {
        u32 t2 = (t1 + 0x12000u);
        u32 t3 = (t2 + 0x334u);
        u32 t4 = engine_func_003c2ad0(t3, 0x8u, 0u, 0u);
        u32 t5 = (t1 + 0x40u);
        u32 t6 = engine_func_00399d4c(t5, 0u, 0u, 0u);
        u32 t7 = (t1 + 0x40u);
        u32 t8 = script_vm_func_0039bdf0(t7, 0u, 0u, 0u);
    }
    u32 t9 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    *reinterpret_cast<u8*>((t9 + 0xau)) = static_cast<u8>(0x1u);
    return t9;
}

// DECOMP_FUNC(0x001a14e4, 84)
extern "C" u32 __h18_lift_001a14e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001a14e4");
extern "C" u32 __h18_lift_001a14e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a1530; }
    (void)_cfg_sub_f(r0, 0x1f4u, N, Z, C, V);
    if (C && !Z) { r0 = 0x0u; }
    if (C && !Z) { goto L_001a1530; }
    r1 = 0x43e2a8u;
    r2 = _cfg_asr32(r2, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r3 = 0x1u;
    r2 = (r0) + ((r2 >> 29u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x88u);
    r1 = (r1) + (_cfg_asr32(r2, 3u));
    r1 = (r1) + (0x24800u);
    r2 = (r2) & ~(0x7u);
    r1 = (r1) + (0x33cu);
    r2 = (r0) - (r2);
    r0 = _cfg_rd8(r1);
    r0 = (r0) & (((r2 >= 32u) ? 0u : (r3 << (r2 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
L_001a1530:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a8104, 84)
extern "C" u32 __h18_lift_001a8104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001a8104");
extern "C" u32 __h18_lift_001a8104(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r1 = _cfg_rd16((r6 + 0x28u));
    r0 = _cfg_rd16((r0 + 0x28u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001a8154; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x24u));
    r0 = _cfg_rd16((r0 + 0x24u));
    r0 = (r2) - (r0);
L_001a8154:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dc7b4, 84)
extern "C" u32 engine_func_001dc7b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = ui_func_0028df3c(0x0u, a1, a2, a3);
    u32 t1 = func_0028686c(t0, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t3 = engine_func_00289640(t2, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t4 = engine_func_00286928(t1, t2, t3, 0xbu);
    return t4;
}

// DECOMP_FUNC(0x001eca84, 84)
extern "C" u32 engine_func_001eca84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = ui_func_0028df3c(0x0u, a1, a2, a3);
    u32 t1 = func_0028686c(t0, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t3 = engine_func_00289640(t2, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t4 = engine_func_00286928(t1, t2, t3, 0xeu);
    return t4;
}

// DECOMP_FUNC(0x001f4a54, 84)
extern "C" u32 engine_func_001f4a54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x44u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    u32 t2 = engine_func_00257e60(t1, t0, a2, 0x10000u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    *reinterpret_cast<u32*>((t3 + 0xcu)) = static_cast<u32>(0x2000000u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    *reinterpret_cast<u32*>((t4 + 0x3cu)) = static_cast<u32>(0x1u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    *reinterpret_cast<u32*>((t5 + 0x40u)) = static_cast<u32>(0x1u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    *reinterpret_cast<u32*>((t6 + 0x38u)) = static_cast<u32>(0x0u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    u32 t8 = AsdTexture_func_002bd730(t7, t6, t3, 0u);
    *reinterpret_cast<u8*>((a1 + 0x48u)) = static_cast<u8>(0x1u);
    return t8;
}

// DECOMP_FUNC(0x001f6384, 84)
extern "C" u32 __h18_lift_001f6384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001f6384");
extern "C" u32 __h18_lift_001f6384(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r5 = r1;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x66u));
    r1 = _cfg_rd16s((r6 + 0x66u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001f63d4; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x98u));
    r0 = _cfg_rd16((r0 + 0x98u));
    r0 = (r2) - (r0);
L_001f63d4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001fc42c, 84)
extern "C" u32 __h18_lift_001fc42c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001fc42c");
extern "C" u32 __h18_lift_001fc42c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x44cfd0u;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0011cfa4, 88)
extern "C" u32 __h18_lift_0011cfa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011cfa4");
extern "C" u32 __h18_lift_0011cfa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x4a0u);
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp = (sp) - (0x28u);
    r0 = r1;
    r2 = sp;
    r1 = (r4) + (0x18u);
    r0 = __h18_call_0013a92c(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x24u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (sp) + (0xcu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x30u);
    r4 = (r4) + (0x3cu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (sp) + (0x18u);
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
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001219a0, 88)
extern "C" u32 __h18_lift_001219a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001219a0");
extern "C" u32 __h18_lift_001219a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (!Z) { r7 = r4; }
    if (Z) { goto L_001219f4; }
L_001219bc:;
    r1 = (r4) & (0xffu);
    r0 = r6;
    r0 = __h18_call_002b4eb8(r0, r1, r2, r3);
    r5 = (r6) + ((r4 << 2u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r4)));
    r1 = _cfg_rd32((r5 + 0x7cu));
    r2 = _cfg_rd32((r5 + 0x284u));
    r0 = __h18_call_002b4ea0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    _cfg_wr32((r5 + 0x7cu), r7);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    _cfg_wr32((r5 + 0x284u), r7);
    if (N != V) { goto L_001219bc; }
    _cfg_wr8(r6, r7);
L_001219f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
