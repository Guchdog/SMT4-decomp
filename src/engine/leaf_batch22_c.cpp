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

extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_00245318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245318"); // 0x00245318
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002bb170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb170"); // 0x002bb170
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_00247414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00247414"); // 0x00247414
extern "C" u32 __h18_call_002473d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002473d8"); // 0x002473d8
extern "C" u32 __h18_call_00231664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231664"); // 0x00231664
extern "C" u32 __h18_call_00231628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231628"); // 0x00231628
extern "C" u32 __h18_call_00231f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f6c"); // 0x00231f6c
extern "C" u32 __h18_call_002327c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002327c4"); // 0x002327c4


extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002ac350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac350"); // 0x002ac350
extern "C" u32 __h18_call_002ac384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac384"); // 0x002ac384
extern "C" u32 __h18_call_002ac3b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac3b8"); // 0x002ac3b8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002f5e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002f5e68"); // 0x002f5e68
extern "C" u32 __h18_call_003603d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003603d4"); // 0x003603d4
extern "C" u32 __h18_call_0036eaf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036eaf4"); // 0x0036eaf4
extern "C" u32 __h18_call_0036f1b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036f1b8"); // 0x0036f1b8
extern "C" u32 __h18_call_0036f380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036f380"); // 0x0036f380
extern "C" u32 __h18_call_0036f420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036f420"); // 0x0036f420


extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_00238308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238308"); // 0x00238308
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44
extern "C" u32 __h18_call_0024c500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c500"); // 0x0024c500
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8c0"); // 0x0029e8c0
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_0034227c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034227c"); // 0x0034227c
extern "C" u32 __h18_call_003aaef0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003aaef0"); // 0x003aaef0
extern "C" u32 __h18_call_003ad554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ad554"); // 0x003ad554


extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60


extern "C" u32 __h18_call_00158f48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158f48"); // 0x00158f48
extern "C" u32 __h18_call_00235a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235a08"); // 0x00235a08
extern "C" u32 __h18_call_00235a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235a4c"); // 0x00235a4c
extern "C" u32 __h18_call_00235ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00235ac4"); // 0x00235ac4
extern "C" u32 __h18_call_0024b990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024b990"); // 0x0024b990
extern "C" u32 __h18_call_002623ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002623ec"); // 0x002623ec
extern "C" u32 __h18_call_0028cd9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cd9c"); // 0x0028cd9c
extern "C" u32 __h18_call_002a7094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7094"); // 0x002a7094
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a1c"); // 0x002a8a1c
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c31e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31e8"); // 0x002c31e8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_00371888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00371888"); // 0x00371888
extern "C" u32 __h18_call_003935ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003935ec"); // 0x003935ec


extern "C" u32 __h18_call_00152298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152298"); // 0x00152298
extern "C" u32 __h18_call_00235e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00235e08"); // 0x00235e08
extern "C" u32 __h18_call_002a7d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7d80"); // 0x002a7d80
extern "C" u32 __h18_call_002a7e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7e08"); // 0x002a7e08
extern "C" u32 __h18_call_002ac864(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac864"); // 0x002ac864
extern "C" u32 __h18_call_002ac880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac880"); // 0x002ac880


extern "C" u32 __h18_call_00240e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00240e04"); // 0x00240e04
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700


extern "C" u32 __h18_call_002992d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002992d8"); // 0x002992d8
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_0037bb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bb14"); // 0x0037bb14


extern "C" u32 __h18_call_00245908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245908"); // 0x00245908
extern "C" u32 __h18_call_002459c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002459c0"); // 0x002459c0
extern "C" u32 __h18_call_00247170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00247170"); // 0x00247170
extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_00249b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00249b54"); // 0x00249b54
extern "C" u32 __h18_call_00249bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249bac"); // 0x00249bac
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_0037bf60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bf60"); // 0x0037bf60



extern "C" u32 battle_func_002931cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002931cc
extern "C" u32 battle_func_002af854(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002af854
extern "C" u32 battle_func_002b087c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b087c
extern "C" u32 camp_func_0013861c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013861c
extern "C" u32 camp_func_00211f8c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00211f8c
extern "C" u32 camp_func_00232cfc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00232cfc
extern "C" u32 camp_func_0023ecd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023ecd8
extern "C" u32 camp_func_00241b74(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00241b74
extern "C" u32 camp_func_00249a44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249a44
extern "C" u32 camp_func_00262edc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00262edc
extern "C" u32 camp_func_0026ace0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026ace0
extern "C" u32 camp_func_002840b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002840b8
extern "C" u32 camp_func_00290a4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00290a4c
extern "C" u32 camp_func_0029c6dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c6dc
extern "C" u32 camp_func_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a8a08
extern "C" u32 camp_func_002b4854(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4854
extern "C" u32 camp_func_002b9220(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9220
extern "C" u32 camp_func_002b9364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9364
extern "C" u32 camp_func_003c211c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003c211c
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_0029960c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029960c
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_0036886c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036886c
extern "C" u32 func_00238990(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00238990
extern "C" u32 func_00238be8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00238be8
extern "C" u32 func_00244f38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00244f38
extern "C" u32 func_0024c740(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c740
extern "C" u32 func_0036014c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036014c
extern "C" u32 func_0036b058(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036b058
extern "C" u32 func_0039fa54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0039fa54
extern "C" u32 func_0039fa7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0039fa7c
extern "C" u32 script_vm_func_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0019dfbc
extern "C" u32 script_vm_func_0022ebbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022ebbc
extern "C" u32 script_vm_func_002316a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002316a0
extern "C" u32 script_vm_func_0023187c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023187c
extern "C" u32 script_vm_func_00256078(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00256078
extern "C" u32 script_vm_func_002562e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002562e4
extern "C" u32 script_vm_func_00256364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00256364
extern "C" u32 script_vm_func_002563d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002563d4
extern "C" u32 script_vm_func_00258020(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00258020
extern "C" u32 script_vm_func_00269e34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00269e34
extern "C" u32 script_vm_func_0028f134(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028f134
extern "C" u32 script_vm_func_002958bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002958bc
extern "C" u32 script_vm_func_00297674(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297674
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b66ec
extern "C" u32 script_vm_func_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e78
extern "C" u32 script_vm_func_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ba8
extern "C" u32 script_vm_func_00337f30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00337f30
extern "C" u32 script_vm_func_003c1d40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003c1d40
extern "C" u32 script_vm_func_003c8650(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003c8650
extern "C" u32 script_vm_func_003c88e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003c88e4
extern "C" u32 shop_func_002313d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002313d4
extern "C" u32 shop_func_002337a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002337a0
extern "C" u32 shop_func_002356d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002356d4
extern "C" u32 shop_func_002bef70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bef70
extern "C" u32 ui_func_00249da4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249da4
extern "C" u32 ui_func_00250fc4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250fc4
extern "C" u32 ui_func_00262b60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00262b60
extern "C" u32 ui_func_0026b7cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026b7cc
extern "C" u32 ui_func_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bef7c
extern "C" u32 ui_func_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9f0
extern "C" u32 ui_func_002fc580(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002fc580


extern "C" void Tbb_GetGlobalSubTable();
extern "C" void Tbb_GetPayloadData();
extern "C" void Tbb_GetRowCount();
extern "C" void Tbb_GetSubTable();
extern "C" void battle_func_002459c0();
extern "C" void battle_func_00247170();
extern "C" void battle_func_00249b0c();
extern "C" void battle_func_002623ec();
extern "C" void battle_func_0028df54();
extern "C" void camp_func_00231628();
extern "C" void camp_func_00231664();
extern "C" void camp_func_002473d8();
extern "C" void camp_func_0028cd9c();
extern "C" void camp_func_002992d8();
extern "C" void camp_func_0029e8c0();
extern "C" void camp_func_0029e8e8();
extern "C" void camp_func_002a8a1c();
extern "C" void camp_func_002f5e68();
extern "C" void camp_func_003aaef0();
extern "C" void engine_func_0014c168();
extern "C" void engine_func_00152298();
extern "C" void engine_func_00235e08();
extern "C" void engine_func_00247414();
extern "C" void engine_func_0024b990();
extern "C" void engine_func_002a7d80();
extern "C" void engine_func_002a7e08();
extern "C" void engine_func_002ac350();
extern "C" void engine_func_002ac384();
extern "C" void engine_func_002ac3b8();
extern "C" void engine_func_002ac864();
extern "C" void engine_func_002ac880();
extern "C" void engine_func_002ac8e4();
extern "C" void engine_func_002aca0c();
extern "C" void engine_func_002b47cc();
extern "C" u32 engine_func_002b5124(void*, void*);
extern "C" void engine_func_002b5148();
extern "C" void engine_func_002bb218();
extern "C" void engine_func_002c0bcc();
extern "C" void engine_func_002c31e8();
extern "C" void engine_func_002c3290();
extern "C" void engine_func_002c3a24();
extern "C" void engine_func_002c3aa8();
extern "C" void engine_func_0036eaf4();
extern "C" void engine_func_0036f1b8();
extern "C" void engine_func_00371888();
extern "C" void engine_func_003935ec();
extern "C" void func_00158f48();
extern "C" void func_00231f6c();
extern "C" void func_002327c4();
extern "C" void func_00235a08();
extern "C" void func_00235a4c();
extern "C" void func_00238308();
extern "C" void func_00238c44();
extern "C" void func_00245318();
extern "C" void func_00245908();
extern "C" void func_00249b54();
extern "C" void func_0024c500();
extern "C" void func_002a7094();
extern "C" void func_002bb170();
extern "C" void func_0034227c();
extern "C" void func_003603d4();
extern "C" void func_0036f380();
extern "C" void func_0036f420();
extern "C" void func_0037bb14();
extern "C" void func_0037bf60();
extern "C" void nn_sdk_func_002c4244();
extern "C" void scrScriptProcess_func_002972f8();
extern "C" void script_vm_func_00240e04();
extern "C" void script_vm_func_002b6700();
extern "C" u32 script_vm_func_002b8b78(u32 request);
extern "C" void ui_func_00235ac4();
extern "C" void ui_func_00249bac();
extern "C" void ui_func_0027dca0();
extern "C" void ui_func_00293c98();
extern "C" void ui_func_003ad554();

// DECOMP_FUNC(0x0031cd48, 108)
extern "C" u32 __h18_lift_0031cd48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031cd48");
extern "C" u32 __h18_lift_0031cd48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r6 = (~(0x0u));
    r4 = 0x0u;
L_0031cd60:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_0031cd98; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_0031cd98; }
    r6 = _cfg_rd16s((r0 + 0x8u));
    goto L_0031cda4;
L_0031cd98:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0031cd60; }
L_0031cda4:;
    r0 = r6;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031ce3c, 112)
extern "C" u32 __h18_lift_0031ce3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0031ce3c");
extern "C" u32 __h18_lift_0031ce3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (~(0x0u));
    r4 = 0x0u;
L_0031ce48:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0031ce90; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_0031ce90; }
    r2 = _cfg_rd16s((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0031ce90; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_0031ce90; }
    r5 = _cfg_rd16s((r0 + 0x8u));
    goto L_0031ce9c;
L_0031ce90:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0031ce48; }
L_0031ce9c:;
    r0 = r5;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031ceac, 240)
extern "C" u32 __h18_lift_0031ceac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031ceac");
extern "C" u32 __h18_lift_0031ceac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[648];
    _cfg_zero_sp(sp_buf, 648u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 648));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x204u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x200u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x58u));
    r4 = 0x0u;
    r7 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(sp, r0); }
    r0 = _cfg_rd16((r5 + 0x5eu));
    if (!Z) { r4 = 0x1u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031cf04; }
    r1 = (r4) + (0x1u);
    _cfg_wr32((r7 + (r4 << 2u)), r0);
    r4 = (r1) & (0xffu);
L_0031cf04:;
    r0 = _cfg_rd16((r5 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031cf1c; }
    r1 = (r4) + (0x1u);
    _cfg_wr32((r7 + (r4 << 2u)), r0);
    r4 = (r1) & (0xffu);
L_0031cf1c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x10u;
    /* nop/hint */
    r0 = __h18_call_00245318(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0031cf78; }
L_0031cf54:;
    r1 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031cf6c; }
    r2 = (r4) + (0x1u);
    _cfg_wr32((r7 + (r4 << 2u)), r1);
    r4 = (r2) & (0xffu);
L_0031cf6c:;
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r5 = (r5) + (0x2u);
    if (!Z) { goto L_0031cf54; }
L_0031cf78:;
    r0 = (r4) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + (r0 << 2u)));
    /* nop/hint */
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x204u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031ef70, 120)
extern "C" u32 __h18_lift_0031ef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0031ef70");
extern "C" u32 __h18_lift_0031ef70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_0031ef78:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_0031efa8; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_0031efc4; }
L_0031efa8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0031ef78; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0031efc4:;
    r1 = _cfg_rd16s((r0 + 0x8eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd16s((r0 + 0x92u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0031efa8; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031efe8, 184)
extern "C" u32 __h18_lift_0031efe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031efe8");
extern "C" u32 __h18_lift_0031efe8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { r5 = 0x7u; }
    if (Z) { goto L_0031f024; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0xau; }
    if (Z) { goto L_0031f024; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0xbu; }
L_0031f024:;
    r4 = 0x0u;
L_0031f028:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r2 = _cfg_rd32(r0);
    r0 = (r1) + ((r4 << 6u));
    r0 = (r2) + ((r0 << 3u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_0031f084; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r6, N, Z, C, V); }
    if (!Z) { goto L_0031f084; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0031f084; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0031f084:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0031f028; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031f170, 264)
extern "C" u32 __h18_lift_0031f170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0031f170");
extern "C" u32 __h18_lift_0031f170(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_0031f1ec; }
L_0031f1a0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_0031f1d4; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0031f1d4; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_0031f24c; }
L_0031f1d4:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0031f1a0; }
L_0031f1ec:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031f264; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0031f264; }
    r1 = _cfg_rd16s((r0 + 0x8eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0031f238; }
    r0 = _cfg_rd16s((r0 + 0x92u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0031f264; }
L_0031f238:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0031f24c:;
    r1 = _cfg_rd16s((r0 + 0x8eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd16s((r0 + 0x92u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_0031f238; }
    goto L_0031f1d4;
L_0031f264:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031f278, 336)
extern "C" u32 __h18_lift_0031f278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031f278");
extern "C" u32 __h18_lift_0031f278(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { r5 = 0x7u; }
    if (Z) { goto L_0031f2b8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0xau; }
    if (Z) { goto L_0031f2b8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0xbu; }
L_0031f2b8:;
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_0031f350; }
L_0031f2ec:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r1);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_0031f33c; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0031f33c; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { r0 = _cfg_rd16((r1 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { goto L_0031f33c; }
    r0 = (r1) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0031f3a0; }
L_0031f33c:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0031f2ec; }
L_0031f350:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031f3b4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0031f3b4; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_0031f3b4; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0031f3b4; }
L_0031f3a0:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0031f3b4:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031f3c8, 108)
extern "C" u32 __h18_lift_0031f3c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0031f3c8");
extern "C" u32 __h18_lift_0031f3c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_0031f3d0:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r0 = _cfg_rd32((r0 + (r1 << 3u)));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x1u), N, Z); }
    if (Z) { goto L_0031f418; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_0031f418; }
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_0031f418; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0031f418:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0031f3d0; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
// DECOMP_FUNC(0x00321ad0, 168)
extern "C" u32 __h18_lift_00321ad0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00321ad0");
extern "C" u32 __h18_lift_00321ad0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r1 = 0x1u;
    r0 = 0x2fu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x0u; }
    if (Z || (N != V)) { goto L_00321b70; }
L_00321af8:;
    r1 = 0x1u;
    r0 = 0x2fu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 1u)); }
    if (C) { r0 = r8; }
    if (!C) { r0 = (r6) + ((r0 << 3u)); }
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00321b70; }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_00321b48; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00321b48:;
    r4 = (r4) + (0x1u);
    r1 = 0x1u;
    r0 = 0x2fu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00321af8; }
L_00321b70:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00323064, 112)
extern "C" u32 __h18_lift_00323064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00323064");
extern "C" u32 __h18_lift_00323064(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_0032306c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_003230b8; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_003230b8; }
    r0 = _cfg_rd16s((r0 + 0x9au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003230b8; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003230b8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0032306c; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00323158, 228)
extern "C" u32 __h18_lift_00323158(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00323158");
extern "C" u32 __h18_lift_00323158(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_003231dc; }
L_00323188:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_003231c8; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003231c8; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_003231c8; }
    r0 = _cfg_rd16s((r0 + 0x9au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00323214; }
L_003231c8:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00323188; }
L_003231dc:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00323228; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x9au)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00323228; }
L_00323214:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00323228:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0032323c, 280)
extern "C" u32 __h18_lift_0032323c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0032323c");
extern "C" u32 __h18_lift_0032323c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_003232dc; }
L_00323278:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_003232c4; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003232c4; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_003232c4; }
    r0 = __h18_call_00247170(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0032332c; }
L_003232c4:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00323278; }
L_003232dc:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00323340; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00323340; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_00323340; }
    r0 = __h18_call_00247170(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00323340; }
L_0032332c:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00323340:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00323354, 268)
extern "C" u32 __h18_lift_00323354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00323354");
extern "C" u32 __h18_lift_00323354(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_003233f0; }
L_00323394:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_003233dc; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003233dc; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_003233dc; }
    r1 = r5;
    r0 = __h18_call_002459c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00323438; }
L_003233dc:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00323394; }
L_003233f0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032344c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0032344c; }
    r1 = r5;
    r0 = __h18_call_002459c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0032344c; }
L_00323438:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0032344c:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00323460, 268)
extern "C" u32 __h18_lift_00323460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00323460");
extern "C" u32 __h18_lift_00323460(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_003234fc; }
L_003234a0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_003234e8; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003234e8; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_003234e8; }
    r1 = r5;
    r0 = __h18_call_00245908(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00323544; }
L_003234e8:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003234a0; }
L_003234fc:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00323558; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00323558; }
    r1 = r5;
    r0 = __h18_call_00245908(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00323558; }
L_00323544:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00323558:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0032416c, 140)
extern "C" u32 __h18_lift_0032416c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0032416c");
extern "C" u32 __h18_lift_0032416c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
L_00324180:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_003241dc; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_003241dc; }
    r1 = _cfg_rd16s((r0 + 0x8eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd16s((r0 + 0x92u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003241dc; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003241dc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00324180; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003241f8, 288)
extern "C" u32 __h18_lift_003241f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003241f8");
extern "C" u32 __h18_lift_003241f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_0032429c; }
L_00324234:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_00324284; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00324284; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_00324284; }
    r1 = _cfg_rd16s((r0 + 0x8eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd16s((r0 + 0x92u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_003242f0; }
L_00324284:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00324234; }
L_0032429c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00324304; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00324304; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_00324304; }
    r1 = _cfg_rd16s((r0 + 0x8eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd16s((r0 + 0x92u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00324304; }
L_003242f0:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00324304:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00324ef8, 112)
extern "C" u32 __h18_lift_00324ef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00324ef8");
extern "C" u32 __h18_lift_00324ef8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_00324f00:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_00324f4c; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_00324f4c; }
    r0 = _cfg_rd16s((r0 + 0x96u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00324f4c; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00324f4c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00324f00; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00324f68, 196)
extern "C" u32 __h18_lift_00324f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00324f68");
extern "C" u32 __h18_lift_00324f68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z) { r6 = 0x7u; }
    if (Z) { goto L_00324fa4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r6 = 0xau; }
    if (Z) { goto L_00324fa4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r6 = 0xbu; }
L_00324fa4:;
    r5 = 0x0u;
    r4 = r5;
L_00324fac:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_00325008; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r7, N, Z, C, V); }
    if (!Z) { goto L_00325008; }
    r0 = (r0) + ((r6 << 1u));
    r5 = 0x1u;
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N == V) { goto L_00325008; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00325008:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00324fac; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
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
// DECOMP_FUNC(0x0032502c, 228)
extern "C" u32 __h18_lift_0032502c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0032502c");
extern "C" u32 __h18_lift_0032502c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_003250b0; }
L_0032505c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_0032509c; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0032509c; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_0032509c; }
    r0 = _cfg_rd16s((r0 + 0x96u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003250e8; }
L_0032509c:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0032505c; }
L_003250b0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003250fc; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x96u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003250fc; }
L_003250e8:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003250fc:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00325110, 304)
extern "C" u32 __h18_lift_00325110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00325110");
extern "C" u32 __h18_lift_00325110(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_003251c4; }
L_0032515c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_003251ac; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003251ac; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_003251ac; }
    r1 = r6;
    r0 = __h18_call_002459c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00325218; }
L_003251ac:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0032515c; }
L_003251c4:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032522c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0032522c; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_0032522c; }
    r1 = r6;
    r0 = __h18_call_002459c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0032522c; }
L_00325218:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0032522c:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00325240, 304)
extern "C" u32 __h18_lift_00325240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00325240");
extern "C" u32 __h18_lift_00325240(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_003252f4; }
L_0032528c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_003252dc; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003252dc; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_003252dc; }
    r1 = r6;
    r0 = __h18_call_00245908(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00325348; }
L_003252dc:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0032528c; }
L_003252f4:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032535c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0032535c; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_0032535c; }
    r1 = r6;
    r0 = __h18_call_00245908(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0032535c; }
L_00325348:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0032535c:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00325370, 104)
extern "C" u32 __h18_lift_00325370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00325370");
extern "C" u32 __h18_lift_00325370(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_00325378:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r0 = _cfg_rd32((r0 + (r1 << 3u)));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x1u), N, Z); }
    if (Z) { goto L_003253ac; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x100u), N, Z); }
    if (Z) { goto L_003253c8; }
L_003253ac:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00325378; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003253c8:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00326b7c, 80)
extern "C" u32 __h18_lift_00326b7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00326b7c");
extern "C" u32 __h18_lift_00326b7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = (r0 + 0x30u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r6 = _cfg_rd32((r1 + 0x38u));
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00326bc8; }
L_00326b98:;
    r0 = 0x0u;
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    r1 = _cfg_asr32(r0, 31u);
    r5 = (r5) + (0x1u);
    r1 = (r0) + ((r1 >> 30u));
    r1 = (r1) & ~(0x3u);
    r0 = (r0) - (r1);
    r0 = (~(r0));
    _cfg_wr32((r4 + 0x4u), r0);
    r4 = (r4 + 0x4u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    r4 = (r4) + (0x8u);
    if (C && !Z) { goto L_00326b98; }
L_00326bc8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0032781c, 112)
extern "C" u32 __h18_lift_0032781c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0032781c");
extern "C" u32 __h18_lift_0032781c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_00327824:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_00327870; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_00327870; }
    r0 = _cfg_rd16s((r0 + 0x98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00327870; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00327870:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00327824; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0032788c, 196)
extern "C" u32 __h18_lift_0032788c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0032788c");
extern "C" u32 __h18_lift_0032788c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z) { r6 = 0x7u; }
    if (Z) { goto L_003278c8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r6 = 0xau; }
    if (Z) { goto L_003278c8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r6 = 0xbu; }
L_003278c8:;
    r5 = 0x0u;
    r4 = r5;
L_003278d0:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_0032792c; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r7, N, Z, C, V); }
    if (!Z) { goto L_0032792c; }
    r0 = (r0) + ((r6 << 1u));
    r5 = 0x1u;
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0032792c; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0032792c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003278d0; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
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
// DECOMP_FUNC(0x00327950, 228)
extern "C" u32 __h18_lift_00327950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00327950");
extern "C" u32 __h18_lift_00327950(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_003279d4; }
L_00327980:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_003279c0; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003279c0; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_003279c0; }
    r0 = _cfg_rd16s((r0 + 0x98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00327a0c; }
L_003279c0:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00327980; }
L_003279d4:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00327a20; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x98u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00327a20; }
L_00327a0c:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00327a20:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00327b58, 120)
extern "C" u32 __h18_lift_00327b58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00327b58");
extern "C" u32 __h18_lift_00327b58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_00327b60:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_00327b90; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_00327bac; }
L_00327b90:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00327b60; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00327bac:;
    r1 = _cfg_rd16s((r0 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd16s((r0 + 0x94u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00327b90; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00327c1c, 264)
extern "C" u32 __h18_lift_00327c1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00327c1c");
extern "C" u32 __h18_lift_00327c1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_00327c98; }
L_00327c4c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_00327c80; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00327c80; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_00327cf8; }
L_00327c80:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00327c4c; }
L_00327c98:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00327d10; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00327d10; }
    r1 = _cfg_rd16s((r0 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00327ce4; }
    r0 = _cfg_rd16s((r0 + 0x94u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00327d10; }
L_00327ce4:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00327cf8:;
    r1 = _cfg_rd16s((r0 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd16s((r0 + 0x94u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_00327ce4; }
    goto L_00327c80;
L_00327d10:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
// DECOMP_FUNC(0x0032839c, 164)
extern "C" u32 __h18_lift_0032839c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0032839c");
extern "C" u32 __h18_lift_0032839c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = 0x0u;
    r1 = 0x3u;
    r0 = 0x2eu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x0u; }
    if (Z || (N != V)) { goto L_00328438; }
L_003283c8:;
    r1 = 0x3u;
    r0 = 0x2eu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 2u)); }
    if (C) { r0 = r9; }
    if (!C) { r0 = (r7) + ((r0 << 2u)); }
    r1 = _cfg_rd8s(r0);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { r1 = _cfg_rd8s((r0 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r1, r6, N, Z, C, V); }
    if (Z) { goto L_0032843c; }
    r4 = (r4) + (0x1u);
    r1 = 0x3u;
    r0 = 0x2eu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_003283c8; }
L_00328438:;
    r0 = 0x0u;
L_0032843c:;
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

// DECOMP_FUNC(0x00328a28, 140)
extern "C" u32 __h18_lift_00328a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00328a28");
extern "C" u32 __h18_lift_00328a28(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
L_00328a3c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_00328a98; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_00328a98; }
    r1 = _cfg_rd16s((r0 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd16s((r0 + 0x94u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00328a98; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00328a98:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00328a3c; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00328ab4, 288)
extern "C" u32 __h18_lift_00328ab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00328ab4");
extern "C" u32 __h18_lift_00328ab4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_00328b58; }
L_00328af0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_00328b40; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00328b40; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_00328b40; }
    r1 = _cfg_rd16s((r0 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd16s((r0 + 0x94u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_00328bac; }
L_00328b40:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00328af0; }
L_00328b58:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00328bc0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00328bc0; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_00328bc0; }
    r1 = _cfg_rd16s((r0 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd16s((r0 + 0x94u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00328bc0; }
L_00328bac:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00328bc0:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00329020, 272)
extern "C" u32 engine_func_00329020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[284];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 284));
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
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r8 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x2u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x3u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x4u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = func_00244f38(r0, r1, r2, r3);
    r9 = r0;
    r0 = r7;
    r0 = func_00244f38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0032908c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0032909c; }
    goto L_003290fc;
L_0032908c:;
    /* nop */
    if (Z || (N != V)) { goto L_003290fc; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003290c8; }
L_0032909c:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = r8;
    r0 = ui_func_00249da4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r7;
    r0 = ui_func_00249da4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00329124;
L_003290c8:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = r8;
    r0 = ui_func_00249da4(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0x3u;
    r1 = 0x1u;
    r0 = r7;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = ui_func_002fc580(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00329124;
L_003290fc:;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r7;
    r0 = ui_func_00249da4(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0x3u;
    r1 = 0x2u;
    r0 = r8;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = ui_func_002fc580(r0, r1, r2, r3);
L_00329124:;
    sp = (sp) + (0xcu);
    r0 = 0x1u;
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
// DECOMP_FUNC(0x00333c6c, 116)
extern "C" u32 __h18_lift_00333c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00333c6c");
extern "C" u32 __h18_lift_00333c6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r5 = r0;
    r7 = r1;
    r4 = r6;
L_00333c80:;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00333ccc; }
    r0 = (r0) + (0x100u);
    r1 = _cfg_rd16((r0 + 0xaau));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0xacu)); }
    if (!Z) { (void)_cfg_sub_f(r0, r5, N, Z, C, V); }
    if (!Z) { goto L_00333ccc; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = ((r4) & 0xFFFFu); }
    if (Z) { goto L_00333cc8; }
    r0 = __h18_call_00240e04(r0, r1, r2, r3);
    r0 = _cfg_rd8(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00333ccc; }
L_00333cc8:;
    r6 = (r6) + (0x1u);
L_00333ccc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x190u, N, Z, C, V);
    if (N != V) { goto L_00333c80; }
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
// DECOMP_FUNC(0x00333d2c, 124)
extern "C" u32 __h18_lift_00333d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00333d2c");
extern "C" u32 __h18_lift_00333d2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r6 = r0;
    r8 = r1;
    r7 = r2;
    r4 = r5;
L_00333d44:;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00333d98; }
    r0 = (r0) + (0x100u);
    r1 = _cfg_rd16((r0 + 0xaau));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0xacu)); }
    if (!Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { goto L_00333d98; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = ((r4) & 0xFFFFu); }
    if (Z) { goto L_00333d8c; }
    r0 = __h18_call_00240e04(r0, r1, r2, r3);
    r0 = _cfg_rd8(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00333d98; }
L_00333d8c:;
    r0 = (r8) + ((r5 << 1u));
    r5 = (r5) + (0x1u);
    _cfg_wr16(r0, r4);
L_00333d98:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x190u, N, Z, C, V);
    if (N != V) { goto L_00333d44; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00334018, 76)
extern "C" u32 script_vm_func_00334018(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
L_0033402c:;
    r2 = (r1) + ((r0 << 1u));
    r2 = _cfg_rd16((r2 + 0x34u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_00334054; }
    r3 = (r1) + ((r0 << 1u));
    r2 = 0x0u;
    r0 = (r0) + (r1);
    _cfg_wr16((r3 + 0x34u), r2);
    _cfg_wr8((r0 + 0x44u), r2);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00334054:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0033402c; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0033412c, 184)
extern "C" u32 script_vm_func_0033412c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r7 = r1;
    r5 = r2;
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x8cu;
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    r8 = 0x0u;
    _cfg_wr8((r4 + 0x76u), r6);
    r2 = 0x12u;
    r1 = r7;
    r0 = (r4) + (0x4cu);
    _cfg_wr16((r4 + 0x74u), r8);
    r0 = ui_func_00262b60(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x5du), r8);
    r0 = camp_func_003c211c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00334190; }
    r0 = (r6) - (0x1u);
    r2 = 0x1u;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r0 = r4;
    r0 = script_vm_func_003c1d40(r0, r1, r2, r3);
L_00334190:;
    r0 = _cfg_rd16(r5);
    _cfg_wr16(r4, r0);
    r0 = _cfg_rd16((r5 + 0x2u));
    _cfg_wr16((r4 + 0x2u), r0);
    r0 = _cfg_rd16((r5 + 0x4u));
    _cfg_wr16((r4 + 0x4u), r0);
    r0 = _cfg_rd16((r5 + 0x6u));
    _cfg_wr16((r4 + 0x6u), r0);
    r0 = _cfg_rd16((r5 + 0x8u));
    _cfg_wr16((r4 + 0x8u), r0);
    r0 = _cfg_rd16((r5 + 0xau));
    _cfg_wr16((r4 + 0xau), r0);
    r0 = _cfg_rd16((r5 + 0xcu));
    _cfg_wr16((r4 + 0xcu), r0);
    r0 = 0x0u;
    r0 = engine_func_0029960c(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x1cu));
    _cfg_wr16((r4 + 0x2au), r0);
    r0 = _cfg_rd16((r4 + 0x1eu));
    _cfg_wr16((r4 + 0x2cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0033428c, 232)
extern "C" u32 battle_func_0033428c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r5 = r0;
    r6 = 0x4u;
    r0 = 0x77u;
    r0 = battle_func_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x5u; }
    r0 = 0x78u;
    r0 = battle_func_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
    r0 = 0x79u;
    r0 = battle_func_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
    r0 = 0x7au;
    r0 = battle_func_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
    (void)_cfg_sub_f(r6, 0x8u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = 0x8u; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00334330; }
L_003342f4:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_00334324; }
    r0 = r7;
    r0 = camp_func_0013861c(r0, r1, r2, r3);
    r1 = (r5) + (r4);
    r2 = _cfg_rd8((r1 + 0x44u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N != V) { r0 = (r2) + (0x1u); }
    if (N != V) { _cfg_wr8((r1 + 0x44u), r0); }
L_00334320:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00334324:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003342f4; }
L_00334330:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_00334320; }
L_0033433c:;
    r1 = (r5) + ((r0 << 1u));
    r1 = _cfg_rd16((r1 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033435c; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0033433c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0033435c:;
    r2 = (r5) + ((r0 << 1u));
    r0 = (r0) + (r5);
    r1 = 0x1u;
    _cfg_wr16((r2 + 0x34u), r7);
    _cfg_wr8((r0 + 0x44u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00336cb8, 276)
extern "C" u32 script_vm_func_00336cb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[788];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 788));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    sp = (sp) - (0x294u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_00336dc4; }
    r0 = (r4) + (0x100u);
    r1 = _cfg_rd16((r0 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00336cf4; }
    r0 = _cfg_rd16s((r0 + 0x1cu));
    r0 = script_vm_func_003c8650(r0, r1, r2, r3);
    goto L_00336d7c;
L_00336cf4:;
    /* nop */
    r0 = script_vm_func_002b6e78(r0, r1, r2, r3);
    r5 = (r4) + (0x2c00u);
    r5 = (r5) + (0x328u);
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00336d58; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00336d24; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00336d44; }
    goto L_00336d38;
L_00336d24:;
    /* nop */
    r0 = script_vm_func_002563d4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00336d40;
L_00336d38:;
    /* nop */
    r0 = script_vm_func_00256364(r0, r1, r2, r3);
L_00336d40:;
    r0 = script_vm_func_0028f134(r0, r1, r2, r3);
L_00336d44:;
    r0 = _cfg_rd32(r5);
    r0 = script_vm_func_002562e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00336d7c;
L_00336d58:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00336dc4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00336d74; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00336dc4; }
    goto L_00336d7c;
L_00336d74:;
    /* nop */
    r0 = script_vm_func_003c88e4(r0, r1, r2, r3);
L_00336d7c:;
    /* nop */
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r2 = (r0) + (0x9000u);
    r2 = (r2) + (0x10cu);
    r0 = _cfg_rd16((r2 + 0x46u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00336dc4; }
    r5 = (sp) + (0x8u);
    r1 = (sp) + (0xd4u);
    r0 = r4;
    r0 = script_vm_func_00337f30(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r3 = 0x36u;
    r2 = 0x2u;
    r1 = (r5) + (0xccu);
    r0 = r4;
    r0 = script_vm_func_00256078(r0, r1, r2, r3);
L_00336dc4:;
    sp = (sp) + (0x294u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00337078, 140)
extern "C" u32 __h18_lift_00337078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00337078");
extern "C" u32 __h18_lift_00337078(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r7 = r0;
    r4 = 0x4u;
    r6 = (r0) + (0x1fc0u);
L_0033708c:;
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r6);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003370f0; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_003370f0; }
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = r7;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (Z) { goto L_003370f0; }
L_003370c4:;
    r1 = (r0) + ((r2 << 2u));
    r3 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_003370e4; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_003370e4:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r2, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003370c4; }
L_003370f0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x36u, N, Z, C, V);
    if (N != V) { goto L_0033708c; }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00337104, 476)
extern "C" u32 camp_func_00337104(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r2;
    r9 = 0x2u;
    r0 = r2;
    _cfg_wr8(r1, r9);
    r0 = camp_func_0023ecd8(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x8u), r0);
    r1 = _cfg_rd16((r7 + 0x46u));
    r0 = (~(0x0u));
    r8 = 0x0u;
    _cfg_wr16((r6 + 0x2u), r1);
    _cfg_wr16((r6 + 0x4u), r0);
    _cfg_wr16((r6 + 0x6u), r0);
    _cfg_wr8((r6 + 0xd4u), r8);
    r0 = _cfg_rd16((r7 + 0x2au));
    r1 = 0x100u;
    r4 = 0x0u;
    _cfg_wr16((r6 + 0xd6u), r0);
    r0 = _cfg_rd16((r7 + 0xeu));
    r10 = 0xfc00u;
    _cfg_wr16((r6 + 0xd8u), r0);
    r0 = _cfg_rd16((r7 + 0x2cu));
    _cfg_wr16((r6 + 0xdau), r0);
    r0 = _cfg_rd16((r7 + 0x10u));
    _cfg_wr16((r6 + 0xdcu), r0);
    r0 = _cfg_rd16((r7 + 0x12u));
    _cfg_wr16((r6 + 0xdeu), r0);
    r0 = _cfg_rd16((r7 + 0x14u));
    _cfg_wr16((r6 + 0xe0u), r0);
    r0 = _cfg_rd16((r7 + 0x16u));
    _cfg_wr16((r6 + 0xe2u), r0);
    r0 = _cfg_rd16((r7 + 0x18u));
    _cfg_wr16((r6 + 0xe4u), r0);
    r0 = _cfg_rd16((r7 + 0x1au));
    _cfg_wr16((r6 + 0xe6u), r0);
    r0 = _cfg_rd32((r6 + 0xd6u));
    _cfg_wr32((r6 + 0xe8u), r0);
    r0 = _cfg_rd32((r6 + 0xdau));
    _cfg_wr32((r6 + 0xecu), r0);
    r0 = _cfg_rd32((r6 + 0xdeu));
    _cfg_wr32((r6 + 0xf0u), r0);
    r0 = _cfg_rd32((r6 + 0xe2u));
    _cfg_wr32((r6 + 0xf4u), r0);
    r0 = _cfg_rd16((r6 + 0xe6u));
    _cfg_wr16((r6 + 0xf8u), r0);
    r0 = _cfg_rd16((r7 + 0x44u));
    _cfg_wr16((r6 + 0xfau), r0);
    _cfg_wr16((r6 + 0xfcu), r8);
    _cfg_wr16((r6 + 0xfeu), r8);
    r0 = _cfg_rd8((r7 + 0x48u));
    _cfg_wr16((r1 + r6), r0);
    _cfg_wr32((r6 + 0x184u), r8);
    _cfg_wr32((r6 + 0x14cu), r8);
    _cfg_wr32((r6 + 0x150u), r8);
    _cfg_wr32((r6 + 0x154u), r8);
    _cfg_wr32((r6 + 0x158u), r8);
    _cfg_wr32((r6 + 0x15cu), r8);
    _cfg_wr32((r6 + 0x160u), r8);
    _cfg_wr32((r6 + 0x164u), r8);
    _cfg_wr32((r6 + 0x168u), r8);
    _cfg_wr32((r6 + 0x16cu), r8);
    _cfg_wr32((r6 + 0x170u), r8);
    _cfg_wr32((r6 + 0x174u), r8);
    _cfg_wr32((r6 + 0x178u), r8);
    _cfg_wr32((r6 + 0x17cu), r8);
    _cfg_wr32((r6 + 0x180u), r8);
L_00337210:;
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = script_vm_func_00258020(r0, r1, r2, r3);
    r1 = (r6) + ((r4 << 1u));
    r5 = (r1) + (0x100u);
    r0 = (r0) & ~(0xfc00u);
    r1 = _cfg_rd16((r5 + 0x2u));
    r1 = (r1) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x2u), r0);
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = script_vm_func_00269e34(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd16((r5 + 0x2u));
    r1 = (r0) & ~(0xfc00u);
    r0 = (r10) & ((r2 << 10u));
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x2u), r0);
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = script_vm_func_00258020(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x26u));
    r0 = (r0) & ~(0xfc00u);
    r1 = (r1) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x26u), r0);
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = script_vm_func_00269e34(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x26u));
    r0 = (r10) & ((r0 << 10u));
    r4 = (r4) + (0x1u);
    r1 = (r1) & ~(0xfc00u);
    r0 = (r0) | (r1);
    (void)_cfg_sub_f(r4, 0x12u, N, Z, C, V);
    _cfg_wr16((r5 + 0x26u), r0);
    if (N != V) { goto L_00337210; }
    r0 = _cfg_rd16((r6 + 0x2u));
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x33u));
    _cfg_wr8((r6 + 0x14au), r1);
    r0 = _cfg_rd8((r0 + 0x5u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r6 + 0x14bu), r0); }
    if (Z) { goto L_003372dc; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { _cfg_wr8((r6 + 0x14bu), r8); }
    if (Z) { goto L_003372dc; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { _cfg_wr8((r6 + 0x14bu), r9); }
L_003372dc:;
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
// DECOMP_FUNC(0x0035cd04, 120)
extern "C" u32 func_0035cd04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = r2;
    r1 = r2;
    r0 = r6;
    r0 = func_00238990(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035cd74; }
    r0 = r4;
    r0 = func_00238be8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0035cd6c; }
L_0035cd38:;
    r0 = (r5) + ((r4 << 1u));
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035cd6c; }
    r2 = r1;
    r0 = r6;
    r0 = func_00238990(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0035cd74; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0035cd38; }
L_0035cd6c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0035cd74:;
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035e9fc, 468)
extern "C" u32 __h18_lift_0035e9fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e9fc");
extern "C" u32 __h18_lift_0035e9fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r8 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = _cfg_rd32((r1 + 0x4u));
L_0035ea14:;
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_0035ea54; }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_0035ea5c; }
L_0035ea24:;
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r1 + 0x4u), r4);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(r2, r1);
    r3 = _cfg_rd32((r5 + 0x8u));
    r1 = r0;
    r2 = 0x1u;
    r0 = r3;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    r0 = r4;
    if (!Z) { goto L_0035ea24; }
L_0035ea54:;
    r0 = 0x1u;
L_0035ea58:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0035ea5c:;
    r2 = _cfg_rd16((r0 + 0x8u));
    r1 = _cfg_rd16((r4 + 0x8u));
    r9 = _cfg_rd16((r0 + 0xau));
    r6 = _cfg_rd16((r4 + 0xau));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_0035eadc; }
    (void)_cfg_sub_f(r9, r6, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_0035ead4; }
    if (C) { goto L_0035ea8c; }
L_0035ea84:;
    r0 = _cfg_rd32((r0 + 0x4u));
    goto L_0035ea14;
L_0035ea8c:;
    _cfg_wr16((r0 + 0xau), r6);
    r10 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r8; }
    if (Z) { goto L_0035eac0; }
    r1 = _cfg_rd32(r10);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r10);
    }
    _cfg_wr32(r10, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
L_0035eac0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ea58; }
    r2 = (r6) + (0x1u);
    _cfg_wr16((r0 + 0x8u), r2);
    _cfg_wr16((r0 + 0xau), r9);
L_0035ead4:;
    r4 = _cfg_rd32((r4 + 0x4u));
    goto L_0035ea14;
L_0035eadc:;
    /* nop/hint */
    if (C) { goto L_0035eb80; }
    (void)_cfg_sub_f(r9, r1, N, Z, C, V);
    if (C) { goto L_0035eb1c; }
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r1 + 0x4u), r6);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(r2, r1);
    r3 = _cfg_rd32((r5 + 0x8u));
    r1 = r0;
    r2 = 0x1u;
    r0 = r3;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    goto L_0035ea14;
L_0035eb1c:;
    (void)_cfg_sub_f(r9, r6, N, Z, C, V);
    r2 = (r0) + (0x8u);
    _cfg_wr16((r0 + 0x8u), r1);
    if (!C || Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (!C || Z) { goto L_0035ea14; }
    _cfg_wr16((r2 + 0x2u), r6);
    r10 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r8; }
    if (Z) { goto L_0035eb64; }
    r1 = _cfg_rd32(r10);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r10);
    }
    _cfg_wr32(r10, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
L_0035eb64:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035ea58; }
L_0035eb6c:;
    r2 = (r6) + (0x1u);
    _cfg_wr16((r0 + 0x8u), r2);
    _cfg_wr16((r0 + 0xau), r9);
    r4 = _cfg_rd32((r4 + 0x4u));
    goto L_0035ea14;
L_0035eb80:;
    (void)_cfg_sub_f(r6, r2, N, Z, C, V);
    if (!C) { goto L_0035ead4; }
    (void)_cfg_sub_f(r6, r9, N, Z, C, V);
    if (C) { goto L_0035ea84; }
    _cfg_wr16((r0 + 0xau), r6);
    r10 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r8; }
    if (Z) { goto L_0035ebc4; }
    r1 = _cfg_rd32(r10);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r10);
    }
    _cfg_wr32(r10, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
L_0035ebc4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035eb6c; }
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
// DECOMP_FUNC(0x00363bd8, 144)
extern "C" u32 __h18_lift_00363bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00363bd8");
extern "C" u32 __h18_lift_00363bd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x54u);
    r0 = r0;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r5 = 0x0u;
    r7 = r0;
    r9 = r5;
    r0 = _cfg_rd32(r0);
    r8 = 0x8u;
    r4 = r5;
    r6 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00363c60; }
L_00363c08:;
    r0 = _cfg_rd32(r7);
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00363c38; }
    r0 = (r0) + ((r4 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r9; }
    if (!Z) { r0 = (r0) + (r1); }
L_00363c38:;
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_00158f48(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    r0 = (r0) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    r5 = (r5) + (r0);
    if (N != V) { goto L_00363c08; }
L_00363c60:;
    r0 = r5;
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
// DECOMP_FUNC(0x0036b270, 64)
extern "C" u32 func_0036b270(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = engine_func_0036886c(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r6; }
    if (N != V) { goto L_0036b2ac; }
    r2 = _cfg_rd32((r4 + 0x54u));
    r1 = r5;
    r0 = r4;
    r0 = func_0036b058(r0, r1, r2, r3);
    r0 = r6;
    _cfg_wr32((r4 + 0x8u), r5);
L_0036b2ac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0036fe18, 240)
extern "C" u32 __h18_lift_0036fe18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036fe18");
extern "C" u32 __h18_lift_0036fe18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r7 = r1;
    r8 = r0;
    r10 = 0x0u;
    r9 = _cfg_rd32((r1 + 0x2cu));
    r6 = r10;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0036feb8; }
L_0036fe38:;
    r1 = _cfg_rd32((r7 + 0x30u));
    r0 = (r7) + (0x30u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    { u32 _a = (r0 + (r6 << 2u)); u32 _wb = (r0 + (r6 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    r1 = (r0) + (0x10u);
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r2) + (r1); }
    if (Z) { r4 = r10; }
    r5 = (r4) + ((r0 << 2u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0036feac; }
L_0036fe80:;
    r0 = _cfg_rd32(r4);
    r1 = r8;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r4); }
    if (Z) { r0 = r10; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_0036eaf4(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_0036fe80; }
L_0036feac:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r9, N, Z, C, V);
    if (N != V) { goto L_0036fe38; }
L_0036feb8:;
    r5 = _cfg_rd32((r7 + 0x38u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0036ff04; }
L_0036fec8:;
    r1 = _cfg_rd32((r7 + 0x3cu));
    r0 = (r7) + (0x3cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_0036f380(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_0036fec8; }
L_0036ff04:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003700c8, 168)
extern "C" u32 __h18_lift_003700c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003700c8");
extern "C" u32 __h18_lift_003700c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r5 = _cfg_rd32((r0 + 0x38u));
    r6 = r0;
    r4 = r7;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00370120; }
L_003700e4:;
    r1 = _cfg_rd32((r6 + 0x3cu));
    r0 = (r6) + (0x3cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_0036f420(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_003700e4; }
L_00370120:;
    r5 = _cfg_rd32((r6 + 0x2cu));
    r4 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0037016c; }
L_00370130:;
    r1 = _cfg_rd32((r6 + 0x30u));
    r0 = (r6) + (0x30u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_0036f1b8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_00370130; }
L_0037016c:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00371624, 612)
extern "C" u32 __h18_lift_00371624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00371624");
extern "C" u32 __h18_lift_00371624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r6 = r0;
    sp = (sp) - (0x24u);
    r5 = r1;
    r4 = 0x0u;
    r0 = _cfg_rd32((r1 + 0x8u));
    r7 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00371880; }
    r9 = (r6) + (0x100u);
    r8 = (r6) + (0x100u);
    r10 = (~(0x0u));
    r11 = 0x0u;
    r9 = (r9) + (0xf6u);
    r8 = (r8) + (0xf5u);
L_00371660:;
    r0 = _cfg_rd32((r5 + 0x8u));
    { u32 _a = (r0 + 0x14u); u32 _wb = (r0 + 0x14u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r11; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371690; }
    r0 = (r0) + ((r4 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r11; }
    if (!Z) { r0 = (r0) + (r1); }
L_00371690:;
    _cfg_wr32((sp + 0x14u), r0);
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { goto L_003716b4; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (Z) { goto L_003716ec; }
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!Z) { goto L_00371860; }
    goto L_00371768;
L_003716b4:;
    r0 = _cfg_rd32((r0 + 0x14u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = r9; }
    if (Z) { goto L_003716d0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = (r6) + (0x30u); }
L_003716d0:;
    r0 = _cfg_rd32((r5 + 0x24u));
    _cfg_wr32((r0 + (r4 << 2u)), r10);
    r0 = _cfg_rd32((r5 + 0x44u));
    _cfg_wr32((r0 + (r4 << 2u)), r1);
    r0 = _cfg_rd32((r5 + 0x54u));
    _cfg_wr32((r0 + (r4 << 2u)), r8);
    goto L_00371860;
L_003716ec:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_00371704; }
    r1 = _cfg_rd32(r0);
    r1 = (r1) & (0x1000000u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = r0; }
L_00371704:;
    r2 = (r6) + (0x170u);
    r1 = _cfg_rd32((r1 + 0x1cu));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_0037172c; }
    r2 = _cfg_rd32((r6 + 0x8u));
    { u32 _a = (r2 + 0xb8u); u32 _wb = (r2 + 0xb8u); r3 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r11; }
L_0037172c:;
    r0 = _cfg_rd32((r0 + 0x8u));
    { u32 _a = (r2 + (r1 << 2u)); u32 _wb = (r2 + (r1 << 2u)); r3 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r11; }
    r0 = (r0) + (r2);
    r2 = _cfg_rd32((r5 + 0x24u));
    _cfg_wr32((r2 + (r4 << 2u)), r1);
    r2 = _cfg_rd32((r5 + 0x44u));
    _cfg_wr32((r2 + (r4 << 2u)), r0);
    r0 = _cfg_rd32((r6 + 0x1fcu));
    r0 = (r0) + (r1);
    r1 = _cfg_rd32((r5 + 0x54u));
    _cfg_wr32((r1 + (r4 << 2u)), r0);
    goto L_00371860;
L_00371768:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037177c; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x80000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_0037177c:;
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    r0 = _cfg_rd32((r6 + 0x8u));
    if (Z) { r1 = r11; }
    { u32 _a = (r0 + 0xd0u); u32 _wb = (r0 + 0xd0u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r11; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = (sp) + (0x8u);
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    if (!Z) { r0 = r1; _cfg_logic_f(r0, N, Z); }
    _cfg_wr32((sp + 0x10u), r2);
    if (Z) { goto L_003717ec; }
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003717ec; }
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = (r0) - (r1);
    r0 = (r0) - (0x1cu);
    r1 = _cfg_asr32(r0, 4u);
    goto L_003717f0;
L_003717ec:;
    r1 = (~(0x0u));
L_003717f0:;
    r0 = (r6) + (0x17cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r0 = (r0) + ((r1 << 3u)); }
    if (!Z) { goto L_00371834; }
    r0 = _cfg_rd32((r6 + 0x8u));
    { u32 _a = (r0 + 0xd0u); u32 _wb = (r0 + 0xd0u); r3 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r11; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371834; }
    r0 = (r0) + ((r1 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = r11; }
    if (!Z) { r0 = (r0) + (r2); }
L_00371834:;
    r2 = _cfg_rd32((sp + 0x14u));
    r2 = _cfg_rd32((r2 + 0x8u));
    r0 = (r0) + (r2);
    r2 = _cfg_rd32((r5 + 0x24u));
    _cfg_wr32((r2 + (r4 << 2u)), r1);
    r2 = _cfg_rd32((r5 + 0x44u));
    _cfg_wr32((r2 + (r4 << 2u)), r0);
    r0 = _cfg_rd32((r6 + 0x20cu));
    r0 = (r0) + (r1);
    r1 = _cfg_rd32((r5 + 0x54u));
    _cfg_wr32((r1 + (r4 << 2u)), r0);
L_00371860:;
    r1 = (sp) + (0x14u);
    r0 = r6;
    r0 = __h18_call_00371888(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x34u));
    _cfg_wr32((r1 + (r4 << 2u)), r0);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_00371660; }
L_00371880:;
    sp = (sp) + (0x24u);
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
// DECOMP_FUNC(0x0037a420, 152)
extern "C" u32 __h18_lift_0037a420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037a420");
extern "C" u32 __h18_lift_0037a420(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = (r0) + (0x2cu);
    r5 = r1;
    r0 = r7;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r3 = 0x0u;
L_0037a43c:;
    r0 = (r3) & (0xffu);
    r0 = (r0) + ((r0 << 1u));
    r2 = (r6) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x4u));
L_0037a44c:;
    r1 = (r2) + (0x4u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0037a49c; }
    r1 = (r0) - (0x4u);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_0037a44c; }
    r1 = r4;
    r0 = r2;
    r0 = __h18_call_002bb170(r0, r1, r2, r3);
    r2 = 0x4u;
    r0 = (r4) + (0x8u);
    _cfg_wr8((r4 + 0x10u), r2);
    r0 = __h18_call_002c4244(r0, r1, r2, r3);
    r0 = r7;
    /* nop/hint */
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0037a49c:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (!C) { goto L_0037a43c; }
    r0 = r7;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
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
// DECOMP_FUNC(0x0037b0c0, 328)
extern "C" u32 __h18_lift_0037b0c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b0c0");
extern "C" u32 __h18_lift_0037b0c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r7 = r0;
    r5 = r1;
    r1 = _cfg_rd32(r1);
    r6 = r2;
    r0 = sp;
    r0 = __h18_call_0037bf60(r0, r1, r2, r3);
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0x10u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r8 + 0x184u));
    r9 = (r7) + (0xf4u);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = 0xeu;
    _cfg_wr8((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x10u), r9);
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = sp;
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = r4;
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = _cfg_rd32((r5 + 0x14u));
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd8((r5 + 0x24u));
    _cfg_wr8((r4 + 0x38u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((r5 + 0x18u));
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = _cfg_rd8((r5 + 0x25u));
    _cfg_wr8((r4 + 0x39u), r0);
    r0 = _cfg_rd32((r5 + 0xcu));
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((r5 + 0x1cu));
    _cfg_wr32((r4 + 0x30u), r0);
    r0 = _cfg_rd8((r5 + 0x26u));
    _cfg_wr8((r4 + 0x3au), r0);
    r0 = _cfg_rd32((r5 + 0x10u));
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = _cfg_rd32((r5 + 0x20u));
    _cfg_wr32((r4 + 0x34u), r0);
    r0 = _cfg_rd8((r5 + 0x27u));
    _cfg_wr8((r4 + 0x3bu), r0);
    r0 = r8;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    r8 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0037b1d4; }
    r6 = _cfg_rd8((r6 + 0x4u));
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x7u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x184u));
    r2 = (r1) + (0x14u);
    _cfg_wr32((r1 + 0xcu), r0);
    r0 = 0xfu;
    _cfg_wr8((r1 + 0x4u), r0);
    _cfg_wr32((r1 + 0x10u), r9);
    r0 = r4;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
L_0037b1d4:;
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r8 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r9 = (r7) + (0x400u);
    r9 = (r9) + (0x12cu);
    r5 = (r5) + (0x20u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r8);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = 0x1u;
    r3 = (r7) + (0x400u);
    r3 = (r3) + (0x14cu);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr8((r7 + 0x556u), r0);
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
extern "C" u32 __h18_call_002ac880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac880"); // 0x002ac880
extern "C" u32 __h18_call_002ac864(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac864"); // 0x002ac864
extern "C" u32 __h18_call_00152298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152298"); // 0x00152298
extern "C" u32 __h18_call_0014c168(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014c168"); // 0x0014c168
extern "C" u32 __h18_call_002aca0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aca0c"); // 0x002aca0c
extern "C" u32 __h18_call_002ac8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac8e4"); // 0x002ac8e4
// DECOMP_FUNC(0x0037b82c, 288)
extern "C" u32 __h18_lift_0037b82c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037b82c");
extern "C" u32 __h18_lift_0037b82c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp = (sp) - (0x1cu);
    r6 = r0;
    r8 = r2;
    if (Z) { goto L_0037b940; }
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002ac880(r0, r1, r2, r3);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002ac864(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0037b940; }
    r0 = _cfg_rd32(r4);
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r11 = (~(0x0u)); }
    if (!C || Z) { goto L_0037b934; }
L_0037b870:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!C || Z) { goto L_0037b940; }
    r0 = (r4) + ((r5 << 3u));
    r0 = _cfg_add_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_0037b940; }
    { u32 _b = r0;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r7 = 0x0u;
    _cfg_wr32((sp + 0x4u), r11);
    _cfg_wr8((sp + 0xcu), r7);
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = (sp) + (0x4u);
    r1 = r9;
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0037b940; }
    r0 = _cfg_rd8((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037b8e8; }
    r3 = r8;
    r2 = r10;
    r1 = r9;
    r0 = r6;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_0014c168(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0037b940; }
    goto L_0037b924;
L_0037b8e8:;
    r1 = r9;
    r0 = _cfg_rd32((r6 + 0x4u));
    r10 = r6;
    r9 = r8;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r0;
    _cfg_wr32(sp, r2);
    r3 = r7;
    r2 = r9;
    r0 = r10;
    r0 = __h18_call_002ac8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0037b940; }
L_0037b924:;
    r0 = _cfg_rd32(r4);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_0037b870; }
L_0037b934:;
    sp = (sp) + (0x1cu);
    r0 = 0x1u;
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
L_0037b940:;
    sp = (sp) + (0x1cu);
    r0 = 0x0u;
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

// DECOMP_FUNC(0x0037bac0, 84)
extern "C" u32 __h18_lift_0037bac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bac0");
extern "C" u32 __h18_lift_0037bac0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037bb04; }
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037bb0c; }
    r0 = __h18_call_0037bb14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037bb08; }
    r1 = _cfg_rd8((r0 + 0x98u));
    r0 = _cfg_rd32((r0 + 0x50u));
    r0 = (r0) + (r1);
    { s32 _sv = static_cast<s32>(r0); r0 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_0037bb0c; }
L_0037bb04:;
    r0 = 0x0u;
L_0037bb08:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0037bb0c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037c034, 296)
extern "C" u32 __h18_lift_0037c034(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_0037c034");
extern "C" u32 __h18_lift_0037c034(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    sp = (sp) - (0x2cu);
    r7 = r1;
    r9 = 0x0u;
    r10 = (~(0x0u));
    r8 = _cfg_rd32((sp + 0x50u));
    _cfg_wr32((r0 + 0x4u), r9);
    _cfg_wr32(r0, r10);
    r5 = r0;
    r1 = r2;
    r11 = r3;
    r0 = (sp) + (0x20u);
    _cfg_wr8(r7, r9);
    r0 = __h18_call_002ac880(r0, r1, r2, r3);
    r0 = (sp) + (0x20u);
    r0 = __h18_call_002ac864(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_0037c144; }
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0037c13c; }
    if (!C || Z) { goto L_0037c144; }
    r4 = _cfg_add_f(r6, 0x4u, N, Z, C, V);
    if (Z) { goto L_0037c144; }
    r1 = _cfg_rd32(r4);
    r0 = r8;
    r0 = __h18_call_00235e08(r0, r1, r2, r3);
    r8 = r0; _cfg_logic_f(r8, N, Z);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_0037c13c; }
    _cfg_wr32(sp, r10);
    _cfg_wr8((sp + 0x8u), r9);
    r1 = _cfg_rd32(r4);
    r2 = sp;
    r0 = r11;
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd8((sp + 0x8u));
    _cfg_wr8(r7, r0);
    r0 = _cfg_rd8((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037c138; }
    r2 = 0x1u;
    r1 = r8;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002a7e08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037c138; }
L_0037c104:;
    r2 = _cfg_rd8((sp + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (sp) + (0x10u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037c150; }
    r0 = __h18_call_002a7d80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0037c150; }
    r0 = _cfg_rd32(r6);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_0037c104; }
L_0037c138:;
    r0 = 0x0u;
L_0037c13c:;
    sp = (sp) + (0x2cu);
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
L_0037c144:;
    sp = (sp) + (0x2cu);
    r0 = (~(0x1u));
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
L_0037c150:;
    sp = (sp) + (0x2cu);
    r0 = 0x2u;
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
// DECOMP_FUNC(0x0037c36c, 84)
extern "C" u32 func_0037c36c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[284];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 284));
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
    r6 = _cfg_sub_f(r2, 0x0u, N, Z, C, V);
    sp = (sp) - (0x24u);
    r7 = r0;
    r8 = r1;
    r5 = r3;
    r4 = 0x0u;
    if (C && !Z) { r9 = 0xeu; }
    if (!C || Z) { goto L_0037c3b8; }
L_0037c390:;
    r3 = r7;
    r2 = r8;
    r1 = (sp) + (0x4u);
    r0 = r5;
    _cfg_wr32(sp, r9);
    r0 = func_0036014c(r0, r1, r2, r3);
    r4 = (r4) + (0xeu);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    r5 = (r5) + (0x8u);
    if (!C) { goto L_0037c390; }
L_0037c3b8:;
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
// DECOMP_FUNC(0x0037c3c0, 100)
extern "C" u32 __h18_lift_0037c3c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c3c0");
extern "C" u32 __h18_lift_0037c3c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r6 = r1;
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0037c420; }
L_0037c3dc:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037c410; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z) { goto L_0037c408; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { goto L_0037c408; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
L_0037c408:;
    /* nop/hint */
    r0 = __h18_call_003603d4(r0, r1, r2, r3);
L_0037c410:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037c3dc; }
L_0037c420:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037dad8, 84)
extern "C" u32 __h18_lift_0037dad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037dad8");
extern "C" u32 __h18_lift_0037dad8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_00235ac4(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0xc4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037db28; }
L_0037daf4:;
    r0 = _cfg_rd8((r4 + 0xc6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037db1c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0037db14; }
    r1 = (r5) & (0xffu);
    r0 = (r4) + (0x90u);
    r0 = __h18_call_00235a4c(r0, r1, r2, r3);
L_0037db14:;
    r0 = r4;
    r0 = __h18_call_00235a08(r0, r1, r2, r3);
L_0037db1c:;
    r4 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037daf4; }
L_0037db28:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00381b24, 68)
extern "C" u32 engine_func_00381b24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00381b60; }
    r0 = camp_func_00290a4c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_00381b60; }
    r0 = camp_func_00290a4c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, 0x384u, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_00381b64; }
L_00381b60:;
    r0 = 0x1u;
L_00381b64:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00385d94, 212)
extern "C" u32 __h18_lift_00385d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00385d94");
extern "C" u32 __h18_lift_00385d94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00385e1c; }
L_00385db4:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00385e0c; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00385e0c; }
L_00385df4:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (Z) { goto L_00385e24; }
L_00385e00:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00385df4; }
L_00385e0c:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00385db4; }
L_00385e1c:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00385e24:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x4u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_00385e00; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r1 << 2u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00385edc, 188)
extern "C" u32 __h18_lift_00385edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00385edc");
extern "C" u32 __h18_lift_00385edc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r8 = r0;
    r5 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x310u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0xcu; }
    if (Z || (N != V)) { goto L_00385f90; }
L_00385efc:;
    r0 = _cfg_rd32((r8 + 0x318u));
    r1 = (r5) + ((r5 << 2u));
    r7 = (r0) + ((r1 << 4u));
    r0 = r7;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00385f80; }
    r0 = r7;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r4 = r0;
    r0 = r7;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!C || Z) { goto L_00385f80; }
L_00385f3c:;
    r2 = (r4) + ((r0 << 6u));
    r3 = _cfg_rd8(r2);
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r2 + 0x3cu)); }
    if (Z) { (void)_cfg_sub_f(r2, r6, N, Z, C, V); }
    if (!Z) { goto L_00385f74; }
    r2 = _cfg_rd32((r7 + 0x4cu));
    r3 = (r9) + ((r0 << 4u));
    r2 = _cfg_rd8((r2 + r3));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00385f74; }
    r1 = _cfg_rd32((r7 + 0x4cu));
    r0 = _cfg_rd32((r1 + (r0 << 4u)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00385f74:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { goto L_00385f3c; }
L_00385f80:;
    r0 = _cfg_rd32((r8 + 0x310u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00385efc; }
L_00385f90:;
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
// DECOMP_FUNC(0x00385f98, 212)
extern "C" u32 __h18_lift_00385f98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00385f98");
extern "C" u32 __h18_lift_00385f98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00386020; }
L_00385fb8:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00386010; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00386010; }
L_00385ff8:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (Z) { goto L_00386028; }
L_00386004:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00385ff8; }
L_00386010:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00385fb8; }
L_00386020:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00386028:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x3u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_00386004; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r1 << 3u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0038606c, 216)
extern "C" u32 __h18_lift_0038606c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0038606c");
extern "C" u32 __h18_lift_0038606c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003860f4; }
L_0038608c:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003860e4; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_003860e4; }
L_003860cc:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V);
    if (Z) { goto L_003860fc; }
L_003860d8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_003860cc; }
L_003860e4:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0038608c; }
L_003860f4:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_003860fc:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_003860d8; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r2 = (r1) + ((r1 << 2u));
    r1 = (r2) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 2u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003878d0, 208)
extern "C" u32 __h18_lift_003878d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003878d0");
extern "C" u32 __h18_lift_003878d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00387958; }
L_003878f0:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00387948; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00387948; }
L_00387930:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V);
    if (Z) { goto L_00387960; }
L_0038793c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00387930; }
L_00387948:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003878f0; }
L_00387958:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00387960:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_0038793c; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r0 = (r0) + ((r1 << 3u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003879a0, 208)
extern "C" u32 __h18_lift_003879a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003879a0");
extern "C" u32 __h18_lift_003879a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00387a28; }
L_003879c0:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00387a18; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00387a18; }
L_00387a00:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (Z) { goto L_00387a30; }
L_00387a0c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00387a00; }
L_00387a18:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003879c0; }
L_00387a28:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00387a30:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x2u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_00387a0c; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r0 = (r0) + ((r1 << 4u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00387a70, 212)
extern "C" u32 __h18_lift_00387a70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00387a70");
extern "C" u32 __h18_lift_00387a70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00387af8; }
L_00387a90:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00387ae8; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00387ae8; }
L_00387ad0:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (Z) { goto L_00387b00; }
L_00387adc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00387ad0; }
L_00387ae8:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00387a90; }
L_00387af8:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00387b00:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_00387adc; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r1 << 2u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00387b44, 212)
extern "C" u32 __h18_lift_00387b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00387b44");
extern "C" u32 __h18_lift_00387b44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00387bcc; }
L_00387b64:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00387bbc; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00387bbc; }
L_00387ba4:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x26u, N, Z, C, V);
    if (Z) { goto L_00387bd4; }
L_00387bb0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00387ba4; }
L_00387bbc:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00387b64; }
L_00387bcc:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00387bd4:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_00387bb0; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r1 = (r1) + ((r1 << 2u));
    r0 = (r0) + ((r1 << 3u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00387e88, 360)
extern "C" u32 __h18_lift_00387e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00387e88");
extern "C" u32 __h18_lift_00387e88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r4 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00387fe8; }
L_00387ea4:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r9 = (r0) + ((r1 << 4u));
    r0 = r9;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00387fd8; }
    r0 = r9;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r7 = r0;
    r0 = r9;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (!C || Z) { goto L_00387fd8; }
L_00387ee4:;
    r0 = _cfg_rd8((r7 + (r6 << 6u)));
    (void)_cfg_sub_f(r0, 0x21u, N, Z, C, V);
    if (!Z) { goto L_00387fcc; }
    r0 = _cfg_rd32((r9 + 0x4cu));
    r1 = 0xcu;
    r1 = (r1) + ((r6 << 4u));
    r1 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00387fcc; }
    r0 = _cfg_rd32((r0 + (r6 << 4u)));
    r1 = 0x1u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_00387f78; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_00387f78; }
L_00387f48:;
    r3 = (r1) + ((r1 << 4u));
    r3 = (r5) + ((r3 << 1u));
    r3 = _cfg_rd16s(r3);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00387f6c; }
    r0 = (r1) + ((r1 << 4u));
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x2u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00387f6c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00387f48; }
L_00387f78:;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { goto L_00387fcc; }
L_00387f80:;
    r1 = (r0) + ((r0 << 4u));
    r1 = (r5) + ((r1 << 1u));
    r3 = _cfg_rd16s(r1);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00387fa4; }
    r0 = (r0) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x2u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00387fa4:;
    r1 = _cfg_rd16s((r1 + 0x22u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_00387fc0; }
    r0 = (r0) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x24u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00387fc0:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00387f80; }
L_00387fcc:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (!C) { goto L_00387ee4; }
L_00387fd8:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00387ea4; }
L_00387fe8:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00387ff0, 212)
extern "C" u32 __h18_lift_00387ff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00387ff0");
extern "C" u32 __h18_lift_00387ff0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00388078; }
L_00388010:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00388068; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00388068; }
L_00388050:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (Z) { goto L_00388080; }
L_0038805c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00388050; }
L_00388068:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00388010; }
L_00388078:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00388080:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_0038805c; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r1 = (r1) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 2u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003880c4, 212)
extern "C" u32 __h18_lift_003880c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003880c4");
extern "C" u32 __h18_lift_003880c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0038814c; }
L_003880e4:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038813c; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_0038813c; }
L_00388124:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x27u, N, Z, C, V);
    if (Z) { goto L_00388154; }
L_00388130:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00388124; }
L_0038813c:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003880e4; }
L_0038814c:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00388154:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_00388130; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r1 = (r1) + ((r1 << 2u));
    r0 = (r0) + ((r1 << 3u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00388198, 204)
extern "C" u32 __h18_lift_00388198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00388198");
extern "C" u32 __h18_lift_00388198(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r6 = 0x6u;
    r9 = 0x0u;
    r11 = r0;
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r9;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0038825c; }
L_003881bc:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038824c; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r7 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_0038824c; }
L_003881fc:;
    r0 = (r7) + ((r4 << 6u));
    r0 = _cfg_rd8s(r0);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00388240; }
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0xcu;
    r1 = (r1) + ((r4 << 4u));
    r1 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00388240; }
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r1 = _cfg_rd32(sp);
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = (r9) + (r0);
L_00388240:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { goto L_003881fc; }
L_0038824c:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003881bc; }
L_0038825c:;
    r0 = r9;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00389294, 228)
extern "C" u32 __h18_lift_00389294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00389294");
extern "C" u32 __h18_lift_00389294(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r7 = r0;
    r8 = r1;
    r0 = _cfg_rd32((r0 + 0x310u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0xcu; }
    if (Z || (N != V)) { goto L_00389370; }
L_003892b4:;
    r0 = _cfg_rd32((r7 + 0x318u));
    r1 = (r6) + ((r6 << 2u));
    r5 = (r0) + ((r1 << 4u));
    r0 = r5;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00389360; }
    r0 = r5;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r2 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!C || Z) { goto L_00389360; }
L_003892f4:;
    r1 = _cfg_rd8((r4 + (r0 << 6u)));
    (void)_cfg_sub_f(r1, 0x13u, N, Z, C, V);
    if (!Z) { goto L_00389354; }
    r1 = _cfg_rd32((r5 + 0x4cu));
    r3 = (r9) + ((r0 << 4u));
    r3 = _cfg_rd8((r1 + r3));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00389354; }
    r1 = _cfg_rd32((r1 + (r0 << 4u)));
    r3 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (Z || (N != V)) { goto L_00389354; }
    r12 = _cfg_rd32((r1 + 0x14u));
    r3 = (r1) + ((r8 << 4u));
    r3 = (r3) + (r12);
    r12 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00389354; }
    r3 = _cfg_rd32((r3 + 0x8u));
    r1 = _cfg_add_f(r1, r3, N, Z, C, V);
    if (Z) { goto L_00389354; }
    r1 = _cfg_rd32((r5 + 0x4cu));
    r0 = _cfg_rd32((r1 + (r0 << 4u)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00389354:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!C) { goto L_003892f4; }
L_00389360:;
    r0 = _cfg_rd32((r7 + 0x310u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003892b4; }
L_00389370:;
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
// DECOMP_FUNC(0x00389378, 312)
extern "C" u32 __h18_lift_00389378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389378");
extern "C" u32 __h18_lift_00389378(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r4 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003894a8; }
L_00389394:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r9 = (r0) + ((r1 << 4u));
    r0 = r9;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00389498; }
    r0 = r9;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r7 = r0;
    r0 = r9;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (!C || Z) { goto L_00389498; }
L_003893d4:;
    r0 = _cfg_rd8((r7 + (r6 << 6u)));
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (!Z) { goto L_0038948c; }
    r0 = _cfg_rd32((r9 + 0x4cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + (r6 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_00389444; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_00389444; }
L_00389424:;
    r3 = _cfg_rd32((r5 + (r1 << 6u)));
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00389438; }
    r0 = (r5) + ((r1 << 6u));
    goto L_00389460;
L_00389438:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389424; }
L_00389444:;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { goto L_0038948c; }
L_0038944c:;
    r1 = (r5) + ((r0 << 6u));
    r3 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00389468; }
    r0 = (r5) + ((r0 << 6u));
L_00389460:;
    r0 = (r0) + (0x4u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389468:;
    r1 = _cfg_rd32((r1 + 0x40u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_00389480; }
    r0 = (r5) + ((r0 << 6u));
    r0 = (r0) + (0x44u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389480:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0038944c; }
L_0038948c:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (!C) { goto L_003893d4; }
L_00389498:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389394; }
L_003894a8:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003894b0, 212)
extern "C" u32 __h18_lift_003894b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003894b0");
extern "C" u32 __h18_lift_003894b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00389538; }
L_003894d0:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00389528; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00389528; }
L_00389510:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V);
    if (Z) { goto L_00389540; }
L_0038951c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00389510; }
L_00389528:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003894d0; }
L_00389538:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389540:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_0038951c; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r1 << 2u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00389584, 208)
extern "C" u32 __h18_lift_00389584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389584");
extern "C" u32 __h18_lift_00389584(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0038960c; }
L_003895a4:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003895fc; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_003895fc; }
L_003895e4:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (Z) { goto L_00389614; }
L_003895f0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_003895e4; }
L_003895fc:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003895a4; }
L_0038960c:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389614:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_003895f0; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r0 = (r0) + ((r1 << 5u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00389654, 228)
extern "C" u32 __h18_lift_00389654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389654");
extern "C" u32 __h18_lift_00389654(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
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
    sp = (sp) - (0x8u);
    r5 = 0x0u;
    r9 = r2;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003896e0; }
L_00389678:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003896d0; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_003896d0; }
L_003896b8:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_003896ec; }
L_003896c4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_003896b8; }
L_003896d0:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389678; }
L_003896e0:;
    sp = (sp) + (0x14u);
    r0 = 0x0u;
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
L_003896ec:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_003896c4; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    sp = (sp) + (0x14u);
    r2 = (r1) + ((r1 << 2u));
    r1 = (r2) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 4u));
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
// DECOMP_FUNC(0x003897ac, 356)
extern "C" u32 __h18_lift_003897ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003897ac");
extern "C" u32 __h18_lift_003897ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00389908; }
L_003897c8:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r9 = (r0) + ((r1 << 4u));
    r0 = r9;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003898f8; }
    r0 = r9;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r7 = r0;
    r0 = r9;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (!C || Z) { goto L_003898f8; }
L_00389808:;
    r0 = _cfg_rd8((r7 + (r6 << 6u)));
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    if (!Z) { goto L_003898ec; }
    r0 = _cfg_rd32((r9 + 0x4cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + (r6 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_0038988c; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_0038988c; }
L_00389858:;
    r3 = (r1) + ((r1 << 3u));
    r3 = (r3) + ((r1 << 4u));
    r3 = _cfg_rd32((r4 + (r3 << 2u)));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z) { goto L_00389880; }
    r0 = (r1) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x4u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389880:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389858; }
L_0038988c:;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { goto L_003898ec; }
L_00389894:;
    r1 = (r0) + ((r0 << 3u));
    r1 = (r1) + ((r0 << 4u));
    r3 = _cfg_rd32((r4 + (r1 << 2u)));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z) { goto L_003898bc; }
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x4u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_003898bc:;
    r1 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x64u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_003898e0; }
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x68u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_003898e0:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389894; }
L_003898ec:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (!C) { goto L_00389808; }
L_003898f8:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003897c8; }
L_00389908:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003899b4, 208)
extern "C" u32 __h18_lift_003899b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003899b4");
extern "C" u32 __h18_lift_003899b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00389a3c; }
L_003899d4:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00389a2c; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00389a2c; }
L_00389a14:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V);
    if (Z) { goto L_00389a44; }
L_00389a20:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00389a14; }
L_00389a2c:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003899d4; }
L_00389a3c:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389a44:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_00389a20; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r0 = (r0) + ((r1 << 3u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00389a84, 212)
extern "C" u32 __h18_lift_00389a84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389a84");
extern "C" u32 __h18_lift_00389a84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00389b0c; }
L_00389aa4:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00389afc; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00389afc; }
L_00389ae4:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V);
    if (Z) { goto L_00389b14; }
L_00389af0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00389ae4; }
L_00389afc:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389aa4; }
L_00389b0c:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389b14:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x2u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_00389af0; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r1 << 3u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00389b58, 212)
extern "C" u32 __h18_lift_00389b58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389b58");
extern "C" u32 __h18_lift_00389b58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00389be0; }
L_00389b78:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00389bd0; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00389bd0; }
L_00389bb8:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V);
    if (Z) { goto L_00389be8; }
L_00389bc4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00389bb8; }
L_00389bd0:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389b78; }
L_00389be0:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389be8:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x3u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_00389bc4; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r1 = ((r1 << 3u)) - (r1);
    r0 = (r0) + ((r1 << 2u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00389c2c, 216)
extern "C" u32 __h18_lift_00389c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389c2c");
extern "C" u32 __h18_lift_00389c2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00389cb4; }
L_00389c4c:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00389ca4; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00389ca4; }
L_00389c8c:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V);
    if (Z) { goto L_00389cbc; }
L_00389c98:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00389c8c; }
L_00389ca4:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389c4c; }
L_00389cb4:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389cbc:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x4u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_00389c98; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r2 = (r1) + ((r1 << 1u));
    r1 = (r2) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 2u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00389d04, 212)
extern "C" u32 __h18_lift_00389d04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389d04");
extern "C" u32 __h18_lift_00389d04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = 0x0u;
    r9 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00389d8c; }
L_00389d24:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00389d7c; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00389d7c; }
L_00389d64:;
    r0 = _cfg_rd8((r6 + (r4 << 6u)));
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (Z) { goto L_00389d94; }
L_00389d70:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00389d64; }
L_00389d7c:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389d24; }
L_00389d8c:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389d94:;
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N != V) { r5 = (r5) + (r0); }
    if (N != V) { goto L_00389d70; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r9) - (r5);
    r1 = ((r1 << 4u)) - (r1);
    r0 = (r0) + ((r1 << 2u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00389e54, 380)
extern "C" u32 __h18_lift_00389e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00389e54");
extern "C" u32 __h18_lift_00389e54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r4 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00389fc8; }
L_00389e70:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r9 = (r0) + ((r1 << 4u));
    r0 = r9;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00389fb8; }
    r0 = r9;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r7 = r0;
    r0 = r9;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (!C || Z) { goto L_00389fb8; }
L_00389eb0:;
    r0 = _cfg_rd8((r7 + (r6 << 6u)));
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (!Z) { goto L_00389fac; }
    r0 = _cfg_rd32((r9 + 0x4cu));
    r1 = 0xcu;
    r1 = (r1) + ((r6 << 4u));
    r1 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00389fac; }
    r0 = _cfg_rd32((r0 + (r6 << 4u)));
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_00389f4c; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_00389f4c; }
L_00389f14:;
    r3 = (r1) + ((r1 << 2u));
    r3 = (r3) + ((r1 << 3u));
    r3 = (r5) + ((r3 << 1u));
    r3 = _cfg_rd16s(r3);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00389f40; }
    r0 = (r1) + ((r1 << 2u));
    r0 = (r0) + ((r1 << 3u));
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x2u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389f40:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389f14; }
L_00389f4c:;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { goto L_00389fac; }
L_00389f54:;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r1) + ((r0 << 3u));
    r1 = (r5) + ((r1 << 1u));
    r3 = _cfg_rd16s(r1);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00389f80; }
    r1 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 3u));
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x2u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389f80:;
    r1 = _cfg_rd16s((r1 + 0x1au));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_00389fa0; }
    r1 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 3u));
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x1cu);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00389fa0:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389f54; }
L_00389fac:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (!C) { goto L_00389eb0; }
L_00389fb8:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00389e70; }
L_00389fc8:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00389fec, 252)
extern "C" u32 __h18_lift_00389fec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00389fec");
extern "C" u32 __h18_lift_00389fec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    sp = (sp) - (0x14u);
    r1 = 0x17u;
    r10 = r3;
    r11 = r2;
    r2 = (sp) + (0x38u);
    { u32 _b = r2;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    r9 = _cfg_rd32(_b + 12u);
    }
    r2 = r3;
    r0 = __h18_call_002a7094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0038a0dc; }
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038a0c8; }
    r5 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038a0dc; }
L_0038a038:;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_0038a0d0; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038a0dc; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0038a0c4; }
L_0038a05c:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r1 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r2 = _cfg_rd32((r0 + 0xcu));
    r3 = _cfg_rd32((r0 + 0x8u));
    { u32 _b = r0;
    r12 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r0 = (r1) + (r9);
    r1 = (r2) + (r8);
    r2 = (r3) + (r7);
    r3 = (r12) + ((r12 << 1u));
    r3 = ((r12 << 7u)) - (r3);
    _cfg_wr32((sp + 0x8u), r1);
    r3 = (lr) + ((r3 << 3u));
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(r6);
    r3 = r10;
    r2 = 0x17u;
    r1 = r11;
    r0 = __h18_call_003935ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0038a05c; }
L_0038a0c4:;
    r0 = 0x1u;
L_0038a0c8:;
    sp = (sp) + (0x14u);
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
L_0038a0d0:;
    r5 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0038a038; }
L_0038a0dc:;
    sp = (sp) + (0x14u);
    r0 = 0x0u;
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
// DECOMP_FUNC(0x0038bc58, 168)
extern "C" u32 __h18_lift_0038bc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0038bc58");
extern "C" u32 __h18_lift_0038bc58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038bcf0; }
    r0 = _cfg_rd8((r4 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x48u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0038bc8c; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
L_0038bc8c:;
    r0 = _cfg_rd8((r4 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x48u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0038bcf0; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r2 = _cfg_rd32((r4 + 0x4cu)); }
    r0 = 0x0u;
    if (C && !Z) { r3 = 0xcu; }
    if (!C || Z) { goto L_0038bcf0; }
L_0038bcc8:;
    r12 = (r3) + ((r0 << 4u));
    r12 = _cfg_rd8((r2 + r12));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038bce4; }
    r12 = _cfg_rd32((r2 + (r0 << 4u)));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038bcf8; }
L_0038bce4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { goto L_0038bcc8; }
L_0038bcf0:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0038bcf8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00394eec, 192)
extern "C" u32 script_vm_func_00394eec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r6 = 0x0u;
    r8 = r1;
    r9 = r0;
    r0 = camp_func_002b4854(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_00394fa4; }
    r10 = 0x0u;
    r1 = r0;
    r3 = r10;
    r2 = r8;
    r0 = (~(0x0u));
    _cfg_wr32(sp, r10);
    r0 = camp_func_00232cfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x1u; }
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
L_00394f38:;
    r0 = (r5) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00394f68; }
    r3 = 0x0u;
    r2 = r8;
    r1 = r7;
    _cfg_wr32(sp, r10);
    r0 = camp_func_00232cfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x1u; }
L_00394f68:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00394f38; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00394fa4; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00394f9c; }
    r0 = _cfg_rd8((r7 + 0x6eu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00394f9c; }
    r1 = 0x1u;
    r0 = r9;
    r0 = ui_func_00250fc4(r0, r1, r2, r3);
L_00394f9c:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00394fa4:;
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00394fac, 120)
extern "C" u32 camp_func_00394fac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x3bu, N, Z, C, V);
    if (C && !Z) { goto L_0039501c; }
    r0 = camp_func_002b4854(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r0 + 0x6eu));
    _cfg_logic_f((r0) & (0xf0u), N, Z);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0039501c; }
L_00394fd8:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00395010; }
    r0 = camp_func_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00395010; }
    r1 = _cfg_rd8((r6 + 0x6eu));
    r0 = _cfg_rd8((r0 + 0x35u));
    (void)_cfg_sub_f(r0, (r1 >> 4u), N, Z, C, V);
    if (!Z) { goto L_00395010; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00395010:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00394fd8; }
L_0039501c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003950f8, 244)
extern "C" u32 __h18_lift_003950f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003950f8");
extern "C" u32 __h18_lift_003950f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r4 = r0;
    r0 = 0x0u;
    r5 = r1;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd16((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00395128; }
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
L_00395128:;
    r0 = _cfg_rd16((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039513c; }
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
L_0039513c:;
    r8 = 0x0u;
    r10 = sp;
    r11 = 0xfc00u;
L_00395148:;
    r9 = 0x0u;
    r0 = 0x74u;
    r4 = r9;
    r6 = (r0) + ((r8 << 1u));
L_00395158:;
    r0 = _cfg_rd32((r10 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003951b0; }
    r0 = _cfg_rd16s((r0 + r6));
    r0 = (r0 << 14u);
    r7 = (r0 >> 24u);
    r0 = _cfg_rd16(r5);
    r1 = r7;
    r0 = (r0 >> 10u);
    r0 = __h18_call_002992d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003951b0; }
    r0 = _cfg_rd16(r5);
    r1 = (r11) & ((r7 << 10u));
    r0 = (r0) & ~(0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16(r5, r0);
    r0 = _cfg_rd32((r10 + (r4 << 2u)));
    r0 = _cfg_rd16((r0 + r6));
    r0 = (r0 << 22u);
    r9 = _cfg_asr32(r0, 22u);
L_003951b0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (!C) { goto L_00395158; }
    r0 = _cfg_rd16(r5);
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x12u, N, Z, C, V);
    r1 = (r0) & ~(0xfc00u);
    r1 = (r1) + (r9);
    r0 = (r0) & (0xfc00u);
    r1 = (r1) & ~(0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16(r5, r0);
    r5 = (r5 + 0x2u);
    if (N != V) { goto L_00395148; }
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
// DECOMP_FUNC(0x00399854, 144)
extern "C" u32 script_vm_func_00399854(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x400u;
    r0 = script_vm_func_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003998e0; }
    r0 = 0x76u;
    r0 = battle_func_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003998e0; }
L_00399880:;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (N != V) { goto L_003998a4; }
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x218u);
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
L_003998a4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_00399880; }
    r0 = (r5) + (0x800u);
    r0 = (r0) + (0x48u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003998d4; }
    r0 = 0x2u;
    r1 = 0x0u;
    { u32 _a = (r5 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003998d4:;
    r0 = _cfg_rd32((r5 + 0x14u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x14u), r0);
L_003998e0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0039b054, 348)
extern "C" u32 __h18_lift_0039b054(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0039b054");
extern "C" u32 __h18_lift_0039b054(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r5 = r3;
    r3 = (sp) + (0x28u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    { u32 _b = r3;
    r8 = _cfg_rd32(_b + 0u);
    r11 = _cfg_rd32(_b + 4u);
    }
    r4 = (r0) + ((r1 << 4u));
    if (Z) { goto L_0039b18c; }
    r0 = sp;
    r0 = __h18_call_00247414(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_002473d8(r0, r1, r2, r3);
    r1 = r0;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_0039b0dc; }
L_0039b09c:;
    r2 = (r0) + ((r0 << 2u));
    r3 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd16s(r3);
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0039b0dc; }
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_0039b0d0; }
    r3 = _cfg_rd16s((r3 + 0x2u));
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (!Z) { goto L_0039b0d0; }
    r0 = (r0) + ((r0 << 2u));
    r7 = (r1) + ((r0 << 2u));
    goto L_0039b0e0;
L_0039b0d0:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { goto L_0039b09c; }
L_0039b0dc:;
    r7 = r10;
L_0039b0e0:;
    r0 = sp;
    r9 = _cfg_rd8((r7 + 0x4u));
    r0 = __h18_call_00231664(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_00231628(r0, r1, r2, r3);
    r1 = r0;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_0039b14c; }
L_0039b10c:;
    r2 = (r0) + ((r0 << 2u));
    r3 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd8s(r3);
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0039b14c; }
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_0039b140; }
    r2 = _cfg_rd8((r3 + 0x1u));
    (void)_cfg_sub_f(r2, r9, N, Z, C, V);
    if (!Z) { goto L_0039b140; }
    r0 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 2u));
    goto L_0039b150;
L_0039b140:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { goto L_0039b10c; }
L_0039b14c:;
    r0 = r10;
L_0039b150:;
    _cfg_wr16((r4 + 0x62u), r5);
    _cfg_wr8((r4 + 0x64u), r8);
    r1 = _cfg_rd8((r7 + 0x4u));
    _cfg_wr16((r4 + 0x66u), r1);
    r1 = _cfg_rd8((r0 + 0x3u));
    r0 = _cfg_rd32((sp + 0x38u));
    _cfg_wr8((r4 + 0x68u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r4 + 0x69u), r0); }
    if (Z) { _cfg_wr8((r4 + 0x69u), r10); }
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_wr16((r4 + 0x6au), r11);
    _cfg_wr16((r4 + 0x6cu), r0);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_0039b18c:;
    _cfg_wr16((r4 + 0x62u), r10);
    _cfg_wr8((r4 + 0x64u), r10);
    _cfg_wr16((r4 + 0x66u), r10);
    _cfg_wr8((r4 + 0x68u), r10);
    _cfg_wr8((r4 + 0x69u), r10);
    _cfg_wr16((r4 + 0x6au), r10);
    _cfg_wr16((r4 + 0x6cu), r10);
    _cfg_wr8((r4 + 0x65u), r10);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0039c618, 384)
extern "C" u32 ui_func_0039c618(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_0039c764; }
    r0 = _cfg_rd8s((r4 + 0x5bu));
    r5 = (r4) + (0x5800u);
    r6 = (r4) + (0x5a00u);
    r7 = (r4) + (0x800u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = 0x1u;
    r5 = (r5) + (0x28cu);
    r6 = (r6) + (0x8du);
    r7 = (r7) + (0xd4u);
    if (Z) { goto L_0039c6b0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0039c764; }
    r0 = r7;
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x960u);
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    r7 = (r4) + (0x198u);
    r1 = 0x0u;
    r0 = r7;
    r0 = camp_func_002b9220(r0, r1, r2, r3);
    r0 = r7;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039c768; }
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0x164u);
    r0 = shop_func_002313d4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & ~(0x1000u);
    r0 = (r0) & ~(0x8u);
    _cfg_wr32((r4 + 0x10u), r0);
    goto L_0039c78c;
L_0039c6b0:;
    r0 = r7;
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    r8 = (r4) + (0x224u);
    r0 = r8;
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0039c738; }
    r0 = (r4) + (0x100u);
    r0 = (r0) + (0x62u);
    r1 = _cfg_rd32((r4 + 0x5cu));
    r10 = r0;
    r0 = func_0039fa54(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r10;
    r0 = func_0039fa7c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x5cu));
    r2 = 0x0u;
    r0 = r4;
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    _cfg_wr32((r4 + 0x18u), r2);
    if (N != V) { goto L_0039c71c; }
    _cfg_wr8((r0 + 0xcu), r2);
    r0 = script_vm_func_0023187c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0039c724;
L_0039c71c:;
    _cfg_wr8((r0 + 0xcu), r9);
    r0 = script_vm_func_002316a0(r0, r1, r2, r3);
L_0039c724:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = r7;
    r0 = battle_func_002af854(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x5bu), r9);
L_0039c738:;
    r0 = r8;
    r0 = shop_func_002bef70(r0, r1, r2, r3);
    r7 = r0;
    r0 = r8;
    r0 = ui_func_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r7;
    r0 = (r4) + (0x164u);
    r0 = shop_func_002313d4(r0, r1, r2, r3);
    _cfg_wr8(r5, r9);
    _cfg_wr8(r6, r9);
L_0039c764:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0039c768:;
    r0 = r7;
    r0 = shop_func_002bef70(r0, r1, r2, r3);
    r8 = r0;
    r0 = r7;
    r0 = ui_func_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r8;
    r0 = (r4) + (0x164u);
    r0 = shop_func_002313d4(r0, r1, r2, r3);
L_0039c78c:;
    _cfg_wr8(r5, r9);
    _cfg_wr8(r6, r9);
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
// DECOMP_FUNC(0x0039c798, 428)
extern "C" u32 __h18_lift_0039c798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039c798");
extern "C" u32 __h18_lift_0039c798(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r4 = r0;
    r0 = (r0) + (0x100u);
    r0 = (r0) + (0x62u);
    r8 = r1;
    r6 = r0;
    r0 = __h18_call_00231f6c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002327c4(r0, r1, r2, r3);
    r7 = r0;
    r0 = sp;
    r0 = __h18_call_00231664(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_00231628(r0, r1, r2, r3);
    r1 = r0;
    r12 = 0x0u;
    r10 = (r4) + (0x5800u);
    r11 = (r4) + (0x5a00u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = r12;
    r9 = (r4) + (0x12000u);
    r10 = (r10) + (0x28cu);
    r11 = (r11) + (0x8du);
    if (Z || (N != V)) { goto L_0039c860; }
L_0039c804:;
    r2 = (r0) + ((r0 << 2u));
    r3 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd8s(r3);
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0039c860; }
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_0039c854; }
    r2 = _cfg_rd8((r3 + 0x1u));
    (void)_cfg_sub_f(r2, r8, N, Z, C, V);
    if (!Z) { goto L_0039c854; }
    r0 = (r0) + ((r0 << 2u));
    r0 = _cfg_add_f(r1, (r0 << 2u), N, Z, C, V);
    if (Z) { goto L_0039c860; }
L_0039c838:;
    r1 = _cfg_rd8s((r0 + 0x3u));
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x60u), r1);
    _cfg_wr32((r9 + 0x1ccu), r1);
    _cfg_wr8(r10, r0);
    _cfg_wr8(r11, r0);
L_0039c850:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_0039c854:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { goto L_0039c804; }
L_0039c860:;
    r0 = sp;
    _cfg_wr8((r4 + 0x60u), r12);
    r0 = __h18_call_00247414(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_002473d8(r0, r1, r2, r3);
    r1 = r0;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_0039c850; }
L_0039c88c:;
    r2 = (r0) + ((r0 << 2u));
    r3 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd16s(r3);
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0039c850; }
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_0039c924; }
    r2 = _cfg_rd16s((r3 + 0x2u));
    (void)_cfg_sub_f(r2, r7, N, Z, C, V);
    if (!Z) { goto L_0039c924; }
    r0 = (r0) + ((r0 << 2u));
    r0 = _cfg_add_f(r1, (r0 << 2u), N, Z, C, V);
    if (Z) { goto L_0039c850; }
    r7 = _cfg_rd8((r0 + 0x4u));
    r0 = sp;
    r0 = __h18_call_00231664(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_00231628(r0, r1, r2, r3);
    r1 = r0;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_0039c850; }
L_0039c8ec:;
    r2 = (r0) + ((r0 << 2u));
    r3 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd8s(r3);
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0039c850; }
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_0039c934; }
    r2 = _cfg_rd8((r3 + 0x1u));
    (void)_cfg_sub_f(r2, r7, N, Z, C, V);
    if (!Z) { goto L_0039c934; }
    r0 = (r0) + ((r0 << 2u));
    r0 = _cfg_add_f(r1, (r0 << 2u), N, Z, C, V);
    if (!Z) { goto L_0039c838; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_0039c924:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { goto L_0039c88c; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_0039c934:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { goto L_0039c8ec; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0039ebe8, 384)
extern "C" u32 __h18_lift_0039ebe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039ebe8");
extern "C" u32 __h18_lift_0039ebe8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r7 = (r0) + (0x12000u);
    r9 = 0x0u;
    r0 = _cfg_rd32((r7 + 0x1b4u));
    r8 = r9;
    r5 = r9;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = 0x1u; }
    if (Z || (N != V)) { goto L_0039ece4; }
L_0039ec10:;
    r1 = (r5) + ((r5 << 1u));
    r0 = _cfg_rd8s((r6 + 0x60u));
    r1 = (r6) + ((r1 << 4u));
    r4 = (r1) + (0x6000u);
    r4 = (r4) + (0x1b4u);
    r1 = _cfg_rd16s((r4 + 0x6u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0039ecd0; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd8((r4 + 0x3u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0x2u));
    if (Z) { goto L_0039ec7c; }
    r0 = __h18_call_0024c500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039ecd0; }
    r0 = _cfg_rd8((r4 + 0x1u));
    r8 = _cfg_rd8((r4 + 0x2u));
    _cfg_wr8(r4, r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039ecd4; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_0034227c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x1u), r9); }
    goto L_0039ecd4;
L_0039ec7c:;
    /* nop/hint */
    r0 = __h18_call_0024c500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0039ecd0; }
    r1 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039ecb0; }
    r0 = _cfg_rd8((r4 + 0x2u));
    r0 = __h18_call_0024c500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0039ecd0; }
L_0039ecb0:;
    r1 = _cfg_rd8((r4 + 0x5u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039ed10; }
    r0 = _cfg_rd8((r4 + 0x2u));
    r0 = __h18_call_0024c500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039ed10; }
L_0039ecd0:;
    _cfg_wr8(r4, r9);
L_0039ecd4:;
    r0 = _cfg_rd32((r7 + 0x1b4u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0039ec10; }
L_0039ece4:;
    (void)_cfg_sub_f(r8, 0x67u, N, Z, C, V);
    _cfg_wr32((r7 + 0x1b8u), r9);
    if (Z) { goto L_0039ed50; }
    if (!Z && (N == V)) { goto L_0039ed28; }
    (void)_cfg_sub_f(r8, 0x2eu, N, Z, C, V);
    if (Z) { goto L_0039ed50; }
    if (!Z && (N == V)) { goto L_0039ed18; }
    (void)_cfg_sub_f(r8, 0x11u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r8, 0x2du, N, Z, C, V); }
    if (!Z) { goto L_0039ed58; }
    goto L_0039ed50;
L_0039ed10:;
    _cfg_wr8(r4, r10);
    goto L_0039ecd4;
L_0039ed18:;
    (void)_cfg_sub_f(r8, 0x4fu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r8, 0x58u, N, Z, C, V); }
    if (!Z) { goto L_0039ed58; }
    goto L_0039ed50;
L_0039ed28:;
    (void)_cfg_sub_f(r8, 0x9du, N, Z, C, V);
    if (Z) { goto L_0039ed50; }
    if (!Z && (N == V)) { goto L_0039ed44; }
    (void)_cfg_sub_f(r8, 0x89u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r8, 0x8cu, N, Z, C, V); }
    if (!Z) { goto L_0039ed58; }
    goto L_0039ed50;
L_0039ed44:;
    (void)_cfg_sub_f(r8, 0xa1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r8, 0xa4u, N, Z, C, V); }
    if (!Z) { goto L_0039ed58; }
L_0039ed50:;
    r0 = 0x2u;
    _cfg_wr32((r7 + 0x1b8u), r0);
L_0039ed58:;
    r6 = (r6) + (0x5a00u);
    r6 = (r6) + (0x8eu);
    _cfg_wr8(r6, r9);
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
// DECOMP_FUNC(0x003a6738, 216)
extern "C" u32 __h18_lift_003a6738(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a6738");
extern "C" u32 __h18_lift_003a6738(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (!Z) { (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V); }
    sp = (sp) - (0xcu);
    r7 = r1;
    if (!Z) { goto L_003a676c; }
    r3 = (sp) + (0x4u);
    r2 = sp;
    r0 = (~(0x0u));
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a6804; }
L_003a676c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003a6788; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003a67a8; }
    goto L_003a67f8;
L_003a6788:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = (r0) + (0x9000u);
    r5 = (r5) + (0xf0u);
    goto L_003a67b8;
L_003a67a8:;
    r6 = 0x3u;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = (r0) + (0x9000u);
    r5 = (r5) + (0x108u);
L_003a67b8:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003a67f8; }
L_003a67c4:;
    r0 = _cfg_rd8s((r5 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003a67ec; }
    r3 = (sp) + (0x4u);
    r2 = sp;
    r1 = r7;
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a6804; }
L_003a67ec:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_003a67c4; }
L_003a67f8:;
    sp = (sp) + (0xcu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_003a6804:;
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a6810, 208)
extern "C" u32 __h18_lift_003a6810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a6810");
extern "C" u32 __h18_lift_003a6810(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (!Z) { (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V); }
    r7 = r1;
    r8 = r2;
    if (!Z) { goto L_003a6844; }
    r3 = sp;
    r1 = (~(0x0u));
    r0 = r7;
    r0 = __h18_call_002623ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a68d8; }
L_003a6844:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003a6860; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003a6880; }
    goto L_003a68d0;
L_003a6860:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = (r0) + (0x9000u);
    r5 = (r5) + (0xf0u);
    goto L_003a6890;
L_003a6880:;
    r6 = 0x3u;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = (r0) + (0x9000u);
    r5 = (r5) + (0x108u);
L_003a6890:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003a68d0; }
L_003a689c:;
    r1 = _cfg_rd8s((r5 + r4));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003a68c4; }
    r3 = sp;
    r2 = r8;
    r0 = r7;
    r0 = __h18_call_002623ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a68d8; }
L_003a68c4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_003a689c; }
L_003a68d0:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003a68d8:;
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
// DECOMP_FUNC(0x003ab2d4, 116)
extern "C" u32 __h18_lift_003ab2d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003ab2d4");
extern "C" u32 __h18_lift_003ab2d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_003ad554(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ab344; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x198u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x5a0u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = __h18_call_003aaef0(r0, r1, r2, r3);
    r0 = 0x3eu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 5u));
    r1 = 0x0u;
    r5 = _cfg_rd32((r0 + 0x5b4u));
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (0x0u) - (r5);
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
    r0 = 0x2u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003ab344:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003ab9e8, 124)
extern "C" u32 ui_func_003ab9e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x188u);
    r0 = r5;
    r0 = ui_func_002bf9f0(r0, r1, r2, r3);
    r0 = r5;
    r0 = shop_func_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = ui_func_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0xc8u);
    r0 = shop_func_002313d4(r0, r1, r2, r3);
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aba60; }
    r0 = ui_func_0026b7cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aba60; }
    r0 = camp_func_00241b74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aba60; }
    r0 = script_vm_func_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aba60; }
    r0 = 0xbu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003aba60:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003abb68, 92)
extern "C" u32 __h18_lift_003abb68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003abb68");
extern "C" u32 __h18_lift_003abb68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x500u);
    r7 = r0;
    r0 = _cfg_rd16s((r5 + 0xa8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = (r7) + (0x400u); }
    if (!Z && (N == V)) { r6 = (r6) + (0x1a8u); }
    if (Z || (N != V)) { goto L_003abbac; }
L_003abb8c:;
    r0 = (r6) + ((r4 << 5u));
    r1 = 0x0u;
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = __h18_call_002f5e68(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xa8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003abb8c; }
L_003abbac:;
    r2 = 0x1u;
    r0 = 0xcu;
    r1 = 0x0u;
    _cfg_wr8((r7 + 0x10u), r2);
    { u32 _a = (r7 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003abbc4, 304)
extern "C" u32 shop_func_003abbc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x5a0u));
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003abc00; }
    r0 = script_vm_func_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (Z) { goto L_003abc04; }
    r0 = 0x0u;
    r0 = shop_func_002356d4(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = 0x3u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
L_003abc00:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003abc04:;
    r5 = (r4) + (0xa000u);
    r5 = (r5) + (0x5b0u);
    r0 = (r4) + (0x20u);
    _cfg_wr8(r5, r7);
    r0 = shop_func_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 5u));
    r6 = _cfg_rd32((r0 + 0x5b4u));
    r0 = script_vm_func_0022ebbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (C && !Z) { r0 = 0x1u; }
    if (C && !Z) { _cfg_wr8(r5, r0); }
    if (C && !Z) { goto L_003abc60; }
    r6 = (r4) + (0x400u);
    r6 = (r6) + (0x1a8u);
    r0 = (r4) + (0x20u);
    r0 = shop_func_002337a0(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 5u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = camp_func_00262edc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (Z) { goto L_003abc8c; }
L_003abc5c:;
    _cfg_wr8(r5, r0);
L_003abc60:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003abcc8; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_003abcb0; }
    r0 = shop_func_002356d4(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = 0x8u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003abc8c:;
    /* nop */
    r0 = camp_func_00211f8c(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = camp_func_0026ace0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (N == V) { r0 = 0x5u; }
    if (N != V) { goto L_003abc60; }
    goto L_003abc5c;
L_003abcb0:;
    /* nop */
    r0 = shop_func_002356d4(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = 0x9u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003abcc8:;
    r0 = (r4) + (0x20u);
    r0 = shop_func_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 5u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x5b4u));
    r0 = (0x0u) - (r0);
    r0 = camp_func_0029c6dc(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = 0x6u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003aca0c, 80)
extern "C" u32 func_003aca0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = camp_func_00249a44(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_00249a44(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r6 + 0x26u));
    r0 = func_0024c740(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r7 + 0x26u));
    r0 = func_0024c740(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_003aca58; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_003aca58:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003aca5c, 100)
extern "C" u32 battle_func_003aca5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = battle_func_002b087c(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = battle_func_002b087c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003acabc; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003acabc; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_003acabc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003acac0, 100)
extern "C" u32 camp_func_003acac0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd16((r6 + 0x14u));
    r0 = _cfg_rd16((r0 + 0x14u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003acb20; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003acb20; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_003acb20:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003acb24, 64)
extern "C" u32 camp_func_003acb24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x3u));
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003acb60; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_003acb60:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
