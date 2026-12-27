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

extern "C" u32 __h18_call_00280bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00280bf8"); // 0x00280bf8
extern "C" u32 __h18_call_002d4838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d4838"); // 0x002d4838
extern "C" u32 __h18_call_0016e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e468"); // 0x0016e468
extern "C" u32 __h18_call_0016c5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c5f8"); // 0x0016c5f8
extern "C" u32 __h18_call_0016c620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c620"); // 0x0016c620
extern "C" u32 __h18_call_0016c638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c638"); // 0x0016c638
extern "C" u32 __h18_call_0016c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c650"); // 0x0016c650
extern "C" u32 __h18_call_0016c668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c668"); // 0x0016c668
extern "C" u32 __h18_call_0016c680(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c680"); // 0x0016c680
extern "C" u32 __h18_call_0016dd04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016dd04"); // 0x0016dd04
extern "C" u32 __h18_call_0016ddc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ddc8"); // 0x0016ddc8
extern "C" u32 __h18_call_0016c698(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c698"); // 0x0016c698
extern "C" u32 __h18_call_0016c6b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c6b4"); // 0x0016c6b4
extern "C" u32 __h18_call_0016e47c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e47c"); // 0x0016e47c
extern "C" u32 __h18_call_001719b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001719b8"); // 0x001719b8
extern "C" u32 __h18_call_00171a3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00171a3c"); // 0x00171a3c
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
extern "C" u32 __h18_call_00172160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172160"); // 0x00172160
extern "C" u32 __h18_call_001721b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001721b4"); // 0x001721b4
extern "C" u32 __h18_call_0017226c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017226c"); // 0x0017226c
extern "C" u32 __h18_call_00172308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172308"); // 0x00172308
extern "C" u32 __h18_call_001723e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001723e8"); // 0x001723e8
extern "C" u32 __h18_call_0017246c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017246c"); // 0x0017246c
extern "C" u32 __h18_call_0017252c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017252c"); // 0x0017252c
extern "C" u32 __h18_call_001725a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001725a8"); // 0x001725a8
extern "C" u32 __h18_call_00172174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172174"); // 0x00172174
extern "C" u32 __h18_call_001721e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001721e4"); // 0x001721e4
extern "C" u32 __h18_call_00172294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172294"); // 0x00172294
extern "C" u32 __h18_call_00172344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172344"); // 0x00172344
extern "C" u32 __h18_call_00172408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172408"); // 0x00172408
extern "C" u32 __h18_call_001724a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001724a0"); // 0x001724a0
extern "C" u32 __h18_call_0017254c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017254c"); // 0x0017254c
extern "C" u32 __h18_call_001725d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001725d8"); // 0x001725d8
extern "C" u32 __h18_call_00174a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174a68"); // 0x00174a68
extern "C" u32 __h18_call_00172bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172bf8"); // 0x00172bf8
extern "C" u32 __h18_call_00172c20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172c20"); // 0x00172c20
extern "C" u32 __h18_call_00172c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172c38"); // 0x00172c38
extern "C" u32 __h18_call_00172c50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172c50"); // 0x00172c50
extern "C" u32 __h18_call_00172c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172c68"); // 0x00172c68
extern "C" u32 __h18_call_00172c80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172c80"); // 0x00172c80
extern "C" u32 __h18_call_00174304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174304"); // 0x00174304
extern "C" u32 __h18_call_001743c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001743c8"); // 0x001743c8
extern "C" u32 __h18_call_00172c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172c98"); // 0x00172c98
extern "C" u32 __h18_call_00172cb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172cb4"); // 0x00172cb4
extern "C" u32 __h18_call_00174a7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174a7c"); // 0x00174a7c
extern "C" u32 __h18_call_00177fb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00177fb8"); // 0x00177fb8
extern "C" u32 __h18_call_0017803c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017803c"); // 0x0017803c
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
extern "C" u32 __h18_call_00178760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178760"); // 0x00178760
extern "C" u32 __h18_call_001787b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001787b4"); // 0x001787b4
extern "C" u32 __h18_call_0017886c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017886c"); // 0x0017886c
extern "C" u32 __h18_call_00178908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178908"); // 0x00178908
extern "C" u32 __h18_call_001789e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001789e8"); // 0x001789e8
extern "C" u32 __h18_call_00178a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178a6c"); // 0x00178a6c
extern "C" u32 __h18_call_00178b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178b2c"); // 0x00178b2c
extern "C" u32 __h18_call_00178ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178ba8"); // 0x00178ba8
extern "C" u32 __h18_call_00178774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178774"); // 0x00178774
extern "C" u32 __h18_call_001787e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001787e4"); // 0x001787e4
extern "C" u32 __h18_call_00178894(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178894"); // 0x00178894
extern "C" u32 __h18_call_00178944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178944"); // 0x00178944
extern "C" u32 __h18_call_00178a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178a08"); // 0x00178a08
extern "C" u32 __h18_call_00178aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178aa0"); // 0x00178aa0
extern "C" u32 __h18_call_00178b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178b4c"); // 0x00178b4c
extern "C" u32 __h18_call_00178bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178bd8"); // 0x00178bd8
extern "C" u32 __h18_call_0017b068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b068"); // 0x0017b068
extern "C" u32 __h18_call_001791f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001791f8"); // 0x001791f8
extern "C" u32 __h18_call_00179220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179220"); // 0x00179220
extern "C" u32 __h18_call_00179238(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179238"); // 0x00179238
extern "C" u32 __h18_call_00179250(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179250"); // 0x00179250
extern "C" u32 __h18_call_00179268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179268"); // 0x00179268
extern "C" u32 __h18_call_00179280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179280"); // 0x00179280
extern "C" u32 __h18_call_0017a904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a904"); // 0x0017a904
extern "C" u32 __h18_call_0017a9c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a9c8"); // 0x0017a9c8
extern "C" u32 __h18_call_00179298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179298"); // 0x00179298
extern "C" u32 __h18_call_001792b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001792b4"); // 0x001792b4
extern "C" u32 __h18_call_0017b07c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b07c"); // 0x0017b07c
extern "C" u32 __h18_call_0017e5b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e5b8"); // 0x0017e5b8
extern "C" u32 __h18_call_0017e63c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017e63c"); // 0x0017e63c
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
extern "C" u32 __h18_call_0017ed60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ed60"); // 0x0017ed60
extern "C" u32 __h18_call_0017edb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017edb4"); // 0x0017edb4
extern "C" u32 __h18_call_0017ee6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ee6c"); // 0x0017ee6c
extern "C" u32 __h18_call_0017ef08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ef08"); // 0x0017ef08
extern "C" u32 __h18_call_0017efe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017efe8"); // 0x0017efe8
extern "C" u32 __h18_call_0017f06c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f06c"); // 0x0017f06c
extern "C" u32 __h18_call_0017f12c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f12c"); // 0x0017f12c
extern "C" u32 __h18_call_0017f1a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f1a8"); // 0x0017f1a8
extern "C" u32 __h18_call_0017ed74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ed74"); // 0x0017ed74
extern "C" u32 __h18_call_0017ede4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ede4"); // 0x0017ede4
extern "C" u32 __h18_call_0017ee94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ee94"); // 0x0017ee94
extern "C" u32 __h18_call_0017ef44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ef44"); // 0x0017ef44
extern "C" u32 __h18_call_0017f008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f008"); // 0x0017f008
extern "C" u32 __h18_call_0017f0a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f0a0"); // 0x0017f0a0
extern "C" u32 __h18_call_0017f14c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f14c"); // 0x0017f14c
extern "C" u32 __h18_call_0017f1d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f1d8"); // 0x0017f1d8
extern "C" u32 __h18_call_002bffac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bffac"); // 0x002bffac
extern "C" u32 __h18_call_00250aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250aac"); // 0x00250aac
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002bd1b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd1b0"); // 0x002bd1b0
extern "C" u32 __h18_call_00253538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253538"); // 0x00253538
extern "C" u32 __h18_call_0027e9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e9e4"); // 0x0027e9e4
extern "C" u32 __h18_call_002e88cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e88cc"); // 0x002e88cc
extern "C" u32 __h18_call_002bff9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bff9c"); // 0x002bff9c
extern "C" u32 __h18_call_002bfdfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bfdfc"); // 0x002bfdfc
extern "C" u32 __h18_call_0016d930(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d930"); // 0x0016d930
extern "C" u32 __h18_call_0016d948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d948"); // 0x0016d948
extern "C" u32 __h18_call_0016d95c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d95c"); // 0x0016d95c
extern "C" u32 __h18_call_0016d970(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d970"); // 0x0016d970
extern "C" u32 __h18_call_0016d984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d984"); // 0x0016d984
extern "C" u32 __h18_call_0016d998(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d998"); // 0x0016d998
extern "C" u32 __h18_call_0016d9ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d9ac"); // 0x0016d9ac
extern "C" u32 __h18_call_00173f30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173f30"); // 0x00173f30
extern "C" u32 __h18_call_00173f48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173f48"); // 0x00173f48
extern "C" u32 __h18_call_00173f5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173f5c"); // 0x00173f5c
extern "C" u32 __h18_call_00173f70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173f70"); // 0x00173f70
extern "C" u32 __h18_call_00173f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173f84"); // 0x00173f84
extern "C" u32 __h18_call_00173f98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173f98"); // 0x00173f98
extern "C" u32 __h18_call_00173fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173fac"); // 0x00173fac
extern "C" u32 __h18_call_0017a530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a530"); // 0x0017a530
extern "C" u32 __h18_call_0017a548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a548"); // 0x0017a548
extern "C" u32 __h18_call_0017a55c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a55c"); // 0x0017a55c
extern "C" u32 __h18_call_0017a570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a570"); // 0x0017a570
extern "C" u32 __h18_call_0017a584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a584"); // 0x0017a584
extern "C" u32 __h18_call_0017a598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a598"); // 0x0017a598
extern "C" u32 __h18_call_0017a5ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a5ac"); // 0x0017a5ac


extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_00150048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00150048"); // 0x00150048
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_003522a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003522a8"); // 0x003522a8


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_0023d188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d188"); // 0x0023d188
extern "C" u32 __h18_call_00291c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291c3c"); // 0x00291c3c
extern "C" u32 __h18_call_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a497c"); // 0x002a497c
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_003aadf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aadf8"); // 0x003aadf8


extern "C" u32 __h18_call_0011a178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011a178"); // 0x0011a178
extern "C" u32 __h18_call_00129a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00129a38"); // 0x00129a38
extern "C" u32 __h18_call_00129aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00129aa0"); // 0x00129aa0
extern "C" u32 __h18_call_00129b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00129b1c"); // 0x00129b1c
extern "C" u32 __h18_call_00235a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235a08"); // 0x00235a08
extern "C" u32 __h18_call_00235ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235ddc"); // 0x00235ddc
extern "C" u32 __h18_call_0023d51c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023d51c"); // 0x0023d51c
extern "C" u32 __h18_call_0024ae90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024ae90"); // 0x0024ae90
extern "C" u32 __h18_call_0026959c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0026959c"); // 0x0026959c
extern "C" u32 __h18_call_00288990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00288990"); // 0x00288990
extern "C" u32 __h18_call_00294a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294a64"); // 0x00294a64
extern "C" u32 __h18_call_00294a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294a98"); // 0x00294a98
extern "C" u32 __h18_call_002983dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002983dc"); // 0x002983dc
extern "C" u32 __h18_call_002a23fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a23fc"); // 0x002a23fc
extern "C" u32 __h18_call_002a2414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a2414"); // 0x002a2414
extern "C" u32 __h18_call_002a8d68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a8d68"); // 0x002a8d68
extern "C" u32 __h18_call_002b0188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b0188"); // 0x002b0188
extern "C" u32 __h18_call_002bc828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc828"); // 0x002bc828
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c423c"); // 0x002c423c
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002e23d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e23d0"); // 0x002e23d0
extern "C" u32 __h18_call_002e7204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e7204"); // 0x002e7204
extern "C" u32 __h18_call_002f5174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f5174"); // 0x002f5174
extern "C" u32 __h18_call_00302494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00302494"); // 0x00302494
extern "C" u32 __h18_call_0037e5e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037e5e0"); // 0x0037e5e0


extern "C" u32 __h18_call_0015a01c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a01c"); // 0x0015a01c
extern "C" u32 __h18_call_0015a030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a030"); // 0x0015a030
extern "C" u32 __h18_call_0022cac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022cac4"); // 0x0022cac4
extern "C" u32 __h18_call_00239c50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00239c50"); // 0x00239c50
extern "C" u32 __h18_call_0023de08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023de08"); // 0x0023de08
extern "C" u32 __h18_call_00246a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246a4c"); // 0x00246a4c
extern "C" u32 __h18_call_00248c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00248c58"); // 0x00248c58
extern "C" u32 __h18_call_00250368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250368"); // 0x00250368
extern "C" u32 __h18_call_0025036c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effMenu_func_0025036c"); // 0x0025036c
extern "C" u32 __h18_call_00269758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269758"); // 0x00269758
extern "C" u32 __h18_call_0027edf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027edf8"); // 0x0027edf8
extern "C" u32 __h18_call_0028ca7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028ca7c"); // 0x0028ca7c
extern "C" u32 __h18_call_0028cabc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdEffectTexture_func_0028cabc"); // 0x0028cabc
extern "C" u32 __h18_call_002a22a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a22a8"); // 0x002a22a8
extern "C" u32 __h18_call_002a3418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3418"); // 0x002a3418
extern "C" u32 __h18_call_002a8608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a8608"); // 0x002a8608
extern "C" u32 __h18_call_002adb34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002adb34"); // 0x002adb34
extern "C" u32 __h18_call_002b4eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4eb8"); // 0x002b4eb8
extern "C" u32 __h18_call_002b7354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7354"); // 0x002b7354
extern "C" u32 __h18_call_002b737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b737c"); // 0x002b737c
extern "C" u32 __h18_call_002b8070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8070"); // 0x002b8070
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002e708c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e708c"); // 0x002e708c
extern "C" u32 __h18_call_00356d08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356d08"); // 0x00356d08
extern "C" u32 __h18_call_00356e50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356e50"); // 0x00356e50



extern "C" u32 __h18_call_0010befc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010befc"); // 0x0010befc
extern "C" u32 __h18_call_0010c2d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010c2d4"); // 0x0010c2d4
extern "C" u32 __h18_call_0010f120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010f120"); // 0x0010f120
extern "C" u32 __h18_call_0010fb6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010fb6c"); // 0x0010fb6c
extern "C" u32 __h18_call_0010fb9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010fb9c"); // 0x0010fb9c
extern "C" u32 __h18_call_0010fe58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010fe58"); // 0x0010fe58
extern "C" u32 __h18_call_00110884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00110884"); // 0x00110884
extern "C" u32 __h18_call_001176e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001176e0"); // 0x001176e0
extern "C" u32 __h18_call_001244e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001244e8"); // 0x001244e8
extern "C" u32 __h18_call_001245f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001245f0"); // 0x001245f0
extern "C" u32 __h18_call_001312cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001312cc"); // 0x001312cc
extern "C" u32 __h18_call_0013fe34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013fe34"); // 0x0013fe34
extern "C" u32 __h18_call_00140778(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00140778"); // 0x00140778
extern "C" u32 __h18_call_001408ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001408ac"); // 0x001408ac
extern "C" u32 __h18_call_0015d568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d568"); // 0x0015d568
extern "C" u32 __h18_call_0015d5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d5b4"); // 0x0015d5b4
extern "C" u32 __h18_call_001e4190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e4190"); // 0x001e4190
extern "C" u32 __h18_call_001eb740(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001eb740"); // 0x001eb740
extern "C" u32 __h18_call_0020fe84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020fe84"); // 0x0020fe84
extern "C" u32 __h18_call_0023ace8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023ace8"); // 0x0023ace8
extern "C" u32 __h18_call_0023de58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023de58"); // 0x0023de58
extern "C" u32 __h18_call_00245e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00245e2c"); // 0x00245e2c
extern "C" u32 __h18_call_0025c110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c110"); // 0x0025c110
extern "C" u32 __h18_call_0025cd64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0025cd64"); // 0x0025cd64
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_002873f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002873f0"); // 0x002873f0
extern "C" u32 __h18_call_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8"); // 0x00291be8
extern "C" u32 __h18_call_0029226c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029226c"); // 0x0029226c
extern "C" u32 __h18_call_00293074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00293074"); // 0x00293074
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002950bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002950bc"); // 0x002950bc
extern "C" u32 __h18_call_00295208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295208"); // 0x00295208
extern "C" u32 __h18_call_002983dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002983dc"); // 0x002983dc
extern "C" u32 __h18_call_0029c950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c950"); // 0x0029c950
extern "C" u32 __h18_call_002a23fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a23fc"); // 0x002a23fc
extern "C" u32 __h18_call_002a2414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a2414"); // 0x002a2414
extern "C" u32 __h18_call_002a2b90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2b90"); // 0x002a2b90
extern "C" u32 __h18_call_002a2d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a2d50"); // 0x002a2d50
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002a6410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6410"); // 0x002a6410
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a84bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a84bc"); // 0x002a84bc
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002abb50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002abb50"); // 0x002abb50
extern "C" u32 __h18_call_002abbb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002abbb8"); // 0x002abbb8
extern "C" u32 __h18_call_002ac408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac408"); // 0x002ac408
extern "C" u32 __h18_call_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adf14"); // 0x002adf14
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002af624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af624"); // 0x002af624
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b2d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2d6c"); // 0x002b2d6c
extern "C" u32 __h18_call_002b4d78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b4d78"); // 0x002b4d78
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b7488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7488"); // 0x002b7488
extern "C" u32 __h18_call_002b77b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b77b8"); // 0x002b77b8
extern "C" u32 __h18_call_002b80d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b80d4"); // 0x002b80d4
extern "C" u32 __h18_call_002b8104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8104"); // 0x002b8104
extern "C" u32 __h18_call_002b8524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8524"); // 0x002b8524
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb0b4"); // 0x002bb0b4
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bf0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf0a8"); // 0x002bf0a8
extern "C" u32 __h18_call_002bf148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf148"); // 0x002bf148
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c23e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c23e4"); // 0x002c23e4
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c423c"); // 0x002c423c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c5094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5094"); // 0x002c5094
extern "C" u32 __h18_call_002c6bf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c6bf4"); // 0x002c6bf4
extern "C" u32 __h18_call_002d91a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d91a0"); // 0x002d91a0
extern "C" u32 __h18_call_00340328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00340328"); // 0x00340328
extern "C" u32 __h18_call_003522c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003522c8"); // 0x003522c8
extern "C" u32 __h18_call_00377004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377004"); // 0x00377004
extern "C" u32 __h18_call_0037b350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b350"); // 0x0037b350
extern "C" u32 __h18_call_0037bf28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bf28"); // 0x0037bf28
extern "C" u32 __h18_call_0037f770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f770"); // 0x0037f770
extern "C" u32 __h18_call_0038606c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0038606c"); // 0x0038606c
extern "C" u32 __h18_call_00387b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00387b44"); // 0x00387b44
extern "C" u32 __h18_call_00389c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389c2c"); // 0x00389c2c
extern "C" u32 __h18_call_003a6718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a6718"); // 0x003a6718
extern "C" u32 __h18_call_003d9e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003d9e10"); // 0x003d9e10


extern "C" u32 engine_func_002c15d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c15d8
extern "C" u32 engine_func_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c32f0
extern "C" u32 func_0011bb60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011bb60


// Batch 41 B: 100 fresh disjoint TODO functions, encoded byte-for-byte.

// DECOMP_FUNC(0x003c8224, 92)
extern "C" u32 __h18_lift_003c8224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c8224");
extern "C" u32 __h18_lift_003c8224(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0xb8u);
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x84u));
    r3 = 0x4398d0u;
    r0 = r4;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r2 = _cfg_rd32((r0 + 0x88u)); }
    r3 = _cfg_rd32(r3);
    if (N == V) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (N != V) { r1 = 0x1u; }
    _cfg_wr32((r0 + 0xa0u), r3);
    if (N != V) { r2 = r1; }
    r3 = 0x1c0u;
    r0 = __h18_call_00340328(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr16((r4 + 0xb4u), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0012f30c, 96)
extern "C" u32 __h18_lift_0012f30c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f30c");
extern "C" u32 __h18_lift_0012f30c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { _cfg_wr32((r5 + 0x4u), r1); }
    if (!Z) { goto L_0012f360; }
    goto L_0012f364;
L_0012f32c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { goto L_0012f364; }
L_0012f338:;
    r0 = (r5) + ((r4 << 4u));
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00140778(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0012f32c; }
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x54u), r1);
    _cfg_wr8((r5 + 0x55u), r0);
L_0012f360:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0012f364:;
    r1 = (~(0x80000000u));
    goto L_0012f338;
    return r0;
}

// DECOMP_FUNC(0x00144918, 96)
extern "C" u32 __h18_lift_00144918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00144918");
extern "C" u32 __h18_lift_00144918(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = r2;
    r0 = __h18_call_002b0188(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x10624dd3u;
    r1 = (~(0x7cu));
    r3 = _cfg_rd32((r2 + 0x4u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r4))); r12 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_rd32(r3);
    r12 = _cfg_asr32(r0, 6u);
    r0 = (r12) - (_cfg_asr32(r0, 31u));
    r0 = (r0) * (r1);
    r1 = r5;
    r0 = (r4) + ((r0 << 3u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r3) + ((r0 << 2u));
    return __h18_call_002a8d68(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00153208, 96)
extern "C" u32 __h18_lift_00153208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00153208");
extern "C" u32 __h18_lift_00153208(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x44u);
    r6 = r1;
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r5 = (r5) + ((r6 << 3u));
    r0 = _cfg_rd32((r5 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0015d568(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0015d5b4(r0, r1, r2, r3); }
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x34u), r0);
    r2 = r0;
    _cfg_wr32((r5 + 0x38u), r0);
    r0 = 0x4ead10u;
    r1 = r6;
    r0 = __h18_call_002a2d50(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001e1774, 96)
extern "C" u32 __h18_lift_001e1774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001e1774");
extern "C" u32 __h18_lift_001e1774(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x439c88u;
    r0 = __h18_call_00291be8(r0, r1, r2, r3);
    r4 = _cfg_rd32((r6 + 0x20u));
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = __h18_call_002873f0(r0, r1, r2, r3);
    r4 = (r4) + (0x7000u);
    r4 = (r4) + (0xe20u);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32(r4, r7);
    r0 = _cfg_rd32((r6 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e17c0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x20u), r7);
L_001e17c0:;
    r0 = _cfg_rd32((r5 + 0x54u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c9f7c, 96)
extern "C" u32 __h18_lift_002c9f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c9f7c");
extern "C" u32 __h18_lift_002c9f7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r5 = 0x435d00u;
    r4 = r0;
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9fb0; }
    r1 = r4;
    r0 = __h18_call_003d9e10(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x18u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x18u), r0);
L_002c9fb0:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x3cu));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x38u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0034cb1c, 96)
extern "C" u32 __h18_lift_0034cb1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034cb1c");
extern "C" u32 __h18_lift_0034cb1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x3u;
    _cfg_wr32((r0 + 0x2cu), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034cb70; }
    r1 = _cfg_rd32((r1 + 0x8u));
    r2 = 0x1u;
    r1 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0x1f6u), r2);
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x24u));
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = 0x0u;
    _cfg_wr8((r2 + 0x1f6u), r1);
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r2 + 0x8u));
    r2 = _cfg_rd32((r2 + 0x24u));
    r2 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr8((r2 + 0x1f6u), r1);
L_0034cb70:;
    r2 = 0x0u;
    r1 = r2;
    return __h18_call_0023ace8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0034df98, 96)
extern "C" u32 __h18_lift_0034df98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0034df98");
extern "C" u32 __h18_lift_0034df98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x10u));
    r4 = r0;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    s[8] = 0x3f000000u;
    { u32 _b = r4;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_rd32((r0 + 0x18u));
    s[1] = _cfg_rd32((r0 + 0x14u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[7] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[4]));
    s[6] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[0] = 0x0u;
    s[5] = s[0];
    s[4] = s[0];
    s[1] = s[0];
    return __h18_call_002b8070(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0037a2f4, 96)
extern "C" u32 __h18_lift_0037a2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037a2f4");
extern "C" u32 __h18_lift_0037a2f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x164u);
    r6 = r1;
    r7 = r2;
    _cfg_wr32(r0, r3);
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x8u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x184u));
    r3 = (r4) + (0x1000u);
    r2 = (r4) + (0xf4u);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x29u;
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = (r0) + (0x10u);
    r3 = (r3) + (0xd50u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r7);
    }
    r1 = r0;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b5124(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00395798, 96)
extern "C" u32 __h18_lift_00395798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00395798");
extern "C" u32 __h18_lift_00395798(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x68u));
    r1 = 0x421f64u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (Z) { goto L_003957c8; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x68u), r5);
L_003957c8:;
    r0 = _cfg_rd32((r4 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003957e8; }
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6cu));
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x6cu), r5);
L_003957e8:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003964d4, 96)
extern "C" u32 __h18_lift_003964d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003964d4");
extern "C" u32 __h18_lift_003964d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x68u));
    r1 = 0x421f64u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (Z) { goto L_00396504; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x68u), r5);
L_00396504:;
    r0 = _cfg_rd32((r4 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00396524; }
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6cu));
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x6cu), r5);
L_00396524:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00132830, 100)
extern "C" u32 __h18_lift_00132830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00132830");
extern "C" u32 __h18_lift_00132830(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = 0x4dad80u;
    r5 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x5u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00132874; }
    r2 = 0x1u;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002abbb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_002c5094(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002b77b8(r0, r1, r2, r3);
L_00132874:;
    r2 = 0x1u;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002abbb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002abb50(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001577e0, 100)
extern "C" u32 __h18_lift_001577e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001577e0");
extern "C" u32 __h18_lift_001577e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r6 = r2;
    r5 = (r0) + ((r4 << 4u));
    r1 = (r5) + (0x2cu);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { r1 = r4; }
    if (N != V) { r0 = __h18_call_002b4eb8(r0, r1, r2, r3); }
    r0 = (r5) + (0x24u);
    s[16] = 0x3f800000u;
    r1 = 0x0u;
    s[0] = s[16];
    r0 = __h18_call_002a22a8(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r4)));
    r4 = r0;
    r0 = __h18_call_002a3418(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = r6;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0015a01c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00157844, 100)
extern "C" u32 __h18_lift_00157844(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00157844");
extern "C" u32 __h18_lift_00157844(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r6 = r2;
    r5 = (r0) + ((r4 << 4u));
    r1 = (r5) + (0x2cu);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { r1 = r4; }
    if (N != V) { r0 = __h18_call_002b4eb8(r0, r1, r2, r3); }
    r0 = (r5) + (0x24u);
    s[16] = 0x3f800000u;
    r1 = 0x0u;
    s[0] = s[16];
    r0 = __h18_call_002a22a8(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r4)));
    r4 = r0;
    r0 = __h18_call_002a3418(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = r6;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0015a030(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c6c40, 100)
extern "C" u32 __h18_lift_002c6c40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c6c40");
extern "C" u32 __h18_lift_002c6c40(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c6bf4(r0, r1, r2, r3);
    r0 = _cfg_add_f(r0, 0x4u, N, Z, C, V);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00340674, 100)
extern "C" u32 __h18_lift_00340674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00340674");
extern "C" u32 __h18_lift_00340674(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = (r4) + (0x68u);
    r5 = _cfg_rd32((r0 + 0x70u));
    r6 = _cfg_rd32((r0 + 0x78u));
    r0 = (r0) + (0x5cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r6 = (r6) & ~(0xffu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r7 = (r2 << 16u);
    r2 = (r1) | ((r0 << 24u));
    r1 = (r7) | ((r3 << 8u));
    r3 = (r6) | (r12);
    r12 = (r5) | ((r0 << 24u));
    r0 = (r2) | (r1);
    r1 = (r1) | (r12);
    r2 = (r4) + (0x74u);
    _cfg_wr32((r4 + 0x7cu), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = 0x1u;
    r0 = __h18_call_0024ae90(r0, r1, r2, r3);
    r4 = (r4) + (0x74u);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002e23d0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0034cab8, 100)
extern "C" u32 __h18_lift_0034cab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034cab8");
extern "C" u32 __h18_lift_0034cab8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4u;
    _cfg_wr32((r0 + 0x2cu), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034cb10; }
    r1 = _cfg_rd32((r1 + 0x8u));
    r2 = 0x0u;
    r1 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0x1f6u), r2);
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x1u;
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8((r1 + 0x1f6u), r2);
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x0u;
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr8((r1 + 0x1f6u), r2);
L_0034cb10:;
    r2 = 0x1u;
    r1 = r2;
    return __h18_call_0023ace8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003961ec, 100)
extern "C" u32 __h18_lift_003961ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003961ec");
extern "C" u32 __h18_lift_003961ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x421f64u;
    r1 = _cfg_rd32((r0 + 0x68u));
    r5 = 0x0u;
    _cfg_wr32(r0, r2);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00396220; }
    r0 = _cfg_rd32(r1);
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x68u), r5);
L_00396220:;
    r0 = _cfg_rd32((r4 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00396240; }
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6cu));
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x6cu), r5);
L_00396240:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003a8e84, 100)
extern "C" u32 __h18_lift_003a8e84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a8e84");
extern "C" u32 __h18_lift_003a8e84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x590u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a8eac; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x590u), r0);
L_003a8eac:;
    r0 = (r4) + (0x96u);
    r0 = __h18_call_003aadf8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x5a4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00291c3c(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x22u;
    r0 = __h18_call_002a497c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0011a2ec, 104)
extern "C" u32 __h18_lift_0011a2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011a2ec");
extern "C" u32 __h18_lift_0011a2ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r6 = r2;
    r7 = r3;
    r0 = __h18_call_002b737c(r0, r1, r2, r3);
    r1 = 0x4729e0u;
    r0 = 0x4729e4u;
    r2 = (r4) | ((r5 << 8u));
    r2 = (r2) | ((r6 << 16u));
    r1 = _cfg_rd32(r1);
    r12 = _cfg_rd32(r0);
    r2 = (r2) | ((r7 << 24u));
    r3 = 0xf00c3u;
    _cfg_wr32((r1 + (r12 << 2u)), r2);
    r2 = _cfg_rd32(r0);
    r1 = (r1) + ((r2 << 2u));
    _cfg_wr32((r1 + 0x4u), r3);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x2u);
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b7354(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0011d04c, 104)
extern "C" u32 __h18_lift_0011d04c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011d04c");
extern "C" u32 __h18_lift_0011d04c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    r0 = 0x4e6c5cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r4 = 0x471a70u;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011d09c; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = __h18_call_00129b1c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0x40b5a4u;
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = 0x0u;
    _cfg_wr8(r4, r0);
    r0 = 0x4e6c5cu;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_0011d09c:;
    r0 = 0x4e6c5cu;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0014d4cc, 104)
extern "C" u32 __h18_lift_0014d4cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d4cc");
extern "C" u32 __h18_lift_0014d4cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd16((r0 + 0x10u));
    r12 = 0x7801u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = (r0) + (0x14u);
    r1 = r5;
    if (Z || (N != V)) { goto L_0014d514; }
L_0014d4ec:;
    r4 = (r1) + ((r1 << 1u));
    r4 = (r2) + ((r4 << 2u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (!Z) { goto L_0014d520; }
    r1 = (r1) + ((r1 << 1u));
    r1 = _cfg_add_f(r2, (r1 << 2u), N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r5 = (r1) + (r0); }
L_0014d514:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_0014d520:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0014d4ec; }
    goto L_0014d514;
    return r0;
}

// DECOMP_FUNC(0x0014d5a0, 104)
extern "C" u32 __h18_lift_0014d5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d5a0");
extern "C" u32 __h18_lift_0014d5a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd16((r0 + 0x10u));
    r12 = 0x7802u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = (r0) + (0x14u);
    r1 = r5;
    if (Z || (N != V)) { goto L_0014d5e8; }
L_0014d5c0:;
    r4 = (r1) + ((r1 << 1u));
    r4 = (r2) + ((r4 << 2u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (!Z) { goto L_0014d5f4; }
    r1 = (r1) + ((r1 << 1u));
    r1 = _cfg_add_f(r2, (r1 << 2u), N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r5 = (r1) + (r0); }
L_0014d5e8:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_0014d5f4:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0014d5c0; }
    goto L_0014d5e8;
    return r0;
}

// DECOMP_FUNC(0x001c07ec, 104)
extern "C" u32 __h18_lift_001c07ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c07ec");
extern "C" u32 __h18_lift_001c07ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[17] = s[0];
    s[18] = s[1];
    s[19] = s[2];
    s[20] = s[3];
    s[16] = s[4];
    r0 = __h18_call_002b8524(r0, r1, r2, r3);
    s[4] = 0x0u;
    r3 = (~(0x0u));
    s[8] = s[16];
    s[7] = s[4];
    s[6] = s[4];
    s[5] = s[4];
    s[3] = s[20];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = r3;
    r1 = r3;
    r0 = r3;
    r0 = __h18_call_002b8104(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002b80d4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002e05d8, 104)
extern "C" u32 __h18_lift_002e05d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e05d8");
extern "C" u32 __h18_lift_002e05d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x434260u;
    r5 = r0;
    r4 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e062c; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e060c; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r6);
L_002e060c:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e0620; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
L_002e0620:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r7, r6);
L_002e062c:;
    r0 = _cfg_rd32((r5 + 0x48u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00316e44, 104)
extern "C" u32 __h18_lift_00316e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00316e44");
extern "C" u32 __h18_lift_00316e44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x49f91cu;
    r0 = _cfg_rd8s((r0 + 0x2eu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00316e6c; case 1u: goto L_00316e74; case 2u: goto L_00316e7c; case 3u: goto L_00316e84; case 4u: goto L_00316e8c; default: break; } }
    return r0;
L_00316e6c:;
    r0 = 0x1000207u;
    return __h18_call_002b91c4(r0, r1, r2, r3);
L_00316e74:;
    r0 = 0x100020cu;
    return __h18_call_002b91c4(r0, r1, r2, r3);
L_00316e7c:;
    r0 = 0x1000211u;
    return __h18_call_002b91c4(r0, r1, r2, r3);
L_00316e84:;
    r0 = 0x1000216u;
    return __h18_call_002b91c4(r0, r1, r2, r3);
L_00316e8c:;
    r0 = 0x1000225u;
    return __h18_call_002b91c4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00343b1c, 104)
extern "C" u32 __h18_lift_00343b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00343b1c");
extern "C" u32 __h18_lift_00343b1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x4203e0u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (Z) { goto L_00343b44; }
    r0 = __h18_call_0023d188(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r5);
L_00343b44:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00343b58; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r5);
L_00343b58:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00343b74; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_00343b74:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00347cc0, 104)
extern "C" u32 __h18_lift_00347cc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00347cc0");
extern "C" u32 __h18_lift_00347cc0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x4203e0u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (Z) { goto L_00347ce8; }
    r0 = __h18_call_0023d188(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r5);
L_00347ce8:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00347cfc; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r5);
L_00347cfc:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00347d18; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_00347d18:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0035661c, 104)
extern "C" u32 __h18_lift_0035661c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035661c");
extern "C" u32 __h18_lift_0035661c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035663c; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_00356e50(r0, r1, r2, r3);
L_0035663c:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r6 = 0x4d4394u;
    r4 = (r6) + (0x30u);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x24u));
    _cfg_wr32(r5, r0);
    _cfg_wr32((r6 + 0x24u), r5);
    r0 = _cfg_rd32((r6 + 0x2cu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r6 + 0x2cu), r0);
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001376c4, 108)
extern "C" u32 __h18_lift_001376c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001376c4");
extern "C" u32 __h18_lift_001376c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0xcu);
    r4 = r1;
    r6 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r2 = _cfg_rd32(r4);
    r1 = r4;
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x8u), r0); }
    if (Z) { goto L_00137714; }
    r2 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r2 + 0x4u)); }
    if (Z) { _cfg_wr32((r5 + 0x8u), r2); }
    { u32 _a = r1; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(r3, r2);
    { u32 _a = r1; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r2 + 0x4u), r3);
L_00137714:;
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r1 + 0xcu), r0);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00148388, 108)
extern "C" u32 __h18_lift_00148388(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("camp_func_00148388");
extern "C" u32 __h18_lift_00148388(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = (r0) & (0xffu);
    _cfg_wr32((r4 + 0x24u), r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    _cfg_wr32((r4 + 0x14u), r1);
    r0 = r2;
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = (r3) - (r0);
    if (Z) { goto L_001483c0; }
    r2 = 0x4765e4u;
    r2 = _cfg_rd32(r2);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
L_001483c0:;
    r5 = 0x4ef9c0u;
    r1 = r4;
    r0 = (r5) + (0x0u);
    r0 = __h18_call_00150048(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0) + (0x18u); }
    r0 = r5;
    r1 = (r5) + (0x4u);
    r2 = (r4) + (0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bf774(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001532a0, 108)
extern "C" u32 __h18_lift_001532a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001532a0");
extern "C" u32 __h18_lift_001532a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r3;
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = (r5) + ((r6 << 2u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x14u), r7);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x8u), r8);
    if (Z) { goto L_001532e8; }
    r0 = 0x4e6f64u;
    r2 = 0x1u;
    r1 = r6;
    r0 = __h18_call_002a8608(r0, r1, r2, r3);
    goto L_001532fc;
L_001532e8:;
    r0 = (r5) + (r6);
    r1 = r6;
    r2 = _cfg_rd8s((r0 + 0x30u));
    r0 = 0x4e6f64u;
    r0 = __h18_call_002a8608(r0, r1, r2, r3);
L_001532fc:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001e1628, 108)
extern "C" u32 __h18_lift_001e1628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001e1628");
extern "C" u32 __h18_lift_001e1628(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r1);
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001e1654; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
L_001e1650:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001e1654:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { goto L_001e1650; }
    r0 = r2;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r6 + 0x10u));
    r0 = _cfg_rd16s((r0 + 0x10u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001e1650; }
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0025cd64(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0030269c, 108)
extern "C" u32 __h18_lift_0030269c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030269c");
extern "C" u32 __h18_lift_0030269c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r0 = __h18_call_0028ca7c(r0, r1, r2, r3);
    r1 = (r0) + (0x14u);
    s[2] = 0x3f000000u;
    s[3] = 0x3d800000u;
    r5 = r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = (r4) + (0x54u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = _cfg_rd32((r4 + 0x50u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    _cfg_wr32((r1 + 0xb4u), r5);
    r0 = __h18_call_00269758(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c0a6c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0030ee5c, 108)
extern "C" u32 __h18_lift_0030ee5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030ee5c");
extern "C" u32 __h18_lift_0030ee5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r0 = __h18_call_0028cabc(r0, r1, r2, r3);
    r1 = (r0) + (0x14u);
    s[2] = 0x3f000000u;
    s[3] = 0x3d800000u;
    r5 = r0;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = (r4) + (0x54u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = _cfg_rd32((r4 + 0x50u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    _cfg_wr32((r1 + 0xb4u), r5);
    r0 = __h18_call_00269758(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c0a6c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0031ebf4, 108)
extern "C" u32 __h18_lift_0031ebf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0031ebf4");
extern "C" u32 __h18_lift_0031ebf4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44ea80u;
    r0 = _cfg_rd32((r4 + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00250368(r0, r1, r2, r3); }
    r0 = (0x31ec10u) + (0x48u);
    r0 = __h18_call_0025036c(r0, r1, r2, r3);
    r2 = 0xc8u;
    r1 = 0xc2u;
    _cfg_wr32((r4 + 0x44u), r0);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((r4 + 0x44u));
    r1 = 0x9u;
    _cfg_wr32((r0 + 0x14u), r1);
    r0 = 0x44f858u;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_00246a4c(r0, r1, r2, r3);
    r1 = (r0) + (0x9cu);
    r0 = _cfg_rd32((r4 + 0x44u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002e708c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0039cb84, 108)
extern "C" u32 __h18_lift_0039cb84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039cb84");
extern "C" u32 __h18_lift_0039cb84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r12 = 0x1u;
    r1 = 0x0u;
    _cfg_wr8((r0 + 0xa85u), r12);
    r2 = (r0) + (0x400u);
    _cfg_wr8((r0 + 0xa84u), r1);
    _cfg_wr8((r0 + 0xa86u), r1);
    r2 = (r2) + (0x1f8u);
    r3 = 0x15u;
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r0) + (0x800u);
    r3 = 0x1cu;
    r0 = (r0) + (0x288u);
    r2 = 0x111au;
    s[0] = 0x3f800000u;
    r1 = r3;
    r4 = r0;
    r0 = __h18_call_002bf0a8(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x0u;
    r1 = 0x5u;
    return __h18_call_002bdac0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003df7fc, 108)
extern "C" u32 __h18_lift_003df7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003df7fc");
extern "C" u32 __h18_lift_003df7fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = (sp) + (0x20u);
    r5 = r2;
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r1 = (r0) | (r12); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003df834; }
    sp = (sp) + (0x10u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0xe0a13882u;
    return __h18_call_002bad80(r0, r1, r2, r3);
L_003df834:;
    r1 = r3;
    r3 = (r6) + (0x1u);
    _cfg_wr32((sp + 0x8u), r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = 0x1u;
    r0 = r5;
    r0 = __h18_call_003522c8(r0, r1, r2, r3);
    r1 = r0;
    sp = (sp) + (0x10u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bad80(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00104df8, 112)
extern "C" u32 __h18_lift_00104df8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00104df8");
extern "C" u32 __h18_lift_00104df8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4e1f68u;
    r0 = __h18_call_001176e0(r0, r1, r2, r3);
    r0 = __h18_call_0010c2d4(r0, r1, r2, r3);
    r0 = 0x4e3138u;
    r1 = 0x0u;
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr8((r0 + 0x19u), r1);
    _cfg_wr8((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0x1au), r1);
    r0 = __h18_call_0010befc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x464u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = __h18_call_00110884(r0, r1, r2, r3);
    r0 = __h18_call_0010fe58(r0, r1, r2, r3);
    r0 = __h18_call_0010fb6c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0010fb9c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0013bef4, 112)
extern "C" u32 __h18_lift_0013bef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013bef4");
extern "C" u32 __h18_lift_0013bef4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(r0, r5);
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr16((r0 + 0x8u), r5);
    r4 = r0;
    _cfg_wr16((r0 + 0xau), r5);
    r1 = 0xed8u;
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xee4u), r0);
    r0 = (r4) + (0xe00u);
    _cfg_wr8((r4 + 0xee5u), r5);
    r1 = 0x89u;
    r0 = (r0) + (0xe7u);
    _cfg_wr8((r4 + 0xee6u), r5);
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r2 = 0xf74u;
    r1 = (~(0x0u));
    _cfg_wr32((r4 + 0xf70u), r1);
    r0 = (r4) + (0xf00u);
    _cfg_wr16((r2 + r4), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r0) + (0x76u);
    return __h18_call_002a84bc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00155bd8, 112)
extern "C" u32 __h18_lift_00155bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155bd8");
extern "C" u32 __h18_lift_00155bd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0xcu);
    r4 = r1;
    r5 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { _cfg_wr32((r6 + 0x8u), r0); }
    if (Z) { goto L_00155c2c; }
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = r4;
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { _cfg_wr32((r6 + 0x8u), r1); }
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r2);
    _cfg_wr32(r1, r2);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r1 + 0x4u), r2);
L_00155c2c:;
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c607c, 112)
extern "C" s32 script_vm_func_002c607c(const char* nptr, char** endptr, s32 base) {
    const u8* const* ctype = reinterpret_cast<const u8* const* (*)()>(0x002c6c40u)(); // ARM blx #0x2c6c40
    const char* s = nptr;
    u8 c;
    do {
        c = static_cast<u8>(*s++);
    } while (c != 0u && ((*ctype)[c] & 0x01u) != 0u);
    bool neg = false;
    if (c == '-') {
        neg = true;
    } else if (c != '+') {
        --s;
    }
    u32 val = reinterpret_cast<u32 (*)(const char*, char**, s32)>(0x00100d1du)(s, endptr, base); // Thumb bl #0x100d1c
    if (endptr != nullptr && *endptr == s) {
        *endptr = const_cast<char*>(nptr);
    }
    if (neg) {
        s32 sv = -static_cast<s32>(val);
        if (sv > 0) {
            *reinterpret_cast<s32* (*)()>(0x002c6840u)() = 2; // ERANGE
            return static_cast<s32>(0x80000000u);
        }
        return sv;
    }
    s32 sv = static_cast<s32>(val);
    if (sv < 0) {
        *reinterpret_cast<s32* (*)()>(0x002c6840u)() = 2; // ERANGE
        return 0x7fffffff;
    }
    return sv;
}

// DECOMP_FUNC(0x002c60ec, 112)
extern "C" u32 __h18_lift_002c60ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c60ec");
extern "C" u32 __h18_lift_002c60ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r5;
    r4 = r5;
L_002c60fc:;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002c613c; }
    r0 = _cfg_rd8((r0 + 0x7u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_002c613c; }
    r6 = ((r4) & 0xFFFFu);
    r5 = (r5) + (0x1u);
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r6 << 2u));
    r0 = _cfg_rd8((r0 + 0x200u));
    r0 = (r0) & (0x8u);
    r0 = (((r0 >> 3u)) >= 32u ? 0u : ((r0) >> (((r0 >> 3u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r7 = (r7) + (0x1u); }
L_002c613c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x190u, N, Z, C, V);
    if (N != V) { goto L_002c60fc; }
    r0 = 0x64u;
    r1 = r5;
    r0 = (r7) * (r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r0;
    return r0;
}

// DECOMP_FUNC(0x002d47c8, 112)
extern "C" u32 __h18_lift_002d47c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d47c8");
extern "C" u32 __h18_lift_002d47c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = 0x447e88u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x18u);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N == V) { goto L_002d4834; }
    r0 = __h18_call_00280bf8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[1] = 0x3eaaaaabu;
    s[2] = 0x3e2aaaabu;
    s[3] = _cfg_rd32((r0 + 0x28u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[3] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x24u), s[0]);
L_002d4834:;
    r1 = _cfg_rd32(r4);
    return __h18_call_002d4838(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0033a16c, 112)
extern "C" u32 __h18_lift_0033a16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033a16c");
extern "C" u32 __h18_lift_0033a16c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x4000u);
    r0 = _cfg_rd32((r4 + 0x394u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033a1a4; }
    r0 = __h18_call_00288990(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x394u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033a19c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0033a19c:;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x394u), r1);
L_0033a1a4:;
    r1 = r5;
    r0 = 0x100u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033a1c8; }
    r0 = __h18_call_00294a98(r0, r1, r2, r3);
    r1 = 0x420420u;
    _cfg_wr32(r0, r1);
L_0033a1c8:;
    _cfg_wr32((r4 + 0x394u), r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x7u;
    return __h18_call_00294a64(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003563e4, 112)
extern "C" u32 __h18_lift_003563e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003563e4");
extern "C" u32 __h18_lift_003563e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035640c; }
    r0 = r5;
    r0 = __h18_call_00239c50(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_00356d08(r0, r1, r2, r3);
L_0035640c:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x30u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r6 = 0x4d4358u;
    r4 = (r6) + (0x30u);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x24u));
    _cfg_wr32(r5, r0);
    _cfg_wr32((r6 + 0x24u), r5);
    r0 = _cfg_rd32((r6 + 0x2cu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r6 + 0x2cu), r0);
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0037f910, 112)
extern "C" u32 __h18_lift_0037f910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f910");
extern "C" u32 __h18_lift_0037f910(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    _cfg_wr8((r5 + 0xfu), r0);
    r0 = r5;
    r0 = __h18_call_0037f770(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f948; }
    r0 = __h18_call_002a2414(r0, r1, r2, r3);
    r1 = (r5) + (0x44u);
    r0 = __h18_call_002a23fc(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0xcu), r0);
L_0037f948:;
    r4 = 0x0u;
L_0037f94c:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x130u);
    r0 = __h18_call_0037b350(r0, r1, r2, r3);
    r0 = (r5) + ((r4 << 4u));
    r0 = (r0) + (0xf0u);
    r0 = __h18_call_0037bf28(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!C) { goto L_0037f94c; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c423c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00105b38, 116)
extern "C" u32 __h18_lift_00105b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00105b38");
extern "C" u32 __h18_lift_00105b38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x139cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00105b90; }
    r0 = (r0) + (0x4a0u);
    r0 = __h18_call_002c23e4(r0, r1, r2, r3);
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x2fcu);
    r0 = __h18_call_002c23e4(r0, r1, r2, r3);
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x108u);
    r0 = __h18_call_002c23e4(r0, r1, r2, r3);
    r0 = (r0) - (0x1000u);
    r0 = (r0) - (0xa4u);
    r1 = (r0) + (0x1000u);
    s[0] = 0x3f800000u;
    r1 = (r1) + (0x1ccu);
    _cfg_wr32(r1, s[0]);
    _cfg_wr32((r1 + 0x4u), s[0]);
    _cfg_wr32((r1 + 0x8u), s[0]);
    _cfg_wr32((r1 + 0xcu), s[0]);
L_00105b90:;
    r1 = 0x44ea00u;
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0010f120(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0016c6d0, 116)
extern "C" u32 __h18_lift_0016c6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c6d0");
extern "C" u32 __h18_lift_0016c6d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 26u);
    r5 = (0x16c6dcu) - (0x158u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x16c6e4u) - (0xf8u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0016e468(r0, r1, r2, r3); }
    r6 = (0x16c6fcu) - (0x138u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_0016c5f8(r0, r1, r2, r3); case 1u: return __h18_call_0016c620(r0, r1, r2, r3); case 2u: return __h18_call_0016c638(r0, r1, r2, r3); case 3u: return __h18_call_0016c650(r0, r1, r2, r3); case 4u: return __h18_call_0016c668(r0, r1, r2, r3); case 5u: return __h18_call_0016c680(r0, r1, r2, r3); case 6u: return __h18_call_0016dd04(r0, r1, r2, r3); case 7u: return __h18_call_0016ddc8(r0, r1, r2, r3); case 8u: return __h18_call_0016c698(r0, r1, r2, r3); case 9u: return __h18_call_0016c6b4(r0, r1, r2, r3); default: break; }
    if (Z) { r5 = (r0) & (_cfg_asr32(r12, ((r10 & 0xFFu) >= 32u ? 31u : (r10 & 0xFFu)))); }
    if (Z) { _cfg_wr16(r0, r5); r0 = (r0 - r0); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r8, 22u)); }
    if (Z) { r5 = (r0) & ((r4 << 24u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r4, 25u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r8, 26u)); }
    if (Z) { r5 = (r0) & ((r8 >> 28u)); }
    if (Z) { r5 = (r0) & ((r4 >> 29u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r0, (r10 & 0xFFu))); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r0, 21u)); }
    if (Z) { r0 = (r0) * (r11); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r0, 24u)); }
    if (Z) { r5 = (r0) & ((r4 << 26u)); }
    if (Z) { r0 = (r12) * (sp); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r8, 28u)); }
    if (Z) { { u32 _a = r0; u32 _wb = (r0 - r4); r5 = _cfg_rd32(_a); r6 = _cfg_rd32(_a + 4u); r0 = _wb; } }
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
    r3 = (0x16c7acu) - (0x35cu);
    lr = (0x16c7b0u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_001719b8(r0, r1, r2, r3); case 1u: return __h18_call_00171a3c(r0, r1, r2, r3); case 2u: return __h18_call_00171b44(r0, r1, r2, r3); case 3u: return __h18_call_00171c20(r0, r1, r2, r3); case 4u: return __h18_call_00171d70(r0, r1, r2, r3); case 5u: return __h18_call_00171e44(r0, r1, r2, r3); case 6u: return __h18_call_00171f84(r0, r1, r2, r3); case 7u: return __h18_call_00172050(r0, r1, r2, r3); case 8u: return __h18_call_001719d4(r0, r1, r2, r3); case 9u: return __h18_call_00171a7c(r0, r1, r2, r3); case 10u: return __h18_call_00171b78(r0, r1, r2, r3); case 11u: return __h18_call_00171c74(r0, r1, r2, r3); case 12u: return __h18_call_00171da0(r0, r1, r2, r3); case 13u: return __h18_call_00171e94(r0, r1, r2, r3); case 14u: return __h18_call_00171fb4(r0, r1, r2, r3); case 15u: return __h18_call_00172094(r0, r1, r2, r3); default: break; }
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
    r3 = (0x16c7ecu) - (0xe8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x7u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 3u));
    lr = (0x16c808u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00172160(r0, r1, r2, r3); case 1u: return __h18_call_001721b4(r0, r1, r2, r3); case 2u: return __h18_call_0017226c(r0, r1, r2, r3); case 3u: return __h18_call_00172308(r0, r1, r2, r3); case 4u: return __h18_call_001723e8(r0, r1, r2, r3); case 5u: return __h18_call_0017246c(r0, r1, r2, r3); case 6u: return __h18_call_0017252c(r0, r1, r2, r3); case 7u: return __h18_call_001725a8(r0, r1, r2, r3); case 8u: return __h18_call_00172174(r0, r1, r2, r3); case 9u: return __h18_call_001721e4(r0, r1, r2, r3); case 10u: return __h18_call_00172294(r0, r1, r2, r3); case 11u: return __h18_call_00172344(r0, r1, r2, r3); case 12u: return __h18_call_00172408(r0, r1, r2, r3); case 13u: return __h18_call_001724a0(r0, r1, r2, r3); case 14u: return __h18_call_0017254c(r0, r1, r2, r3); case 15u: return __h18_call_001725d8(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x200u);
    r1 = (r1) - ((r2 << 10u));
    r1 = (r1) + (0x200u);
    r3 = (0x16c82cu) - (0x128u);
    lr = (0x16c830u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00172160(r0, r1, r2, r3); case 1u: return __h18_call_001721b4(r0, r1, r2, r3); case 2u: return __h18_call_0017226c(r0, r1, r2, r3); case 3u: return __h18_call_00172308(r0, r1, r2, r3); case 4u: return __h18_call_001723e8(r0, r1, r2, r3); case 5u: return __h18_call_0017246c(r0, r1, r2, r3); case 6u: return __h18_call_0017252c(r0, r1, r2, r3); case 7u: return __h18_call_001725a8(r0, r1, r2, r3); case 8u: return __h18_call_00172174(r0, r1, r2, r3); case 9u: return __h18_call_001721e4(r0, r1, r2, r3); case 10u: return __h18_call_00172294(r0, r1, r2, r3); case 11u: return __h18_call_00172344(r0, r1, r2, r3); case 12u: return __h18_call_00172408(r0, r1, r2, r3); case 13u: return __h18_call_001724a0(r0, r1, r2, r3); case 14u: return __h18_call_0017254c(r0, r1, r2, r3); case 15u: return __h18_call_001725d8(r0, r1, r2, r3); default: break; }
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
    return r0;
}

// DECOMP_FUNC(0x00172cd0, 116)
extern "C" u32 __h18_lift_00172cd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172cd0");
extern "C" u32 __h18_lift_00172cd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 26u);
    r5 = (0x172cdcu) - (0x158u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x172ce4u) - (0xf8u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_00174a68(r0, r1, r2, r3); }
    r6 = (0x172cfcu) - (0x138u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_00172bf8(r0, r1, r2, r3); case 1u: return __h18_call_00172c20(r0, r1, r2, r3); case 2u: return __h18_call_00172c38(r0, r1, r2, r3); case 3u: return __h18_call_00172c50(r0, r1, r2, r3); case 4u: return __h18_call_00172c68(r0, r1, r2, r3); case 5u: return __h18_call_00172c80(r0, r1, r2, r3); case 6u: return __h18_call_00174304(r0, r1, r2, r3); case 7u: return __h18_call_001743c8(r0, r1, r2, r3); case 8u: return __h18_call_00172c98(r0, r1, r2, r3); case 9u: return __h18_call_00172cb4(r0, r1, r2, r3); default: break; }
    if (Z) { r5 = (r0) & (_cfg_asr32(r12, ((r10 & 0xFFu) >= 32u ? 31u : (r10 & 0xFFu)))); }
    if (Z) { _cfg_wr16(r0, r5); r0 = (r0 - r0); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r8, 22u)); }
    if (Z) { r5 = (r0) & ((r4 << 24u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r4, 25u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r8, 26u)); }
    if (Z) { r5 = (r0) & ((r8 >> 28u)); }
    if (Z) { r5 = (r0) & ((r4 >> 29u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r0, (r10 & 0xFFu))); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r0, 21u)); }
    if (Z) { r0 = (r0) * (r11); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r0, 24u)); }
    if (Z) { r5 = (r0) & ((r4 << 26u)); }
    if (Z) { r0 = (r12) * (sp); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r8, 28u)); }
    if (Z) { { u32 _a = r0; u32 _wb = (r0 - r4); r5 = _cfg_rd32(_a); r6 = _cfg_rd32(_a + 4u); r0 = _wb; } }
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
    r3 = (0x172dacu) - (0x35cu);
    lr = (0x172db0u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_00177fb8(r0, r1, r2, r3); case 1u: return __h18_call_0017803c(r0, r1, r2, r3); case 2u: return __h18_call_00178144(r0, r1, r2, r3); case 3u: return __h18_call_00178220(r0, r1, r2, r3); case 4u: return __h18_call_00178370(r0, r1, r2, r3); case 5u: return __h18_call_00178444(r0, r1, r2, r3); case 6u: return __h18_call_00178584(r0, r1, r2, r3); case 7u: return __h18_call_00178650(r0, r1, r2, r3); case 8u: return __h18_call_00177fd4(r0, r1, r2, r3); case 9u: return __h18_call_0017807c(r0, r1, r2, r3); case 10u: return __h18_call_00178178(r0, r1, r2, r3); case 11u: return __h18_call_00178274(r0, r1, r2, r3); case 12u: return __h18_call_001783a0(r0, r1, r2, r3); case 13u: return __h18_call_00178494(r0, r1, r2, r3); case 14u: return __h18_call_001785b4(r0, r1, r2, r3); case 15u: return __h18_call_00178694(r0, r1, r2, r3); default: break; }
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
    r3 = (0x172decu) - (0xe8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x7u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 3u));
    lr = (0x172e08u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00178760(r0, r1, r2, r3); case 1u: return __h18_call_001787b4(r0, r1, r2, r3); case 2u: return __h18_call_0017886c(r0, r1, r2, r3); case 3u: return __h18_call_00178908(r0, r1, r2, r3); case 4u: return __h18_call_001789e8(r0, r1, r2, r3); case 5u: return __h18_call_00178a6c(r0, r1, r2, r3); case 6u: return __h18_call_00178b2c(r0, r1, r2, r3); case 7u: return __h18_call_00178ba8(r0, r1, r2, r3); case 8u: return __h18_call_00178774(r0, r1, r2, r3); case 9u: return __h18_call_001787e4(r0, r1, r2, r3); case 10u: return __h18_call_00178894(r0, r1, r2, r3); case 11u: return __h18_call_00178944(r0, r1, r2, r3); case 12u: return __h18_call_00178a08(r0, r1, r2, r3); case 13u: return __h18_call_00178aa0(r0, r1, r2, r3); case 14u: return __h18_call_00178b4c(r0, r1, r2, r3); case 15u: return __h18_call_00178bd8(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x80u);
    r1 = (r1) - ((r2 << 8u));
    r1 = (r1) + (0x80u);
    r3 = (0x172e2cu) - (0x128u);
    lr = (0x172e30u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00178760(r0, r1, r2, r3); case 1u: return __h18_call_001787b4(r0, r1, r2, r3); case 2u: return __h18_call_0017886c(r0, r1, r2, r3); case 3u: return __h18_call_00178908(r0, r1, r2, r3); case 4u: return __h18_call_001789e8(r0, r1, r2, r3); case 5u: return __h18_call_00178a6c(r0, r1, r2, r3); case 6u: return __h18_call_00178b2c(r0, r1, r2, r3); case 7u: return __h18_call_00178ba8(r0, r1, r2, r3); case 8u: return __h18_call_00178774(r0, r1, r2, r3); case 9u: return __h18_call_001787e4(r0, r1, r2, r3); case 10u: return __h18_call_00178894(r0, r1, r2, r3); case 11u: return __h18_call_00178944(r0, r1, r2, r3); case 12u: return __h18_call_00178a08(r0, r1, r2, r3); case 13u: return __h18_call_00178aa0(r0, r1, r2, r3); case 14u: return __h18_call_00178b4c(r0, r1, r2, r3); case 15u: return __h18_call_00178bd8(r0, r1, r2, r3); default: break; }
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
    return r0;
}

// DECOMP_FUNC(0x001792d0, 116)
extern "C" u32 __h18_lift_001792d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001792d0");
extern "C" u32 __h18_lift_001792d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 26u);
    r5 = (0x1792dcu) - (0x158u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x1792e4u) - (0xf8u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0017b068(r0, r1, r2, r3); }
    r6 = (0x1792fcu) - (0x138u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_001791f8(r0, r1, r2, r3); case 1u: return __h18_call_00179220(r0, r1, r2, r3); case 2u: return __h18_call_00179238(r0, r1, r2, r3); case 3u: return __h18_call_00179250(r0, r1, r2, r3); case 4u: return __h18_call_00179268(r0, r1, r2, r3); case 5u: return __h18_call_00179280(r0, r1, r2, r3); case 6u: return __h18_call_0017a904(r0, r1, r2, r3); case 7u: return __h18_call_0017a9c8(r0, r1, r2, r3); case 8u: return __h18_call_00179298(r0, r1, r2, r3); case 9u: return __h18_call_001792b4(r0, r1, r2, r3); default: break; }
    if (Z) { r5 = (r0) & (_cfg_asr32(r12, ((r10 & 0xFFu) >= 32u ? 31u : (r10 & 0xFFu)))); }
    if (Z) { _cfg_wr16(r0, r5); r0 = (r0 - r0); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r8, 22u)); }
    if (Z) { r5 = (r0) & ((r4 << 24u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r4, 25u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r8, 26u)); }
    if (Z) { r5 = (r0) & ((r8 >> 28u)); }
    if (Z) { r5 = (r0) & ((r4 >> 29u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r0, (r10 & 0xFFu))); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r0, 21u)); }
    if (Z) { r0 = (r0) * (r11); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r0, 24u)); }
    if (Z) { r5 = (r0) & ((r4 << 26u)); }
    if (Z) { r0 = (r12) * (sp); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r8, 28u)); }
    if (Z) { { u32 _a = r0; u32 _wb = (r0 - r4); r5 = _cfg_rd32(_a); r6 = _cfg_rd32(_a + 4u); r0 = _wb; } }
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
    r3 = (0x1793acu) - (0x35cu);
    lr = (0x1793b0u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_0017e5b8(r0, r1, r2, r3); case 1u: return __h18_call_0017e63c(r0, r1, r2, r3); case 2u: return __h18_call_0017e744(r0, r1, r2, r3); case 3u: return __h18_call_0017e820(r0, r1, r2, r3); case 4u: return __h18_call_0017e970(r0, r1, r2, r3); case 5u: return __h18_call_0017ea44(r0, r1, r2, r3); case 6u: return __h18_call_0017eb84(r0, r1, r2, r3); case 7u: return __h18_call_0017ec50(r0, r1, r2, r3); case 8u: return __h18_call_0017e5d4(r0, r1, r2, r3); case 9u: return __h18_call_0017e67c(r0, r1, r2, r3); case 10u: return __h18_call_0017e778(r0, r1, r2, r3); case 11u: return __h18_call_0017e874(r0, r1, r2, r3); case 12u: return __h18_call_0017e9a0(r0, r1, r2, r3); case 13u: return __h18_call_0017ea94(r0, r1, r2, r3); case 14u: return __h18_call_0017ebb4(r0, r1, r2, r3); case 15u: return __h18_call_0017ec94(r0, r1, r2, r3); default: break; }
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
    r3 = (0x1793ecu) - (0xe8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x7u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 3u));
    lr = (0x179408u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_0017ed60(r0, r1, r2, r3); case 1u: return __h18_call_0017edb4(r0, r1, r2, r3); case 2u: return __h18_call_0017ee6c(r0, r1, r2, r3); case 3u: return __h18_call_0017ef08(r0, r1, r2, r3); case 4u: return __h18_call_0017efe8(r0, r1, r2, r3); case 5u: return __h18_call_0017f06c(r0, r1, r2, r3); case 6u: return __h18_call_0017f12c(r0, r1, r2, r3); case 7u: return __h18_call_0017f1a8(r0, r1, r2, r3); case 8u: return __h18_call_0017ed74(r0, r1, r2, r3); case 9u: return __h18_call_0017ede4(r0, r1, r2, r3); case 10u: return __h18_call_0017ee94(r0, r1, r2, r3); case 11u: return __h18_call_0017ef44(r0, r1, r2, r3); case 12u: return __h18_call_0017f008(r0, r1, r2, r3); case 13u: return __h18_call_0017f0a0(r0, r1, r2, r3); case 14u: return __h18_call_0017f14c(r0, r1, r2, r3); case 15u: return __h18_call_0017f1d8(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x100u);
    r1 = (r1) - ((r2 << 9u));
    r1 = (r1) + (0x100u);
    r3 = (0x17942cu) - (0x128u);
    lr = (0x179430u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_0017ed60(r0, r1, r2, r3); case 1u: return __h18_call_0017edb4(r0, r1, r2, r3); case 2u: return __h18_call_0017ee6c(r0, r1, r2, r3); case 3u: return __h18_call_0017ef08(r0, r1, r2, r3); case 4u: return __h18_call_0017efe8(r0, r1, r2, r3); case 5u: return __h18_call_0017f06c(r0, r1, r2, r3); case 6u: return __h18_call_0017f12c(r0, r1, r2, r3); case 7u: return __h18_call_0017f1a8(r0, r1, r2, r3); case 8u: return __h18_call_0017ed74(r0, r1, r2, r3); case 9u: return __h18_call_0017ede4(r0, r1, r2, r3); case 10u: return __h18_call_0017ee94(r0, r1, r2, r3); case 11u: return __h18_call_0017ef44(r0, r1, r2, r3); case 12u: return __h18_call_0017f008(r0, r1, r2, r3); case 13u: return __h18_call_0017f0a0(r0, r1, r2, r3); case 14u: return __h18_call_0017f14c(r0, r1, r2, r3); case 15u: return __h18_call_0017f1d8(r0, r1, r2, r3); default: break; }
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
    return r0;
}

// DECOMP_FUNC(0x001d212c, 116)
extern "C" u32 __h18_lift_001d212c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001d212c");
extern "C" u32 __h18_lift_001d212c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d2158; }
    r1 = _cfg_rd32((r5 + 0x18u));
    r2 = 0x472480u;
    r1 = (r1) + ((r1 << 1u));
    r1 = (r2) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001d2158:;
    r4 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d2190; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x4u), r0);
    if (!Z) { goto L_001d2190; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { r0 = __h18_call_002c0a6c(r0, r1, r2, r3); }
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_001d2190:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c4360, 116)
extern "C" u32 __h18_lift_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360");
extern "C" u32 __h18_lift_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    { u32 _a = (r5 + 0x24u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_002c4394; }
    r2 = _cfg_rd32((r5 + 0x34u));
    r2 = (r2) + (r0);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    r0 = r4;
    if (!C || Z) { goto L_002c43bc; }
L_002c4394:;
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    r0 = r4;
    if (C && !Z) { goto L_002c43b4; }
    r0 = _cfg_rd32((r5 + 0x38u));
    r1 = (r1) + (r0);
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    r0 = r4;
    if (C) { goto L_002c43bc; }
L_002c43b4:;
    /* nop */
    r0 = __h18_call_001245f0(r0, r1, r2, r3);
L_002c43bc:;
    /* nop */
    r0 = __h18_call_001244e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002db8c4, 116)
extern "C" u32 __h18_lift_002db8c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002db8c4");
extern "C" u32 __h18_lift_002db8c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002db8f4; }
    r0 = __h18_call_00295208(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x48u), r0);
L_002db8e8:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
L_002db8f4:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002db8e8; }
    { u32 _a = (r4 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x44u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x3cu)); }
    if (N == V) { r0 = __h18_call_002aeb2c(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = 0x32u; }
    if (!Z) { r0 = __h18_call_002aeb2c(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    goto L_002db8e8;
    return r0;
}

// DECOMP_FUNC(0x0039c4f0, 116)
extern "C" u32 __h18_lift_0039c4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039c4f0");
extern "C" u32 __h18_lift_0039c4f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r12 = 0x1u;
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x9ecu), r12);
    _cfg_wr32((r0 + 0x9f0u), r1);
    _cfg_wr32((r0 + 0x9f4u), r1);
    _cfg_wr8((r0 + 0x9edu), r1);
    r2 = (r0) + (0x400u);
    _cfg_wr8((r0 + 0x9eeu), r1);
    r2 = (r2) + (0x1f8u);
    r3 = 0x15u;
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x1f8u);
    r2 = 0x1121u;
    s[0] = 0x3f800000u;
    r3 = 0x1du;
    r1 = 0x1cu;
    r4 = r0;
    r0 = __h18_call_002bf0a8(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x0u;
    r1 = 0x5u;
    return __h18_call_002bdac0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003bcb20, 116)
extern "C" u32 __h18_lift_003bcb20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003bcb20");
extern "C" u32 __h18_lift_003bcb20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r1) & (0xffu);
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { r1 = 0x1u; }
    _cfg_wr8((r0 + 0x601u), r2);
    if (Z) { goto L_003bcb50; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
    if (Z) { goto L_003bcb50; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { r1 = 0x3u; }
L_003bcb50:;
    r12 = _cfg_rd16((r0 + 0x4u));
    r2 = _cfg_rd16((r0 + 0x6u));
    lr = _cfg_rd16((r0 + 0x8u));
    r3 = _cfg_rd16((r0 + 0xau));
    r4 = _cfg_rd16((r0 + 0xcu));
    r12 = (r12) + (r1);
    r2 = (r2) + (r1);
    lr = (lr) + (r1);
    _cfg_wr16((r0 + 0x4u), r12);
    r3 = (r3) + (r1);
    _cfg_wr16((r0 + 0x6u), r2);
    _cfg_wr16((r0 + 0x8u), lr);
    r1 = (r1) + (r4);
    _cfg_wr16((r0 + 0xau), r3);
    _cfg_wr16((r0 + 0xcu), r1);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0029c950(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00121ad8, 120)
extern "C" u32 __h18_lift_00121ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00121ad8");
extern "C" u32 __h18_lift_00121ad8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x4u);
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121b44; }
    r6 = (r4) + (0x4u);
    r0 = r6;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = (r4) + (0x10u);
    r0 = __h18_call_002ac408(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x1u;
    r0 = __h18_call_002bb0b4(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = __h18_call_002b4d78(r0, r1, r2, r3);
    r0 = (r4) + (0x10u);
    r0 = __h18_call_001312cc(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_00121b44:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00138bb8, 120)
extern "C" u32 __h18_lift_00138bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138bb8");
extern "C" u32 __h18_lift_00138bb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b7488(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    r2 = r0;
    if (!Z) { goto L_00138be4; }
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    r1 = 0x200u;
    r0 = (r2) + (0x8u);
    _cfg_wr32((r2 + 0x4u), r1);
L_00138be4:;
    r1 = 0xf023du;
    r3 = 0x1u;
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002af624(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b7488(r0, r1, r2, r3);
    r2 = _cfg_rd32(r4);
    r1 = 0x2u;
    r0 = (r0) - (r2);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0xcu), r1);
    r0 = _cfg_rd32((r4 + 0x8u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002bf148(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0027f094, 120)
extern "C" u32 __h18_lift_0027f094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027f094");
extern "C" u32 __h18_lift_0027f094(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x31u;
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
    if (!C) { goto L_0027f104; }
    r6 = 0x433158u;
    r2 = 0x0u;
    r1 = 0x26u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_0027f104; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00387b44(r0, r1, r2, r3);
L_0027f104:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027f684, 120)
extern "C" u32 __h18_lift_0027f684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f684");
extern "C" u32 __h18_lift_0027f684(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43b40000u;
    r1 = s[0];
    s[1] = 0x43b40000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0027f6a8; }
L_0027f698:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0027f698; }
L_0027f6a8:;
    s[2] = 0x0u;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0027f6c8; }
L_0027f6b8:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_0027f6b8; }
L_0027f6c8:;
    s[2] = 0x3f000000u;
    s[1] = 0x42340000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002acac4, 120)
extern "C" u32 __h18_lift_002acac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002acac4");
extern "C" u32 __h18_lift_002acac4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1; _cfg_logic_f(r5, N, Z);
    r6 = r0;
    r7 = r2;
    if (Z) { goto L_002acb20; }
    r0 = _cfg_rd8(r1);
    r4 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002acb20; }
L_002acae8:;
    r1 = 0x2u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00100bffu)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_002acb14; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr16(r6, r0); }
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002acb14:;
    r0 = _cfg_rd8((r4 + r0));
    r4 = (r4 + r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002acae8; }
L_002acb20:;
    r2 = r7;
    r1 = r5;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r0;
    r12 = (0x2acb3cu) + (0x1u);
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002bb4d4, 120)
extern "C" u32 __h18_lift_002bb4d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb4d4");
extern "C" u32 __h18_lift_002bb4d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44e360u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_002bb500; }
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x3u), r0);
    r0 = __h18_call_00129a38(r0, r1, r2, r3);
    r1 = 0x2bb4f8u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_002bb538; }
L_002bb4fc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002bb500:;
    r0 = _cfg_rd8((r1 + 0x3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bb4fc; }
    r0 = 0x0u;
    _cfg_wr8((r1 + 0x3u), r0);
    r0 = __h18_call_00129aa0(r0, r1, r2, r3);
    r1 = 0xd8a02a05u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r1 = 0xd9001bf7u; }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_002bb4fc; }
    r1 = 0x2bb534u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002bb4fc; }
L_002bb538:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c14f4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002bf030, 120)
extern "C" uint32_t camp_func_002bf030(uint8_t* object, uint32_t selector) {
    auto manager = *reinterpret_cast<uint8_t**>(object + 0x48);
    auto n = *reinterpret_cast<const uint16_t*>(manager + 8);
    auto count = (static_cast<uint32_t>(n) * 0x9249u + 0x9249u) >> 20;

    uint8_t* selected = nullptr;
    if (count != 0) {
        auto table = *reinterpret_cast<uint8_t**>(manager + 0x1c);
        uint32_t markers = 0;
        for (uint32_t i = 0; i < count; ++i) {
            auto entry = table + i * 28u;
            if (markers == selector) {
                selected = entry;
                break;
            }
            if (*reinterpret_cast<const uint32_t*>(entry) == 0xffffffffu) {
                ++markers;
            }
        }
    }

    using service_fn = uint32_t (*)(uint8_t*, uint8_t*);
    auto service = reinterpret_cast<service_fn>(0x00138934);
    return service(object, selected);
}

// DECOMP_FUNC(0x002c0b1c, 120)
extern "C" u32 __h18_lift_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b1c");
extern "C" u32 __h18_lift_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[17] = s[0];
    s[18] = s[1];
    s[19] = s[2];
    s[20] = s[3];
    s[16] = s[4];
    r7 = r3;
    r0 = __h18_call_002b8524(r0, r1, r2, r3);
    s[4] = 0x0u;
    s[8] = s[16];
    s[3] = s[20];
    s[7] = s[4];
    s[6] = s[4];
    s[5] = s[4];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r3 = r7;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_002b8104(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b80d4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c24e4, 120)
extern "C" u32 __h18_lift_002c24e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c24e4");
extern "C" u32 __h18_lift_002c24e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c2510; }
    r1 = _cfg_rd16((r4 + 0x4u));
    r2 = 0x464110u;
    r1 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002c2510:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c2530; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
    _cfg_wr32((r4 + 0x14u), r5);
    _cfg_wr32((r4 + 0x18u), r5);
L_002c2530:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c254c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), r5);
    _cfg_wr32((r4 + 0x24u), r5);
    _cfg_wr32((r4 + 0x28u), r5);
L_002c254c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002dc47c, 120)
extern "C" u32 __h18_lift_002dc47c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002dc47c");
extern "C" u32 __h18_lift_002dc47c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = (r5) + (0x3000u);
    if (Z) { r1 = 0x1u; }
    if (Z) { _cfg_wr8((r4 + 0x81u), r1); }
    r0 = 0x0u;
    if (!Z) { _cfg_wr8((r4 + 0x81u), r0); }
    _cfg_wr8((r4 + 0x7fu), r0);
    r1 = 0x4u;
    r0 = (r5) + (0x1000u);
    _cfg_wr32((r4 + 0x5cu), r1);
    r1 = 0x9u;
    r0 = (r0) + (0x344u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (Z) { goto L_002dc4d8; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x1u;
    r1 = 0x1fu;
    return __h18_call_002983dc(r0, r1, r2, r3);
L_002dc4d8:;
    r0 = 0x1fu;
    _cfg_wr32((r4 + 0x54u), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x1u;
    r1 = 0x18u;
    return __h18_call_002983dc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002e876c, 120)
extern "C" u32 __h18_lift_002e876c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e876c");
extern "C" u32 __h18_lift_002e876c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r7 = r0;
    r0 = 0x447a78u;
    sp = (sp) - (0x8cu);
    r8 = r1;
    r5 = r2;
    r6 = _cfg_rd32(r0);
    r4 = 0x0u;
    r0 = __h18_call_002bffac(r0, r1, r2, r3);
    r2 = 0x1u;
    r9 = 0x7a906u;
    r1 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r2);
    _cfg_wr32((r6 + 0x1cu), r1);
    (void)_cfg_sub_f(r7, 0x6u, N, Z, C, V);
    r6 = (r0) | (0x4u);
    if (!C) { switch (r7) { case 0u: goto L_002e87cc; default: break; } }
    goto L_002e8880;
    if (Z) { r8 = (lr) ^ (_cfg_ror32(r4, 15u)); }
    if (Z) { r8 = (lr) ^ ((r12 << 16u)); }
    if (Z) { r8 = (lr) ^ ((r12 << 16u)); }
    if (Z) { r8 = (lr) ^ (_cfg_asr32(r4, ((r8 & 0xFFu) >= 32u ? 31u : (r8 & 0xFFu)))); }
    if (Z) { r8 = (lr) ^ ((r12 << 16u)); }
L_002e87cc:;
    r1 = (0x2e87d4u) + (0x170u);
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002e887c;
    r1 = (sp) + (0x80u);
    r0 = r5;
    r0 = __h18_call_00250aac(r0, r1, r2, r3);
    r2 = (sp) + (0x80u);
    r1 = (0x2e87fcu) + (0x184u);
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r4 = 0x61abfu;
    /* nop/hint */
    goto L_002e8880;
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r7 = r0;
    r1 = (sp) + (0x80u);
    r0 = r5;
    r0 = __h18_call_00250aac(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r7;
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    r2 = r0;
    r3 = (sp) + (0x80u);
    r1 = (0x2e8844u) + (0x17cu);
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002e8880;
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2e8878u) + (0x168u);
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_002e887c:;
    r4 = r9;
L_002e8880:;
    r0 = sp;
    r0 = __h18_call_00253538(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0027e9e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { return __h18_call_002e88cc(r0, r1, r2, r3); }
    /* nop/hint */
    r0 = __h18_call_002bff9c(r0, r1, r2, r3);
    s[0] = 0x3f34fdf4u;
    r2 = r0;
    r3 = r6;
    s[1] = s[0];
    r1 = r4;
    r0 = 0x1u;
    r0 = __h18_call_002bfdfc(r0, r1, r2, r3);
    sp = (sp) + (0x8cu);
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

extern "C" u32 __h18_call_0014f5f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f5f0"); // 0x0014f5f0
extern "C" u32 __h18_call_00146c20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146c20"); // 0x00146c20
extern "C" u32 __h18_call_0035ae48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ae48"); // 0x0035ae48
// DECOMP_FUNC(0x0035aea8, 120)
extern "C" u32 __h18_lift_0035aea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035aea8");
extern "C" u32 __h18_lift_0035aea8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r4 = 0x0u;
    r6 = 0x4eac44u;
    r7 = (r6) + (0x0u);
L_0035aec0:;
    r1 = r4;
    r0 = r7;
    r0 = __h18_call_0014f5f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035af0c; }
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = r5;
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (C && !Z) { goto L_0035aec0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (C) { goto L_0035aec0; }
    r1 = r0;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_00146c20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r4; }
    r6 = (r0) + (0xcu);
L_0035af0c:;
    r1 = r5;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0035ae48(r0, r1, r2, r3);
    return r0;
}


// DECOMP_FUNC(0x0037e854, 120)
extern "C" u32 __h18_lift_0037e854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037e854");
extern "C" u32 __h18_lift_0037e854(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0xcu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037e87c; }
    r0 = __h18_call_002a2414(r0, r1, r2, r3);
    r1 = (r4) + (0x44u);
    r0 = __h18_call_002a23fc(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xcu), r5);
L_0037e87c:;
    r0 = _cfg_rd32((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037e8bc; }
    r0 = _cfg_rd8((r0 + 0xc6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037e8b4; }
    r0 = r4;
    r0 = __h18_call_0037e5e0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x98u));
    /* nop/hint */
    r0 = __h18_call_00235a08(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037e8bc; }
L_0037e8b4:;
    r0 = _cfg_rd32((r4 + 0x98u));
    r0 = __h18_call_00235ddc(r0, r1, r2, r3);
L_0037e8bc:;
    r0 = r4;
    _cfg_wr32((r4 + 0x98u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c423c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0015d4ec, 124)
extern "C" u32 __h18_lift_0015d4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015d4ec");
extern "C" u32 __h18_lift_0015d4ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = (r0) + (0x8u);
    sp = (sp) - (0x14u);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r2 = _cfg_rd32(r5);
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
    r0 = _cfg_rd32(r5);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x19" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x19u, r0, r1, r2, r3);
#endif

    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x1319u;
    r1 = r0;
    r0 = _cfg_rd8((r0 + r5));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r1 + r5), r0);
    sp = (sp) + (0x14u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0023d4a0, 124)
extern "C" u32 __h18_lift_0023d4a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023d4a0");
extern "C" u32 __h18_lift_0023d4a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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
    r2 = (r0) + (0x1400u);
    r2 = (r2) + (0x21cu);
    r1 = (r0) + (0x1400u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r2 = (r0) + (0x1400u);
    r2 = (r2) + (0x204u);
    r3 = (r0) + (0x400u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r2 = (r0) + (0x1400u);
    r2 = (r2) + (0x228u);
    r3 = (r3) + (0x16cu);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r2 = (r0) + (0x1000u);
    r2 = (r2) + (0x610u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[2] = _cfg_rd32((r1 + 0x204u));
    r1 = (r0) + (0x1400u);
    r2 = _cfg_rd32((r0 + 0x56cu));
    r1 = (r1) + (0x208u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r2 + 0x58u), s[2]);
    _cfg_wr32((r2 + 0x68u), s[0]);
    _cfg_wr32((r2 + 0x78u), s[1]);
    r1 = _cfg_rd32((r2 + 0x88u));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r2 + 0x88u), r1);
    r2 = _cfg_rd32(r3);
    r1 = (r0) + (0x1000u);
    r1 = (r1) + (0x610u);
    r0 = r2;
    r0 = r0;
    return __h18_call_0023d51c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0025508c, 124)
extern "C" u32 __h18_lift_0025508c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025508c");
extern "C" u32 __h18_lift_0025508c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r1 = (~(0x0u));
    r4 = _cfg_rd32((r0 + 0x20u));
    r0 = (r4) + (0x7c00u);
    r0 = (r0) + (0x294u);
    r6 = r0;
    r0 = __h18_call_0027edf8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_0022cac4(r0, r1, r2, r3);
    r5 = (r4) + (0x7e00u);
    r1 = 0x1u;
    _cfg_wr16((r5 + 0x94u), r0);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0022cac4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x96u), r0);
    r0 = _cfg_rd32(r4);
    r1 = 0x2u;
    r0 = __h18_call_0022cac4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x98u), r0);
    r0 = _cfg_rd32(r4);
    r1 = 0x3u;
    r0 = __h18_call_0022cac4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x9au), r0);
    r1 = r6;
    r0 = (r4) + (0x2000u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r0) + (0x460u);
    return __h18_call_002adb34(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0026715c, 124)
extern "C" u32 __h18_lift_0026715c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026715c");
extern "C" u32 __h18_lift_0026715c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x2au;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (C) { goto L_002671a0; }
    r0 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r4 << 3u));
    r0 = (r6) + ((r0 << 2u));
L_0026719c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002671a0:;
    r6 = 0x433158u;
    r2 = 0x0u;
    r1 = 0x24u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (C) { r0 = 0x0u; }
    if (C) { goto L_0026719c; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0038606c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0027d700, 124)
extern "C" u32 __h18_lift_0027d700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d700");
extern "C" u32 __h18_lift_0027d700(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x49f91cu;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x12u, N, Z, C, V);
    if (!Z) { goto L_0027d748; }
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (!Z) { goto L_0027d748; }
    r0 = 0xd2u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027d748; }
    r0 = 0xd4u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027d764; }
L_0027d748:;
    r0 = 0x448c58u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + ((r4 << 3u));
    r0 = _cfg_rd32((r0 + 0x784u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_001e4190(r0, r1, r2, r3);
L_0027d764:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    r0 = 0x6u;
    return __h18_call_001e4190(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00291e48, 124)
extern "C" u32 __h18_lift_00291e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00291e48");
extern "C" u32 __h18_lift_00291e48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x29u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (C) { goto L_00291e8c; }
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 3u));
    r0 = (r6) + ((r0 << 2u));
L_00291e88:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00291e8c:;
    r6 = 0x433158u;
    r2 = 0x4u;
    r1 = 0x23u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (C) { r0 = 0x0u; }
    if (C) { goto L_00291e88; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00389c2c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002cfabc, 124)
extern "C" u32 __h18_lift_002cfabc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002cfabc");
extern "C" u32 __h18_lift_002cfabc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    r6 = 0x433158u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cfaf8; }
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r1 = (r4) + (0x10u);
    r0 = _cfg_rd32(r6);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002a6410(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_002cfaf8:;
    r1 = _cfg_rd32((r4 + 0x84u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002cfb28; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r4 + 0x84u));
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002a6410(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x80u), r5);
L_002cfb28:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002e0640, 124)
extern "C" u32 __h18_lift_002e0640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e0640");
extern "C" u32 __h18_lift_002e0640(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x435d60u;
    r5 = r0;
    r4 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e06a8; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e0674; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r6);
L_002e0674:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e0688; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r6);
L_002e0688:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e069c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r6);
L_002e069c:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r7, r6);
L_002e06a8:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002e17a8, 124)
extern "C" u32 __h18_lift_002e17a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e17a8");
extern "C" u32 __h18_lift_002e17a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_002950bc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x24u));
    s[0] = 0x3c449ba6u;
    s[1] = 0x43af0000u;
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[2] = 0x3f99999au;
    s[3] = 0x40a9999au;
    s[4] = 0x3f000000u;
    _cfg_wr32((r4 + 0x10u), s[1]);
    r0 = 0x0u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r0);
    if (Z) { goto L_002e1804; }
    _cfg_wr32((r4 + 0x24u), r0);
    s[0] = 0x0u;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = 0x0u;
    s[1] = s[0];
    r0 = __h18_call_0020fe84(r0, r1, r2, r3);
L_002e1804:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002d91a0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003df2f0, 124)
extern "C" u32 __h18_lift_003df2f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_003df2f0");
extern "C" u32 __h18_lift_003df2f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r0;
    r0 = _cfg_rd32(r1);
    sp = (sp) - (0x8u);
    r5 = r2;
    r2 = _cfg_rd32((sp + 0x1cu));
    r1 = _cfg_rd32((r0 + 0x28u));
    r4 = _cfg_rd32((sp + 0x18u));
    r12 = r3;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C) { r1 = 0x0u; }
    if (C) { _cfg_wr32(r5, r1); }
    if (C) { goto L_003df35c; }
    r1 = (r1) - (r2);
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!C) { r4 = r1; }
    r1 = _cfg_rd32((r0 + 0x24u));
    r1 = (r1) + ((r2 << 1u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = 0x1u;
    r0 = r12;
    r0 = __h18_call_003522a8(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { r1 = 0x0u; }
    if (Z) { _cfg_wr32(r5, r4); }
L_003df35c:;
    sp = (sp) + (0x8u);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bad80(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003dfa00, 124)
extern "C" u32 __h18_lift_003dfa00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("script_vm_func_003dfa00");
extern "C" u32 __h18_lift_003dfa00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r0;
    r0 = _cfg_rd32(r1);
    sp = (sp) - (0x8u);
    r5 = r2;
    r2 = _cfg_rd32((sp + 0x1cu));
    r1 = _cfg_rd32((r0 + 0x28u));
    r4 = _cfg_rd32((sp + 0x18u));
    r12 = r3;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C) { r1 = 0x0u; }
    if (C) { _cfg_wr32(r5, r1); }
    if (C) { goto L_003dfa6c; }
    r1 = (r1) - (r2);
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!C) { r4 = r1; }
    r1 = _cfg_rd32((r0 + 0x24u));
    r1 = (r1) + ((r2 << 1u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = 0x1u;
    r0 = r12;
    r0 = __h18_call_003522a8(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { r1 = 0x0u; }
    if (Z) { _cfg_wr32(r5, r4); }
L_003dfa6c:;
    sp = (sp) + (0x8u);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bad80(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00106b4c, 128)
extern "C" u32 engine_func_00106b4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433dc0u));
    u32 t1 = engine_func_002c32f0(t0, 0x0u, 0x1u, a3);
    u32 t2 = (~(0x0u));
    *reinterpret_cast<u32*>((0x47e54cu + 0x4u)) = static_cast<u32>(t1);
    u32 t3 = (0x47e54cu + 0x8u);
    u32 t4 = func_0011bb60(t3, t1, 0x0u, t2);
    u32 t5 = (0x47e54cu + 0x8u);
    u32 t6 = engine_func_002c15d8(t5, 0x490e3cu, 0x106bacu, 0u);
    u32 t7 = (0x47e54cu + 0x8u);
    return engine_func_002c15d8(t7, 0x490e44u, 0x106bb8u, 0u);
}

// DECOMP_FUNC(0x0011d1f0, 128)
extern "C" u32 __h18_lift_0011d1f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011d1f0");
extern "C" u32 __h18_lift_0011d1f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4c644cu;
    r5 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r3 = 0x44e3b0u;
    r1 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011d25c; }
L_0011d214:;
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_0011d250; }
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r3 + 0x4u), r2); }
    if (!Z) { _cfg_wr32((r0 + 0x4u), r2); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r3 + 0x8u), r0); }
    if (!Z) { _cfg_wr32(r2, r0); }
    r0 = 0x0u;
    _cfg_wr32(r1, r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_0011d250:;
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011d214; }
L_0011d25c:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0023dd94, 128)
extern "C" u32 __h18_lift_0023dd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023dd94");
extern "C" u32 __h18_lift_0023dd94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd16(r0);
    r3 = (r1) - (0xcu);
    (void)_cfg_sub_f(r3, 0xau, N, Z, C, V);
    if (!C) { switch (r3) {  default: break; } }
    return __h18_call_0023de08(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00255318, 128)
extern "C" u32 __h18_lift_00255318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255318");
extern "C" u32 __h18_lift_00255318(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r5 = r2;
    r6 = r3;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r7;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00255370; }
    r7 = (r0) + ((r4 << 1u));
    r0 = r4;
    r3 = _cfg_rd16s((r7 + 0x72u));
    r2 = (r3) + (r5);
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r0 = r4;
    if (Z || (N != V)) { goto L_00255374; }
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
L_00255364:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r7 + 0x72u), r0); }
    r0 = (r0) - (r3);
L_00255370:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00255374:;
    /* nop */
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r4; }
    if (Z || (N != V)) { r0 = r2; }
    if (!Z && (N == V)) { r0 = __h18_call_0023de58(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    goto L_00255364;
    return r0;
}

// DECOMP_FUNC(0x002be77c, 128)
extern "C" u32 __h18_lift_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c");
extern "C" u32 __h18_lift_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[19] = s[0];
    s[20] = s[1];
    s[21] = s[2];
    s[17] = s[3];
    s[18] = s[4];
    r6 = r2;
    s[16] = 0x0u;
    r0 = r2;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    s[7] = s[18];
    s[6] = s[17];
    s[5] = s[16];
    s[4] = s[16];
    s[2] = s[21];
    s[1] = s[20];
    s[0] = s[19];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r3 = r0;
    r2 = r6;
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[3] = 0x3f800000u;
    return __h18_call_002b2d6c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c5d90, 128)
extern "C" u32 __h18_lift_002c5d90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdGxCommandList_func_002c5d90");
extern "C" u32 __h18_lift_002c5d90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x1afu;
    r0 = (0x2c5d9cu) + (0x34u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x310u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r1 = 0x465058u;
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32(r0, r1);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dc3fc, 128)
extern "C" u32 __h18_lift_002dc3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002dc3fc");
extern "C" u32 __h18_lift_002dc3fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x3000u);
    r2 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x48u));
    _cfg_wr8((r0 + 0x7fu), r2);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002dc438; }
    (void)_cfg_sub_f(r1, 0x17u, N, Z, C, V);
    if (Z) { goto L_002dc460; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x1u;
    r1 = 0x1eu;
    return __h18_call_002983dc(r0, r1, r2, r3);
L_002dc438:;
    /* nop */
    r0 = __h18_call_001eb740(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_00293074(r0, r1, r2, r3); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x1u;
    r1 = 0xeu;
    return __h18_call_002983dc(r0, r1, r2, r3);
L_002dc460:;
    r1 = 0x1eu;
    _cfg_wr32((r0 + 0x54u), r1);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x1u;
    r1 = 0x18u;
    return __h18_call_002983dc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002e1250, 128)
extern "C" u32 __h18_lift_002e1250(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e1250");
extern "C" u32 __h18_lift_002e1250(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b737c(r0, r1, r2, r3);
    r1 = 0x4729e0u;
    r0 = 0x4729e4u;
    r3 = 0xe40100u;
    r1 = _cfg_rd32(r1);
    r12 = _cfg_rd32(r0);
    r2 = (r3) - (0xe20000u);
    _cfg_wr32((r1 + (r12 << 2u)), r3);
    r3 = _cfg_rd32(r0);
    r3 = (r1) + ((r3 << 2u));
    _cfg_wr32((r3 + 0x4u), r2);
    r2 = _cfg_rd32(r0);
    r2 = (r2) + (0x2u);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r1 + (r2 << 2u)), r4);
    r3 = _cfg_rd32(r0);
    r2 = 0xf0101u;
    r1 = (r1) + ((r3 << 2u));
    _cfg_wr32((r1 + 0x4u), r2);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x2u);
    _cfg_wr32(r0, r1);
    r0 = __h18_call_002b7354(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return __h18_call_00248c58(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00313888, 128)
extern "C" u32 __h18_lift_00313888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00313888");
extern "C" u32 __h18_lift_00313888(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r0 = _cfg_rd32((r0 + 0x9cu));
    r0 = __h18_call_0026959c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x9cu));
    r7 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003138fc; }
    r1 = _cfg_rd16((r8 + 0xcu));
    r4 = _cfg_rd32((r0 + 0x18u));
    r6 = _cfg_rd32((r8 + 0xa0u));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003138fc; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_003138fc; }
L_003138d0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003138e8; }
    r1 = r6;
    r0 = r8;
    r0 = __h18_call_00302494(r0, r1, r2, r3);
L_003138e8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    r4 = (r4) + (0x28u);
    r6 = (r6) + (0x1cu);
    if (N != V) { goto L_003138d0; }
L_003138fc:;
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002e7204(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001b17ec, 132)
extern "C" u32 __h18_lift_001b17ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001b17ec");
extern "C" u32 __h18_lift_001b17ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r1);
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001b1818; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
L_001b1814:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001b1818:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { goto L_001b1814; }
    r0 = r2;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r7 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r2 = _cfg_rd8((r6 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_001b1814; }
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0029226c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0020ffac, 132)
extern "C" u32 __h18_lift_0020ffac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020ffac");
extern "C" u32 __h18_lift_0020ffac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x2cu));
    r2 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x148u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00210028; }
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x14cu));
    r3 = _cfg_rd32((r1 + 0x28u));
    r1 = _cfg_rd32((r1 + 0x1cu));
    r0 = r2 + (r0 * r3);
    r4 = _cfg_rd32((r1 + (r0 << 2u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00210028; }
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { s[1] = 0x0u; }
    if (!Z) { s[1] = _cfg_rd32((r0 + 0x48u)); }
    r1 = (r4) + (0x44u);
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    s[2] = s[0];
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x58u), r0);
L_00210028:;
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

// DECOMP_FUNC(0x0021948c, 132)
extern "C" u32 __h18_lift_0021948c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0021948c");
extern "C" u32 __h18_lift_0021948c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002194b8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N == V) { r0 = 0x1u; }
L_002194b4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002194b8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { goto L_002194b4; }
    r0 = r1;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r7 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    r1 = _cfg_rd8((r6 + 0x2u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002194b4; }
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0025cd64(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002f5240, 132)
extern "C" u32 __h18_lift_002f5240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002f5240");
extern "C" u32 __h18_lift_002f5240(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r2 = _cfg_rd32((r0 + 0xcu));
    r4 = r1;
    { u32 _a = r5; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r2 + 0x14u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0011a178(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    r1 = 0x0u;
    { u32 _a = (r0 + 0x14u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = r1;
    (void)_cfg_sub_f(r2, 0x400u, N, Z, C, V);
    if (N == V) { r2 = 0x3ffu; }
    (void)_cfg_sub_f(r3, 0x3f8u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = 0x3f8u; }
    r0 = __h18_call_002bc828(r0, r1, r2, r3);
    s[4] = 0x3f800000u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = 0x7u;
    r0 = 0x0u;
    if (Z) { goto L_002f52a0; }
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002f5174(r0, r1, r2, r3);
L_002f52a0:;
    s[0] = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[3] = s[0];
    s[2] = s[0];
    s[1] = s[0];
    return __h18_call_002f5174(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0037b750, 132)
extern "C" u32 __h18_lift_0037b750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037b750");
extern "C" u32 __h18_lift_0037b750(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = 0x4218c0u;
    r6 = 0x0u;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd8((r4 + 0x180u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037b798; }
    r0 = _cfg_rd32((r4 + 0x110u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0037b78c; }
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x110u), r6);
L_0037b78c:;
    r0 = (r4) + (0x12cu);
    r0 = __h18_call_001408ac(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x180u), r6);
L_0037b798:;
    r0 = r4;
    r0 = __h18_call_0013fe34(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x17cu), r0);
    r0 = _cfg_rd32((r4 + 0x110u));
    r5 = (r4) + (0x110u);
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0037b7c4; }
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_0037b7c4:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00377004(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003a6694, 132)
extern "C" u32 __h18_lift_003a6694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a6694");
extern "C" u32 __h18_lift_003a6694(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r0 = 0x17u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 2u)); }
    if (!C) { r0 = (r0) + ((r4 << 3u)); }
    if (C) { r0 = 0x0u; }
    if (!C) { r0 = (r5) + ((r0 << 3u)); }
    r0 = _cfg_rd16((r0 + 0x26u));
    r1 = (r0) + (0x2u);
    r0 = 0x17u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd16((r0 + 0x2u));
    r3 = _cfg_rd16((r1 + 0x2u));
    r2 = (r2) & (0x1u);
    r3 = (r3) & (0x1u);
    _cfg_logic_f((r2) & (r3), N, Z);
    if (!Z) { return __h18_call_003a6718(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { return r0; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    if (!Z) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x0016d9c4, 136)
extern "C" u32 __h18_lift_0016d9c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d9c4");
extern "C" u32 __h18_lift_0016d9c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x16d9d0u) - (0xe4u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x16d9d8u) - (0xb4u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0016e468(r0, r1, r2, r3); }
    r6 = (0x16d9f0u) - (0xf4u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_0016d930(r0, r1, r2, r3); case 1u: return __h18_call_0016d948(r0, r1, r2, r3); case 2u: return __h18_call_0016d95c(r0, r1, r2, r3); case 3u: return __h18_call_0016d970(r0, r1, r2, r3); case 4u: return __h18_call_0016d984(r0, r1, r2, r3); case 5u: return __h18_call_0016d998(r0, r1, r2, r3); case 8u: return __h18_call_0016d9ac(r0, r1, r2, r3); default: break; }
    if (Z) { _cfg_wr32(r4, r0); }
    return r0;
}

// DECOMP_FUNC(0x00173fc4, 136)
extern "C" u32 __h18_lift_00173fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173fc4");
extern "C" u32 __h18_lift_00173fc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x173fd0u) - (0xe4u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x173fd8u) - (0xb4u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_00174a68(r0, r1, r2, r3); }
    r6 = (0x173ff0u) - (0xf4u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_00173f30(r0, r1, r2, r3); case 1u: return __h18_call_00173f48(r0, r1, r2, r3); case 2u: return __h18_call_00173f5c(r0, r1, r2, r3); case 3u: return __h18_call_00173f70(r0, r1, r2, r3); case 4u: return __h18_call_00173f84(r0, r1, r2, r3); case 5u: return __h18_call_00173f98(r0, r1, r2, r3); case 8u: return __h18_call_00173fac(r0, r1, r2, r3); default: break; }
    if (Z) { _cfg_wr32(r4, r0); }
    return r0;
}

// DECOMP_FUNC(0x0017a5c4, 136)
extern "C" u32 __h18_lift_0017a5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a5c4");
extern "C" u32 __h18_lift_0017a5c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x17a5d0u) - (0xe4u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x17a5d8u) - (0xb4u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0017b068(r0, r1, r2, r3); }
    r6 = (0x17a5f0u) - (0xf4u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_0017a530(r0, r1, r2, r3); case 1u: return __h18_call_0017a548(r0, r1, r2, r3); case 2u: return __h18_call_0017a55c(r0, r1, r2, r3); case 3u: return __h18_call_0017a570(r0, r1, r2, r3); case 4u: return __h18_call_0017a584(r0, r1, r2, r3); case 5u: return __h18_call_0017a598(r0, r1, r2, r3); case 8u: return __h18_call_0017a5ac(r0, r1, r2, r3); default: break; }
    if (Z) { _cfg_wr32(r4, r0); }
    return r0;
}

// DECOMP_FUNC(0x002941b4, 136)
extern "C" u32 __h18_lift_002941b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002941b4");
extern "C" u32 __h18_lift_002941b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1; _cfg_logic_f(r0, N, Z);
    r1 = r4;
    r6 = 0x17u;
    if (Z) { goto L_0029422c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
    if (N != V) { goto L_0029422c; }
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00294228; }
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00294210; }
    r1 = _cfg_rd16s((r0 + 0x88u));
    r6 = 0x23u;
    (void)_cfg_sub_f(r1, 0x81u, N, Z, C, V);
    if (N == V) { goto L_00294224; }
    goto L_0029422c;
L_00294210:;
    r1 = _cfg_rd16((r5 + 0x90u));
    r0 = 0x266u;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0029422c; }
L_00294224:;
    r0 = 0x0u;
L_00294228:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0029422c:;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002a63f8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002a2b08, 136)
extern "C" u32 __h18_lift_002a2b08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2b08");
extern "C" u32 __h18_lift_002a2b08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r2 + 0x4u));
    r4 = r2;
    r6 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r2 + 0x14u));
    r3 = 0x0u;
    r2 = 0x1u;
    r0 = (r0) + (r5);
    if (Z) { goto L_002a2b6c; }
    r0 = __h18_call_002a2b90(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r3 = 0x0u;
    r2 = r3;
    r0 = (r0) + (r5);
    r1 = r6;
    r0 = __h18_call_002a2b90(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = r6;
    r3 = 0x1u;
    r0 = (r0) + (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x0u;
    return __h18_call_002a2b90(r0, r1, r2, r3);
L_002a2b6c:;
    /* nop */
    r0 = __h18_call_002a2b90(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r6;
    r3 = 0x0u;
    r0 = (r0) + (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = r3;
    r0 = r0;
    return r0;
}

// End of Batch 41 B.
