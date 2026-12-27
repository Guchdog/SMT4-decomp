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

extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_001c0944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001c0944"); // 0x001c0944
extern "C" u32 __h18_call_002aed40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aed40"); // 0x002aed40
extern "C" u32 __h18_call_002aece4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aece4"); // 0x002aece4
extern "C" u32 __h18_call_002aecd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aecd8"); // 0x002aecd8
extern "C" u32 __h18_call_00207334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_00207334"); // 0x00207334
extern "C" u32 __h18_call_00269758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269758"); // 0x00269758
extern "C" u32 __h18_call_0016e47c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e47c"); // 0x0016e47c
extern "C" u32 __h18_call_00170e20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00170e20"); // 0x00170e20
extern "C" u32 __h18_call_00170ecc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00170ecc"); // 0x00170ecc
extern "C" u32 __h18_call_00171058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171058"); // 0x00171058
extern "C" u32 __h18_call_00171198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171198"); // 0x00171198
extern "C" u32 __h18_call_001713ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001713ac"); // 0x001713ac
extern "C" u32 __h18_call_001714ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001714ec"); // 0x001714ec
extern "C" u32 __h18_call_001716f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001716f0"); // 0x001716f0
extern "C" u32 __h18_call_00171820(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171820"); // 0x00171820
extern "C" u32 __h18_call_00170e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00170e3c"); // 0x00170e3c
extern "C" u32 __h18_call_00170f24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00170f24"); // 0x00170f24
extern "C" u32 __h18_call_0017109c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017109c"); // 0x0017109c
extern "C" u32 __h18_call_00171214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171214"); // 0x00171214
extern "C" u32 __h18_call_001713f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001713f0"); // 0x001713f0
extern "C" u32 __h18_call_00171564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171564"); // 0x00171564
extern "C" u32 __h18_call_00171730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171730"); // 0x00171730
extern "C" u32 __h18_call_0017187c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017187c"); // 0x0017187c
extern "C" u32 __h18_call_00171978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171978"); // 0x00171978
extern "C" u32 __h18_call_001719fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001719fc"); // 0x001719fc
extern "C" u32 __h18_call_00171b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171b04"); // 0x00171b04
extern "C" u32 __h18_call_00171be0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171be0"); // 0x00171be0
extern "C" u32 __h18_call_00171d30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171d30"); // 0x00171d30
extern "C" u32 __h18_call_00171e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171e04"); // 0x00171e04
extern "C" u32 __h18_call_00171f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171f44"); // 0x00171f44
extern "C" u32 __h18_call_00172010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172010"); // 0x00172010
extern "C" u32 __h18_call_00171994(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171994"); // 0x00171994
extern "C" u32 __h18_call_00171a3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171a3c"); // 0x00171a3c
extern "C" u32 __h18_call_00171b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171b38"); // 0x00171b38
extern "C" u32 __h18_call_00171c34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171c34"); // 0x00171c34
extern "C" u32 __h18_call_00171d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171d60"); // 0x00171d60
extern "C" u32 __h18_call_00171e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171e54"); // 0x00171e54
extern "C" u32 __h18_call_00171f74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171f74"); // 0x00171f74
extern "C" u32 __h18_call_00172054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172054"); // 0x00172054
extern "C" u32 __h18_call_001719b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001719b8"); // 0x001719b8
extern "C" u32 __h18_call_00171b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171b44"); // 0x00171b44
extern "C" u32 __h18_call_00171c20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171c20"); // 0x00171c20
extern "C" u32 __h18_call_00171d70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171d70"); // 0x00171d70
extern "C" u32 __h18_call_00171e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171e44"); // 0x00171e44
extern "C" u32 __h18_call_00171f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171f84"); // 0x00171f84
extern "C" u32 __h18_call_00172050(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172050"); // 0x00172050
extern "C" u32 __h18_call_001719d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001719d4"); // 0x001719d4
extern "C" u32 __h18_call_00171a7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171a7c"); // 0x00171a7c
extern "C" u32 __h18_call_00171b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171b78"); // 0x00171b78
extern "C" u32 __h18_call_00171c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171c74"); // 0x00171c74
extern "C" u32 __h18_call_00171da0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171da0"); // 0x00171da0
extern "C" u32 __h18_call_00171e94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171e94"); // 0x00171e94
extern "C" u32 __h18_call_00171fb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171fb4"); // 0x00171fb4
extern "C" u32 __h18_call_00172094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172094"); // 0x00172094
extern "C" u32 __h18_call_0016dea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016dea0"); // 0x0016dea0
extern "C" u32 __h18_call_0016ceb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ceb4"); // 0x0016ceb4
extern "C" u32 __h18_call_0016c938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c938"); // 0x0016c938
extern "C" u32 __h18_call_00174a7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174a7c"); // 0x00174a7c
extern "C" u32 __h18_call_00177420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177420"); // 0x00177420
extern "C" u32 __h18_call_001774cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001774cc"); // 0x001774cc
extern "C" u32 __h18_call_00177658(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177658"); // 0x00177658
extern "C" u32 __h18_call_00177798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177798"); // 0x00177798
extern "C" u32 __h18_call_001779ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001779ac"); // 0x001779ac
extern "C" u32 __h18_call_00177aec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177aec"); // 0x00177aec
extern "C" u32 __h18_call_00177cf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177cf0"); // 0x00177cf0
extern "C" u32 __h18_call_00177e20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177e20"); // 0x00177e20
extern "C" u32 __h18_call_0017743c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017743c"); // 0x0017743c
extern "C" u32 __h18_call_00177524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177524"); // 0x00177524
extern "C" u32 __h18_call_0017769c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017769c"); // 0x0017769c
extern "C" u32 __h18_call_00177814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177814"); // 0x00177814
extern "C" u32 __h18_call_001779f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001779f0"); // 0x001779f0
extern "C" u32 __h18_call_00177b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177b64"); // 0x00177b64
extern "C" u32 __h18_call_00177d30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177d30"); // 0x00177d30
extern "C" u32 __h18_call_00177e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177e7c"); // 0x00177e7c
extern "C" u32 __h18_call_00177f78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177f78"); // 0x00177f78
extern "C" u32 __h18_call_00177ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177ffc"); // 0x00177ffc
extern "C" u32 __h18_call_00178104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178104"); // 0x00178104
extern "C" u32 __h18_call_001781e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001781e0"); // 0x001781e0
extern "C" u32 __h18_call_00178330(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178330"); // 0x00178330
extern "C" u32 __h18_call_00178404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178404"); // 0x00178404
extern "C" u32 __h18_call_00178544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178544"); // 0x00178544
extern "C" u32 __h18_call_00178610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178610"); // 0x00178610
extern "C" u32 __h18_call_00177f94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177f94"); // 0x00177f94
extern "C" u32 __h18_call_0017803c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017803c"); // 0x0017803c
extern "C" u32 __h18_call_00178138(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178138"); // 0x00178138
extern "C" u32 __h18_call_00178234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178234"); // 0x00178234
extern "C" u32 __h18_call_00178360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178360"); // 0x00178360
extern "C" u32 __h18_call_00178454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178454"); // 0x00178454
extern "C" u32 __h18_call_00178574(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178574"); // 0x00178574
extern "C" u32 __h18_call_00178654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178654"); // 0x00178654
extern "C" u32 __h18_call_00177fb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177fb8"); // 0x00177fb8
extern "C" u32 __h18_call_00178144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178144"); // 0x00178144
extern "C" u32 __h18_call_00178220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178220"); // 0x00178220
extern "C" u32 __h18_call_00178370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178370"); // 0x00178370
extern "C" u32 __h18_call_00178444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178444"); // 0x00178444
extern "C" u32 __h18_call_00178584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178584"); // 0x00178584
extern "C" u32 __h18_call_00178650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178650"); // 0x00178650
extern "C" u32 __h18_call_00177fd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177fd4"); // 0x00177fd4
extern "C" u32 __h18_call_0017807c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017807c"); // 0x0017807c
extern "C" u32 __h18_call_00178178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178178"); // 0x00178178
extern "C" u32 __h18_call_00178274(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178274"); // 0x00178274
extern "C" u32 __h18_call_001783a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001783a0"); // 0x001783a0
extern "C" u32 __h18_call_00178494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178494"); // 0x00178494
extern "C" u32 __h18_call_001785b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001785b4"); // 0x001785b4
extern "C" u32 __h18_call_00178694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178694"); // 0x00178694
extern "C" u32 __h18_call_001744a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001744a0"); // 0x001744a0
extern "C" u32 __h18_call_001734b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001734b4"); // 0x001734b4
extern "C" u32 __h18_call_00172f38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172f38"); // 0x00172f38
extern "C" u32 __h18_call_0017b07c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b07c"); // 0x0017b07c
extern "C" u32 __h18_call_0017da20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017da20"); // 0x0017da20
extern "C" u32 __h18_call_0017dacc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017dacc"); // 0x0017dacc
extern "C" u32 __h18_call_0017dc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017dc58"); // 0x0017dc58
extern "C" u32 __h18_call_0017dd98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017dd98"); // 0x0017dd98
extern "C" u32 __h18_call_0017dfac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017dfac"); // 0x0017dfac
extern "C" u32 __h18_call_0017e0ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e0ec"); // 0x0017e0ec
extern "C" u32 __h18_call_0017e2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e2f0"); // 0x0017e2f0
extern "C" u32 __h18_call_0017e420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e420"); // 0x0017e420
extern "C" u32 __h18_call_0017da3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017da3c"); // 0x0017da3c
extern "C" u32 __h18_call_0017db24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017db24"); // 0x0017db24
extern "C" u32 __h18_call_0017dc9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017dc9c"); // 0x0017dc9c
extern "C" u32 __h18_call_0017de14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017de14"); // 0x0017de14
extern "C" u32 __h18_call_0017dff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017dff0"); // 0x0017dff0
extern "C" u32 __h18_call_0017e164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e164"); // 0x0017e164
extern "C" u32 __h18_call_0017e330(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e330"); // 0x0017e330
extern "C" u32 __h18_call_0017e47c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e47c"); // 0x0017e47c
extern "C" u32 __h18_call_0017e578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e578"); // 0x0017e578
extern "C" u32 __h18_call_0017e5fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e5fc"); // 0x0017e5fc
extern "C" u32 __h18_call_0017e704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e704"); // 0x0017e704
extern "C" u32 __h18_call_0017e7e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e7e0"); // 0x0017e7e0
extern "C" u32 __h18_call_0017e930(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e930"); // 0x0017e930
extern "C" u32 __h18_call_0017ea04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ea04"); // 0x0017ea04
extern "C" u32 __h18_call_0017eb44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017eb44"); // 0x0017eb44
extern "C" u32 __h18_call_0017ec10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ec10"); // 0x0017ec10
extern "C" u32 __h18_call_0017e594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e594"); // 0x0017e594
extern "C" u32 __h18_call_0017e63c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e63c"); // 0x0017e63c
extern "C" u32 __h18_call_0017e738(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e738"); // 0x0017e738
extern "C" u32 __h18_call_0017e834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e834"); // 0x0017e834
extern "C" u32 __h18_call_0017e960(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e960"); // 0x0017e960
extern "C" u32 __h18_call_0017ea54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ea54"); // 0x0017ea54
extern "C" u32 __h18_call_0017eb74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017eb74"); // 0x0017eb74
extern "C" u32 __h18_call_0017ec54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ec54"); // 0x0017ec54
extern "C" u32 __h18_call_0017e5b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e5b8"); // 0x0017e5b8
extern "C" u32 __h18_call_0017e744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e744"); // 0x0017e744
extern "C" u32 __h18_call_0017e820(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e820"); // 0x0017e820
extern "C" u32 __h18_call_0017e970(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e970"); // 0x0017e970
extern "C" u32 __h18_call_0017ea44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ea44"); // 0x0017ea44
extern "C" u32 __h18_call_0017eb84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017eb84"); // 0x0017eb84
extern "C" u32 __h18_call_0017ec50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ec50"); // 0x0017ec50
extern "C" u32 __h18_call_0017e5d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e5d4"); // 0x0017e5d4
extern "C" u32 __h18_call_0017e67c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e67c"); // 0x0017e67c
extern "C" u32 __h18_call_0017e778(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e778"); // 0x0017e778
extern "C" u32 __h18_call_0017e874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e874"); // 0x0017e874
extern "C" u32 __h18_call_0017e9a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e9a0"); // 0x0017e9a0
extern "C" u32 __h18_call_0017ea94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ea94"); // 0x0017ea94
extern "C" u32 __h18_call_0017ebb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ebb4"); // 0x0017ebb4
extern "C" u32 __h18_call_0017ec94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ec94"); // 0x0017ec94
extern "C" u32 __h18_call_0017aaa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017aaa0"); // 0x0017aaa0
extern "C" u32 __h18_call_00179ab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179ab4"); // 0x00179ab4
extern "C" u32 __h18_call_00179538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179538"); // 0x00179538
extern "C" u32 __h18_call_002f5240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002f5240"); // 0x002f5240
extern "C" u32 __h18_call_0034355c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0034355c"); // 0x0034355c
extern "C" u32 __h18_call_0023d5ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023d5ac"); // 0x0023d5ac
extern "C" u32 __h18_call_003decdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003decdc"); // 0x003decdc
extern "C" u32 __h18_call_0023e180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023e180"); // 0x0023e180
extern "C" u32 __h18_call_0013e224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013e224"); // 0x0013e224
extern "C" u32 __h18_call_0013e558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013e558"); // 0x0013e558
extern "C" u32 __h18_call_0013e60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013e60c"); // 0x0013e60c
extern "C" u32 __h18_call_0013e5a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013e5a4"); // 0x0013e5a4
extern "C" u32 __h18_call_0013ed2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013ed2c"); // 0x0013ed2c
extern "C" u32 __h18_call_0013ecc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013ecc4"); // 0x0013ecc4
extern "C" u32 __h18_call_0013f9b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013f9b8"); // 0x0013f9b8
extern "C" u32 __h18_call_0023b73c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023b73c"); // 0x0023b73c
extern "C" u32 __h18_call_0025760c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0025760c"); // 0x0025760c
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_00292c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00292c7c"); // 0x00292c7c
extern "C" u32 __h18_call_002ba520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ba520"); // 0x002ba520
extern "C" u32 __h18_call_00156d40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156d40"); // 0x00156d40
extern "C" u32 __h18_call_002a247c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a247c"); // 0x002a247c
extern "C" u32 __h18_call_002c3568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c3568"); // 0x002c3568
extern "C" u32 __h18_call_00156e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156e7c"); // 0x00156e7c
extern "C" u32 __h18_call_00156c88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156c88"); // 0x00156c88
extern "C" u32 __h18_call_00156cb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156cb4"); // 0x00156cb4
extern "C" u32 __h18_call_00156bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156bf8"); // 0x00156bf8
extern "C" u32 __h18_call_002c00e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c00e8"); // 0x002c00e8
extern "C" u32 __h18_call_002b9cf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9cf8"); // 0x002b9cf8
extern "C" u32 __h18_call_00238308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238308"); // 0x00238308
extern "C" u32 __h18_call_003e0fec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0fec"); // 0x003e0fec
extern "C" u32 __h18_call_0035e9fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e9fc"); // 0x0035e9fc
extern "C" u32 __h18_call_0035e7b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e7b8"); // 0x0035e7b8
extern "C" u32 __h18_call_00237bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237bb8"); // 0x00237bb8
extern "C" u32 __h18_call_00237b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237b34"); // 0x00237b34
extern "C" u32 __h18_call_0035d9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035d9f8"); // 0x0035d9f8
extern "C" u32 __h18_call_003f7394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f7394"); // 0x003f7394
extern "C" u32 __h18_call_003f7364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f7364"); // 0x003f7364
extern "C" u32 __h18_call_00140288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00140288"); // 0x00140288
extern "C" u32 __h18_call_001414b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001414b8"); // 0x001414b8
extern "C" u32 __h18_call_00141468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141468"); // 0x00141468
extern "C" u32 __h18_call_00141478(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141478"); // 0x00141478
extern "C" u32 __h18_call_002af648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af648"); // 0x002af648
extern "C" u32 __h18_call_0014d448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d448"); // 0x0014d448
extern "C" u32 __h18_call_002ac72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_002ac72c"); // 0x002ac72c
extern "C" u32 __h18_call_00262a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262a44"); // 0x00262a44
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_0029e080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e080"); // 0x0029e080
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_00262a04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00262a04"); // 0x00262a04
extern "C" u32 __h18_call_001a74c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a74c0"); // 0x001a74c0
extern "C" u32 __h18_call_001af56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001af56c"); // 0x001af56c
extern "C" u32 __h18_call_001a7700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a7700"); // 0x001a7700
extern "C" u32 __h18_call_002575a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002575a8"); // 0x002575a8
extern "C" u32 __h18_call_00343a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343a48"); // 0x00343a48
extern "C" u32 __h18_call_0028cbd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028cbd0"); // 0x0028cbd0
extern "C" u32 __h18_call_002b7aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7aa8"); // 0x002b7aa8
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_00257554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00257554"); // 0x00257554
extern "C" u32 __h18_call_002b0204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0204"); // 0x002b0204
extern "C" u32 __h18_call_003b67c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003b67c4"); // 0x003b67c4
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_003105b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003105b4"); // 0x003105b4
extern "C" u32 __h18_call_001c07ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c07ec"); // 0x001c07ec
extern "C" u32 __h18_call_002be548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be548"); // 0x002be548
extern "C" u32 __h18_call_001f1fc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001f1fc8"); // 0x001f1fc8
extern "C" u32 __h18_call_001977ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001977ac"); // 0x001977ac
extern "C" u32 __h18_call_001f2f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001f2f40"); // 0x001f2f40
extern "C" u32 __h18_call_00197054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00197054"); // 0x00197054


extern "C" u32 __h18_call_00234304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00234304"); // 0x00234304
extern "C" u32 __h18_call_002344c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002344c4"); // 0x002344c4
extern "C" u32 __h18_call_002345f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002345f0"); // 0x002345f0
extern "C" u32 __h18_call_002345fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002345fc"); // 0x002345fc
extern "C" u32 __h18_call_0023466c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023466c"); // 0x0023466c
extern "C" u32 __h18_call_00262ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_00262ac0"); // 0x00262ac0
extern "C" u32 __h18_call_002a1578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a1578"); // 0x002a1578
extern "C" u32 __h18_call_002a308c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a308c"); // 0x002a308c
extern "C" u32 __h18_call_002a3098(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a3098"); // 0x002a3098
extern "C" u32 __h18_call_002b4d64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b4d64"); // 0x002b4d64
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c6c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c6c00"); // 0x002c6c00
extern "C" u32 __h18_call_00352974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00352974"); // 0x00352974
extern "C" u32 __h18_call_0038c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("aocIcon_func_0038c0fc"); // 0x0038c0fc
extern "C" u32 __h18_call_003df544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003df544"); // 0x003df544
extern "C" u32 __h18_call_003df868(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003df868"); // 0x003df868
extern "C" u32 __h18_call_003df874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003df874"); // 0x003df874
extern "C" u32 __h18_call_003dfa00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003dfa00"); // 0x003dfa00
extern "C" u32 __h18_call_003dfa7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003dfa7c"); // 0x003dfa7c


extern "C" u32 __h18_call_0022f9c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022f9c8"); // 0x0022f9c8
extern "C" u32 __h18_call_0022fbc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022fbc0"); // 0x0022fbc0
extern "C" u32 __h18_call_0022fc8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fc8c"); // 0x0022fc8c
extern "C" u32 __h18_call_0022fc98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fc98"); // 0x0022fc98
extern "C" u32 __h18_call_0022fcc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fcc8"); // 0x0022fcc8
extern "C" u32 __h18_call_0022fcf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fcf8"); // 0x0022fcf8
extern "C" u32 __h18_call_0022fd54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fd54"); // 0x0022fd54
extern "C" u32 __h18_call_0023046c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0023046c"); // 0x0023046c
extern "C" u32 __h18_call_002305c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002305c8"); // 0x002305c8
extern "C" u32 __h18_call_00230680(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230680"); // 0x00230680
extern "C" u32 __h18_call_002306ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002306ec"); // 0x002306ec
extern "C" u32 __h18_call_00230a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00230a90"); // 0x00230a90
extern "C" u32 __h18_call_00230aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00230aa8"); // 0x00230aa8
extern "C" u32 __h18_call_002329dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002329dc"); // 0x002329dc
extern "C" u32 __h18_call_00232a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00232a48"); // 0x00232a48
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_002338c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338c4"); // 0x002338c4
extern "C" u32 __h18_call_0023e55c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023e55c"); // 0x0023e55c
extern "C" u32 __h18_call_00241e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00241e74"); // 0x00241e74
extern "C" u32 __h18_call_00256750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00256750"); // 0x00256750
extern "C" u32 __h18_call_0025b988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025b988"); // 0x0025b988
extern "C" u32 __h18_call_0026a86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a86c"); // 0x0026a86c
extern "C" u32 __h18_call_0026a904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a904"); // 0x0026a904
extern "C" u32 __h18_call_00276550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276550"); // 0x00276550
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_0029957c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029957c"); // 0x0029957c
extern "C" u32 __h18_call_00299974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00299974"); // 0x00299974
extern "C" u32 __h18_call_0029a020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a020"); // 0x0029a020
extern "C" u32 __h18_call_0029a25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029a25c"); // 0x0029a25c
extern "C" u32 __h18_call_0029a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2b0"); // 0x0029a2b0
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ec14"); // 0x0029ec14
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a37a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a37a4"); // 0x002a37a4
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae64c"); // 0x002ae64c
extern "C" u32 __h18_call_002b03b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b03b0"); // 0x002b03b0
extern "C" u32 __h18_call_002b43b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b43b0"); // 0x002b43b0
extern "C" u32 __h18_call_002b4454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4454"); // 0x002b4454
extern "C" u32 __h18_call_002b4fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4fb0"); // 0x002b4fb0
extern "C" u32 __h18_call_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b71f8"); // 0x002b71f8
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0c04"); // 0x002c0c04
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_00343e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343e10"); // 0x00343e10
extern "C" u32 __h18_call_003a04a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a04a0"); // 0x003a04a0
extern "C" u32 __h18_call_003a6640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a6640"); // 0x003a6640
extern "C" u32 __h18_call_003a6694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a6694"); // 0x003a6694


extern "C" u32 __h18_call_002a5078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a5078"); // 0x002a5078
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8


extern "C" u32 __h18_call_00138330(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138330"); // 0x00138330
extern "C" u32 __h18_call_001384b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001384b8"); // 0x001384b8
extern "C" u32 __h18_call_00138b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138b38"); // 0x00138b38
extern "C" u32 __h18_call_00138c30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138c30"); // 0x00138c30
extern "C" u32 __h18_call_0014ec68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdModel_func_0014ec68"); // 0x0014ec68
extern "C" u32 __h18_call_002a9498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a9498"); // 0x002a9498
extern "C" u32 __h18_call_002b2814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdList_func_002b2814"); // 0x002b2814
extern "C" u32 __h18_call_002b288c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b288c"); // 0x002b288c
extern "C" u32 __h18_call_002b2928(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMdlManager_func_002b2928"); // 0x002b2928
extern "C" u32 __h18_call_002b2b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdModel_func_002b2b78"); // 0x002b2b78
extern "C" u32 __h18_call_002b2ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2ccc"); // 0x002b2ccc
extern "C" u32 __h18_call_002b2cec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2cec"); // 0x002b2cec
extern "C" u32 __h18_call_002b2d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2d48"); // 0x002b2d48


extern "C" u32 __h18_call_002c31e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31e8"); // 0x002c31e8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_00198e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00198e7c"); // 0x00198e7c
extern "C" u32 __h18_call_0019de0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0019de0c"); // 0x0019de0c
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001ad1d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ad1d8"); // 0x001ad1d8
extern "C" u32 __h18_call_001dd86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dd86c"); // 0x001dd86c
extern "C" u32 __h18_call_001dd938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dd938"); // 0x001dd938
extern "C" u32 __h18_call_001ee114(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ee114"); // 0x001ee114
extern "C" u32 __h18_call_001ee1d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ee1d0"); // 0x001ee1d0
extern "C" u32 __h18_call_001ee2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ee2f0"); // 0x001ee2f0
extern "C" u32 __h18_call_00202f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00202f58"); // 0x00202f58
extern "C" u32 __h18_call_00203078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00203078"); // 0x00203078
extern "C" u32 __h18_call_00203198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00203198"); // 0x00203198
extern "C" u32 __h18_call_00223fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00223fa0"); // 0x00223fa0
extern "C" u32 __h18_call_0023cd5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023cd5c"); // 0x0023cd5c
extern "C" u32 __h18_call_0023ce64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023ce64"); // 0x0023ce64
extern "C" u32 __h18_call_0023f440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023f440"); // 0x0023f440
extern "C" u32 __h18_call_0023f518(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023f518"); // 0x0023f518
extern "C" u32 __h18_call_00241e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00241e74"); // 0x00241e74
extern "C" u32 __h18_call_0024d7d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024d7d0"); // 0x0024d7d0
extern "C" u32 __h18_call_00254c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00254c6c"); // 0x00254c6c
extern "C" u32 __h18_call_0025b988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025b988"); // 0x0025b988
extern "C" u32 __h18_call_0026e910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026e910"); // 0x0026e910
extern "C" u32 __h18_call_0026e9c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0026e9c4"); // 0x0026e9c4
extern "C" u32 __h18_call_0027375c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027375c"); // 0x0027375c
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00286834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00286834"); // 0x00286834
extern "C" u32 __h18_call_00289654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289654"); // 0x00289654
extern "C" u32 __h18_call_00289770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289770"); // 0x00289770
extern "C" u32 __h18_call_002897dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002897dc"); // 0x002897dc
extern "C" u32 __h18_call_002897fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002897fc"); // 0x002897fc
extern "C" u32 __h18_call_00289810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289810"); // 0x00289810
extern "C" u32 __h18_call_00289870(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289870"); // 0x00289870
extern "C" u32 __h18_call_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924"); // 0x00289924
extern "C" u32 __h18_call_00289984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289984"); // 0x00289984
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_00289a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a18"); // 0x00289a18
extern "C" u32 __h18_call_00289a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a28"); // 0x00289a28
extern "C" u32 __h18_call_00289a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a38"); // 0x00289a38
extern "C" u32 __h18_call_00289a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a48"); // 0x00289a48
extern "C" u32 __h18_call_00289a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a58"); // 0x00289a58
extern "C" u32 __h18_call_00289ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ac0"); // 0x00289ac0
extern "C" u32 __h18_call_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ae8"); // 0x00289ae8
extern "C" u32 __h18_call_00289b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CommonBg_func_00289b4c"); // 0x00289b4c
extern "C" u32 __h18_call_00289f00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289f00"); // 0x00289f00
extern "C" u32 __h18_call_00289fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_00289fc0"); // 0x00289fc0
extern "C" u32 __h18_call_00289fdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289fdc"); // 0x00289fdc
extern "C" u32 __h18_call_0028a04c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a04c"); // 0x0028a04c
extern "C" u32 __h18_call_0028a0bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a0bc"); // 0x0028a0bc
extern "C" u32 __h18_call_0028a338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a338"); // 0x0028a338
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_0028df0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028df0c"); // 0x0028df0c
extern "C" u32 __h18_call_0028f914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028f914"); // 0x0028f914
extern "C" u32 __h18_call_0029066c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029066c"); // 0x0029066c
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_002912ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002912ac"); // 0x002912ac
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8"); // 0x00291be8
extern "C" u32 __h18_call_00292ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292ae8"); // 0x00292ae8
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004"); // 0x00297004
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_002994b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002994b4"); // 0x002994b4
extern "C" u32 __h18_call_0029a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2b0"); // 0x0029a2b0
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ebf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029ebf8"); // 0x0029ebf8
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002aec80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aec80"); // 0x002aec80
extern "C" u32 __h18_call_002b03b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b03b0"); // 0x002b03b0
extern "C" u32 __h18_call_002b2ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2ccc"); // 0x002b2ccc
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1ca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c1ca0"); // 0x002c1ca0
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c1de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c1de4"); // 0x002c1de4
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002cba20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cba20"); // 0x002cba20
extern "C" u32 __h18_call_002ccb78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ccb78"); // 0x002ccb78
extern "C" u32 __h18_call_002e1fb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e1fb4"); // 0x002e1fb4
extern "C" u32 __h18_call_002f5988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f5988"); // 0x002f5988
extern "C" u32 __h18_call_0031bfcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031bfcc"); // 0x0031bfcc
extern "C" u32 __h18_call_0031ecb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031ecb0"); // 0x0031ecb0
extern "C" u32 __h18_call_00328578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00328578"); // 0x00328578
extern "C" u32 __h18_call_00335484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00335484"); // 0x00335484
extern "C" u32 __h18_call_00335600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00335600"); // 0x00335600
extern "C" u32 __h18_call_003897ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003897ac"); // 0x003897ac
extern "C" u32 __h18_call_003add54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003add54"); // 0x003add54


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_00254c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00254c6c"); // 0x00254c6c
extern "C" u32 __h18_call_002637b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002637b4"); // 0x002637b4
extern "C" u32 __h18_call_0026394c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_IsActive"); // 0x0026394c
extern "C" u32 __h18_call_00263e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263e48"); // 0x00263e48
extern "C" u32 __h18_call_002872a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002872a4"); // 0x002872a4
extern "C" u32 __h18_call_00287990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287990"); // 0x00287990
extern "C" u32 __h18_call_0029a2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2d0"); // 0x0029a2d0
extern "C" u32 __h18_call_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bdb4"); // 0x0029bdb4
extern "C" u32 __h18_call_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c56c"); // 0x0029c56c
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a06dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a06dc"); // 0x002a06dc
extern "C" u32 __h18_call_002a0790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0790"); // 0x002a0790
extern "C" u32 __h18_call_002a0c54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a0c54"); // 0x002a0c54
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54
extern "C" u32 __h18_call_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7604"); // 0x002a7604
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002ae18c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ae18c"); // 0x002ae18c
extern "C" u32 __h18_call_002b2d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2d48"); // 0x002b2d48
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c1774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1774"); // 0x002c1774
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1ffc"); // 0x002c1ffc
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002f5070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f5070"); // 0x002f5070


extern "C" u32 __h18_call_00150b50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00150b50"); // 0x00150b50
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700


extern "C" u32 __h18_call_0015c434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c434"); // 0x0015c434
extern "C" u32 __h18_call_002a21b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a21b8"); // 0x002a21b8
extern "C" u32 __h18_call_002bd448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd448"); // 0x002bd448
extern "C" u32 __h18_call_002c31bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31bc"); // 0x002c31bc


extern "C" u32 __h18_call_00288380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00288380"); // 0x00288380
extern "C" u32 __h18_call_002b5b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b44"); // 0x002b5b44
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_00141968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141968"); // 0x00141968
extern "C" u32 __h18_call_00141984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141984"); // 0x00141984
extern "C" u32 __h18_call_0014be3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014be3c"); // 0x0014be3c
extern "C" u32 __h18_call_0014be88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014be88"); // 0x0014be88
extern "C" u32 __h18_call_0014bfb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014bfb0"); // 0x0014bfb0
extern "C" u32 __h18_call_0014bfdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014bfdc"); // 0x0014bfdc
extern "C" u32 __h18_call_0014f7ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f7ec"); // 0x0014f7ec
extern "C" u32 __h18_call_0014f8b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f8b8"); // 0x0014f8b8
extern "C" u32 __h18_call_0014f8c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f8c8"); // 0x0014f8c8
extern "C" u32 __h18_call_0014fc3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014fc3c"); // 0x0014fc3c
extern "C" u32 __h18_call_002acb8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002acb8c"); // 0x002acb8c
extern "C" u32 __h18_call_002bf75c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf75c"); // 0x002bf75c


extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8


extern "C" u32 __h18_call_0023a478(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a478"); // 0x0023a478
extern "C" u32 __h18_call_0023a4e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a4e4"); // 0x0023a4e4
extern "C" u32 __h18_call_0023a50c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a50c"); // 0x0023a50c
extern "C" u32 __h18_call_0023a54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a54c"); // 0x0023a54c
extern "C" u32 __h18_call_0023a620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a620"); // 0x0023a620


extern "C" u32 __h18_call_00132b10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132b10"); // 0x00132b10
extern "C" u32 __h18_call_00132be0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132be0"); // 0x00132be0
extern "C" u32 __h18_call_0014154c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014154c"); // 0x0014154c
extern "C" u32 __h18_call_0014178c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014178c"); // 0x0014178c
extern "C" u32 __h18_call_001417b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001417b8"); // 0x001417b8
extern "C" u32 __h18_call_00141940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141940"); // 0x00141940
extern "C" u32 __h18_call_0014ce9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014ce9c"); // 0x0014ce9c
extern "C" u32 __h18_call_0014d290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d290"); // 0x0014d290
extern "C" u32 __h18_call_0014d390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d390"); // 0x0014d390
extern "C" u32 __h18_call_0014d404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d404"); // 0x0014d404
extern "C" u32 __h18_call_00152218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00152218"); // 0x00152218
extern "C" u32 __h18_call_00152298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152298"); // 0x00152298
extern "C" u32 __h18_call_00155ef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155ef4"); // 0x00155ef4
extern "C" u32 __h18_call_00159f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00159f40"); // 0x00159f40
extern "C" u32 __h18_call_0015a420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a420"); // 0x0015a420
extern "C" u32 __h18_call_0015a48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a48c"); // 0x0015a48c
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_002215a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002215a0"); // 0x002215a0
extern "C" u32 __h18_call_002273ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002273ac"); // 0x002273ac
extern "C" u32 __h18_call_002273e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002273e0"); // 0x002273e0
extern "C" u32 __h18_call_002283b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002283b4"); // 0x002283b4
extern "C" u32 __h18_call_00228b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00228b30"); // 0x00228b30
extern "C" u32 __h18_call_00236420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236420"); // 0x00236420
extern "C" u32 __h18_call_00236454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236454"); // 0x00236454
extern "C" u32 __h18_call_002364b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002364b0"); // 0x002364b0
extern "C" u32 __h18_call_00237f10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237f10"); // 0x00237f10
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44
extern "C" u32 __h18_call_0023db14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023db14"); // 0x0023db14
extern "C" u32 __h18_call_0023f640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023f640"); // 0x0023f640
extern "C" u32 __h18_call_0023f65c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023f65c"); // 0x0023f65c
extern "C" u32 __h18_call_0023f8f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023f8f8"); // 0x0023f8f8
extern "C" u32 __h18_call_0023fc3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023fc3c"); // 0x0023fc3c
extern "C" u32 __h18_call_0023fd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023fd38"); // 0x0023fd38
extern "C" u32 __h18_call_00240158(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00240158"); // 0x00240158
extern "C" u32 __h18_call_00240578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00240578"); // 0x00240578
extern "C" u32 __h18_call_00240618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00240618"); // 0x00240618
extern "C" u32 __h18_call_002407a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002407a8"); // 0x002407a8
extern "C" u32 __h18_call_002409dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002409dc"); // 0x002409dc
extern "C" u32 __h18_call_00240ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00240ac0"); // 0x00240ac0
extern "C" u32 __h18_call_0024abd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024abd0"); // 0x0024abd0
extern "C" u32 __h18_call_00254a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00254a64"); // 0x00254a64
extern "C" u32 __h18_call_00257bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257bf0"); // 0x00257bf0
extern "C" u32 __h18_call_00259a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259a38"); // 0x00259a38
extern "C" u32 __h18_call_0025b920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b920"); // 0x0025b920
extern "C" u32 __h18_call_0026ad50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ad50"); // 0x0026ad50
extern "C" u32 __h18_call_0026d810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d810"); // 0x0026d810
extern "C" u32 __h18_call_0026f174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f174"); // 0x0026f174
extern "C" u32 __h18_call_0026f3f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026f3f8"); // 0x0026f3f8
extern "C" u32 __h18_call_0026f460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026f460"); // 0x0026f460
extern "C" u32 __h18_call_0026f474(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f474"); // 0x0026f474
extern "C" u32 __h18_call_0026fa70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026fa70"); // 0x0026fa70
extern "C" u32 __h18_call_00270298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270298"); // 0x00270298
extern "C" u32 __h18_call_0027dbfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbfc"); // 0x0027dbfc
extern "C" u32 __h18_call_0027e5fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e5fc"); // 0x0027e5fc
extern "C" u32 __h18_call_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628"); // 0x0027e628
extern "C" u32 __h18_call_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e668"); // 0x0027e668
extern "C" u32 __h18_call_0027e92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e92c"); // 0x0027e92c
extern "C" u32 __h18_call_00282e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00282e54"); // 0x00282e54
extern "C" u32 __h18_call_00287a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287a68"); // 0x00287a68
extern "C" u32 __h18_call_00288380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00288380"); // 0x00288380
extern "C" u32 __h18_call_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924"); // 0x00289924
extern "C" u32 __h18_call_0028a5d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a5d0"); // 0x0028a5d0
extern "C" u32 __h18_call_0028ab8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_Calc"); // 0x0028ab8c
extern "C" u32 __h18_call_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028fde4"); // 0x0028fde4
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_00291140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291140"); // 0x00291140
extern "C" u32 __h18_call_00291154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291154"); // 0x00291154
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002954b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954b8"); // 0x002954b8
extern "C" u32 __h18_call_002954cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954cc"); // 0x002954cc
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_0029bf90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029bf90"); // 0x0029bf90
extern "C" u32 __h18_call_0029ea14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea14"); // 0x0029ea14
extern "C" u32 __h18_call_0029ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ec6c"); // 0x0029ec6c
extern "C" u32 __h18_call_0029f088(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f088"); // 0x0029f088
extern "C" u32 __h18_call_002a2db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2db4"); // 0x002a2db4
extern "C" u32 __h18_call_002a2ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a2ddc"); // 0x002a2ddc
extern "C" u32 __h18_call_002a4db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a4db0"); // 0x002a4db0
extern "C" u32 __h18_call_002a6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d94"); // 0x002a6d94
extern "C" u32 __h18_call_002a7c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7c04"); // 0x002a7c04
extern "C" u32 __h18_call_002a7d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7d80"); // 0x002a7d80
extern "C" u32 __h18_call_002a7e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7e08"); // 0x002a7e08
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a1c"); // 0x002a8a1c
extern "C" u32 __h18_call_002aac10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aac10"); // 0x002aac10
extern "C" u32 __h18_call_002ac614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac614"); // 0x002ac614
extern "C" u32 __h18_call_002ac6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac6d0"); // 0x002ac6d0
extern "C" u32 __h18_call_002aca0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aca0c"); // 0x002aca0c
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae650"); // 0x002ae650
extern "C" u32 __h18_call_002ae818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae818"); // 0x002ae818
extern "C" u32 __h18_call_002aec80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aec80"); // 0x002aec80
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b492c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b492c"); // 0x002b492c
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e78"); // 0x002b6e78
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bb988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb988"); // 0x002bb988
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002bd348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd348"); // 0x002bd348
extern "C" u32 __h18_call_002bd4a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd4a4"); // 0x002bd4a4
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002bf85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf85c"); // 0x002bf85c
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c2ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2ba4"); // 0x002c2ba4
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0
extern "C" u32 __h18_call_002c2be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2be8"); // 0x002c2be8
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3b44"); // 0x002c3b44
extern "C" u32 __h18_call_002c3b88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b88"); // 0x002c3b88
extern "C" u32 __h18_call_002c3b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b98"); // 0x002c3b98
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_0031124c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0031124c"); // 0x0031124c
extern "C" u32 __h18_call_00334374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00334374"); // 0x00334374
extern "C" u32 __h18_call_0033445c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033445c"); // 0x0033445c
extern "C" u32 __h18_call_00334a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00334a6c"); // 0x00334a6c
extern "C" u32 __h18_call_003400a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003400a4"); // 0x003400a4
extern "C" u32 __h18_call_00348dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00348dd4"); // 0x00348dd4
extern "C" u32 __h18_call_0036a314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036a314"); // 0x0036a314
extern "C" u32 __h18_call_0038b2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038b2d0"); // 0x0038b2d0
extern "C" u32 __h18_call_0038bf40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038bf40"); // 0x0038bf40
extern "C" u32 __h18_call_0038c094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038c094"); // 0x0038c094
extern "C" u32 __h18_call_0038c3d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038c3d4"); // 0x0038c3d4
extern "C" u32 __h18_call_0038d3a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038d3a4"); // 0x0038d3a4
extern "C" u32 __h18_call_0038d534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038d534"); // 0x0038d534
extern "C" u32 __h18_call_0038d718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038d718"); // 0x0038d718
extern "C" u32 __h18_call_0038e41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038e41c"); // 0x0038e41c
extern "C" u32 __h18_call_003bcb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bcb94"); // 0x003bcb94
extern "C" u32 __h18_call_003be874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003be874"); // 0x003be874
extern "C" u32 __h18_call_003bf798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bf798"); // 0x003bf798
extern "C" u32 __h18_call_003e9ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e9ad8"); // 0x003e9ad8
extern "C" u32 __h18_call_003e9ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e9ba8"); // 0x003e9ba8
extern "C" u32 __h18_call_003e9e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e9e34"); // 0x003e9e34
extern "C" u32 __h18_call_003e9ff8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e9ff8"); // 0x003e9ff8
extern "C" u32 __h18_call_003ea084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ea084"); // 0x003ea084
extern "C" u32 __h18_call_003ea174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ea174"); // 0x003ea174
extern "C" u32 __h18_call_003f73b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f73b8"); // 0x003f73b8



extern "C" u32 __h18_call_0014c168(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014c168"); // 0x0014c168
extern "C" u32 __h18_call_0014c2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014c2d0"); // 0x0014c2d0
extern "C" u32 __h18_call_0014d2e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d2e4"); // 0x0014d2e4
extern "C" u32 __h18_call_0014d314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d314"); // 0x0014d314
extern "C" u32 __h18_call_0014d960(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d960"); // 0x0014d960
extern "C" u32 __h18_call_0014d9ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d9ec"); // 0x0014d9ec
extern "C" u32 __h18_call_00152298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152298"); // 0x00152298
extern "C" u32 __h18_call_001522dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001522dc"); // 0x001522dc
extern "C" u32 __h18_call_0015b5b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015b5b8"); // 0x0015b5b8
extern "C" u32 __h18_call_0015b79c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015b79c"); // 0x0015b79c
extern "C" u32 __h18_call_0015b8f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015b8f8"); // 0x0015b8f8
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001ab8d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001ab8d8"); // 0x001ab8d8
extern "C" u32 __h18_call_001ab8ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ab8ec"); // 0x001ab8ec
extern "C" u32 __h18_call_001ad3bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001ad3bc"); // 0x001ad3bc
extern "C" u32 __h18_call_001d29c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUnit_CheckPartyActive"); // 0x001d29c8
extern "C" u32 __h18_call_00201458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00201458"); // 0x00201458
extern "C" u32 __h18_call_0020146c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020146c"); // 0x0020146c
extern "C" u32 __h18_call_00224bf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00224bf4"); // 0x00224bf4
extern "C" u32 __h18_call_0022a60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022a60c"); // 0x0022a60c
extern "C" u32 __h18_call_0022e8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022e8d4"); // 0x0022e8d4
extern "C" u32 __h18_call_0022e9ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022e9ac"); // 0x0022e9ac
extern "C" u32 __h18_call_0022ebcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022ebcc"); // 0x0022ebcc
extern "C" u32 __h18_call_0022fe4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fe4c"); // 0x0022fe4c
extern "C" u32 __h18_call_002303c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002303c8"); // 0x002303c8
extern "C" u32 __h18_call_0023046c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0023046c"); // 0x0023046c
extern "C" u32 __h18_call_002313d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002313d4"); // 0x002313d4
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_0023abd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023abd4"); // 0x0023abd4
extern "C" u32 __h18_call_0023adc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023adc4"); // 0x0023adc4
extern "C" u32 __h18_call_0023af8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023af8c"); // 0x0023af8c
extern "C" u32 __h18_call_00240ea4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240ea4"); // 0x00240ea4
extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_00249b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00249b54"); // 0x00249b54
extern "C" u32 __h18_call_00249bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249bac"); // 0x00249bac
extern "C" u32 __h18_call_002508c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002508c0"); // 0x002508c0
extern "C" u32 __h18_call_0025779c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025779c"); // 0x0025779c
extern "C" u32 __h18_call_00262498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00262498"); // 0x00262498
extern "C" u32 __h18_call_00262648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00262648"); // 0x00262648
extern "C" u32 __h18_call_00262664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262664"); // 0x00262664
extern "C" u32 __h18_call_00263194(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263194"); // 0x00263194
extern "C" u32 __h18_call_00269e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00269e54"); // 0x00269e54
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dd20"); // 0x0027dd20
extern "C" u32 __h18_call_0027e9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e9e4"); // 0x0027e9e4
extern "C" u32 __h18_call_0027ea24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ea24"); // 0x0027ea24
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00282e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282e6c"); // 0x00282e6c
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_0029111c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029111c"); // 0x0029111c
extern "C" u32 __h18_call_00291140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291140"); // 0x00291140
extern "C" u32 __h18_call_00291154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291154"); // 0x00291154
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_00295e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e74"); // 0x00295e74
extern "C" u32 __h18_call_00295fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295fac"); // 0x00295fac
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128"); // 0x00297128
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_00299000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299000"); // 0x00299000
extern "C" u32 __h18_call_00299558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299558"); // 0x00299558
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8c0"); // 0x0029d8c0
extern "C" u32 __h18_call_0029e3bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3bc"); // 0x0029e3bc
extern "C" u32 __h18_call_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ebdc"); // 0x0029ebdc
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002ac864(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac864"); // 0x002ac864
extern "C" u32 __h18_call_002ac880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac880"); // 0x002ac880
extern "C" u32 __h18_call_002ac8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac8e4"); // 0x002ac8e4
extern "C" u32 __h18_call_002aca0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aca0c"); // 0x002aca0c
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae464"); // 0x002ae464
extern "C" u32 __h18_call_002af604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af604"); // 0x002af604
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e44"); // 0x002b6e44
extern "C" u32 __h18_call_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b71f8"); // 0x002b71f8
extern "C" u32 __h18_call_002b8ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ce4"); // 0x002b8ce4
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bb0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb0b4"); // 0x002bb0b4
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bef88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bef88"); // 0x002bef88
extern "C" u32 __h18_call_002befdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002befdc"); // 0x002befdc
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_0032b4ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0032b4ac"); // 0x0032b4ac
extern "C" u32 __h18_call_00336dcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00336dcc"); // 0x00336dcc
extern "C" u32 __h18_call_003a39c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a39c0"); // 0x003a39c0
extern "C" u32 __h18_call_003a39f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a39f0"); // 0x003a39f0
extern "C" u32 __h18_call_003be9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003be9f8"); // 0x003be9f8
extern "C" u32 __h18_call_003e7214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e7214"); // 0x003e7214


// Batch 40 A: 100 fully decoded ARM functions with explicit returns, encoded byte-for-byte.

// DECOMP_FUNC(0x002889f8, 180)
extern "C" u32 __h18_lift_002889f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002889f8");
extern "C" u32 __h18_lift_002889f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    r12 = r2;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    sp = (sp) - (0xcu);
    r2 = 0x0u;
    if (!C) { switch (r0) { case 0u: goto L_00288a8c; case 1u: goto L_00288a48; case 2u: goto L_00288a80; case 3u: goto L_00288a88; case 4u: goto L_00288a50; case 5u: goto L_00288a58; case 6u: goto L_00288a60; case 7u: goto L_00288a8c; case 8u: goto L_00288a68; case 9u: goto L_00288a70; case 10u: goto L_00288a78; default: break; } }
    goto L_00288a8c;
L_00288a48:;
    r2 = 0x5u;
    goto L_00288a8c;
L_00288a50:;
    r2 = 0x8u;
    goto L_00288a8c;
L_00288a58:;
    r2 = 0x2u;
    goto L_00288a8c;
L_00288a60:;
    r2 = 0x1u;
    goto L_00288a8c;
L_00288a68:;
    r2 = 0x3u;
    goto L_00288a8c;
L_00288a70:;
    r2 = 0x4u;
    goto L_00288a8c;
L_00288a78:;
    r2 = 0x13u;
    goto L_00288a8c;
L_00288a80:;
    r2 = 0x6u;
    goto L_00288a8c;
L_00288a88:;
    r2 = 0x22u;
L_00288a8c:;
    _cfg_wr32((sp + 0x4u), r3);
    r3 = r1;
    r1 = 0x13u;
    r0 = 0x2u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00289870, 180)
extern "C" u32 __h18_lift_00289870(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289870");
extern "C" u32 __h18_lift_00289870(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0xbu;
    _cfg_wr8((r4 + 0x8u), r1);
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32(r4, r5);
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002898a0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_002898a0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002898b4; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
L_002898b4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002898c8; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_002898c8:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0028d974(r0, r1, r2, r3); }
    r0 = 0xcu;
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002898fc; }
    r1 = 0x5u;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
L_002898fc:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00289920; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x5u;
    r0 = 0x1u;
    return __h18_call_002a0678(r0, r1, r2, r3);
L_00289920:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00210364, 184)
extern "C" u32 __h18_lift_00210364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00210364");
extern "C" u32 __h18_lift_00210364(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r2 = r1;
    r6 = r3;
    r1 = _cfg_rd32((r0 + 0x18u));
    sp = (sp) - (0x8u);
    r3 = 0x0u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r3 = r6;
    r2 = r5;
    r1 = (sp) + (0x4u);
    r12 = _cfg_rd32((r0 + 0x34u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r1 = (r5) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r5;
    if (!N) { goto L_00210404; }
    r0 = __h18_call_00254a64(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002103f8; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
L_002103f8:;
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00210404:;
    r0 = 0x0u;
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00227df4, 184)
extern "C" u32 __h18_lift_00227df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227df4");
extern "C" u32 __h18_lift_00227df4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r2;
    r10 = r1;
    r9 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32(r0);
    r1 = r2;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_00227ea8; }
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_00227ea8; }
    r1 = (r5) + ((r5 << 2u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    r1 = (r10) + ((r1 << 1u));
    r1 = (r1) + (0x900u);
    r8 = _cfg_rd16((r1 + 0xd2u));
    if (Z) { goto L_00227e68; }
    r0 = _cfg_rd32(r4);
    r1 = r5;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_00227e68; }
    r0 = r6;
    r0 = __h18_call_003be9f8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x2u));
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00336dcc(r0, r1, r2, r3);
L_00227e68:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    r1 = (r5) + ((r5 << 2u));
    r1 = (r1) + ((r5 << 6u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    if (!Z) { r8 = (r9) + (0xfu); }
    r0 = _cfg_rd32(r0);
    r3 = 0x0u;
    r2 = (r0) + ((r1 << 2u));
    r1 = r10;
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002508c0(r0, r1, r2, r3);
L_00227ea8:;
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
};

// DECOMP_FUNC(0x002305c8, 184)
extern "C" u32 __h18_lift_002305c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002305c8");
extern "C" u32 __h18_lift_002305c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr8((r0 + 0xeu), r1);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = (r4) + (0x10u);
    if (Z) { goto L_00230614; }
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
L_002305e8:;
    r1 = _cfg_rd8(r4);
    r6 = r0;
    r0 = (r4) + (0x10u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00230628; }
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
L_00230600:;
    r5 = r0;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00230654; }
    goto L_0023063c;
L_00230614:;
    /* nop */
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002305e8;
L_00230628:;
    /* nop */
    r0 = __h18_call_00240ea4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00230600;
L_0023063c:;
    r1 = r6;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_00299000(r0, r1, r2, r3);
    r1 = r5;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
L_00230654:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0023067c; }
    r1 = r6;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0022a60c(r0, r1, r2, r3);
    r1 = r5;
    r0 = (r4) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00299558(r0, r1, r2, r3);
L_0023067c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0021904c, 192)
extern "C" u32 __h18_lift_0021904c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0021904c");
extern "C" u32 __h18_lift_0021904c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r4);
    if (Z) { goto L_00219078; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x22u));
    goto L_00219084;
L_00219078:;
    /* nop */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x24u));
L_00219084:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r5);
    if (Z) { goto L_002190a8; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x22u));
    /* nop */
    goto L_002190b4;
L_002190a8:;
    /* nop */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x24u));
L_002190b4:;
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_00219108; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = r4;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_002190d8; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x46u));
L_002190d8:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_002190f0; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
L_002190f0:;
    r0 = _cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_00219108; }
    r1 = r5;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0025779c(r0, r1, r2, r3);
L_00219108:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002a2ddc, 196)
extern "C" u32 __h18_lift_002a2ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a2ddc");
extern "C" u32 __h18_lift_002a2ddc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32(r0);
    r3 = 0x0u;
    r12 = _cfg_rd32((r2 + 0x8u));
    r2 = (r2 + 0x8u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r12); }
    r12 = _cfg_rd32(r1);
    if (Z) { r2 = r3; }
    r2 = (r2) + (0x1cu);
    (void)_cfg_sub_f(r12, 0x20000004u, N, Z, C, V);
    if (!Z) { r12 = r1; }
    if (Z) { goto L_002a2e3c; }
L_002a2e0c:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) - (r2); }
    if (Z) { _cfg_wr32(r2, r3); }
    if (!Z) { _cfg_wr32(r2, r12); }
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x80000000u, N, Z, C, V);
    if (!Z) { goto L_002a2e9c; }
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x20000004u, N, Z, C, V);
    if (!Z) { goto L_002a2e64; }
    goto L_002a2e54;
L_002a2e3c:;
    lr = _cfg_rd32((r1 + 0x1cu));
    r12 = (r1) + (0x1cu);
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) + (lr); }
    if (Z) { r12 = r3; }
    goto L_002a2e0c;
L_002a2e54:;
    r2 = _cfg_rd32((r1 + 0x1cu));
    r1 = (r1 + 0x1cu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r2) + (r1); }
    r1 = r3;
L_002a2e64:;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x20000009u, N, Z, C, V);
    if (Z) { goto L_002a2e94; }
    r2 = (r2) - (0x10u);
    r2 = _cfg_sub_f(r2, 0x20000001u, N, Z, C, V);
    if (Z) { goto L_002a2e8c; }
    (void)_cfg_sub_f(r2, 0x10u, N, Z, C, V);
    if (!Z) { goto L_002a2e9c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0015b8f8(r0, r1, r2, r3);
L_002a2e8c:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0015b79c(r0, r1, r2, r3);
L_002a2e94:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0015b5b8(r0, r1, r2, r3);
L_002a2e9c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0020f484, 224)
extern "C" u32 __h18_lift_0020f484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0020f484");
extern "C" u32 __h18_lift_0020f484(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x34u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f4ac; }
    r0 = _cfg_rd32((r4 + 0x34u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_0020f4ac:;
    r7 = 0x49356cu;
    r4 = 0x0u;
L_0020f4b4:;
    r1 = 0x1u;
    r0 = _cfg_rd32((r7 + (r4 << 3u)));
    r0 = __h18_call_001c0944(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0020f4b4; }
    r4 = 0x0u;
    r8 = r4;
L_0020f4d4:;
    r5 = (r7) + ((r4 << 3u));
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f4f0; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0020f4f0:;
    r6 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f524; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32(r5, r8);
L_0020f524:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0020f4d4; }
    r4 = 0x439ce0u;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f54c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0020f54c:;
    _cfg_wr32((r4 + 0x4u), r8);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b7118, 224)
extern "C" u32 __h18_lift_002b7118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7118");
extern "C" u32 __h18_lift_002b7118(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x34u);
    r7 = r0;
    r0 = r1;
    r0 = __h18_call_002aed40(r0, r1, r2, r3);
    r6 = _cfg_rd32((r0 + 0x8u));
    r5 = 0x0u;
    r4 = r5;
    r2 = 0x30u;
    r1 = r6;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002aece4(r0, r1, r2, r3);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002aecd8(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x10u));
    r0 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x8u), r7);
    r1 = r2;
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    if (Z) { goto L_002b71cc; }
    goto L_002b71bc;
L_002b7170:;
    /* nop/hint */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    if (!Z) { (void)_cfg_sub_f(r2, 0xau, N, Z, C, V); }
    if (Z) { goto L_002b71d4; }
    r0 = _cfg_rd32(r6);
    r1 = (sp) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x40u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd8s((sp + 0x1eu));
    r0 = (sp) + (0x8u);
    r1 = r3;
    _cfg_logic_f((r3) & (0x1u), N, Z);
    r5 = (r5) + (0x1u);
    r4 = (r4) + (r2);
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    if (Z) { goto L_002b71cc; }
L_002b71bc:;
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32((r1 + r2));
    goto L_002b7170;
L_002b71cc:;
    r1 = _cfg_rd32((sp + 0xcu));
    goto L_002b7170;
L_002b71d4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002b71ec; }
    s[0] = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = s[0];
L_002b71ec:;
    sp = (sp) + (0x34u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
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

// DECOMP_FUNC(0x00235e08, 228)
extern "C" u32 __h18_lift_00235e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00235e08");
extern "C" u32 __h18_lift_00235e08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r3 = _cfg_rd32((r0 + 0x4u));
    r4 = r0;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00235e50; }
    r12 = (((r1 >> 24u)) >= 32u ? 0u : ((r12) >> (((r1 >> 24u)) & 31u)));
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_00235e5c; }
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    r0 = (~(0x0u));
    if (Z) { goto L_00235e74; }
    (void)_cfg_sub_f(r12, 0x5u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { goto L_00235e90; }
    (void)_cfg_sub_f(r12, 0x6u, N, Z, C, V);
    if (Z) { goto L_00235eb0; }
L_00235e50:;
    sp = (sp) + (0x1cu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00235e5c:;
    r2 = sp;
    r0 = r3;
    r0 = __h18_call_0014d314(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00235ec0;
L_00235e74:;
    _cfg_wr32(sp, r0);
    r2 = sp;
    r0 = r3;
    r0 = __h18_call_0014d2e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00235ec0;
L_00235e90:;
    _cfg_wr8((sp + 0x8u), r2);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = sp;
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00235ec0;
L_00235eb0:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = sp;
    r0 = __h18_call_003e7214(r0, r1, r2, r3);
L_00235ec0:;
    r1 = _cfg_rd32(sp);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00235ee0; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r5 = r0;
L_00235ee0:;
    sp = (sp) + (0x1cu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002b4eb8, 240)
extern "C" u32 __h18_lift_002b4eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4eb8");
extern "C" u32 __h18_lift_002b4eb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    r7 = r1;
    r9 = r0;
    r0 = __h18_call_0014f8b8(r0, r1, r2, r3);
    r4 = 0x0u;
    r10 = 0x2u;
    r6 = (r8) + ((r7 << 4u));
L_002b4edc:;
    r0 = (r6) + ((r4 << 3u));
    r5 = (r0) + (0x2a0u);
    r0 = _cfg_rd8((r0 + 0x2a4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002b4f24; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4f04; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002b4f24; }
    goto L_002b4f18;
L_002b4f04:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0014f7ec(r0, r1, r2, r3);
    r4 = 0x1u;
    _cfg_wr8((r5 + 0x4u), r10);
    goto L_002b4edc;
L_002b4f18:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0014f8c8(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x4u), r10);
L_002b4f24:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_002b4edc; }
    r0 = (r7) + ((r7 << 1u));
    r5 = (r8) + ((r0 << 2u));
    r0 = _cfg_rd32((r5 + 0x64u));
    r5 = (r5 + 0x64u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4fa4; }
    r0 = r9;
    r0 = __h18_call_0014fc3c(r0, r1, r2, r3);
    r2 = (r8) + ((r7 << 3u));
    r0 = 0x0u;
    r2 = (r2) + (0x290u);
    r1 = r0;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r0 = (r5) + (0x4u);
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_002b4f90; }
L_002b4f70:;
    r1 = _cfg_rd32((r4 - 0x4u));
    r0 = (r4) - (0x4u);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r4 = _cfg_rd32(r4);
    r0 = (r5) + (0x4u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_002b4f70; }
L_002b4f90:;
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = r5;
    r2 = (r5) + (0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002acb8c(r0, r1, r2, r3);
L_002b4fa4:;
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
};

// DECOMP_FUNC(0x002bba04, 256)
extern "C" u32 __h18_lift_002bba04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bba04");
extern "C" u32 __h18_lift_002bba04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r4 = r0;
    _cfg_wr32(sp, r6);
    r0 = _cfg_rd32(r0);
    r7 = r1;
    r2 = r6;
    r3 = r6;
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_002bba74; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bba64; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_002bba64:;
    r0 = r5;
    r1 = 0x2bba70u;
    r2 = (((r5 >> 31u)) >= 32u ? 0u : ((r2) >> (((r5 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bb988(r0, r1, r2, r3); }
L_002bba74:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r3 = 0x14u;
    r2 = r7;
    r1 = (sp) + (0x4u);
    r12 = _cfg_rd32((r0 + 0x34u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_002bbad8; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bbac8; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_002bbac8:;
    r0 = r5;
    r1 = 0x2bbad4u;
    r2 = (((r5 >> 31u)) >= 32u ? 0u : ((r2) >> (((r5 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bb988(r0, r1, r2, r3); }
L_002bbad8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bbafc; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_002bbafc:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002aac10, 260)
extern "C" u32 __h18_lift_002aac10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aac10");
extern "C" u32 __h18_lift_002aac10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0x1cu);
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = r2;
    r7 = r1;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r0;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_002aad08; }
    r1 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr8((sp + 0x18u), r1);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = (sp) + (0x10u);
    r1 = r7;
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aad00; }
    r0 = _cfg_rd8((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002aacfc; }
    r2 = 0x1u;
    r1 = r6;
    r0 = sp;
    r0 = __h18_call_002a7e08(r0, r1, r2, r3);
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_002aacb8; }
    r2 = _cfg_rd8((sp + 0xcu));
    r0 = sp;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aad08; }
    r0 = __h18_call_002a7d80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aad08; }
    goto L_002aacfc;
L_002aacb8:;
    r0 = sp;
    r0 = __h18_call_0014d290(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_002aacfc; }
L_002aaccc:;
    r2 = _cfg_rd8((sp + 0xcu));
    r0 = sp;
    r1 = r4;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aad08; }
    r0 = __h18_call_002a7d80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002aad08; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (C && !Z) { goto L_002aaccc; }
L_002aacfc:;
    r0 = 0x1u;
L_002aad00:;
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002aad08:;
    sp = (sp) + (0x1cu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002abc9c, 276)
extern "C" void ui_func_00148660(u32 extra, u32 item_val, void* obj);
extern "C" void func_002abc9c(u32* out, u8* begin, u8* end, void* ctx, u32 extra) {
    using CallbackA = void (*)(void*, void*);
    using CallbackB = void (*)(void*, void*, u32, void*);
    for (u8* it = begin; it != end; it += 0x10) {
        u32 flags = *reinterpret_cast<const u32*>(it + 4);
        if ((flags & 0x00200000u) != 0u) {
            void* target = *reinterpret_cast<void* const*>(it);
            void** vtbl = *reinterpret_cast<void***>(target);
            reinterpret_cast<CallbackA>(vtbl[0])(target, ctx);
        } else {
            u32 item_val = *reinterpret_cast<const u32*>(it + 8);
            u8* obj = *reinterpret_cast<u8* const*>(it + 0x0c);
            u8* pre_list = *reinterpret_cast<u8* const*>(obj + 0x158);
            void** pre_begin = *reinterpret_cast<void***>(pre_list + 8);
            void** pre_end = *reinterpret_cast<void***>(pre_list + 0x0c);
            for (void** p = pre_begin; p != pre_end; ++p) {
                void* listener = *p;
                void** vtbl = *reinterpret_cast<void***>(listener);
                reinterpret_cast<CallbackB>(vtbl[0])(listener, obj, item_val, ctx);
            }
            ui_func_00148660(extra, item_val, obj);
            u8* post_list = *reinterpret_cast<u8* const*>(obj + 0x15c);
            void** post_begin = *reinterpret_cast<void***>(post_list + 8);
            void** post_end = *reinterpret_cast<void***>(post_list + 0x0c);
            for (void** p = post_begin; p != post_end; ++p) {
                void* listener = *p;
                void** vtbl = *reinterpret_cast<void***>(listener);
                reinterpret_cast<CallbackB>(vtbl[0])(listener, obj, item_val, ctx);
            }
        }
    }
    out[0] = static_cast<u32>(reinterpret_cast<uintptr_t>(ctx));
    out[1] = extra;
}

// DECOMP_FUNC(0x00234160, 280)
extern "C" u32 __h18_lift_00234160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234160");
extern "C" u32 __h18_lift_00234160(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (!C) { switch (r1) { case 0u: goto L_00234190; case 1u: goto L_002341ac; case 2u: goto L_002341c8; case 3u: goto L_002341e4; case 4u: goto L_00234200; case 5u: goto L_0023421c; case 6u: goto L_00234238; case 7u: goto L_00234254; default: break; } }
    goto L_00234270;
L_00234190:;
    r0 = 0x20u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038d718(r0, r1, r2, r3);
L_002341ac:;
    r0 = 0x1cu;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038d3a4(r0, r1, r2, r3);
L_002341c8:;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038c094(r0, r1, r2, r3);
L_002341e4:;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038b2d0(r0, r1, r2, r3);
L_00234200:;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038c3d4(r0, r1, r2, r3);
L_0023421c:;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038bf40(r0, r1, r2, r3);
L_00234238:;
    r0 = 0x1cu;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038e41c(r0, r1, r2, r3);
L_00234254:;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038d534(r0, r1, r2, r3);
L_00234270:;
    r0 = 0x0u;
L_00234274:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002226b8, 292)
extern "C" u32 __h18_lift_002226b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002226b8");
extern "C" u32 __h18_lift_002226b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r1;
    r1 = _cfg_rd32((r0 + 0x10u));
    r2 = _cfg_rd32((r0 + 0x18u));
    r3 = _cfg_rd32((r0 + 0x1cu));
    r0 = _cfg_rd32((r0 + 0x14u));
    r12 = (r2) ^ (r1);
    r0 = (r0) ^ (r3);
    r0 = (r0) | (r12); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0022271c; }
    r7 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r4) + (0x8u);
    r5 = _cfg_sub_f(r1, r2, N, Z, C, V);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (C && !Z) { r5 = r7; }
    { u32 _a = r4; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!C || Z) { goto L_00222724; }
    r0 = _cfg_rd32((r4 + 0x4cu));
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x18" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x18u, r0, r1, r2, r3);
#endif

    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
L_0022271c:;
    r0 = 0x0u;
L_00222720:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00222724:;
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = 0x40000u;
    r3 = 0x0u;
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r0 = (r2) + (r5);
    (void)_cfg_sub_f(r0, 0x40000u, N, Z, C, V);
    if (!C || Z) { r0 = _cfg_rd32((r4 + 0x20u)); }
    r6 = r2;
    if (!C || Z) { r0 = (r0) + (r2); }
    if (!C || Z) { goto L_002227d0; }
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (C) { goto L_002227a0; }
    r1 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222774; }
    r0 = _cfg_rd32((r4 + 0x3cu));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00222774:;
    r0 = _cfg_rd32((r4 + 0x3cu));
    r1 = _cfg_rd32((r4 + 0x2cu));
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32(r2);
    r2 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x24u), r0);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x2cu)); }
    if (!Z) { _cfg_wr32((r4 + 0x28u), r0); }
    if (Z) { goto L_00222720; }
L_002227a0:;
    r1 = _cfg_rd32((r4 + 0x20u));
    r7 = (0x40000u) - (r6);
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = (r1) + (r6);
    r2 = r7;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = _cfg_rd32((r4 + 0x20u));
    r2 = (r5) - (r7);
    r0 = (r0) + (r7);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
L_002227d0:;
    _cfg_wr32(r8, r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002ac8e4, 296)
extern "C" u32 __h18_lift_002ac8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac8e4");
extern "C" u32 __h18_lift_002ac8e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    sp = (sp) - (0x18u);
    r0 = _cfg_rd32(r0);
    r7 = _cfg_rd32((sp + 0x38u));
    r10 = r1;
    r8 = r3;
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002ac9f8; }
    r0 = (~(0x0u));
    r1 = (sp) + (0xcu);
    r9 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r2 = (sp) + (0x8u);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = r10;
    r0 = __h18_call_00152218(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((sp + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (!Z) { (void)_cfg_add_f(r4, 0x1u, N, Z, C, V); }
    if (Z) { goto L_002aca00; }
    r0 = _cfg_rd32(r6);
    r1 = r4;
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_002aca00; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac9a0; }
    r0 = __h18_call_002c3b98(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_002c3b88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    r1 = (r0) + (r7);
    if (C && !Z) { goto L_002ac998; }
    r0 = (r6) + (r4);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_002ac9a0; }
L_002ac998:;
    r6 = r9;
    goto L_002ac9d4;
L_002ac9a0:;
    r3 = r4;
    r2 = r6;
    r1 = r10;
    r0 = r5;
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002a7c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002aca00; }
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_002a4db0(r0, r1, r2, r3);
L_002ac9d4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aca00; }
    r0 = _cfg_rd32(r5);
    r2 = r6;
    r1 = r10;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = r6;
L_002ac9f8:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002aca00:;
    sp = (sp) + (0x18u);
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
};

// DECOMP_FUNC(0x00250fcc, 308)
extern "C" u32 __h18_lift_00250fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250fcc");
extern "C" u32 __h18_lift_00250fcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r7 = r0;
    r0 = __h18_call_002b492c(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (!Z) { r6 = _cfg_rd8((r4 + 0x8u)); }
    if (Z) { goto L_002510d4; }
    r0 = __h18_call_00282e54(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0xcu, N, Z, C, V);
    if (!C) { switch (r6) { case 0u: goto L_002510a0; case 1u: goto L_00251028; case 2u: goto L_00251030; case 3u: goto L_00251038; case 4u: goto L_00251040; case 5u: goto L_00251048; case 6u: goto L_00251054; case 7u: goto L_00251060; case 8u: goto L_0025106c; case 9u: goto L_00251078; case 10u: goto L_00251084; case 11u: goto L_00251090; default: break; } }
    goto L_0025109c;
L_00251028:;
    r0 = (r0) + (0xf0u);
    goto L_002510a0;
L_00251030:;
    r0 = (r0) + (0x168u);
    goto L_002510a0;
L_00251038:;
    r0 = (r0) + (0x258u);
    goto L_002510a0;
L_00251040:;
    r0 = (r0) + (0x348u);
    goto L_002510a0;
L_00251048:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x38u);
    goto L_002510a0;
L_00251054:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x128u);
    goto L_002510a0;
L_00251060:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x218u);
    goto L_002510a0;
L_0025106c:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x308u);
    goto L_002510a0;
L_00251078:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x36cu);
    goto L_002510a0;
L_00251084:;
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0xfcu);
    goto L_002510a0;
L_00251090:;
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x33cu);
    goto L_002510a0;
L_0025109c:;
    r0 = 0x0u;
L_002510a0:;
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd8((r4 + 0x9u));
    r1 = (r7) - (r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002510d8; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002510d4; }
    r0 = (r0) + ((r1 << 1u));
    r1 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!C) { r1 = 0x0u; }
    if (C) { r1 = (r1) - (r5); }
    _cfg_wr16(r0, r1);
L_002510d4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002510d8:;
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    r3 = 0x1u;
    r2 = (r1) + ((r2 >> 29u));
    r0 = (r0) + (_cfg_asr32(r2, 3u));
    r2 = (r2) & ~(0x7u);
    r1 = (r1) - (r2);
    r2 = _cfg_rd8(r0);
    r1 = (r2) & ~(((r1 >= 32u) ? 0u : (r3 << (r1 & 31u))));
    _cfg_wr8(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0023c584, 316)
extern "C" u32 __h18_lift_0023c584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023c584");
extern "C" u32 __h18_lift_0023c584(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r5 = r1;
    r4 = r0;
    r8 = (r0) + ((r5 << 4u));
    sp = (sp) - (0x1cu);
    r0 = _cfg_rd32((r8 + 0x960u));
    r9 = (r8) + (0x960u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023c6b8; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
    if (N != V) { r0 = __h18_call_002a06c8(r0, r1, r2, r3); }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r5) + ((r5 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r5 << 6u));
    r5 = (r0) + ((r1 << 2u));
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r5;
    r0 = __h18_call_0027dd20(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r6 = 0x0u; }
    r7 = 0x0u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0x62u));
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r0 = (r0) + ((r6 << 2u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = 0x0u;
L_0023c608:;
    r2 = (r0) + ((r0 << 1u));
    r2 = (r4) + ((r2 << 4u));
    r2 = (r2) + (0x1000u);
    r2 = _cfg_rd32((r2 + 0x398u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_0023c634; }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r0 << 4u));
    r7 = (r0) + (0x1000u);
    r7 = (r7) + (0x398u);
    goto L_0023c640;
L_0023c634:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0023c608; }
L_0023c640:;
    s[0] = _cfg_rd32((r5 + 0x40u));
    r1 = (sp) + (0xcu);
    r0 = (r7) + (0x8u);
    r0 = __h18_call_0023abd4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x960u));
    r2 = (sp) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0023af8c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0x40u));
    r1 = sp;
    r0 = (r7) + (0x8u);
    r0 = __h18_call_0023adc4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0xcu));
    s[0] = _cfg_rd32(sp);
    r2 = sp;
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    s[1] = _cfg_rd32((r5 + 0x10u));
    s[0] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[0]);
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
L_0023c6b8:;
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00219ec8, 332)
extern "C" u32 __h18_lift_00219ec8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00219ec8");
extern "C" u32 __h18_lift_00219ec8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r3 = _cfg_rd16((r0 + 0x12u));
    r2 = _cfg_rd16s((r0 + 0xcu));
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r0 = __h18_call_00207334(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r5 + 0x14u), r0); }
    if (!Z) { r0 = __h18_call_00269758(r0, r1, r2, r3); }
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r1 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00219f28; }
    r0 = (r0) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00219f28; }
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r1 + 0x48u));
    r2 = _cfg_rd32((r2 + 0x48u));
    r1 = _cfg_rd16(r1);
    _cfg_wr16(r2, r1);
L_00219f28:;
    r1 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r1 + 0x18u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { r2 = 0x2u; }
    if (!C || Z) { goto L_00219f8c; }
L_00219f3c:;
    r3 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r5);
    r3 = _cfg_rd32((r3 + 0x48u));
    r12 = _cfg_rd32((r1 + 0x48u));
    r1 = (r2) + ((r0 << 1u));
    r3 = (r3) + ((r0 << 1u));
    r12 = (r12) + ((r0 << 1u));
    r3 = _cfg_rd16(r3);
    r0 = (r0) + (0x2u);
    _cfg_wr16(r12, r3);
    r12 = _cfg_rd32(r4);
    r3 = _cfg_rd32(r5);
    r12 = _cfg_rd32((r12 + 0x48u));
    r3 = _cfg_rd32((r3 + 0x48u));
    r12 = _cfg_rd16((r12 + r1));
    _cfg_wr16((r3 + r1), r12);
    r1 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r1 + 0x18u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_00219f3c; }
L_00219f8c:;
    r0 = _cfg_rd16s((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_00219fb8; }
    r0 = (r0) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00219fb8; }
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32((r5 + 0x4u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_00219fb8:;
    r1 = _cfg_rd16s((r4 + 0x8u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r2 = 0x10u; }
    if (Z || (N != V)) { goto L_0021a00c; }
L_00219fc8:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r3 = _cfg_rd32((r5 + 0x4u));
    r1 = (r1) + ((r0 << 4u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r3) + ((r0 << 4u));
    r3 = (r2) + ((r0 << 4u));
    r0 = (r0) + (0x2u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r1 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32((r5 + 0x4u));
    r1 = (r1) + (r3);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r12) + (r3);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r1 = _cfg_rd16s((r4 + 0x8u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00219fc8; }
L_0021a00c:;
    r0 = r5;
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

// DECOMP_FUNC(0x0028efe0, 340)
extern "C" u32 __h18_lift_0028efe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028efe0");
extern "C" u32 __h18_lift_0028efe0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x104u);
    r7 = r2; _cfg_logic_f(r7, N, Z);
    r5 = r1;
    r4 = r0;
    r6 = 0x0u;
    if (Z) { goto L_0028f080; }
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0) + (0x38u); }
    r1 = r6;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = (sp) + (0x80u);
    r0 = sp;
    r0 = __h18_call_002bd348(r0, r1, r2, r3);
    r1 = (sp) + (0x80u);
    r0 = 0x28u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
L_0028f02c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f12c; }
    r0 = r4;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0028f12c; }
L_0028f048:;
    r5 = (r6) + ((r4 << 3u));
    r0 = (r5) + (0x100u);
    r1 = _cfg_rd16((r0 + 0x6cu));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_0028f120; case 1u: goto L_0028f0a8; case 2u: goto L_0028f0cc; case 3u: goto L_0028f120; case 4u: goto L_0028f120; case 5u: goto L_0028f10c; case 6u: goto L_0028f0ec; case 7u: goto L_0028f0a8; default: break; } }
    goto L_0028f120;
L_0028f080:;
    /* nop/hint */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0) + (0x8u); }
    r1 = r6;
    r0 = 0x28u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028f02c;
L_0028f0a8:;
    r0 = _cfg_rd16((r0 + 0x6eu));
    r1 = r7;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = r4;
    goto L_0028f0e8;
L_0028f0cc:;
    r0 = _cfg_rd16((r0 + 0x6eu));
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = (r4) + (0x8u);
L_0028f0e8:;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
L_0028f0ec:;
    r1 = _cfg_rd32((r5 + 0x170u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r0 = (r4) + (0x18u);
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028f120;
L_0028f10c:;
    r0 = _cfg_rd16((r0 + 0x6eu));
    r0 = __h18_call_0026ad50(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x29u);
    r0 = __h18_call_00295904(r0, r1, r2, r3);
L_0028f120:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0028f048; }
L_0028f12c:;
    sp = (sp) + (0x104u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002c9c58, 340)
extern "C" u32 __h18_lift_002c9c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c9c58");
extern "C" u32 __h18_lift_002c9c58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_002c9c8c; }
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9ce0; }
L_002c9c84:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002c9c8c:;
    /* nop */
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002c9cc4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002c9c84; }
    r2 = (~(0x0u));
    r1 = r4;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002c9d38;
L_002c9cc4:;
    r2 = 0xffu;
    r1 = r4;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002c9d38;
L_002c9ce0:;
    /* nop */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002c9d38; }
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002c9d14; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002c9d38; }
    goto L_002c9d2c;
L_002c9d14:;
    r1 = 0xffu;
    r0 = 0x0u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002c9d38;
L_002c9d2c:;
    r1 = (~(0x0u));
    r0 = 0x0u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
L_002c9d38:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r0 = 0x43da10u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = 0x1u;
    r1 = (~(0x0u));
    r4 = _cfg_rd32(r0);
    _cfg_wr8((r4 + 0xcu), r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9d94; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9d8c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002c9d8c:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x18u), r0);
L_002c9d94:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return __h18_call_002c583c(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00206fd8, 352)
extern "C" u32 __h18_lift_00206fd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00206fd8");
extern "C" u32 __h18_lift_00206fd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00207028; case 1u: goto L_00207030; case 2u: goto L_00207048; case 3u: goto L_00207040; case 4u: goto L_00207038; case 5u: goto L_00207020; default: break; } }
    goto L_00207048;
L_00207020:;
    r1 = 0x1u;
    goto L_0020704c;
L_00207028:;
    r1 = 0x2u;
    goto L_0020704c;
L_00207030:;
    r1 = 0x3u;
    goto L_0020704c;
L_00207038:;
    r1 = 0x4u;
    goto L_0020704c;
L_00207040:;
    r1 = 0x5u;
    goto L_0020704c;
L_00207048:;
    r1 = 0x0u;
L_0020704c:;
    r0 = _cfg_rd8((r6 + 0x23u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0020707c; case 1u: goto L_00207084; case 2u: goto L_0020709c; case 3u: goto L_00207094; case 4u: goto L_0020708c; case 5u: goto L_00207074; default: break; } }
    goto L_0020709c;
L_00207074:;
    r0 = 0x1u;
    goto L_002070a0;
L_0020707c:;
    r0 = 0x2u;
    goto L_002070a0;
L_00207084:;
    r0 = 0x3u;
    goto L_002070a0;
L_0020708c:;
    r0 = 0x4u;
    goto L_002070a0;
L_00207094:;
    r0 = 0x5u;
    goto L_002070a0;
L_0020709c:;
    r0 = 0x0u;
L_002070a0:;
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_002070c8; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x24u));
    r1 = _cfg_rd16((r4 + 0x24u));
    r0 = (r0) - (r1);
L_002070c8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r2 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r2 = _cfg_rd32(r2);
    r1 = _cfg_rd32(r1);
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002070f8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
L_002070f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002070f8:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { goto L_002070f4; }
    r0 = r2;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16((r5 + 0x46u));
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16((r4 + 0x46u));
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r0 = (r0) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002c028c, 352)
extern "C" u32 __h18_lift_002c028c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c028c");
extern "C" u32 __h18_lift_002c028c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r7 = 0x0u;
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c02c8; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002c02c0; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c02c8; }
L_002c02c0:;
    r0 = 0x0u;
L_002c02c4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002c02c8:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r7; }
    if (!Z) { goto L_002c02c4; }
    r2 = _cfg_rd32((r4 + 0x18u));
    { u32 _a = (r4 + 0x1cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r9 = 0x1u;
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_002c03c4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (((r0 << 1u)) >= 32u ? 0u : ((r6) << (((r0 << 1u)) & 31u))); }
    if (Z) { r6 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N == V) { goto L_002c03c4; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0328; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    r9 = r8;
    if (Z) { goto L_002c0330; }
L_002c0328:;
    r9 = r7;
    goto L_002c03dc;
L_002c0330:;
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r6 << 2u)) >= 32u ? 0u : ((r1) << (((r6 << 2u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0x18u);
    r7 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r7; }
    if (Z) { goto L_002c038c; }
L_002c0360:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_002c0360; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (r1);
    r8 = _cfg_asr32(r8, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_002c038c:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c03a8; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002c03a8:;
    r0 = (r7) + ((r8 << 2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x18u), r7);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    _cfg_wr32((r4 + 0x20u), r0);
L_002c03c4:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x1cu), r0);
L_002c03dc:;
    r0 = r9; _cfg_logic_f(r0, N, Z);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r5 + 0xcu), r1); }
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
};

// DECOMP_FUNC(0x00157f80, 364)
extern "C" u32 __h18_lift_00157f80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00157f80");
extern "C" u32 __h18_lift_00157f80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r5 = r0;
    r10 = r3;
    r11 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r0 = _cfg_rd8((r0 + 0x50u));
    s[16] = _cfg_rd32((sp + 0x38u));
    s[17] = _cfg_rd32((sp + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001580ac; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00158090; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_00158060; }
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00158060; }
    r0 = (r11) + ((r11 << 1u));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r10) - (r0);
    _cfg_wr32(sp, r0);
L_00157fe0:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r4 << 3u));
    r1 = _cfg_rd32((r5 + 0x94u));
    r7 = (r5) + ((r0 << 6u));
    r2 = _cfg_rd32((sp + 0x3cu));
    r0 = _cfg_rd32((r7 + 0xd8u));
    r9 = r10;
    r8 = r0 + (r1 * r11);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015801c; }
    r1 = _cfg_rd8((r5 + 0x7cu));
    r0 = r2;
    r0 = __h18_call_002a21b8(r0, r1, r2, r3);
    r9 = _cfg_rd32(sp);
    r8 = (r8) + (r0);
L_0015801c:;
    r0 = _cfg_rd32((sp + 0x4u));
    r6 = (r7) + ((r0 << 3u));
    r6 = (r6) + (0x10cu);
    r0 = r6;
    r0 = __h18_call_002bd448(r0, r1, r2, r3);
    { u32 _a = r6; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = r6;
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    _cfg_wr32((r6 + 0x8u), r0);
    r2 = _cfg_rd32((sp + 0x48u));
    r0 = (r7) + (0xd8u);
    r0 = __h18_call_0015c434(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_00157fe0; }
L_00158060:;
    r0 = (r5) + ((r11 << 3u));
    r1 = _cfg_rd32((sp + 0x48u));
    r0 = (r0) + (0x1800u);
    r0 = (r0) + (0x358u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r5 + 0x55u), r0); }
    r0 = _cfg_rd8((r5 + 0x51u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001580b8; }
    goto L_001580dc;
L_00158090:;
    r0 = 0x1u;
    _cfg_wr8((r5 + 0xfu), r0);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
L_001580ac:;
    sp = (sp) + (0xcu);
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
    return r0;
L_001580b8:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r5 + 0x5cu), r0);
    if (Z) { goto L_001580d4; }
    r0 = _cfg_rd8((r5 + 0x55u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001580dc; }
L_001580d4:;
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x51u), r0);
L_001580dc:;
    sp = (sp) + (0xcu);
    r0 = 0x1u;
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
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002a7c04, 380)
extern "C" u32 __h18_lift_002a7c04(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_002a7c04");
extern "C" u32 __h18_lift_002a7c04(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r6 = r0;
    r0 = (sp) + (0x28u);
    r8 = r3;
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r9 = r2;
    r0 = 0x0u;
    r3 = (sp) + (0x4u);
    r2 = 0x1u;
    _cfg_wr32(sp, r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = 0x200u;
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = (r6) + (0x8u);
    r0 = __h18_call_00150b50(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_002a7d3c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7cbc; }
    r1 = _cfg_rd32(r4);
    r0 = r4;
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7cbc; }
    r1 = _cfg_rd32(r4);
    r0 = r4;
    r2 = 0x0u;
    r3 = _cfg_rd32((r1 + 0x40u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7cd4; }
    r5 = _cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = (r6) + (0x200u); }
    if (Z || (N != V)) { goto L_002a7d60; }
L_002a7ca4:;
    r0 = _cfg_rd8((r6 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7d04; }
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002a7d3c; }
    goto L_002a7cc4;
L_002a7cbc:;
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002a7d3c; }
L_002a7cc4:;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x38u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_002a7d3c;
L_002a7cd4:;
    r1 = (r8) + (0x1fu);
    r2 = (r1) & ~(0x1fu);
    r1 = _cfg_rd32(r4);
    r0 = r4;
    r3 = _cfg_rd32((r1 + 0x24u));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002a7d60; }
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002a7d3c; }
    goto L_002a7cc4;
L_002a7d04:;
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r5; }
    if (Z || (N != V)) { r0 = r7; }
    r3 = _cfg_rd32((r1 + 0x24u));
    r0 = (r0) + (0x1fu);
    r2 = (r0) & ~(0x1fu);
    r0 = r4;
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002a7d48; }
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_002a7cc4; }
L_002a7d3c:;
    sp = (sp) + (0xcu);
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_002a7d48:;
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_002a7d60; }
    r5 = (r5) - (r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r9 = (r9) + (r0);
    if (!Z && (N == V)) { goto L_002a7ca4; }
L_002a7d60:;
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002a7d74; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x38u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002a7d74:;
    sp = (sp) + (0xcu);
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0012f588, 384)
extern "C" u32 __h18_lift_0012f588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f588");
extern "C" u32 __h18_lift_0012f588(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f608; }
    r0 = 0x4ea4b4u;
    r1 = 0x20u;
    s[0] = 0x3f666666u;
    { u32 _a = (r4 + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    s[1] = 0x0u;
    r0 = (r4) + (0x20u);
    r5 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r4 + 0x28u), r5);
L_0012f5c0:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f5e4; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012f5c0;
L_0012f5e4:;
    r1 = (r4) + (0x2cu);
    r0 = (r4) + (0x8u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002b4fb0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r5);
    _cfg_wr32((r4 + 0x30u), r5);
    _cfg_wr32((r4 + 0x34u), r5);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x38u), r5);
L_0012f608:;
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

// DECOMP_FUNC(0x001f6204, 384)
extern "C" u32 __h18_lift_001f6204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001f6204");
extern "C" u32 __h18_lift_001f6204(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = r0;
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = _cfg_rd8((r6 + 0x6u)); }
    if (Z) { goto L_001f637c; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001f6274; case 1u: goto L_001f62b4; case 2u: goto L_001f628c; case 3u: goto L_001f6294; case 4u: goto L_001f627c; case 5u: goto L_001f6284; case 6u: goto L_001f626c; case 7u: goto L_001f629c; case 8u: goto L_001f62a4; case 9u: goto L_001f62ac; default: break; } }
    goto L_001f62b4;
L_001f626c:;
    r0 = 0x1u;
    goto L_001f62b8;
L_001f6274:;
    r0 = 0x2u;
    goto L_001f62b8;
L_001f627c:;
    r0 = 0x3u;
    goto L_001f62b8;
L_001f6284:;
    r0 = 0x4u;
    goto L_001f62b8;
L_001f628c:;
    r0 = 0x5u;
    goto L_001f62b8;
L_001f6294:;
    r0 = 0x6u;
    goto L_001f62b8;
L_001f629c:;
    r0 = 0x7u;
    goto L_001f62b8;
L_001f62a4:;
    r0 = 0x8u;
    goto L_001f62b8;
L_001f62ac:;
    r0 = 0x9u;
    goto L_001f62b8;
L_001f62b4:;
    r0 = 0x0u;
L_001f62b8:;
    r1 = _cfg_rd8((r1 + 0x6u));
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_001f62f8; case 1u: goto L_001f6338; case 2u: goto L_001f6310; case 3u: goto L_001f6318; case 4u: goto L_001f6300; case 5u: goto L_001f6308; case 6u: goto L_001f62f0; case 7u: goto L_001f6320; case 8u: goto L_001f6328; case 9u: goto L_001f6330; default: break; } }
    goto L_001f6338;
L_001f62f0:;
    r1 = 0x1u;
    goto L_001f633c;
L_001f62f8:;
    r1 = 0x2u;
    goto L_001f633c;
L_001f6300:;
    r1 = 0x3u;
    goto L_001f633c;
L_001f6308:;
    r1 = 0x4u;
    goto L_001f633c;
L_001f6310:;
    r1 = 0x5u;
    goto L_001f633c;
L_001f6318:;
    r1 = 0x6u;
    goto L_001f633c;
L_001f6320:;
    r1 = 0x7u;
    goto L_001f633c;
L_001f6328:;
    r1 = 0x8u;
    goto L_001f633c;
L_001f6330:;
    r1 = 0x9u;
    goto L_001f633c;
L_001f6338:;
    r1 = 0x0u;
L_001f633c:;
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001f6378; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001f637c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f6378; }
    r1 = _cfg_rd16((r4 + 0x4u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = (r1) - (r0);
L_001f6378:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001f637c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002b5148, 384)
extern "C" u32 __h18_lift_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148");
extern "C" u32 __h18_lift_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r0 = __h18_call_0014c2d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r8 = 0x0u; }
    if (!Z) { goto L_002b52c4; }
L_002b5164:;
    r1 = sp;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_0014d960(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002b51c0; }
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x178u), r2);
    if (Z) { goto L_002b5164; }
L_002b5190:;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_002b5190; }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0x188u), r0);
    _cfg_wr8((r4 + 0x18cu), r8);
    r1 = _cfg_rd32((r4 + 0x184u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x188u), r8); }
    if (Z) { _cfg_wr32((r4 + 0x184u), r8); }
    goto L_002b5164;
L_002b51c0:;
    r1 = r7;
    r0 = r4;
    r0 = __h18_call_0014c2d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r9 = 0x1u; }
    if (Z) { r6 = (r4) + (0x100u); }
    if (!Z) { goto L_002b52c4; }
L_002b51dc:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_002bb0b4(r0, r1, r2, r3);
    r5 = r0;
L_002b51ec:;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_0014d9ec(r0, r1, r2, r3);
    r3 = _cfg_rd32((r0 + 0x8u));
    r2 = r0; _cfg_logic_f(r2, N, Z);
    _cfg_wr32((r4 + 0x178u), r3);
    if (Z) { goto L_002b5230; }
L_002b5204:;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_002b5204; }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0x188u), r0);
    _cfg_wr8((r4 + 0x18cu), r8);
    r1 = _cfg_rd32((r4 + 0x184u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x188u), r8); }
    if (Z) { _cfg_wr32((r4 + 0x184u), r8); }
L_002b5230:;
    r0 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_002b51ec; }
    r0 = _cfg_rd8((r6 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z) { goto L_002b51dc; }
    r1 = (r4) + (0x184u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!C || Z) { goto L_002b526c; }
    r3 = (r1) + (r7);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!C || Z) { goto L_002b527c; }
    goto L_002b52bc;
L_002b526c:;
    r12 = _cfg_rd32((r4 + 0x180u));
    r3 = (r1) + (r7);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!C) { goto L_002b528c; }
L_002b527c:;
    r2 = _cfg_rd32((r4 + 0x17cu));
    _cfg_wr32((r4 + 0x184u), r3);
    r0 = (r2) + ((r1 << 2u));
    goto L_002b52a4;
L_002b528c:;
    (void)_cfg_sub_f(r2, r7, N, Z, C, V);
    r1 = r7;
    if (!C) { goto L_002b52bc; }
    r0 = r1;
    _cfg_wr32((r4 + 0x184u), r0);
    r0 = _cfg_rd32((r4 + 0x17cu));
L_002b52a4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b51dc; }
    r1 = (r4) + (0x184u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x18cu), r9); }
L_002b52bc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b51dc; }
L_002b52c4:;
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
};

// DECOMP_FUNC(0x0025067c, 388)
extern "C" u32 __h18_lift_0025067c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025067c");
extern "C" u32 __h18_lift_0025067c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00250734; }
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00250734; }
    r0 = _cfg_rd8((r4 + 0x6du));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_002506b4; }
    r0 = _cfg_rd8((r4 + 0x6bu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002506bc; }
L_002506b4:;
    r0 = 0x2u;
L_002506b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002506bc:;
    r0 = _cfg_rd16((r4 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002507c4; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_00250734; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = 0x2u;
    r6 = 0x3u;
    r0 = (((r0 << 21u)) >= 32u ? 0u : ((r0) << (((r0 << 21u)) & 31u)));
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, (r0 >> 30u), N, Z, C, V); }
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_002506b8; }
    r0 = _cfg_rd8((r4 + 0x23u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0025073c; case 1u: goto L_0025073c; case 2u: goto L_0025073c; case 3u: goto L_00250744; case 4u: goto L_00250744; case 5u: goto L_0025073c; case 6u: goto L_0025073c; case 7u: goto L_00250744; case 8u: goto L_00250744; case 9u: goto L_00250744; case 10u: goto L_0025073c; default: break; } }
    goto L_00250744;
L_00250734:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0025073c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00250744:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (!Z) { goto L_0025073c; }
    r0 = _cfg_rd8((r4 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002507a8; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u)));
    r0 = (((r0 >> 28u)) >= 32u ? 0u : ((r0) >> (((r0 >> 28u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0025073c; case 1u: goto L_0025073c; case 2u: goto L_002507a8; case 3u: goto L_0025073c; case 4u: goto L_0025073c; case 5u: goto L_0025073c; case 6u: goto L_0025073c; case 7u: goto L_002507a8; case 8u: goto L_0025073c; default: break; } }
    goto L_002507a8;
L_002507a8:;
    r2 = r4;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0023db14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r6; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002507c4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (!Z) { goto L_0025073c; }
    r3 = 0x1u;
    r2 = r4;
    r1 = r3;
    r0 = r5;
    r0 = __h18_call_003400a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0013fe4c, 392)
extern "C" u32 __h18_lift_0013fe4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013fe4c");
extern "C" u32 __h18_lift_0013fe4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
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
    sp = (sp) - (0x14u);
    r4 = r2;
    r6 = r0;
    r5 = r3;
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_00141968(r0, r1, r2, r3);
    r11 = r0;
    r9 = _cfg_rd32(r4);
    r0 = (r0) + ((r11 << 3u));
    r0 = (r9) + ((r0 << 3u));
    r0 = (r0) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r1 = (r0) - (r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0013ffc8; }
    _cfg_wr32(r4, r0);
    _cfg_wr32((r6 + 0x20u), r11);
    r6 = (r6 + 0x20u);
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    _cfg_wr32((r6 + 0x4u), r9);
    if (!C || Z) { goto L_0013ffbc; }
L_0013fea4:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r9; }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_0014be88(r0, r1, r2, r3); }
    r1 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    r0 = _cfg_rd32((sp + 0x18u));
    r1 = (r8) | (0x4000000u);
    r2 = (sp) + (0x8u);
    r0 = __h18_call_00141984(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0013ffac; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0014be3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013ffac; }
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0013ffa0; }
L_0013ff08:;
    r0 = _cfg_rd32(r4);
    r6 = _cfg_rd32((sp + 0xcu));
    r1 = (r0) + (0x23u);
    r1 = (r1) & ~(0x3u);
    r2 = (r1) - (r5);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0013ffc8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x0u; }
    _cfg_wr32(r4, r1);
    if (Z) { goto L_0013ff3c; }
    r0 = __h18_call_0014bfdc(r0, r1, r2, r3);
    r7 = r0;
L_0013ff3c:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1fu);
    r1 = (r0) & ~(0x1fu);
    r0 = (r1) + (r6);
    r0 = (r0) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r2 = (r0) - (r5);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (!Z && (N == V)) { goto L_0013ffc8; }
    _cfg_wr32(r4, r0);
    r2 = r6;
    r0 = r7;
    r0 = __h18_call_0014bfb0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0013ffc8; }
    r1 = r7; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0013ffc8; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002bf75c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0013ff08; }
L_0013ffa0:;
    r1 = r0;
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x28u), r1);
L_0013ffac:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, r11, N, Z, C, V);
    r9 = (r9) + (0x48u);
    if (!C) { goto L_0013fea4; }
L_0013ffbc:;
    sp = (sp) + (0x24u);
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
L_0013ffc8:;
    sp = (sp) + (0x24u);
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
};

// DECOMP_FUNC(0x00155d6c, 392)
extern "C" u32 __h18_lift_00155d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155d6c");
extern "C" u32 __h18_lift_00155d6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r2;
    r8 = r3;
    r0 = (r0) + (0x10u);
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0015a48c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { goto L_00155df0; }
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r1 + 0x20u));
    r2 = (r0) - (0x7f00u);
    r2 = _cfg_sub_f(r2, 0xffu, N, Z, C, V);
    if (Z) { goto L_00155db4; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_00155dc4; }
L_00155db4:;
    r0 = (r5) + (0x10u);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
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
L_00155dc4:;
    r9 = (r1) + (0x2cu);
    r4 = r1;
    { u32 _b = r9;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_00155ef4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00155df0; }
    r1 = r10;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r9)(r0, r1, r2, r3);
L_00155df0:;
    r1 = _cfg_rd32(r5);
    r4 = 0x0u;
    r0 = (r1) + (0x1u);
    r0 = (r0) & ~(r1);
    r0 = _cfg_clz32(r0);
    r0 = (0x1fu) - (r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00155e48; }
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (N == V) { goto L_00155e48; }
    r3 = 0x1u;
    r1 = (r1) | (((r0 >= 32u) ? 0u : (r3 << (r0 & 31u))));
    r2 = (r5) + ((r0 << 2u));
    _cfg_wr32(r5, r1);
    r0 = _cfg_rd16((r5 + 0xcu));
    r2 = (r2) + (0x1400u);
    r2 = (r2) + (0x1dcu);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r5 + 0xcu), r0);
    r4 = _cfg_rd32(r2);
    r0 = r4;
    r0 = __h18_call_00159f40(r0, r1, r2, r3);
L_00155e48:;
    _cfg_wr32((r4 + 0x20u), r6);
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155eb0; }
L_00155e5c:;
    r1 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00155e90; }
    r1 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((r4 + 0x28u), r0);
    r3 = r4;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x24u), r1);
    if (!Z) { _cfg_wr32((r1 + 0x28u), r3); }
    if (Z) { _cfg_wr32((r3 + 0x24u), r2); }
    if (Z) { _cfg_wr32((r5 + 0x4u), r4); }
    _cfg_wr32((r0 + 0x24u), r4);
    goto L_00155ec0;
L_00155e90:;
    r1 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_00155e5c; }
    _cfg_wr32((r0 + 0x28u), r4);
    _cfg_wr32((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x28u), r2);
    goto L_00155ebc;
L_00155eb0:;
    _cfg_wr32((r4 + 0x24u), r2);
    _cfg_wr32((r5 + 0x4u), r4);
    _cfg_wr32((r4 + 0x28u), r2);
L_00155ebc:;
    _cfg_wr32((r5 + 0x8u), r4);
L_00155ec0:;
    r0 = (r5) + (0x10u);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = 0x2u;
    r0 = __h18_call_0015a420(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r0 + 0x4u), r1);
    r0 = (r4) + (0x2cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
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
    return r0;
};

// DECOMP_FUNC(0x002961f8, 408)
extern "C" u32 __h18_lift_002961f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002961f8");
extern "C" u32 __h18_lift_002961f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0xcf00u);
    r4 = r0;
    r0 = _cfg_rd16s((r5 + 0xcau));
    sp = (sp) - (0x20u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16s((r5 + 0xc8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_00296388; }
    r0 = __h18_call_002b6e44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029626c; }
    r0 = __h18_call_00295e74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00296388; }
    r0 = __h18_call_001ab8d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (Z || (N != V)) { goto L_00296388; }
    r0 = __h18_call_00201458(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00296388; }
    r0 = _cfg_rd16s((r5 + 0xcau));
    r1 = _cfg_rd16s((r5 + 0xc8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00296388; }
    sp = (sp) + (0x20u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00295e48(r0, r1, r2, r3);
L_0029626c:;
    r2 = _cfg_rd16s((r5 + 0xc8u));
    r6 = (r4) + (0x3400u);
    r1 = (~(0x0u));
    r0 = 0x0u;
    r6 = (r6) + (0x16cu);
L_00296280:;
    r3 = (r4) + ((r0 << 1u));
    r3 = (r3) + (0xcf00u);
    r3 = _cfg_rd16s((r3 + 0x96u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { goto L_002962ac; }
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r6); }
    if (Z) { r1 = 0xc8u; }
    if (Z) { goto L_00296334; }
    goto L_002962b8;
L_002962ac:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    if (N != V) { goto L_00296280; }
L_002962b8:;
    r0 = (r1) - (0x1u);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd16((r4 + 0x46u));
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x8u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x46u));
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x10u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0xc9u;
L_00296334:;
    r0 = __h18_call_0027ea24(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0xc8u));
    r1 = 0x1u;
    r0 = (r0) + (0x1u);
    _cfg_wr16((r5 + 0xc8u), r0);
    r0 = r1;
    r0 = __h18_call_0027e9e4(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xcau));
    r1 = _cfg_rd16s((r5 + 0xc8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00296378; }
    r0 = (~(0x0u));
    r0 = __h18_call_0020146c(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_001ab8ec(r0, r1, r2, r3);
L_00296378:;
    sp = (sp) + (0x20u);
    r0 = 0x5au;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0020146c(r0, r1, r2, r3);
L_00296388:;
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

extern "C" u32 __h18_call_002af604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af604"); // 0x002af604
// DECOMP_FUNC(0x00150164, 444)
extern "C" u32 __h18_lift_00150164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00150164");
extern "C" u32 __h18_lift_00150164(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    r4 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r1 + 0x8u));
    r6 = _cfg_rd32((r2 + 0x20u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015030c; }
    r5 = _cfg_rd32((r2 + 0x24u));
    r10 = 0x0u;
L_00150188:;
    r12 = (r2) + (0x24u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) + (r5); }
    if (Z) { r12 = r10; }
    { u32 _a = (r12 + (r4 << 2u)); u32 _wb = (r12 + (r4 << 2u)); r7 = _cfg_rd32(_a); r12 = _wb; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) + (r7); }
    if (Z) { r12 = r10; }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z) { goto L_00150310; }
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    r6 = r1;
    r11 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001501e0; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0015030c; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0015030c; }
L_001501e0:;
    r0 = _cfg_rd32((r6 + 0xcu));
    r9 = (r4) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015030c; }
    r1 = (r9) + (0xcu);
    r3 = _cfg_rd32((r9 + 0x8u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r4 = (r9) + (0x4u);
    r0 = 0x1u;
    r3 = (r1) - (r3);
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_001502e8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1 << 1u); }
    if (Z) { r5 = 0x1u; }
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (N == V) { goto L_001502e8; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00150244; }
    r0 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_0015024c; }
L_00150244:;
    r0 = r10;
    goto L_00150300;
L_0015024c:;
    r0 = _cfg_rd32(r4);
    r1 = (r5 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0x4u);
    r8 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r7; }
    if (Z) { goto L_001502ac; }
L_00150280:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00150280; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) - (r1);
    r8 = _cfg_asr32(r0, 2u);
L_001502ac:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001502c8; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001502c8:;
    r0 = (r7) + ((r8 << 2u));
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0x4u), r7);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = r11;
L_001502e8:;
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r1, r6); }
    r1 = _cfg_rd32((r4 + 0x8u));
    r1 = (r1) + (0x4u);
    _cfg_wr32((r4 + 0x8u), r1);
L_00150300:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r9); }
    if (!Z) { _cfg_wr32((r6 + 0xcu), r0); }
L_0015030c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00150310:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00150188; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}
;

// DECOMP_FUNC(0x002d0204, 448)
extern "C" u32 __h18_lift_002d0204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d0204");
extern "C" u32 __h18_lift_002d0204(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r2 = 0x43dd68u;
    r0 = _cfg_rd16(r0);
    r1 = _cfg_rd16(r1);
    r4 = _cfg_rd32(r2);
    r0 = (r4) + ((r0 << 3u));
    r1 = (r4) + ((r1 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = (r1) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x390u));
    r1 = _cfg_rd32((r1 + 0x390u));
    r0 = (r0 << 17u);
    r8 = (r1 << 17u);
    r0 = (r0 >> 17u);
    r8 = (r8 >> 17u);
    r9 = r0;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r10);
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_002d02c0; }
    r0 = r9;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x2u));
    r2 = _cfg_rd8((r5 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002d02c0; }
    r0 = _cfg_rd8((r5 + 0x3u));
    r2 = _cfg_rd8((r1 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002d02c0; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_002d02c0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d0378; }
    r0 = _cfg_rd16(r6);
    r1 = _cfg_rd16(r7);
    r0 = (r4) + ((r0 << 3u));
    r1 = (r4) + ((r1 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = (r1) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x390u));
    r1 = _cfg_rd32((r1 + 0x390u));
    r0 = (r0 << 2u);
    r1 = (r1 << 2u);
    r0 = (r0 >> 17u);
    r4 = (r1 >> 17u);
    r5 = r4;
    r7 = r0;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r6);
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d0378; }
    r0 = r7;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x2u));
    r2 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002d0378; }
    r0 = _cfg_rd8((r4 + 0x3u));
    r2 = _cfg_rd8((r1 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002d0378; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_002d0378:;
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
};

// DECOMP_FUNC(0x0029fae8, 452)
extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);
extern "C" void ui_func_00296f18(volatile u8* axis, s32 start, s32 metadata);
extern "C" void ui_func_00296ef8(volatile u8* axis, u8 first, u8 second,
                                  u8 third, u8 fourth);
extern "C" void camp_func_003170a0(volatile u8* axis, u8 first, u8 second,
                                    u8 third, u8 fourth);

extern "C" u32 camp_func_0029fae8(volatile u8* cursor, s32 total_items,
                                   s32 visible_rows, s32 columns,
                                   s32 wrap_row, s32 repeat) {
    const bool use_wrap_ids = wrap_row != 0 && columns <= 1;
    if (total_items <= 0) {
        cursor[0x62] = 1;
        return 1;
    }

    if (columns == 1 && visible_rows > total_items) {
        visible_rows = total_items;
    }
    *reinterpret_cast<volatile s32*>(cursor + 0x50) = total_items;
    cursor[0x62] = 0;

    const u64 quotient_and_remainder = ui_func_002c615c(
        static_cast<u32>(total_items), static_cast<u32>(columns));
    const s32 quotient = static_cast<s32>(static_cast<u32>(quotient_and_remainder));
    const s32 remainder = static_cast<s32>(quotient_and_remainder >> 32);
    const s32 rows = quotient + (remainder > 0 ? 1 : 0);

    ui_func_00296f18(cursor, visible_rows, rows);
    ui_func_00296ef8(cursor, 6, 5, use_wrap_ids ? 3 : 32,
                     use_wrap_ids ? 4 : 32);
    if (repeat != 0) {
        camp_func_003170a0(cursor, 15, 14, use_wrap_ids ? 12 : 32,
                           use_wrap_ids ? 13 : 32);
    }

    volatile u8* const column_axis = cursor + 0x28;
    if (visible_rows == 1 && columns > 1) {
        if (columns > total_items) {
            columns = total_items;
        }
        ui_func_00296f18(column_axis, columns, total_items);
    } else {
        ui_func_00296f18(column_axis, columns, columns);
    }
    ui_func_00296ef8(column_axis, 3, 4, 32, 32);
    if (repeat != 0) {
        camp_func_003170a0(column_axis, 12, 13, 32, 32);
    }

    *reinterpret_cast<volatile u16*>(cursor + 0x5C) = 0;
    *reinterpret_cast<volatile u16*>(cursor + 0x5E) = 0;
    *reinterpret_cast<volatile s32*>(cursor + 0x14) = 1;
    *reinterpret_cast<volatile s32*>(column_axis + 0x14) = 1;
    return reinterpret_cast<u32>(column_axis);
}

// DECOMP_FUNC(0x002ff740, 488)
extern "C" u32 __h18_lift_002ff740(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ff740");
extern "C" u32 __h18_lift_002ff740(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0x8u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r6 = _cfg_rd32((sp + 0x8u));
    r0 = (r0) + (r6);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x34u; }
    if (Z || (N != V)) { goto L_002ff8b0; }
L_002ff784:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r6) + ((r6 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r6 << 6u));
    r5 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_002ff898; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002ff898; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { r0 = _cfg_rd16((r5 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (!Z) { goto L_002ff898; }
    r0 = _cfg_rd32((r5 + 0x278u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_002ff808; }
L_002ff7d4:;
    r0 = _cfg_rd32((r5 + 0x278u));
    r1 = (r8) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + r1));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ff7fc; }
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002ff900; }
L_002ff7fc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002ff7d4; }
L_002ff808:;
    r0 = _cfg_rd32((r5 + 0x27cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_002ff84c; }
L_002ff818:;
    r0 = _cfg_rd32((r5 + 0x27cu));
    r1 = (r8) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + r1));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ff840; }
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002ff900; }
L_002ff840:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002ff818; }
L_002ff84c:;
    r0 = _cfg_rd32((r5 + 0x284u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ff898; }
    r0 = _cfg_rd16((r5 + 0xceu));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
L_002ff868:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x3cu));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ff88c; }
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002ff900; }
L_002ff88c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002ff868; }
L_002ff898:;
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32(sp);
    r6 = (r6) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (N != V) { goto L_002ff784; }
L_002ff8b0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ff914; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ff914; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (!Z) { goto L_002ff914; }
    r0 = __h18_call_001d29c8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ff914; }
L_002ff900:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002ff914:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0027e668, 492)
extern "C" u32 __h18_lift_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e668");
extern "C" u32 __h18_lift_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r7 = r1;
    r9 = r2;
    r8 = r3;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e69c; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { goto L_0027e84c; }
    r0 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N == V) { goto L_0027e84c; }
L_0027e69c:;
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e834; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    if (!Z) { goto L_0027e6c4; }
    r1 = (r5) + (0x20u);
    r0 = (~(0x0u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    _cfg_wr32((r5 + 0x4u), r10);
L_0027e6c4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r4 = _cfg_rd32((r5 + 0x18u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0027e84c; }
    r0 = (r9) + ((r9 << 4u));
    r11 = (r0) + ((r9 << 6u));
    r0 = _cfg_rd32(sp);
    r10 = (r0) + (0x1fc0u);
L_0027e6f4:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_0027e838; }
    (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V); }
    if (Z) { goto L_0027e718; }
    (void)_cfg_sub_f(r7, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x5u, N, Z, C, V); }
    if (!Z) { goto L_0027e7ac; }
L_0027e718:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027e7ac; }
    r0 = r9;
    r0 = __h18_call_003bf798(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd8((r4 + 0x1u));
    r0 = _cfg_rd32(r10);
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    r0 = (r0) + ((r11 << 3u));
    if (!C) { switch (r2) { case 0u: goto L_0027e7ac; case 1u: goto L_0027e758; case 2u: goto L_0027e774; case 3u: goto L_0027e790; case 4u: goto L_0027e7a0; default: break; } }
    goto L_0027e7ac;
L_0027e758:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027e838; }
    r0 = _cfg_rd16((r0 + 0xceu));
    r1 = _cfg_rd16((r4 + 0x2u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0027e838; }
    goto L_0027e7ac;
L_0027e774:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e838; }
    r0 = _cfg_rd16((r0 + 0xceu));
    r1 = _cfg_rd16((r4 + 0x2u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0027e7ac; }
    goto L_0027e838;
L_0027e790:;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0027e838; }
    goto L_0027e7ac;
L_0027e7a0:;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_0027e838; }
L_0027e7ac:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027e800; }
    (void)_cfg_sub_f(r7, 0xau, N, Z, C, V);
    if (!C) { switch (r7) { case 0u: goto L_0027e7e8; case 1u: goto L_0027e800; case 2u: goto L_0027e800; case 3u: goto L_0027e800; case 4u: goto L_0027e800; case 5u: goto L_0027e7e8; case 6u: goto L_0027e7e8; case 7u: goto L_0027e7e8; case 8u: goto L_0027e7e8; case 9u: goto L_0027e7e8; default: break; } }
    goto L_0027e800;
L_0027e7e8:;
    r0 = _cfg_rd32(sp);
    r1 = (r0) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r2 = _cfg_rd32(r1);
    r2 = (r2) | (0x100000u);
    _cfg_wr32(r1, r2);
L_0027e800:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r4) + (0x4u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_0027e838; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027e830; }
    r1 = 0x0u;
    _cfg_wr32((r5 + 0x20u), r0);
    _cfg_wr8((r5 + 0x2cu), r1);
    _cfg_wr32((r5 + 0x24u), r7);
L_0027e830:;
    r0 = 0x1u;
L_0027e834:;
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
L_0027e838:;
    r0 = _cfg_rd32((r5 + 0x1cu));
    r6 = (r6) + (0x1u);
    r4 = (r4) + (0x24u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027e6f4; }
L_0027e84c:;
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
};

// DECOMP_FUNC(0x002c1830, 504)
extern "C" s32 ui_func_002b902c(u32 id);
extern "C" s32 ui_func_002bffbc(u32 id);
extern "C" u32 ui_func_002c17d4(u32 id);

using H2LogicalFallback = u32 (*)(u32);

extern "C" u32 camp_func_002c1830(u32 id, u32 mode) {
    u32 value = 0;
    if (mode == 0) {
        value = static_cast<u32>(ui_func_002b902c(id));
    } else if (mode == 1) {
        value = static_cast<u32>(ui_func_002bffbc(id));
    } else if (mode == 2) {
        value = ui_func_002c17d4(id);
    } else {
        return 0;
    }
    if (value != 0) {
        return value;
    }

    const u32 fallback_code = static_cast<u32>(id == 0)
                            + (static_cast<u32>(id == 1) << 1)
                            + static_cast<u32>(id == 7) * 6u
                            + static_cast<u32>(id == 8) * 5u
                            + static_cast<u32>(id == 9) * 3u
                            + static_cast<u32>(id == 10) * 4u;
    const u32 secondary_id = id >= 3 && id <= 6 ? id + 9u : 0u;

    if (secondary_id != 0) {
        if (mode == 0) {
            value = static_cast<u32>(ui_func_002b902c(secondary_id));
        } else if (mode == 1) {
            value = static_cast<u32>(ui_func_002bffbc(secondary_id));
        } else {
            value = ui_func_002c17d4(secondary_id);
        }
        if (value != 0) {
            return value;
        }
    }
    if (fallback_code == 0) {
        return 0;
    }

    const u32 fallback_address = mode == 0 ? 0x00125C10u
                              : mode == 1 ? 0x00124FA8u
                                          : 0x00124F0Cu;
    return reinterpret_cast<H2LogicalFallback>(fallback_address)(fallback_code);
}


// DECOMP_FUNC(0x0014056c, 524)
extern "C" u32 __h18_lift_0014056c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014056c");
extern "C" u32 __h18_lift_0014056c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x3cu);
    r6 = r0;
    r4 = r1;
    r9 = r2;
    r8 = _cfg_rd32((sp + 0x60u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r7 = r3;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    _cfg_logic_f((r7) & (0x4u), N, Z);
    r5 = r0;
    r11 = 0x0u;
    if (Z) { goto L_001405c0; }
    r3 = r8;
    r2 = r9;
    r1 = r5;
    r0 = r6;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002ac8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001406f8; }
L_001405c0:;
    _cfg_logic_f((r7) & (0x8u), N, Z);
    if (Z) { goto L_0014076c; }
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x1u;
    if (Z) { goto L_00140700; }
    r1 = r0;
    r0 = (sp) + (0x2cu);
    r0 = __h18_call_002ac880(r0, r1, r2, r3);
    r0 = (sp) + (0x2cu);
    /* nop */
    r0 = __h18_call_002ac864(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop */
    if (Z) { goto L_001406f4; }
    r0 = _cfg_rd32(r5);
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0014076c; }
L_0014061c:;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { goto L_001406f4; }
    r0 = (r5) + ((r4 << 3u));
    r0 = _cfg_add_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_001406f4; }
    { u32 _a = r0; r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
    r1 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr8((sp + 0x20u), r1);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = (sp) + (0x18u);
    r1 = r10;
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001406f4; }
    r0 = _cfg_rd8((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00140698; }
    r3 = r9;
    r2 = r11;
    r1 = r10;
    r0 = r6;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_0014c168(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001406f4; }
    goto L_001406e0;
L_00140698:;
    r1 = r10;
    _cfg_logic_f((r7) & (0x8u), N, Z);
    r11 = r6;
    r10 = r8;
    _cfg_wr32((sp + 0x10u), r9);
    if (Z) { goto L_001406e0; }
    r0 = _cfg_rd32((r11 + 0x4u));
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r0;
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((sp + 0x10u));
    r3 = r10;
    r0 = r11;
    r0 = __h18_call_002ac8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001406f4; }
L_001406e0:;
    r0 = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_0014061c; }
    goto L_0014076c;
L_001406f4:;
    r0 = 0x0u;
L_001406f8:;
    sp = (sp) + (0x3cu);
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
L_00140700:;
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = r4;
    r0 = __h18_call_001522dc(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(r0);
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0014076c; }
L_00140720:;
    r0 = (r5) + ((r4 << 2u));
    _cfg_logic_f((r7) & (0x8u), N, Z);
    r1 = _cfg_rd32((r0 + 0x4u));
    if (Z) { goto L_0014075c; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r1 = r0;
    r3 = r8;
    r2 = r9;
    r0 = r6;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002ac8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001406f8; }
L_0014075c:;
    r0 = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_00140720; }
L_0014076c:;
    sp = (sp) + (0x3cu);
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
    return r0;
};

// DECOMP_FUNC(0x00237c74, 544)
extern "C" u32 __h18_lift_00237c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237c74");
extern "C" u32 __h18_lift_00237c74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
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
    sp = (sp) - (0xcu);
    r1 = 0x2u;
    r7 = r2;
    r9 = r0;
    r8 = r3;
    r5 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z) { goto L_00237e80; }
    r1 = _cfg_add_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_00237cbc; }
    _cfg_wr32((r1 + 0x8u), r4);
    _cfg_wr32(r1, r1);
    _cfg_wr32((r1 + 0xcu), r4);
    _cfg_wr32((r1 + 0x4u), r1);
L_00237cbc:;
    r1 = _cfg_rd32(r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32(r0);
    r5 = r0;
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = _cfg_rd32((r9 + 0x10u));
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = _cfg_rd32((r9 + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00237e80; }
    r1 = _cfg_add_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r1, r4); }
    if (!Z) { _cfg_wr32((r1 + 0x4u), r4); }
    r2 = _cfg_rd32(r9);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r9);
    }
    _cfg_wr32(r9, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = _cfg_rd32(r7);
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = _cfg_rd32(r8);
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r0 + 0xcu)); }
    if (Z) { goto L_00237e74; }
    goto L_00237e64;
L_00237d38:;
    r1 = _cfg_rd32((r6 + 0x8u));
    r4 = _cfg_rd32((r9 + 0x4u));
    r0 = r9;
    r2 = 0x0u;
L_00237d48:;
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_00237d60; }
    r3 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { goto L_00237d48; }
L_00237d60:;
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (Z) { goto L_00237dcc; }
    r0 = _cfg_rd32((r5 + 0x10u));
    r10 = (r5) + (0x8u);
    r1 = 0x2u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r11 = r0; _cfg_logic_f(r11, N, Z);
    /* nop/hint */
    if (Z) { goto L_00237e88; }
    r0 = _cfg_add_f(r11, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00237f10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r10);
    r2 = sp;
    r1 = (r6) + (0x8u);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    _cfg_wr32(r10, r11);
    r0 = _cfg_rd32(r11);
    _cfg_wr32((r0 + 0x4u), r11);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((r9 + 0x10u));
    r0 = (r11) + (0x8u);
    r0 = __h18_call_003f73b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00237e80; }
    goto L_00237e60;
L_00237dcc:;
    _cfg_wr32((sp + 0x4u), r2);
    r0 = _cfg_rd32((r6 + 0x8u));
    r3 = sp;
    r2 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(r8);
    r1 = (sp) + (0x4u);
    _cfg_wr32(sp, r0);
    r0 = r9;
    r0 = __h18_lift_00237c74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00237e80; }
    r0 = _cfg_rd32((r5 + 0x10u));
    r4 = (r5) + (0x8u);
    r1 = 0x2u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r10 = r0; _cfg_logic_f(r10, N, Z);
    /* nop/hint */
    if (Z) { goto L_00237e88; }
    r0 = _cfg_add_f(r10, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00237f10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r2 = sp;
    r1 = (r6) + (0x8u);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32(r4, r10);
    r0 = _cfg_rd32(r10);
    _cfg_wr32((r0 + 0x4u), r10);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((r9 + 0x10u));
    r0 = (r10) + (0x8u);
    r0 = __h18_call_003f73b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00237e80; }
L_00237e60:;
    r6 = _cfg_rd32((r6 + 0x4u));
L_00237e64:;
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x8u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_00237d38; }
L_00237e74:;
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32(r0, r5);
    r0 = 0x1u;
L_00237e80:;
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
L_00237e88:;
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
};

// DECOMP_FUNC(0x0016c490, 576)
extern "C" u32 __h18_lift_0016c490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c490");
extern "C" u32 __h18_lift_0016c490(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r0 = __h18_call_0016e47c(r0, r1, r2, r3);
    r5 = r6;
    r0 = __h18_call_0016e47c(r0, r1, r2, r3);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (r7);
    r6 = (r6) + (r8);
L_0016c4b0:;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = (r5) + ((r11 << 1u));
    r7 = (r7) & (0x7u);
    r8 = (r6) & (0x1u);
    r7 = (r7) + ((r8 << 3u));
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_asr32(r6, 1u);
    r0 = (r0) + (r11);
    r0 = (r0) + ((r8 << 10u));
    r0 = (r0) + (_cfg_asr32(r5, 1u));
    r1 = (r1) + (r11);
    r2 = _cfg_rd32((sp + 0x18u));
    r3 = (0x16c4f8u) - (0xe8u);
    lr = (0x16c4fcu) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_00170e20(r0, r1, r2, r3); case 1u: return __h18_call_00170ecc(r0, r1, r2, r3); case 2u: return __h18_call_00171058(r0, r1, r2, r3); case 3u: return __h18_call_00171198(r0, r1, r2, r3); case 4u: return __h18_call_001713ac(r0, r1, r2, r3); case 5u: return __h18_call_001714ec(r0, r1, r2, r3); case 6u: return __h18_call_001716f0(r0, r1, r2, r3); case 7u: return __h18_call_00171820(r0, r1, r2, r3); case 8u: return __h18_call_00170e3c(r0, r1, r2, r3); case 9u: return __h18_call_00170f24(r0, r1, r2, r3); case 10u: return __h18_call_0017109c(r0, r1, r2, r3); case 11u: return __h18_call_00171214(r0, r1, r2, r3); case 12u: return __h18_call_001713f0(r0, r1, r2, r3); case 13u: return __h18_call_00171564(r0, r1, r2, r3); case 14u: return __h18_call_00171730(r0, r1, r2, r3); case 15u: return __h18_call_0017187c(r0, r1, r2, r3); case 16u: return __h18_call_00171978(r0, r1, r2, r3); case 17u: return __h18_call_001719fc(r0, r1, r2, r3); case 18u: return __h18_call_00171b04(r0, r1, r2, r3); case 19u: return __h18_call_00171be0(r0, r1, r2, r3); case 20u: return __h18_call_00171d30(r0, r1, r2, r3); case 21u: return __h18_call_00171e04(r0, r1, r2, r3); case 22u: return __h18_call_00171f44(r0, r1, r2, r3); case 23u: return __h18_call_00172010(r0, r1, r2, r3); case 24u: return __h18_call_00171994(r0, r1, r2, r3); case 25u: return __h18_call_00171a3c(r0, r1, r2, r3); case 26u: return __h18_call_00171b38(r0, r1, r2, r3); case 27u: return __h18_call_00171c34(r0, r1, r2, r3); case 28u: return __h18_call_00171d60(r0, r1, r2, r3); case 29u: return __h18_call_00171e54(r0, r1, r2, r3); case 30u: return __h18_call_00171f74(r0, r1, r2, r3); case 31u: return __h18_call_00172054(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0x24u));
    r8 = _cfg_asr32(r6, 2u);
    r0 = (r0) + ((r11 >> 1u));
    r0 = (r0) + ((r8 << 10u));
    r0 = (r0) + (_cfg_asr32(r5, 2u));
    r1 = (r1) + ((r11 >> 1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r3 = (0x16c538u) - (0xe8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x7u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 3u));
    lr = (0x16c554u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_001719b8(r0, r1, r2, r3); case 1u: return __h18_call_00171a3c(r0, r1, r2, r3); case 2u: return __h18_call_00171b44(r0, r1, r2, r3); case 3u: return __h18_call_00171c20(r0, r1, r2, r3); case 4u: return __h18_call_00171d70(r0, r1, r2, r3); case 5u: return __h18_call_00171e44(r0, r1, r2, r3); case 6u: return __h18_call_00171f84(r0, r1, r2, r3); case 7u: return __h18_call_00172050(r0, r1, r2, r3); case 8u: return __h18_call_001719d4(r0, r1, r2, r3); case 9u: return __h18_call_00171a7c(r0, r1, r2, r3); case 10u: return __h18_call_00171b78(r0, r1, r2, r3); case 11u: return __h18_call_00171c74(r0, r1, r2, r3); case 12u: return __h18_call_00171da0(r0, r1, r2, r3); case 13u: return __h18_call_00171e94(r0, r1, r2, r3); case 14u: return __h18_call_00171fb4(r0, r1, r2, r3); case 15u: return __h18_call_00172094(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x200u);
    r1 = (r1) - ((r2 << 10u));
    r1 = (r1) + (0x200u);
    r3 = (0x16c578u) - (0x128u);
    lr = (0x16c57cu) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_001719b8(r0, r1, r2, r3); case 1u: return __h18_call_00171a3c(r0, r1, r2, r3); case 2u: return __h18_call_00171b44(r0, r1, r2, r3); case 3u: return __h18_call_00171c20(r0, r1, r2, r3); case 4u: return __h18_call_00171d70(r0, r1, r2, r3); case 5u: return __h18_call_00171e44(r0, r1, r2, r3); case 6u: return __h18_call_00171f84(r0, r1, r2, r3); case 7u: return __h18_call_00172050(r0, r1, r2, r3); case 8u: return __h18_call_001719d4(r0, r1, r2, r3); case 9u: return __h18_call_00171a7c(r0, r1, r2, r3); case 10u: return __h18_call_00171b78(r0, r1, r2, r3); case 11u: return __h18_call_00171c74(r0, r1, r2, r3); case 12u: return __h18_call_00171da0(r0, r1, r2, r3); case 13u: return __h18_call_00171e94(r0, r1, r2, r3); case 14u: return __h18_call_00171fb4(r0, r1, r2, r3); case 15u: return __h18_call_00172094(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r5 = _cfg_rd32(sp + 20u);
    r6 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { _cfg_wr32(r6, r0); r6 = (r6 - (r3 << 6u)); }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x707u); }
    if (Z) { { u32 _b = r9; _cfg_wr32(_b - 16u, r0); _cfg_wr32(_b - 12u, r3); _cfg_wr32(_b - 8u, r8); _cfg_wr32(_b - 4u, r11); } }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, ((r0 & 0xFFu) >= 32u ? 31u : (r0 & 0xFFu)))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r12 << 1u)); }
    if (Z) { r0 = (r0) & ((r4 >> 1u)); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r12); }
    if (Z) { r1 = (r0) & (_cfg_asr32(r0, 14u)); }
    if (Z) { r1 = (r0) & ((r4 << 16u)); }
    if (Z) { { u32 _a = r0; u32 _wb = (r0 - r4); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); r0 = _wb; } }
    if (Z) { { u32 _a = r0; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); } r0 = (r0 - r0); }
    if (Z) { _cfg_wr32((r4 - 0x301u), r0); }
    if (Z) { _cfg_wr32((r5 - 0x606u), r0); }
    if (Z) { r0 = (r0) & ((r3 << 8u)); }
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    lr = (0x16c60cu) + (0xcu);
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    goto L_0016c4b0;
    r0 = __h18_call_0016dea0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_lift_0016c490(r0, r1, r2, r3);
    r0 = __h18_call_0016dea0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_lift_0016c490(r0, r1, r2, r3);
    r0 = __h18_call_0016dea0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_lift_0016c490(r0, r1, r2, r3);
    r0 = __h18_call_0016dea0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_lift_0016c490(r0, r1, r2, r3);
    r0 = __h18_call_0016dea0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_lift_0016c490(r0, r1, r2, r3);
    r0 = __h18_call_0016dea0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016ceb4(r0, r1, r2, r3);
    r11 = (r11) + (0x2000u);
    r0 = __h18_call_0016ceb4(r0, r1, r2, r3);
    r11 = (r11) - (0x2000u);
    r0 = __h18_call_0016dea0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016c938(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_0016c938(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    r0 = __h18_call_0016dea0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00172a90, 576)
extern "C" u32 __h18_lift_00172a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172a90");
extern "C" u32 __h18_lift_00172a90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r0 = __h18_call_00174a7c(r0, r1, r2, r3);
    r5 = r6;
    r0 = __h18_call_00174a7c(r0, r1, r2, r3);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (r7);
    r6 = (r6) + (r8);
L_00172ab0:;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = (r5) + ((r11 << 1u));
    r7 = (r7) & (0x7u);
    r8 = (r6) & (0x1u);
    r7 = (r7) + ((r8 << 3u));
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_asr32(r6, 1u);
    r0 = (r0) + (r11);
    r0 = (r0) + ((r8 << 8u));
    r0 = (r0) + (_cfg_asr32(r5, 1u));
    r1 = (r1) + (r11);
    r2 = _cfg_rd32((sp + 0x18u));
    r3 = (0x172af8u) - (0xe8u);
    lr = (0x172afcu) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_00177420(r0, r1, r2, r3); case 1u: return __h18_call_001774cc(r0, r1, r2, r3); case 2u: return __h18_call_00177658(r0, r1, r2, r3); case 3u: return __h18_call_00177798(r0, r1, r2, r3); case 4u: return __h18_call_001779ac(r0, r1, r2, r3); case 5u: return __h18_call_00177aec(r0, r1, r2, r3); case 6u: return __h18_call_00177cf0(r0, r1, r2, r3); case 7u: return __h18_call_00177e20(r0, r1, r2, r3); case 8u: return __h18_call_0017743c(r0, r1, r2, r3); case 9u: return __h18_call_00177524(r0, r1, r2, r3); case 10u: return __h18_call_0017769c(r0, r1, r2, r3); case 11u: return __h18_call_00177814(r0, r1, r2, r3); case 12u: return __h18_call_001779f0(r0, r1, r2, r3); case 13u: return __h18_call_00177b64(r0, r1, r2, r3); case 14u: return __h18_call_00177d30(r0, r1, r2, r3); case 15u: return __h18_call_00177e7c(r0, r1, r2, r3); case 16u: return __h18_call_00177f78(r0, r1, r2, r3); case 17u: return __h18_call_00177ffc(r0, r1, r2, r3); case 18u: return __h18_call_00178104(r0, r1, r2, r3); case 19u: return __h18_call_001781e0(r0, r1, r2, r3); case 20u: return __h18_call_00178330(r0, r1, r2, r3); case 21u: return __h18_call_00178404(r0, r1, r2, r3); case 22u: return __h18_call_00178544(r0, r1, r2, r3); case 23u: return __h18_call_00178610(r0, r1, r2, r3); case 24u: return __h18_call_00177f94(r0, r1, r2, r3); case 25u: return __h18_call_0017803c(r0, r1, r2, r3); case 26u: return __h18_call_00178138(r0, r1, r2, r3); case 27u: return __h18_call_00178234(r0, r1, r2, r3); case 28u: return __h18_call_00178360(r0, r1, r2, r3); case 29u: return __h18_call_00178454(r0, r1, r2, r3); case 30u: return __h18_call_00178574(r0, r1, r2, r3); case 31u: return __h18_call_00178654(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0x24u));
    r8 = _cfg_asr32(r6, 2u);
    r0 = (r0) + ((r11 >> 1u));
    r0 = (r0) + ((r8 << 8u));
    r0 = (r0) + (_cfg_asr32(r5, 2u));
    r1 = (r1) + ((r11 >> 1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r3 = (0x172b38u) - (0xe8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x7u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 3u));
    lr = (0x172b54u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00177fb8(r0, r1, r2, r3); case 1u: return __h18_call_0017803c(r0, r1, r2, r3); case 2u: return __h18_call_00178144(r0, r1, r2, r3); case 3u: return __h18_call_00178220(r0, r1, r2, r3); case 4u: return __h18_call_00178370(r0, r1, r2, r3); case 5u: return __h18_call_00178444(r0, r1, r2, r3); case 6u: return __h18_call_00178584(r0, r1, r2, r3); case 7u: return __h18_call_00178650(r0, r1, r2, r3); case 8u: return __h18_call_00177fd4(r0, r1, r2, r3); case 9u: return __h18_call_0017807c(r0, r1, r2, r3); case 10u: return __h18_call_00178178(r0, r1, r2, r3); case 11u: return __h18_call_00178274(r0, r1, r2, r3); case 12u: return __h18_call_001783a0(r0, r1, r2, r3); case 13u: return __h18_call_00178494(r0, r1, r2, r3); case 14u: return __h18_call_001785b4(r0, r1, r2, r3); case 15u: return __h18_call_00178694(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x80u);
    r1 = (r1) - ((r2 << 8u));
    r1 = (r1) + (0x80u);
    r3 = (0x172b78u) - (0x128u);
    lr = (0x172b7cu) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00177fb8(r0, r1, r2, r3); case 1u: return __h18_call_0017803c(r0, r1, r2, r3); case 2u: return __h18_call_00178144(r0, r1, r2, r3); case 3u: return __h18_call_00178220(r0, r1, r2, r3); case 4u: return __h18_call_00178370(r0, r1, r2, r3); case 5u: return __h18_call_00178444(r0, r1, r2, r3); case 6u: return __h18_call_00178584(r0, r1, r2, r3); case 7u: return __h18_call_00178650(r0, r1, r2, r3); case 8u: return __h18_call_00177fd4(r0, r1, r2, r3); case 9u: return __h18_call_0017807c(r0, r1, r2, r3); case 10u: return __h18_call_00178178(r0, r1, r2, r3); case 11u: return __h18_call_00178274(r0, r1, r2, r3); case 12u: return __h18_call_001783a0(r0, r1, r2, r3); case 13u: return __h18_call_00178494(r0, r1, r2, r3); case 14u: return __h18_call_001785b4(r0, r1, r2, r3); case 15u: return __h18_call_00178694(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r5 = _cfg_rd32(sp + 20u);
    r6 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { _cfg_wr32(r6, r0); r6 = (r6 - (r3 << 6u)); }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x707u); }
    if (Z) { { u32 _b = r9; _cfg_wr32(_b - 16u, r0); _cfg_wr32(_b - 12u, r3); _cfg_wr32(_b - 8u, r8); _cfg_wr32(_b - 4u, r11); } }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, ((r0 & 0xFFu) >= 32u ? 31u : (r0 & 0xFFu)))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r12 << 1u)); }
    if (Z) { r0 = (r0) & ((r4 >> 1u)); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r12); }
    if (Z) { r1 = (r0) & (_cfg_asr32(r0, 14u)); }
    if (Z) { r1 = (r0) & ((r4 << 16u)); }
    if (Z) { { u32 _a = r0; u32 _wb = (r0 - r4); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); r0 = _wb; } }
    if (Z) { { u32 _a = r0; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); } r0 = (r0 - r0); }
    if (Z) { _cfg_wr32((r4 - 0x301u), r0); }
    if (Z) { _cfg_wr32((r5 - 0x606u), r0); }
    if (Z) { r0 = (r0) & ((r3 << 8u)); }
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    lr = (0x172c0cu) + (0xcu);
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    goto L_00172ab0;
    r0 = __h18_call_001744a0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_lift_00172a90(r0, r1, r2, r3);
    r0 = __h18_call_001744a0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_lift_00172a90(r0, r1, r2, r3);
    r0 = __h18_call_001744a0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_lift_00172a90(r0, r1, r2, r3);
    r0 = __h18_call_001744a0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_lift_00172a90(r0, r1, r2, r3);
    r0 = __h18_call_001744a0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_lift_00172a90(r0, r1, r2, r3);
    r0 = __h18_call_001744a0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_001734b4(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_001734b4(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    r0 = __h18_call_001744a0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00172f38(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_00172f38(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    r0 = __h18_call_001744a0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00179090, 576)
extern "C" u32 __h18_lift_00179090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179090");
extern "C" u32 __h18_lift_00179090(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r0 = __h18_call_0017b07c(r0, r1, r2, r3);
    r5 = r6;
    r0 = __h18_call_0017b07c(r0, r1, r2, r3);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (r7);
    r6 = (r6) + (r8);
L_001790b0:;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = (r5) + ((r11 << 1u));
    r7 = (r7) & (0x7u);
    r8 = (r6) & (0x1u);
    r7 = (r7) + ((r8 << 3u));
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_asr32(r6, 1u);
    r0 = (r0) + (r11);
    r0 = (r0) + ((r8 << 9u));
    r0 = (r0) + (_cfg_asr32(r5, 1u));
    r1 = (r1) + (r11);
    r2 = _cfg_rd32((sp + 0x18u));
    r3 = (0x1790f8u) - (0xe8u);
    lr = (0x1790fcu) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_0017da20(r0, r1, r2, r3); case 1u: return __h18_call_0017dacc(r0, r1, r2, r3); case 2u: return __h18_call_0017dc58(r0, r1, r2, r3); case 3u: return __h18_call_0017dd98(r0, r1, r2, r3); case 4u: return __h18_call_0017dfac(r0, r1, r2, r3); case 5u: return __h18_call_0017e0ec(r0, r1, r2, r3); case 6u: return __h18_call_0017e2f0(r0, r1, r2, r3); case 7u: return __h18_call_0017e420(r0, r1, r2, r3); case 8u: return __h18_call_0017da3c(r0, r1, r2, r3); case 9u: return __h18_call_0017db24(r0, r1, r2, r3); case 10u: return __h18_call_0017dc9c(r0, r1, r2, r3); case 11u: return __h18_call_0017de14(r0, r1, r2, r3); case 12u: return __h18_call_0017dff0(r0, r1, r2, r3); case 13u: return __h18_call_0017e164(r0, r1, r2, r3); case 14u: return __h18_call_0017e330(r0, r1, r2, r3); case 15u: return __h18_call_0017e47c(r0, r1, r2, r3); case 16u: return __h18_call_0017e578(r0, r1, r2, r3); case 17u: return __h18_call_0017e5fc(r0, r1, r2, r3); case 18u: return __h18_call_0017e704(r0, r1, r2, r3); case 19u: return __h18_call_0017e7e0(r0, r1, r2, r3); case 20u: return __h18_call_0017e930(r0, r1, r2, r3); case 21u: return __h18_call_0017ea04(r0, r1, r2, r3); case 22u: return __h18_call_0017eb44(r0, r1, r2, r3); case 23u: return __h18_call_0017ec10(r0, r1, r2, r3); case 24u: return __h18_call_0017e594(r0, r1, r2, r3); case 25u: return __h18_call_0017e63c(r0, r1, r2, r3); case 26u: return __h18_call_0017e738(r0, r1, r2, r3); case 27u: return __h18_call_0017e834(r0, r1, r2, r3); case 28u: return __h18_call_0017e960(r0, r1, r2, r3); case 29u: return __h18_call_0017ea54(r0, r1, r2, r3); case 30u: return __h18_call_0017eb74(r0, r1, r2, r3); case 31u: return __h18_call_0017ec54(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0x24u));
    r8 = _cfg_asr32(r6, 2u);
    r0 = (r0) + ((r11 >> 1u));
    r0 = (r0) + ((r8 << 9u));
    r0 = (r0) + (_cfg_asr32(r5, 2u));
    r1 = (r1) + ((r11 >> 1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r3 = (0x179138u) - (0xe8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x7u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 3u));
    lr = (0x179154u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_0017e5b8(r0, r1, r2, r3); case 1u: return __h18_call_0017e63c(r0, r1, r2, r3); case 2u: return __h18_call_0017e744(r0, r1, r2, r3); case 3u: return __h18_call_0017e820(r0, r1, r2, r3); case 4u: return __h18_call_0017e970(r0, r1, r2, r3); case 5u: return __h18_call_0017ea44(r0, r1, r2, r3); case 6u: return __h18_call_0017eb84(r0, r1, r2, r3); case 7u: return __h18_call_0017ec50(r0, r1, r2, r3); case 8u: return __h18_call_0017e5d4(r0, r1, r2, r3); case 9u: return __h18_call_0017e67c(r0, r1, r2, r3); case 10u: return __h18_call_0017e778(r0, r1, r2, r3); case 11u: return __h18_call_0017e874(r0, r1, r2, r3); case 12u: return __h18_call_0017e9a0(r0, r1, r2, r3); case 13u: return __h18_call_0017ea94(r0, r1, r2, r3); case 14u: return __h18_call_0017ebb4(r0, r1, r2, r3); case 15u: return __h18_call_0017ec94(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x100u);
    r1 = (r1) - ((r2 << 9u));
    r1 = (r1) + (0x100u);
    r3 = (0x179178u) - (0x128u);
    lr = (0x17917cu) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_0017e5b8(r0, r1, r2, r3); case 1u: return __h18_call_0017e63c(r0, r1, r2, r3); case 2u: return __h18_call_0017e744(r0, r1, r2, r3); case 3u: return __h18_call_0017e820(r0, r1, r2, r3); case 4u: return __h18_call_0017e970(r0, r1, r2, r3); case 5u: return __h18_call_0017ea44(r0, r1, r2, r3); case 6u: return __h18_call_0017eb84(r0, r1, r2, r3); case 7u: return __h18_call_0017ec50(r0, r1, r2, r3); case 8u: return __h18_call_0017e5d4(r0, r1, r2, r3); case 9u: return __h18_call_0017e67c(r0, r1, r2, r3); case 10u: return __h18_call_0017e778(r0, r1, r2, r3); case 11u: return __h18_call_0017e874(r0, r1, r2, r3); case 12u: return __h18_call_0017e9a0(r0, r1, r2, r3); case 13u: return __h18_call_0017ea94(r0, r1, r2, r3); case 14u: return __h18_call_0017ebb4(r0, r1, r2, r3); case 15u: return __h18_call_0017ec94(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r5 = _cfg_rd32(sp + 20u);
    r6 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { _cfg_wr32(r6, r0); r6 = (r6 - (r3 << 6u)); }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x707u); }
    if (Z) { { u32 _b = r9; _cfg_wr32(_b - 16u, r0); _cfg_wr32(_b - 12u, r3); _cfg_wr32(_b - 8u, r8); _cfg_wr32(_b - 4u, r11); } }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, ((r0 & 0xFFu) >= 32u ? 31u : (r0 & 0xFFu)))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r12 << 1u)); }
    if (Z) { r0 = (r0) & ((r4 >> 1u)); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r12); }
    if (Z) { r1 = (r0) & (_cfg_asr32(r0, 14u)); }
    if (Z) { r1 = (r0) & ((r4 << 16u)); }
    if (Z) { { u32 _a = r0; u32 _wb = (r0 - r4); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); r0 = _wb; } }
    if (Z) { { u32 _a = r0; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); } r0 = (r0 - r0); }
    if (Z) { _cfg_wr32((r4 - 0x301u), r0); }
    if (Z) { _cfg_wr32((r5 - 0x606u), r0); }
    if (Z) { r0 = (r0) & ((r3 << 8u)); }
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    lr = (0x17920cu) + (0xcu);
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    goto L_001790b0;
    r0 = __h18_call_0017aaa0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_lift_00179090(r0, r1, r2, r3);
    r0 = __h18_call_0017aaa0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_lift_00179090(r0, r1, r2, r3);
    r0 = __h18_call_0017aaa0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_lift_00179090(r0, r1, r2, r3);
    r0 = __h18_call_0017aaa0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_lift_00179090(r0, r1, r2, r3);
    r0 = __h18_call_0017aaa0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_lift_00179090(r0, r1, r2, r3);
    r0 = __h18_call_0017aaa0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00179ab4(r0, r1, r2, r3);
    r11 = (r11) + (0x1000u);
    r0 = __h18_call_00179ab4(r0, r1, r2, r3);
    r11 = (r11) - (0x1000u);
    r0 = __h18_call_0017aaa0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00179538(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_00179538(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    r0 = __h18_call_0017aaa0(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021813c, 584)
extern "C" u32 __h18_lift_0021813c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0021813c");
extern "C" u32 __h18_lift_0021813c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r4 = r0;
    r9 = 0x0u;
    r6 = _cfg_rd32((sp + 0x30u));
    r0 = r1;
    r10 = r2;
    r5 = r3;
    r3 = r6;
    r2 = (sp) + (0xcu);
    r1 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x8u), r9);
    _cfg_wr32((sp + 0xcu), r9);
    r0 = __h18_call_00224bf4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002182f4; }
    r8 = (r4) + (0x3000u);
    r7 = 0x0u;
    r1 = _cfg_rd32((r8 + 0x48u));
    r0 = r7;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002181a8; }
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
L_002181a8:;
    r6 = (r5) + (r0);
    r0 = 0x35u;
    r3 = (r10) + (r7);
    _cfg_wr32((sp + 0x4u), r0);
    r7 = r3;
    r2 = 0xdeu;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x48u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002182ac; }
    r0 = (r4) + (0xacu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop */
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r8 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r8);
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
    if (Z) { goto L_0021823c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r9);
L_0021823c:;
    r0 = 0x36u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r7;
    r2 = 0xdeu;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = _cfg_rd32(r8);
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
    if (Z) { goto L_002182a4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r9);
L_002182a4:;
    s[0] = 0x3f800000u;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_002182ac:;
    r0 = 0x37u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((sp + 0xcu));
    r3 = r10;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x38u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((sp + 0x8u));
    r3 = r7;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
L_002182f4:;
    r0 = 0x2cu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r10;
    r2 = 0xddu;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x2du;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((sp + 0xcu));
    r3 = r10;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x2eu;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((sp + 0x8u));
    r3 = r10;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
    return r0;
};

// DECOMP_FUNC(0x0012ea84, 600)
extern "C" u32 __h18_lift_0012ea84(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0012ea84");
extern "C" u32 __h18_lift_0012ea84(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x8u);
    r8 = r2;
    r2 = (sp) + (0x20u);
    r12 = _cfg_rd32(r0);
    r4 = r0;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r7 = r1;
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x29cu);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r1 + 0xb4u));
    r5 = (r0) & (0xffu); _cfg_logic_f(r5, N, Z);
    if (!Z) { (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_0012eaf0; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r2) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0x10u);
    _cfg_wr32(r4, r0);
L_0012eaf0:;
    r0 = _cfg_rd32((r7 + 0xb8u));
    r6 = (r0) & (0xffu); _cfg_logic_f(r6, N, Z);
    if (!Z) { (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_0012eb24; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r4);
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0x20u);
    _cfg_wr32(r4, r0);
L_0012eb24:;
    r2 = r8;
    r1 = r7;
    r0 = r4;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002b4454(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0xc8u);
    _cfg_wr32(r4, r0);
    if (Z) { goto L_0012eb74; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0012eb90; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0012ebcc; }
    goto L_0012ebb0;
L_0012eb74:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (r1);
    r1 = (r1) - (0x1u);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0x18u);
    goto L_0012eba8;
L_0012eb90:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (r1);
    r1 = (r1) - (0x1u);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0x20u);
L_0012eba8:;
    _cfg_wr32(r4, r0);
    goto L_0012ebcc;
L_0012ebb0:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (r1);
    r1 = (r1) - (0x1u);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0x14u);
    _cfg_wr32(r4, r0);
L_0012ebcc:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012ebe8; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_0012ec08; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0012ec4c; }
    goto L_0012ec2c;
L_0012ebe8:;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0x14u);
    goto L_0012ec24;
L_0012ec08:;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0x1cu);
L_0012ec24:;
    _cfg_wr32(r4, r0);
    goto L_0012ec4c;
L_0012ec2c:;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0x1cu);
    _cfg_wr32(r4, r0);
L_0012ec4c:;
    r0 = (r8 << 16u);
    r0 = _cfg_asr32(r0, 24u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r7 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0012ecd4; }
    r1 = 0x0u;
    r0 = (r0) & ~(0xffu);
    r2 = (r0) | (r1);
    { u32 _a = (r7 + 0x2cu); u32 _wb = (r7 + 0x2cu); r0 = _cfg_rd32(_a); r7 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r7); }
    if (Z) { r0 = r1; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_0012ec98; }
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r3 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (r0); }
L_0012ec98:;
    r2 = (r2) & ~(0xffu);
    r3 = (r2) | (0x1u);
    r2 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r4);
    r0 = r4;
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x68u);
    _cfg_wr32(r4, r2);
    sp = (sp) + (0x8u);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b43b0(r0, r1, r2, r3);
L_0012ecd4:;
    sp = (sp) + (0x8u);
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
};

// DECOMP_FUNC(0x002bbdac, 616)
extern "C" u32 __h18_lift_002bbdac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bbdac");
extern "C" u32 __h18_lift_002bbdac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    sp = (sp) - (0x24u);
    r4 = r0;
    r6 = (r0) + (0x1000u);
    r0 = (r0) + (0x400u);
    r7 = r2;
    r5 = (r4) + (0x1000u);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r5 = (r5) + (0x18cu);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((r4 + 0x5b8u));
    _cfg_wr32((sp + 0x8u), r2);
    r12 = _cfg_rd32((r4 + 0x5bcu));
    _cfg_wr32((sp + 0xcu), r12);
    r8 = _cfg_rd32((r4 + 0x5c0u));
    _cfg_wr32((sp + 0x10u), r8);
    r9 = _cfg_rd32((r4 + 0x5c4u));
    _cfg_wr32((sp + 0x14u), r9);
    r10 = _cfg_rd32((r4 + 0x5c8u));
    _cfg_wr32((sp + 0x18u), r10);
    r11 = _cfg_rd32((r4 + 0x5ccu));
    _cfg_wr32((sp + 0x1cu), r11);
    lr = _cfg_rd32((r4 + 0x5d0u));
    _cfg_wr32((r6 + 0x18cu), r0);
    r0 = (r6) + (0x190u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (r6) + (0x198u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    _cfg_wr32(_b + 12u, r11);
    _cfg_wr32(_b + 16u, lr);
    }
    r0 = (r4) + (0x400u);
    r8 = (r4) + (0x400u);
    r0 = (r0) + (0x1d4u);
    r8 = (r8) + (0x1e4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    r8 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    r11 = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((r6 + 0x1acu), r0);
    _cfg_wr32((r6 + 0x1b0u), r2);
    _cfg_wr32((r6 + 0x1b4u), r3);
    _cfg_wr32((r6 + 0x1b8u), r12);
    _cfg_wr32((r6 + 0x1bcu), r8);
    _cfg_wr32((r6 + 0x1c0u), r9);
    _cfg_wr32((r6 + 0x1c4u), r10);
    _cfg_wr32((r6 + 0x1c8u), r11);
    if (Z) { goto L_002bbeac; }
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    r9 = _cfg_rd32(_b + 16u);
    r10 = _cfg_rd32(_b + 20u);
    r11 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    lr = (r6) + (0x14cu);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r8);
    _cfg_wr32(_b + 16u, r9);
    _cfg_wr32(_b + 20u, r10);
    _cfg_wr32(_b + 24u, r11);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = (r1) + (0x20u);
    r8 = (r1) + (0x30u);
    r11 = (r6) + (0x16cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r1 = _cfg_rd32((r1 + 0x3cu));
    { u32 _b = r8;
    r8 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r6 + 0x188u), r1);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = (r6) + (0x17cu);
    r2 = (r4) + (0x1000u);
    r0 = r5;
    r2 = (r2) + (0x14cu);
    r1 = r0;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    }
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    goto L_002bbef8;
L_002bbeac:;
    s[0] = _cfg_rd32((sp + 0x4u));
    r1 = (r6) + (0x16cu);
    _cfg_wr32((r6 + 0x14cu), s[0]);
    s[0] = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r6 + 0x150u), s[0]);
    s[0] = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r6 + 0x154u), s[0]);
    s[0] = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r6 + 0x158u), s[0]);
    s[0] = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((r6 + 0x15cu), s[0]);
    s[0] = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((r6 + 0x160u), s[0]);
    s[0] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r6 + 0x164u), s[0]);
    _cfg_wr32((r6 + 0x168u), lr);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = (r6) + (0x17cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    _cfg_wr32(_b + 12u, r11);
    }
L_002bbef8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bbf50; }
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r8 = _cfg_rd32(_b + 16u);
    r9 = _cfg_rd32(_b + 20u);
    r10 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r11 = (r6) + (0x10cu);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r9);
    _cfg_wr32(_b + 24u, r10);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = (r7) + (0x20u);
    r10 = (r6) + (0x12cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    { u32 _a = (r7 + 0x34u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    r7 = _cfg_rd32((r7 + 0x3cu));
    _cfg_wr32((r6 + 0x148u), r7);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
    r6 = (r6) + (0x140u);
    r2 = (r4) + (0x1000u);
    r2 = (r2) + (0x10cu);
    r0 = r5;
    r1 = r5;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002bbf78;
L_002bbf50:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1b4u);
    r10 = (r6) + (0x10cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r7 = _cfg_rd32(_b + 16u);
    r8 = _cfg_rd32(_b + 20u);
    r9 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r6 = (r6) + (0x12cu);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r7);
    _cfg_wr32(_b + 20u, r8);
    _cfg_wr32(_b + 24u, r9);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1d4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r7 = _cfg_rd32(_b + 16u);
    r8 = _cfg_rd32(_b + 20u);
    r9 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r7);
    _cfg_wr32(_b + 20u, r8);
    _cfg_wr32(_b + 24u, r9);
    _cfg_wr32(_b + 28u, r12);
    }
L_002bbf78:;
    r0 = _cfg_rd32((sp + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bbfd0; }
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r6 = _cfg_rd32(_b + 12u);
    r7 = _cfg_rd32(_b + 16u);
    r8 = _cfg_rd32(_b + 20u);
    r9 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r10 = (r4) + (0x530u);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r6);
    _cfg_wr32(_b + 16u, r7);
    _cfg_wr32(_b + 20u, r8);
    _cfg_wr32(_b + 24u, r9);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (r0) + (0x20u);
    r6 = (r0) + (0x30u);
    r9 = (r4) + (0x550u);
    r0 = _cfg_rd32((r0 + 0x3cu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0x56cu), r0);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = (r4) + (0x560u);
    r2 = (r4) + (0x530u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    sp = (sp) + (0x34u);
    r0 = r5;
    r1 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_002b71f8(r0, r1, r2, r3);
L_002bbfd0:;
    r0 = _cfg_rd32(sp);
    r9 = (r4) + (0x530u);
    r1 = (r0) + (0x1b4u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r6 = _cfg_rd32(_b + 16u);
    r7 = _cfg_rd32(_b + 20u);
    r8 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r6);
    _cfg_wr32(_b + 20u, r7);
    _cfg_wr32(_b + 24u, r8);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (r0) + (0x1d4u);
    r5 = (r0) + (0x1e4u);
    r0 = _cfg_rd32((r0 + 0x1f0u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0x56cu), r0);
    r0 = (r4) + (0x550u);
    r4 = (r4) + (0x560u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    sp = (sp) + (0x34u);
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
};

// DECOMP_FUNC(0x0014154c, 620)
extern "C" u32 __h18_lift_0014154c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014154c");
extern "C" u32 __h18_lift_0014154c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = (((r1 >> 24u)) >= 32u ? 0u : ((r3) >> (((r1 >> 24u)) & 31u)));
    r4 = (~(0x0u));
    (void)_cfg_sub_f(r3, 0x7u, N, Z, C, V);
    r2 = r4;
    if (!C) { switch (r3) { case 0u: goto L_0014177c; case 1u: goto L_00141584; case 2u: goto L_00141680; case 3u: goto L_001415d8; case 4u: goto L_00141728; case 5u: goto L_0014162c; case 6u: goto L_001416d4; default: break; } }
    goto L_0014177c;
L_00141584:;
    r3 = 0x1u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x14u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
    goto L_00141778;
L_001415d8:;
    r3 = 0x3u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0x14u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
    goto L_00141778;
L_0014162c:;
    r3 = 0x5u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
    goto L_00141778;
L_00141680:;
    r3 = 0x2u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x18u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
    goto L_00141778;
L_001416d4:;
    r3 = 0x6u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0x24u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
    goto L_00141778;
L_00141728:;
    r3 = 0x4u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0x2cu));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
L_00141778:;
    r2 = _cfg_rd32(sp);
L_0014177c:;
    r0 = r2;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00141784:;
    r2 = r4;
    goto L_0014177c;
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001417b4; }
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    if (Z) { goto L_001417b4; }
    r1 = (r1) + ((r1 << 1u));
    r1 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (r1);
L_001417b4:;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00224e7c, 620)
extern "C" u32 __h18_lift_00224e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00224e7c");
extern "C" u32 __h18_lift_00224e7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    sp = (sp) - (0x44u);
    r7 = r0;
    r9 = r1;
    r4 = 0x44ea00u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    if (Z) { goto L_00224ebc; }
    r0 = 0x435e20u;
    s[0] = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r8 = s[0];
L_00224ebc:;
    r11 = sp;
    r2 = (r7) + (0x8000u);
    r12 = (r7) + (0x8000u);
    r1 = r11;
    r0 = 0x0u;
    r5 = 0x10u;
    r2 = (r2) + (0x330u);
    r12 = (r12) + (0x32cu);
    r3 = (sp) + (0x2u);
    r4 = (sp) + (0x1u);
L_00224ee4:;
    _cfg_wr8(r1, r0);
    r6 = _cfg_rd32(r2);
    r1 = (r1) + (0x4u);
    r2 = (r2) + (0x400u);
    _cfg_wr8(r3, r6);
    r6 = _cfg_rd8(r12);
    r3 = (r3) + (0x4u);
    r12 = (r12) + (0x400u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr8(r4, r6);
    r4 = (r4 + 0x4u);
    if (!Z) { goto L_00224ee4; }
    r3 = 0x19d62cu;
    r2 = 0x4u;
    r1 = 0x10u;
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r4 = 0x0u;
L_00224f34:;
    r0 = (r11) + ((r4 << 2u));
    r5 = _cfg_rd8s(r0);
    r6 = (r7) + ((r5 << 10u));
    r0 = (r6) + (0x8300u);
    r1 = _cfg_rd8((r0 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225020; }
    r0 = _cfg_rd8s((r0 + 0x2du));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_00225020; }
    r10 = (r6) + (0x8000u);
    r0 = 0x2710u;
    r1 = _cfg_rd32((r10 + 0x344u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00224f84; }
    s[0] = r8;
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0x17cu);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00224f84:;
    r0 = _cfg_rd32((r10 + 0x344u));
    (void)_cfg_sub_f(r0, 0x3e8u, N, Z, C, V);
    if (N != V) { goto L_00224fa4; }
    s[0] = r8;
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0xf0u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00224fa4:;
    r0 = _cfg_rd32((r10 + 0x344u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_00224fc4; }
    s[0] = r8;
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0x64u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00224fc4:;
    r0 = _cfg_rd32((r10 + 0x344u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N != V) { goto L_00224fe4; }
    s[0] = r8;
    r0 = (r6) + (0x7c00u);
    r0 = (r0) + (0x3d8u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00224fe4:;
    s[0] = r8;
    r0 = (r6) + (0x7c00u);
    r0 = (r0) + (0x34cu);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    s[0] = r8;
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0x208u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    s[0] = r8;
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0x294u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00225020:;
    r0 = (r5) + ((r5 << 2u));
    r0 = (r7) + ((r0 << 5u));
    r1 = (r0) + (0xbf00u);
    r2 = _cfg_rd8((r1 + 0xe4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225058; }
    r1 = _cfg_rd8s((r1 + 0xe5u));
    (void)_cfg_sub_f(r1, r9, N, Z, C, V);
    if (!Z) { goto L_00225058; }
    s[0] = r8;
    r0 = (r0) + (0xbc00u);
    r0 = (r0) + (0x34cu);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00225058:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_00224f34; }
    sp = (sp) + (0x44u);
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
};

// DECOMP_FUNC(0x00251100, 700)
extern "C" u32 __h18_lift_00251100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00251100");
extern "C" u32 __h18_lift_00251100(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    r11 = r0;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    r9 = 0x1u;
    if (Z) { goto L_002513b8; }
    r0 = _cfg_rd8((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_00251140; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_00251168; }
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00251180; }
    goto L_00251194;
L_00251140:;
    /* nop/hint */
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025135c; }
    r0 = __h18_call_00287a68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002513b4; }
    goto L_0025135c;
L_00251168:;
    /* nop/hint */
    r0 = __h18_call_0027dbfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002513b4; }
    goto L_0025135c;
L_00251180:;
    /* nop/hint */
    r0 = __h18_call_00287a68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0025135c; }
L_00251194:;
    r0 = 0x16cu;
    r0 = _cfg_rd16((r0 + r5));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { r10 = 0x0u; }
    if (Z) { goto L_002511e0; }
L_002511a8:;
    r8 = (r5) + ((r10 << 3u));
    r4 = (r8) + (0x100u);
    r0 = _cfg_rd16((r4 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002513a0; case 1u: goto L_00251288; case 2u: goto L_002512a0; case 3u: goto L_002512e4; case 4u: goto L_002513a0; case 5u: goto L_002513a0; case 6u: goto L_00251300; case 7u: goto L_00251364; default: break; } }
    goto L_002513a0;
L_002511e0:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r8 = (r0) + (0x9000u);
    r9 = 0x0u;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r8 = (r8) + (0xf0u);
    r7 = r9;
    if (Z || (N != V)) { goto L_002513b4; }
L_0025120c:;
    r0 = _cfg_rd8s((r8 + r7));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00251278; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r11 = r0;
    r6 = 0x1u;
    r4 = 0x0u;
L_00251228:;
    r0 = (r5) + ((r4 << 3u));
    r0 = (r0) + (0x100u);
    r1 = _cfg_rd16((r0 + 0x6cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025125c; }
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z) { goto L_0025125c; }
    r1 = _cfg_rd16((r0 + 0x6eu));
    r0 = r11;
    r0 = __h18_call_003bcb94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00251278; }
L_0025125c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00251278; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00251228; }
    r9 = 0x1u;
    goto L_002513b4;
L_00251278:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r10, N, Z, C, V);
    if (N != V) { goto L_0025120c; }
    goto L_002513b4;
L_00251288:;
    r0 = _cfg_rd16((r4 + 0x6eu));
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x170u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_0025135c; }
    goto L_002513a0;
L_002512a0:;
    r0 = _cfg_rd8((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002512c4; }
    r0 = _cfg_rd16((r4 + 0x6eu));
    r0 = __h18_call_0029bf90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_0025135c; }
    goto L_002513a0;
L_002512c4:;
    r0 = r11;
    r0 = __h18_call_00348dd4(r0, r1, r2, r3);
    r0 = (r0) + ((r10 << 1u));
    r1 = _cfg_rd32((r8 + 0x170u));
    r0 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_0025135c; }
    goto L_002513a0;
L_002512e4:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r8 + 0x170u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { goto L_0025135c; }
    goto L_002513a0;
L_00251300:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r6 = (r6) + (0xf0u);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_0025135c; }
L_00251328:;
    r0 = _cfg_rd8s((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00251350; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = (r0) + (0x4cu);
    /* nop/hint */
    r0 = __h18_call_002215a0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x170u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_002513a0; }
L_00251350:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_00251328; }
L_0025135c:;
    r9 = 0x0u;
    goto L_002513b4;
L_00251364:;
    r0 = _cfg_rd16((r4 + 0x6eu));
    r0 = __h18_call_002ae650(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0025135c; }
    r0 = _cfg_rd16((r4 + 0x6eu));
    r0 = __h18_call_0025b920(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025135c; }
    r0 = _cfg_rd16((r4 + 0x6eu));
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0025135c; }
L_002513a0:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_002513b4; }
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r10, 0x6u, N, Z, C, V);
    if (N != V) { goto L_002511a8; }
L_002513b4:;
    r0 = r9;
L_002513b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00227968, 736)
extern "C" u32 __h18_lift_00227968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227968");
extern "C" u32 __h18_lift_00227968(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r7 = r1;
    r9 = r2;
    r4 = r3;
    r1 = _cfg_rd8((r2 + 0x23u));
    r0 = _cfg_rd32((sp + 0x48u));
    r6 = _cfg_rd32((sp + 0x40u));
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_002279c0; case 1u: goto L_002279c0; case 2u: goto L_002279cc; case 3u: goto L_00227ac4; case 4u: goto L_00227ac4; case 5u: goto L_00227ac4; case 6u: goto L_00227ac4; case 7u: goto L_00227ac4; case 8u: goto L_00227ac4; case 9u: goto L_00227ac4; case 10u: goto L_00227ac4; default: break; } }
    goto L_002279d4;
L_002279c0:;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00227ac4; }
    goto L_002279d4;
L_002279cc:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00227ac4; }
L_002279d4:;
    r0 = _cfg_rd32((r9 + 0x28u));
    r10 = 0x0u;
    r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u)));
    r0 = (((r0 >> 28u)) >= 32u ? 0u : ((r0) >> (((r0 >> 28u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00227a18; case 1u: goto L_00227a14; case 2u: goto L_00227ac4; case 3u: goto L_00227ac4; case 4u: goto L_00227ac4; case 5u: goto L_00227a18; case 6u: goto L_00227a14; case 7u: goto L_00227ac4; case 8u: goto L_00227ac4; default: break; } }
    goto L_00227a18;
L_00227a14:;
    r10 = 0x1u;
L_00227a18:;
    r0 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = r0;
    if (C && !Z) { r11 = 0x1u; }
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr8((sp + 0x14u), r0);
    if (!C || Z) { goto L_00227b48; }
L_00227a34:;
    r0 = _cfg_rd32((r4 + (r5 << 2u)));
    r8 = 0x0u;
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (Z) { goto L_00227b3c; }
    r0 = _cfg_rd16((r0 + 0xceu));
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00227b3c; }
    r3 = _cfg_rd32((r7 + 0x28u));
    r0 = 0x2u;
    r1 = (sp) + (0x14u);
    r3 = (r3) + (0x100u);
    r2 = 0x0u;
    _cfg_wr16((r3 + 0x4cu), r0);
    r3 = _cfg_rd32((r7 + 0x28u));
    r0 = _cfg_rd16((r9 + 0x20u));
    r3 = (r3) + (0x100u);
    _cfg_wr16((r3 + 0x4eu), r0);
    r0 = _cfg_rd32((r4 + (r5 << 2u)));
    r0 = _cfg_rd16s((r0 + 0x8u));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r11);
    }
    r2 = 0x2u;
    r0 = _cfg_rd32((r7 + 0x24u));
    r3 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd16((r9 + 0x20u));
    r0 = __h18_call_002283b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { r8 = 0x1u; }
    _cfg_logic_f((r8) & (r10), N, Z);
    if (Z) { goto L_00227ad0; }
L_00227ac4:;
    r0 = 0x0u;
L_00227ac8:;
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
L_00227ad0:;
    r0 = (r8) & ~(r10); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00227b3c; }
    r0 = _cfg_rd32((r4 + (r5 << 2u)));
    r2 = 0x0u;
    r1 = r2;
    r0 = _cfg_rd16s((r0 + 0x8u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd32((r7 + 0x24u));
    r3 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd16((r9 + 0x20u));
    r0 = __h18_call_00228b30(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x44u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00227b10; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00227b3c; }
L_00227b10:;
    r0 = _cfg_rd8((r9 + 0x2fu));
    r0 = __h18_call_003be874(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + (r5 << 2u)));
    r1 = (r1) + (0x100u);
    r1 = _cfg_rd16((r1 + 0xc6u));
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { goto L_00227b3c; }
    r0 = 0x1u;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x10u), r0);
    if (Z) { goto L_00227c0c; }
L_00227b3c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (!C) { goto L_00227a34; }
L_00227b48:;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = (r0) & (r10); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00227ac8; }
    r1 = _cfg_rd32((r7 + 0x28u));
    r0 = 0x2u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = (r1) + (0x100u);
    _cfg_wr16((r1 + 0x4cu), r0);
    r0 = _cfg_rd32((r7 + 0x28u));
    r1 = _cfg_rd16((r9 + 0x20u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4eu), r1);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00227bb8; }
    r0 = (r6) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z && (N == V)) { r12 = 0x1u; }
    if (!Z && (N == V)) { r2 = (r7) + (0x38u); }
    if (Z || (N != V)) { goto L_00227bb8; }
L_00227b98:;
    r3 = _cfg_rd32((r4 + (r1 << 2u)));
    r1 = (r1) + (0x1u);
    r5 = _cfg_rd32(r3);
    _cfg_logic_f((r5) & (0x400u), N, Z);
    if (!Z) { r3 = _cfg_rd16s((r3 + 0x6eu)); }
    if (!Z) { _cfg_wr8((r3 + r2), r12); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00227b98; }
L_00227bb8:;
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!C) { r2 = 0x1u; }
    if (!C) { r3 = (r7) + (0x38u); }
    if (C) { goto L_00227c00; }
L_00227bc8:;
    r1 = _cfg_rd32((r4 + (r0 << 2u)));
    r12 = _cfg_rd32(r1);
    _cfg_logic_f((r12) & (0x400u), N, Z);
    if (!Z) { r1 = _cfg_rd16s((r1 + 0x6eu)); }
    if (!Z) { _cfg_wr8((r1 + r3), r2); }
    r1 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x2u);
    r1 = _cfg_rd32((r1 + 0x4u));
    r12 = _cfg_rd32(r1);
    _cfg_logic_f((r12) & (0x400u), N, Z);
    if (!Z) { r1 = _cfg_rd16s((r1 + 0x6eu)); }
    if (!Z) { _cfg_wr8((r1 + r3), r2); }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!C) { goto L_00227bc8; }
L_00227c00:;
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
L_00227c0c:;
    r0 = _cfg_rd32((r7 + 0x28u));
    r1 = 0x2u;
    r2 = (r7) + (0x38u);
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4cu), r1);
    r0 = _cfg_rd32((r7 + 0x28u));
    r1 = _cfg_rd16((r9 + 0x20u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4eu), r1);
    r0 = _cfg_rd32((r4 + (r5 << 2u)));
    r0 = _cfg_rd16s((r0 + 0x6eu));
    _cfg_wr8((r0 + r2), r11);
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
    return r0;
};

// DECOMP_FUNC(0x00132cc8, 752)
extern "C" u32 __h18_lift_00132cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132cc8");
extern "C" u32 __h18_lift_00132cc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    r6 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132d40; }
    r0 = __h18_call_002bf85c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r5, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00132d40; }
    r0 = (((r5 >> 24u)) >= 32u ? 0u : ((r0) >> (((r5 >> 24u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00132d40; case 1u: goto L_00132d20; case 2u: goto L_00132dc4; case 3u: goto L_00132d70; case 4u: goto L_00132d40; case 5u: goto L_00132d84; case 6u: goto L_00132d98; default: break; } }
    goto L_00132d40;
L_00132d20:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = r5;
    r0 = __h18_call_00141940(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132d48; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00132d5c; }
L_00132d40:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00132d48:;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_001417b8(r0, r1, r2, r3);
L_00132d5c:;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00132be0(r0, r1, r2, r3);
L_00132d70:;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00132b10(r0, r1, r2, r3);
L_00132d84:;
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = (~(0x0u));
    return __h18_call_002aac10(r0, r1, r2, r3);
L_00132d98:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = r5;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r2 = _cfg_rd32(r4);
    r1 = r0;
    r0 = r4;
    r2 = _cfg_rd32((r2 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00132dc4:;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    sp = (sp) - (0x30u);
    r7 = r0;
    r5 = r2;
    r0 = (~(0x0u));
    r2 = (sp) + (0x4u);
    r9 = 0x0u;
    _cfg_wr32(sp, r0);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r2 = sp;
    r0 = _cfg_rd32((r7 + 0x4u));
    r0 = __h18_call_0014d404(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132f60; }
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r7 + 0x4u));
    r0 = __h18_call_00141940(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00132e30; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00132e70; }
    goto L_00132f5c;
L_00132e30:;
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C) { goto L_00132f5c; }
L_00132e40:;
    r2 = r5;
    r1 = r4;
    r0 = r7;
    r0 = __h18_call_001417b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132f60; }
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C || Z) { goto L_00132e40; }
    goto L_00132f5c;
L_00132e70:;
    r0 = _cfg_rd32((sp + 0x4u));
    r6 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!C) { goto L_00132f5c; }
L_00132e80:;
    r0 = _cfg_rd32((r7 + 0x4u));
    r4 = r7;
    r1 = r6;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r0;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_logic_f((r5) & (0xau), N, Z);
    r8 = r0;
    if (Z) { goto L_00132eb8; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132f68; }
L_00132eb8:;
    _cfg_logic_f((r5) & (0x8u), N, Z);
    if (Z) { goto L_00132f4c; }
    _cfg_wr8((sp + 0x14u), r9);
    _cfg_wr32((sp + 0x10u), r9);
    _cfg_wr8((sp + 0x15u), r9);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = (sp) + (0xcu);
    r1 = r6;
    r0 = __h18_call_0014d390(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132f68; }
    r10 = _cfg_rd32((sp + 0xcu));
    r1 = r8;
    r0 = (sp) + (0x28u);
    r0 = __h18_call_002ac6d0(r0, r1, r2, r3);
    r12 = 0x0u;
    _cfg_wr8((sp + 0x18u), r12);
    _cfg_wr8((sp + 0x19u), r12);
    _cfg_wr8((sp + 0x1au), r12);
    r3 = r12;
    r2 = r10;
    r1 = (sp) + (0x10u);
    r0 = (sp) + (0x28u);
    _cfg_wr8((sp + 0x1bu), r12);
    _cfg_wr8((sp + 0x1cu), r12);
    r0 = __h18_call_002ac614(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132f68; }
    r3 = (sp) + (0x10u);
    r0 = r4;
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002aac10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132f68; }
L_00132f4c:;
    r0 = _cfg_rd32((sp + 0x4u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!C || Z) { goto L_00132e80; }
L_00132f5c:;
    r0 = 0x1u;
L_00132f60:;
    sp = (sp) + (0x30u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00132f68:;
    sp = (sp) + (0x30u);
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132fb4; }
    r0 = _cfg_rd32((r4 + 0x3cu));
    r0 = __h18_call_0014154c(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r1 = r0;
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00132fb4; }
    r0 = _cfg_rd32((r4 + 0x38u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0014178c(r0, r1, r2, r3);
L_00132fb4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x001df7d0, 780)
extern "C" u32 __h18_lift_001df7d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001df7d0");
extern "C" u32 __h18_lift_001df7d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r8 = 0x0u;
    r9 = (~(0x0u));
    r10 = r9;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x4u);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[17] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[19] = 0x3c23d70au; }
    if (!Z && (N == V)) { s[18] = 0x3f800000u; }
    if (Z || (N != V)) { goto L_001dfacc; }
L_001df804:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r8 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001df9c0; }
    r0 = __h18_call_0026a904(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001df9c0; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r8 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r8 << 1u));
    r5 = _cfg_rd16(r0);
    r0 = r5;
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = (r0) & (0x1fu);
    s[0] = r0;
    r0 = r5;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[16] = s[0];
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    r0 = __h18_call_0026a904(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd8((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18])); }
    r0 = r5;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r11 = r0; _cfg_logic_f(r11, N, Z);
    /* nop/hint */
    if (Z) { goto L_001df8f0; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001df8f0; }
L_001df8a8:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001df8e0; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r1 = r11;
    /* nop/hint */
    r0 = __h18_call_0026a86c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001df8e0; }
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18]));
    goto L_001df8f0;
L_001df8e0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df8a8; }
L_001df8f0:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001df948; }
L_001df900:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0026a904(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { s[16] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18])); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    r1 = _cfg_rd8((r6 + 0x2u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { s[16] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18])); }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df900; }
L_001df948:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r1 = _cfg_rd8((r0 + 0x2u));
    if (N == V) { goto L_001df96c; }
    s[17] = s[16];
    r0 = (r4) + ((r1 << 2u));
    r9 = r8;
    r10 = _cfg_rd32((r0 + 0x30u));
    goto L_001df9c0;
L_001df96c:;
    r0 = (r4) + ((r1 << 2u));
    r0 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df9c0; }
    if (!Z) { goto L_001df9b4; }
    _cfg_vcmp_f(s[17], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_001df9c0; }
    _cfg_vcmp_f(s[17], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_001df9b4; }
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = (r1) + ((r8 << 1u));
    r3 = (r1) + ((r9 << 1u));
    r1 = _cfg_rd16(r2);
    r2 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C && !Z) { goto L_001df9c0; }
L_001df9b4:;
    s[17] = s[16];
    r9 = r8;
    r10 = r0;
L_001df9c0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df804; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001dfacc; }
    r0 = (r4) + (0x1cu);
    r1 = _cfg_rd32((r4 + 0x4u));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + ((r9 << 1u));
    r1 = _cfg_rd16(r1);
    r0 = (r0) + ((r2 << 1u));
    _cfg_wr16(r0, r1);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r9 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    r7 = 0x0u;
    if (Z) { goto L_001dfaa4; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001dfaa4; }
L_001dfa2c:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dfa94; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r1 = r6;
    /* nop/hint */
    r0 = __h18_call_0026a86c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dfa94; }
    r1 = (r4) + (0x1cu);
    r0 = _cfg_rd32((r4 + 0xcu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    r1 = (r1) + ((r2 << 1u));
    _cfg_wr16(r1, r0);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r5 << 1u));
    _cfg_wr16(r0, r7);
    goto L_001dfaa4;
L_001dfa94:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001dfa2c; }
L_001dfaa4:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r9 << 1u));
    _cfg_wr16(r0, r7);
    sp = (sp) + (0x4u);
    r0 = 0x1u;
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
L_001dfacc:;
    sp = (sp) + (0x4u);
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
};

// DECOMP_FUNC(0x00193e2c, 832)
extern "C" u32 __h18_lift_00193e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00193e2c");
extern "C" u32 __h18_lift_00193e2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = (r0) + (0x200u);
    r4 = r0;
    r5 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r7 = 0x0u;
    r0 = _cfg_rd8s((r6 + 0xe1u));
    s[16] = 0x0u;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00193ebc; }
    r2 = _cfg_rd32((r4 + 0x2ecu));
    r3 = _cfg_rd32((r4 + 0x314u));
    r0 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    r2 = r4;
    _cfg_wr32((r4 + 0x2ecu), r0);
    if (N == V) { goto L_00193e8c; }
    _cfg_wr32((r4 + 0x2ecu), r7);
    _cfg_wr32((r4 + 0x210u), s[16]);
    _cfg_wr32((r4 + 0x214u), s[16]);
    r0 = r2;
    _cfg_wr32((r4 + 0x218u), s[16]);
    r0 = __h18_call_001ad1d8(r0, r1, r2, r3);
    goto L_00193ebc;
L_00193e8c:;
    s[1] = _cfg_rd32((r4 + 0x23cu));
    s[0] = _cfg_rd32((r4 + 0x210u));
    r0 = (r4) + (0x1e4u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x240u));
    s[0] = _cfg_rd32((r4 + 0x214u));
    r0 = (r4) + (0x1e8u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x244u));
    s[0] = _cfg_rd32((r4 + 0x218u));
    r0 = (r4) + (0x1ecu);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00193ebc:;
    r2 = _cfg_rd8s((r6 + 0xe2u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00193f10; }
    r2 = _cfg_rd32((r0 + 0x2f0u));
    r3 = _cfg_rd32((r0 + 0x318u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x2f0u), r2);
    if (N == V) { goto L_00193f00; }
    _cfg_wr32((r0 + 0x2f0u), r7);
    _cfg_wr32((r0 + 0x21cu), s[16]);
    r0 = __h18_call_001dd86c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00193f10;
L_00193f00:;
    s[1] = _cfg_rd32((r0 + 0x248u));
    s[0] = _cfg_rd32((r0 + 0x21cu));
    r0 = (r4) + (0x1f0u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00193f10:;
    r2 = _cfg_rd8s((r6 + 0xe3u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00193f64; }
    r2 = _cfg_rd32((r0 + 0x2f4u));
    r3 = _cfg_rd32((r0 + 0x31cu));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x2f4u), r2);
    if (N == V) { goto L_00193f54; }
    _cfg_wr32((r0 + 0x2f4u), r7);
    _cfg_wr32((r0 + 0x220u), s[16]);
    r0 = __h18_call_001dd938(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00193f64;
L_00193f54:;
    s[1] = _cfg_rd32((r0 + 0x24cu));
    s[0] = _cfg_rd32((r0 + 0x220u));
    r0 = (r4) + (0x1f4u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00193f64:;
    r2 = _cfg_rd8s((r6 + 0xe4u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00193fb8; }
    r2 = _cfg_rd32((r0 + 0x2f8u));
    r3 = _cfg_rd32((r0 + 0x320u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x2f8u), r2);
    if (N == V) { goto L_00193fa8; }
    _cfg_wr32((r0 + 0x2f8u), r7);
    _cfg_wr32((r0 + 0x224u), s[16]);
    r0 = __h18_call_001ee114(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00193fb8;
L_00193fa8:;
    s[1] = _cfg_rd32((r0 + 0x250u));
    s[0] = _cfg_rd32((r0 + 0x224u));
    r0 = (r4) + (0x1f8u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00193fb8:;
    r2 = _cfg_rd8s((r6 + 0xe5u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_0019400c; }
    r2 = _cfg_rd32((r0 + 0x2fcu));
    r3 = _cfg_rd32((r0 + 0x324u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x2fcu), r2);
    if (N == V) { goto L_00193ffc; }
    _cfg_wr32((r0 + 0x2fcu), r7);
    _cfg_wr32((r0 + 0x228u), s[16]);
    r0 = __h18_call_001ee2f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019400c;
L_00193ffc:;
    s[1] = _cfg_rd32((r0 + 0x254u));
    s[0] = _cfg_rd32((r0 + 0x228u));
    r0 = (r4) + (0x1fcu);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_0019400c:;
    r2 = _cfg_rd8s((r6 + 0xe6u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00194060; }
    r2 = _cfg_rd32((r0 + 0x300u));
    r3 = _cfg_rd32((r0 + 0x328u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x300u), r2);
    if (N == V) { goto L_00194050; }
    _cfg_wr32((r0 + 0x300u), r7);
    _cfg_wr32((r0 + 0x22cu), s[16]);
    r0 = __h18_call_001ee1d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00194060;
L_00194050:;
    s[1] = _cfg_rd32((r0 + 0x258u));
    s[0] = _cfg_rd32((r0 + 0x22cu));
    r0 = (r4) + (0x200u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00194060:;
    r2 = _cfg_rd8s((r6 + 0xe7u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_001940b4; }
    r2 = _cfg_rd32((r0 + 0x304u));
    r3 = _cfg_rd32((r0 + 0x32cu));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x304u), r2);
    if (N == V) { goto L_001940a4; }
    _cfg_wr32((r0 + 0x304u), r7);
    _cfg_wr32((r0 + 0x230u), s[16]);
    r0 = __h18_call_00202f58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001940b4;
L_001940a4:;
    s[1] = _cfg_rd32((r0 + 0x25cu));
    s[0] = _cfg_rd32((r0 + 0x230u));
    r0 = (r4) + (0x204u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_001940b4:;
    r2 = _cfg_rd8s((r6 + 0xe8u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00194108; }
    r2 = _cfg_rd32((r0 + 0x308u));
    r3 = _cfg_rd32((r0 + 0x330u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x308u), r2);
    if (N == V) { goto L_001940f8; }
    _cfg_wr32((r0 + 0x308u), r7);
    _cfg_wr32((r0 + 0x234u), s[16]);
    r0 = __h18_call_00203078(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00194108;
L_001940f8:;
    s[1] = _cfg_rd32((r0 + 0x260u));
    s[0] = _cfg_rd32((r0 + 0x234u));
    r0 = (r4) + (0x208u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00194108:;
    r2 = _cfg_rd8s((r6 + 0xe9u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00194164; }
    r2 = _cfg_rd32((r0 + 0x30cu));
    r3 = _cfg_rd32((r0 + 0x334u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x30cu), r2);
    if (N == V) { goto L_0019414c; }
    _cfg_wr32((r0 + 0x30cu), r7);
    _cfg_wr32((r0 + 0x238u), s[16]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00203198(r0, r1, r2, r3);
L_0019414c:;
    s[1] = _cfg_rd32((r0 + 0x264u));
    s[0] = _cfg_rd32((r0 + 0x238u));
    r0 = (r4) + (0x20cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002912ac(r0, r1, r2, r3);
L_00194164:;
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
};

// DECOMP_FUNC(0x0039bf20, 864)
extern "C" u32 __h18_lift_0039bf20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039bf20");
extern "C" u32 __h18_lift_0039bf20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r6 = r0;
    r1 = 0x0u;
    r0 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x74u);
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x44ea00u;
    r1 = 0x3u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = (r6) + (0x800u);
    r0 = (r0) + (0x1f8u);
    _cfg_wr32((sp + 0x70u), r0);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r2 = 0xd3u;
    r1 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r0;
    r2 = 0x1du;
    r1 = 0x1cu;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r9 = 0x44cdc8u;
    r0 = _cfg_rd32((r6 + 0x9f0u));
    r4 = (r6) + (0x9f0u);
    r1 = _cfg_rd32((r9 + 0x4u));
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r7 = (r6) + (0x800u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r7 = (r7) + (0x1f4u);
    _cfg_wr32(r4, r1);
    if (!Z && (N == V)) { goto L_0039bfc8; }
    r0 = _cfg_rd32((r6 + 0x9f4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
L_0039bfc8:;
    r0 = _cfg_rd32((r6 + 0x9f4u));
    r4 = 0x0u;
    r10 = (sp) + (0x8u);
    r1 = (r0) & (0x7u);
    r0 = (r1) + (0x1u);
    r8 = (r0) & (0x7u);
    r11 = 0x6u;
    _cfg_wr32(r7, r1);
L_0039bfe8:;
    r1 = (r4) + (0x1000u);
    r1 = (r1) + (0x124u);
    r0 = 0x1cu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r10) + ((r4 << 3u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32(r1, s[0]);
    r0 = _cfg_rd16s((r5 + 0xau));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x4u), s[0]);
    r0 = _cfg_rd32((sp + 0x70u));
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = (r0) + (r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = 0x1121u;
    r1 = 0x1cu;
    r0 = 0x1u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_0039bfe8; }
    r0 = _cfg_rd32((sp + 0x70u));
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    r1 = _cfg_rd32((r6 + 0x9f4u));
    r2 = 0x1123u;
    r0 = 0x1u;
    r1 = (r10) + ((r1 << 3u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1cu;
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r11);
    r3 = s[1];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x70u));
    /* nop */
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    r1 = (r10) + ((r8 << 3u));
    r8 = 0x1122u;
    r0 = 0x1u;
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r2 = r8;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = 0x1cu;
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r11);
    r3 = s[1];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x4u);
    r4 = (r0) & (0x7u);
    r0 = (r4) + (0x1u);
    r5 = (r0) & (0x7u);
    r0 = _cfg_rd32((sp + 0x70u));
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    r1 = (r10) + ((r4 << 3u));
    r2 = (r8) | (_cfg_asr32(r8, 12u));
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1cu;
    r0 = 0x1u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r11);
    r3 = s[1];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x70u));
    /* nop */
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    r1 = (r10) + ((r5 << 3u));
    r2 = r8;
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1cu;
    r0 = 0x1u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r11);
    r3 = s[1];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = (r8) - (0x2u);
    r0 = 0x1cu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r2 = 0x1bu;
    r1 = (0x39c194u) + (0xb8u);
    r0 = (sp) + (0x50u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x70u));
    /* nop */
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x8u));
    r0 = (r0) - (0xeu);
    s[2] = 0x0u;
    r0 = (r0) + (r1);
    s[0] = r0;
    r0 = _cfg_rd16s((r4 + 0xau));
    s[4] = s[16];
    s[3] = s[2];
    s[1] = r0;
    r1 = _cfg_rd32((r9 + 0x8u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = (sp) + (0x50u);
    r0 = 0x4u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r1 = 0x3u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x70u));
    /* nop */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x9edu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039c228; }
    r0 = _cfg_rd32((sp + 0x70u));
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r6 + 0x9eeu), r0); }
L_0039c228:;
    sp = (sp) + (0x74u);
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
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00297920, 892)
extern "C" u32 __h18_lift_00297920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297920");
extern "C" u32 __h18_lift_00297920(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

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
    r8 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x18u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297a58; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00297a58; }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297a54; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297a58; }
    r2 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r2 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00297980; }
    r1 = _cfg_rd32((r5 + 0xcu));
    r0 = r2;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
L_00297980:;
    s[16] = 0x0u;
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x0u;
    s[2] = s[16];
    s[1] = s[16];
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029a2b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_00254c6c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    s[0] = s[16];
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r0 + 0x220u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x28u));
    r1 = (r1) | (0x1u);
    _cfg_wr32((r0 + 0x28u), r1);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r2 + 0x174u));
    r1 = _cfg_rd32((r2 + 0x170u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00297a20; }
    r2 = _cfg_rd32((r2 + 0x8u));
    r0 = (r2) + (0xb8u);
    r1 = _cfg_rd32((r2 + 0xb8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    r0 = _cfg_rd32((r2 + 0xb4u));
    if (Z) { r1 = r8; }
    r0 = (r1) + ((r0 << 2u));
L_00297a20:;
    r3 = (r0) - (r1);
    r2 = 0x0u;
    (void)_cfg_sub_f(r2, (r3 >> 2u), N, Z, C, V);
    if (N == V) { goto L_00297a54; }
L_00297a30:;
    r0 = (r1) + ((r2 << 2u));
    r2 = (r2) + (0x1u);
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r12); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r2, (r3 >> 2u), N, Z, C, V);
    _cfg_wr8((r0 + 0x24u), r8);
    if (N != V) { goto L_00297a30; }
L_00297a54:;
    _cfg_wr32((r5 + 0x4u), r8);
L_00297a58:;
    r7 = 0x0u;
    r6 = r7;
    r9 = 0x3u;
    r10 = 0x1u;
L_00297a68:;
    r0 = (r6) + ((r6 << 2u));
    r4 = (r5) + ((r0 << 4u));
    { u32 _a = (r4 + 0x10u); u32 _wb = (r4 + 0x10u); r0 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00297c30; case 1u: goto L_00297a98; case 2u: goto L_00297b54; case 3u: goto L_00297b9c; case 4u: goto L_00297c00; case 5u: goto L_00297bc8; default: break; } }
    goto L_00297c30;
L_00297a98:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297c30; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00297c30; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r2 = sp;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002b2ccc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r2 = (sp) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002cba20(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = _cfg_rd32((r5 + 0xcu)); }
    if (N != V) { r0 = __h18_call_002a06c8(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = sp;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = (sp) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0023f518(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00297b48; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r8);
L_00297b48:;
    r7 = 0x1u;
    _cfg_wr32(r4, r8);
    goto L_00297c30;
L_00297b54:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { _cfg_wr32(r4, r9); }
    if (!Z) { goto L_00297c30; }
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r8);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00297c30;
L_00297b9c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r8);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x10u));
    _cfg_wr32((r4 + 0xcu), r8);
    _cfg_wr32(r4, r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297c30; }
    goto L_00297be0;
L_00297bc8:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00297c30; }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297c30; }
L_00297be0:;
    r3 = _cfg_rd16((r4 + 0x4u));
    r2 = (r4) + (0x10u);
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0023f440(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00297c30;
L_00297c00:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297c30; }
    r0 = __h18_call_0019de0c(r0, r1, r2, r3);
    r12 = _cfg_rd32((r4 + 0xcu));
    r1 = r0;
    r3 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd16((r4 + 0x4u));
    r0 = r12;
    r0 = __h18_call_00328578(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32(r4, r10);
L_00297c30:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00297a68; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297c90; }
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00297c90; }
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x60u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00297c90; }
    r0 = _cfg_rd32((r5 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00297c90; }
    r0 = r5;
    r0 = __h18_call_00335600(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r0 = r5;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_00335484(r0, r1, r2, r3);
L_00297c90:;
    sp = (sp) + (0x18u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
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

// DECOMP_FUNC(0x003501ac, 900)
extern "C" u32 __h18_lift_003501ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003501ac");
extern "C" u32 __h18_lift_003501ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r4 = r0;
    sp = (sp) - (0x5cu);
    r1 = (sp) + (0x38u);
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a4e4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = _cfg_rd32((sp + 0x38u));
    r7 = (sp) + (0x20u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_00350264; }
L_003501e8:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x46cu));
    r6 = (r6 + 0x46cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350234; }
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = (sp) + (0x4u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x20u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = (r0) - (r1);
    _cfg_wr32((r7 + (r5 << 2u)), r0);
L_00350234:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_003501e8; }
    r0 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x24u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00350264; }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { _cfg_wr32((r4 + 0xcu), r0); }
L_00350264:;
    r0 = 0x0u;
    r10 = (r4) + (0x400u);
    r11 = (r4) + (0x400u);
    r10 = (r10) + (0x158u);
    r11 = (r11) + (0x154u);
    _cfg_wr32((sp + 0x28u), r0);
L_0035027c:;
    r5 = (r4) + ((r0 << 2u));
    r8 = (r5) + (0x400u);
    r0 = _cfg_rd32((r5 + 0x46cu));
    r8 = (r8) + (0x6cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350460; }
    r0 = (r4) + ((r0 << 2u));
    r2 = (sp) + (0xcu);
    r1 = _cfg_rd32((r0 + 0x44cu));
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a620(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x28u));
    r0 = (sp) + (0x20u);
    r6 = 0x0u;
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    r1 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { _cfg_wr32((sp + 0xcu), r0); }
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00350460; }
    r0 = _cfg_rd32((sp + 0x28u));
    r7 = (r5) + (0x400u);
    r7 = (r7) + (0x74u);
    r9 = (r4) + ((r0 << 7u));
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x7cu);
    _cfg_wr32((sp + 0x48u), r0);
L_003502f0:;
    r0 = _cfg_rd32((r5 + 0x46cu));
    r3 = (sp) + (0x10u);
    r2 = (sp) + (0x50u);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x44cu));
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = (sp) + (0x3cu);
    r0 = _cfg_rd32(r0);
    r2 = (sp) + (0x2cu);
    r0 = __h18_call_0023a54c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x50u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00350384; }
    r1 = _cfg_rd32((r5 + 0x474u));
    r0 = _cfg_rd32((r5 + 0x47cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00350384; }
    r0 = _cfg_rd32((r5 + 0x46cu));
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x44cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a50c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x548u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350450; }
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x528u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a478(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00350450;
L_00350384:;
    r0 = _cfg_rd32((r5 + 0x46cu));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x14u));
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32((r5 + 0x474u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r1 = (r0) + ((r1 >> 28u));
    r1 = (r1) & ~(0xfu);
    r0 = (r0) - (r1);
    r0 = (r9) + ((r0 << 3u));
    r0 = (r0) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = _cfg_rd32(r8);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x44cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a50c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    r1 = _cfg_rd32((r4 + 0x554u));
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) + (r1);
    _cfg_wr32(r11, r0);
    r0 = _cfg_rd32((r4 + 0x558u));
    r1 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (r1);
    _cfg_wr32(r10, r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00350450; }
    r0 = _cfg_rd32((r5 + 0x46cu));
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_add_f(r0, 0x30cu, N, Z, C, V);
    if (Z) { goto L_00350520; }
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00350520; }
    r0 = _cfg_rd32((r5 + 0x474u));
    r1 = _cfg_rd32((r5 + 0x47cu));
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0035047c; }
L_00350450:;
    r0 = _cfg_rd32((sp + 0xcu));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!C) { goto L_003502f0; }
L_00350460:;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr32((sp + 0x28u), r0);
    if (N != V) { goto L_0035027c; }
    sp = (sp) + (0x5cu);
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
L_0035047c:;
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = (r4) + ((r0 << 2u));
    r2 = (r4) + ((r0 << 7u));
    r1 = _cfg_rd32((r1 + 0x47cu));
    r0 = _cfg_rd32((sp + 0x48u));
    r0 = _cfg_rd32(r0);
    r12 = _cfg_asr32(r12, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    r0 = (r0) + (0x1u);
    r12 = (r1) + ((r12 >> 28u));
    r3 = _cfg_asr32(r3, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r12 = (r12) & ~(0xfu);
    r3 = (r0) + ((r3 >> 28u));
    r3 = (r3) & ~(0xfu);
    r1 = (r1) - (r12);
    r3 = (r0) - (r3);
    r0 = (r2) + ((r1 << 3u));
    r1 = (r9) + ((r3 << 3u));
    { u32 _a = (r0 + 0x30u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x30u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) ^ (r2);
    r1 = (r1) ^ (r3);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00350520; }
    r0 = _cfg_rd32((r5 + 0x46cu));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x47cu));
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x48u));
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r4 + 0x548u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350520; }
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x528u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a478(r0, r1, r2, r3);
L_00350520:;
    r0 = 0x1u;
    _cfg_wr32((r4 + 0xcu), r0);
    sp = (sp) + (0x5cu);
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
};

// DECOMP_FUNC(0x003e971c, 956)
extern "C" u32 __h18_lift_003e971c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e971c");
extern "C" u32 __h18_lift_003e971c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0x14u);
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x12u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_003e9784; case 1u: goto L_003e9810; case 2u: goto L_003e9828; case 3u: goto L_003e987c; case 4u: goto L_003e98b8; case 5u: goto L_003e98ec; case 6u: goto L_003e9904; case 7u: goto L_003e992c; case 8u: goto L_003e993c; case 9u: goto L_003e994c; case 10u: goto L_003e9978; case 11u: goto L_003e9a08; case 12u: goto L_003e9a20; case 13u: goto L_003e9a38; case 14u: goto L_003e9a80; case 15u: goto L_003e9a98; case 16u: goto L_003e9a50; case 17u: goto L_003e9ab0; default: break; } }
    goto L_003e9820;
L_003e9784:;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_0036a314(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x3cu));
    r0 = 0x8u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e97ec; }
    r1 = (r1) & ~(0x600u);
    _cfg_wr32((r4 + 0x3cu), r1);
    s[1] = _cfg_rd32((r4 + 0x34u));
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = (r4) + (0x30u);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003e97ec; }
    s[1] = _cfg_rd32((r0 + 0x8u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003e97ec; }
    r1 = (r1) | (0x400u);
    _cfg_wr32((r4 + 0x3cu), r1);
    r0 = _cfg_rd32(r0);
    r2 = r4;
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { r0 = (r1) | (0x200u); }
    if (Z) { _cfg_wr32((r2 + 0x3cu), r0); }
L_003e97ec:;
    r0 = r4;
    r0 = __h18_call_002364b0(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00236454(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return __h18_call_00236420(r0, r1, r2, r3);
L_003e9810:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003e9e34(r0, r1, r2, r3);
L_003e9820:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9828:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r4 = (r4 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r4); }
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r1) + (0xcu);
    r1 = (r1) + (0xcu);
    r5 = sp;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    r4 = r0;
    r1 = r5;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002a2db4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r0 + 0x8u), r4);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e987c:;
    _cfg_wr32(sp, r4);
    r1 = _cfg_rd32(r2);
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    r0 = _cfg_rd32((r1 + 0x1cu));
    r1 = (r1 + 0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = 0x0u; }
    r0 = sp;
    r0 = __h18_call_002a2ddc(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e98b8:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x4u);
    r2 = _cfg_rd32((r2 + 0xcu));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = (r4) + (0x4u);
    _cfg_wr32((r4 + 0x10u), r2);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e98ec:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003ea174(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9904:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8(r2); }
    if (Z) { _cfg_wr8((r4 + 0x30u), r0); }
    if (Z) { goto L_003e9820; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8(r2); }
    if (Z) { _cfg_wr8((r4 + 0x1f6u), r0); }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e992c:;
    r0 = _cfg_rd8(r2);
    _cfg_wr8((r4 + 0x24u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e993c:;
    r0 = _cfg_rd8(r2);
    _cfg_wr8((r4 + 0x4u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e994c:;
    r0 = _cfg_rd32((r0 + 0x14u));
    r1 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    r0 = (r4) + (0x4cu);
    r0 = __h18_call_0036a314(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) | (0x800u);
    _cfg_wr32((r4 + 0x88u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9978:;
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, 0x80000000u, N, Z, C, V);
    if (Z) { goto L_003e99b4; }
    (void)_cfg_sub_f(r1, 0x20000000u, N, Z, C, V);
    if (Z) { goto L_003e99e8; }
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e99f4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { { u32 _b = r2; r0 = _cfg_rd32(_b + 0u); r1 = _cfg_rd32(_b + 4u); r2 = _cfg_rd32(_b + 8u); } }
    if (Z) { r4 = (r4) + (0x14u); }
    if (!Z) { goto L_003e9820; }
    goto L_003e99fc;
L_003e99b4:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e99d4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r2); }
    if (Z) { _cfg_wr32((r4 + 0x14u), r0); }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e99d4:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r4 = (r4) + (0x8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e99e8:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
L_003e99f4:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r4 = (r4) + (0x8u);
L_003e99fc:;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a08:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003ea084(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a20:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s(r2);
    if (Z) { _cfg_wr8((r4 + 0xb4u), r0); }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a38:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003e9ba8(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a50:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r4) + (0xb8u);
    r0 = (r4) + (0xb8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((r4 + 0xc4u), s[3]);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xc8u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a80:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003e9ad8(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a98:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003e9ff8(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9ab0:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0xc0u), r2);
    r4 = (r4) + (0xb4u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002698f4, 964)
extern "C" u32 __h18_lift_002698f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002698f4");
extern "C" u32 __h18_lift_002698f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00269b28; }
    s[0] = r3;
    r12 = _cfg_rd8(r0);
    s[1] = 0x3f800000u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (Z) { goto L_00269b40; }
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    s[0] = 0x0u;
    if (Z) { goto L_00269b58; }
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (Z) { goto L_00269bc0; }
L_00269934:;
    r7 = (r0) & (0xffu);
    r6 = (r0 << 16u);
    r4 = (r0 << 8u);
    r6 = (r6 >> 24u);
    s[7] = r6;
    s[4] = r7;
    r4 = (r4 >> 24u);
    r5 = (r0 >> 24u);
    s[6] = r4;
    s[5] = r5;
    s[8] = _cfg_u32(static_cast<float>(s[7]));
    s[7] = _cfg_u32(static_cast<float>(s[4]));
    s[2] = 0x3b808081u;
    r0 = 0x4ea81cu;
    s[6] = _cfg_u32(static_cast<float>(s[6]));
    s[5] = _cfg_u32(static_cast<float>(s[5]));
    r4 = (r0) + (0x110u);
    r7 = (r12 << 16u);
    r5 = (r12 >> 24u);
    s[4] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[2]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x118u), s[4]);
    _cfg_wr32((r0 + 0x11cu), s[7]);
    s[4] = r5;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r4 = (r12 << 8u);
    r6 = (r4 >> 24u);
    r4 = (r7 >> 24u);
    r7 = (r12) & (0xffu);
    s[5] = r6;
    s[6] = r4;
    s[7] = r7;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r12 = (r0) + (0x100u);
    r4 = (r0) + (0x110u);
    s[5] = _cfg_u32(static_cast<float>(s[5]));
    s[6] = _cfg_u32(static_cast<float>(s[6]));
    s[7] = _cfg_u32(static_cast<float>(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x10cu), s[2]);
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x100u), s[4]);
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    _cfg_wr32((r12 + 0x4u), s[4]);
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    _cfg_wr32((r12 + 0x8u), s[4]);
    s[4] = _cfg_rd32((r12 + 0xcu));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    _cfg_wr32((r12 + 0xcu), s[2]);
    s[2] = _cfg_rd32((r0 + 0x110u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x110u), s[2]);
    s[2] = _cfg_rd32((r0 + 0x114u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x114u), s[2]);
    s[2] = _cfg_rd32((r0 + 0x118u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x118u), s[2]);
    s[2] = _cfg_rd32((r0 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x11cu), s[0]);
    s[2] = _cfg_rd32((r0 + 0x110u));
    s[0] = _cfg_rd32((r0 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x104u));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x108u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x108u), s[0]);
    s[2] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x10cu), s[0]);
    r0 = (r0) + (0x100u);
    s[0] = 0x437f0000u;
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_rd32(r0);
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[6] = _cfg_rd32((r0 + 0xcu));
    s[7] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[2] = static_cast<u32>(_cfg_f32(s[4]));
    s[0] = static_cast<u32>(_cfg_f32(s[5]));
    r12 = s[2];
    r0 = s[0];
    s[2] = static_cast<u32>(_cfg_f32(s[7]));
    s[0] = static_cast<u32>(_cfg_f32(s[6]));
    r5 = (r12) & (0xffu);
    r0 = (r0 << 24u);
    r0 = (r0) | ((r5 << 16u));
    r4 = s[2];
    r12 = s[0];
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_rd32((r1 + 0xcu));
    r4 = (r4) & (0xffu);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    r12 = (r12) & (0xffu);
    r0 = (r0) | ((r4 << 8u));
    r12 = (r12) | (r0);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    r0 = s[0];
    r4 = s[2];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N == V) { goto L_00269c70; }
    s[0] = r2;
    s[1] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    goto L_00269c94;
L_00269b28:;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32(r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r0) & ~(0xff000000u);
    r0 = (r0) | ((r1 << 24u));
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00269b40:;
    s[0] = r2;
    r12 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[3]));
    goto L_00269934;
L_00269b58:;
    s[2] = _cfg_rd32((r0 + 0x10u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r4 = s[2];
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_00269b90; }
L_00269b70:;
    s[0] = r2;
    s[2] = r4;
    r12 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0xcu));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[2]));
    goto L_00269934;
L_00269b90:;
    r12 = (r3) - (r4);
    s[2] = r12;
    r4 = (r2) - (r4);
    s[4] = r4;
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    if (!Z) { goto L_00269c60; }
    goto L_00269c68;
L_00269bc0:;
    s[2] = _cfg_rd32((r0 + 0x10u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r4 = s[2];
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00269b70; }
    s[2] = _cfg_rd32((r0 + 0x18u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r12 = s[2];
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_00269c34; }
    r12 = (r12) - (r4);
    s[2] = r12;
    r4 = (r2) - (r4);
    s[4] = r4;
    r12 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((r0 + 0x14u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    if (!Z) { goto L_00269c60; }
    goto L_00269c68;
L_00269c34:;
    r5 = (r3) - (r12);
    s[2] = r5;
    r4 = (r2) - (r12);
    s[4] = r4;
    r12 = _cfg_rd32((r0 + 0x14u));
    r0 = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    if (Z) { goto L_00269c68; }
L_00269c60:;
    s[0] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[2]));
    goto L_00269934;
L_00269c68:;
    s[0] = s[1];
    goto L_00269934;
L_00269c70:;
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_00269c94; }
    r0 = (r3) - (r2);
    r2 = (r3) - (r4);
    s[0] = r0;
    s[1] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
L_00269c94:;
    s[0] = _cfg_rd32(r1);
    r1 = (r12) & ~(0xff000000u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = (r1) | ((r0 << 24u));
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

// DECOMP_FUNC(0x0036886c, 972)
extern "C" u32 __h18_lift_0036886c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036886c");
extern "C" u32 __h18_lift_0036886c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = _cfg_rd32((r1 + 0x8u));
    r7 = _cfg_rd32((r0 + 0x10u));
    { u32 _a = (r4 + 0x14u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r5 = r7;
    r1 = (r1) - (r0);
    (void)_cfg_sub_f(r7, _cfg_asr32(r1, 2u), N, Z, C, V);
    if (N == V) { goto L_003688a8; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x0u; }
    r0 = (r0) + ((r5 << 2u));
    _cfg_wr32((r4 + 0x18u), r0);
    goto L_003688e0;
L_003688a8:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_003688d4; }
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003688d0; }
    r2 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_00368910; }
L_003688d0:;
    r5 = (r1) & ~(0xc0000000u);
L_003688d4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) + ((r5 << 2u));
    _cfg_wr32((r4 + 0x18u), r0);
L_003688e0:;
    r0 = _cfg_rd32((r4 + 0x54u));
    r11 = _cfg_rd32((r0 + 0x18u));
    { u32 _a = (r4 + 0x24u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r10 = r11;
    r1 = (r1) - (r0);
    (void)_cfg_sub_f(r11, _cfg_asr32(r1, 2u), N, Z, C, V);
    if (N == V) { goto L_003689a0; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (N != V) { r10 = 0x0u; }
    r0 = (r0) + ((r10 << 2u));
    _cfg_wr32((r4 + 0x28u), r0);
    goto L_003689e0;
L_00368910:;
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r5 << 2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = (r4) + (0x14u);
    r8 = r0;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_00368968; }
L_0036893c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    r1 = (r1) + (0x4u);
    if (!Z) { _cfg_wr32(r0, r12); }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x4u);
    if (!Z) { goto L_0036893c; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_00368968:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368980; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368980:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x14u), r8);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = (r0) & (0xc0000000u);
    r0 = (r1) | (r5);
    _cfg_wr32((r4 + 0x1cu), r0);
    goto L_003688d4;
L_003689a0:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (N == V) { goto L_003689d4; }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003689cc; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_00368abc; }
L_003689cc:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r10 = (r0) & ~(0xc0000000u);
L_003689d4:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + ((r10 << 2u));
    _cfg_wr32((r4 + 0x28u), r0);
L_003689e0:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    r1 = (~(0x0u));
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_00368a0c; }
L_003689f4:;
    r2 = _cfg_rd32((r4 + 0x14u));
    r7 = _cfg_sub_f(r7, 0x1u, N, Z, C, V);
    r2 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r2, r1);
    if (!Z) { goto L_003689f4; }
L_00368a0c:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (!Z && (N == V)) { r10 = 0x0u; }
    if (Z || (N != V)) { goto L_00368c10; }
L_00368a1c:;
    r0 = _cfg_rd32((r4 + 0x54u));
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368a4c; }
    r0 = (r0) + ((r5 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r1); }
L_00368a4c:;
    r9 = sp;
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r1) + (r0); }
    r0 = _cfg_rd32((r6 + 0x8u));
    if (Z) { r7 = r10; }
    { u32 _a = (r0 + 0x14u); u32 _wb = (r0 + 0x14u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    _cfg_wr32(sp, r0);
    if (Z) { goto L_00368b50; }
    r0 = r7;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r7;
    r0 = r9;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (Z) { goto L_00368b50; }
    r0 = _cfg_rd32(sp);
    r0 = (r1) - (r0);
    r0 = (r0) - (0x1cu);
    r0 = _cfg_asr32(r0, 4u);
    goto L_00368b54;
L_00368abc:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = (r10 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = (r4) + (0x24u);
    r5 = r0;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r8 = 0x0u;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_00368b18; }
L_00368aec:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    r1 = (r1) + (0x4u);
    if (!Z) { _cfg_wr32(r0, r12); }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x4u);
    if (!Z) { goto L_00368aec; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) - (r1);
    r8 = _cfg_asr32(r0, 2u);
L_00368b18:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368b30; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368b30:;
    r0 = (r5) + ((r8 << 2u));
    _cfg_wr32((r4 + 0x28u), r0);
    _cfg_wr32((r4 + 0x24u), r5);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = (r0) & (0xc0000000u);
    r0 = (r1) | (r10);
    _cfg_wr32((r4 + 0x2cu), r0);
    goto L_003689d4;
L_00368b50:;
    r0 = (~(0x0u));
L_00368b54:;
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00368bcc; }
    r3 = _cfg_rd32((r4 + 0x14u));
    r8 = (r8) + (0x1u);
    _cfg_wr32((r3 + (r0 << 2u)), r5);
    r2 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r2 + (r5 << 2u)), r0);
    r1 = _cfg_rd32((r6 + 0x8u));
    { u32 _a = (r1 + 0x14u); u32 _wb = (r1 + 0x14u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = r10; }
    if (!Z) { r1 = (r1) + (r2); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368ba0; }
    r0 = (r1) + ((r0 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = r10; }
    if (!Z) { r1 = (r1) + (r0); }
L_00368ba0:;
    r0 = _cfg_rd32((r1 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_00368c04; case 1u: goto L_00368bdc; case 2u: goto L_00368be4; case 3u: goto L_00368bf0; case 4u: goto L_00368bf8; case 5u: goto L_00368c00; default: break; } }
    goto L_00368c04;
L_00368bcc:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = (~(0x0u));
    _cfg_wr32((r0 + (r5 << 2u)), r1);
    goto L_00368c04;
L_00368bdc:;
    _cfg_wr32((r0 + 0x2b4u), r10);
    goto L_00368c04;
L_00368be4:;
    _cfg_wr32((r0 + 0x2b0u), r10);
    _cfg_wr32((r0 + 0x2acu), r10);
    goto L_00368c04;
L_00368bf0:;
    _cfg_wr32((r0 + 0x2b0u), r10);
    goto L_00368c04;
L_00368bf8:;
    _cfg_wr32((r0 + 0x2d0u), r10);
    goto L_00368c04;
L_00368c00:;
    _cfg_wr32((r0 + 0x2a8u), r10);
L_00368c04:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r11, N, Z, C, V);
    if (N != V) { goto L_00368a1c; }
L_00368c10:;
    _cfg_wr32((r4 + 0x8u), r6);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00368c34; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x80000002u; }
    if (!Z) { r0 = 0x1u; }
L_00368c34:;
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
};

extern "C" u32 __h18_call_0029705c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029705c"); // 0x0029705c
extern "C" u32 __h18_call_00254810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00254810"); // 0x00254810
// DECOMP_FUNC(0x00200488, 984)
extern "C" u32 __h18_lift_00200488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00200488");
extern "C" u32 __h18_lift_00200488(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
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
    r4 = 0x0u;
    r0 = 0x404444u;
    r6 = 0x446fe8u;
    r7 = 0x49f91cu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x14u);
    s[16] = s[0];
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[17] = s[2];
    r0 = _cfg_rd32((r0 + 0xcu));
    s[18] = 0x457a0000u;
    r5 = sp;
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r8 = 0x49e45cu; }
    if (!C || Z) { goto L_0020057c; }
L_002004d4:;
    r1 = ((r4 << 3u)) - (r4);
    r2 = _cfg_rd32((r6 + 0x18u));
    r0 = _cfg_rd32((r7 + 0x34cu));
    r1 = (r1) + ((r1 << 1u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r12 = (r2) + ((r1 << 3u));
    if (Z) { goto L_00200540; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00200508; }
    r0 = _cfg_rd8((r8 + r4));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00200540; }
    goto L_0020056c;
L_00200508:;
    s[1] = _cfg_rd32((r12 + 0x8cu));
    s[0] = _cfg_rd32((r12 + 0x94u));
    s[2] = s[18];
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_00200540; }
    r0 = _cfg_rd8((r8 + r4));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0020056c; }
L_00200540:;
    r12 = (r12) + (0x5cu);
    r0 = (r4) & (0x3u);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    }
    s[9] = s[0];
    r0 = _cfg_rd32((r5 + (r0 << 2u)));
    s[11] = s[2];
    s[10] = s[1];
    r3 = r0;
    r2 = r3;
    r1 = r2;
    r0 = __h18_call_0029705c(r0, r1, r2, r3);
L_0020056c:;
    r0 = _cfg_rd32((r6 + 0x4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { goto L_002004d4; }
L_0020057c:;
    r0 = _cfg_rd32((r6 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r8 = 0x49e65cu; }
    if (!C || Z) { goto L_0020063c; }
L_00200590:;
    r2 = ((r4 << 3u)) - (r4);
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = _cfg_rd32((r7 + 0x34cu));
    r2 = (r2) + ((r2 << 1u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r12 = (r1) + ((r2 << 3u));
    if (Z) { goto L_002005fc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_002005c4; }
    r0 = _cfg_rd8((r8 + r4));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002005fc; }
    goto L_0020062c;
L_002005c4:;
    s[1] = _cfg_rd32((r12 + 0x8cu));
    s[0] = _cfg_rd32((r12 + 0x94u));
    s[2] = s[18];
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_002005fc; }
    r0 = _cfg_rd8((r8 + r4));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0020062c; }
L_002005fc:;
    r1 = (r12) + (0x5cu);
    r0 = (r4) & (0x3u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r1 = (r12) + (0x80u);
    r12 = (r12) + (0x74u);
    r0 = _cfg_rd32((r5 + (r0 << 2u)));
    { u32 _b = r1;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    r3 = r0;
    r2 = r3;
    { u32 _b = r12;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    s[11] = _cfg_rd32(_b + 8u);
    }
    r1 = r2;
    r0 = __h18_call_0029705c(r0, r1, r2, r3);
L_0020062c:;
    r0 = _cfg_rd32((r6 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { goto L_00200590; }
L_0020063c:;
    r0 = _cfg_rd32((r6 + 0xcu));
    r8 = 0xff00ffu;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r9 = 0x49e7dcu; }
    if (!C || Z) { goto L_00200708; }
L_00200654:;
    r1 = ((r5 << 3u)) - (r5);
    r2 = _cfg_rd32((r6 + 0x20u));
    r0 = _cfg_rd32((r7 + 0x34cu));
    r1 = (r1) + ((r1 << 1u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r4 = (r2) + ((r1 << 3u));
    if (Z) { goto L_002006c0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00200688; }
    r0 = _cfg_rd8((r9 + r5));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002006c0; }
    goto L_002006f8;
L_00200688:;
    s[1] = _cfg_rd32((r4 + 0x8cu));
    s[0] = _cfg_rd32((r4 + 0x94u));
    s[2] = s[18];
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_002006c0; }
    r0 = _cfg_rd8((r9 + r5));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002006f8; }
L_002006c0:;
    r1 = (r4) + (0x5cu);
    r0 = r8;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x68u);
    r0 = r8;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x74u);
    r4 = (r4) + (0x5cu);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = r8;
    { u32 _b = r4;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
L_002006f8:;
    r0 = _cfg_rd32((r6 + 0xcu));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!C) { goto L_00200654; }
L_00200708:;
    r0 = _cfg_rd32((r6 + 0x10u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r9 = 0x49e87cu; }
    if (!C || Z) { goto L_00200854; }
L_0020071c:;
    r0 = ((r5 << 3u)) - (r5);
    r1 = _cfg_rd32((r6 + 0x24u));
    r2 = _cfg_rd32((r7 + 0x34cu));
    r0 = (r0) + ((r0 << 1u));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r4 = (r1) + ((r0 << 3u));
    if (Z) { goto L_00200778; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_00200750; }
    r0 = _cfg_rd8((r9 + r5));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002007fc; }
    goto L_00200844;
L_00200750:;
    s[1] = _cfg_rd32((r4 + 0x8cu));
    s[0] = _cfg_rd32((r4 + 0x94u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[18], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_002007f0; }
L_00200778:;
    r1 = (r4) + (0x5cu);
    r0 = (~(0xff00u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x68u);
    r0 = (~(0xff00u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x74u);
    r0 = (~(0xff00u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x80u);
    r4 = (r4) + (0x5cu);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (~(0xff00u));
    { u32 _b = r4;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00200844;
L_002007f0:;
    r0 = _cfg_rd8((r9 + r5));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00200844; }
L_002007fc:;
    r1 = (r4) + (0x5cu);
    r0 = r8;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x68u);
    r0 = r8;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x74u);
    r0 = r8;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x80u);
    r4 = (r4) + (0x5cu);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = r8;
    { u32 _b = r4;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
L_00200844:;
    r0 = _cfg_rd32((r6 + 0x10u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!C) { goto L_0020071c; }
L_00200854:;
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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
;

// DECOMP_FUNC(0x00205020, 996)
extern "C" u32 __h18_lift_00205020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00205020");
extern "C" u32 __h18_lift_00205020(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x564u));
    s[17] = 0x0u;
    s[16] = 0x3f800000u;
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    r9 = 0x1u;
    r7 = 0x0u;
    if (!C) { switch (r0) { case 0u: goto L_00205064; case 1u: goto L_002050b8; case 2u: goto L_00205204; case 3u: goto L_002052ec; case 4u: goto L_0020536c; default: break; } }
    goto L_002053f8;
L_00205064:;
    /* nop/hint */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002053f8; }
    r0 = 0x403754u;
    r1 = 0x0u;
    r0 = __h18_call_002a0c54(r0, r1, r2, r3);
    r0 = 0x40373cu;
    _cfg_wr32((r4 + 0x558u), r7);
    r0 = __h18_call_00263e48(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x55cu), r0);
    r0 = 0x403724u;
    r0 = __h18_call_00263e48(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x560u), r0);
    r0 = 0x40370cu;
    r1 = 0x38u;
    r0 = __h18_call_0029a2d0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x554u), r0);
    /* nop/hint */
    goto L_002053f8;
L_002050b8:;
    r0 = _cfg_rd32((r4 + 0x554u));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x154u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002050dc; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002053f8; }
L_002050dc:;
    r0 = _cfg_rd32((r4 + 0x554u));
    _cfg_wr32((r4 + 0x570u), r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00205148; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00205148; }
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_00254c6c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[0] = s[17];
    r1 = _cfg_rd32((r4 + 0x570u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[0] = s[17];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002872a4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_00205148:;
    r0 = 0x0u;
    r0 = __h18_call_002a0790(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x570u));
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x55cu));
    _cfg_wr32((r4 + 0x558u), r0);
    r0 = __h18_call_002a06dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x55cu));
    r1 = 0x151404u;
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr8((r0 + 0x58u), r9);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x10cu);
    _cfg_wr8((r4 + 0x56cu), r9);
    r1 = _cfg_rd32((r4 + 0x558u));
    r6 = r0;
    r0 = __h18_call_002ae18c(r0, r1, r2, r3);
    r5 = (r4) + (0x400u);
    s[1] = s[16];
    s[0] = _cfg_rd32((r5 + 0x150u));
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c1774(r0, r1, r2, r3);
    r3 = (r4) + (0x400u);
    r2 = (r4) + (0x400u);
    r3 = (r3) + (0x124u);
    r2 = (r2) + (0x118u);
    r1 = r6;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    r5 = (r5) + (0x130u);
    r1 = 0x1u;
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00287990(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r4 = (r4) + (0x400u);
    r4 = (r4) + (0x164u);
    r0 = 0x2u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_002053f8;
L_00205204:;
    r8 = (r4) + (0x400u);
    r0 = _cfg_rd32((r4 + 0x558u));
    r8 = (r8) + (0x158u);
    r0 = __h18_call_0026394c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00205230; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002052ec; }
L_00205230:;
    r0 = _cfg_rd32((r4 + 0x554u));
    r6 = (r4) + (0x400u);
    r6 = (r6) + (0x154u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002b2d48(r0, r1, r2, r3);
    s[18] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002f5070(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r4 + 0x570u));
    r5 = (r4) + (0x570u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x558u));
    r1 = 0x0u;
    r0 = __h18_call_0029c56c(r0, r1, r2, r3);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[18])));
    _cfg_wr32(r5, r7);
    r0 = _cfg_rd32(r6);
    r1 = r7;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x55cu));
    _cfg_wr32(r8, r0);
    r0 = __h18_call_002a06dc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[2] = s[17];
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x55cu));
    r5 = _cfg_rd32((r0 + 0x4u));
    r1 = (r5) + (0x44u);
    r0 = _cfg_rd32((r5 + 0x50u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r5 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x164u);
    _cfg_wr32((r5 + 0x3cu), r0);
    _cfg_wr32((r5 + 0x38u), s[0]);
    r0 = 0x3u;
    _cfg_wr8((r5 + 0x58u), r9);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
L_002052ec:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x10cu);
    r1 = _cfg_rd32((r4 + 0x558u));
    r6 = r0;
    r0 = __h18_call_002ae18c(r0, r1, r2, r3);
    r5 = (r4) + (0x400u);
    s[1] = s[16];
    s[0] = _cfg_rd32((r5 + 0x150u));
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c1774(r0, r1, r2, r3);
    r3 = (r4) + (0x400u);
    r2 = (r4) + (0x400u);
    r3 = (r3) + (0x124u);
    r2 = (r2) + (0x118u);
    r1 = r6;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    r5 = (r5) + (0x130u);
    r1 = 0x1u;
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002053f8;
L_0020536c:;
    r0 = _cfg_rd32((r4 + 0x568u));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x168u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002053e4; }
    r0 = _cfg_rd8((r4 + 0x56cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00205398; }
    r0 = _cfg_rd32((r4 + 0x558u));
    r1 = 0x0u;
    r0 = __h18_call_0029c56c(r0, r1, r2, r3);
L_00205398:;
    r5 = (r4) + (0x400u);
    r0 = _cfg_rd32((r4 + 0x55cu));
    r5 = (r5) + (0x15cu);
    r0 = __h18_call_002637b4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x560u));
    r6 = (r4) + (0x560u);
    r0 = __h18_call_002637b4(r0, r1, r2, r3);
    _cfg_wr32(r5, r7);
    r0 = 0x0u;
    _cfg_wr32(r6, r7);
    r0 = __h18_call_002a7604(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x554u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002a7aa0(r0, r1, r2, r3); }
    _cfg_wr32((r4 + 0x558u), r7);
    _cfg_wr32((r4 + 0x554u), r7);
    r0 = (~(0x0u));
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
    sp += 32u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002053e4:;
    r0 = _cfg_rd32((r4 + 0x554u));
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x568u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
L_002053f8:;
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
    sp += 32u;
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

// DECOMP_FUNC(0x00124714, 1000)
extern "C" u32 __h18_lift_00124714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00124714");
extern "C" u32 __h18_lift_00124714(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4dad60u;
    r10 = 0x200002u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0xcu);
    r9 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_001249d4; }
    r11 = 0x1u;
    s[19] = 0x3f800000u;
    s[18] = 0x0u;
L_00124740:;
    r7 = _cfg_rd32((r9 + 0x8u));
    r9 = _cfg_rd32((r9 + 0x18u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_001249cc; }
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (r10), N, Z);
    if (Z) { goto L_00124764; }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_001249cc; }
L_00124764:;
    r5 = _cfg_rd32((r7 + 0x8u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001248dc; }
    r0 = (r5) + (0x40u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[19]));
    _cfg_vcmp_f(s[1], s[18], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    _cfg_wr32((r5 + 0x40u), s[0]);
    if (Z) { goto L_001247a0; }
    s[16] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    r0 = s[16];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001247a4; }
L_001247a0:;
    s[16] = s[19];
L_001247a4:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x228u));
    s[17] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[16]));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_001247d8; }
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x22cu));
    r3 = _cfg_rd32((r2 + 0x28u));
    r2 = _cfg_rd32((r2 + 0x1cu));
    r0 = r1 + (r0 * r3);
    r4 = _cfg_rd32((r2 + (r0 << 2u)));
L_001247d8:;
    r6 = 0x4722a0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001248dc; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001247f4:;
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_001248ac; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001248dc; }
    r0 = s[16];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x24u));
    if (N != V) { goto L_001248bc; }
    s[0] = s[18];
    _cfg_wr32(r0, s[16]);
    r0 = _cfg_rd32((r4 + 0x34u));
    r1 = 0x0u;
    _cfg_wr32(r0, s[16]);
    r0 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r0 + 0x4u), s[0]);
    r0 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr8((r4 + 0x41u), r11);
    r2 = _cfg_rd32((r5 + 0x50u));
    r6 = _cfg_rd32((r5 + 0x4cu));
    _cfg_wr32((r5 + 0x50u), r1);
    _cfg_wr32((r5 + 0x4cu), r2);
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x4u), r1);
    if (Z) { goto L_00124888; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00124888:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x1u);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32((r5 + 0x38u));
    r0 = r5;
    r0 = __h18_call_0014ec68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001248dc;
L_001248ac:;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001247f4; }
    goto L_001248dc;
L_001248bc:;
    _cfg_wr32(r0, s[17]);
    r0 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32(r0, s[17]);
    r0 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r0 + 0x4u), s[16]);
    r0 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr8((r4 + 0x41u), r11);
L_001248dc:;
    r0 = r5;
    r0 = __h18_call_002b2d48(r0, r1, r2, r3);
    _cfg_vcmp_f(s[0], s[18], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00124928; }
    { u32 _a = (r5 + 0xa0u); u32 _wb = (r5 + 0xa0u); r0 = _cfg_rd32(_a); r5 = _wb; }
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00124928; }
L_00124900:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = (r4) + ((r4 << 1u));
    { u32 _a = (r0 + (r1 << 2u)); u32 _wb = (r0 + (r1 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r0 = __h18_call_002b2cec(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00124900; }
L_00124928:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r7 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001249cc; }
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r7 + 0x18u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001249cc; }
    r0 = _cfg_rd32((r0 + 0x28u));
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z || (N != V)) { goto L_001249cc; }
L_0012495c:;
    r0 = _cfg_rd32((r7 + 0x18u));
    r1 = ((r6 << 3u)) - (r6);
    r4 = 0x0u;
    r5 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_001249a4; }
L_00124978:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) + ((r4 << 5u));
    r3 = r4;
    r0 = (r0) + ((r1 << 2u));
    r2 = r6;
    r1 = r7;
    r0 = __h18_call_00138c30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_00124978; }
L_001249a4:;
    r0 = _cfg_rd32((r7 + 0x8u));
    r2 = sp;
    r1 = r6;
    r0 = __h18_call_002b2ccc(r0, r1, r2, r3);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = (r5) + (0x8u);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    if (N != V) { goto L_0012495c; }
L_001249cc:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00124740; }
L_001249d4:;
    r0 = 0x4dad60u;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00124a18; }
L_001249e4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r4 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00124a10; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (r10), N, Z);
    if (Z) { goto L_00124a08; }
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (Z) { goto L_00124a10; }
L_00124a08:;
    /* nop/hint */
    r0 = __h18_call_00138b38(r0, r1, r2, r3);
L_00124a10:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001249e4; }
L_00124a18:;
    r8 = 0x4dad6cu;
    r7 = 0x0u;
    r4 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r9 = 0x4dadb0u; }
    if (Z) { goto L_00124ac4; }
L_00124a30:;
    r5 = _cfg_rd32((r4 + 0x8u));
    r6 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00124abc; }
    r0 = __h18_call_001384b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00124abc; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = sp;
    r0 = __h18_call_00138330(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    /* nop/hint */
    r0 = __h18_call_002b2b78(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = ((r1) & 0xFFFFu);
    r0 = __h18_call_002a9498(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002b2928(r0, r1, r2, r3);
    r1 = r4;
    r0 = r8;
    r0 = __h18_call_002b288c(r0, r1, r2, r3);
    r0 = 0x4dad60u;
    r2 = 0x0u;
    r1 = r5;
    r0 = __h18_call_002b2814(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x78u));
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z || (N != V)) { goto L_00124ac4; }
L_00124abc:;
    r4 = r6; _cfg_logic_f(r4, N, Z);
    if (!Z) { goto L_00124a30; }
L_00124ac4:;
    sp = (sp) + (0xcu);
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
};

// DECOMP_FUNC(0x00259018, 1032)
extern "C" u32 __h18_lift_00259018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259018");
extern "C" u32 __h18_lift_00259018(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 56u;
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
    _cfg_wr32(sp + 48u, r12);
    _cfg_wr32(sp + 52u, lr);
    r0 = _cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    r5 = r4;
    r10 = r3;
    r6 = _cfg_rd32((sp + 0x38u));
    if (N == V) { goto L_00259040; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = r0;
    goto L_00259080;
L_00259040:;
    /* nop */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop */
    if (Z) { goto L_00259298; }
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00259298; }
    r1 = 0x2u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00259298; }
L_00259080:;
    r7 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r9 = 0x1u;
    r8 = r7;
    if (Z) { goto L_002590b0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = _cfg_rd16s((r4 + 0x1cu)); }
    if (Z) { goto L_002590b0; }
    r0 = r4;
    r0 = __h18_call_00262664(r0, r1, r2, r3);
    r7 = r0;
L_002590b0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002590d4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r8 = _cfg_rd16s((r5 + 0xeu)); }
    if (Z) { goto L_002590d4; }
    r0 = r5;
    r0 = __h18_call_00269e54(r0, r1, r2, r3);
    r8 = r0;
L_002590d4:;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_001ad3bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00259260; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r11 = 0x1u;
    if (Z) { goto L_002591b0; }
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_00259414; }
    r0 = 0x1u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00259414; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_00259144; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002593e4; }
    r0 = 0x3u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00259194; }
L_0025913c:;
    _cfg_wr32(r6, r11);
    goto L_002593e4;
L_00259144:;
    r0 = 0x2u;
    r0 = __h18_call_00262648(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop */
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r4 + 0x2au)); }
    if (!Z) { r0 = (r0) + (0x1u); }
    if (!Z) { goto L_00259180; }
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r7)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x2au));
    r0 = (r0) + (r1);
L_00259180:;
    _cfg_wr16((r4 + 0x2au), r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr16((r4 + 0x2au), r11); }
    goto L_002593e4;
L_00259194:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r7)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    _cfg_wr32(r6, r0);
    /* nop */
    goto L_002593e4;
L_002591b0:;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00259414; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025920c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002593e4; }
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0025913c; }
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    _cfg_wr32(r6, r0);
    /* nop */
    goto L_002593e4;
L_0025920c:;
    r1 = 0x2u;
    r0 = r5;
    r0 = __h18_call_00263194(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r5 + 0x2au)); }
    if (!Z) { r0 = (r0) + (0x1u); }
    if (!Z) { goto L_0025924c; }
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x2au));
    r0 = (r0) + (r1);
L_0025924c:;
    _cfg_wr16((r5 + 0x2au), r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr16((r5 + 0x2au), r11); }
    goto L_002593e4;
L_00259260:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00259280; }
    r0 = 0x1u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00259298; }
    goto L_002592c8;
L_00259280:;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002592a4; }
L_00259298:;
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_002592a4:;
    r1 = _cfg_rd16((r5 + 0x44u));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0032b4ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00259388; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00259384; }
    goto L_00259378;
L_002592c8:;
    r1 = _cfg_rd16((r4 + 0x72u));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0032b4ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002592f0; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { r0 = ((r0) & 0xFFFFu); }
    if (Z) { r0 = __h18_call_00262648(r0, r1, r2, r3); }
    r9 = 0x0u;
L_002592f0:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r7)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop */
    if (Z) { goto L_0025935c; }
    r0 = 0x3u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16s((r4 + 0x2au));
    if (!Z) { r5 = 0x1u; }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_0025935c; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025934c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002593e4; }
    r0 = (r7) - (r0);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z && (N == V)) { r5 = r0; }
    _cfg_wr32(r6, r5);
    goto L_002593e4;
L_0025934c:;
    r0 = (r0) + (r5);
    r9 = 0x0u;
    _cfg_wr16((r4 + 0x2au), r0);
    goto L_00259364;
L_0025935c:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00259414; }
L_00259364:;
    r0 = _cfg_rd16s((r4 + 0x2au));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z || (N != V)) { r7 = r0; }
    _cfg_wr16((r4 + 0x2au), r7);
    goto L_00259414;
L_00259378:;
    r1 = ((r0) & 0xFFFFu);
    r0 = r5;
    r0 = __h18_call_00263194(r0, r1, r2, r3);
L_00259384:;
    r9 = 0x0u;
L_00259388:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_002593fc; }
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16s((r5 + 0x2au));
    if (!Z) { r4 = 0x1u; }
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (N == V) { goto L_002593fc; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_002593ec; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002593e4; }
    r0 = (r8) - (r0);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z && (N == V)) { r4 = r0; }
    _cfg_wr32(r6, r4);
L_002593e4:;
    r9 = 0x0u;
    goto L_00259414;
L_002593ec:;
    r0 = (r0) + (r4);
    r9 = 0x0u;
    _cfg_wr16((r5 + 0x2au), r0);
    goto L_00259404;
L_002593fc:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00259414; }
L_00259404:;
    r0 = _cfg_rd16s((r5 + 0x2au));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z || (N != V)) { r8 = r0; }
    _cfg_wr16((r5 + 0x2au), r8);
L_00259414:;
    sp = (sp) + (0x10u);
    r0 = r9;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0025884c, 1036)
extern "C" u32 __h18_lift_0025884c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025884c");
extern "C" u32 __h18_lift_0025884c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r5 = r0;
    r1 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x54u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002f5240(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    s[17] = 0x3f800000u;
    s[5] = 0x40000000u;
    s[16] = 0x0u;
    r0 = _cfg_rd32((r0 + 0xcu));
    s[7] = 0x80000000u;
    r7 = 0x44ea00u;
    r3 = 0x0u;
    s[0] = _cfg_rd32((r0 + 0x18u));
    s[1] = _cfg_rd32((r0 + 0x14u));
    _cfg_wr32((sp + 0xcu), s[16]);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x10u), s[16]);
    _cfg_wr32((sp + 0x18u), s[16]);
    _cfg_wr32((sp + 0x20u), s[16]);
    _cfg_wr32((sp + 0x28u), s[16]);
    _cfg_wr32((sp + 0x2cu), s[16]);
    _cfg_wr32((sp + 0x38u), s[16]);
    _cfg_wr32((sp + 0x3cu), s[16]);
    s[0] = 0xbf800000u;
    s[6] = _cfg_u32((-_cfg_f32(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[1]));
    r0 = (sp) + (0x40u);
    r2 = r3;
    r1 = (sp) + (0x8u);
    s[4] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[5]));
    s[3] = _cfg_u32(-(_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[5] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[1] = _cfg_u32(-(_cfg_f32(s[2]) * _cfg_f32(s[4])));
    _cfg_wr32((sp + 0x8u), s[6]);
    _cfg_wr32((sp + 0x14u), s[3]);
    _cfg_wr32((sp + 0x1cu), s[5]);
    _cfg_wr32((sp + 0x24u), s[1]);
    _cfg_wr32((sp + 0x30u), s[0]);
    _cfg_wr32((sp + 0x34u), s[7]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0034355c(r0, r1, r2, r3);
    r4 = _cfg_rd32(r7);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r6 = 0x0u;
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
    if (Z) { goto L_00258960; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00258960:;
    s[0] = s[16];
    r4 = _cfg_rd32(r7);
    r0 = 0x6u;
    r0 = __h18_call_00286834(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_002589b0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002589b0:;
    r4 = _cfg_rd32(r7);
    r1 = 0x1u;
    r0 = 0x5u;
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
    if (Z) { goto L_00258a00; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00258a00:;
    r3 = 0x1u;
    r4 = _cfg_rd32(r7);
    r2 = r3;
    r1 = r3;
    r0 = r3;
    r0 = __h18_call_0023d5ac(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x28cu);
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
    if (Z) { goto L_00258a58; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00258a58:;
    r0 = _cfg_rd32((r5 + 0x4u));
    s[3] = 0x430f0000u;
    s[2] = 0x3f000000u;
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((sp + 0x4cu), s[16]);
    _cfg_wr32((sp + 0x50u), s[16]);
    r1 = _cfg_rd16s((r0 + 0x20u));
    r1 = (0x0u) - (r1);
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x48u), s[0]);
    r1 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    s[1] = _cfg_rd32((r1 + 0x18u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x4cu), s[1]);
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd16((r0 + 0x24u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r1 = _cfg_rd32((r1 + 0x14u));
    r0 = (r1) - (r0);
    s[1] = r0;
    r1 = 0x0u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x48u), s[0]);
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_003decdc(r0, r1, r2, r3);
    r2 = 0x1u;
    _cfg_wr32(sp, r2);
    r12 = _cfg_rd32((r5 + 0x4u));
    s[0] = s[17];
    r1 = r0;
    r3 = (~(0x0u));
    r2 = (sp) + (0x48u);
    r0 = r12;
    r0 = __h18_call_0023e180(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x28cu);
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
    if (Z) { goto L_00258b44; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00258b44:;
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_00258b88; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00258b88:;
    r0 = _cfg_rd32(r7);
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
    if (Z) { goto L_00258bcc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00258bcc:;
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_00258c10; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00258c10:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00258c44;
L_00258c44:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    sp = (sp) + (0x54u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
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

// DECOMP_FUNC(0x0012ecdc, 1040)
extern "C" u32 __h18_lift_0012ecdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012ecdc");
extern "C" u32 __h18_lift_0012ecdc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp = (sp) - (0x24u);
    r4 = r0;
    r8 = r2;
    if (Z) { goto L_0012ed08; }
    r0 = _cfg_rd32(r1);
    r2 = 0x4000000au;
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { r7 = r1; }
    if (Z) { goto L_0012ed0c; }
L_0012ed08:;
    r7 = 0x0u;
L_0012ed0c:;
    r0 = _cfg_rd32((sp + 0x30u));
    r2 = 0x4u;
    r1 = 0x29cu;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r7 + 0xb4u));
    r1 = _cfg_rd32((r7 + 0xbcu));
    r10 = 0x0u;
    r2 = (r0) & (0xffu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r7) + (0xbcu);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r10; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_0012ed78; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0012ed8c; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x30u)); }
    if (Z) { r0 = __h18_call_0013e224(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0012ed94;
L_0012ed78:;
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = __h18_call_0013e558(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012ed94;
L_0012ed8c:;
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = __h18_call_0013e60c(r0, r1, r2, r3);
L_0012ed94:;
    r6 = r0;
    r0 = (r5) & ~(0xffu);
    r11 = (r0) | (0x1u);
    r0 = _cfg_rd32((r7 + 0xb8u));
    r1 = _cfg_rd32((r7 + 0xc0u));
    r2 = (r0) & (0xffu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r7) + (0xc0u);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r10; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_0012ede8; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0012edfc; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x30u)); }
    if (Z) { r0 = __h18_call_0013e5a4(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0012ee04;
L_0012ede8:;
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = __h18_call_0013ed2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012ee04;
L_0012edfc:;
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = __h18_call_0013ecc4(r0, r1, r2, r3);
L_0012ee04:;
    r5 = r0;
    r0 = (r8) & ~(0xffu);
    r1 = 0x1u;
    r0 = (r0) | (r1);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(sp);
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = r0; }
    if (Z) { goto L_0012eeb4; }
    _cfg_wr32((sp + 0x18u), r5);
    r2 = (sp) + (0x10u);
    _cfg_wr8((sp + 0x14u), r11);
    r3 = (sp) + (0x4u);
    _cfg_wr8((sp + 0x1cu), r1);
    _cfg_wr32((sp + 0x10u), r6);
    _cfg_wr32(sp, r2);
    r1 = (sp) + (0x18u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r10);
    }
    r5 = r10;
    r1 = _cfg_rd32((sp + 0x30u));
    r9 = 0x1u;
    r6 = r5;
    s[0] = _cfg_rd32((r7 + 0xc4u));
    r3 = r8;
    r2 = r7;
    r0 = __h18_call_0013f9b8(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012eeb4; }
    r0 = _cfg_rd8((sp + 0x14u));
    r8 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012eeb4; }
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r0);
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012eeb4:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x18u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0012eef8; }
    r0 = _cfg_rd8((sp + 0x1cu));
    r8 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012eef8; }
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r0);
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012eef8:;
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((sp + 0x30u));
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f070; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012ef3c; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0012f070; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0012f070; }
L_0012ef3c:;
    r0 = _cfg_rd32((r7 + 0xcu));
    r9 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012f070; }
    r1 = (r4) + (0x1cu);
    r3 = _cfg_rd32((r4 + 0x18u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x1u;
    r3 = (r1) - (r3);
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_0012f04c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1 << 1u); }
    if (Z) { r8 = 0x1u; }
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (N == V) { goto L_0012f04c; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012ef9c; }
    r0 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_0012efa4; }
L_0012ef9c:;
    r0 = r10;
    goto L_0012f064;
L_0012efa4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r8 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r10 = r0;
    r0 = (r4) + (0x18u);
    r1 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(sp, r1);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r10; }
    if (Z) { goto L_0012f00c; }
L_0012efdc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_0012efdc; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (r1);
    r0 = _cfg_asr32(r0, 2u);
    _cfg_wr32(sp, r0);
L_0012f00c:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f028; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012f028:;
    r0 = _cfg_rd32(sp);
    r0 = (r10) + ((r0 << 2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x18u), r10);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r8);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x1u;
L_0012f04c:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r1, r9); }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r1 = (r1) + (0x4u);
    _cfg_wr32((r4 + 0x1cu), r1);
L_0012f064:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r9 + 0xcu), r0); }
L_0012f070:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f0ac; }
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f0ac; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012f0ac:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r11))); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0012f0e0; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012f0e0:;
    sp = (sp) + (0x34u);
    r0 = r7;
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

// DECOMP_FUNC(0x00347d74, 1044)
extern "C" u32 __h18_lift_00347d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00347d74");
extern "C" u32 __h18_lift_00347d74(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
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
    r4 = r0;
    r8 = 0x44ea00u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x64u);
    r0 = _cfg_rd32((r0 + 0x60u));
    r1 = _cfg_rd32((r4 + 0x14u));
    s[16] = 0x3f800000u;
    s[17] = 0xc1300000u;
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((sp + 0x10u), s[16]);
    _cfg_wr32((sp + 0x14u), s[16]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x18u), s[16]);
    _cfg_wr32((sp + 0x1cu), s[0]);
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), s[16]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[16]);
    _cfg_wr32((sp + 0xcu), s[0]);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r2 = (r4) + (0x18u);
    r1 = (sp) + (0x20u);
    r0 = r4;
    r0 = __h18_call_0023b73c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x60u));
    r6 = 0x4u;
    r7 = 0x8u;
    r0 = 0x0u;
    r1 = _cfg_rd32(r1);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00347e74; }
L_00347e18:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = (r0) + ((r0 << 2u));
    r3 = _cfg_rd32((r4 + 0x64u));
    r12 = (r7) + ((r2 << 2u));
    r12 = (r12) + (r1);
    r5 = (r6) + ((r2 << 2u));
    s[0] = _cfg_rd32(r12);
    r9 = (r1) + ((r2 << 2u));
    r2 = (r1) + (r5);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    r1 = (r0) + ((r0 << 1u));
    r2 = _cfg_rd32(r2);
    s[1] = _cfg_rd32(r9);
    r1 = (r3) + ((r1 << 2u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r1, s[1]);
    _cfg_wr32((r1 + 0x4u), r2);
    _cfg_wr32((r1 + 0x8u), s[0]);
    r1 = _cfg_rd32((r4 + 0x60u));
    r1 = _cfg_rd32(r1);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00347e18; }
L_00347e74:;
    r1 = _cfg_rd32((r4 + 0x60u));
    r0 = _cfg_rd32((r4 + 0x64u));
    r3 = 0x0u;
    r1 = _cfg_rd32(r1);
    r12 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r1 = r0;
    if (!C || Z) { goto L_00347f50; }
L_00347e94:;
    r5 = (sp) + (0x24u);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[7] = _cfg_rd32((sp + 0x54u));
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_rd32(r0);
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[0]));
    { u32 _b = r5;
    s[8] = _cfg_rd32(_b + 0u);
    s[9] = _cfg_rd32(_b + 4u);
    }
    r5 = (sp) + (0x34u);
    s[18] = _cfg_rd32((sp + 0x58u));
    s[6] = _cfg_rd32((sp + 0x5cu));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[0]));
    { u32 _b = r5;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    r5 = (sp) + (0x44u);
    s[19] = _cfg_rd32((sp + 0x50u));
    s[3] = _cfg_rd32((sp + 0x2cu));
    s[11] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[0]));
    { u32 _b = r5;
    s[14] = _cfg_rd32(_b + 0u);
    s[15] = _cfg_rd32(_b + 4u);
    }
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[19]) * _cfg_f32(s[2])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[18]) * _cfg_f32(s[1])));
    s[10] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[0]));
    s[4] = _cfg_rd32((sp + 0x3cu));
    s[13] = _cfg_rd32((sp + 0x30u));
    s[5] = _cfg_rd32((sp + 0x4cu));
    s[17] = _cfg_rd32((sp + 0x40u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[10]) * _cfg_f32(s[2])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[9]) * _cfg_f32(s[1])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[13]) * _cfg_f32(s[2])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[12]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[17]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[15]) * _cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[6]));
    r2 = r1;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    r1 = (r1) + (0xcu);
    s[2] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[3]));
    r0 = (r0) + (0xcu);
    s[3] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r2 + 0x8u), s[0]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    if (C && !Z) { goto L_00347e94; }
L_00347f50:;
    r1 = _cfg_rd32(r8);
    r0 = _cfg_rd32((r4 + 0x60u));
    r5 = (r1) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r0 = _cfg_rd32((r0 + 0x28u));
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00347fa0; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_00347fa0:;
    r0 = 0x44ea00u;
    r1 = 0x0u;
    r5 = _cfg_rd32(r0);
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00347ff8; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_00347ff8:;
    /* nop/hint */
    r0 = __h18_call_0025760c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x64u));
    r1 = _cfg_rd32((r4 + 0x4u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_rd32((r1 + 0xcu));
    s[4] = _cfg_rd32((r1 + 0x10u));
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00241e74(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x60u));
    r5 = 0x1u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = 0x10u; }
    if (!Z && (N == V)) { r8 = 0xcu; }
    if (Z || (N != V)) { goto L_003480a8; }
L_00348040:;
    r2 = (r5) + ((r5 << 2u));
    r3 = _cfg_rd32((r4 + 0x4u));
    r1 = (r5) + ((r5 << 1u));
    r12 = (r10) + ((r2 << 2u));
    r0 = _cfg_rd32((r4 + 0x64u));
    r2 = (r8) + ((r2 << 2u));
    r9 = (r7) + ((r1 << 2u));
    r12 = (r12) + (r3);
    r11 = (r6) + ((r1 << 2u));
    r2 = (r2) + (r3);
    r9 = (r9) + (r0);
    r3 = (r0) + (r11);
    r0 = (r0) + ((r1 << 2u));
    s[4] = _cfg_rd32(r12);
    s[0] = _cfg_rd32(r0);
    s[3] = _cfg_rd32(r2);
    s[2] = _cfg_rd32(r9);
    s[1] = _cfg_rd32(r3);
    r0 = sp;
    r0 = __h18_call_00241e74(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x60u));
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00348040; }
L_003480a8:;
    { u32 _a = (r4 + 0x4u); u32 _wb = (r4 + 0x4u); r1 = _cfg_rd32(_a); r4 = _wb; }
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = (r1) + (0x20u);
    r0 = (r0) + (0xcu);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = sp;
    r0 = __h18_call_00241e74(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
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
    if (Z) { goto L_00348120; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00348120:;
    /* nop/hint */
    goto L_00348134;
L_00348134:;
    r0 = _cfg_rd32(r5);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_0034817c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0034817c:;
    sp = (sp) + (0x64u);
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

// DECOMP_FUNC(0x003bc470, 1064)
extern "C" u32 __h18_lift_003bc470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc470");
extern "C" u32 __h18_lift_003bc470(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    r4 = r0;
    r5 = r1;
    r7 = r2;
    r8 = r3;
    r1 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r9 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r6 = r0;
    if (N != V) { goto L_003bc4b4; }
    r0 = r9;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_003bc5e8; }
L_003bc4b4:;
    r5 = r6;
L_003bc4b8:;
    r1 = 0x74u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32(r4, r6);
    _cfg_wr32((r4 + 0x4u), r6);
    _cfg_wr32((r4 + 0x8u), r6);
    _cfg_wr32((r4 + 0xcu), r6);
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x10u), r6);
    _cfg_wr32((r4 + 0x14u), r6);
    _cfg_wr32((r4 + 0x30u), s[0]);
    _cfg_wr32((r4 + 0x34u), s[0]);
    r0 = _cfg_rd8s((r5 + 0xdu));
    r1 = 0x80000000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0x1fu), r0);
    r0 = _cfg_rd8s((r5 + 0xeu));
    if (!Z && (N == V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    _cfg_wr8((r4 + 0x20u), r0);
    if (Z || (N != V)) { _cfg_wr8((r4 + 0x1fu), r7); }
    if (Z || (N != V)) { _cfg_wr8((r4 + 0x20u), r8); }
    r2 = _cfg_rd32((r5 + 0x10u));
    r0 = 0x40000000u;
    _cfg_wr32((r4 + 0x24u), r2);
    r3 = _cfg_rd32(r5);
    r2 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) & ((r3 << 19u));
    r2 = (r2) & ~(0x40000000u);
    r0 = (r0) | (r2);
    _cfg_wr32((r4 + 0x18u), r0);
    r2 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x80000000u);
    r1 = (r1) & ((r2 << 19u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = _cfg_rd16((r5 + 0x14u));
    _cfg_wr32(r4, r1);
    r1 = _cfg_rd16((r5 + 0x16u));
    _cfg_wr32((r4 + 0x4u), r1);
    r1 = _cfg_rd16((r5 + 0x18u));
    _cfg_wr32((r4 + 0x8u), r1);
    r1 = _cfg_rd16((r5 + 0x1au));
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = _cfg_rd16((r5 + 0x1cu));
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = _cfg_rd16((r5 + 0x1eu));
    _cfg_wr32((r4 + 0x14u), r1);
    r1 = _cfg_rd8((r5 + 0x28u));
    (void)_cfg_sub_f(r1, 0x30u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x38u), r6); }
    if (Z) { goto L_003bc598; }
    r1 = (r5) + (0x28u);
    r7 = (r4) + (0x38u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
L_003bc598:;
    r1 = _cfg_rd32(r5);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r0 = (r0) | (0x10000u); }
    if (!Z) { _cfg_wr32((r4 + 0x18u), r0); }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003bc5c0; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) | (0x20000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc5c0:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_003bc5d8; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) | (0x600000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc5d8:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { goto L_003bc618; }
    goto L_003bc60c;
L_003bc5e8:;
    r0 = 0x433158u;
    r1 = r5;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003897ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = r0; }
    if (Z) { r0 = (r5) + ((r5 << 1u)); }
    if (Z) { r5 = (r6) + ((r0 << 5u)); }
    goto L_003bc4b8;
L_003bc60c:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) | (0x40000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc618:;
    r0 = _cfg_rd32(r5);
    r7 = 0x800000u;
    r10 = 0x1000000u;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = 0x2000000u;
    r2 = 0x4000000u;
    if (!Z) { r0 = (r0) | (0x80000u); }
    if (!Z) { _cfg_wr32((r4 + 0x18u), r0); }
    r12 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x800000u);
    r3 = 0x8000000u;
    r8 = 0x4u;
    r7 = (r7) & ((r12 << 15u));
    r0 = (r0) | (r7);
    _cfg_wr32((r4 + 0x18u), r0);
    r11 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x1000000u);
    r12 = 0x20000000u;
    r7 = 0x2u;
    r11 = (r10) & ((r11 << 15u));
    r0 = (r0) | (r11);
    _cfg_wr32((r4 + 0x18u), r0);
    lr = _cfg_rd32(r5);
    r0 = (r0) & ~(0x2000000u);
    r9 = 0x8u;
    r10 = 0x10u;
    r1 = (r1) & ((lr << 20u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x4000000u);
    r11 = 0x20u;
    r1 = (r2) & ((r1 << 20u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x8000000u);
    r1 = (r3) & ((r1 << 20u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x20000000u);
    r1 = (r12) & ((r1 << 19u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r4 + 0x1cu));
    r2 = (r2 << 18u);
    r1 = (r1) & ~(0x1u);
    r1 = (r1) | ((r2 >> 31u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd32(r5);
    r1 = (r1) & ~(0x2u);
    r2 = (r7) & ((r2 >> 22u));
    r1 = (r1) | (r2);
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd32(r5);
    r1 = (r1) & ~(0x4u);
    r2 = (r8) & ((r2 >> 22u));
    r1 = (r1) | (r2);
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd16((r5 + 0x4u));
    r1 = (r1) & ~(0x8u);
    _cfg_wr16((r4 + 0x28u), r2);
    r2 = _cfg_rd16((r5 + 0x6u));
    _cfg_wr16((r4 + 0x2au), r2);
    r2 = _cfg_rd32(r5);
    r2 = (r9) & ((r2 >> 22u));
    r1 = (r1) | (r2);
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd32(r5);
    r1 = (r1) & ~(0x10u);
    r2 = (r10) & ((r2 >> 22u));
    r1 = (r1) | (r2);
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd32(r5);
    r1 = (r1) & ~(0x20u);
    r2 = (r11) & ((r2 >> 22u));
    r1 = (r1) | (r2);
    _cfg_wr32((r4 + 0x1cu), r1);
    r1 = _cfg_rd32(r5);
    r1 = (r1 << 15u);
    r1 = (r1 >> 29u);
    r1 = (r1) - (0x1u);
    _cfg_wr8((r4 + 0x1eu), r1);
    r1 = _cfg_rd8((r5 + 0x8u));
    _cfg_wr8((r4 + 0x2cu), r1);
    r1 = _cfg_rd8((r5 + 0x9u));
    _cfg_wr8((r4 + 0x2du), r1);
    r1 = _cfg_rd8((r5 + 0xau));
    _cfg_wr8((r4 + 0x2eu), r1);
    r1 = _cfg_rd8((r5 + 0xbu));
    _cfg_wr8((r4 + 0x2fu), r1);
    r1 = _cfg_rd16((r5 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) | (0x10000000u); }
    if (!Z) { _cfg_wr16((r4 + 0x48u), r1); }
    if (!Z) { _cfg_wr32((r4 + 0x18u), r0); }
    if (Z) { _cfg_wr16((r4 + 0x48u), r6); }
    r0 = _cfg_rd16((r5 + 0x3au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x4au), r6); }
    if (Z) { goto L_003bc7c8; }
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr16((r4 + 0x4au), r0);
    r0 = (r1) | (0x10000000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc7c8:;
    r0 = _cfg_rd16((r5 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x4cu), r6); }
    if (Z) { goto L_003bc7e8; }
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr16((r4 + 0x4cu), r0);
    r0 = (r1) | (0x10000000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc7e8:;
    r0 = _cfg_rd16((r5 + 0x3eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x4eu), r6); }
    if (Z) { goto L_003bc808; }
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr16((r4 + 0x4eu), r0);
    r0 = (r1) | (0x10000000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc808:;
    r0 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bc828; }
    s[0] = r0;
    s[1] = 0x3c23d70au;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x34u), s[0]);
L_003bc828:;
    r0 = _cfg_rd16((r5 + 0x40u));
    r1 = (r5) + (0x48u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x64u; }
    _cfg_wr16((r4 + 0x50u), r0);
    r0 = _cfg_rd16((r5 + 0x40u));
    _cfg_wr16((r4 + 0x52u), r0);
    r0 = _cfg_rd16((r5 + 0x42u));
    _cfg_wr16((r4 + 0x54u), r0);
    r0 = (0x3bc854u) + (0x30u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x56u), r6); }
    if (Z) { goto L_003bc894; }
    r0 = _cfg_rd32((r5 + 0x44u));
    _cfg_wr32((r4 + 0x58u), r0);
    r0 = (r5) + (0x48u);
    r5 = _cfg_rd32((r5 + 0x5cu));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    goto L_003bc888;
L_003bc888:;
    _cfg_wr32((r4 + 0x70u), r5);
    r4 = (r4) + (0x5cu);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
L_003bc894:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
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

// DECOMP_FUNC(0x00191730, 1076)
extern "C" u32 __h18_lift_00191730(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_00191730");
extern "C" u32 __h18_lift_00191730(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[384];
    _cfg_zero_sp(sp_buf, 384u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 352));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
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
    r5 = r1;
    r8 = r0; _cfg_logic_f(r8, N, Z);
    r4 = r2;
    r7 = r3;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0xdcu);
    r0 = (sp) + (0x124u);
    s[21] = s[0];
    s[17] = s[1];
    s[16] = s[2];
    { u32 _b = r0;
    r6 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    r11 = _cfg_rd32(_b + 12u);
    }
    if (Z) { goto L_00191b10; }
    r0 = 0x476634u;
    s[22] = 0x3f800000u;
    s[23] = 0x0u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_001917c4; }
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001917c4; }
    r0 = 0x4efd6cu;
    r1 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[22]);
    _cfg_wr32(_b + 4u, s[23]);
    }
    _cfg_wr32((r0 + 0x8u), s[23]);
    _cfg_wr32((r0 + 0xcu), s[23]);
    _cfg_wr32((r0 + 0x10u), s[23]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[22]);
    _cfg_wr32(_b + 4u, s[23]);
    }
    _cfg_wr32((r0 + 0x1cu), s[23]);
    _cfg_wr32((r0 + 0x20u), s[23]);
    _cfg_wr32((r0 + 0x24u), s[23]);
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[22]);
    _cfg_wr32(_b + 4u, s[23]);
    }
    r0 = 0x476634u;
    r0 = r0;
L_001917c4:;
    r1 = 0x4efd6cu;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    _cfg_vcmp_f(s[21], s[23], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { r0 = _cfg_rd32(r6); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((r6 + 0x4u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V); }
    if (Z) { goto L_00191918; }
    s[1] = _cfg_rd32(r4);
    s[4] = _cfg_rd32((r4 + 0x8u));
    s[2] = 0x3f000000u;
    s[0] = _cfg_rd32((r4 + 0x4u));
    s[3] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[2])));
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    r1 = 0x3f800000u;
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32((sp + 0x18u), r0);
    s[20] = 0x80000000u;
    r2 = (sp) + (0x40u);
    s[18] = _cfg_u32((-_cfg_f32(s[1])));
    s[19] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((sp + 0x1cu), s[18]);
    { u32 _a = (sp + 0x20u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), s[19]);
    _cfg_wr32((sp + 0x30u), r0);
    { u32 _a = (sp + 0x34u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x3cu), s[20]);
    r1 = (sp) + (0x10u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    { u32 _a = r6; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (sp) + (0x40u);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = 0x0u;
    { u32 _a = (sp + 0x20u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x30u), r0);
    _cfg_wr32((sp + 0x34u), r0);
    _cfg_wr32((sp + 0x38u), s[22]);
    _cfg_wr32((sp + 0x3cu), r0);
    r1 = (sp) + (0x10u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    s[0] = 0x43800000u;
    s[1] = 0x3b360b61u;
    r1 = 0x1u;
    s[0] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[0]));
    r0 = (sp) + (0x10u);
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = s[23];
    s[0] = s[23];
    r0 = __h18_call_00292c7c(r0, r1, r2, r3);
    r2 = (sp) + (0x40u);
    r1 = (sp) + (0x10u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    s[1] = _cfg_u32((-_cfg_f32(s[18])));
    r1 = 0x0u;
    s[0] = _cfg_u32((-_cfg_f32(s[19])));
    r0 = 0x3f800000u;
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x18u), r1);
    _cfg_wr32((sp + 0x1cu), s[1]);
    _cfg_wr32((sp + 0x20u), r1);
    { u32 _a = (sp + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x2cu), s[0]);
    s[2] = _cfg_u32((-_cfg_f32(s[20])));
    _cfg_wr32((sp + 0x30u), r1);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x34u), r1);
    r2 = (sp) + (0x40u);
    _cfg_wr32((sp + 0x3cu), s[2]);
    r1 = (sp) + (0x10u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
L_00191918:;
    _cfg_wr32((sp + 0x10u), s[16]);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), s[16]);
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x30u), r0);
    _cfg_wr32((sp + 0x34u), r0);
    _cfg_wr32((sp + 0x38u), s[16]);
    r2 = (sp) + (0x40u);
    _cfg_wr32((sp + 0x3cu), r0);
    r1 = (sp) + (0x10u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_rd32(r4);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x88u), s[1]);
    _cfg_wr32((sp + 0x8cu), r0);
    _cfg_wr32((sp + 0x90u), s[17]);
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[3] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32(r4);
    r6 = (sp) + (0x88u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x94u), s[0]);
    _cfg_wr32((sp + 0x98u), s[2]);
    _cfg_wr32((sp + 0x9cu), s[17]);
    s[2] = _cfg_rd32(r4);
    s[3] = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r4 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0xa0u), s[2]);
    _cfg_wr32((sp + 0xa4u), r0);
    _cfg_wr32((sp + 0xa8u), s[17]);
    s[5] = _cfg_rd32((r4 + 0xcu));
    s[6] = _cfg_rd32((r4 + 0x8u));
    r0 = (sp) + (0xacu);
    { u32 _b = r4;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((sp + 0xb4u), s[17]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    if (Z) { goto L_001919f8; }
    s[4] = 0x43810000u;
    s[1] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x88u), s[1]);
    _cfg_wr32((sp + 0x94u), s[0]);
    _cfg_wr32((sp + 0xa0u), s[2]);
    _cfg_wr32((sp + 0xacu), s[3]);
L_001919f8:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { { u32 _b = r5; s[16] = _cfg_rd32(_b + 0u); s[17] = _cfg_rd32(_b + 4u); s[18] = _cfg_rd32(_b + 8u); } }
    if (Z) { goto L_00191a14; }
    s[0] = _cfg_rd32((r5 + 0x4u));
    s[16] = _cfg_rd32(r5);
    s[18] = _cfg_rd32((r5 + 0x8u));
    s[17] = _cfg_u32((-_cfg_f32(s[0])));
L_00191a14:;
    r4 = 0x0u;
L_00191a18:;
    r1 = (sp) + (0x40u);
    r0 = (r4) + ((r4 << 1u));
    r5 = (r6) + ((r0 << 2u));
    r2 = r5;
    r0 = r2;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32(r5, s[0]);
    s[0] = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    _cfg_wr32((r5 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    _cfg_wr32((r5 + 0x8u), s[0]);
    if (N != V) { goto L_00191a18; }
    r8 = (r8) + (0x14u);
    { u32 _b = r7;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    s[5] = _cfg_rd32((r7 + 0x8u));
    s[4] = _cfg_rd32((r7 + 0xcu));
    { u32 _b = r8;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[12] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[8]));
    s[13] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[7]));
    s[16] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[6]));
    s[15] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    if (Z) { goto L_00191ab0; }
    s[0] = s[12];
    s[12] = s[16];
    s[16] = s[0];
L_00191ab0:;
    r0 = _cfg_rd32((sp + 0x134u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00191ac8; }
    s[0] = s[13];
    s[13] = s[15];
    s[15] = s[0];
L_00191ac8:;
    r0 = (sp) + (0x88u);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[16]);
    _cfg_wr32((sp + 0x4u), s[13]);
    _cfg_wr32(sp, s[16]);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    if (Z) { goto L_00191b40; }
    s[14] = s[12];
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    s[4] = _cfg_u32((-_cfg_f32(s[4])));
    r3 = _cfg_rd32((sp + 0x120u));
    s[7] = _cfg_u32((-_cfg_f32(s[7])));
    s[10] = _cfg_u32((-_cfg_f32(s[10])));
    r2 = r3;
    r1 = r2;
    r0 = r1;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_00191b10:;
    sp = (sp) + (0xdcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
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
L_00191b40:;
    r3 = _cfg_rd32((sp + 0x120u));
    s[14] = s[12];
    r2 = r3;
    r1 = r2;
    r0 = r1;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    sp = (sp) + (0xdcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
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

// DECOMP_FUNC(0x00334bf4, 1112)
extern "C" u32 __h18_lift_00334bf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00334bf4");
extern "C" u32 __h18_lift_00334bf4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0x84u);
    r0 = _cfg_rd32(r0);
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00334c58; case 1u: goto L_00334d04; case 2u: goto L_00334d38; case 3u: goto L_00334d48; case 4u: goto L_00334d70; case 5u: goto L_00334d80; case 6u: goto L_00334d90; case 7u: goto L_00334da0; case 8u: goto L_00334db0; case 9u: goto L_00334e3c; case 10u: goto L_00334e54; case 11u: goto L_00334e64; case 12u: goto L_00334ecc; case 13u: goto L_00334edc; case 14u: goto L_00334f5c; case 15u: goto L_00334f6c; case 16u: goto L_00334f7c; default: break; } }
    goto L_00334fac;
L_00334c58:;
    r7 = 0x435d48u;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00334fac; }
    r0 = _cfg_rd32(r7);
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x9u;
    r0 = __h18_call_0027e668(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334ce4; }
    r6 = (r5) + (0x4000u);
    r6 = (r6) + (0x4a0u);
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x40000000u), N, Z);
    if (!Z) { goto L_00334cdc; }
    r0 = 0x2u;
    r0 = __h18_call_00270298(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    r0 = 0x1u;
    r1 = (r1) | (0x40000000u);
    _cfg_wr32(r6, r1);
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00334cdc; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_00334cdc:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027e5fc(r0, r1, r2, r3);
L_00334ce4:;
    r0 = 0x1u;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334d1c; }
    goto L_00334fac;
L_00334d04:;
    r0 = 0x435d48u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00334fac; }
L_00334d1c:;
    r0 = 0x2u;
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x84u);
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00334374(r0, r1, r2, r3);
L_00334d38:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00334374(r0, r1, r2, r3);
L_00334d48:;
    r2 = 0x1e88u;
    r0 = r4;
    r2 = _cfg_rd32((r2 + r1));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00334fac; }
    r2 = 0x4u;
    _cfg_wr32(r0, r2);
    sp = (sp) + (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00240ac0(r0, r1, r2, r3);
L_00334d70:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00240ac0(r0, r1, r2, r3);
L_00334d80:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00334a6c(r0, r1, r2, r3);
L_00334d90:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0033445c(r0, r1, r2, r3);
L_00334da0:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002409dc(r0, r1, r2, r3);
L_00334db0:;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0023fc3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334ec4; }
    r1 = 0x400u;
    r0 = r5;
    r0 = __h18_call_0023f8f8(r0, r1, r2, r3);
    r1 = 0x1e98u;
    r3 = (r5) + (0x1e00u);
    r0 = 0x4u;
    r3 = (r3) + (0x9du);
    r2 = _cfg_rd32((r1 + r5));
L_00334de8:;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r1) + ((r0 << 6u));
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (!Z) { _cfg_logic_f((r1) & (0x400u), N, Z); }
    if (Z) { goto L_00334e14; }
    r1 = _cfg_rd8(r3);
    r1 = (r1) + (0x1u);
    _cfg_wr8(r3, r1);
L_00334e14:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x36u, N, Z, C, V);
    if (N != V) { goto L_00334de8; }
    r2 = 0xau;
    _cfg_wr32(r4, r2);
    sp = (sp) + (0x84u);
    r0 = r4;
    r1 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0023f65c(r0, r1, r2, r3);
L_00334e3c:;
    r2 = 0xau;
    _cfg_wr32(r4, r2);
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0023f65c(r0, r1, r2, r3);
L_00334e54:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0023f65c(r0, r1, r2, r3);
L_00334e64:;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_00240578(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00334ea0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r0);
L_00334ea0:;
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = sp;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0xcu;
    _cfg_wr32(r4, r0);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_00240158(r0, r1, r2, r3);
L_00334ec4:;
    sp = (sp) + (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00334ecc:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00240158(r0, r1, r2, r3);
L_00334edc:;
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00334f00; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_00334f00:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00334f24; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_00334f24:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334ec4; }
    r1 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r1);
    r0 = 0xeu;
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x84u);
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0023fd38(r0, r1, r2, r3);
L_00334f5c:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0023fd38(r0, r1, r2, r3);
L_00334f6c:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002407a8(r0, r1, r2, r3);
L_00334f7c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = r4;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (!C || Z) { goto L_00334fac; }
    r0 = 0x434290u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e92c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00334fb8; }
L_00334fac:;
    sp = (sp) + (0x84u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00334fb8:;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00240618(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334ec4; }
    r4 = 0x4342c8u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002273e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334ec4; }
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x634u));
    _cfg_logic_f((r0) & (0x80000u), N, Z);
    if (!Z) { goto L_00334fac; }
    r0 = r5;
    r0 = __h18_call_0023f640(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x634u));
    r1 = (r1) & ~(0x4000u);
    _cfg_wr32((r0 + 0x634u), r1);
    r0 = __h18_call_002273ac(r0, r1, r2, r3);
    sp = (sp) + (0x84u);
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002a409c, 1116)
extern "C" u32 __h18_lift_002a409c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a409c");
extern "C" u32 __h18_lift_002a409c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r0 = _cfg_rd32(r0);
    { u32 _a = (r0 + 0x20u); u32 _wb = (r0 + 0x20u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (0x1cu); }
    r0 = _cfg_rd32(r5);
    if (Z) { r4 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x1cu));
    r6 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_002a410c; }
L_002a40dc:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_00156d40(r0, r1, r2, r3); }
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_002a40dc; }
L_002a410c:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x88u); u32 _wb = (r0 + 0x88u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (0x1cu); }
    r0 = _cfg_rd32(r5);
    if (Z) { r4 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x84u));
    r6 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_002a4170; }
L_002a4140:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a247c(r0, r1, r2, r3); }
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_002a4140; }
L_002a4170:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x80u); u32 _wb = (r0 + 0x80u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (0x1cu); }
    r0 = _cfg_rd32(r5);
    if (Z) { r4 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x7cu));
    r6 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_002a41d4; }
L_002a41a4:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a247c(r0, r1, r2, r3); }
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_002a41a4; }
L_002a41d4:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x78u); u32 _wb = (r0 + 0x78u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (0x1cu); }
    r0 = _cfg_rd32(r5);
    if (Z) { r4 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x74u));
    r6 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_002a4238; }
L_002a4208:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a247c(r0, r1, r2, r3); }
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_002a4208; }
L_002a4238:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x70u); u32 _wb = (r0 + 0x70u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (0x1cu); }
    r0 = _cfg_rd32(r5);
    if (Z) { r4 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x6cu));
    r6 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_002a429c; }
L_002a426c:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a247c(r0, r1, r2, r3); }
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_002a426c; }
L_002a429c:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x68u); u32 _wb = (r0 + 0x68u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (0x1cu); }
    r0 = _cfg_rd32(r5);
    if (Z) { r4 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x64u));
    r6 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_002a4300; }
L_002a42d0:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a247c(r0, r1, r2, r3); }
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_002a42d0; }
L_002a4300:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (0x1cu); }
    r0 = _cfg_rd32(r5);
    if (Z) { r4 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x24u));
    r6 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_002a4364; }
L_002a4334:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002c3568(r0, r1, r2, r3); }
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_002a4334; }
L_002a4364:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x40u); u32 _wb = (r0 + 0x40u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (0x1cu); }
    r0 = _cfg_rd32(r5);
    if (Z) { r4 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x3cu));
    r6 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_002a43c8; }
L_002a4398:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_00156e7c(r0, r1, r2, r3); }
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_002a4398; }
L_002a43c8:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x58u); u32 _wb = (r0 + 0x58u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (0x1cu); }
    r0 = _cfg_rd32(r5);
    if (Z) { r4 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x54u));
    r6 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_002a442c; }
L_002a43fc:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_00156c88(r0, r1, r2, r3); }
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_002a43fc; }
L_002a442c:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x50u); u32 _wb = (r0 + 0x50u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (0x1cu); }
    r0 = _cfg_rd32(r5);
    if (Z) { r4 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    r6 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_002a4490; }
L_002a4460:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_00156cb4(r0, r1, r2, r3); }
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_002a4460; }
L_002a4490:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x30u); u32 _wb = (r0 + 0x30u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (0x1cu); }
    r0 = _cfg_rd32(r5);
    if (Z) { r4 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x2cu));
    r5 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_002a44f4; }
L_002a44c4:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_00156bf8(r0, r1, r2, r3); }
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_002a44c4; }
L_002a44f4:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014b6c0, 1120)
extern "C" u32 __h18_lift_0014b6c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014b6c0");
extern "C" u32 __h18_lift_0014b6c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r2;
    sp = (sp) - (0x10u);
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r7 = r3;
    r2 = (r2) + (r1);
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    r1 = (r2) & ~(r1);
    r2 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) + (0x58u);
    r6 = r0;
    r1 = (r1) + (r2);
    r2 = (r2) - (0x1u);
    r1 = (r1) - (0x1u);
    r1 = (r1) & ~(r2);
    r1 = (r1) + ((r8 << 2u));
    _cfg_wr32(r0, r1);
    if (Z || (N != V)) { goto L_0014bb18; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r9 = 0x0u;
    r3 = (r0) - (0x1u);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x2d8u;
    _cfg_wr32(sp, r0);
    r0 = 0x1u;
    r0 = (r0) & ~(r7); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0014b808; }
    r1 = _cfg_rd32((sp + 0x4u));
    r10 = _cfg_rd32((r5 + 0x290u));
    r1 = (r1) + (0x200u);
    r1 = (r1) + (0xd7u);
    r1 = (r1) & ~(r3);
    r0 = (r1) + ((r10 << 2u));
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    _cfg_wr32(sp, r0);
    if (Z || (N != V)) { goto L_0014b808; }
    r2 = _cfg_rd32((r5 + 0x294u));
    r4 = 0xcu;
L_0014b770:;
    r0 = (r5) + (0x294u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r9; }
    r12 = _cfg_rd32((r0 + (r1 << 2u)));
    r0 = (r0 + (r1 << 2u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r12); }
    if (Z) { r0 = r9; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0) & (0xffu);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0014b7b8; case 1u: goto L_0014b7b8; case 2u: goto L_0014b7c0; case 3u: goto L_0014b7c8; case 4u: goto L_0014b7d0; default: break; } }
    goto L_0014b7d8;
L_0014b7b8:;
    r0 = 0x1u;
    goto L_0014b7dc;
L_0014b7c0:;
    r0 = 0x2u;
    goto L_0014b7dc;
L_0014b7c8:;
    r0 = 0x3u;
    goto L_0014b7dc;
L_0014b7d0:;
    r0 = 0x4u;
    goto L_0014b7dc;
L_0014b7d8:;
    r0 = 0x0u;
L_0014b7dc:;
    r12 = _cfg_rd32((sp + 0x4u));
    lr = _cfg_rd32(sp);
    r0 = (r4) + ((r0 << 2u));
    r1 = (r1) + (0x1u);
    r12 = (r12) + (lr);
    r12 = (r12) - (0x1u);
    r12 = (r12) & ~(r3);
    r0 = (r0) + (r12);
    (void)_cfg_sub_f(r10, r1, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z && (N == V)) { goto L_0014b770; }
L_0014b808:;
    r0 = 0x20u;
    r0 = (r0) & ~(r7); _cfg_logic_f(r0, N, Z);
    if (Z) { r4 = 0x0u; }
    if (Z) { r10 = 0x274u; }
    if (!Z) { goto L_0014b858; }
L_0014b81c:;
    r0 = (r10) + ((r4 << 2u));
    r0 = (r0) + (r5);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_0014b84c; }
    r1 = sp;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_0014ce9c(r0, r1, r2, r3);
L_0014b84c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0014b81c; }
L_0014b858:;
    r0 = 0x40u;
    r0 = (r0) & ~(r7); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0014b890; }
    r1 = _cfg_rd32((r5 + 0x280u));
    r0 = (r5) + (0x280u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_0014b890; }
    r1 = sp;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_0014ce9c(r0, r1, r2, r3);
L_0014b890:;
    _cfg_logic_f((r7) & (0x780u), N, Z);
    if (Z) { goto L_0014bacc; }
    r2 = _cfg_rd32((r5 + 0x288u));
    r0 = (r5) + (0x288u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r9; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014bacc; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r3 = (r1) + (r0);
    r1 = (r0) - (0x1u);
    r0 = (r3) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0xf4u);
    _cfg_wr32(sp, r0);
    r0 = 0x100u;
    r0 = (r0) & ~(r7); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0014bacc; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = (r5) + (0x288u);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r9; }
    r2 = (r0) + (0x28u);
    r3 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014bacc; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x28u);
    if (!Z) { r0 = (r0) + (r3); }
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32(sp);
    if (Z) { r0 = r9; }
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x18u);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r0); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014b978; }
    { u32 _a = sp; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0xcu);
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x10u);
    _cfg_wr32(sp, r2);
L_0014b978:;
    r3 = _cfg_rd32((r0 + 0x4u));
    r2 = (r0) + (0x4u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014b9bc; }
    { u32 _a = sp; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0xcu);
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x10u);
    _cfg_wr32(sp, r2);
L_0014b9bc:;
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = (r0) + (0x8u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ba00; }
    { u32 _a = sp; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0xcu);
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x10u);
    _cfg_wr32(sp, r2);
L_0014ba00:;
    r3 = _cfg_rd32((r0 + 0xcu));
    r2 = (r0) + (0xcu);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ba44; }
    { u32 _a = sp; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0xcu);
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x10u);
    _cfg_wr32(sp, r2);
L_0014ba44:;
    r3 = _cfg_rd32((r0 + 0x10u));
    r2 = (r0) + (0x10u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ba90; }
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32(sp);
    r2 = (r2) + (r3);
    r3 = _cfg_rd32((sp + 0x4u));
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0xcu);
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x10u);
    _cfg_wr32(sp, r2);
L_0014ba90:;
    r2 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r9 = (r2) + (r0); }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014bacc; }
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r2);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0xcu);
    r0 = (r0) + (r2);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0x10u);
    _cfg_wr32(sp, r0);
L_0014bacc:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = (r0) * (r8);
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((r6 + 0x4u));
    r0 = (r0) + (r1);
    r1 = _cfg_rd32(r6);
    r3 = (r2) - (0x1u);
    r0 = (r0) - (r2);
    r1 = (r1) + (r2);
    r1 = (r1) - (0x1u);
    r1 = (r1) & ~(r3);
    r0 = (r0) + (r1);
    _cfg_wr32(r6, r0);
L_0014bb18:;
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
    return r0;
};

// DECOMP_FUNC(0x003a1abc, 1124)
extern "C" u32 __h18_lift_003a1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003a1abc");
extern "C" u32 __h18_lift_003a1abc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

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
    r6 = (r0) + (0x860u);
    r5 = (r4) + (0x15c00u);
    r0 = _cfg_rd32((r0 + 0x860u));
    r5 = (r5) + (0x148u);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_003a1b54; }
    r0 = __h18_call_0029a25c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1f1c; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1b38; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1f1c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003a1b38; }
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    s[0] = 0x0u;
    r0 = _cfg_rd32(r5);
    s[1] = 0xc6fa0000u;
    s[2] = s[0];
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029a2b0(r0, r1, r2, r3);
L_003a1b38:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1b88; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (!Z) { r0 = 0x0u; }
    r0 = __h18_call_0029a020(r0, r1, r2, r3);
L_003a1b54:;
    r0 = r4;
    r0 = __h18_call_0022fd54(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0022fcf8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0022fcc8(r0, r1, r2, r3);
    r8 = 0x44dfd0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = 0x0u;
    if (!Z) { goto L_003a1bcc; }
    goto L_003a1b9c;
L_003a1b88:;
    r0 = 0x1u;
    r0 = __h18_call_0029a020(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a1b54;
L_003a1b9c:;
    r7 = (r4) + (0x10000u);
    r7 = (r7) + (0x5d00u);
    r0 = _cfg_rd16s((r7 + 0x4cu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1bcc; }
    r0 = __h18_call_0022fc98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003a1cf4; }
    goto L_003a1ce0;
L_003a1bcc:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_003a1e18; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    _cfg_wr8((r4 + 0x1eu), r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1c4c; }
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1c5c; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a1c5c; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1c5c; }
L_003a1c4c:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1c64; }
    goto L_003a1c90;
L_003a1c5c:;
    r0 = _cfg_rd32((r8 + 0x40u));
    goto L_003a1ccc;
L_003a1c64:;
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1cc8; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a1cc8; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1cc8; }
L_003a1c90:;
    r0 = _cfg_rd32((r4 + 0x860u));
    r0 = _cfg_rd32((r8 + (r0 << 3u)));
    _cfg_wr32(r6, r0);
L_003a1c9c:;
    /* nop/hint */
    r0 = __h18_call_0022fc8c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0023046c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1e10; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_003a1cd4; }
    goto L_003a1df0;
L_003a1cc8:;
    r0 = _cfg_rd32((r8 + 0x48u));
L_003a1ccc:;
    _cfg_wr32((r4 + 0x860u), r0);
    goto L_003a1c9c;
L_003a1cd4:;
    r0 = 0x2u;
L_003a1cd8:;
    r0 = __h18_call_0029a020(r0, r1, r2, r3);
    goto L_003a1e18;
L_003a1ce0:;
    r0 = _cfg_rd16s((r7 + 0x4eu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003a1e18; }
L_003a1cf4:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_003a1e18; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    _cfg_wr8((r4 + 0x1eu), r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1d74; }
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1d84; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a1d84; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1d84; }
L_003a1d74:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1d8c; }
    goto L_003a1db8;
L_003a1d84:;
    r0 = _cfg_rd32((r8 + 0x44u));
    goto L_003a1e08;
L_003a1d8c:;
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1e04; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a1e04; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1e04; }
L_003a1db8:;
    r0 = _cfg_rd32((r4 + 0x860u));
    r0 = (r8) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r6, r0);
L_003a1dc8:;
    /* nop/hint */
    r0 = __h18_call_0022fc8c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0023046c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1e10; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_003a1cd4; }
L_003a1df0:;
    r0 = 0x0u;
    goto L_003a1cd8;
L_003a1e04:;
    r0 = _cfg_rd32((r8 + 0x4cu));
L_003a1e08:;
    _cfg_wr32((r4 + 0x860u), r0);
    goto L_003a1dc8;
L_003a1e10:;
    r0 = 0x1u;
    goto L_003a1cd8;
L_003a1e18:;
    /* nop/hint */
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1ee0; }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r1 = 0x1u;
    r0 = (r4) + (0x3a8u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002329dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    r1 = 0x11u;
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    r0 = (r4) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    if (Z) { goto L_003a1f1c; }
    r6 = (r4) + (0x15c00u);
    r6 = (r6) + (0x124u);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1f10; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (Z) { _cfg_wr32(r6, r0); }
    if (Z) { goto L_003a1f10; }
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32(r6, r0);
    r0 = 0x0u;
    r0 = __h18_call_002306ec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1f04; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r5, r9);
    /* nop/hint */
    goto L_003a1f04;
L_003a1ee0:;
    /* nop/hint */
    r0 = __h18_call_00256750(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1f04; }
    r0 = __h18_call_00232a48(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0022fbc0(r0, r1, r2, r3);
L_003a1f04:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_003a1f1c; }
L_003a1f10:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_0022f9c8(r0, r1, r2, r3);
L_003a1f1c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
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

// DECOMP_FUNC(0x003a4818, 1124)
extern "C" u32 __h18_lift_003a4818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003a4818");
extern "C" u32 __h18_lift_003a4818(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp = (sp) - (0x5cu);
    r0 = 0x0u;
    r9 = r0;
    _cfg_wr32((sp + 0x50u), r0);
L_003a4830:;
    r1 = (r0) + ((r0 << 11u));
    r0 = (r0) + (0x1u);
    r1 = (r5) + ((r1 << 1u));
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x94u);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    _cfg_wr16(r1, r9);
    if (N != V) { goto L_003a4830; }
    r6 = _cfg_rd8((r5 + 0x14u));
    r8 = _cfg_rd32((r5 + 0x18u));
    r10 = (~(0x0u));
    r1 = 0x0u;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00230aa8(r0, r1, r2, r3);
    r7 = r0;
    r4 = 0x0u;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00230a90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_003a48c4; }
L_003a4884:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r4 << 3u));
    r0 = (r7) + ((r0 << 3u));
    r1 = _cfg_rd16((r0 + 0x24u));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x20u)); }
    if (Z) { (void)_cfg_sub_f(r0, r8, N, Z, C, V); }
    if (!Z) { goto L_003a48ac; }
    r10 = r4;
    goto L_003a48c4;
L_003a48ac:;
    r4 = (r4) + (0x1u);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00230a90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_003a4884; }
L_003a48c4:;
    r1 = r10;
    r0 = (sp) + (0x58u);
    r0 = __h18_call_003a6694(r0, r1, r2, r3);
    r7 = r0;
    r1 = r10;
    r0 = (sp) + (0x58u);
    r0 = __h18_call_003a6640(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003a4be0; }
    r0 = (r5) + (0xc00u);
    r0 = (r0) + (0x94u);
    _cfg_wr32((sp + 0x44u), r0);
    r0 = (r5) + (0x1c00u);
    r0 = (r0) + (0x96u);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = (r5) + (0x2c00u);
    r0 = (r0) + (0x98u);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = (r5) + (0x3c00u);
    r0 = (r0) + (0x9au);
    _cfg_wr32((sp + 0x34u), r0);
    r0 = (r5) + (0x4c00u);
    r0 = (r0) + (0x9cu);
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = (r5) + (0x5c00u);
    r0 = (r0) + (0x9eu);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = (r5) + (0x6000u);
    r0 = (r0) + (0xca0u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = (r5) + (0x7c00u);
    r0 = (r0) + (0xa2u);
    _cfg_wr32((sp + 0x14u), r0);
L_003a494c:;
    r0 = (r7) + ((r4 << 3u));
    r6 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a4be0; }
    r0 = __h18_call_003a04a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a4bd4; }
    r11 = 0x0u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r10 = r11;
    if (!Z) { goto L_003a498c; }
    r0 = r6;
    r0 = __h18_call_00343e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r11 = 0x1u; }
L_003a498c:;
    r0 = r6;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003a4bd4; case 1u: goto L_003a4b8c; case 2u: goto L_003a49c4; case 3u: goto L_003a4a0c; case 4u: goto L_003a4a6c; case 5u: goto L_003a4ab4; case 6u: goto L_003a4afc; case 7u: goto L_003a4b44; case 8u: goto L_003a4a54; default: break; } }
    goto L_003a4bd4;
L_003a49c4:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x0u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a49ec; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a49ec:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x44u));
    r2 = r11;
    goto L_003a4bd0;
L_003a4a0c:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x1u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4a34; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4a34:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x3cu));
    r2 = r11;
    goto L_003a4bd0;
L_003a4a54:;
    r1 = ((r6) & 0xFFFFu);
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = 0x0u;
    r2 = r11;
    _cfg_wr32(sp, r9);
    goto L_003a4bd0;
L_003a4a6c:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x2u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4a94; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4a94:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x34u));
    r2 = r11;
    goto L_003a4bd0;
L_003a4ab4:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x3u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4adc; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4adc:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = r11;
    goto L_003a4bd0;
L_003a4afc:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x4u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4b24; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4b24:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r2 = r11;
    goto L_003a4bd0;
L_003a4b44:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x5u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4b6c; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4b6c:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    r2 = r11;
    goto L_003a4bd0;
L_003a4b8c:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x0u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4bb4; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4bb4:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x14u));
    r2 = r11;
L_003a4bd0:;
    r0 = __h18_call_00230680(r0, r1, r2, r3);
L_003a4bd4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_003a494c; }
L_003a4be0:;
    r4 = 0x0u;
    r1 = 0x9u;
    r7 = 0x1u;
L_003a4bec:;
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_003a4c68; }
L_003a4bfc:;
    r2 = (r4) + ((r4 << 11u));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = (r4) + ((r4 << 1u));
    r2 = (r5) + ((r2 << 1u));
    r0 = ((r4 << 5u)) - (r0);
    r2 = (r2) + (0x1c00u);
    r6 = (r5) + ((r0 << 2u));
    _cfg_wr32(sp, r7);
    r2 = _cfg_rd16((r2 + 0x94u));
    r0 = (r6) + (0x880u);
    r3 = 0x0u;
    r0 = __h18_call_002338c4(r0, r1, r2, r3);
    r0 = (r6) + (0x880u);
    r1 = 0x1u;
    r0 = r0;
    r0 = (r6) + (0x880u);
    r1 = 0x0u;
    _cfg_wr8((r6 + 0x88du), r7);
    r0 = __h18_call_002305c8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N == V) { goto L_003a4c70; }
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V); }
    r1 = 0x9u;
    if (Z) { r1 = 0xau; }
    if (!Z) { goto L_003a4bec; }
L_003a4c68:;
    r0 = 0x1u;
    goto L_003a4bfc;
L_003a4c70:;
    r0 = _cfg_rd32((sp + 0x50u));
    sp = (sp) + (0x5cu);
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
};

// DECOMP_FUNC(0x001191e8, 1160)
extern "C" u32 __h18_lift_001191e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001191e8");
extern "C" u32 __h18_lift_001191e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
#endif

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
    r1 = 0x43e278u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x10u);
    r4 = _cfg_rd32(r1);
    s[21] = 0x43700000u;
    s[17] = 0x43c80000u;
    s[19] = s[21];
    s[18] = s[17];
    r1 = _cfg_rd8((r4 + 0xe94u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00119220; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[19] = 0x43f00000u; }
L_00119220:;
    r0 = 0x0u;
    s[16] = s[19];
    r0 = __h18_call_002c00e8(r0, r1, r2, r3);
    r6 = _cfg_rd32((r4 + 0xe90u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011924c; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0011924c; }
    r6 = (r6) - (0x1u);
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (N != V) { r6 = 0x1u; }
L_0011924c:;
    r9 = 0x44ea00u;
    r1 = 0x0u;
    r0 = 0x1u;
    r5 = _cfg_rd32(r9);
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r8 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001192a4; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r8);
L_001192a4:;
    r0 = _cfg_rd32((r4 + 0xed0u));
    s[23] = 0x40000000u;
    s[20] = 0x0u;
    _cfg_logic_f((r0) & (0xffu), N, Z);
    r10 = 0x1u;
    if (Z) { goto L_001193c4; }
    r7 = _cfg_rd32((r4 + 0xfe8u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001192e8; }
    s[0] = r6;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[23];
    r0 = __h18_call_002b9cf8(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[19]) / _cfg_f32(s[0]));
    s[19] = s[1];
    s[1] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[0]));
    s[18] = s[1];
L_001192e8:;
    s[1] = _cfg_rd32((r7 + 0x14u));
    s[0] = _cfg_rd32((r7 + 0x18u));
    _cfg_wr32((r7 + 0x3cu), r10);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r7 + 0x40u), r10);
    r5 = _cfg_rd32(r9);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    s[22] = _cfg_u32(_cfg_f32(s[19]) / _cfg_f32(s[1]));
    s[19] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[0]));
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
    if (Z) { goto L_00119350; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r8);
L_00119350:;
    r0 = _cfg_rd32(r9);
    r1 = r7;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[13] = s[20];
    _cfg_wr32((sp + 0xcu), s[19]);
    r0 = (r4) + (0xc00u);
    s[15] = s[19];
    s[14] = s[22];
    _cfg_wr32((sp + 0x8u), s[13]);
    _cfg_wr32((sp + 0x4u), s[13]);
    _cfg_wr32(sp, s[13]);
    s[2] = _cfg_rd32((r0 + 0x2c4u));
    r3 = _cfg_rd32((r4 + 0xed0u));
    s[12] = s[22];
    s[11] = s[2];
    r1 = r3;
    s[8] = s[2];
    s[5] = s[2];
    s[10] = _cfg_rd32((r0 + 0x2b4u));
    s[9] = _cfg_rd32((r0 + 0x2a4u));
    s[7] = _cfg_rd32((r0 + 0x2b0u));
    s[6] = _cfg_rd32((r0 + 0x2a0u));
    s[4] = _cfg_rd32((r0 + 0x2acu));
    s[3] = _cfg_rd32((r0 + 0x29cu));
    s[1] = _cfg_rd32((r0 + 0x2a8u));
    s[0] = _cfg_rd32((r0 + 0x298u));
    r2 = r1;
    r0 = r1;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_001193c4:;
    r0 = _cfg_rd32((r4 + 0xed4u));
    _cfg_logic_f((r0) & (0xffu), N, Z);
    if (Z) { goto L_001194b0; }
    r1 = _cfg_rd32((r4 + 0xfdcu));
    s[0] = s[17];
    r0 = (r1) + (0x14u);
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r1 + 0x3cu), r8);
    _cfg_wr32((r1 + 0x40u), r8);
    r0 = _cfg_rd32(r9);
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[19] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[3]));
    s[18] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r5 = _cfg_rd32(r9);
    r2 = 0x0u;
    r1 = 0x7u;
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
    if (Z) { goto L_00119448; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r8);
L_00119448:;
    s[0] = s[20];
    _cfg_wr32((sp + 0xcu), s[18]);
    r1 = (r4) + (0xc00u);
    s[7] = s[21];
    s[3] = s[17];
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32(sp, s[0]);
    s[2] = _cfg_rd32((r1 + 0x2c4u));
    r3 = _cfg_rd32((r4 + 0xed4u));
    s[15] = s[18];
    s[14] = s[19];
    r0 = r3;
    s[13] = s[0];
    s[12] = s[19];
    s[11] = s[2];
    s[10] = s[7];
    s[9] = s[3];
    s[8] = s[2];
    s[6] = s[0];
    s[5] = s[2];
    s[4] = s[0];
    s[1] = s[0];
    r2 = r0;
    r1 = r0;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_001194b0:;
    r0 = _cfg_rd32((r4 + 0xed8u));
    _cfg_logic_f((r0) & (0xffu), N, Z);
    if (Z) { goto L_001195b4; }
    r5 = _cfg_rd32(r9);
    r2 = 0x0u;
    r1 = 0x1u;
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
    if (Z) { goto L_00119504; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r8);
L_00119504:;
    s[18] = s[17];
    s[0] = s[23];
    r5 = _cfg_rd32((r4 + 0xfe4u));
    s[1] = 0x3f800000u;
    r0 = __h18_call_002b9cf8(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r5 + 0x18u));
    r1 = r5;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[0]));
    s[0] = _cfg_rd32((r5 + 0x14u));
    _cfg_wr32((r5 + 0x3cu), r10);
    _cfg_wr32((r5 + 0x40u), r10);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = _cfg_rd32(r9);
    s[16] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[3]));
    s[18] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[0] = s[20];
    _cfg_wr32((sp + 0xcu), s[16]);
    r0 = (r4) + (0xc00u);
    s[7] = s[21];
    s[3] = s[17];
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32(sp, s[0]);
    s[2] = _cfg_rd32((r0 + 0x2c4u));
    r3 = _cfg_rd32((r4 + 0xed8u));
    s[15] = s[16];
    s[14] = s[18];
    r0 = r3;
    s[13] = s[0];
    s[12] = s[18];
    s[11] = s[2];
    s[10] = s[7];
    s[9] = s[3];
    s[8] = s[2];
    s[6] = s[0];
    s[5] = s[2];
    s[4] = s[0];
    s[1] = s[0];
    r2 = r0;
    r1 = r0;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_001195b4:;
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    goto L_001195e4;
L_001195e4:;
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
    if (Z) { goto L_00119620; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
L_00119620:;
    r0 = _cfg_rd32(r9);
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
    if (Z) { goto L_00119664; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
L_00119664:;
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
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

// DECOMP_FUNC(0x003a3570, 1160)
extern "C" u32 __h18_lift_003a3570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a3570");
extern "C" u32 __h18_lift_003a3570(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a36a8; }
    r9 = 0x323232ffu;
    r5 = (r4) + (0x400u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r6 = 0x0u;
    r8 = 0x4u;
    r5 = (r5) + (0x54u);
    if (Z) { goto L_003a3770; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (!Z) { goto L_003a38c8; }
    r0 = _cfg_rd32((r4 + 0x168u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x16cu));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r10 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r10;
    r0 = (r4) + (0x380u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a38c8; }
    r0 = __h18_call_00291154(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3634; }
    r0 = __h18_call_00291140(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x4u);
    r0 = sp;
    r0 = __h18_call_0022ebcc(r0, r1, r2, r3);
    r1 = r9;
    r0 = (r0) + (0x40u);
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_003a3634:;
    /* nop */
    r0 = __h18_call_0029111c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a38c8; }
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r1 = r9;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { return __h18_call_003a39c0(r0, r1, r2, r3); }
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0x860u), r0);
    r0 = r4;
    r0 = __h18_call_0023046c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
    _cfg_wr32((r4 + 0x4u), r8);
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    return __h18_call_002303c8(r0, r1, r2, r3);
L_003a36a8:;
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_003a3714; }
    r0 = _cfg_rd32((r4 + 0x160u));
    r1 = (0x3a36c0u) + (0x2d8u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x168u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
L_003a36d0:;
    r0 = _cfg_rd32((r4 + 0x168u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = (r0) | (0x4u);
    _cfg_wr32(r4, r0);
    r0 = r4;
    r0 = __h18_call_0022e9ac(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_0022e8d4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0x3a8u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    return __h18_call_003a39f0(r0, r1, r2, r3);
L_003a3714:;
    r0 = _cfg_rd8((r4 + 0x1du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3748; }
    r0 = _cfg_rd32((r4 + 0x160u));
    r1 = (0x3a372cu) + (0x278u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x168u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003a36d0;
L_003a3748:;
    r0 = _cfg_rd32((r4 + 0x160u));
    r1 = (0x3a3754u) + (0x260u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x168u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003a36d0;
L_003a3770:;
    r0 = _cfg_rd32((r4 + 0x168u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x16cu));
    /* nop */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r10 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r10;
    r0 = (r4) + (0x380u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a38c8; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0xf00u);
    _cfg_wr32(r4, r0);
    r0 = __h18_call_00291154(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a3814; }
    r0 = __h18_call_00291140(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    r1 = _cfg_rd32(r0);
    r0 = sp;
    r0 = __h18_call_0022ebcc(r0, r1, r2, r3);
    r1 = r9;
    r0 = (r0) + (0x40u);
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_003a3814:;
    /* nop */
    r0 = __h18_call_0029111c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a38c8; }
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r1 = r9;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a38b4; }
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    r5 = (r4) + (0x15c00u);
    r0 = _cfg_rd32(r0);
    r9 = (r4) + (0x15c00u);
    r5 = (r5) + (0x13cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = (r9) + (0x12cu);
    if (Z) { goto L_003a38cc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003a3908; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003a3970; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003a38c8; }
    r0 = 0x8u;
    _cfg_wr32((r4 + 0x860u), r0);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0022fe4c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r8);
    r4 = (r4 + 0x4u);
    _cfg_wr32((r4 + 0x4u), r6);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    return __h18_call_00297128(r0, r1, r2, r3);
L_003a38b4:;
    r0 = 0x1u;
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    r0 = 0xcu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
L_003a38c8:;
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
L_003a38cc:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0022e9ac(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a3920; }
    r0 = 0x15d65u;
    r1 = 0x1u;
    r5 = (r4) + (r0);
    r0 = r4;
    _cfg_wr8(r5, r7);
    r0 = __h18_call_0022e8d4(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_003a3968;
L_003a3908:;
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_0022e9ac(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a394c; }
L_003a3920:;
    r0 = _cfg_rd32(r9);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x860u), r0);
    r0 = r4;
    r0 = __h18_call_0023046c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
    _cfg_wr32((r4 + 0x4u), r8);
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    return __h18_call_002303c8(r0, r1, r2, r3);
L_003a394c:;
    r5 = (r4) + (0x15c00u);
    r5 = (r5) + (0x164u);
    r1 = 0x2u;
    r0 = r4;
    _cfg_wr8(r5, r7);
    r0 = __h18_call_0022e8d4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r8);
L_003a3968:;
    _cfg_wr8(r5, r6);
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
L_003a3970:;
    r0 = 0x7u;
    _cfg_wr32((r4 + 0x860u), r0);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0023046c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r8);
    r4 = (r4 + 0x4u);
    _cfg_wr32((r4 + 0x4u), r6);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    return __h18_call_00297128(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00122990, 1176)
extern "C" u32 __h18_lift_00122990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00122990");
extern "C" u32 __h18_lift_00122990(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r7 = 0x4655c0u;
    r1 = 0x868u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(r7, r0);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r4 = 0x0u;
    r6 = 0x4u;
    r5 = 0x1u;
    _cfg_wr8((r0 + 0x18u), r4);
    _cfg_wr8((r0 + 0x19u), r4);
    _cfg_wr32((r0 + 0x10u), r6);
    _cfg_wr32((r0 + 0x14u), r6);
    _cfg_wr8((r0 + 0x1au), r5);
    _cfg_wr8((r0 + 0x1bu), r4);
    _cfg_wr32((r0 + 0x1cu), r4);
    _cfg_wr8((r0 + 0x30u), r4);
    _cfg_wr32((r0 + 0x20u), r4);
    _cfg_wr32((r0 + 0x24u), r4);
    r2 = 0x405u;
    _cfg_wr32((r0 + 0x28u), r4);
    r3 = (r0) + (0x34u);
    _cfg_wr32((r0 + 0x2cu), r4);
    r1 = (r5) + (0x900u);
    _cfg_wr8((r0 + 0x3cu), r4);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (r0) + (0x4cu);
    s[16] = 0x0u;
    s[17] = 0x3f800000u;
    _cfg_wr32((r0 + 0x40u), s[16]);
    _cfg_wr32((r0 + 0x44u), s[16]);
    _cfg_wr8((r0 + 0x54u), r4);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = 0x80u;
    _cfg_wr32((r0 + 0x48u), s[16]);
    _cfg_wr32((r0 + 0x58u), r4);
    _cfg_wr32((r0 + 0x5cu), r4);
    _cfg_wr32((r0 + 0x68u), r4);
    _cfg_wr8((r0 + 0x104u), r4);
    _cfg_wr8((r0 + 0x107u), r4);
    _cfg_wr32((r0 + 0xf8u), r4);
    _cfg_wr32((r0 + 0x60u), r4);
    _cfg_wr32((r0 + 0x6cu), r4);
    _cfg_wr8((r0 + 0x105u), r4);
    _cfg_wr8((r0 + 0x108u), r4);
    _cfg_wr32((r0 + 0xfcu), r4);
    _cfg_wr32((r0 + 0x64u), r4);
    _cfg_wr32((r0 + 0x70u), r4);
    _cfg_wr8((r0 + 0x106u), r4);
    _cfg_wr8((r0 + 0x109u), r4);
    _cfg_wr32((r0 + 0x100u), r4);
    r0 = (r0) + (0x74u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r2 = 0x10u;
    _cfg_wr32((r0 + 0xf4u), r4);
L_00122a78:;
    r3 = (r0) + ((r1 << 4u));
    r7 = (r3) + (0x2a0u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = (r1) + (0x1u);
    _cfg_wr32((r3 + 0x29cu), s[16]);
    _cfg_wr32((r3 + 0x298u), s[16]);
    if (!Z) { goto L_00122a78; }
L_00122a98:;
    r3 = (r0) + ((r2 << 4u));
    s[0] = _cfg_rd32((r3 + 0x298u));
    r1 = s[0];
    r12 = (r1) & ~(0x80000000u); _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_00122ab8; }
    r12 = (r1 << 1u);
    r12 = (r12 >> 24u);
    r12 = (r12) - (0x40u);
L_00122ab8:;
    lr = (r1 << 9u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    lr = (lr >> 16u);
    r1 = (r1 >> 31u);
    if (N == V) { r12 = (lr) | ((r12 << 16u)); }
    if (N == V) { r12 = (r12) | ((r1 << 23u)); }
    s[0] = _cfg_rd32((r3 + 0x29cu));
    if (N != V) { r12 = (r1 << 23u); }
    r1 = s[0];
    lr = (r1) & ~(0x80000000u); _cfg_logic_f(lr, N, Z);
    if (Z) { goto L_00122af0; }
    lr = (r1 << 1u);
    lr = (lr >> 24u);
    lr = (lr) - (0x40u);
L_00122af0:;
    r7 = (r1 << 9u);
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    r7 = (r7 >> 16u);
    r1 = (r1 >> 31u);
    if (N == V) { lr = (r7) | ((lr << 16u)); }
    if (N == V) { lr = (lr) | ((r1 << 23u)); }
    s[0] = _cfg_rd32((r3 + 0x2a0u));
    if (N != V) { lr = (r1 << 23u); }
    r1 = s[0];
    r7 = (r1) & ~(0x80000000u); _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_00122b28; }
    r7 = (r1 << 1u);
    r7 = (r7 >> 24u);
    r7 = (r7) - (0x40u);
L_00122b28:;
    r8 = (r1 << 9u);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r8 = (r8 >> 16u);
    r1 = (r1 >> 31u);
    if (N == V) { r7 = (r8) | ((r7 << 16u)); }
    if (N == V) { r7 = (r7) | ((r1 << 23u)); }
    s[0] = _cfg_rd32((r3 + 0x2a4u));
    if (N != V) { r7 = (r1 << 23u); }
    r1 = s[0];
    r3 = (r1) & ~(0x80000000u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_00122b60; }
    r3 = (r1 << 1u);
    r3 = (r3 >> 24u);
    r3 = (r3) - (0x40u);
L_00122b60:;
    r8 = (r1 << 9u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r8 = (r8 >> 16u);
    if (N == V) { r3 = (r8) | ((r3 << 16u)); }
    r1 = (r1 >> 31u);
    r8 = (lr << 8u);
    if (N == V) { r1 = (r3) | ((r1 << 23u)); }
    if (N != V) { r1 = (r1 << 23u); }
    r9 = (r8 >> 16u);
    r3 = (r7 >> 16u);
    r8 = (r2) + ((r2 << 1u));
    r3 = (r3) | ((r1 << 8u));
    r1 = (r0) + ((r8 << 2u));
    r1 = (r1) + (0x398u);
    r7 = (r9) | ((r7 << 16u));
    r12 = (r12) | ((lr << 24u));
    r2 = (r2) + (0x1u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r12);
    }
    (void)_cfg_sub_f(r2, 0x10u, N, Z, C, V);
    if (N != V) { goto L_00122a98; }
    r12 = 0x1406u;
    r1 = 0x0u;
    r3 = 0x10u;
L_00122bbc:;
    r2 = (r1) + ((r1 << 1u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r2 = (r0) + ((r2 << 3u));
    r1 = (r1) + (0x1u);
    _cfg_wr8((r2 + 0x46du), r4);
    _cfg_wr32((r2 + 0x468u), r4);
    r2 = (r2) + (0x400u);
    r2 = (r2) + (0x5cu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    if (!Z) { goto L_00122bbc; }
    _cfg_wr32((r0 + 0x5d8u), r4);
    _cfg_wr32((r0 + 0x5dcu), r4);
    _cfg_wr32((r0 + 0x5e0u), r4);
    _cfg_wr8((r0 + 0x648u), r4);
    _cfg_wr32((r0 + 0x5e4u), r4);
    lr = 0x207u;
    _cfg_wr32((r0 + 0x5e8u), r4);
    _cfg_wr32((r0 + 0x5ecu), r4);
    _cfg_wr32((r0 + 0x5f0u), r4);
    r1 = (r0) + (0x400u);
    _cfg_wr8((r0 + 0x649u), r4);
    _cfg_wr32((r0 + 0x5f4u), lr);
    _cfg_wr32((r1 + 0x1f8u), s[16]);
    _cfg_wr8((r0 + 0x64au), r4);
    r2 = 0x1e00u;
    _cfg_wr32((r0 + 0x5fcu), lr);
    _cfg_wr32((r0 + 0x600u), r4);
    r3 = (~(0x0u));
    _cfg_wr32((r0 + 0x608u), r2);
    _cfg_wr32((r0 + 0x604u), r3);
    _cfg_wr32((r0 + 0x60cu), r2);
    r12 = (lr) & ~(_cfg_asr32(r2, 8u));
    _cfg_wr32((r0 + 0x610u), r2);
    _cfg_wr8((r0 + 0x64bu), r4);
    _cfg_wr32((r0 + 0x614u), r12);
    _cfg_wr8((r0 + 0x64fu), r4);
    _cfg_wr32((r0 + 0x650u), r12);
    _cfg_wr8((r0 + 0x64cu), r4);
    _cfg_wr32((r0 + 0x618u), r5);
    _cfg_wr32((r0 + 0x61cu), r5);
    lr = 0x8006u;
    _cfg_wr32((r0 + 0x620u), r4);
    _cfg_wr32((r0 + 0x624u), r4);
    r2 = 0x1503u;
    r12 = 0x6030u;
    _cfg_wr8((r0 + 0x64du), r4);
    r6 = (r0) + (0x640u);
    _cfg_wr32((r0 + 0x628u), lr);
    _cfg_wr32((r0 + 0x62cu), lr);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = (~(0xff000000u));
    _cfg_wr32((r1 + 0x23cu), s[16]);
    _cfg_wr32((r1 + 0x238u), s[16]);
    _cfg_wr32((r1 + 0x234u), s[16]);
    _cfg_wr32((r1 + 0x230u), s[16]);
    _cfg_wr8((r0 + 0x658u), r5);
    _cfg_wr32((r0 + 0x65cu), r3);
    _cfg_wr32((r0 + 0x678u), r4);
    _cfg_wr32((r1 + 0x270u), s[17]);
    _cfg_wr32((r0 + 0x67cu), r2);
    r2 = _cfg_asr32(r2, 8u);
    _cfg_wr32((r0 + 0x680u), r2);
    r3 = (~(0xff000000u));
    _cfg_wr32((r0 + 0x674u), r3);
    _cfg_wr8((r0 + 0x657u), r5);
    _cfg_wr8((r0 + 0x656u), r5);
    _cfg_wr8((r0 + 0x655u), r5);
    _cfg_wr8((r0 + 0x654u), r5);
    _cfg_wr32((r1 + 0x26cu), s[16]);
    _cfg_wr32((r1 + 0x268u), s[16]);
    _cfg_wr32((r1 + 0x264u), s[16]);
    _cfg_wr32((r1 + 0x260u), s[16]);
    _cfg_wr32((r0 + 0x684u), r4);
    _cfg_wr8((r0 + 0x690u), r4);
    _cfg_wr8((r0 + 0x691u), r4);
    _cfg_wr8((r0 + 0x692u), r4);
    _cfg_wr8((r0 + 0x693u), r4);
    _cfg_wr32((r0 + 0x698u), r4);
    r2 = 0x3u;
    _cfg_wr32((r0 + 0x69cu), r4);
    _cfg_wr32((r0 + 0x68cu), r2);
    _cfg_wr32((r0 + 0x688u), r4);
    _cfg_wr32((r0 + 0x6a0u), r4);
    _cfg_wr32((r0 + 0x6e8u), r4);
    _cfg_wr32((r0 + 0x6e4u), r4);
    _cfg_wr32((r1 + 0x32cu), r4);
    _cfg_wr32((r1 + 0x330u), r4);
    _cfg_wr32((r1 + 0x334u), r4);
    _cfg_wr32((r1 + 0x338u), r4);
    _cfg_wr32((r1 + 0x33cu), r4);
    _cfg_wr32((r1 + 0x340u), r4);
    _cfg_wr32((r1 + 0x344u), r4);
    _cfg_wr32((r1 + 0x348u), r4);
    _cfg_wr32((r1 + 0x34cu), r4);
    _cfg_wr32((r1 + 0x350u), r4);
    _cfg_wr32((r1 + 0x354u), r4);
    _cfg_wr32((r1 + 0x358u), r4);
    _cfg_wr32((r1 + 0x35cu), r4);
    _cfg_wr32((r1 + 0x360u), r4);
    goto L_00122d74;
L_00122d74:;
    _cfg_wr32((r1 + 0x364u), r4);
    _cfg_wr32((r1 + 0x368u), r4);
    _cfg_wr32((r1 + 0x2a4u), r4);
    _cfg_wr32((r1 + 0x2a8u), r4);
    _cfg_wr32((r1 + 0x2acu), r4);
    _cfg_wr32((r1 + 0x2b0u), r4);
    _cfg_wr32((r1 + 0x2b4u), r4);
    _cfg_wr32((r1 + 0x2b8u), r4);
    _cfg_wr32((r1 + 0x2bcu), r4);
    _cfg_wr32((r1 + 0x2c0u), r4);
    _cfg_wr32((r1 + 0x2c4u), r4);
    _cfg_wr32((r1 + 0x2c8u), r4);
    _cfg_wr32((r1 + 0x2ccu), r4);
    _cfg_wr32((r1 + 0x2d0u), r4);
    _cfg_wr32((r1 + 0x2d4u), r4);
    _cfg_wr32((r1 + 0x2d8u), r4);
    _cfg_wr32((r1 + 0x2dcu), r4);
    _cfg_wr32((r1 + 0x2e0u), r4);
    _cfg_wr32((r1 + 0x2ecu), r4);
    _cfg_wr32((r1 + 0x2f0u), r4);
    _cfg_wr32((r1 + 0x2f4u), r4);
    _cfg_wr32((r1 + 0x2f8u), r4);
    _cfg_wr32((r1 + 0x2fcu), r4);
    _cfg_wr32((r1 + 0x300u), r4);
    _cfg_wr32((r1 + 0x304u), r4);
    _cfg_wr32((r1 + 0x308u), r4);
    _cfg_wr32((r1 + 0x30cu), r4);
    _cfg_wr32((r1 + 0x310u), r4);
    _cfg_wr32((r1 + 0x314u), r4);
    _cfg_wr32((r1 + 0x318u), r4);
    _cfg_wr32((r1 + 0x31cu), r4);
    _cfg_wr32((r1 + 0x320u), r4);
    _cfg_wr32((r1 + 0x324u), r4);
    _cfg_wr32((r1 + 0x328u), r4);
    _cfg_wr32((r0 + 0x770u), r4);
    _cfg_wr8((r0 + 0x81cu), r4);
    _cfg_wr32((r0 + 0x820u), r4);
    _cfg_wr32((r0 + 0x824u), r4);
    r0 = (r0 + 0x824u);
    r2 = 0xffu;
    r1 = 0x40u;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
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

extern "C" u32 __h18_call_0026ee9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ee9c"); // 0x0026ee9c
extern "C" u32 __h18_call_002d29ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d29ac"); // 0x002d29ac
extern "C" u32 __h18_call_00287b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287b64"); // 0x00287b64
extern "C" u32 __h18_call_002762e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002762e8"); // 0x002762e8
// DECOMP_FUNC(0x0028075c, 1180)
extern "C" u32 __h18_lift_0028075c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028075c");
extern "C" u32 __h18_lift_0028075c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = r0;
    r0 = 0x0u;
    r2 = (~(0x0u));
    r7 = r0;
    r9 = 0x446fe8u;
    r8 = 0x49f91cu;
    r4 = 0x493c5cu;
    r5 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x4u);
    r10 = (r8) + (0x200u);
    _cfg_wr8(r9, r0);
    r6 = _cfg_rd32((r9 + 0x14u));
    s[16] = 0x42340000u;
    { u32 _b = r1;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    s[19] = _cfg_rd32(_b + 8u);
    }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr16((r10 + 0x24u), r0);
    if (!Z && (N == V)) { s[20] = 0x0u; }
    _cfg_wr8((r8 + 0x30u), r2);
    if (!Z && (N == V)) { r11 = (r4) + (0xac00u); }
    _cfg_wr8((r8 + 0x32u), r2);
    if (Z || (N != V)) { goto L_00280be8; }
L_002807b8:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00280bd8; }
    s[0] = s[17];
    r0 = (r4) + (0xcu);
    s[1] = s[18];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    s[2] = s[19];
    r0 = _cfg_rd8((r4 + 0x9u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[4])));
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[5])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (Z) { goto L_00280840; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0028088c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002808f8; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00280990; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_002809e8; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_00280a40; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_00280aac; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_00280b04; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_00280b70; }
    goto L_00280bd8;
L_00280840:;
    _cfg_logic_f((r7) & (0x2u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { r7 = (r7) | (0x2u); }
    goto L_00280bd8;
L_0028088c:;
    _cfg_logic_f((r7) & (0x4u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16s((r4 + 0x6u));
    r1 = 0x1u;
    r0 = __h18_call_002d29ac(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x6u));
    /* nop/hint */
    r0 = __h18_call_00287b64(r0, r1, r2, r3);
    r7 = (r7) | (0x4u);
    /* nop/hint */
    goto L_00280bd8;
L_002808f8:;
    _cfg_logic_f((r7) & (0x8u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = (r4) + (0x5cu);
    r3 = (r11) + (0x320u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r12 = (r11) + (0x344u);
    r7 = (r7) | (0x8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (r4) + (0x68u);
    r3 = (r11) + (0x32cu);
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
    r0 = (r4) + (0x74u);
    r3 = (r11) + (0x338u);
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
    r1 = (r4) + (0x80u);
    r0 = 0x1u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr8(r9, r0);
    goto L_00280bd8;
L_00280990:;
    _cfg_logic_f((r7) & (0x10u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16s((r4 + 0x6u));
    r7 = (r7) | (0x10u);
    _cfg_wr32((r8 + 0x214u), r0);
    goto L_00280bd8;
L_002809e8:;
    _cfg_logic_f((r7) & (0x100u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16((r4 + 0xau));
    r7 = (r7) | (0x100u);
    _cfg_wr16((r10 + 0x24u), r0);
    goto L_00280bd8;
L_00280a40:;
    _cfg_logic_f((r7) & (0x200u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16((r4 + 0xau));
    r7 = (r7) | (0x200u);
    _cfg_wr8((r8 + 0x30u), r0);
    goto L_00280bd8;
L_00280aac:;
    _cfg_logic_f((r7) & (0x400u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16((r4 + 0xau));
    r7 = (r7) | (0x400u);
    _cfg_wr8((r8 + 0x32u), r0);
    goto L_00280bd8;
L_00280b04:;
    _cfg_logic_f((r7) & (0x800u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16s((r4 + 0x6u));
    r0 = __h18_call_002762e8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x6u));
    /* nop/hint */
    r0 = __h18_call_00287b64(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xau));
    r7 = (r7) | (0x800u);
    _cfg_wr16((r10 + 0x44u), r0);
    goto L_00280bd8;
L_00280b70:;
    _cfg_logic_f((r7) & (0x2000u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16s((r4 + 0x6u));
    r0 = __h18_call_002762e8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x6u));
    /* nop/hint */
    r0 = __h18_call_00287b64(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xau));
    r7 = (r7) | (0x2000u);
    _cfg_wr16((r10 + 0x46u), r0);
L_00280bd8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    r4 = (r4) + (0xa8u);
    if (N != V) { goto L_002807b8; }
L_00280be8:;
    sp = (sp) + (0x4u);
    r0 = r7;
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
;

// DECOMP_FUNC(0x00344390, 1184)
extern "C" u32 __h18_lift_00344390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00344390");
extern "C" u32 __h18_lift_00344390(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x14u);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = r6;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    r10 = 0x0u;
    if (Z) { goto L_00344820; }
    r0 = _cfg_rd8s((r4 + 0x20u));
    r8 = 0x439ca8u;
    r9 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003443e4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003447f0; }
    goto L_00344810;
L_003443e4:;
    r0 = _cfg_rd32(r5);
    r11 = 0x439a50u;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_0034460c; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = 0x0u;
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = r6;
    r0 = __h18_call_0023ce64(r0, r1, r2, r3);
    s[17] = s[0];
    s[18] = s[1];
    s[16] = s[2];
    r0 = _cfg_rd16s((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003444e0; }
    r0 = _cfg_rd32(r5);
    s[19] = 0x3c23d70au;
    s[20] = 0x0u;
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_00344480; }
    r1 = _cfg_rd16s((r11 + 0xau));
    r0 = _cfg_rd16s((r11 + 0x8u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    _cfg_wr32((r0 + 0x30u), s[0]);
    r1 = _cfg_rd16s((r11 + 0xeu));
    r0 = _cfg_rd16s((r11 + 0xcu));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    _cfg_wr32((r0 + 0x34u), s[0]);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x38u), s[20]);
    goto L_003444c8;
L_00344480:;
    r1 = _cfg_rd16s((r11 + 0x2u));
    r0 = _cfg_rd16s(r11);
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    _cfg_wr32((r0 + 0x30u), s[0]);
    r1 = _cfg_rd16s((r11 + 0x6u));
    r0 = _cfg_rd16s((r11 + 0x4u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    _cfg_wr32((r0 + 0x34u), s[0]);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x38u), s[20]);
L_003444c8:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) + (0x30u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[17] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[0]));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[2]));
L_003444e0:;
    r0 = 0x493560u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r4 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[2]));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    s[17] = s[0];
    s[18] = s[1];
    s[16] = s[2];
    if (Z) { goto L_00344550; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r2 = 0x1u; }
    if (Z) { goto L_00344550; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    if (Z) { goto L_0034457c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r2 = 0x1u; }
    if (Z) { goto L_0034457c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_003445a8; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    if (Z) { goto L_003445a8; }
    goto L_00344820;
L_00344550:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r3 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0028a338(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    /* nop/hint */
    goto L_003447e8;
L_0034457c:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r3 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0028a338(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    /* nop/hint */
    goto L_003447e8;
L_003445a8:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r3 = 0x0u;
    r2 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0028a338(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    r0 = _cfg_rd8((r4 + 0x44u));
    s[2] = s[16];
    s[1] = s[18];
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    s[0] = s[17];
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = _cfg_rd32(r8);
    r3 = 0x1u;
    r2 = r5;
    r0 = __h18_call_0028a338(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    /* nop/hint */
    goto L_003447e8;
L_0034460c:;
    _cfg_logic_f((r0) & (0x2au), N, Z);
    if (Z) { goto L_00344820; }
    r7 = _cfg_rd16s((r5 + 0x6eu));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    r0 = _cfg_rd16s((r4 + 0x24u));
    if (!Z) { r7 = 0x4u; }
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = r5;
    if (Z || (N != V)) { goto L_0034467c; }
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (Z) { goto L_003446cc; }
    r1 = _cfg_rd16s((r11 + 0x12u));
    r0 = _cfg_rd16s((r11 + 0x10u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r1 = _cfg_rd16s((r11 + 0x16u));
    r0 = _cfg_rd16s((r11 + 0x14u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
L_0034465c:;
    s[0] = r5;
    s[1] = r6;
    r0 = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r0 + 0x30u), s[0]);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x34u), s[1]);
L_0034467c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r3 = 0x0u; }
    if (Z) { goto L_00344708; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r3 = 0x1u; }
    if (Z) { goto L_00344708; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r3 = 0x0u; }
    if (Z) { goto L_0034473c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r3 = 0x1u; }
    if (Z) { goto L_0034473c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r11 = 0x0u; }
    if (Z) { goto L_00344770; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r11 = 0x1u; }
    if (Z) { goto L_00344770; }
    goto L_00344820;
L_003446cc:;
    r1 = _cfg_rd16s((r11 + 0x1au));
    r0 = _cfg_rd16s((r11 + 0x18u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r1 = _cfg_rd16s((r11 + 0x1eu));
    r0 = _cfg_rd16s((r11 + 0x1cu));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    /* nop/hint */
    goto L_0034465c;
L_00344708:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r1 = (sp) + (0x4u);
    _cfg_wr32(sp, r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r1 = r7;
    r2 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0023cd5c(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    /* nop/hint */
    goto L_003447d0;
L_0034473c:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r1 = (sp) + (0x4u);
    _cfg_wr32(sp, r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r1 = r7;
    r2 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0023cd5c(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    /* nop/hint */
    goto L_003447d0;
L_00344770:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r1 = (sp) + (0x4u);
    _cfg_wr32(sp, r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r3 = r11;
    r2 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r1 = r7;
    r0 = __h18_call_0023cd5c(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    r0 = _cfg_rd8((r4 + 0x44u));
    r1 = (sp) + (0x4u);
    _cfg_wr32(sp, r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r3 = r11;
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = _cfg_rd32(r8);
    r1 = r7;
    r0 = __h18_call_0023cd5c(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
L_003447d0:;
    r0 = _cfg_rd8((r4 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003447e8; }
    r0 = _cfg_rd8((r4 + 0x5u));
    r0 = (r0) | (0x4u);
    _cfg_wr8((r4 + 0x5u), r0);
L_003447e8:;
    _cfg_wr8((r4 + 0x20u), r9);
    goto L_00344810;
L_003447f0:;
    r1 = _cfg_rd16s((r4 + 0x26u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00344820; }
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_003add54(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00344820; }
L_00344810:;
    _cfg_wr16((r4 + 0x2u), r9);
    sp = (sp) + (0x14u);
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
L_00344820:;
    _cfg_wr16((r4 + 0x2u), r10);
    sp = (sp) + (0x14u);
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
};

// DECOMP_FUNC(0x0032b72c, 1256)
extern "C" u32 __h18_lift_0032b72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0032b72c");
extern "C" u32 __h18_lift_0032b72c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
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
    r5 = r1;
    r7 = r0;
    r0 = 0x1u;
    r6 = r2;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    s[20] = s[2];
    s[16] = s[0]; s[17] = s[1];
    sp = (sp) - (0x7cu);
    s[18] = s[3];
    _cfg_wr32(sp, r0);
    r2 = 0x1eu;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[20])));
    r1 = 0xffu;
    r0 = 0x0u;
    r3 = s[0];
    r0 = __h18_call_0026e910(r0, r1, r2, r3);
    s[19] = 0x3f800000u;
    s[21] = 0x0u;
    _cfg_wr32((sp + 0x8u), s[19]);
    _cfg_wr32((sp + 0xcu), s[19]);
    s[2] = 0x3f52d2d3u;
    s[1] = 0x3edcdcddu;
    s[0] = 0x3e70f0f1u;
    _cfg_wr32((sp + 0x10u), s[19]);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = r0;
    _cfg_wr32((sp + 0x14u), s[19]);
    if (Z) { goto L_0032b7cc; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032b820; }
    r0 = s[20];
    r0 = (r0) + (0xc0000000u);
    r0 = (r0) - (0x1700000u);
    (void)_cfg_sub_f(r0, 0x780000u, N, Z, C, V);
    if (!C) { goto L_0032b820; }
    r0 = s[20];
    r0 = (r0) - (0x3f800000u);
    (void)_cfg_sub_f(r0, 0x1f00000u, N, Z, C, V);
    if (C) { goto L_0032b7dc; }
L_0032b7cc:;
    s[3] = s[21];
    r0 = (sp) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    goto L_0032b834;
L_0032b7dc:;
    _cfg_vcmp_f(s[21], s[20], N, Z, C, V);
    s[0] = 0x3edcdcdeu;
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { goto L_0032b80c; }
    r0 = s[20];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N == V) { goto L_0032b80c; }
    _cfg_wr32((sp + 0x8u), s[0]);
    s[1] = 0x3f20a0a2u;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_0032b834;
L_0032b80c:;
    s[1] = 0x3f20a0a1u;
    _cfg_wr32((sp + 0x8u), s[1]);
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr32((sp + 0x10u), s[0]);
    goto L_0032b834;
L_0032b820:;
    s[3] = s[21];
    _cfg_wr32((sp + 0x8u), s[2]);
    _cfg_wr32((sp + 0xcu), s[1]);
    _cfg_wr32((sp + 0x10u), s[0]);
    _cfg_wr32((sp + 0x14u), s[3]);
L_0032b834:;
    s[0] = r4;
    s[23] = 0x3b808081u;
    r1 = 0x3u;
    r0 = 0x14u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[23]));
    _cfg_wr32((sp + 0x14u), s[0]);
    r0 = __h18_call_002c1de4(r0, r1, r2, r3);
    r6 = 0x44ea00u;
    r1 = r0;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r5 = (0x100u) - (r7);
    s[2] = r5;
    s[0] = 0x42800000u;
    s[22] = 0x3b800000u;
    s[20] = s[21];
    s[1] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[6] = 0x40000000u;
    r3 = (sp) + (0x8u);
    r2 = r3;
    s[7] = s[6];
    s[5] = s[20];
    r1 = r2;
    r0 = r1;
    s[4] = 0xbf800000u;
    s[8] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[22]));
    s[2] = 0x43000000u;
    s[3] = s[2];
    r0 = __h18_call_002c1ca0(r0, r1, r2, r3);
    s[0] = r4;
    _cfg_wr32((sp + 0x8u), s[19]);
    _cfg_wr32((sp + 0xcu), s[19]);
    _cfg_wr32((sp + 0x10u), s[19]);
    r1 = 0x2u;
    r0 = 0x14u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[23]));
    _cfg_wr32((sp + 0x14u), s[0]);
    r0 = __h18_call_002c1de4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[0] = 0xc2280000u;
    s[1] = 0x41b00000u;
    _cfg_wr32((sp + 0x18u), s[0]);
    _cfg_wr32((sp + 0x1cu), s[0]);
    _cfg_wr32((sp + 0x20u), s[20]);
    _cfg_wr32((sp + 0x2cu), s[20]);
    r0 = (sp) + (0x24u);
    r1 = 0x47800000u;
    r12 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (sp) + (0x58u);
    _cfg_wr32((sp + 0x30u), s[1]);
    _cfg_wr32((sp + 0x34u), s[0]);
    s[0] = 0x43800000u;
    _cfg_wr32((sp + 0x38u), s[20]);
    _cfg_wr32((sp + 0x3cu), s[1]);
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x40u), s[1]);
    s[1] = 0x3b360b61u;
    _cfg_wr32((sp + 0x44u), s[20]);
    _cfg_wr32((sp + 0x48u), s[20]);
    _cfg_wr32((sp + 0x4cu), s[20]);
    _cfg_wr32((sp + 0x50u), s[20]);
    _cfg_wr32((sp + 0x54u), s[20]);
    r7 = (sp) + (0x18u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = s[21];
    s[0] = s[21];
    r0 = (sp) + (0x60u);
    r9 = (sp) + (0x48u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    r0 = (sp) + (0x70u);
    _cfg_wr32((sp + 0x68u), s[20]);
    _cfg_wr32((sp + 0x6cu), s[19]);
    r4 = r12;
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    r0 = 0x0u;
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    if (!C) { r6 = 0x1u; }
    if (C) { r6 = 0x0u; }
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { s[3] = 0x47800000u; }
    if (N != V) { goto L_0032b9b4; }
L_0032b9a4:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_0032b9a4; }
L_0032b9b4:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r8 = 0x407fc0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r12 = 0x0u;
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r3 = ((r1) & 0xFFFFu);
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r1 = ((r1) & 0xFFFFu);
    r2 = s[3];
    s[3] = r3;
    r3 = (r3) & (0xffu);
    r2 = ((r2) & 0xFFFFu);
    r3 = (r8) + ((r3 << 4u));
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r1;
    r1 = (r1) & (0xffu);
    s[9] = _cfg_rd32(r3);
    r1 = (r8) + ((r1 << 4u));
    s[11] = _cfg_rd32((r3 + 0x4u));
    s[6] = _cfg_rd32(r1);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    r2 = (r2) & (0xffu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    r2 = (r8) + ((r2 << 4u));
    s[8] = _cfg_rd32((r1 + 0x8u));
    s[4] = _cfg_rd32((r2 + 0x4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[7] = _cfg_rd32((r3 + 0xcu));
    s[10] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[5] = _cfg_rd32(r2);
    r2 = (r2) + (0x8u);
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[0]) * _cfg_f32(s[7])));
    { u32 _b = r2;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[12] = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r3 + 0x8u));
    r2 = r1;
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[1]) * _cfg_f32(s[8])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    if (!Z) { s[9] = _cfg_u32((-_cfg_f32(s[9]))); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    s[21] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[10]));
    r6 = 0x3f800000u;
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    s[2] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[10]));
    s[18] = _cfg_u32((-_cfg_f32(s[6])));
    r4 = 0x4u;
    s[8] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[5]));
    s[7] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[10]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[10]));
    s[11] = s[19];
    s[1] = s[8];
    s[0] = s[7];
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[6])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[3]) * _cfg_f32(s[6])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[8]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])) + (_cfg_f32(s[7]) * _cfg_f32(s[6])));
L_0032bacc:;
    r8 = (r2) + (0x4u);
    s[10] = r0;
    { u32 _b = r8;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[12] = r0;
    s[8] = _cfg_rd32(r2);
    s[14] = r0;
    s[19] = r0;
    s[13] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[6]));
    s[10] = r6;
    s[20] = r0;
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[4]) * _cfg_f32(s[8])));
    s[15] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[6]));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[5]) * _cfg_f32(s[8])));
    r12 = (r12) + (0x1u);
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[14]) * _cfg_f32(s[8])));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + (_cfg_f32(s[18]) * _cfg_f32(s[8])));
    s[8] = r0;
    s[14] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[6]));
    r3 = r1;
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[3]) * _cfg_f32(s[7])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[8]) * _cfg_f32(s[7])));
    r1 = (r1) + (0xcu);
    r2 = (r2) + (0xcu);
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[1]) * _cfg_f32(s[7])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[21]) * _cfg_f32(s[7])));
    s[7] = _cfg_u32(_cfg_f32(s[13]) + _cfg_f32(s[10]));
    s[10] = _cfg_u32(_cfg_f32(s[15]) + _cfg_f32(s[19]));
    s[8] = _cfg_u32(_cfg_f32(s[14]) + _cfg_f32(s[12]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[20]));
    s[12] = _cfg_u32(_cfg_f32(s[11]) / _cfg_f32(s[7]));
    goto L_0032bba8;
L_0032bba8:;
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[12]));
    s[7] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[12]));
    s[8] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[12]));
    _cfg_wr32((r3 + 0x8u), s[6]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[7]);
    _cfg_wr32(_b + 4u, s[8]);
    }
    if (!C) { goto L_0032bacc; }
    r0 = __h18_call_002b03b0(r0, r1, r2, r3);
    r4 = 0x0u;
L_0032bbc8:;
    s[0] = r5;
    r0 = (r4) + ((r4 << 1u));
    r1 = (r7) + ((r0 << 2u));
    r0 = (r9) + ((r0 << 2u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[17]));
    r0 = __h18_call_00241e74(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0032bbc8; }
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
    sp = (sp) + (0x7cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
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
};

// DECOMP_FUNC(0x0035daec, 1284)
extern "C" u32 __h18_lift_0035daec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035daec");
extern "C" u32 __h18_lift_0035daec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 44u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, lr);
    sp = (sp) - (0x1cu);
    r10 = r0;
    r9 = 0x0u;
    r0 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x14u);
    r4 = _cfg_rd32((r0 + 0x18u));
    goto L_0035db20;
L_0035db10:;
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r4 + 0x4u)); }
    if (Z) { goto L_0035db34; }
L_0035db20:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_0035db10; }
    sp = (sp) + (0x24u);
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
L_0035db34:;
    r0 = _cfg_rd32((r10 + 0x10u));
    r0 = (r0) + (0xfu);
    r0 = (r0 >> 4u);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(r10);
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r11 = r0; _cfg_logic_f(r11, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035dfe4; }
    r0 = _cfg_rd32((r10 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035db90; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r0 = (r11) - (0x1u);
    if (!Z) { _cfg_wr8((r0 + 0x1u), r9); r0 = (r0 + 0x1u); }
    r1 = _cfg_rd32((r10 + 0x10u));
    r1 = (r1 >> 1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0035db90; }
L_0035db80:;
    _cfg_wr8((r0 + 0x1u), r9);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8((r0 + 0x2u), r9);
    r0 = (r0 + 0x2u);
    if (!Z) { goto L_0035db80; }
L_0035db90:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x1u;
    r6 = sp;
    r7 = (r4) + (0x10u);
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr8((r0 + r11), r1);
    r1 = (sp) + (0x4u);
    r0 = sp;
    _cfg_wr32(sp, sp);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32((sp + 0x8u), r0);
    r8 = _cfg_rd32((r4 + 0x14u));
L_0035dbc4:;
    (void)_cfg_sub_f(r8, r7, N, Z, C, V);
    if (Z) { goto L_0035dc08; }
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035dc14; }
    r2 = _cfg_rd32(r6);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32(r6, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r1);
    r8 = _cfg_rd32((r8 + 0x4u));
    goto L_0035dbc4;
L_0035dc08:;
    r6 = _cfg_rd32((r5 + 0x4u));
    r8 = 0x1u;
    goto L_0035dd68;
L_0035dc14:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035dfe4; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035dc50; }
L_0035dc30:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035dc30; }
L_0035dc50:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
    goto L_0035dfe4;
L_0035dc60:;
    r0 = r6;
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (Z) { r6 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_0035dd68; }
    r0 = _cfg_rd8((r6 + 0xcu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0035dd64; }
    r1 = sp;
    r0 = (r6) + (0x10u);
    r0 = __h18_call_003e0fec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035dd64; }
    r1 = (r6) + (0x10u);
    r0 = sp;
    r0 = __h18_call_0035e9fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035dd24; }
    r1 = sp;
    r0 = (r6) + (0x10u);
    r0 = __h18_call_0035e7b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035dd24; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = r6;
    r2 = (r0) + (0x8u);
    r0 = (r6) + (0x10u);
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr8((r2 + r11), r8);
    r2 = _cfg_rd32((r6 + 0x14u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_0035dd64; }
    r7 = r6;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x4u), r6);
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r7 + 0x4u));
    _cfg_wr32(r1, r0);
    r0 = (r7) + (0x8u);
    r0 = __h18_call_00237bb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = r7;
    r2 = 0x2u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0035dd68;
L_0035dd24:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035dfe4; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035dc50; }
L_0035dd40:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035dd40; }
    goto L_0035dc50;
L_0035dd64:;
    r6 = _cfg_rd32((r6 + 0x4u));
L_0035dd68:;
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (!Z) { goto L_0035dc60; }
    r1 = sp;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0035e7b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035df24; }
    r1 = r11;
    r0 = r10;
    r0 = __h18_call_00237b34(r0, r1, r2, r3);
    r2 = r11;
    r1 = r10;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0035d9f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035df64; }
    r0 = _cfg_rd32(r10);
    r2 = _cfg_rd32((sp + 0xcu));
    r1 = r11;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = 0x2u;
    r0 = _cfg_rd32(r0);
    r7 = (r0) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035dfa4; }
    r0 = _cfg_add_f(r6, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_003f7394(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r7);
    r1 = (sp) + (0x14u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32(r7, r6);
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r0 + 0x4u), r6);
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((sp + 0x14u), r0);
    r2 = _cfg_rd32(r10);
    r0 = (r6) + (0x8u);
    r0 = __h18_call_003f7364(r0, r1, r2, r3);
    r6 = (r6) + (0x10u);
    r8 = sp;
    r0 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035de64; }
    r7 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    if (Z) { goto L_0035de58; }
L_0035de38:;
    r1 = r7;
    r7 = _cfg_rd32((r7 + 0x4u));
    r0 = _cfg_rd32((r6 + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035de38; }
L_0035de58:;
    _cfg_wr32((r6 + 0x8u), r9);
    _cfg_wr32(r6, r6);
    _cfg_wr32((r6 + 0x4u), r6);
L_0035de64:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = r4;
    _cfg_wr32((r6 + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(r0, r6);
    r0 = _cfg_rd32(sp);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x4u), r6);
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32(sp, r8);
    _cfg_wr32((r6 + 0x8u), r0);
    r2 = _cfg_rd32((r4 + 0x14u));
    r0 = (r4) + (0x10u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_0035ded8; }
    r6 = r4;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32(r1, r0);
    r0 = (r6) + (0x8u);
    r0 = __h18_call_00237bb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = r6;
    r2 = 0x2u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
L_0035ded8:;
    r0 = _cfg_rd32((sp + 0x8u));
    r7 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035db20; }
    r6 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r6, r7, N, Z, C, V);
    if (Z) { goto L_0035df14; }
L_0035def4:;
    r1 = r6;
    r6 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r7, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035def4; }
L_0035df14:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r9);
    }
    goto L_0035db20;
L_0035df24:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035dfe4; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035dc50; }
L_0035df40:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035df40; }
    goto L_0035dc50;
L_0035df64:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035dfe4; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035dc50; }
L_0035df80:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035df80; }
    goto L_0035dc50;
L_0035dfa4:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035dfe4; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035dc50; }
L_0035dfc0:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035dfc0; }
    goto L_0035dc50;
L_0035dfe4:;
    sp = (sp) + (0x24u);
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

// DECOMP_FUNC(0x0016e4bc, 1296)
extern "C" u32 __h18_lift_0016e4bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e4bc");
extern "C" u32 __h18_lift_0016e4bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r10);
    _cfg_wr32(sp + 8u, r12);
    _cfg_wr32(sp + 12u, lr);
    r0 = __h18_call_0016e47c(r0, r1, r2, r3);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    lr = (r11) - (0x400u);
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    lr = (r11) + (0x3c00u);
    r4 = _cfg_rd8((lr - 0x1u));
    r10 = (r3 >> 24u);
    r5 = (r4) + (r10);
    r5 = (r5) + (0x1u);
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) + ((r6 << 1u));
    r6 = (r5) - (r4);
    r6 = (r6) + (0x1u);
    r4 = (r4 << 3u);
    sp = (sp) - (0x80u);
    lr = sp;
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r0);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r0 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r0 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r0 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r1);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r1 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r1 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r1 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r2);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r2 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r2 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r2 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r3);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r3 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r3 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r3 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r9 = (r5) - (r10);
    r9 = (r9) + (0x1u);
    r10 = (r10 << 3u);
    lr = 0x10u;
L_0016e6b0:;
    r10 = (r10) + (_cfg_asr32(r9, 1u));
    r8 = _cfg_rd8((r11 - 0x1u));
    r7 = (r10) - ((r8 << 3u));
    r7 = (r7) + (0x1u);
    r8 = (r8 << 6u);
    r12 = (sp) + (0x0u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x8u), r2);
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x18u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0x4u);
    r12 = (sp) + (0x20u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x28u), r2);
    _cfg_wr32((sp + 0x30u), r4);
    _cfg_wr32((sp + 0x38u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0x4u);
    r12 = (sp) + (0x40u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32((sp + 0x40u), r0);
    _cfg_wr32((sp + 0x48u), r2);
    _cfg_wr32((sp + 0x50u), r4);
    _cfg_wr32((sp + 0x58u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0x4u);
    r12 = (sp) + (0x60u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32((sp + 0x60u), r0);
    _cfg_wr32((sp + 0x68u), r2);
    _cfg_wr32((sp + 0x70u), r4);
    _cfg_wr32((sp + 0x78u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0x3f4u);
    lr = _cfg_sub_f(lr, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0016e6b0; }
    sp = (sp) + (0x80u);
    r11 = (r11) - (0x4000u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r10 = _cfg_rd32(sp + 20u);
    r12 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    r7 = (r11) - (0x400u);
    { u32 _b = r7;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r7 = (r7) + (0x400u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x400u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x400u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x400u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x400u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x400u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x400u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x400u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    return lr;
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x400u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x400u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x400u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x400u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x400u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x400u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x400u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x400u);
    r11 = (r11) - (0x2000u);
    return lr;
    return r0;
}

// DECOMP_FUNC(0x00174abc, 1296)
extern "C" u32 __h18_lift_00174abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174abc");
extern "C" u32 __h18_lift_00174abc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r10);
    _cfg_wr32(sp + 8u, r12);
    _cfg_wr32(sp + 12u, lr);
    r0 = __h18_call_00174a7c(r0, r1, r2, r3);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    lr = (r11) - (0x100u);
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    lr = (r11) + (0xf00u);
    r4 = _cfg_rd8((lr - 0x1u));
    r10 = (r3 >> 24u);
    r5 = (r4) + (r10);
    r5 = (r5) + (0x1u);
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) + ((r6 << 1u));
    r6 = (r5) - (r4);
    r6 = (r6) + (0x1u);
    r4 = (r4 << 3u);
    sp = (sp) - (0x80u);
    lr = sp;
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r0);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r0 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r0 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r0 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r1);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r1 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r1 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r1 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r2);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r2 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r2 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r2 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r3);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r3 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r3 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r3 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r9 = (r5) - (r10);
    r9 = (r9) + (0x1u);
    r10 = (r10 << 3u);
    lr = 0x10u;
L_00174cb0:;
    r10 = (r10) + (_cfg_asr32(r9, 1u));
    r8 = _cfg_rd8((r11 - 0x1u));
    r7 = (r10) - ((r8 << 3u));
    r7 = (r7) + (0x1u);
    r8 = (r8 << 6u);
    r12 = (sp) + (0x0u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x8u), r2);
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x18u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0x4u);
    r12 = (sp) + (0x20u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x28u), r2);
    _cfg_wr32((sp + 0x30u), r4);
    _cfg_wr32((sp + 0x38u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0x4u);
    r12 = (sp) + (0x40u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32((sp + 0x40u), r0);
    _cfg_wr32((sp + 0x48u), r2);
    _cfg_wr32((sp + 0x50u), r4);
    _cfg_wr32((sp + 0x58u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0x4u);
    r12 = (sp) + (0x60u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32((sp + 0x60u), r0);
    _cfg_wr32((sp + 0x68u), r2);
    _cfg_wr32((sp + 0x70u), r4);
    _cfg_wr32((sp + 0x78u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0xf4u);
    lr = _cfg_sub_f(lr, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00174cb0; }
    sp = (sp) + (0x80u);
    r11 = (r11) - (0x1000u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r10 = _cfg_rd32(sp + 20u);
    r12 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    r7 = (r11) - (0x100u);
    { u32 _b = r7;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r7 = (r7) + (0x100u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x100u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x100u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x100u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x100u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x100u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x100u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x100u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    return lr;
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x100u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x100u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x100u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x100u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x100u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x100u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x100u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x100u);
    r11 = (r11) - (0x800u);
    return lr;
    return r0;
}

// DECOMP_FUNC(0x0017b0bc, 1296)
extern "C" u32 __h18_lift_0017b0bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b0bc");
extern "C" u32 __h18_lift_0017b0bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r10);
    _cfg_wr32(sp + 8u, r12);
    _cfg_wr32(sp + 12u, lr);
    r0 = __h18_call_0017b07c(r0, r1, r2, r3);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    lr = (r11) - (0x200u);
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    lr = (r11) + (0x1e00u);
    r4 = _cfg_rd8((lr - 0x1u));
    r10 = (r3 >> 24u);
    r5 = (r4) + (r10);
    r5 = (r5) + (0x1u);
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) + ((r6 << 1u));
    r6 = (r5) - (r4);
    r6 = (r6) + (0x1u);
    r4 = (r4 << 3u);
    sp = (sp) - (0x80u);
    lr = sp;
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r0);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r0 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r0 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r0 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r1);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r1 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r1 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r1 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r2);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r2 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r2 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r2 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & (r3);
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r3 >> 8u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r8 = 0xffu;
    r7 = (r8) & ((r3 >> 16u));
    r8 = (r4) - ((r7 << 3u));
    r8 = (r8) + (0x1u);
    r7 = (r7 << 6u);
    r4 = (r4) + (_cfg_asr32(r6, 1u));
    r12 = 0xffu;
    r9 = (r12) & ((r3 >> 24u));
    r12 = (r4) - ((r9 << 3u));
    r12 = (r12) + (0x1u);
    r9 = (r9 << 6u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r12);
    lr = _b + 16u;
    }
    r9 = (r5) - (r10);
    r9 = (r9) + (0x1u);
    r10 = (r10 << 3u);
    lr = 0x10u;
L_0017b2b0:;
    r10 = (r10) + (_cfg_asr32(r9, 1u));
    r8 = _cfg_rd8((r11 - 0x1u));
    r7 = (r10) - ((r8 << 3u));
    r7 = (r7) + (0x1u);
    r8 = (r8 << 6u);
    r12 = (sp) + (0x0u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x8u), r2);
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x18u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0x4u);
    r12 = (sp) + (0x20u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x28u), r2);
    _cfg_wr32((sp + 0x30u), r4);
    _cfg_wr32((sp + 0x38u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0x4u);
    r12 = (sp) + (0x40u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32((sp + 0x40u), r0);
    _cfg_wr32((sp + 0x48u), r2);
    _cfg_wr32((sp + 0x50u), r4);
    _cfg_wr32((sp + 0x58u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0x4u);
    r12 = (sp) + (0x60u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    r2 = (r2) + (_cfg_asr32(r3, 1u));
    r4 = (r4) + (_cfg_asr32(r5, 1u));
    r6 = (r6) + (_cfg_asr32(r12, 1u));
    _cfg_wr32((sp + 0x60u), r0);
    _cfg_wr32((sp + 0x68u), r2);
    _cfg_wr32((sp + 0x70u), r4);
    _cfg_wr32((sp + 0x78u), r6);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r5 = (r0) + (r8);
    r5 = (r5) + (0x40u);
    r5 = _cfg_asr32(r5, 7u);
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r2) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 8u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r4) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 16u));
    r8 = (r8) + (_cfg_asr32(r7, 1u));
    r12 = (r6) + (r8);
    r12 = (r12) + (0x40u);
    r12 = _cfg_asr32(r12, 7u);
    r5 = (r5) | ((r12 << 24u));
    _cfg_wr32(r11, r5);
    r11 = (r11 + 0x1f4u);
    lr = _cfg_sub_f(lr, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0017b2b0; }
    sp = (sp) + (0x80u);
    r11 = (r11) - (0x2000u);
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r10 = _cfg_rd32(sp + 20u);
    r12 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    r7 = (r11) - (0x200u);
    { u32 _b = r7;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r7 = (r7) + (0x200u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x200u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x200u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x200u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x200u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x200u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x200u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r7) + (0x200u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    return lr;
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x200u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x200u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x200u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x200u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x200u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x200u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x200u);
    r6 = _cfg_rd8((r11 - 0x1u));
    r6 = (r6) | ((r6 << 8u));
    r6 = (r6) | ((r6 << 16u));
    r7 = r6;
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r11 = (r11) + (0x200u);
    r11 = (r11) - (0x1000u);
    return lr;
    return r0;
}

// DECOMP_FUNC(0x00130800, 1304)
extern "C" u32 __h18_lift_00130800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00130800");
extern "C" u32 __h18_lift_00130800(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8cu);
    r6 = r3;
    r10 = r0;
    r11 = r2;
    r0 = (sp) + (0x4cu);
    r0 = __h18_call_00140288(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4cu));
    r4 = 0x0u;
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00130888; }
L_00130830:;
    r2 = r4;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0x4cu);
    r0 = __h18_call_001414b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130d10; }
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00130874; }
    r0 = _cfg_rd32(r10);
    r7 = (sp) + (0x8u);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r10;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    goto L_0013087c;
L_00130874:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001308f8; }
L_0013087c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { goto L_00130830; }
L_00130888:;
    r0 = (sp) + (0x4cu);
    r0 = __h18_call_00141468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x48u), r0);
    r0 = 0x0u;
    if (C && !Z) { r9 = (sp) + (0xcu); }
    if (C && !Z) { r8 = (~(0x0u)); }
    _cfg_wr32((sp + 0x44u), r0);
    if (!C || Z) { goto L_00130d0c; }
L_001308ac:;
    r2 = r0;
    r1 = (sp) + (0x58u);
    r0 = (sp) + (0x4cu);
    r0 = __h18_call_00141478(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130cf4; }
    r0 = _cfg_rd32((sp + 0x5cu));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_00130cf4; }
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = (r0 >> 24u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0013095c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00130ae4; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00130a58; }
    goto L_00130cf4;
L_001308f8:;
    r0 = (sp) + (0x4cu);
    r0 = __h18_call_00141468(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00130d0c; }
L_0013090c:;
    r2 = r4;
    r1 = (sp) + (0x10u);
    r0 = (sp) + (0x4cu);
    r0 = __h18_call_00141478(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0013094c; }
    r7 = (sp) + (0x10u);
    _cfg_wr32(sp, r6);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r2 = r11;
    r0 = r10;
    r0 = __h18_call_002af648(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130d10; }
L_0013094c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { goto L_0013090c; }
    goto L_00130d0c;
L_0013095c:;
    r1 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd32((r10 + 0x4u));
    r0 = __h18_call_00141940(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00130cf4; }
    r0 = 0x0u;
    _cfg_wr8((sp + 0x40u), r0);
    r1 = _cfg_rd32((sp + 0x58u));
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr8((sp + 0x41u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    _cfg_wr32((sp + 0x2cu), r8);
    _cfg_wr32((sp + 0x30u), r8);
    _cfg_wr32((sp + 0x34u), r8);
    _cfg_wr32((sp + 0x38u), r8);
    r0 = _cfg_rd32((r10 + 0x4u));
    r5 = r10;
    r2 = (sp) + (0x28u);
    r0 = __h18_call_0014d448(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (!Z) { r7 = (sp) + (0x28u); }
    if (Z) { goto L_00130cf4; }
L_001309bc:;
    r0 = (r7) + ((r4 << 2u));
    r6 = r11;
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00130a48; }
    _cfg_wr32((sp + 0x20u), r8);
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = (sp) + (0x20u);
    r0 = __h18_call_0014d2e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130a48; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((sp + 0x20u));
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00130a48; }
    r1 = r0;
    r0 = (sp) + (0x60u);
    r0 = __h18_call_002ac880(r0, r1, r2, r3);
    r0 = (sp) + (0x60u);
    /* nop/hint */
    r0 = __h18_call_002ac864(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!C || Z) { goto L_00130a48; }
    r0 = _cfg_add_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00130a48; }
    r1 = _cfg_rd32(r0);
    r2 = r6;
    r0 = r5;
    r0 = __h18_call_002ac72c(r0, r1, r2, r3);
L_00130a48:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!C) { goto L_001309bc; }
    goto L_00130cf4;
L_00130a58:;
    r1 = _cfg_rd32((sp + 0x58u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00130cf4; }
    _cfg_wr32((sp + 0x18u), r8);
    r0 = _cfg_rd32((r10 + 0x4u));
    r2 = (sp) + (0x18u);
    r0 = __h18_call_0014d2e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130cf4; }
    r0 = _cfg_rd32(r10);
    r1 = _cfg_rd32((sp + 0x18u));
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r10;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00130cf4; }
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002ac880(r0, r1, r2, r3);
    r0 = (sp) + (0xcu);
    /* nop/hint */
    r0 = __h18_call_002ac864(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!C || Z) { goto L_00130cf4; }
    r0 = _cfg_add_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00130cf4; }
    r1 = _cfg_rd32(r0);
    r2 = r11;
    r0 = r10;
    r0 = __h18_call_002ac72c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00130cf4;
L_00130ae4:;
    r4 = 0x0u;
    _cfg_wr32((sp + 0x30u), r4);
    _cfg_wr32((sp + 0x28u), r8);
    _cfg_wr32((sp + 0x2cu), r8);
    r1 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd32((r10 + 0x4u));
    r2 = (sp) + (0x28u);
    r0 = __h18_call_0014d404(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x28u)); }
    if (!Z) { (void)_cfg_add_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00130cf4; }
    r1 = r0;
    r0 = _cfg_rd32((r10 + 0x4u));
    r0 = __h18_call_00141940(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130b38; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00130c34; }
    goto L_00130cf4;
L_00130b38:;
    r0 = _cfg_rd32((sp + 0x2cu));
    r7 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!C) { goto L_00130cf4; }
L_00130b48:;
    r0 = 0x0u;
    _cfg_wr8((sp + 0x24u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr8((sp + 0x25u), r0);
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x10u), r8);
    _cfg_wr32((sp + 0x14u), r8);
    _cfg_wr32((sp + 0x18u), r8);
    _cfg_wr32((sp + 0x1cu), r8);
    r0 = _cfg_rd32((r10 + 0x4u));
    r5 = r10;
    r1 = r7;
    r6 = r11;
    r2 = (sp) + (0xcu);
    r0 = __h18_call_0014d448(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_00130c20; }
L_00130b90:;
    r0 = (r9) + ((r4 << 2u));
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00130c14; }
    _cfg_wr32((sp + 0x64u), r8);
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = (sp) + (0x64u);
    r0 = __h18_call_0014d2e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130c14; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((sp + 0x64u));
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00130c14; }
    r0 = (sp) + (0x68u);
    r0 = __h18_call_002ac880(r0, r1, r2, r3);
    r0 = (sp) + (0x68u);
    /* nop/hint */
    r0 = __h18_call_002ac864(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!C || Z) { goto L_00130c14; }
    r0 = _cfg_add_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00130c14; }
    r1 = _cfg_rd32(r0);
    r2 = r6;
    r0 = r5;
    r0 = __h18_call_002ac72c(r0, r1, r2, r3);
L_00130c14:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!C) { goto L_00130b90; }
L_00130c20:;
    r0 = _cfg_rd32((sp + 0x2cu));
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!C || Z) { goto L_00130b48; }
    goto L_00130cf4;
L_00130c34:;
    r5 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_00130cf4; }
    r0 = _cfg_rd32((r10 + 0x4u));
    r2 = (sp) + (0x60u);
    r1 = r5;
    r0 = __h18_call_0014d314(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130cf4; }
    _cfg_wr8((sp + 0x3cu), r4);
    _cfg_wr32((sp + 0x38u), r4);
    _cfg_wr8((sp + 0x3du), r4);
    r0 = _cfg_rd32((r10 + 0x4u));
    r2 = (sp) + (0x34u);
    r1 = r5;
    r0 = __h18_call_0014d390(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130cf4; }
    r0 = _cfg_rd32(r10);
    r1 = _cfg_rd32((sp + 0x60u));
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r10;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00130cf4; }
    r1 = r0;
    r0 = (sp) + (0x78u);
    r0 = __h18_call_002ac6d0(r0, r1, r2, r3);
    r12 = 0x0u;
    _cfg_wr8((sp + 0x10u), r12);
    _cfg_wr8((sp + 0x11u), r12);
    _cfg_wr8((sp + 0x12u), r12);
    r2 = _cfg_rd32((sp + 0x34u));
    r3 = r12;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0x78u);
    _cfg_wr8((sp + 0x13u), r12);
    _cfg_wr8((sp + 0x14u), r12);
    r0 = __h18_call_002ac614(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00130cf4; }
    r1 = _cfg_rd32((sp + 0x8u));
    r2 = r11;
    r0 = r10;
    r0 = __h18_call_002ac72c(r0, r1, r2, r3);
L_00130cf4:;
    r0 = _cfg_rd32((sp + 0x44u));
    r1 = _cfg_rd32((sp + 0x48u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((sp + 0x44u), r0);
    if (!C) { goto L_001308ac; }
L_00130d0c:;
    r0 = 0x1u;
L_00130d10:;
    sp = (sp) + (0x8cu);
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

// DECOMP_FUNC(0x0025cee4, 1304)
extern "C" u32 __h18_lift_0025cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025cee4");
extern "C" u32 __h18_lift_0025cee4(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 44u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, lr);
    r4 = (r0) + (0x3000u);
    r9 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r0 = _cfg_rd8((r4 + 0x84u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025d3ec; }
    r0 = _cfg_rd32((r4 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0025d3ec; }
    r0 = (r9) + (0x1000u);
    r0 = (r0) + (0x2b8u);
    r5 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((r4 + 0x5cu));
    r1 = (r0) + (0x5au);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r10 = 0x44ea00u;
    r4 = r0;
    r2 = 0x0u;
    r1 = 0x1u;
    r5 = _cfg_rd32(r10);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r11 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0025cf94; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r11);
L_0025cf94:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r5 = 0x29u;
    r2 = 0x56u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x57u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x58u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x59u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = _cfg_rd32(r10);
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
    if (Z) { goto L_0025d070; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_0025d070:;
    s[16] = 0x3f800000u;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = (r9) + (0xacu);
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x18u));
    r8 = 0x2eu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_0025d248; }
L_0025d0a8:;
    r0 = (r9) + (r5);
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x5cu);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025d238; }
    r1 = (r5) + (0x52u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r8 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r8 = (r8) + (0x1000u);
    r8 = (r8) + (0x2acu);
    r1 = _cfg_rd32(r8);
    r2 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r8 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0025d118; }
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0x18u), r11);
L_0025d118:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r8 = 0x2eu;
    r2 = 0x1cbu;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r9) + (0xacu);
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4bu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4au;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4cu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4du;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = _cfg_rd32(r10);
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
    if (Z) { goto L_0025d238; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_0025d238:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0025d0a8; }
    goto L_0025d3c8;
L_0025d248:;
    r0 = (r9) + (0x3000u);
    r0 = (r0) + (0x3a8u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = (r0) + (0x52u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r5 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x1u;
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
    if (Z) { goto L_0025d2ac; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r11);
L_0025d2ac:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x1cbu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r9) + (0xacu);
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4bu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4au;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4cu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4du;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = _cfg_rd32(r10);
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
    if (Z) { goto L_0025d3c8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_0025d3c8:;
    sp = (sp) + (0xcu);
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_002bf710(r0, r1, r2, r3);
L_0025d3ec:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x8u);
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
};

// DECOMP_FUNC(0x001ddcd0, 1384)
extern "C" u32 __h18_lift_001ddcd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001ddcd0");
extern "C" u32 __h18_lift_001ddcd0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    r8 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x88u);
    r0 = __h18_call_00262a44(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r0 = (r0) + (0x1cu);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001de228; }
    r4 = 0x65u;
    r11 = 0x0u;
    s[17] = 0x3f800000u;
    r3 = r9;
    r2 = 0x1u;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x34u), r11);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r9;
    r2 = 0x8au;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r9;
    r2 = 0x4au;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x49u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r1 = (0x1ddd80u) + (0x268u);
    r0 = (sp) + (0x48u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r5 + 0x8u));
    s[4] = s[17];
    r0 = (r0) + (r8);
    r1 = (r1) + (r9);
    s[1] = r0;
    s[0] = r1;
    r2 = (sp) + (0x48u);
    r1 = (~(0x0u));
    s[3] = 0x0u;
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = 0x3f0ccccdu;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x4cu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r2 = (0x1ddddcu) + (0x238u);
    r1 = 0x2u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = 0x1u;
    r2 = (r1) + (r8);
    r1 = (r0) + (r9);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0xe8u);
    r4 = r0;
    _cfg_wr32((sp + 0x38u), r0);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x40u), r0);
    r0 = r4;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    r10 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[16] = s[17]; }
    r7 = 0x0u;
    if (Z || (N != V)) { goto L_001de104; }
L_001dde38:;
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001de0f8; }
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x40u));
    r0 = (r0) + (r7);
    r5 = r0;
    r0 = __h18_call_00262a04(r0, r1, r2, r3);
    r6 = r0;
    r1 = (r7) + (0xa9u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dde98; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001ddea8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001ddf54; }
    goto L_001ddf38;
L_001dde98:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r11 = _cfg_rd16s((r4 + 0x8u));
    _cfg_wr32((sp + 0x34u), r0);
    goto L_001ddf38;
L_001ddea8:;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd32((r0 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001de018; }
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001de018; }
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r0) + (0xa9u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = _cfg_rd16s((r0 + 0x8u));
    lr = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x3fcu));
    r0 = (r2) - (r3);
    r2 = (r0 << 12u);
    r12 = _cfg_asr32(r2, 31u);
    r0 = (r2) + ((r12 >> 30u));
    r0 = _cfg_asr32(r0, 2u);
    r0 = (r0) * (r1);
    r11 = (r3) + (_cfg_asr32(r0, 12u));
    r0 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((lr + 0xau));
    r0 = (r0) - (r3);
    r0 = (r0 << 12u);
    r2 = _cfg_asr32(r0, 31u);
    r0 = (r0) + ((r2 >> 30u));
    r0 = _cfg_asr32(r0, 2u);
    r0 = (r0) * (r1);
    r0 = (r3) + (_cfg_asr32(r0, 12u));
L_001ddf34:;
    _cfg_wr32((sp + 0x34u), r0);
L_001ddf38:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001de024; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_001de054; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_001de084; }
    goto L_001de0f0;
L_001ddf54:;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd32((r0 + 0x3fcu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001de018; }
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001de018; }
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r0) + (0xa9u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x8u));
    lr = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x3fcu));
    r0 = (r2) - (r3);
    r2 = (r0 << 12u);
    r12 = _cfg_asr32(r2, 31u);
    r0 = (r2) + ((r12 >> 30u));
    r0 = _cfg_asr32(r0, 2u);
    r0 = (r0) * (r1);
    r11 = (r3) + (_cfg_asr32(r0, 12u));
    r0 = _cfg_rd16s((lr + 0xau));
    r3 = _cfg_rd16s((r4 + 0xau));
    r0 = (r0) - (r3);
    r0 = (r0 << 12u);
    r2 = _cfg_asr32(r0, 31u);
    r0 = (r0) + ((r2 >> 30u));
    r0 = _cfg_asr32(r0, 2u);
    r0 = (r0) * (r1);
    r0 = (r3) + (_cfg_asr32(r0, 12u));
    goto L_001ddf34;
L_001de018:;
    r11 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r4 + 0xau));
    goto L_001ddf34;
L_001de024:;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x34u));
    s[0] = s[16];
    r2 = (r9) + (r11);
    r3 = (r8) + (r0);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = r5;
    r0 = __h18_call_001a74c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001de0f0;
L_001de054:;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x34u));
    s[0] = s[16];
    r2 = (r9) + (r11);
    r3 = (r8) + (r0);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = r5;
    r0 = __h18_call_001af56c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001de0f0;
L_001de084:;
    r6 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = r6;
    if (Z || (N != V)) { goto L_001de0b0; }
L_001de094:;
    r0 = r4;
    r0 = __h18_call_00262a04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r6 = (r6) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001de094; }
L_001de0b0:;
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = 0x0u;
    s[0] = s[16];
    r4 = (r0) + (r6);
    r2 = (r9) + (r11);
    r0 = _cfg_rd8s((r4 + 0x10u));
    _cfg_wr32(sp, r1);
    r1 = r5;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x34u));
    r3 = (r8) + (r0);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_001a7700(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001de104; }
L_001de0f0:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001de0f8:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r10, N, Z, C, V);
    if (N != V) { goto L_001dde38; }
L_001de104:;
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r5 = (r4) + (r0);
    r0 = r5;
    r0 = __h18_call_00262a04(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = (r0) + (0xa9u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r7 = r0;
    r10 = 0x1u;
    if (Z) { goto L_001de160; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_001de190; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { goto L_001de1c0; }
    goto L_001de220;
L_001de160:;
    _cfg_wr32(sp, r10);
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[0] = s[17];
    r3 = (r1) + (r8);
    r2 = (r0) + (r9);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = r5;
    r0 = __h18_call_001a74c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001de220;
L_001de190:;
    _cfg_wr32(sp, r10);
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[0] = s[17];
    r3 = (r1) + (r8);
    r2 = (r0) + (r9);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = r5;
    r0 = __h18_call_001af56c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001de220;
L_001de1c0:;
    r6 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = r6;
    if (Z || (N != V)) { goto L_001de1ec; }
L_001de1d0:;
    r0 = r4;
    r0 = __h18_call_00262a04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r6 = (r6) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_001de1d0; }
L_001de1ec:;
    r0 = _cfg_rd32((sp + 0x20u));
    s[0] = s[17];
    r0 = (r0) + (r6);
    r0 = _cfg_rd8s((r0 + 0x10u));
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r0);
    r1 = _cfg_rd16s((r7 + 0xau));
    r0 = _cfg_rd16s((r7 + 0x8u));
    r3 = (r1) + (r8);
    r2 = (r0) + (r9);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = r5;
    r0 = __h18_call_001a7700(r0, r1, r2, r3);
L_001de220:;
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001de228:;
    sp = (sp) + (0x88u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x001977ac, 1408)
extern "C" u32 __h18_lift_001977ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001977ac");
extern "C" u32 __h18_lift_001977ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r1 = 0x43da90u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x24u);
    _cfg_wr32((sp + 0x18u), r0);
    r5 = _cfg_rd32(r1);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = __h18_call_0028f914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001977ec; }
    r0 = 0x418u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019784c; }
L_001977ec:;
    /* nop/hint */
    r0 = __h18_call_0028f914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00197828; }
    r0 = 0x453u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00197828; }
    r0 = 0x425u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019784c; }
L_00197828:;
    /* nop/hint */
    r0 = __h18_call_0028f914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00197854; }
    r0 = __h18_call_00223fa0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00197854; }
L_0019784c:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x18u), r0);
L_00197854:;
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x248u);
    r4 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r6); }
    (void)_cfg_sub_f(r0, 0x140u, N, Z, C, V);
    if (N == V) { goto L_00197d20; }
    r7 = 0xc9u;
    r3 = r6;
    r2 = 0x0u;
    r1 = 0x1du;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0x1u;
    r1 = 0x1du;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r5) + (0x34u);
    /* nop/hint */
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00197a70; }
    r0 = (0x8u) - (r8);
    r1 = (0x7u) - (r8);
    r0 = (r0) + ((r0 >> 31u));
    r3 = 0x4u;
    r1 = (r1) + ((r1 >> 31u));
    r0 = (r3) + (_cfg_asr32(r0, 1u));
    r2 = 0x14u;
    _cfg_wr32((sp + 0x1cu), r0);
    s[17] = 0x3f000000u;
    r0 = (r2) + (_cfg_asr32(r1, 1u));
    _cfg_wr32((sp + 0x20u), r0);
L_00197900:;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r6 = (r0) + (0x800u);
    r6 = (r6) + (0x104u);
    r0 = r6;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r10 = r0;
    r0 = r6;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r9 = r0;
    r0 = (r5) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0xadu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((sp + 0x18u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00197978; }
    r0 = r6;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00197978; }
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00197978; }
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V); }
    if (!Z) { goto L_00197a64; }
L_00197978:;
    r0 = _cfg_rd8s((r5 + 0x98u));
    r1 = r4;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    _cfg_logic_f((r8) & (0x1u), N, Z);
    r7 = r0;
    if (Z) { r0 = _cfg_rd32((sp + 0x1cu)); }
    if (!Z) { r0 = _cfg_rd32((sp + 0x20u)); }
    r1 = (r0) + (r4);
    r0 = 0x1du;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0xceu;
    r2 = 0x22u;
    r0 = (r0) + (r9);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x1du;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r6 + 0x8u));
    r11 = r7;
    r6 = (r0) + (r9);
    r7 = 0xd3u;
    r10 = (r10) + (r1);
    r0 = r11;
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x0u;
    r3 = r0;
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    r2 = (sp) + (0x14u);
    r1 = (sp) + (0x10u);
    r0 = r11;
    r0 = __h18_call_002ccb78(r0, r1, r2, r3);
    r0 = r9;
    /* nop/hint */
    r0 = __h18_call_00198e7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = s[17]; }
    if (!Z) { r0 = __h18_call_002bf710(r0, r1, r2, r3); }
    r2 = _cfg_rd32((sp + 0x10u));
    r3 = r10;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r2 = _cfg_rd32((sp + 0x14u));
    r3 = r10;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00197a64:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_00197900; }
L_00197a70:;
    r0 = (r5) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8((r5 + 0xadu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x18u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00197d20; }
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r6 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00197d20; }
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00197d20; }
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V); }
    if (Z) { goto L_00197d20; }
    r0 = r6;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r9 = r0;
    r0 = r6;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r10 = r0;
    r0 = (r5) + ((r4 << 1u));
    r0 = (r0) + (0xd00u);
    r0 = _cfg_rd16s((r0 + 0xf0u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r7 = 0x0u; }
    if (Z) { r6 = r7; }
    if (Z) { goto L_00197b28; }
    r0 = (r5) + (0xc00u);
    r0 = (r0) + (0x164u);
    r4 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r4;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
L_00197b28:;
    r0 = (r5) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r5 + 0x98u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    _cfg_logic_f((r8) & (0x1u), N, Z);
    r11 = r0;
    if (Z) { r0 = (0x8u) - (r8); }
    if (!Z) { r0 = (0x7u) - (r8); }
    if (Z) { r1 = 0xcu; }
    r0 = (r0) + ((r0 >> 31u));
    if (!Z) { r1 = 0x1bu; }
    r4 = (r1) + (_cfg_asr32(r0, 1u));
    r0 = (r5) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = (r0) + (r4);
    r0 = 0x1du;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r6 = (r6) + (r10);
    r1 = 0xd8u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r7 = (r7) + (r9);
    r2 = 0x23u;
    r3 = (r0) + (r7);
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_00197cc0; }
    r0 = (r5) + (0xc00u);
    r0 = (r0) + (0x164u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r8 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r5 = _cfg_rd32(r8);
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
    if (Z) { goto L_00197c24; }
    r2 = _cfg_rd32((r5 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_00197c24:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0xdbu;
    r2 = 0x23u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x1du;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    goto L_00197c78;
L_00197c78:;
    r5 = _cfg_rd32(r8);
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
    if (Z) { goto L_00197cb8; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_00197cb8:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00197cc0:;
    r3 = 0x1u;
    r2 = (sp) + (0xcu);
    r1 = (sp) + (0x8u);
    r0 = r11;
    r0 = __h18_call_002ccb78(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r5 = 0xddu;
    r1 = 0x1du;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r2 = _cfg_rd32((sp + 0x8u));
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x1du;
    r0 = (r0) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r2 = _cfg_rd32((sp + 0xcu));
    r3 = (r0) + (r9);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_00197d20:;
    sp = (sp) + (0x24u);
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
};

// DECOMP_FUNC(0x001458a8, 1416)
extern "C" u32 __h18_lift_001458a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001458a8");
extern "C" u32 __h18_lift_001458a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[400];
    _cfg_zero_sp(sp_buf, 400u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 400));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    r0 = (r0) + (0x18u);
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    s[4] = 0x4222f983u;
    r12 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10cu);
    lr = r12;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (r4) + (0x10u);
    _cfg_wr32((r4 + 0x20u), s[0]);
    s[1] = 0xbf800000u;
    _cfg_wr32((r4 + 0xcu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[1] = _cfg_rd32((r4 + 0x38u));
    r0 = 0x47800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[5] = s[0];
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { r3 = 0x1u; }
    if (C) { r3 = 0x0u; }
    s[3] = 0x47800000u;
    s[1] = s[5];
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00145930; }
L_00145920:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00145920; }
L_00145930:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0014594c; }
L_0014593c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0014593c; }
L_0014594c:;
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00145968; }
L_00145958:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00145958; }
L_00145968:;
    s[6] = static_cast<u32>(_cfg_f32(s[2]));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = s[6];
    s[6] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = ((r1) & 0xFFFFu);
    r2 = s[6];
    s[6] = static_cast<u32>(_cfg_f32(s[1]));
    r2 = ((r2) & 0xFFFFu);
    r6 = (r2) & (0xffu);
    r5 = s[6];
    s[6] = r1;
    r1 = (r1) & (0xffu);
    r5 = ((r5) & 0xFFFFu);
    r7 = (r5) & (0xffu);
    s[7] = _cfg_u32(static_cast<float>(s[6]));
    s[6] = r2;
    r2 = 0x407fc0u;
    r6 = (r2) + ((r6 << 4u));
    s[8] = _cfg_u32(static_cast<float>(s[6]));
    s[6] = r5;
    r5 = (r2) + ((r1 << 4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[7]));
    s[7] = _cfg_rd32(r5);
    s[10] = _cfg_rd32((r5 + 0x4u));
    r1 = (r2) + ((r7 << 4u));
    s[6] = _cfg_u32(static_cast<float>(s[6]));
    r5 = (r5) + (0x8u);
    s[9] = _cfg_rd32((r6 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[8]));
    { u32 _b = r5;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    }
    s[8] = _cfg_rd32(r1);
    s[11] = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x8u);
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[2]) * _cfg_f32(s[12])));
    { u32 _b = r1;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[6]));
    s[6] = _cfg_rd32(r6);
    r6 = (r6) + (0x8u);
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    { u32 _b = r6;
    s[14] = _cfg_rd32(_b + 0u);
    s[15] = _cfg_rd32(_b + 4u);
    }
    r1 = (sp) + (0xe4u);
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[14])));
    if (!Z) { s[7] = _cfg_u32((-_cfg_f32(s[7]))); }
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[0]) * _cfg_f32(s[15])));
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { s[8] = _cfg_u32((-_cfg_f32(s[8]))); }
    s[0] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[11]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[11]));
    s[14] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[9]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[9]));
    s[2] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[8]));
    s[13] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[8]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[9]));
    s[9] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[9]));
    s[15] = _cfg_u32((-_cfg_f32(s[6])));
    s[7] = s[2];
    s[12] = s[13];
    _cfg_wr32((sp + 0xe0u), s[8]);
    _cfg_wr32((sp + 0xf4u), s[14]);
    _cfg_wr32((sp + 0xf8u), s[9]);
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[0]) * _cfg_f32(s[6])));
    s[12] = _cfg_u32((-_cfg_f32(s[12])) + (_cfg_f32(s[1]) * _cfg_f32(s[6])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[13]) * _cfg_f32(s[6])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[6])));
    _cfg_wr32((sp + 0xd8u), s[7]);
    _cfg_wr32((sp + 0xf0u), s[15]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (sp) + (0xd0u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[11]);
    _cfg_wr32(_b + 4u, s[12]);
    }
    r1 = 0x0u;
    _cfg_wr32((sp + 0xdcu), r1);
    _cfg_wr32((sp + 0xecu), r1);
    _cfg_wr32((sp + 0xfcu), r1);
    s[0] = _cfg_rd32((r4 + 0x3cu));
    r5 = r1;
    r7 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[0] = s[5];
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[2] = s[5];
    if (!C) { r6 = 0x1u; }
    if (C) { r6 = 0x0u; }
    r3 = s[1];
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (N != V) { goto L_00145ae4; }
L_00145ad4:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r3 = s[1];
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (N == V) { goto L_00145ad4; }
L_00145ae4:;
    r3 = s[2];
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (N != V) { goto L_00145b00; }
L_00145af0:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r3 = s[2];
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (N == V) { goto L_00145af0; }
L_00145b00:;
    s[6] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r3 = s[6];
    s[6] = static_cast<u32>(_cfg_f32(s[1]));
    r3 = ((r3) & 0xFFFFu);
    r12 = s[6];
    s[6] = static_cast<u32>(_cfg_f32(s[2]));
    r12 = ((r12) & 0xFFFFu);
    lr = s[6];
    s[6] = r3;
    r3 = (r3) & (0xffu);
    lr = ((lr) & 0xFFFFu);
    s[7] = lr;
    r3 = (r2) + ((r3 << 4u));
    s[8] = _cfg_u32(static_cast<float>(s[6]));
    s[6] = r12;
    r12 = (r12) & (0xffu);
    lr = (lr) & (0xffu);
    s[7] = _cfg_u32(static_cast<float>(s[7]));
    r12 = (r2) + ((r12 << 4u));
    { u32 _b = r3;
    s[10] = _cfg_rd32(_b + 0u);
    r3 = _b + 4u;
    }
    s[6] = _cfg_u32(static_cast<float>(s[6]));
    lr = (r2) + ((lr << 4u));
    { u32 _b = r3;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    s[13] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[8]));
    s[8] = _cfg_rd32((r12 + 0x4u));
    s[9] = _cfg_rd32((lr + 0x4u));
    r3 = (sp) + (0x5cu);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[7]));
    s[7] = _cfg_rd32(lr);
    lr = (lr) + (0x8u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[6]));
    s[6] = _cfg_rd32(r12);
    r12 = (r12) + (0x8u);
    { u32 _b = lr;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[0]) * _cfg_f32(s[12])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[0]) * _cfg_f32(s[13])));
    { u32 _b = r12;
    s[14] = _cfg_rd32(_b + 0u);
    s[15] = _cfg_rd32(_b + 4u);
    }
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[2]) * _cfg_f32(s[16])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[2]) * _cfg_f32(s[17])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[1]) * _cfg_f32(s[14])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[1]) * _cfg_f32(s[15])));
    if (!Z) { s[10] = _cfg_u32((-_cfg_f32(s[10]))); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[9]));
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { s[7] = _cfg_u32((-_cfg_f32(s[7]))); }
    s[12] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[9]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[8]));
    s[15] = _cfg_u32((-_cfg_f32(s[6])));
    s[13] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[7]));
    s[14] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[7]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[8]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[8]));
    s[8] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[8]));
    _cfg_wr32((sp + 0x58u), s[9]);
    s[0] = s[13];
    s[1] = s[14];
    _cfg_wr32((sp + 0x68u), s[7]);
    _cfg_wr32((sp + 0x7cu), s[10]);
    _cfg_wr32((sp + 0x80u), s[8]);
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[12]) * _cfg_f32(s[6])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[6])));
    s[12] = _cfg_u32((-_cfg_f32(s[12])) + (_cfg_f32(s[13]) * _cfg_f32(s[6])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[14]) * _cfg_f32(s[6])));
    _cfg_wr32((sp + 0x70u), s[12]);
    _cfg_wr32((sp + 0x6cu), s[2]);
    _cfg_wr32((sp + 0x78u), s[15]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((sp + 0x64u), r1);
    _cfg_wr32((sp + 0x74u), r1);
    _cfg_wr32((sp + 0x84u), r1);
    s[0] = _cfg_rd32((r4 + 0x40u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[2] = s[5];
    r12 = 0x0u;
    r3 = r12;
    _cfg_vcmp_f(s[0], s[5], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (!C) { lr = 0x1u; }
    if (C) { lr = 0x0u; }
    r5 = s[0];
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N != V) { goto L_00145c68; }
L_00145c58:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r5 = s[0];
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N == V) { goto L_00145c58; }
L_00145c68:;
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[5]));
    r0 = ((r0) & 0xFFFFu);
    r5 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    r5 = ((r5) & 0xFFFFu);
    r6 = s[1];
    s[1] = r0;
    r6 = ((r6) & 0xFFFFu);
    goto L_00145cb0;
L_00145cb0:;
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = r5;
    r0 = (r0) & (0xffu);
    r5 = (r5) & (0xffu);
    r0 = (r2) + ((r0 << 4u));
    r5 = (r2) + ((r5 << 4u));
    s[7] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = r6;
    r6 = (r6) & (0xffu);
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r2 = (r2) + ((r6 << 4u));
    s[6] = _cfg_rd32((r5 + 0x4u));
    s[2] = _cfg_rd32(r2);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[8] = _cfg_rd32((r2 + 0x4u));
    r2 = (r2) + (0x8u);
    s[4] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[4]));
    { u32 _b = r2;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r2 = (sp) + (0xd0u);
    s[5] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_rd32(r0);
    r0 = (r0) + (0x8u);
    s[0] = _cfg_rd32(r5);
    r5 = (r5) + (0x8u);
    { u32 _b = r0;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x8u);
    { u32 _b = r5;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[9])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[5]) * _cfg_f32(s[13])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[3]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[11])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[5]) * _cfg_f32(s[14])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[4]) * _cfg_f32(s[12])));
    if (!Z) { s[1] = _cfg_u32((-_cfg_f32(s[1]))); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[8]));
    s[9] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[8]));
    s[12] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[6]));
    s[13] = _cfg_u32((-_cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    s[10] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[11] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[6]));
    s[2] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x88u), s[8]);
    s[1] = s[4];
    s[5] = s[10];
    _cfg_wr32((sp + 0x98u), s[11]);
    _cfg_wr32((sp + 0xacu), s[12]);
    _cfg_wr32((sp + 0xb0u), s[2]);
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[10]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x8cu), s[1]);
    _cfg_wr32((sp + 0xa0u), s[3]);
    _cfg_wr32((sp + 0x90u), s[5]);
    _cfg_wr32((sp + 0x9cu), s[9]);
    _cfg_wr32((sp + 0xa8u), s[13]);
    _cfg_wr32((sp + 0x94u), r1);
    _cfg_wr32((sp + 0xa4u), r1);
    _cfg_wr32((sp + 0xb4u), r1);
    r1 = (sp) + (0x58u);
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r2 = (sp) + (0x88u);
    r0 = r1;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    r2 = (r4) + (0x18u);
    r1 = (sp) + (0x8u);
    r0 = r2;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r2 = (r4) + (0xcu);
    r1 = (sp) + (0x8u);
    r0 = r2;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xcu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x10u));
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x10u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x14u));
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x14u), s[0]);
    sp = (sp) + (0x10cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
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

// DECOMP_FUNC(0x001f6ac4, 1484)
extern "C" u32 __h18_lift_001f6ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001f6ac4");
extern "C" u32 __h18_lift_001f6ac4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[584];
    _cfg_zero_sp(sp_buf, 584u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 584));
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
    r4 = r0;
    r5 = 0x44ea00u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x1c4u);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x60u));
    _cfg_wr32((sp + 0x24u), r1);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { _cfg_wr32((sp + 0x24u), r0); }
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001f6b10; }
    r2 = (sp) + (0x28u);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
L_001f6b10:;
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_001f6b2c; }
    r2 = (sp) + (0x198u);
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
L_001f6b2c:;
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_001f6b48; }
    r2 = (sp) + (0xd0u);
    r1 = 0x4u;
    r0 = r4;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
L_001f6b48:;
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_001f6b64; }
    r2 = (sp) + (0x1a0u);
    r1 = 0x20u;
    r0 = r4;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
L_001f6b64:;
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_001f6b80; }
    r2 = (sp) + (0xc8u);
    r1 = 0x80u;
    r0 = r4;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
L_001f6b80:;
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_001f6ba8; }
    r2 = (sp) + (0xc8u);
    r1 = 0x8u;
    r0 = r4;
    r0 = __h18_call_002575a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f6bbc;
L_001f6ba8:;
    _cfg_logic_f((r0) & (0x80000u), N, Z);
    if (Z) { goto L_001f6bbc; }
    r0 = (r4) + (0x40u);
    r1 = 0x0u;
    { u32 _a = (sp + 0xc8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_001f6bbc:;
    r5 = 0x44ea00u;
    r1 = _cfg_rd32((r4 + 0xb4u));
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x67u));
    r1 = _cfg_rd8((r4 + 0x66u));
    r2 = _cfg_rd8((r4 + 0x65u));
    s[2] = r0;
    r3 = _cfg_rd8((r4 + 0x64u));
    s[1] = r1;
    s[3] = r2;
    s[0] = 0x3b808081u;
    r0 = _cfg_rd32(r5);
    s[6] = _cfg_u32(static_cast<float>(s[2]));
    s[2] = r3;
    s[5] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    r0 = __h18_call_00343a48(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xa8u));
    r0 = 0x0u;
    _cfg_wr32((sp + 0x1a8u), r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    r1 = _cfg_rd32((r0 + 0x30u));
    _cfg_wr32((sp + 0x1acu), r1);
    r1 = _cfg_rd32((r0 + 0x38u));
    _cfg_wr32((sp + 0x34u), r1);
    r0 = _cfg_rd32((r0 + 0x3cu));
    _cfg_wr32((sp + 0xc0u), r0);
    if (!Z) { r0 = (r4) + (0xacu); }
    if (!Z) { _cfg_wr32((sp + 0x1a8u), r0); }
    r0 = (sp) + (0x70u);
    r0 = __h18_call_0028cbd0(r0, r1, r2, r3);
    s[19] = 0x0u;
    s[18] = 0x3f800000u;
    _cfg_wr32((sp + 0x7cu), s[19]);
    _cfg_wr32((sp + 0x8cu), s[19]);
    _cfg_wr32((sp + 0x9cu), s[19]);
    _cfg_wr32((sp + 0xa0u), s[19]);
    _cfg_wr32((sp + 0xa4u), s[19]);
    _cfg_wr32((sp + 0xa8u), s[19]);
    r1 = (sp) + (0x70u);
    _cfg_wr32((sp + 0xacu), s[18]);
    r0 = r1;
    r0 = __h18_call_002b7aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x30u), r0);
    if (Z || (N != V)) { goto L_001f706c; }
    s[20] = 0x3f000000u;
    s[17] = 0xbf800000u;
    s[21] = 0x4222f983u;
L_001f6ca4:;
    r0 = _cfg_rd32((sp + 0x30u));
    r12 = _cfg_rd32((sp + 0xd0u));
    r3 = _cfg_rd32((sp + 0x198u));
    s[16] = s[19];
    r1 = (r0) + ((r0 << 1u));
    r0 = _cfg_rd32((sp + 0x1acu));
    r2 = _cfg_rd32((sp + 0x1a8u));
    r7 = _cfg_rd32((sp + 0x28u));
    r8 = (r0) + ((r1 << 4u));
    r1 = _cfg_rd32((sp + 0x30u));
    r0 = _cfg_rd32((sp + 0x34u));
    s[0] = s[16];
    s[1] = s[16];
    r9 = (r0) + ((r1 << 4u));
    r0 = _cfg_rd32((sp + 0xc0u));
    r10 = _cfg_rd32((sp + 0xc8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = (r0) + ((r1 << 5u));
    _cfg_wr32((sp + 0x1b0u), r0);
    r4 = _cfg_rd32(r3);
    r3 = _cfg_rd8((r3 + 0x3u));
    r0 = _cfg_rd32((sp + 0x1a0u));
    r5 = (sp) + (0x70u);
    { u32 _b = r12;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r12 = _cfg_rev32(r4);
    r12 = (r12) & ~(0xffu);
    s[4] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    r3 = (r3) | (r12);
    _cfg_wr32((sp + 0xb8u), r3);
    if (Z) { goto L_001f6d2c; }
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[2]) * _cfg_f32(s[4])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[3]) * _cfg_f32(s[5])));
L_001f6d2c:;
    s[6] = s[16];
    r1 = (sp) + (0x58u);
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x40u), s[3]);
    _cfg_wr32((sp + 0x44u), s[2]);
    _cfg_wr32((sp + 0x48u), s[6]);
    _cfg_wr32((sp + 0x4cu), s[3]);
    s[3] = s[16];
    _cfg_wr32((sp + 0x50u), s[1]);
    _cfg_wr32((sp + 0x54u), s[6]);
    _cfg_wr32((sp + 0x60u), s[3]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[1] = s[16];
    _cfg_wr32((sp + 0x64u), s[0]);
    _cfg_wr32((sp + 0x68u), s[2]);
    r1 = (sp) + (0x1b8u);
    _cfg_wr32((sp + 0x6cu), s[1]);
    s[0] = _cfg_rd32(r0);
    r0 = (sp) + (0x1b4u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[3] = _cfg_rd32((sp + 0x1b8u));
    s[4] = _cfg_rd32((sp + 0x1b4u));
    r3 = (sp) + (0x11cu);
    s[5] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[3]));
    s[1] = s[3];
    r2 = (sp) + (0x118u);
    r1 = r5;
    r0 = (sp) + (0x158u);
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[16])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[5]) * _cfg_f32(s[18])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    _cfg_wr32((sp + 0x118u), s[1]);
    _cfg_wr32((sp + 0x124u), s[16]);
    s[5] = s[2];
    s[8] = s[0];
    s[7] = s[0];
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[4]) * _cfg_f32(s[17])));
    s[6] = s[0];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[16])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - (_cfg_f32(s[4]) * _cfg_f32(s[17])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) - (_cfg_f32(s[4]) * _cfg_f32(s[16])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) - (_cfg_f32(s[4]) * _cfg_f32(s[16])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[4]) * _cfg_f32(s[16])));
    _cfg_wr32((sp + 0x128u), s[2]);
    _cfg_wr32((sp + 0x12cu), s[1]);
    _cfg_wr32((sp + 0x130u), s[8]);
    _cfg_wr32((sp + 0x134u), s[16]);
    _cfg_wr32((sp + 0x138u), s[7]);
    _cfg_wr32((sp + 0x13cu), s[0]);
    _cfg_wr32((sp + 0x140u), s[3]);
    _cfg_wr32((sp + 0x144u), s[16]);
    _cfg_wr32((sp + 0x148u), s[16]);
    _cfg_wr32((sp + 0x14cu), s[16]);
    _cfg_wr32((sp + 0x150u), s[16]);
    _cfg_wr32((sp + 0x154u), s[18]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    r1 = (sp) + (0x158u);
    r5 = (sp) + (0xd8u);
    r6 = (sp) + (0x40u);
    r11 = 0x4u;
    r4 = 0x0u;
    _cfg_wr32((sp + 0x8u), r1);
L_001f6e40:;
    r1 = _cfg_rd32((sp + 0x8u));
    r2 = r6;
    r0 = r5;
    r0 = __h18_call_00257554(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r11, N, Z, C, V);
    r5 = (r5) + (0x10u);
    r6 = (r6) + (0xcu);
    if (!C) { goto L_001f6e40; }
    r0 = __h18_call_0025760c(r0, r1, r2, r3);
    s[1] = _cfg_rd32(r7);
    s[0] = _cfg_rd32((sp + 0xd8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(r8, s[0]);
    s[0] = _cfg_rd32((r7 + 0x4u));
    s[1] = _cfg_rd32((sp + 0xdcu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r8 + 0x4u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x8u));
    s[0] = _cfg_rd32((sp + 0xe0u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x8u), s[0]);
    r0 = _cfg_rd32((sp + 0xb8u));
    _cfg_wr32(r9, r0);
    r0 = _cfg_rd32((sp + 0x1b0u));
    s[3] = _cfg_rd32((r10 + 0x8u));
    _cfg_wr32(r0, s[3]);
    r0 = _cfg_rd32((sp + 0x1b0u));
    s[4] = _cfg_rd32((r10 + 0x4u));
    _cfg_wr32((r0 + 0x4u), s[4]);
    r0 = _cfg_rd32(r9);
    { u32 _b = r8;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    s[1] = _cfg_rd32(r7);
    s[0] = _cfg_rd32((sp + 0xe8u));
    r2 = _cfg_rd32((sp + 0x1b0u));
    r1 = (r8) + (0xcu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0xcu), s[0]);
    s[1] = _cfg_rd32((r7 + 0x4u));
    s[0] = _cfg_rd32((sp + 0xecu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x10u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x8u));
    s[0] = _cfg_rd32((sp + 0xf0u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x14u), s[0]);
    r3 = _cfg_rd32((sp + 0xb8u));
    _cfg_wr32((r9 + 0x4u), r3);
    s[3] = _cfg_rd32((r10 + 0x8u));
    _cfg_wr32((r2 + 0x8u), s[3]);
    s[4] = _cfg_rd32((r10 + 0xcu));
    _cfg_wr32((r2 + 0xcu), s[4]);
    r0 = _cfg_rd32((r9 + 0x4u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    s[1] = _cfg_rd32(r7);
    s[0] = _cfg_rd32((sp + 0xf8u));
    r2 = _cfg_rd32((sp + 0x1b0u));
    r1 = (r8) + (0x18u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x18u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x4u));
    s[0] = _cfg_rd32((sp + 0xfcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x1cu), s[0]);
    s[1] = _cfg_rd32((r7 + 0x8u));
    s[0] = _cfg_rd32((sp + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x20u), s[0]);
    r3 = _cfg_rd32((sp + 0xb8u));
    _cfg_wr32((r9 + 0x8u), r3);
    s[3] = _cfg_rd32(r10);
    _cfg_wr32((r2 + 0x10u), s[3]);
    s[4] = _cfg_rd32((r10 + 0xcu));
    _cfg_wr32((r2 + 0x14u), s[4]);
    goto L_001f6f90;
L_001f6f90:;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r9 + 0x8u));
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    s[1] = _cfg_rd32(r7);
    s[0] = _cfg_rd32((sp + 0x108u));
    r2 = _cfg_rd32((sp + 0x1b0u));
    r1 = (r8) + (0x24u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x24u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x28u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x8u));
    s[0] = _cfg_rd32((sp + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x2cu), s[0]);
    r3 = _cfg_rd32((sp + 0xb8u));
    _cfg_wr32((r9 + 0xcu), r3);
    s[3] = _cfg_rd32(r10);
    _cfg_wr32((r2 + 0x18u), s[3]);
    s[4] = _cfg_rd32((r10 + 0x4u));
    _cfg_wr32((r2 + 0x1cu), s[4]);
    r0 = _cfg_rd32((r9 + 0xcu));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x30u));
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = _cfg_rd32((sp + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((sp + 0x30u), r0);
    r2 = (r2) + (r1);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32((sp + 0x28u), r2);
    r2 = (sp) + (0x198u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x198u), r0);
    r0 = _cfg_rd32((sp + 0xd4u));
    r1 = _cfg_rd32((sp + 0xd0u));
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0xd0u), r0);
    r0 = _cfg_rd32((sp + 0x1a4u));
    r1 = _cfg_rd32((sp + 0x1a0u));
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x1a0u), r0);
    { u32 _a = (sp + 0xc8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0xc8u), r0);
    if (N != V) { goto L_001f6ca4; }
L_001f706c:;
    r4 = 0x44ea00u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    sp = (sp) + (0x1c4u);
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

// DECOMP_FUNC(0x003053c4, 1500)
extern "C" u32 __h18_lift_003053c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003053c4");
extern "C" u32 __h18_lift_003053c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 44u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, lr);
    r10 = r1;
    r1 = 0xaaaaaaabu;
    r11 = 0x4ea81cu;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x4u);
    r12 = r11;
    lr = (r12) + (0x100u);
    r0 = _cfg_rd32((sp + 0x24u));
    s[20] = 0x3f800000u;
    r0 = _cfg_rd32((r0 + 0x10u));
    r9 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32(r0);
    r8 = _cfg_rd16s((r0 + 0x8u));
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r9)); r3 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r4 = _cfg_rd32((r2 + 0x38u));
    r6 = (r1 >> 1u);
    r1 = _cfg_rd32((r0 + 0x58u));
    s[0] = r6;
    r1 = (r1) | (0x20u);
    _cfg_wr32((r0 + 0x58u), r1);
    _cfg_wr32(sp, r4);
    r0 = _cfg_rd32(r10);
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = 0x0u;
    r1 = (r0 << 8u);
    r3 = (r0 << 16u);
    r2 = (r1 >> 24u);
    r1 = (r0 >> 24u);
    s[3] = r1;
    s[4] = r2;
    r0 = (r0) & (0xffu);
    r3 = (r3 >> 24u);
    s[2] = r0;
    s[5] = r3;
    s[6] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[22] = _cfg_u32(_cfg_f32(s[20]) / _cfg_f32(s[1]));
    s[1] = 0x3b808081u;
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(static_cast<float>(s[5]));
    r0 = (r11) + (0x108u);
    s[15] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    s[21] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[12] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[11] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x100u), s[15]);
    _cfg_wr32((r11 + 0x104u), s[21]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[11]);
    _cfg_wr32(_b + 4u, s[12]);
    }
    r0 = _cfg_rd32((r10 + 0x4u));
    r1 = (r0 << 8u);
    r3 = (r0 << 16u);
    r2 = (r1 >> 24u);
    r1 = (r0 >> 24u);
    s[2] = r1;
    r0 = (r0) & (0xffu);
    s[3] = r2;
    s[5] = r0;
    r3 = (r3 >> 24u);
    s[4] = r3;
    s[7] = _cfg_u32(static_cast<float>(s[2]));
    r0 = (r12) + (0x104u);
    s[6] = _cfg_u32(static_cast<float>(s[3]));
    s[2] = _cfg_u32(static_cast<float>(s[5]));
    s[3] = _cfg_u32(static_cast<float>(s[4]));
    s[17] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    s[6] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    _cfg_wr32((r12 + 0x100u), s[17]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    r0 = _cfg_rd32((r10 + 0x8u));
    r1 = (r0 << 8u);
    r3 = (r0 << 16u);
    r2 = (r1 >> 24u);
    r1 = (r0 >> 24u);
    s[2] = r1;
    s[3] = r2;
    r0 = (r0) & (0xffu);
    r3 = (r3 >> 24u);
    s[8] = r0;
    s[7] = r3;
    s[10] = _cfg_u32(static_cast<float>(s[2]));
    s[9] = _cfg_u32(static_cast<float>(s[3]));
    r0 = (lr) + (0x8u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    s[2] = _cfg_u32(static_cast<float>(s[8]));
    s[3] = _cfg_u32(static_cast<float>(s[7]));
    r7 = 0x0u;
    s[19] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[1]));
    s[18] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    s[14] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[13] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    _cfg_wr32(lr, s[19]);
    _cfg_wr32((lr + 0x4u), s[18]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[13]);
    _cfg_wr32(_b + 4u, s[14]);
    }
    r0 = _cfg_rd32((r10 + 0xcu));
    r1 = (r0 << 8u);
    r3 = (r0 << 16u);
    r2 = (r1 >> 24u);
    r1 = (r0 >> 24u);
    r0 = (r0) & (0xffu);
    s[8] = r1;
    s[7] = r0;
    r3 = (r3 >> 24u);
    s[3] = r3;
    s[2] = r2;
    r0 = (lr) + (0x4u);
    s[8] = _cfg_u32(static_cast<float>(s[8]));
    s[7] = _cfg_u32(static_cast<float>(s[7]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[16] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[1]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[1]));
    if (C && !Z) { s[8] = 0x437f0000u; }
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32(lr, s[16]);
    _cfg_wr32((lr + 0xcu), s[7]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    if (!C || Z) { goto L_00305890; }
L_003055a8:;
    s[10] = s[21];
    _cfg_wr32((r11 + 0x110u), s[15]);
    r1 = (r11) + (0x114u);
    s[9] = s[18];
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[10]);
    _cfg_wr32(_b + 4u, s[11]);
    _cfg_wr32(_b + 8u, s[12]);
    }
    s[10] = s[19];
    r3 = (r11) + (0x108u);
    s[1] = _cfg_u32(_cfg_f32(s[20]) - _cfg_f32(s[0]));
    r0 = r11;
    r1 = (r0) + (0x100u);
    _cfg_wr32((r11 + 0x100u), s[10]);
    _cfg_wr32((r11 + 0x104u), s[9]);
    s[9] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[0]));
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r6, r7, N, Z, C, V);
    r2 = r4;
    _cfg_wr32((r11 + 0x100u), s[9]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[13]);
    _cfg_wr32(_b + 4u, s[14]);
    }
    r3 = (r0) + (0x110u);
    s[9] = _cfg_rd32((r11 + 0x104u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[0]));
    _cfg_wr32((r11 + 0x104u), s[9]);
    s[9] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[0]));
    _cfg_wr32((r11 + 0x108u), s[9]);
    s[9] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[0]));
    _cfg_wr32((r11 + 0x10cu), s[9]);
    s[9] = _cfg_rd32((r0 + 0x110u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x110u), s[9]);
    s[9] = _cfg_rd32((r0 + 0x114u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x114u), s[9]);
    s[9] = _cfg_rd32((r0 + 0x118u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x118u), s[9]);
    s[9] = _cfg_rd32((r0 + 0x11cu));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x11cu), s[9]);
    s[10] = _cfg_rd32((r0 + 0x110u));
    s[9] = _cfg_rd32((r0 + 0x100u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[10]));
    _cfg_wr32((r0 + 0x100u), s[9]);
    s[9] = _cfg_rd32((r0 + 0x104u));
    s[10] = _cfg_rd32((r3 + 0x4u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[10]));
    _cfg_wr32((r0 + 0x104u), s[9]);
    s[9] = _cfg_rd32((r0 + 0x108u));
    s[10] = _cfg_rd32((r3 + 0x8u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[10]));
    _cfg_wr32((r0 + 0x108u), s[9]);
    s[10] = _cfg_rd32((r3 + 0xcu));
    s[9] = _cfg_rd32((r0 + 0x10cu));
    r3 = r1;
    s[9] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[10]));
    _cfg_wr32((r0 + 0x10cu), s[9]);
    s[9] = _cfg_rd32(r1);
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[8]));
    s[9] = static_cast<u32>(_cfg_f32(s[9]));
    r1 = s[9];
    s[9] = _cfg_rd32((r3 + 0x4u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[8]));
    r1 = (r1 << 24u);
    s[9] = static_cast<u32>(_cfg_f32(s[9]));
    r12 = s[9];
    s[9] = _cfg_rd32((r3 + 0x8u));
    lr = (r12) & (0xffu);
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[8]));
    s[9] = static_cast<u32>(_cfg_f32(s[9]));
    r12 = s[9];
    s[9] = _cfg_rd32((r3 + 0xcu));
    r12 = (r12) & (0xffu);
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[8]));
    s[9] = static_cast<u32>(_cfg_f32(s[9]));
    r3 = s[9];
    r3 = (r3) & (0xffu);
    r1 = (r1) | ((lr << 16u));
    r1 = (r1) | ((r12 << 8u));
    r3 = (r3) | (r1);
    r1 = _cfg_rev32(r3);
    r12 = (r1 >> 16u);
    r1 = _cfg_rev32(r3);
    lr = (r1 >> 8u);
    r1 = _cfg_rev32(r3);
    r3 = _cfg_rev32(r3);
    r5 = (r1 >> 24u);
    _cfg_wr8((r4 + 0x4u), r5);
    _cfg_wr8((r4 + 0x5u), r12);
    _cfg_wr8((r4 + 0x6u), lr);
    _cfg_wr8((r4 + 0x7u), r3);
    _cfg_wr32((r0 + 0x110u), s[17]);
    r1 = (r0) + (0x114u);
    r3 = (r0) + (0x104u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    r12 = (r0) + (0x100u);
    _cfg_wr32((r0 + 0x100u), s[16]);
    _cfg_wr32((r0 + 0x10cu), s[7]);
    r1 = (r0) + (0x110u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    lr = r1;
    s[9] = _cfg_rd32((r0 + 0x100u));
    r3 = r12;
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x100u), s[9]);
    s[9] = _cfg_rd32((r0 + 0x104u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x104u), s[9]);
    s[9] = _cfg_rd32((r0 + 0x108u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x108u), s[9]);
    s[9] = _cfg_rd32((r12 + 0xcu));
    r0 = (r11) + (0x100u);
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[22]));
    _cfg_wr32((r12 + 0xcu), s[9]);
    s[9] = _cfg_rd32(r1);
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    _cfg_wr32(r1, s[9]);
    s[9] = _cfg_rd32((r1 + 0x4u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x4u), s[9]);
    s[9] = _cfg_rd32((r1 + 0x8u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x8u), s[9]);
    s[9] = _cfg_rd32((r1 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0xcu), s[1]);
    s[1] = _cfg_rd32(r3);
    s[9] = _cfg_rd32(lr);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[9]));
    _cfg_wr32(r3, s[1]);
    s[1] = _cfg_rd32((r3 + 0x4u));
    s[9] = _cfg_rd32((lr + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[9]));
    _cfg_wr32((r3 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r3 + 0x8u));
    s[9] = _cfg_rd32((lr + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[9]));
    _cfg_wr32((r3 + 0x8u), s[1]);
    s[9] = _cfg_rd32((lr + 0xcu));
    goto L_003057f0;
L_003057f0:;
    s[1] = _cfg_rd32((r3 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[9]));
    _cfg_wr32((r3 + 0xcu), s[1]);
    s[1] = _cfg_rd32(r0);
    s[23] = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (0x4u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[8]));
    { u32 _b = r0;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    s[23] = _cfg_u32(_cfg_f32(s[23]) * _cfg_f32(s[8]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[8]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[8]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    s[9] = static_cast<u32>(_cfg_f32(s[9]));
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[10]));
    r0 = (r0 << 24u);
    r1 = s[9];
    r1 = (r1) & (0xffu);
    r3 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[23]));
    r0 = (r0) | ((r1 << 16u));
    r3 = (r3) & (0xffu);
    r0 = (r0) | ((r3 << 8u));
    r12 = s[1];
    r12 = (r12) & (0xffu);
    r0 = (r0) | (r12);
    r12 = _cfg_rev32(r0);
    r1 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r12 = (r12 >> 24u);
    r1 = (r1 >> 16u);
    _cfg_wr8(r2, r12);
    r0 = _cfg_rev32(r0);
    r3 = (r3 >> 8u);
    _cfg_wr8((r2 + 0x1u), r1);
    _cfg_wr8((r2 + 0x2u), r3);
    _cfg_wr8((r2 + 0x3u), r0);
    { u32 _a = r4; u32 _wb = (r4 + 0xcu); r0 = _cfg_rd32(_a); r4 = _wb; }
    _cfg_wr32((r2 + 0x8u), r0);
    if (C && !Z) { goto L_003055a8; }
L_00305890:;
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    r5 = 0x1u;
    if (C && !Z) { r6 = (r9 << 2u); }
    if (!C || Z) { goto L_003058c0; }
L_003058a0:;
    r1 = _cfg_rd32(sp);
    r2 = r6;
    r0 = r4;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r8, r5, N, Z, C, V);
    r4 = (r4) + ((r9 << 2u));
    if (C && !Z) { goto L_003058a0; }
L_003058c0:;
    r0 = _cfg_rd32((sp + 0x24u));
    r0 = _cfg_rd32((r0 + 0x14u));
    r1 = _cfg_rd32(r0);
    r6 = _cfg_rd32((r1 + 0x38u));
    r1 = _cfg_rd32((r0 + 0x58u));
    r1 = (r1) | (0x20u);
    _cfg_wr32((r0 + 0x58u), r1);
    r0 = _cfg_rd32(r10);
    r2 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r12 = _cfg_rev32(r0);
    r1 = _cfg_rev32(r0);
    r0 = (r2 >> 16u);
    r3 = (r3 >> 24u);
    _cfg_wr8(r6, r3);
    r2 = (r12 >> 8u);
    _cfg_wr8((r6 + 0x1u), r0);
    _cfg_wr8((r6 + 0x2u), r2);
    _cfg_wr8((r6 + 0x3u), r1);
    r1 = _cfg_rd32((r10 + 0x4u));
    r0 = 0x3u;
    r12 = _cfg_rev32(r1);
    r2 = _cfg_rev32(r1);
    lr = _cfg_rev32(r1);
    r12 = (r12 >> 24u);
    r3 = _cfg_rev32(r1);
    r2 = (r2 >> 16u);
    _cfg_wr8((r6 + 0x4u), r12);
    r1 = (lr >> 8u);
    _cfg_wr8((r6 + 0x5u), r2);
    _cfg_wr8((r6 + 0x6u), r1);
    r1 = (r6) + (0x4u);
    _cfg_wr8((r6 + 0x7u), r3);
L_00305944:;
    r3 = _cfg_rd32((r6 + 0x4u));
    r2 = r1;
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r2 + 0x4u), r3);
    r2 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = (r1 + 0x8u);
    if (!Z) { goto L_00305944; }
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    r4 = 0x1u;
    r5 = (r6) + (0x20u);
    if (!C || Z) { goto L_00305990; }
L_00305970:;
    r2 = 0x20u;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r8, r4, N, Z, C, V);
    r5 = (r5) + (0x20u);
    if (C && !Z) { goto L_00305970; }
L_00305990:;
    sp = (sp) + (0x4u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x002d6cd8, 1516)
extern "C" u32 __h18_lift_002d6cd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d6cd8");
extern "C" u32 __h18_lift_002d6cd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x100u));
    r5 = 0x0u;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002d6d24; case 1u: goto L_002d6d4c; case 2u: goto L_002d6e80; case 3u: goto L_002d6fec; case 4u: goto L_002d72a8; case 5u: goto L_002d705c; case 6u: goto L_002d705c; case 7u: goto L_002d7030; case 8u: goto L_002d718c; case 9u: goto L_002d7220; case 10u: goto L_002d7030; default: break; } }
    goto L_002d72bc;
L_002d6d24:;
    r0 = _cfg_rd32((r4 + 0x104u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002d72bc; }
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0xd8u));
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x104u));
    /* nop/hint */
    goto L_002d7028;
L_002d6d4c:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d6da0; }
    r0 = __h18_call_00291140(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x15cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002d72bc; }
    r0 = __h18_call_00291154(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d72bc; }
    r0 = __h18_call_00291140(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x15cu), r0);
    if (Z) { goto L_002d6e6c; }
    r0 = __h18_call_0026f460(r0, r1, r2, r3);
    r1 = 0x15u;
L_002d6d98:;
    r0 = __h18_call_0026f3f8(r0, r1, r2, r3);
    goto L_002d72bc;
L_002d6da0:;
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_002d6db8; }
    _cfg_wr8((r4 + 0x123u), r0);
L_002d6db8:;
    /* nop/hint */
    r0 = __h18_call_00259a38(r0, r1, r2, r3);
    r12 = _cfg_rd32((r4 + 0x8u));
    r3 = r0;
    r2 = _cfg_rd8((r4 + 0x123u));
    r0 = r12;
    r1 = _cfg_rd16s((r12 + 0x34u));
    r0 = __h18_call_002bd4a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d6df4; }
    r0 = (r0) + (0x38u);
    r1 = 0x14u;
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
L_002d6df4:;
    r0 = _cfg_rd32((r4 + 0x11cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d6e14; }
    r4 = (r4) + (0x100u);
    r0 = (~(0x0u));
    r1 = 0x1u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    goto L_002d72bc;
L_002d6e14:;
    lr = 0x120u;
    r0 = 0x0u;
    _cfg_wr16((lr + r4), r0);
    r1 = 0x7u;
    _cfg_wr32((r4 + 0x48u), r0);
    r2 = (~(0x0u));
    _cfg_wr32((r4 + 0x104u), r1);
    r3 = 0x2u;
    _cfg_wr32((r4 + 0x100u), r2);
    r12 = 0x5u;
    _cfg_wr32((r4 + 0x114u), r3);
    _cfg_wr32((r4 + 0x110u), r12);
    _cfg_wr8((r4 + 0x4cu), r0);
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr8((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x70u), r0);
    _cfg_wr8((r4 + 0x74u), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr8((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr8((r4 + 0x38u), r0);
    goto L_002d7200;
L_002d6e6c:;
    /* nop/hint */
    r0 = __h18_call_0026f460(r0, r1, r2, r3);
    r1 = 0x14u;
    /* nop/hint */
    goto L_002d6d98;
L_002d6e80:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d72bc; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d6eb0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002d72bc; }
    goto L_002d6f4c;
L_002d6eb0:;
    r2 = (r4) + (0x110u);
    r1 = 0x3u;
    r0 = 0x5u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr8((r4 + 0x4cu), r0);
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr8((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x70u), r0);
    _cfg_wr8((r4 + 0x74u), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr8((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr8((r4 + 0x38u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x0u;
    r0 = __h18_call_0026fa70(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x10u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea14(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0024abd0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x100u), r0);
    r5 = 0x2u;
    _cfg_wr32((r4 + 0x104u), r0);
    goto L_002d72bc;
L_002d6f4c:;
    r5 = (r4) + (0x100u);
    r6 = 0x0u;
    _cfg_wr16((r5 + 0x20u), r6);
    r0 = __h18_call_00259a38(r0, r1, r2, r3);
    r12 = _cfg_rd32((r4 + 0x8u));
    r3 = r0;
    r1 = _cfg_rd16s((r5 + 0x20u));
    r0 = r12;
    r2 = _cfg_rd8((r12 + 0x37u));
    r0 = __h18_call_002bd4a4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d6f90; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x14u;
    r0 = (r0) + (0x38u);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
L_002d6f90:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r4 + 0xacu));
    r0 = __h18_call_0026f474(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x114u), r0);
    r1 = 0x5u;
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
    r0 = 0xc8u;
    _cfg_wr8((r4 + 0x38u), r6);
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002d7290;
L_002d6fec:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d72bc; }
    r0 = 0x1u;
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x110u), r0);
    r0 = __h18_call_0024abd0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0031124c(r0, r1, r2, r3);
    r0 = (~(0x0u));
    r5 = 0x2u;
L_002d7028:;
    _cfg_wr32((r4 + 0x100u), r0);
    goto L_002d72bc;
L_002d7030:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d72bc; }
L_002d7044:;
    r0 = (~(0x0u));
    r1 = 0x8u;
    _cfg_wr32((r4 + 0x100u), r0);
    _cfg_wr32((r4 + 0x110u), r1);
    _cfg_wr32((r4 + 0x104u), r0);
    goto L_002d7200;
L_002d705c:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d72bc; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d708c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002d72bc; }
    goto L_002d7150;
L_002d708c:;
    /* nop/hint */
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00259a38(r0, r1, r2, r3);
    r12 = _cfg_rd32((r4 + 0x8u));
    r5 = (r4) + (0x100u);
    r3 = r0;
    r1 = _cfg_rd16s((r5 + 0x20u));
    r2 = _cfg_rd8((r12 + 0x37u));
    r0 = r12;
    r0 = __h18_call_002bd4a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r4 + 0xacu));
    r0 = __h18_call_0026f474(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_0026f174(r0, r1, r2, r3);
    r0 = 0x7u;
    _cfg_wr32((r4 + 0x104u), r0);
    r3 = (~(0x0u));
    r0 = (r4) + (0x110u);
    r2 = 0x2u;
    r1 = 0x5u;
    _cfg_wr32((r4 + 0x100u), r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = 0x1u;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_0026fa70(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr8((r4 + 0x4cu), r0);
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr8((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x70u), r0);
    _cfg_wr8((r4 + 0x74u), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr8((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr8((r4 + 0x38u), r0);
    r0 = 0xc8u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x20u));
    r1 = 0x0u;
    r0 = __h18_call_002954cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002d7200;
L_002d7150:;
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x100u), r0);
    _cfg_wr32((r4 + 0x104u), r0);
    r0 = 0x1u;
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0024abd0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0031124c(r0, r1, r2, r3);
    r0 = 0x3u;
    r5 = 0x2u;
    _cfg_wr32((r4 + 0x110u), r0);
    goto L_002d72bc;
L_002d718c:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = 0x120u;
    r0 = _cfg_rd16((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d7208; }
    r0 = _cfg_rd8((r4 + 0x123u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x64u; }
    if (!Z) { r1 = 0x0u; }
    r0 = 0x10u;
    _cfg_wr32((r4 + 0x148u), r1);
    if (Z) { r5 = 0x11u; }
    if (!Z) { r5 = 0x10u; }
    _cfg_wr32((r4 + 0x138u), r0);
L_002d71c8:;
    /* nop/hint */
    r0 = __h18_call_0026f460(r0, r1, r2, r3);
    r1 = r5;
    /* nop/hint */
    r0 = __h18_call_0026f3f8(r0, r1, r2, r3);
    r3 = 0x1u;
    r0 = (~(0x0u));
    _cfg_wr8((r4 + 0x12au), r3);
    _cfg_wr32((r4 + 0x100u), r0);
    _cfg_wr32((r4 + 0x104u), r0);
    r4 = (r4 + 0x104u);
    r4 = (r4) + (0xcu);
    r2 = 0x2u;
    r1 = 0x6u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_002d7200:;
    r5 = 0x2u;
    goto L_002d72bc;
L_002d7208:;
    r0 = 0x4u;
    r1 = 0xc8u;
    _cfg_wr32((r4 + 0x138u), r0);
    r5 = 0x12u;
    _cfg_wr32((r4 + 0x148u), r1);
    goto L_002d71c8;
L_002d7220:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d72bc; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d7250; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002d72bc; }
    goto L_002d7290;
L_002d7250:;
    r0 = 0x0u;
    r3 = (r4) + (0x110u);
    _cfg_wr8((r4 + 0x141u), r0);
    r2 = 0x8u;
    r1 = 0x7u;
    _cfg_wr32((r4 + 0x98u), r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr8((r4 + 0x9cu), r0);
    r0 = 0xbdu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002954b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002d7200;
L_002d7290:;
    r4 = (r4) + (0x100u);
    r0 = (~(0x0u));
    r1 = 0x7u;
    r5 = 0x2u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    goto L_002d72bc;
L_002d72a8:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d7044; }
L_002d72bc:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00151470, 1580)
extern "C" u32 __h18_lift_00151470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00151470");
extern "C" u32 __h18_lift_00151470(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r4 = 0x3u;
    r9 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    r0 = _cfg_rd32((r0 + 0x2cu));
    r7 = _cfg_rd32((r0 + 0x228u));
    r0 = (r1) & ~(0xffu);
    r8 = (r0) | (r9);
    r0 = __h18_call_002c31bc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r0);
    r2 = 0x4u;
    r1 = 0x44u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = 0x1u;
    if (Z) { r4 = r9; }
    if (Z) { goto L_0015184c; }
    r1 = 0x2u;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x420c4cu;
    r5 = r0;
    r8 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r8)));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r9);
    }
    r6 = 0x0u;
    _cfg_wr32((r0 + 0x10u), r9);
    r0 = (r0 + 0x10u);
    _cfg_wr32((r0 + 0x4u), r9);
    _cfg_wr32((r0 + 0x8u), r9);
    r1 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0xcu), r1);
    r0 = 0x420fd4u;
    _cfg_wr32(r5, r0);
    _cfg_wr32((r5 + 0x20u), r9);
    _cfg_wr32((r5 + 0x24u), r9);
    _cfg_wr32((r5 + 0x28u), r9);
    r1 = _cfg_rd32((r5 + 0x2cu));
    r0 = 0x4212a4u;
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r5 + 0x2cu), r1);
    _cfg_wr32((r5 + 0x30u), r9);
    _cfg_wr32((r5 + 0x34u), r9);
    _cfg_wr32((r5 + 0x38u), r9);
    r1 = _cfg_rd32((r5 + 0x3cu));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r5 + 0x3cu), r1);
    _cfg_wr8((r5 + 0x40u), r9);
    _cfg_wr8((r5 + 0x41u), r9);
    _cfg_wr8((r5 + 0x42u), r2);
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = (r4 << 2u);
    r9 = r1;
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = (r6) | (0x80000000u); }
    r1 = (r6) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0015161c; }
    r12 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (r5) + (0x10u);
    r2 = sp;
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r4);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr32(sp, r12);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_001515ec; }
    r2 = (sp) + (0x8u);
    r0 = _cfg_rd32((r1 + 0x4u));
    s[3] = _cfg_rd32((sp + 0x4u));
    s[2] = r12;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(r1);
    _cfg_wr32(sp, r0);
    r0 = (r1) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
L_001515ec:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0015161c; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0015161c:;
    r0 = (r6) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00151848; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = 0x4u;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015172c; }
L_00151644:;
    r3 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (r5) + (0x20u);
    r2 = sp;
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r4);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_001516ac; }
    s[4] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((sp + 0x4u));
    s[2] = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((sp + 0x4u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x8u));
    s[3] = r0;
    _cfg_wr32((sp + 0x8u), s[4]);
    s[4] = _cfg_rd32((r1 + 0xcu));
    s[0] = r3;
    _cfg_wr32((sp + 0xcu), s[4]);
    s[4] = _cfg_rd32(r1);
    _cfg_wr32(sp, s[4]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_001516ac:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001516dc; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001516dc:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    s[17] = 0x3f800000u;
    s[16] = 0x0u;
    r0 = 0x0u;
    if (!Z && (N == V)) { r2 = (r5) + (0x20u); }
    if (Z || (N != V)) { goto L_0015173c; }
L_001516f4:;
    s[0] = s[17];
L_001516f8:;
    r1 = _cfg_rd32((r2 + 0x8u));
    r0 = (r0) + (0x1u);
    r3 = (r1) + (0x4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r2 + 0x8u), r3);
    if (!Z) { _cfg_wr32(r1, s[0]); }
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (N == V) { goto L_0015173c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = s[16]; }
    r2 = (r5) + (0x20u);
    if (!Z) { goto L_001516f8; }
    goto L_001516f4;
L_0015172c:;
    r6 = (r6) | (0x80000000u);
    r1 = (r6) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (!N) { goto L_00151644; }
    goto L_00151848;
L_0015173c:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = 0x4u;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = (r6) | (0x80000000u); }
    r1 = (r6) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00151848; }
    r3 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (r5) + (0x30u);
    r2 = sp;
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r4);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_001517cc; }
    r0 = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((sp + 0x4u));
    s[2] = _cfg_rd32((sp + 0x8u));
    s[3] = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    s[0] = r3;
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(r1);
    _cfg_wr32(sp, r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_001517cc:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001517fc; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001517fc:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z && (N == V)) { r2 = (r5) + (0x30u); }
    if (Z || (N != V)) { goto L_00151844; }
L_0015180c:;
    s[0] = s[17];
L_00151810:;
    r0 = _cfg_rd32((r2 + 0x8u));
    r1 = (r1) + (0x1u);
    r3 = (r0) + (0x4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r2 + 0x8u), r3);
    if (!Z) { _cfg_wr32(r0, s[0]); }
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (N == V) { goto L_00151844; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = s[16]; }
    r2 = (r5) + (0x30u);
    if (!Z) { goto L_00151810; }
    goto L_0015180c;
L_00151844:;
    _cfg_wr8((r5 + 0x40u), r8);
L_00151848:;
    r4 = r5;
L_0015184c:;
    r1 = r7;
    r2 = _cfg_rd32(r4);
    r0 = r4;
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    { u32 _a = (r4 + 0x18u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r8 = 0x0u;
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00151944; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0 << 1u); }
    if (Z) { r5 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_00151944; }
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015195c; }
    r0 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_0015195c; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r5 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) + (0x14u);
    r7 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (Z) { goto L_0015190c; }
L_001518e0:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_001518e0; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r0, 2u);
L_0015190c:;
    r1 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00151928; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00151928:;
    r0 = (r6) + ((r7 << 2u));
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x14u), r6);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0x1cu), r0);
L_00151944:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r8); }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x18u), r0);
L_0015195c:;
    r2 = _cfg_rd32((r4 + 0x14u));
    { u32 _a = (r4 + 0x18u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r8 = 0x0u;
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00151a40; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0 << 1u); }
    if (Z) { r5 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_00151a40; }
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00151a58; }
    r0 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_00151a58; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r5 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) + (0x14u);
    r7 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (Z) { goto L_00151a08; }
L_001519dc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_001519dc; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r0, 2u);
L_00151a08:;
    r1 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00151a24; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00151a24:;
    r0 = (r6) + ((r7 << 2u));
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x14u), r6);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0x1cu), r0);
L_00151a40:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r8); }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x18u), r0);
L_00151a58:;
    sp = (sp) + (0x14u);
    r0 = r4;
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
};

// DECOMP_FUNC(0x0033e394, 1636)
extern "C" u32 __h18_lift_0033e394(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("ui_func_0033e394");
extern "C" u32 __h18_lift_0033e394(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[384];
    _cfg_zero_sp(sp_buf, 384u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 352));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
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
    r7 = r0;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0xdcu);
    r4 = (sp) + (0x120u);
    r12 = _cfg_rd32((r7 + 0x10u));
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033e9ec; }
    r4 = _cfg_rd32((r3 + 0x4u));
    r12 = _cfg_rd32(r3);
    r3 = _cfg_rd32((r3 + 0x8u));
    s[2] = r4;
    _cfg_wr32((sp + 0x94u), r4);
    _cfg_wr32((sp + 0x98u), r3);
    r3 = 0x433d98u;
    _cfg_wr32((sp + 0x90u), r12);
    r12 = 0x2u;
    r12 = (r12) + ((r1 << 2u));
    s[3] = _cfg_rd32(r3);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x94u), s[2]);
    r3 = _cfg_rd32((r7 + 0x24u));
    r1 = (r3) + ((r1 << 2u));
    r12 = _cfg_rd16((r3 + r12));
    r1 = _cfg_rd16(r1);
    r4 = (r1) - (0x1u);
    r4 = (r4) + (r12);
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z || (N != V)) { r12 = _cfg_rd32((r7 + 0x30u)); }
    r3 = r1;
    if (!Z && (N == V)) { goto L_0033e448; }
L_0033e414:;
    r8 = (r1) + ((r1 << 1u));
    r8 = _cfg_rd32((r12 + (r8 << 2u)));
    (void)_cfg_sub_f(r8, r2, N, Z, C, V);
    if (N != V) { goto L_0033e43c; }
    r4 = (r1) + ((r1 << 1u));
    r12 = _cfg_rd32((r12 + (r4 << 2u)));
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, r1, N, Z, C, V); }
    if (!Z) { r1 = (r1) - (0x1u); }
    goto L_0033e448;
L_0033e43c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (N == V) { goto L_0033e414; }
L_0033e448:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r3 = 0x4u;
    r12 = 0x6u;
    r4 = 0x8u;
    if (Z) { goto L_0033e474; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0033e4a4; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_0033e4f4; }
    goto L_0033e4d4;
L_0033e474:;
    r1 = (r1) + ((r1 << 1u));
    r2 = _cfg_rd32((r7 + 0x30u));
    r5 = (r3) + ((r1 << 2u));
    r3 = (r12) + ((r1 << 2u));
    r1 = (r4) + ((r1 << 2u));
    r6 = _cfg_rd16((r2 + r5));
    r3 = _cfg_rd16((r2 + r3));
    r1 = _cfg_rd16((r2 + r1));
    r2 = (r6) - (0x1u);
    r1 = (r1) + (r3);
    r9 = (r1) + (r2);
    goto L_0033e4f4;
L_0033e4a4:;
    r1 = (r1) + ((r1 << 1u));
    r2 = _cfg_rd32((r7 + 0x30u));
    r5 = (r12) + ((r1 << 2u));
    r3 = (r3) + ((r1 << 2u));
    r12 = (r4) + ((r1 << 2u));
    r4 = _cfg_rd16((r2 + r5));
    r1 = _cfg_rd16((r2 + r3));
    r2 = _cfg_rd16((r2 + r12));
    r6 = (r4) + (r1);
    r1 = (r6) - (0x1u);
    r9 = (r2) + (r1);
    goto L_0033e4f4;
L_0033e4d4:;
    r2 = _cfg_rd32((r7 + 0x30u));
    r1 = (r1) + ((r1 << 1u));
    r3 = (r3) + ((r1 << 2u));
    r1 = (r12) + ((r1 << 2u));
    r6 = _cfg_rd16((r2 + r3));
    r1 = _cfg_rd16((r2 + r1));
    r2 = (r6) - (0x1u);
    r9 = (r1) + (r2);
L_0033e4f4:;
    r1 = (r0) & (0xff0000u);
    r2 = (r0) & (0xff00u);
    r3 = (r0 >> 24u);
    s[5] = r3;
    r1 = (r1 >> 16u);
    r2 = (r2 >> 8u);
    r0 = (r0) & (0xffu);
    s[6] = r1;
    s[4] = r2;
    s[3] = r0;
    s[7] = _cfg_u32(static_cast<float>(s[5]));
    s[2] = 0x3b808081u;
    _cfg_wr32((sp + 0x9cu), s[0]);
    s[5] = _cfg_u32(static_cast<float>(s[6]));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    _cfg_wr32((sp + 0xa0u), s[0]);
    _cfg_wr32((sp + 0xa4u), s[0]);
    s[0] = 0x0u;
    r0 = 0x47800000u;
    s[20] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    r3 = 0x0u;
    s[21] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[22] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[23] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    r5 = 0x0u;
    r10 = r3;
    /* vmrs apsr_nzcv, fpscr */
    s[16] = s[0];
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { r4 = 0x1u; }
    if (C) { r4 = 0x0u; }
    s[3] = 0x47800000u;
    s[2] = s[16];
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0033e59c; }
L_0033e58c:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0033e58c; }
L_0033e59c:;
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0033e5b8; }
L_0033e5a8:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0033e5a8; }
L_0033e5b8:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r0) & 0xFFFFu);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = ((r0) & 0xFFFFu);
    r2 = s[3];
    s[3] = r1;
    r1 = (r1) & (0xffu);
    r2 = ((r2) & 0xFFFFu);
    r12 = (r2) & (0xffu);
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r0;
    r0 = (r0) & (0xffu);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    r2 = 0x407fc0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    r1 = (r2) + ((r1 << 4u));
    r0 = (r2) + ((r0 << 4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_rd32(r1);
    s[6] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    r2 = (r2) + ((r12 << 4u));
    r1 = (r1) + (0x8u);
    s[7] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_rd32(r2);
    s[10] = _cfg_rd32((r2 + 0x4u));
    r2 = (r2) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r0);
    r0 = (r0) + (0x8u);
    { u32 _b = r1;
    s[8] = _cfg_rd32(_b + 0u);
    s[9] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    r0 = 0x3f800000u;
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[8])));
    { u32 _b = r2;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[9])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    s[2] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[10]));
    s[9] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[10]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[7]));
    s[11] = _cfg_u32((-_cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    _cfg_wr32((sp + 0x40u), s[10]);
    s[8] = s[1];
    _cfg_wr32((sp + 0x50u), s[5]);
    _cfg_wr32((sp + 0x64u), s[4]);
    _cfg_wr32((sp + 0x68u), s[6]);
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[1] = s[0];
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[9]) * _cfg_f32(s[3])));
    s[9] = _cfg_u32((-_cfg_f32(s[9])) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    _cfg_wr32((sp + 0x44u), s[1]);
    _cfg_wr32((sp + 0x58u), s[9]);
    _cfg_wr32((sp + 0x48u), s[8]);
    _cfg_wr32((sp + 0x54u), s[2]);
    _cfg_wr32((sp + 0x60u), s[11]);
    _cfg_wr32((sp + 0x4cu), r10);
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = 0x476638u;
    _cfg_wr32((sp + 0x5cu), r10);
    _cfg_wr32((sp + 0x6cu), r10);
    _cfg_wr32((sp + 0x70u), r10);
    _cfg_wr32((sp + 0x74u), r10);
    _cfg_wr32((sp + 0x78u), r10);
    r0 = _cfg_rd32(r0);
    s[18] = 0x3f800000u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0033e770; }
    r0 = 0x476638u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033e770; }
    r0 = 0x4efd9cu;
    _cfg_wr32(r0, s[18]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0xcu), s[16]);
    _cfg_wr32((r0 + 0x10u), s[16]);
    _cfg_wr32((r0 + 0x14u), s[18]);
    _cfg_wr32((r0 + 0x18u), s[16]);
    _cfg_wr32((r0 + 0x1cu), s[16]);
    _cfg_wr32((r0 + 0x20u), s[16]);
    _cfg_wr32((r0 + 0x24u), s[16]);
    _cfg_wr32((r0 + 0x28u), s[18]);
    _cfg_wr32((r0 + 0x2cu), s[16]);
    _cfg_wr32((r0 + 0x30u), s[16]);
    _cfg_wr32((r0 + 0x34u), s[16]);
    _cfg_wr32((r0 + 0x38u), s[16]);
    _cfg_wr32((r0 + 0x3cu), s[18]);
    r0 = 0x476638u;
    r0 = r0;
L_0033e770:;
    r1 = 0x4efd9cu;
    r0 = sp;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r1 = sp;
    r2 = (sp) + (0x90u);
    r0 = r1;
    r0 = __h18_call_002a37a4(r0, r1, r2, r3);
    r1 = sp;
    r2 = (sp) + (0x9cu);
    r0 = r1;
    r0 = __h18_call_0023e55c(r0, r1, r2, r3);
    r1 = sp;
    r2 = (sp) + (0x40u);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x14u));
    r4 = 0x44ea00u;
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r1 = (r6) + ((r6 << 1u));
    r1 = (r1) + ((r6 << 3u));
    r11 = 0x54u;
    r5 = (r11) + ((r1 << 3u));
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r7 + 0x2cu));
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r0 = _cfg_rd32((r0 + r5));
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0033e810; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_0033e810:;
    r0 = _cfg_rd32((r7 + 0x2cu));
    (void)_cfg_sub_f(r6, r9, N, Z, C, V);
    if (Z || (N != V)) { r10 = (sp) + (0xa8u); }
    r8 = _cfg_rd32((r0 + r5));
    if (!Z && (N == V)) { goto L_0033e9ec; }
L_0033e824:;
    r1 = (r6) + ((r6 << 1u));
    r0 = _cfg_rd32((r7 + 0x2cu));
    r4 = (r1) + ((r6 << 3u));
    r5 = (r11) + ((r4 << 3u));
    r0 = _cfg_rd32((r0 + r5));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z) { goto L_0033e888; }
    r1 = 0x44ea00u;
    r8 = _cfg_rd32(r1);
    r8 = (r8) + (0x1000u);
    r8 = (r8) + (0x2acu);
    r1 = _cfg_rd32(r8);
    r1 = (r8) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r8 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_0033e880; }
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r8 + 0x18u), r0);
L_0033e880:;
    r0 = _cfg_rd32((r7 + 0x2cu));
    r8 = _cfg_rd32((r0 + r5));
L_0033e888:;
    r0 = _cfg_rd32((r7 + 0x2cu));
    _cfg_wr32((sp + 0x8cu), s[18]);
    r2 = (sp) + (0x80u);
    r0 = (r0) + ((r4 << 3u));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[20]);
    _cfg_wr32(_b + 4u, s[21]);
    _cfg_wr32(_b + 8u, s[22]);
    }
    r1 = (sp) + (0xa8u);
    s[0] = _cfg_rd32((r0 + 0x50u));
    r12 = 0x4u;
    r3 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[23]) * _cfg_f32(s[0]));
    r5 = r0;
    _cfg_wr32((sp + 0x8cu), s[0]);
L_0033e8b8:;
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[16] = _cfg_rd32((sp + 0x34u));
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_rd32(r0);
    s[17] = _cfg_rd32((sp + 0x38u));
    s[6] = _cfg_rd32((sp + 0x3cu));
    s[19] = _cfg_rd32((sp + 0x30u));
    s[3] = _cfg_rd32((sp + 0xcu));
    s[9] = _cfg_rd32(sp);
    s[4] = _cfg_rd32((sp + 0x1cu));
    s[12] = _cfg_rd32((sp + 0x10u));
    s[5] = _cfg_rd32((sp + 0x2cu));
    s[15] = _cfg_rd32((sp + 0x20u));
    goto L_0033e918;
L_0033e918:;
    r4 = (sp) + (0x4u);
    s[16] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[2]));
    { u32 _b = r4;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    }
    r4 = (sp) + (0x14u);
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[19]) * _cfg_f32(s[1])));
    { u32 _b = r4;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    }
    r4 = (sp) + (0x24u);
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    { u32 _b = r4;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[9]) * _cfg_f32(s[1])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[17]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[12]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[15]) * _cfg_f32(s[1])));
    r2 = r1;
    r3 = (r3) + (0x1u);
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[11]) * _cfg_f32(s[0])));
    r1 = (r1) + (0xcu);
    s[1] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[6]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[14]) * _cfg_f32(s[0])));
    r0 = (r0) + (0xcu);
    s[3] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32(r2, s[1]);
    _cfg_wr32((r2 + 0x4u), s[3]);
    _cfg_wr32((r2 + 0x8u), s[0]);
    if (!C) { goto L_0033e8b8; }
    r0 = __h18_call_002b03b0(r0, r1, r2, r3);
    r4 = 0x0u;
L_0033e9ac:;
    r0 = (r4) + ((r4 << 1u));
    r1 = (r5) + ((r4 << 2u));
    r0 = (r10) + ((r0 << 2u));
    s[4] = _cfg_rd32((r1 + 0x40u));
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_rd32((r1 + 0x30u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x80u);
    r0 = __h18_call_00241e74(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0033e9ac; }
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r9, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033e824; }
L_0033e9ec:;
    sp = (sp) + (0xdcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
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
};

// DECOMP_FUNC(0x003b6150, 1652)
extern "C" u32 __h18_lift_003b6150(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003b6150");
extern "C" u32 __h18_lift_003b6150(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x38u);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r2 = (r0) + (0x9000u);
    r1 = (sp) + (0x18u);
    r4 = 0x18u;
    r2 = (r2) + (0xf0u);
    r3 = (r0) + (0x9100u);
    _cfg_wr32((sp + 0x30u), r0);
L_003b617c:;
    { u32 _a = r2; u32 _wb = (r2 + 0x1u); r0 = _cfg_rd8s(_a); r2 = _wb; }
    r12 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003b61cc; }
    r6 = _cfg_rd8s((r3 + 0x8u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003b61a0; }
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { goto L_003b61cc; }
L_003b61a0:;
    r6 = _cfg_rd8s((r3 + 0x9u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003b61b4; }
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { goto L_003b61cc; }
L_003b61b4:;
    r6 = _cfg_rd8s((r3 + 0xau));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003b61c8; }
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { goto L_003b61cc; }
L_003b61c8:;
    r12 = 0x1u;
L_003b61cc:;
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    _cfg_wr8(r1, r12);
    r1 = (r1 + 0x1u);
    if (!Z) { goto L_003b617c; }
    r0 = 0x0u;
    s[16] = 0x3f800000u;
    _cfg_wr32((sp + 0x34u), r0);
L_003b61e4:;
    { u32 _a = (sp + 0x4cu); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    if (Z) { goto L_003b6218; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_003b626c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003b62b0; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_003b62d0; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_003b62ec; }
    goto L_003b6304;
L_003b6218:;
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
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
    if (Z) { goto L_003b6304; }
L_003b6258:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
    goto L_003b6304;
L_003b626c:;
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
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
    if (Z) { goto L_003b6304; }
    goto L_003b6258;
L_003b62b0:;
    r1 = 0x64u;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x44dc38u;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_003b6304;
L_003b62d0:;
    r1 = 0x66u;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x44dc38u;
    r2 = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_003b6304;
L_003b62ec:;
    r1 = 0x5fu;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x44dc38u;
    _cfg_wr32(r0, r1);
L_003b6304:;
    r4 = 0x0u;
L_003b6308:;
    r0 = (sp) + (0x18u);
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b63a8; }
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = (r0) + (r4);
    r10 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r10 + 0xf0u));
    r9 = (r0) + (0x1u);
    r0 = _cfg_asr32(r8, 31u);
    r0 = (r8) + ((r0 >> 30u));
    r0 = _cfg_asr32(r0, 2u);
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r0) + ((r0 << 2u));
    r11 = (r5) + ((r0 << 2u));
    r0 = (r11) + (0xacu);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r6 = (r6) + (r0);
    r0 = (r11) + (0xacu);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = (r7) + (r0);
    r0 = (r5) + ((r9 << 1u));
    r1 = (r5) + (r9);
    r2 = (r0) + (0xd400u);
    r0 = (r1) + (0xd500u);
    r3 = (r1) + (0xd400u);
    r1 = _cfg_rd16s((r2 + 0x9au));
    r0 = _cfg_rd8s((r0 + 0x30u));
    r3 = _cfg_rd8s((r3 + 0xfeu));
    r12 = _cfg_rd16s((r2 + 0x68u));
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32((sp + 0xcu), r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = r8;
    r2 = _cfg_rd8s((r10 + 0xf0u));
    r1 = _cfg_rd32((sp + 0x34u));
    r0 = r5;
    r0 = __h18_call_003b67c4(r0, r1, r2, r3);
    r8 = (r8) + (0x1u);
L_003b63a8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_003b6308; }
    r0 = _cfg_rd32((sp + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b63d8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_003b642c; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_003b6440; }
    goto L_003b6498;
L_003b63d8:;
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
    if (Z) { goto L_003b6498; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
    goto L_003b6498;
L_003b642c:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b6498;
L_003b6440:;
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
    if (Z) { goto L_003b6490; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_003b6490:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_003b6498:;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    _cfg_wr32((sp + 0x34u), r0);
    if (Z || (N != V)) { goto L_003b61e4; }
    r7 = _cfg_rd32((sp + 0x50u));
    r8 = _cfg_rd32((sp + 0x4cu));
    r6 = 0x0u;
    s[18] = 0x0u;
    s[17] = 0x3e000000u;
    r4 = r6;
L_003b64c4:;
    r0 = (sp) + (0x18u);
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b67a8; }
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r9 = (r0) + (0x1u);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_asr32(r6, 31u);
    r0 = (r6) + ((r0 >> 30u));
    r0 = _cfg_asr32(r0, 2u);
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r0) + ((r0 << 2u));
    r10 = (r5) + ((r0 << 2u));
    r0 = (r10) + (0xacu);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r8 = (r8) + (r0);
    r0 = (r10) + (0xacu);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = 0xd4feu;
    r7 = (r7) + (r0);
    r0 = (r5) + (r9);
    r1 = _cfg_rd8((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b6748; }
    r1 = (r6) + (0x68u);
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x44ea00u;
    r11 = r0;
    r0 = 0x3u;
    r10 = _cfg_rd32(r1);
    r10 = (r10) + (0x1000u);
    r10 = (r10) + (0x30cu);
    r1 = _cfg_rd32(r10);
    r1 = (r10) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r10 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003b65a4; }
    goto L_003b6594;
L_003b6594:;
    r1 = _cfg_rd32((r10 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r10 + 0x18u), r0);
L_003b65a4:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r11 + 0xcu));
    r1 = _cfg_rd16s((r11 + 0xau));
    r12 = _cfg_rd16s((r11 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r1 = (r1) + (r7);
    r0 = (r12) + (r8);
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r10 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r10 = (r10) + (0x1000u);
    r10 = (r10) + (0x2acu);
    r1 = _cfg_rd32(r10);
    r2 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r10 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_003b661c; }
    r1 = _cfg_rd32((r10 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r10 + 0x18u), r0);
L_003b661c:;
    r0 = ((r9 << 3u)) - (r9);
    s[0] = s[18];
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x3d8u);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r10 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r10 = (r10) + (0x1000u);
    r10 = (r10) + (0x2acu);
    r1 = _cfg_rd32(r10);
    r2 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r10 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_003b6688; }
    r1 = _cfg_rd32((r10 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r10 + 0x18u), r0);
L_003b6688:;
    r0 = 0x44ea00u;
    r10 = _cfg_rd32(r0);
    r0 = 0x0u;
    r10 = (r10) + (0x1000u);
    r10 = (r10) + (0x30cu);
    r1 = _cfg_rd32(r10);
    r1 = (r10) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r10 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003b66cc; }
    r1 = _cfg_rd32((r10 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r10 + 0x18u), r0);
L_003b66cc:;
    r0 = (r5) + ((r9 << 1u));
    r0 = (r0) + (0xd400u);
    r1 = 0xcu;
    r0 = _cfg_rd16s((r0 + 0xccu));
    r2 = (0x0u) - (r0);
    r9 = (r1) + ((r2 << 1u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { r9 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N == V) { goto L_003b6704; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_003b6704:;
    r2 = _cfg_rd16s((r11 + 0xau));
    r0 = (r7) + (r9);
    r1 = 0xceu;
    r0 = (r0) + (r2);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r11 + 0x8u));
    r2 = 0x63u;
    r1 = 0x28u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b67a4;
L_003b6748:;
    r1 = (r5) + ((r9 << 1u));
    r1 = (r1) + (0xd400u);
    r1 = _cfg_rd16s((r1 + 0x9au));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003b6770; }
    r0 = (r0) + (0xd500u);
    r1 = _cfg_rd8((r11 + 0x48u));
    r0 = _cfg_rd8s((r0 + 0x30u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_003b67a4; }
L_003b6770:;
    r1 = (r6) + (0x68u);
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = 0xceu;
    r1 = (r1) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = 0x63u;
    r1 = 0x28u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_003b67a4:;
    r6 = (r6) + (0x1u);
L_003b67a8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_003b64c4; }
    sp = (sp) + (0x38u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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

// DECOMP_FUNC(0x00340ec8, 1712)
extern "C" u32 __h18_lift_00340ec8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00340ec8");
extern "C" u32 __h18_lift_00340ec8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x68u);
    r0 = (sp) + (0x60u);
    s[18] = 0x0u;
    s[19] = 0x3f800000u;
    _cfg_wr32((sp + 0x58u), s[18]);
    _cfg_wr32((sp + 0x5cu), s[18]);
    r1 = (sp) + (0x58u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_002f5240(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    s[4] = 0x40000000u;
    r1 = 0x447fc000u;
    s[7] = 0x80000000u;
    r0 = _cfg_rd32((r0 + 0xcu));
    r7 = 0x44ea00u;
    r3 = 0x0u;
    r2 = r3;
    s[0] = _cfg_rd32((r0 + 0x18u));
    s[1] = _cfg_rd32((r0 + 0x14u));
    _cfg_wr32((sp + 0xcu), s[18]);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[17] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x10u), s[18]);
    _cfg_wr32((sp + 0x18u), s[18]);
    _cfg_wr32((sp + 0x20u), s[18]);
    _cfg_wr32((sp + 0x28u), s[18]);
    _cfg_wr32((sp + 0x2cu), s[18]);
    _cfg_wr32((sp + 0x38u), s[18]);
    s[5] = _cfg_u32((-_cfg_f32(s[2])));
    r0 = s[16];
    s[3] = _cfg_u32(_cfg_f32(s[19]) / _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x3cu), s[18]);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r1 = 0x447e0000u;
    r0 = s[17];
    if (!Z && (N == V)) { s[16] = 0x447fc000u; }
    s[1] = _cfg_u32(-(_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[0] = 0xbf800000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r0 = (sp) + (0x40u);
    if (!Z && (N == V)) { s[17] = 0x447e0000u; }
    r1 = (sp) + (0x8u);
    s[6] = _cfg_u32(_cfg_f32(s[19]) / _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(-(_cfg_f32(s[2]) * _cfg_f32(s[6])));
    _cfg_wr32((sp + 0x8u), s[5]);
    _cfg_wr32((sp + 0x14u), s[1]);
    _cfg_wr32((sp + 0x1cu), s[4]);
    _cfg_wr32((sp + 0x24u), s[2]);
    _cfg_wr32((sp + 0x30u), s[0]);
    _cfg_wr32((sp + 0x34u), s[7]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    }
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0034355c(r0, r1, r2, r3);
    r5 = _cfg_rd32(r7);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r6 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00341014; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r6);
L_00341014:;
    s[0] = s[18];
    r5 = _cfg_rd32(r7);
    r0 = 0x6u;
    r0 = __h18_call_00286834(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x26cu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00341064; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r6);
L_00341064:;
    r0 = _cfg_rd32((r4 + 0x4u));
    s[0] = 0xbc23d70au;
    s[1] = 0x3f000000u;
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((sp + 0x4cu), s[18]);
    _cfg_wr32((sp + 0x50u), s[0]);
    r1 = _cfg_rd16s((r0 + 0x20u));
    r1 = (0x0u) - (r1);
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x48u), s[2]);
    r1 = _cfg_rd16s((r0 + 0x22u));
    r1 = (0x0u) - (r1);
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x4cu), s[3]);
    r3 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd16((r0 + 0x24u));
    r2 = _cfg_rd16((r0 + 0x26u));
    r12 = _cfg_rd8((r4 + 0x1cu));
    r0 = _cfg_rd32((r3 + 0xcu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    r3 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r0 = (r3) - (r1);
    r1 = (r5) - (r2);
    s[0] = r0;
    s[4] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    if (Z) { goto L_00341110; }
    r0 = _cfg_rd16s((r4 + 0x18u));
    r1 = _cfg_rd16s((r4 + 0x1au));
    s[4] = r0;
    s[5] = r1;
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
L_00341110:;
    r1 = 0x0u;
    s[4] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x48u), s[1]);
    _cfg_wr32((sp + 0x4cu), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_003decdc(r0, r1, r2, r3);
    r8 = r0;
    r5 = _cfg_rd32(r7);
    r1 = 0x1u;
    r0 = 0x5u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00341190; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r6);
L_00341190:;
    r3 = 0x1u;
    r5 = _cfg_rd32(r7);
    r2 = r3;
    r1 = r3;
    r0 = r3;
    r0 = __h18_call_0023d5ac(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x28cu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_003411e8; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r6);
L_003411e8:;
    r5 = _cfg_rd32(r7);
    r3 = 0x1u;
    r2 = r3;
    r1 = 0x3u;
    r0 = 0x6u;
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x4u), r6);
    r0 = __h18_call_003105b4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00341248; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r6);
L_00341248:;
    r0 = 0x1u;
    s[0] = s[19];
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r3 = (~(0x0u));
    r2 = (sp) + (0x48u);
    r1 = r8;
    r0 = __h18_call_0023e180(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
    goto L_003412a8;
L_003412a8:;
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
    if (Z) { goto L_003412e0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_003412e0:;
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x28cu);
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
    if (Z) { goto L_00341324; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00341324:;
    r2 = 0x0u;
    r4 = _cfg_rd32(r7);
    r3 = 0x1u;
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_0023d5ac(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x28cu);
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
    if (Z) { goto L_0034137c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0034137c:;
    r4 = _cfg_rd32(r7);
    r0 = 0x3u;
    r1 = r0;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x1u;
    r2 = 0x0u;
    r0 = 0x6u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_003105b4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_003413e0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_003413e0:;
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[0] = s[18];
    s[4] = s[19];
    s[3] = s[17];
    s[2] = s[16];
    s[1] = s[0];
    r0 = __h18_call_001c07ec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x28cu);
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
    if (Z) { goto L_00341448; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00341448:;
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_0034148c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0034148c:;
    r0 = _cfg_rd32(r7);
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
    if (Z) { goto L_003414d0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_003414d0:;
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_00341514; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00341514:;
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_00341558; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00341558:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    sp = (sp) + (0x68u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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

// DECOMP_FUNC(0x0038d7b0, 1712)
extern "C" u32 __h18_lift_0038d7b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0038d7b0");
extern "C" u32 __h18_lift_0038d7b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[7296];
    _cfg_zero_sp(sp_buf, 7296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 7296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    sp = (sp) - (0x1c00u);
    r0 = 0x432fc8u;
    r10 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r10 + 0x68cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038d9c4; }
    r0 = _cfg_rd32((r10 + 0x688u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x394430u; }
    if (!Z) { r0 = __h18_call_002b4d64(r0, r1, r2, r3); }
    r1 = 0x139u;
    r4 = _cfg_rd32((r10 + 0x68cu));
    r0 = 0x8u;
    r1 = (r4) * (r1);
    r0 = (r0) + ((r1 << 3u));
    r1 = r5;
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038d81c; }
    r2 = 0x9c8u;
    r0 = (r0) + (0x8u);
    r1 = (r0) - (0x8u);
    r3 = r4;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    }
    r1 = 0x39437cu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c5f59u)(r0, r1, r2, r3);
L_0038d81c:;
    _cfg_wr32((r10 + 0x688u), r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x15cu), r0);
    r0 = _cfg_rd32((r10 + 0x68cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x158u), r0);
    if (!C || Z) { goto L_0038de30; }
    r0 = (r10) + (0x400u);
    r0 = (r0) + (0xa8u);
    _cfg_wr32((sp + 0x1e4u), r0);
L_0038d848:;
    r4 = (sp) + (0x1f4u);
    r1 = _cfg_rd32((r10 + 0x5b0u));
    r2 = _cfg_rd32((sp + 0x158u));
    r0 = r4;
    r0 = __h18_call_003df544(r0, r1, r2, r3);
    r2 = 0x139u;
    r3 = _cfg_rd32((sp + 0x15cu));
    r1 = _cfg_rd32((r10 + 0x688u));
    r0 = _cfg_rd32((sp + 0x158u));
    _cfg_wr32((sp + 0x14u), r4);
    r2 = (r3) * (r2);
    r3 = (r3) + (0x1u);
    r11 = (r1) + ((r2 << 3u));
    r1 = (r11) + (0x900u);
    _cfg_wr32((sp + 0x1e8u), r1);
    _cfg_wr32((sp + 0x15cu), r3);
    _cfg_wr16((r1 + 0xaau), r0);
    r1 = _cfg_rd32((sp + 0x1e4u));
    r0 = r4;
    r0 = __h18_call_00234304(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038d8bc; }
    r2 = 0xau;
    r1 = 0x0u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c607du)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r11 + 0x9b0u), r0); }
L_0038d8bc:;
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345fc(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345f0(r0, r1, r2, r3);
    r2 = r0;
    r3 = r4;
    r1 = 0x0u;
    r0 = (sp) + (0x98u);
    r0 = __h18_call_002344c4(r0, r1, r2, r3);
    r7 = (sp) + (0x98u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r7 = (sp) + (0x18u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r6);
    _cfg_wr32(_b + 28u, r12);
    }
    r7 = (sp) + (0xb8u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r7 = (sp) + (0x38u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r6);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (sp) + (0x18u);
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_00234304(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (0x38d91cu) + (0x360u); }
    r3 = r0;
    r2 = 0x40u;
    r1 = r11;
    r0 = r10;
    r0 = __h18_call_0023466c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0038d9b4; }
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345fc(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345f0(r0, r1, r2, r3);
    r2 = r0;
    r3 = r4;
    r1 = 0x2u;
    r0 = (sp) + (0x160u);
    r0 = __h18_call_002344c4(r0, r1, r2, r3);
    r7 = (sp) + (0x160u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r7 = (sp) + (0xd8u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r6);
    _cfg_wr32(_b + 28u, r12);
    }
    r7 = (sp) + (0x180u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r7 = (sp) + (0xf8u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r6);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (sp) + (0xd8u);
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_00234304(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (0x38d998u) + (0x2e4u); }
    r3 = r0;
    r2 = 0x80u;
    r1 = (r11) + (0x80u);
    r0 = r10;
    r0 = __h18_call_0023466c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (Z) { goto L_0038d9d0; }
L_0038d9b4:;
    r4 = r0;
    r0 = (sp) + (0x1f4u);
    r0 = r0;
    r0 = r4;
L_0038d9c4:;
    sp = (sp) + (0x1c00u);
    sp = (sp) + (0x4u);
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
L_0038d9d0:;
    r4 = (sp) + (0x1000u);
    r4 = (r4) + (0x3f8u);
    r1 = 0x800u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (r10) + (0x28u);
    /* nop/hint */
    r0 = __h18_call_002345fc(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345f0(r0, r1, r2, r3);
    r2 = r0;
    r3 = r5;
    r1 = 0x3u;
    r0 = (sp) + (0x1a0u);
    r0 = __h18_call_002344c4(r0, r1, r2, r3);
    r8 = (sp) + (0x1a0u);
    { u32 _b = r8;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r5 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r7 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r8 = (sp) + (0x118u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r7);
    _cfg_wr32(_b + 28u, r12);
    }
    r8 = (sp) + (0x1c0u);
    { u32 _b = r8;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r5 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r7 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r8 = (sp) + (0x138u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r7);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (sp) + (0x118u);
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_00234304(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (0x38da48u) + (0x234u); }
    r3 = r0;
    r2 = 0x400u;
    r1 = r4;
    r0 = r10;
    r0 = __h18_call_0023466c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0038dce4; }
    r0 = 0x3ff1f8u;
    r9 = (sp) + (0x20u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r6 = _cfg_rd32(_b + 16u);
    r7 = _cfg_rd32(_b + 20u);
    r8 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r6);
    _cfg_wr32(_b + 20u, r7);
    _cfg_wr32(_b + 24u, r8);
    _cfg_wr32(_b + 28u, r12);
    }
    r5 = (sp) + (0x40u);
    r1 = _cfg_rd32((r0 + 0x20u));
    r2 = _cfg_rd32((r0 + 0x24u));
    r3 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr32((sp + 0x4cu), r0);
    r0 = r4;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b5c2du)(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z && (N == V)) { r12 = (sp) + (0x20u); }
    if (Z || (N != V)) { goto L_0038daec; }
L_0038daa8:;
    r3 = (r4) + ((r0 << 1u));
    r2 = 0x0u;
    r5 = _cfg_rd16(r3);
L_0038dab4:;
    r6 = (r12) + ((r2 << 3u));
    r6 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (!Z) { goto L_0038dad4; }
    r2 = (r12) + ((r2 << 3u));
    r2 = _cfg_rd16((r2 + 0x2u));
    _cfg_wr16(r3, r2);
    goto L_0038dae0;
L_0038dad4:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0038dab4; }
L_0038dae0:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_0038daa8; }
L_0038daec:;
    r2 = 0x800u;
    r1 = r4;
    r0 = (r11) + (0x180u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00262a55u)(r0, r1, r2, r3);
    r9 = (r11) + (0x180u);
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b5c2du)(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (!Z && (N == V)) { r7 = (sp) + (0x20u); }
    if (Z || (N != V)) { goto L_0038db80; }
L_0038db18:;
    r4 = 0x0u;
    r5 = (r9) + ((r6 << 1u));
L_0038db20:;
    r0 = (r7) + ((r4 << 3u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = _cfg_rev16(r0);
    r1 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0038db68; }
    r0 = (r7) + ((r4 << 3u));
    r0 = _cfg_rd16((r0 + 0x6u));
    r0 = _cfg_rev16(r0);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    _cfg_wr16(r5, r0);
    if (!Z) { goto L_0038db74; }
    r0 = _cfg_rd16((r5 + 0x2u));
    r0 = _cfg_rev16(r0);
    r0 = (r0) - (0x30u);
    r0 = (r0) & (0xffu);
    _cfg_wr16((r5 + 0x2u), r0);
    goto L_0038db74;
L_0038db68:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0038db20; }
L_0038db74:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (N != V) { goto L_0038db18; }
L_0038db80:;
    r1 = (r11) + ((r8 << 1u));
    r0 = (~(0x0u));
    _cfg_wr8((r1 + 0x181u), r0);
    r4 = 0x0u;
    _cfg_wr8((r1 + 0x182u), r0);
    _cfg_wr8((r1 + 0x183u), r4);
    _cfg_wr8((r1 + 0x180u), r0);
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345fc(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345f0(r0, r1, r2, r3);
    r2 = r0;
    r3 = r5;
    r1 = 0x5u;
    r0 = (sp) + (0x58u);
    r0 = __h18_call_002344c4(r0, r1, r2, r3);
    r9 = (sp) + (0x58u);
    { u32 _b = r9;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r5 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r7 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r9 = (sp) + (0x18u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r7);
    _cfg_wr32(_b + 28u, r12);
    }
    r9 = (sp) + (0x78u);
    { u32 _b = r9;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r5 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r7 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r9 = (sp) + (0x38u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r7);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (sp) + (0x18u);
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_00234304(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x1e8u)); }
    if (Z) { _cfg_wr16((r0 + 0xa8u), r4); }
    if (Z) { goto L_0038dc84; }
    r2 = 0xau;
    r1 = 0x0u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c607du)(r0, r1, r2, r3);
    r3 = ((r0) & 0xFFFFu);
    r0 = _cfg_rd32((sp + 0x1e8u));
    _cfg_wr16((r0 + 0xa8u), r3);
    r0 = (r3) - (0xff00u);
    r0 = _cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (Z) { goto L_0038dc84; }
    r2 = (sp) + (0x1f8u);
    r1 = (r10) + (0x28u);
    r0 = sp;
    r0 = __h18_call_00352974(r0, r1, r2, r3);
    r0 = (sp) + (0x1000u);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (sp) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0038dce4; }
    goto L_0038dc90;
L_0038dc84:;
    r1 = 0x1200u;
    r0 = (sp) + (0x1f8u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
L_0038dc90:;
    r0 = (r11) + (0x800u);
    r1 = (sp) + (0x1f8u);
    r0 = (r0) + (0x1bcu);
    r0 = __h18_call_0038c0fc(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x14u));
    r2 = (sp) + (0x1e0u);
    r0 = (sp) + (0x1e8u);
    r0 = __h18_call_003dfa7c(r0, r1, r2, r3);
    r0 = (sp) + (0x1e8u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (sp) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (Z) { goto L_0038dd00; }
L_0038dce4:;
    r5 = r0;
    r0 = (sp) + (0x1f4u);
    r0 = r0;
    sp = (sp) + (0x1c00u);
    sp = (sp) + (0x4u);
    r0 = r5;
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
L_0038dd00:;
    r0 = _cfg_rd32((sp + 0x1e0u));
    _cfg_wr32((r11 + 0x9b8u), r0);
    r1 = _cfg_rd32((sp + 0x14u));
    r0 = sp;
    r0 = __h18_call_003df874(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r11) + (0x9a0u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_003df868(r0, r1, r2, r3);
    r8 = r0;
    r1 = r10;
    r0 = (r0) + ((r8 << 1u));
    r0 = (r0 << 3u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    r7 = r0;
    r5 = 0x1u;
    r3 = r0;
    _cfg_wr32(sp, r8);
    r1 = _cfg_rd32((sp + 0x14u));
    r6 = r5;
    r2 = (sp) + (0x10u);
    r0 = (sp) + (0x28u);
    _cfg_wr32((sp + 0x4u), r4);
    r0 = __h18_call_003dfa00(r0, r1, r2, r3);
    r0 = (sp) + (0x1000u);
    r3 = (sp) + (0x28u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (sp) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (Z) { goto L_0038ddbc; }
    r0 = r7;
    r0 = __h18_call_002c6c00(r0, r1, r2, r3);
    r0 = (sp) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0038d9b4;
L_0038ddbc:;
    r0 = _cfg_rd32((sp + 0x10u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0038ddfc; }
L_0038ddcc:;
    r0 = (r4) + ((r4 << 1u));
    r8 = (r7) + ((r0 << 3u));
    r0 = r8;
    r0 = __h18_call_002a3098(r0, r1, r2, r3);
    r5 = (r5) & (r0);
    r0 = r8;
    r0 = __h18_call_002a308c(r0, r1, r2, r3);
    r6 = (r6) & (r0);
    r0 = _cfg_rd32((sp + 0x10u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0038ddcc; }
L_0038ddfc:;
    _cfg_wr8((r11 + 0x9acu), r5);
    r0 = r7;
    _cfg_wr8((r11 + 0x9adu), r6);
    r0 = __h18_call_002c6c00(r0, r1, r2, r3);
    r0 = (sp) + (0x1f4u);
    /* nop/hint */
    r0 = r0;
    r0 = _cfg_rd32((sp + 0x158u));
    r1 = _cfg_rd32((r10 + 0x68cu));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    _cfg_wr32((sp + 0x158u), r0);
    if (C && !Z) { goto L_0038d848; }
L_0038de30:;
    r1 = _cfg_rd32((r10 + 0x68cu));
    r0 = _cfg_rd32((sp + 0x15cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0038de50; }
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x15cu));
    _cfg_wr32((r10 + 0x68cu), r0);
L_0038de50:;
    sp = (sp) + (0x1c00u);
    sp = (sp) + (0x4u);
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
};

// DECOMP_FUNC(0x001a001c, 1720)
extern "C" u32 __h18_lift_001a001c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a001c");
extern "C" u32 __h18_lift_001a001c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43da90u;
    r4 = 0x44ea00u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0xcu);
    r6 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd32((r2 + 0x8u));
    r3 = (r4) + ((r1 << 2u));
    _cfg_wr32(r4, r1);
    _cfg_wr32((r3 + 0x8u), r0);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_001a0090; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001a0090:;
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x35u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r6 + 0x24u)); }
    (void)_cfg_sub_f(r0, 0x35u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001a0664; case 1u: goto L_001a017c; case 2u: goto L_001a017c; case 3u: goto L_001a017c; case 4u: goto L_001a05ac; case 5u: goto L_001a05ac; case 6u: goto L_001a017c; case 7u: goto L_001a017c; case 8u: goto L_001a0664; case 9u: goto L_001a017c; case 10u: goto L_001a05d0; case 11u: goto L_001a0664; case 12u: goto L_001a05d0; case 13u: goto L_001a05d0; case 14u: goto L_001a05d0; case 15u: goto L_001a0664; case 16u: goto L_001a05d0; case 17u: goto L_001a0664; case 18u: goto L_001a0664; case 19u: goto L_001a0664; case 20u: goto L_001a0664; case 21u: goto L_001a0664; case 22u: goto L_001a0664; case 23u: goto L_001a0664; case 24u: goto L_001a0664; case 25u: goto L_001a0664; case 26u: goto L_001a05d0; case 27u: goto L_001a017c; case 28u: goto L_001a017c; case 29u: goto L_001a0538; case 30u: goto L_001a0538; case 31u: goto L_001a0538; case 32u: goto L_001a05f4; case 33u: goto L_001a0664; case 34u: goto L_001a0664; case 35u: goto L_001a0664; case 36u: goto L_001a0664; case 37u: goto L_001a0664; case 38u: goto L_001a0664; case 39u: goto L_001a0664; case 40u: goto L_001a05ac; case 41u: goto L_001a05ac; case 42u: goto L_001a017c; case 43u: goto L_001a05d0; case 44u: goto L_001a05d0; case 45u: goto L_001a0664; case 46u: goto L_001a0664; case 47u: goto L_001a0664; case 48u: goto L_001a017c; case 49u: goto L_001a0664; case 50u: goto L_001a0664; case 51u: goto L_001a0664; case 52u: goto L_001a017c; default: break; } }
    goto L_001a0664;
L_001a017c:;
    r0 = (r6) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r6 + 0x98u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V); }
    if (Z) { goto L_001a01bc; }
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V); }
    if (Z) { goto L_001a01bc; }
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V); }
    if (!Z) { goto L_001a04d8; }
L_001a01bc:;
    r0 = 0x43da90u;
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x104u);
    r10 = 0x0u;
    r4 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r9 = r0;
    r0 = r4;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r5 = 0xbfu;
    r7 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = 0x52du;
    r3 = r9;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r9;
    r2 = (r5) + (0x470u);
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x52eu;
    r3 = r9;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r9;
    r2 = 0x530u;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x532u;
    r3 = r9;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x531u;
    r3 = r9;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    s[17] = 0x0u;
    s[18] = 0x3e75c28fu;
    r4 = 0x0u;
L_001a02a8:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    if (Z) { goto L_001a02e8; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_001a02f8; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { goto L_001a031c; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (Z) { goto L_001a0340; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { goto L_001a0350; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (Z) { goto L_001a0360; }
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (Z) { goto L_001a0370; }
    goto L_001a037c;
L_001a02e8:;
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = 0x3du;
    r8 = _cfg_rd16(r0);
    goto L_001a037c;
L_001a02f8:;
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = 0xb5u;
    r8 = _cfg_rd16((r0 + 0x2u));
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x2u; }
    if (Z) { goto L_001a02a8; }
    goto L_001a037c;
L_001a031c:;
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = 0x30du;
    r8 = _cfg_rd16((r0 + 0x4u));
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x3u; }
    if (Z) { goto L_001a02a8; }
    goto L_001a037c;
L_001a0340:;
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = 0x12du;
    r8 = _cfg_rd16((r0 + 0x6u));
    goto L_001a037c;
L_001a0350:;
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = 0x1a5u;
    r8 = _cfg_rd16((r0 + 0x8u));
    goto L_001a037c;
L_001a0360:;
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = 0x21du;
    r8 = _cfg_rd16((r0 + 0xau));
    goto L_001a037c;
L_001a0370:;
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = 0x295u;
    r8 = _cfg_rd16((r0 + 0xcu));
L_001a037c:;
    r1 = (r4) + (0x500u);
    r1 = (r1) + (0x33u);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0xbfu;
    r2 = 0xdu;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r9);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = 0xa0u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r1 + 0xau));
    r0 = _cfg_rd16s((r1 + 0x8u));
    r12 = _cfg_rd16s((r5 + 0x8u));
    r1 = (r2) + (r3);
    r2 = (r1) + (r7);
    r0 = (r0) + (r12);
    r1 = (r0) + (r9);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r10)));
    r3 = 0xc4u;
    r0 = __h18_call_002be548(r0, r1, r2, r3);
    r1 = 0xa1u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r11 = r0;
    if (Z || (N != V)) { goto L_001a0480; }
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (Z) { goto L_001a04cc; }
    r3 = _cfg_rd16s((r5 + 0xau));
    r12 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r11 + 0xau));
    r1 = _cfg_rd16s((r11 + 0x8u));
    s[4] = s[16];
    r0 = (r0) + (r3);
    r1 = (r1) + (r12);
    r0 = (r0) + (r7);
    r1 = (r1) + (r9);
    s[1] = r0;
    s[0] = r1;
    s[3] = s[17];
    s[2] = s[18];
    r1 = 0xffu;
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a04cc;
L_001a0480:;
    r3 = _cfg_rd16s((r5 + 0xau));
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd16s((r11 + 0xau));
    r2 = _cfg_rd16s((r11 + 0x8u));
    s[4] = s[16];
    r1 = (r1) + (r3);
    r2 = (r2) + (r0);
    r0 = (r1) + (r7);
    r1 = (r2) + (r9);
    s[1] = r0;
    s[0] = r1;
    s[3] = s[17];
    s[2] = s[18];
    r2 = (0x1a04bcu) + (0xe4u);
    r1 = 0xffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_001a04cc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (N != V) { goto L_001a02a8; }
L_001a04d8:;
    r0 = _cfg_rd8((r6 + 0xabu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a0524; }
    r0 = (r6) + (0x800u);
    r0 = (r0) + (0x78u);
    r5 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r6 + 0xadu));
    r3 = 0xe22u;
    r1 = (r6) + ((r2 << 1u));
    r3 = _cfg_rd16s((r1 + r3));
    r1 = r0;
    r0 = r4;
    _cfg_wr32(sp, r3);
    r3 = _cfg_rd8s((r6 + 0xacu));
    r0 = __h18_call_001f1fc8(r0, r1, r2, r3);
L_001a0524:;
    /* nop/hint */
    r0 = __h18_call_001977ac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a0664;
L_001a0538:;
    /* nop/hint */
    r0 = __h18_call_001f2f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a0618; }
    r0 = (r6) + (0x400u);
    r0 = (r0) + (0x248u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a0618; }
    goto L_001a0664;
L_001a05ac:;
    r0 = (r6) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r6 + 0x98u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    goto L_001a05ec;
L_001a05d0:;
    r0 = (r6) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r6 + 0x98u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    r1 = 0x1u;
L_001a05ec:;
    r0 = __h18_call_00197054(r0, r1, r2, r3);
    goto L_001a0664;
L_001a05f4:;
    r0 = _cfg_rd8((r6 + 0xabu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a0664; }
    r0 = (r6) + (0x400u);
    r0 = (r0) + (0x248u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001a0664; }
L_001a0618:;
    r0 = (r6) + (0x800u);
    r0 = (r0) + (0x78u);
    r5 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r6 + 0xadu));
    r3 = 0xe22u;
    r1 = (r6) + ((r2 << 1u));
    r3 = _cfg_rd16s((r1 + r3));
    r1 = r0;
    r0 = r4;
    _cfg_wr32(sp, r3);
    r3 = _cfg_rd8s((r6 + 0xacu));
    r0 = __h18_call_001f1fc8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001977ac(r0, r1, r2, r3);
L_001a0664:;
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
    if (Z) { goto L_001a06b0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001a06b0:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x0019f2d8, 1732)
extern "C" u32 __h18_lift_0019f2d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019f2d8");
extern "C" u32 __h18_lift_0019f2d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[400];
    _cfg_zero_sp(sp_buf, 400u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 400));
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
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r6 = 0x432fc8u;
    r7 = 0x43e0d0u;
    sp = (sp) - (0x10cu);
    r0 = _cfg_rd32(r6);
    r4 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x8u), N, Z); }
    if (!Z) { goto L_0019f970; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r9 = 0x0u;
    (void)_cfg_sub_f(r1, 0x5fu, N, Z, C, V);
    if (Z) { goto L_0019f718; }
    if (N == V) { goto L_0019f338; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f364; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0019f520; }
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (Z) { goto L_0019f970; }
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (Z) { goto L_0019f700; }
    goto L_0019f970;
L_0019f338:;
    (void)_cfg_sub_f(r1, 0x60u, N, Z, C, V);
    if (Z) { goto L_0019f760; }
    r5 = 0x49f91cu;
    (void)_cfg_sub_f(r1, 0x61u, N, Z, C, V);
    r8 = 0x64u;
    if (Z) { goto L_0019f7cc; }
    (void)_cfg_sub_f(r1, 0x62u, N, Z, C, V);
    if (Z) { goto L_0019f884; }
    (void)_cfg_sub_f(r1, 0x63u, N, Z, C, V);
    if (!Z) { goto L_0019f970; }
    goto L_0019f92c;
L_0019f364:;
    /* nop/hint */
    r0 = r0;
    r6 = 0x4937c4u;
    _cfg_wr8((r4 + 0x22u), r9);
    r1 = (0x19f37cu) + (0x350u);
    r2 = _cfg_rd32(r6);
    _cfg_wr32((r4 + 0x14u), r2);
    r0 = _cfg_rd32((r6 + 0x4u));
    r3 = r2;
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = (0x19f3a0u) + (0x344u);
    r0 = (sp) + (0x88u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r5 = 0x433158u;
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = 0x0u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0028a0bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f468; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_rd32(r5);
    r2 = 0x0u;
    r0 = __h18_call_0028a04c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r0);
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_rd32(r5);
    r2 = 0x0u;
    r0 = __h18_call_00289fdc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r0);
    r1 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0019f480; }
    r0 = 0x5fu;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019f428; }
    r1 = 0x5u;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
L_0019f428:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019f448; }
    r1 = 0x5u;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
L_0019f448:;
    /* nop/hint */
    r0 = __h18_call_00289fc0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00289f00(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0019f970;
L_0019f468:;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = (sp) + (0x88u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r0);
L_0019f480:;
    /* nop/hint */
    r0 = __h18_call_00289b4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028d974(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289ae8(r0, r1, r2, r3);
    r0 = 0x90u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = _cfg_rd32((r4 + 0x34u));
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0019f4e0; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = (r6) + (0x8u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x18u), r0);
L_0019f4e0:;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x1cu), r9);
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = __h18_call_00289ac0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_00289a58(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r1);
    r4 = (r4 + 0x8u);
    _cfg_wr32((r4 + 0x14u), r0);
    goto L_0019f970;
L_0019f520:;
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019f548; }
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f55c; }
L_0019f548:;
    /* nop/hint */
    r0 = __h18_call_00289a48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_00289a38(r0, r1, r2, r3); }
L_0019f55c:;
    /* nop/hint */
    r0 = __h18_call_00289a28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f584; }
    r0 = 0x0u;
    r0 = __h18_call_00289a18(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00289a38(r0, r1, r2, r3);
L_0019f584:;
    /* nop/hint */
    r0 = __h18_call_00289a48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f5a8; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f5c0; }
L_0019f5a8:;
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f5f0; }
    goto L_0019f970;
L_0019f5c0:;
    r1 = 0x5u;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00289a38(r0, r1, r2, r3);
    r0 = 0xbu;
L_0019f5e8:;
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_0019f970;
L_0019f5f0:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f608; }
    r2 = 0x1u;
    r1 = r2;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_0019f608:;
    /* nop/hint */
    r0 = __h18_call_00291be8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289984(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002f5988(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002e1fb4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0031bfcc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0031ecb0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f678; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r9);
L_0019f678:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f68c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r9);
L_0019f68c:;
    r0 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f6a0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r9);
L_0019f6a0:;
    r0 = 0x63u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x0u;
    r0 = __h18_call_0028df0c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f970;
L_0019f700:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { goto L_0019f970; }
    goto L_0019f5e8;
L_0019f718:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f970; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x8u), N, Z); }
    if (!Z) { goto L_0019f970; }
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
    r1 = 0x0u;
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289870(r0, r1, r2, r3);
    r0 = 0x60u;
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_0019f970;
L_0019f760:;
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0027375c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f970; }
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289810(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029066c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x61u; }
    if (Z) { r0 = 0x62u; }
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f7b0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r9);
L_0019f7b0:;
    r0 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f970; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r9);
    /* nop/hint */
    goto L_0019f970;
L_0019f7cc:;
    /* nop/hint */
    r0 = __h18_call_002897fc(r0, r1, r2, r3);
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0019f7f4; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0019f81c; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0019f86c; }
    goto L_0019f854;
L_0019f7f4:;
    r1 = (r0) + (0x4u);
    r2 = _cfg_rd8((r0 + 0x3u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    r1 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x1u));
    r0 = __h18_call_002897dc(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
    goto L_0019f84c;
L_0019f81c:;
    r1 = (r0) + (0x4u);
    r2 = _cfg_rd8((r0 + 0x1u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    r1 = _cfg_rd8((r0 + 0x2u));
    r0 = (r2) + (0x64u);
    r2 = (~(0x0u));
    r0 = __h18_call_002897dc(r0, r1, r2, r3);
    r0 = (~(0x0u));
    r2 = 0x0u;
    _cfg_wr32((r5 + 0x8u), r0);
    r1 = r2;
    r0 = 0x8u;
L_0019f84c:;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    goto L_0019f86c;
L_0019f854:;
    r0 = _cfg_rd8((r0 + 0x1u));
    r2 = 0x4u;
    r1 = sp;
    _cfg_wr32(sp, r0);
    r0 = 0xeu;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
L_0019f86c:;
    _cfg_wr8((r5 + 0x2f8u), r9);
    _cfg_wr32((r5 + 0x54u), r9);
    r0 = __h18_call_00289770(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f8fc;
L_0019f884:;
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x2f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f8fc; }
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0019f8b0; }
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
L_0019f8b0:;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0019f8cc; }
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x8u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
L_0019f8cc:;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0019f8fc; }
    r0 = _cfg_rd32((r5 + 0x2fcu));
    r2 = 0x4u;
    r1 = sp;
    r0 = (r0) - (0xc8u);
    _cfg_wr16(sp, r0);
    r0 = _cfg_rd32((r5 + 0x300u));
    _cfg_wr16((sp + 0x2u), r0);
    r0 = 0xeu;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
L_0019f8fc:;
    /* nop/hint */
    r0 = r0;
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
    _cfg_wr32((r4 + 0x8u), r8);
    goto L_0019f970;
L_0019f92c:;
    /* nop/hint */
    r0 = r0;
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
    r1 = _cfg_rd8((r0 + 0xc0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f970; }
    _cfg_wr8((r0 + 0xc0u), r9);
    r1 = 0x1u;
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289654(r0, r1, r2, r3);
L_0019f970:;
    sp = (sp) + (0x10cu);
    r0 = 0x0u;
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
};

// DECOMP_FUNC(0x0022404c, 1764)
extern "C" u32 __h18_lift_0022404c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022404c");
extern "C" u32 __h18_lift_0022404c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 344));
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
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    sp -= 56u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    sp = (sp) - (0xd8u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00224724; }
    r8 = 0x44ea00u;
    s[0] = 0x3e947ae1u;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[28] = 0x3f800000u;
    s[0] = s[28];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[19] = 0x0u;
    r5 = _cfg_rd32(r8);
    r0 = 0x6u;
    s[0] = s[19];
    r0 = __h18_call_00286834(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x26cu);
    r7 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002240f0; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_002240f0:;
    r5 = _cfg_rd32(r8);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd32((r2 + 0x8u));
    r3 = (r5) + ((r1 << 2u));
    _cfg_wr32(r5, r1);
    _cfg_wr32((r3 + 0x8u), r0);
    r1 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_00224140; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00224140:;
    r5 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00224194; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00224194:;
    s[20] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    s[21] = _cfg_rd32((r4 + 0x10u));
    s[24] = 0x3e800000u;
    s[17] = 0x3fc66666u;
    _cfg_vcmp_f(s[21], s[19], N, Z, C, V);
    s[22] = 0x3fe00000u;
    s[23] = 0x3b5a740eu;
    s[27] = 0x3e4ccccdu;
    s[18] = 0x3fd9999au;
    s[26] = 0x3ff33333u;
    s[25] = 0x3d4ccccdu;
    r5 = 0x81u;
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00224270; }
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x7d0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x18u));
    if (Z) { goto L_002242bc; }
    (void)_cfg_sub_f(r0, 0x12cu, N, Z, C, V);
    if (N == V) { s[2] = s[26]; }
    if (N == V) { goto L_002241fc; }
    s[0] = r0;
    s[2] = s[18];
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[27]));
L_002241f8:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[23])));
L_002241fc:;
    r0 = (r4) + (0x2cu);
    s[3] = _cfg_rd32((r4 + 0x20u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x10u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    r0 = __h18_call_0024d7d0(r0, r1, r2, r3);
    r0 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_0026e9c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N != V) { s[0] = r0; }
    if (N != V) { s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0]))); }
    if (N != V) { s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[25])); }
    if (N == V) { s[0] = s[28]; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x30u));
    r1 = 0x37u;
    r0 = 0x2u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r5);
    s[0] = _cfg_rd32((r4 + 0x2cu));
    r2 = _cfg_rd32((r4 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
L_00224270:;
    s[20] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    s[21] = _cfg_rd32((r4 + 0x10u));
    r5 = 0x82u;
    _cfg_vcmp_f(s[21], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00224370; }
    r0 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x7d0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x38u));
    if (Z) { goto L_002242dc; }
    (void)_cfg_sub_f(r0, 0x12cu, N, Z, C, V);
    if (N == V) { s[22] = s[26]; }
    if (N == V) { goto L_002242f8; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[27]));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[23])));
    s[22] = s[18];
    goto L_002242f8;
L_002242bc:;
    (void)_cfg_sub_f(r0, 0x12cu, N, Z, C, V);
    if (N == V) { s[2] = s[22]; }
    if (N == V) { goto L_002241fc; }
    s[0] = r0;
    s[2] = s[17];
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[24]));
    goto L_002241f8;
L_002242dc:;
    (void)_cfg_sub_f(r0, 0x12cu, N, Z, C, V);
    if (N == V) { goto L_002242f8; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[24]));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[23])));
    s[22] = s[17];
L_002242f8:;
    r0 = (r4) + (0x4cu);
    s[3] = _cfg_rd32((r4 + 0x40u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x10u);
    s[2] = s[22];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    r0 = __h18_call_0024d7d0(r0, r1, r2, r3);
    r0 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_0026e9c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N != V) { s[0] = r0; }
    if (N != V) { s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0]))); }
    if (N != V) { s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[25])); }
    if (N == V) { s[0] = s[28]; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x50u));
    r1 = 0x37u;
    r0 = 0x2u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r5);
    s[0] = _cfg_rd32((r4 + 0x4cu));
    r2 = _cfg_rd32((r4 + 0x48u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
L_00224370:;
    r0 = _cfg_rd32(r8);
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r0 = _cfg_rd32(r5);
    r1 = (r0) - (0x1u);
    r2 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r5, r1);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd8((r5 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_002243b8; }
    r2 = _cfg_rd32((r5 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_002243b8:;
    r5 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd32((r2 + 0x8u));
    r3 = (r5) + ((r1 << 2u));
    _cfg_wr32(r5, r1);
    _cfg_wr32((r3 + 0x8u), r0);
    r1 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_0022440c; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_0022440c:;
    s[20] = 0x43480000u;
    s[21] = 0x43000000u;
    r5 = 0x0u;
    r9 = 0x83u;
    r10 = 0x80u;
L_00224420:;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    s[17] = _cfg_rd32((r4 + 0x10u));
    r0 = (r4) + ((r5 << 5u));
    r6 = (r0) + (0x54u);
    _cfg_vcmp_f(s[17], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_002244cc; }
    s[18] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    s[1] = s[21];
    s[3] = _cfg_rd32((r6 + 0x8u));
    s[2] = _cfg_rd32(r6);
    goto L_00224488;
L_00224488:;
    s[0] = s[18];
    r0 = (sp) + (0x50u);
    r0 = __h18_call_0024d7d0(r0, r1, r2, r3);
    r0 = (sp) + (0x50u);
    /* nop/hint */
    r0 = __h18_call_0026e9c4(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r6 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[18])));
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32(sp, r10);
    r2 = _cfg_rd32((r6 + 0x1cu));
    r1 = 0x37u;
    r0 = 0x2u;
    r3 = s[0];
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
L_002244cc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (!C) { goto L_00224420; }
    r0 = _cfg_rd32(r8);
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r0 = _cfg_rd32(r5);
    r1 = (r0) - (0x1u);
    r2 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r5, r1);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd8((r5 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_00224520; }
    r2 = _cfg_rd32((r5 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00224520:;
    r5 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00224574; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00224574:;
    r6 = 0x0u;
    r9 = 0x84u;
L_0022457c:;
    r0 = (r6) + ((r6 << 2u));
    r0 = (r0) + ((r6 << 3u));
    s[17] = _cfg_rd32((r4 + 0x10u));
    s[3] = s[19];
    r0 = (r4) + ((r0 << 2u));
    s[18] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    _cfg_wr32((r0 + 0xe4u), s[17]);
    s[0] = _cfg_rd32((r0 + 0xc0u));
    r5 = (r0) + (0xb4u);
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { s[0] = s[17]; }
    if (!Z) { _cfg_vcmp_f(s[0], s[3], N, Z, C, V); }
    if (!Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { goto L_0022461c; }
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0x90u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    r0 = __h18_call_0024d7d0(r0, r1, r2, r3);
    r0 = (sp) + (0x90u);
    /* nop/hint */
    r0 = __h18_call_0026e9c4(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0x4u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r9);
    s[0] = _cfg_rd32(r5);
    r1 = _cfg_rd32((r5 + 0x28u));
    r0 = _cfg_rd32((r5 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    r0 = (r0) + ((r1 << 1u));
    r1 = 0x37u;
    r2 = _cfg_rd16(r0);
    r0 = 0x2u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
L_0022461c:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x5u, N, Z, C, V);
    if (!C) { goto L_0022457c; }
    r0 = _cfg_rd32(r8);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_0022466c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_0022466c:;
    r0 = _cfg_rd32(r8);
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
    if (Z) { goto L_002246b0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_002246b0:;
    r0 = _cfg_rd32(r8);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_002246f4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_002246f4:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = s[28];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    /* nop/hint */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = 0x0u;
L_00224724:;
    sp = (sp) + (0xd8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    sp += 56u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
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

// End of Batch 40 A.
